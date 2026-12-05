extends Node2D

## AXIM Sentinel: Memory Arena
## Playable showcase for Bolu Engine (AXIM-OS Exclusive).
## Exercises:
##   1. AximRuntime  — CUDA-free GPU vector compute & AXIM-OS runtime verification
##   2. AximNPCMemory — Persistent Rust SIMD vector memory for the adaptive Sentinel AI
##   3. AximAssetPipeline — Native LDtk level manifest loading

const ARENA_W := 1280.0
const ARENA_H := 720.0
const PLAYER_SPEED := 310.0
const SENTINEL_BASE_SPEED := 195.0

var player_pos := Vector2(240.0, 360.0)
var sentinel_pos := Vector2(1040.0, 360.0)
var player_vel := Vector2.ZERO
var score := 0
var tick_count := 0
var sentinel_mode := "PATROL"
var last_recall := "No prior tactics recalled yet."

var cores: Array[Dictionary] = []
var obstacles: Array[Rect2] = []
var npc_memory: AximNPCMemory = null

@onready var telemetry_label: Label = $HUD/TopPanel/TelemetryLabel
@onready var memory_label: Label = $HUD/MemoryPanel/MemoryLabel


func _ready() -> void:
	# 1. Verify AXIM-OS runtime singleton (hard-gated at startup)
	assert(AximRuntime.is_verified(), "Bolu Engine requires verified AXIM-OS runtime")

	# 2. Load level manifest via native C++ AximAssetPipeline
	var manifest := AximAssetPipeline.load_level_manifest("res://assets/levels/arena_01.ldtk.json")
	if manifest.get("valid", false):
		var levels: Array = manifest["data"].get("levels", [])
		if levels.size() > 0:
			var lvl: Dictionary = levels[0]
			var p_spawn: Array = lvl.get("player_spawn", [240.0, 360.0])
			var s_spawn: Array = lvl.get("sentinel_spawn", [1040.0, 360.0])
			player_pos = Vector2(p_spawn[0], p_spawn[1])
			sentinel_pos = Vector2(s_spawn[0], s_spawn[1])
			for c in lvl.get("energy_cores", []):
				var pos_arr: Array = c["pos"]
				cores.append({
					"id": c["id"],
					"pos": Vector2(pos_arr[0], pos_arr[1]),
					"value": int(c["value"]),
					"active": true
				})
			for o in lvl.get("obstacles", []):
				var r: Array = o["rect"]
				obstacles.append(Rect2(r[0], r[1], r[2], r[3]))

	# 3. Open persistent Rust SIMD NPC memory store
	npc_memory = AximNPCMemory.new()
	var mem_path := ProjectSettings.globalize_path("user://sentinel_memory.json")
	npc_memory.open(mem_path)
	_update_hud()


func _process(delta: float) -> void:
	tick_count += 1

	# Player input (WASD / Arrow keys)
	var input_dir := Vector2.ZERO
	if Input.is_key_pressed(KEY_W) or Input.is_key_pressed(KEY_UP):
		input_dir.y -= 1.0
	if Input.is_key_pressed(KEY_S) or Input.is_key_pressed(KEY_DOWN):
		input_dir.y += 1.0
	if Input.is_key_pressed(KEY_A) or Input.is_key_pressed(KEY_LEFT):
		input_dir.x -= 1.0
	if Input.is_key_pressed(KEY_D) or Input.is_key_pressed(KEY_RIGHT):
		input_dir.x += 1.0
	if input_dir.length() > 0.0:
		input_dir = input_dir.normalized()

	# Use AXIM-OS GPU vector compute (axim_gpu_add) for kinematic integration
	var cur_vec := PackedFloat32Array([player_pos.x, player_pos.y, 0.0, 0.0])
	var step_vec := PackedFloat32Array([input_dir.x * PLAYER_SPEED * delta, input_dir.y * PLAYER_SPEED * delta, 0.0, 0.0])
	var next_vec := AximRuntime.gpu_add(cur_vec, step_vec)
	if next_vec.size() >= 2:
		player_pos = Vector2(clampf(next_vec[0], 40.0, ARENA_W - 40.0), clampf(next_vec[1], 196.0, ARENA_H - 40.0))
	else:
		player_pos = Vector2(
			clampf(player_pos.x + step_vec[0], 40.0, ARENA_W - 40.0),
			clampf(player_pos.y + step_vec[1], 196.0, ARENA_H - 40.0)
		)

	# Collect energy cores and record episodic player tactics into Rust NPC memory
	var all_collected := true
	for c in cores:
		if c["active"]:
			all_collected = false
			if player_pos.distance_to(c["pos"]) < 34.0:
				c["active"] = false
				score += c["value"]
				_record_player_tactic("Collected %s near (%d,%d)" % [c["id"], int(player_pos.x), int(player_pos.y)])

	if all_collected:
		for c in cores:
			c["active"] = true

	# Every 45 frames, Sentinel queries persistent Rust SIMD memory to adapt pursuit
	if tick_count % 45 == 0 and npc_memory != null:
		var query_emb := _encode_tactical_state(player_pos, input_dir)
		var recall_json := npc_memory.search_json("sentinel_01", query_emb, 2)
		last_recall = recall_json.substr(0, 180)
		sentinel_mode = "INTERCEPT (Memory-Guided)" if recall_json.length() > 10 else "PURSUIT"

	var to_player := (player_pos - sentinel_pos).normalized()
	var intercept_speed := SENTINEL_BASE_SPEED + (35.0 if sentinel_mode.begins_with("INTERCEPT") else 0.0)
	sentinel_pos += to_player * intercept_speed * delta

	if sentinel_pos.distance_to(player_pos) < 32.0:
		score = maxi(0, score - 50)
		_record_player_tactic("Sentinel tagged player at (%d,%d)" % [int(player_pos.x), int(player_pos.y)])
		player_pos = Vector2(240.0, 360.0)
		sentinel_pos = Vector2(1040.0, 360.0)

	_update_hud()
	queue_redraw()


func _encode_tactical_state(pos: Vector2, dir: Vector2) -> PackedFloat32Array:
	return PackedFloat32Array([
		pos.x / ARENA_W,
		pos.y / ARENA_H,
		(dir.x + 1.0) * 0.5,
		(dir.y + 1.0) * 0.5
	])


func _record_player_tactic(summary: String) -> void:
	if npc_memory == null:
		return
	var emb := _encode_tactical_state(player_pos, Vector2.ZERO)
	npc_memory.store("sentinel_01", summary, emb)


func _update_hud() -> void:
	telemetry_label.text = (
		"BOLU ENGINE // %s\n" % AximRuntime.get_status_banner()
		+ "GFX: %s (%s) | GPU: %s\n" % [
			AximRuntime.get_gfx_backend_name(),
			AximRuntime.get_gfx_device_name(),
			AximRuntime.get_gpu_backend_name()
		]
		+ "Score: %d | Sentinel Mode: %s | Controls: WASD / Arrows" % [score, sentinel_mode]
	)
	memory_label.text = "AXIM NPC MEMORY (sentinel_01):\n%s" % last_recall


func _draw() -> void:
	# Arena floor
	draw_rect(Rect2(0, 0, ARENA_W, ARENA_H), Color(0.043, 0.063, 0.125))
	# Grid lines
	for x in range(0, int(ARENA_W), 64):
		draw_line(Vector2(x, 184), Vector2(x, ARENA_H), Color(0.10, 0.16, 0.28, 0.5), 1.0)
	for y in range(184, int(ARENA_H), 64):
		draw_line(Vector2(0, y), Vector2(ARENA_W, y), Color(0.10, 0.16, 0.28, 0.5), 1.0)
	# Obstacles
	for rect in obstacles:
		draw_rect(rect, Color(0.18, 0.24, 0.38))
		draw_rect(rect, Color(0.35, 0.72, 1.0), false, 2.0)
	# Energy cores
	for c in cores:
		if c["active"]:
			draw_circle(c["pos"], 14.0, Color(0.15, 0.95, 0.72))
			draw_circle(c["pos"], 20.0, Color(0.15, 0.95, 0.72, 0.25))
	# Player
	draw_circle(player_pos, 18.0, Color(0.24, 0.62, 1.0))
	# Sentinel NPC
	draw_circle(sentinel_pos, 20.0, Color(1.0, 0.28, 0.42))
	draw_line(sentinel_pos, player_pos, Color(1.0, 0.28, 0.42, 0.3), 1.5)
