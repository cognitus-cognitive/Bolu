extends Node3D

## Reactor Core 3D — Bolu Engine (AXIM-OS Exclusive) — Enhanced Edition
## Features:
##   - Playable Detailed White/Chrome Sci-Fi Robot (Unit-07) with layered armor, thrusters & plasma rifle
##   - Playable Human Commander ("Commander Elena") with tactical exo-suit, hair, headset & voice lines
##   - Press [C] to swap control between Robot & Human live; press [V] for Elena's voice status
##   - Rotating fusion containment rings, animated golden reactor sparks, cyan coolant motes & impact bursts
##   - Real PCM16 WAV sound effects (reactor hum, plasma blaster, explosion) + human voice callouts
##   - Live AximAssetPipeline inspection of Aseprite (.aseprite) & Houdini/3D (.gltf) assets + AximNPCMemory

var robot_body: CharacterBody3D
var robot_rig: Dictionary = {}

var human_body: CharacterBody3D
var human_rig: Dictionary = {}

var active_is_human := false
var cam_pivot: Node3D
var camera: Camera3D
var muzzle_flash: OmniLight3D
var muzzle_timer := 0.0

var reactor_core: MeshInstance3D
var reactor_ring_a: MeshInstance3D
var reactor_ring_b: MeshInstance3D
var reactor_light: OmniLight3D
var cyan_light: OmniLight3D

var drones: Array[Dictionary] = []
var bolts: Array[Dictionary] = []
var ambient_sparks: Array[Dictionary] = []
var burst_particles: Array[Dictionary] = []

var score := 0
var time_acc := 0.0
var frame_counter := 0
var capture_preview_path := ""
var yaw := -0.15
var pitch := -0.16
var mouse_captured := false

var hud_label: Label
var subtitle_label: Label
var subtitle_timer := 0.0
var pipeline_summary := ""
var npc_memory: AximNPCMemory

var autopilot_enabled := true
var manual_idle_timer := 0.0
var auto_fire_cooldown := 1.4
var robot_wp_idx := 0
var human_wp_idx := 2
var patrol_waypoints: Array[Vector3] = [
	Vector3(-5.8, 0.1, 2.6),
	Vector3(-1.4, 0.1, -1.6),
	Vector3(0.0, 0.1, -6.2),
	Vector3(1.6, 0.1, -1.6),
	Vector3(5.8, 0.1, 2.4),
	Vector3(0.0, 0.1, 4.4),
]

var sfx_hum: AudioStreamPlayer
var sfx_shot: AudioStreamPlayer
var sfx_boom: AudioStreamPlayer
var voice_player: AudioStreamPlayer
var wav_welcome: AudioStreamWAV
var wav_drone_down: AudioStreamWAV
var wav_swap: AudioStreamWAV

const MOVE_SPEED := 7.6
const JUMP_VEL := 6.8
const GRAVITY := 18.0


func _ready() -> void:
	assert(AximRuntime.is_verified(), "Bolu Engine requires verified AXIM-OS runtime")

	npc_memory = AximNPCMemory.new()
	npc_memory.open(ProjectSettings.globalize_path("user://reactor_3d_memory.json"))

	# Verify Aseprite & Houdini/3D glTF assets via native C++ AximAssetPipeline
	var ase := AximAssetPipeline.inspect_aseprite("res://assets/art/axim_emblem.aseprite")
	var gltf := AximAssetPipeline.inspect_asset("res://assets/models/reactor_crystal.gltf")
	pipeline_summary = "Assets Verified: Aseprite(%dx%d, %d frames) | 3D/Houdini(%s)" % [
		int(ase.get("width", 0)),
		int(ase.get("height", 0)),
		int(ase.get("frames", 0)),
		str(gltf.get("category", "3D"))
	]

	_setup_environment()
	_build_reactor_chamber()
	_build_fusion_reactor()
	_build_cyan_coolant_tower()
	_build_foreground_catwalk()
	_build_detailed_robot()
	_build_human_commander()
	_attach_camera_to_active()
	_spawn_ambient_sparks()
	_spawn_drones()
	_setup_audio()
	_build_hud()

	_play_voice(wav_welcome, "Commander Elena: \"AXIM-OS fusion core stabilized. Watch the patrol drones!\"")
	capture_preview_path = OS.get_environment("BOLU_CAPTURE_PREVIEW")


func _make_mat(albedo: Color, metallic := 0.5, roughness := 0.4, emission := Color.BLACK, emission_energy := 0.0) -> StandardMaterial3D:
	var m := StandardMaterial3D.new()
	m.albedo_color = albedo
	m.metallic = metallic
	m.roughness = roughness
	if emission_energy > 0.0:
		m.emission_enabled = true
		m.emission = emission
		m.emission_energy_multiplier = emission_energy
	return m


func _add_box(parent: Node3D, size: Vector3, pos: Vector3, mat: Material, rot_deg := Vector3.ZERO, with_collision := false) -> MeshInstance3D:
	var mi := MeshInstance3D.new()
	var mesh := BoxMesh.new()
	mesh.size = size
	mi.mesh = mesh
	mi.material_override = mat
	mi.position = pos
	mi.rotation_degrees = rot_deg
	parent.add_child(mi)
	if with_collision:
		var sb := StaticBody3D.new()
		var cs := CollisionShape3D.new()
		var shape := BoxShape3D.new()
		shape.size = size
		cs.shape = shape
		sb.add_child(cs)
		mi.add_child(sb)
	return mi


func _add_cyl(parent: Node3D, radius: float, height: float, pos: Vector3, mat: Material, rot_deg := Vector3.ZERO) -> MeshInstance3D:
	var mi := MeshInstance3D.new()
	var mesh := CylinderMesh.new()
	mesh.top_radius = radius
	mesh.bottom_radius = radius
	mesh.height = height
	mesh.radial_segments = 24
	mi.mesh = mesh
	mi.material_override = mat
	mi.position = pos
	mi.rotation_degrees = rot_deg
	parent.add_child(mi)
	return mi


func _add_sphere(parent: Node3D, radius: float, pos: Vector3, mat: Material, scale_vec := Vector3.ONE) -> MeshInstance3D:
	var mi := MeshInstance3D.new()
	var sm := SphereMesh.new()
	sm.radius = radius
	sm.height = radius * 2.0
	mi.mesh = sm
	mi.material_override = mat
	mi.position = pos
	mi.scale = scale_vec
	parent.add_child(mi)
	return mi


func _load_wav(res_path: String, loop := false) -> AudioStreamWAV:
	var wav := AudioStreamWAV.new()
	var f := FileAccess.open(res_path, FileAccess.READ)
	if f == null or f.get_length() <= 44:
		return wav
	var bytes := f.get_buffer(f.get_length())
	# Locate "data" chunk in RIFF/WAVE
	var offset := 12
	var sample_rate := 22050
	var channels := 1
	while offset + 8 <= bytes.size():
		var chunk_id := bytes.slice(offset, offset + 4).get_string_from_ascii()
		var chunk_size := bytes.decode_u32(offset + 4)
		if chunk_id == "fmt ":
			channels = bytes.decode_u16(offset + 10)
			sample_rate = bytes.decode_u32(offset + 12)
		elif chunk_id == "data":
			wav.data = bytes.slice(offset + 8, mini(bytes.size(), offset + 8 + chunk_size))
			break
		offset += 8 + chunk_size + (chunk_size % 2)
	wav.format = AudioStreamWAV.FORMAT_16_BITS
	wav.mix_rate = sample_rate
	wav.stereo = channels == 2
	if loop:
		wav.loop_mode = AudioStreamWAV.LOOP_FORWARD
		wav.loop_begin = 0
		wav.loop_end = wav.data.size() / (2 * channels)
	return wav


func _setup_audio() -> void:
	sfx_hum = AudioStreamPlayer.new()
	sfx_hum.stream = _load_wav("res://assets/audio/reactor_hum.wav", true)
	sfx_hum.volume_db = -10.0
	add_child(sfx_hum)
	sfx_hum.play()

	sfx_shot = AudioStreamPlayer.new()
	sfx_shot.stream = _load_wav("res://assets/audio/plasma_shot.wav", false)
	sfx_shot.volume_db = -4.0
	add_child(sfx_shot)

	sfx_boom = AudioStreamPlayer.new()
	sfx_boom.stream = _load_wav("res://assets/audio/drone_explosion.wav", false)
	sfx_boom.volume_db = -2.0
	add_child(sfx_boom)

	voice_player = AudioStreamPlayer.new()
	voice_player.volume_db = 0.0
	add_child(voice_player)

	wav_welcome = _load_wav("res://assets/audio/voice_welcome.wav", false)
	wav_drone_down = _load_wav("res://assets/audio/voice_drone_down.wav", false)
	wav_swap = _load_wav("res://assets/audio/voice_swap.wav", false)


func _play_voice(stream: AudioStreamWAV, subtitle: String) -> void:
	if voice_player and stream and stream.data.size() > 0:
		voice_player.stream = stream
		voice_player.play()
	if subtitle_label:
		subtitle_label.text = subtitle
		subtitle_timer = 4.2


func _setup_environment() -> void:
	var we := WorldEnvironment.new()
	var env := Environment.new()
	env.background_mode = Environment.BG_COLOR
	env.background_color = Color(0.035, 0.025, 0.02)
	env.ambient_light_source = Environment.AMBIENT_SOURCE_COLOR
	env.ambient_light_color = Color(0.20, 0.16, 0.12)
	env.ambient_light_energy = 0.72
	env.tonemap_mode = Environment.TONE_MAPPER_ACES
	env.glow_enabled = true
	env.glow_intensity = 0.95
	env.glow_bloom = 0.38
	env.glow_hdr_threshold = 0.85
	env.fog_enabled = true
	env.fog_light_color = Color(0.16, 0.10, 0.05)
	env.fog_density = 0.013
	we.environment = env
	add_child(we)

	var dir_light := DirectionalLight3D.new()
	dir_light.light_color = Color(1.0, 0.82, 0.56)
	dir_light.light_energy = 0.65
	dir_light.rotation_degrees = Vector3(-55, 35, 0)
	dir_light.shadow_enabled = true
	add_child(dir_light)

	var probe := ReflectionProbe.new()
	probe.size = Vector3(44, 28, 44)
	probe.position = Vector3(0, 7, -6)
	probe.intensity = 1.15
	add_child(probe)


func _build_reactor_chamber() -> void:
	var steel_dark := _make_mat(Color(0.10, 0.10, 0.11), 0.78, 0.42)
	var wall_amber := _make_mat(Color(0.22, 0.13, 0.06), 0.65, 0.48)
	var strip_red := _make_mat(Color(0.45, 0.08, 0.06), 0.4, 0.5)
	var amber_light_strip := _make_mat(Color(1.0, 0.7, 0.25), 0.1, 0.2, Color(1.0, 0.65, 0.2), 3.2)

	_add_box(self, Vector3(46, 1, 46), Vector3(0, -6.5, -10), steel_dark, Vector3.ZERO, true)
	_add_box(self, Vector3(46, 26, 1.5), Vector3(0, 6, -24), wall_amber)
	_add_box(self, Vector3(46, 2.2, 1.8), Vector3(0, 4.5, -23.6), strip_red)
	_add_box(self, Vector3(1.5, 26, 46), Vector3(-20, 6, -6), wall_amber)
	_add_box(self, Vector3(1.5, 26, 46), Vector3(20, 6, -6), wall_amber)
	for z in [-20, -13, -6, 1]:
		_add_box(self, Vector3(42, 1.6, 1.4), Vector3(0, 17.5, z), steel_dark)
	for x in [-14, -7, 0, 7, 14]:
		_add_box(self, Vector3(1.2, 24, 1.8), Vector3(x, 6, -22.8), steel_dark)
	for x in [-9, 9]:
		_add_box(self, Vector3(3.5, 0.3, 1.0), Vector3(x, 12.5, -22.5), amber_light_strip)


func _build_fusion_reactor() -> void:
	var reactor_root := Node3D.new()
	reactor_root.position = Vector3(4.5, 4.2, -13.0)
	add_child(reactor_root)

	var gunmetal := _make_mat(Color(0.14, 0.13, 0.14), 0.85, 0.32)
	var brass := _make_mat(Color(0.68, 0.42, 0.12), 0.82, 0.35)
	var hazard_orange := _make_mat(Color(0.95, 0.42, 0.08), 0.3, 0.35, Color(1.0, 0.38, 0.05), 2.0)
	var core_mat := _make_mat(Color(1.0, 0.96, 0.72), 0.0, 0.1, Color(1.0, 0.86, 0.32), 6.8)
	var ring_mat := _make_mat(Color(1.0, 0.72, 0.2), 0.2, 0.2, Color(1.0, 0.65, 0.12), 3.6)

	reactor_core = _add_sphere(reactor_root, 2.05, Vector3.ZERO, core_mat)

	# Counter-rotating golden containment rings
	reactor_ring_a = MeshInstance3D.new()
	var t1 := TorusMesh.new()
	t1.inner_radius = 2.75
	t1.outer_radius = 2.95
	reactor_ring_a.mesh = t1
	reactor_ring_a.material_override = ring_mat
	reactor_root.add_child(reactor_ring_a)

	reactor_ring_b = MeshInstance3D.new()
	var t2 := TorusMesh.new()
	t2.inner_radius = 3.25
	t2.outer_radius = 3.42
	reactor_ring_b.mesh = t2
	reactor_ring_b.material_override = ring_mat
	reactor_ring_b.rotation_degrees = Vector3(65, 0, 30)
	reactor_root.add_child(reactor_ring_b)

	reactor_light = OmniLight3D.new()
	reactor_light.light_color = Color(1.0, 0.78, 0.30)
	reactor_light.light_energy = 12.0
	reactor_light.omni_range = 38.0
	reactor_light.omni_attenuation = 1.2
	reactor_light.shadow_enabled = true
	reactor_root.add_child(reactor_light)

	_add_cyl(reactor_root, 2.8, 3.2, Vector3(0, 6.2, 0), gunmetal)
	_add_cyl(reactor_root, 2.0, 1.4, Vector3(0, 4.2, 0), brass)
	_add_cyl(reactor_root, 3.6, 5.5, Vector3(0, -6.5, 0), gunmetal)
	_add_cyl(reactor_root, 2.1, 1.5, Vector3(0, -3.5, 0), brass)

	for rot in [Vector3(0, 0, -40), Vector3(0, 0, 40), Vector3(0, 0, -140), Vector3(0, 0, 140)]:
		var arm := Node3D.new()
		arm.rotation_degrees = rot
		reactor_root.add_child(arm)
		_add_box(arm, Vector3(2.2, 6.8, 2.2), Vector3(0, 6.2, 0), gunmetal)
		_add_box(arm, Vector3(2.4, 0.7, 2.4), Vector3(0, 3.6, 0), hazard_orange)
		_add_box(arm, Vector3(1.5, 1.6, 1.5), Vector3(0, 2.7, 0), brass)


func _build_cyan_coolant_tower() -> void:
	var tower := Node3D.new()
	tower.position = Vector3(-9.5, 0.0, -11.5)
	add_child(tower)

	var cyan_core := _make_mat(Color(0.35, 0.96, 1.0), 0.1, 0.15, Color(0.15, 0.92, 1.0), 5.2)
	var frame_teal := _make_mat(Color(0.14, 0.24, 0.28), 0.8, 0.35)
	var rail_gold := _make_mat(Color(0.52, 0.46, 0.18), 0.7, 0.4)

	_add_cyl(tower, 1.9, 20.0, Vector3(0, 6.5, 0), cyan_core)
	for i in range(6):
		var y := -1.5 + i * 3.1
		_add_cyl(tower, 2.35, 0.55, Vector3(0, y, 0), frame_teal)
		var deck := Node3D.new()
		deck.position = Vector3(0, y, 0)
		deck.rotation_degrees = Vector3(0, i * 42.0, 0)
		tower.add_child(deck)
		_add_box(deck, Vector3(4.2, 0.22, 1.8), Vector3(2.8, 0, 0), frame_teal)
		_add_box(deck, Vector3(4.2, 0.08, 0.08), Vector3(2.8, 0.95, 0.85), rail_gold)
		_add_box(deck, Vector3(4.2, 0.08, 0.08), Vector3(2.8, 0.95, -0.85), rail_gold)

	cyan_light = OmniLight3D.new()
	cyan_light.light_color = Color(0.20, 0.92, 1.0)
	cyan_light.light_energy = 7.8
	cyan_light.omni_range = 24.0
	cyan_light.position = Vector3(0, 7.5, 2.0)
	tower.add_child(cyan_light)


func _build_foreground_catwalk() -> void:
	var deck_mat := _make_mat(Color(0.12, 0.14, 0.18), 0.75, 0.38)
	var rail_mat := _make_mat(Color(0.25, 0.28, 0.32), 0.85, 0.3)
	var grid_glow := _make_mat(Color(0.32, 0.52, 1.0), 0.1, 0.2, Color(0.28, 0.48, 1.0), 2.4)

	_add_box(self, Vector3(18.0, 0.6, 10.0), Vector3(0, -0.3, 2.0), deck_mat, Vector3.ZERO, true)
	_add_box(self, Vector3(5.0, 0.5, 9.0), Vector3(0, -0.3, -6.5), deck_mat, Vector3.ZERO, true)

	for x in range(-8, 9, 2):
		_add_box(self, Vector3(0.03, 0.02, 9.6), Vector3(x, 0.02, 2.0), grid_glow)
	for z in range(-2, 7, 2):
		_add_box(self, Vector3(17.6, 0.02, 0.03), Vector3(0, 0.02, z), grid_glow)

	_add_box(self, Vector3(6.2, 0.12, 0.12), Vector3(-5.8, 1.05, -2.8), rail_mat)
	_add_box(self, Vector3(6.2, 0.12, 0.12), Vector3(5.8, 1.05, -2.8), rail_mat)
	for px in [-8.6, -5.8, -3.0, 3.0, 5.8, 8.6]:
		_add_box(self, Vector3(0.14, 1.1, 0.14), Vector3(px, 0.55, -2.8), rail_mat)


func _build_detailed_robot() -> void:
	robot_body = CharacterBody3D.new()
	robot_body.position = Vector3(-1.8, 0.1, 2.8)
	add_child(robot_body)

	var col := CollisionShape3D.new()
	var cap := CapsuleShape3D.new()
	cap.radius = 0.45
	cap.height = 1.9
	col.shape = cap
	col.position = Vector3(0, 0.95, 0)
	robot_body.add_child(col)

	var visual := Node3D.new()
	robot_body.add_child(visual)

	var armor_white := _make_mat(Color(0.90, 0.93, 0.96), 0.42, 0.22)
	var armor_trim := _make_mat(Color(0.95, 0.48, 0.12), 0.55, 0.30)
	var joint_dark := _make_mat(Color(0.11, 0.13, 0.16), 0.88, 0.30)
	var visor_cyan := _make_mat(Color(0.12, 0.92, 1.0), 0.1, 0.1, Color(0.15, 0.94, 1.0), 4.2)

	# Layered chest armor + glowing cyan arc core + waist piston
	_add_box(visual, Vector3(0.66, 0.54, 0.46), Vector3(0, 1.28, 0), armor_white)
	_add_box(visual, Vector3(0.50, 0.28, 0.36), Vector3(0, 0.94, 0), joint_dark)
	_add_box(visual, Vector3(0.58, 0.12, 0.48), Vector3(0, 1.50, 0), armor_trim)
	_add_sphere(visual, 0.11, Vector3(0, 1.30, -0.24), visor_cyan)

	# Thruster backpack with glowing blue jet nozzles
	_add_box(visual, Vector3(0.50, 0.56, 0.26), Vector3(0, 1.28, 0.30), joint_dark)
	_add_box(visual, Vector3(0.42, 0.18, 0.28), Vector3(0, 1.48, 0.31), armor_white)
	_add_cyl(visual, 0.08, 0.16, Vector3(-0.14, 0.98, 0.34), visor_cyan)
	_add_cyl(visual, 0.08, 0.16, Vector3(0.14, 0.98, 0.34), visor_cyan)

	# Sculpted helmet, visor & dual antennae
	_add_sphere(visual, 0.30, Vector3(0, 1.84, 0), armor_white, Vector3(1.0, 0.92, 1.05))
	_add_box(visual, Vector3(0.46, 0.16, 0.22), Vector3(0, 1.85, -0.22), visor_cyan)
	_add_cyl(visual, 0.025, 0.28, Vector3(-0.24, 2.08, 0.06), joint_dark, Vector3(0, 0, 15))
	_add_cyl(visual, 0.025, 0.28, Vector3(0.24, 2.08, 0.06), joint_dark, Vector3(0, 0, -15))

	# Layered shoulder pauldrons
	_add_box(visual, Vector3(0.28, 0.24, 0.32), Vector3(-0.48, 1.48, 0), armor_white, Vector3(0, 0, 14))
	_add_box(visual, Vector3(0.28, 0.24, 0.32), Vector3(0.48, 1.48, 0), armor_white, Vector3(0, 0, -14))
	_add_box(visual, Vector3(0.30, 0.07, 0.34), Vector3(-0.48, 1.56, 0), armor_trim, Vector3(0, 0, 14))
	_add_box(visual, Vector3(0.30, 0.07, 0.34), Vector3(0.48, 1.56, 0), armor_trim, Vector3(0, 0, -14))

	# Left arm & Right plasma rifle arm
	_add_box(visual, Vector3(0.20, 0.56, 0.20), Vector3(-0.48, 1.12, 0), armor_white, Vector3(0, 0, 8))
	var right_arm := Node3D.new()
	right_arm.position = Vector3(0.48, 1.38, 0)
	visual.add_child(right_arm)
	_add_box(right_arm, Vector3(0.22, 0.22, 0.58), Vector3(0, 0, -0.26), armor_white)
	_add_box(right_arm, Vector3(0.18, 0.20, 0.54), Vector3(0, 0.02, -0.76), joint_dark)
	_add_box(right_arm, Vector3(0.20, 0.06, 0.34), Vector3(0, 0.08, -0.76), visor_cyan)
	_add_cyl(right_arm, 0.07, 0.16, Vector3(0, 0.02, -1.06), visor_cyan, Vector3(90, 0, 0))

	# Articulated legs with knee guards
	var l_leg := Node3D.new()
	l_leg.position = Vector3(-0.21, 0.80, 0)
	visual.add_child(l_leg)
	_add_box(l_leg, Vector3(0.22, 0.78, 0.26), Vector3(0, -0.39, 0), armor_white)
	_add_box(l_leg, Vector3(0.24, 0.14, 0.12), Vector3(0, -0.36, -0.14), armor_trim)
	_add_box(l_leg, Vector3(0.25, 0.18, 0.40), Vector3(0, -0.72, -0.06), joint_dark)

	var r_leg := Node3D.new()
	r_leg.position = Vector3(0.21, 0.80, 0)
	visual.add_child(r_leg)
	_add_box(r_leg, Vector3(0.22, 0.78, 0.26), Vector3(0, -0.39, 0), armor_white)
	_add_box(r_leg, Vector3(0.24, 0.14, 0.12), Vector3(0, -0.36, -0.14), armor_trim)
	_add_box(r_leg, Vector3(0.25, 0.18, 0.40), Vector3(0, -0.72, -0.06), joint_dark)

	robot_rig = {"visual": visual, "left_leg": l_leg, "right_leg": r_leg, "right_arm": right_arm}


func _build_human_commander() -> void:
	# Human sci-fi engineer/commander ("Commander Elena") standing beside the robot
	human_body = CharacterBody3D.new()
	human_body.position = Vector3(1.8, 0.1, 2.4)
	add_child(human_body)

	var col := CollisionShape3D.new()
	var cap := CapsuleShape3D.new()
	cap.radius = 0.42
	cap.height = 1.82
	col.shape = cap
	col.position = Vector3(0, 0.91, 0)
	human_body.add_child(col)

	var visual := Node3D.new()
	human_body.add_child(visual)

	var skin := _make_mat(Color(0.84, 0.65, 0.52), 0.05, 0.65)
	var hair := _make_mat(Color(0.18, 0.11, 0.08), 0.1, 0.55)
	var suit_navy := _make_mat(Color(0.14, 0.20, 0.32), 0.25, 0.52)
	var jacket_amber := _make_mat(Color(0.86, 0.44, 0.14), 0.2, 0.45)
	var boots_dark := _make_mat(Color(0.10, 0.10, 0.12), 0.5, 0.45)
	var comms_cyan := _make_mat(Color(0.18, 0.95, 1.0), 0.1, 0.1, Color(0.15, 0.95, 1.0), 4.0)

	# Human tactical jacket & torso
	_add_box(visual, Vector3(0.50, 0.62, 0.30), Vector3(0, 1.18, 0), suit_navy)
	_add_box(visual, Vector3(0.54, 0.20, 0.33), Vector3(0, 1.38, 0), jacket_amber)
	_add_box(visual, Vector3(0.46, 0.12, 0.32), Vector3(0, 0.88, 0), boots_dark)
	# Neck & human head
	_add_cyl(visual, 0.09, 0.14, Vector3(0, 1.54, 0), skin)
	_add_sphere(visual, 0.21, Vector3(0, 1.74, 0), skin, Vector3(0.95, 1.08, 1.0))
	# Stylized hair + ponytail + glowing comms headset
	_add_sphere(visual, 0.22, Vector3(0, 1.80, 0.04), hair, Vector3(1.02, 0.95, 1.06))
	_add_sphere(visual, 0.11, Vector3(0, 1.72, 0.24), hair, Vector3(0.8, 1.3, 0.9))
	_add_box(visual, Vector3(0.06, 0.10, 0.12), Vector3(0.21, 1.74, -0.02), comms_cyan)
	# Eyes (subtle dark dots facing -Z)
	_add_sphere(visual, 0.028, Vector3(-0.07, 1.75, -0.19), boots_dark)
	_add_sphere(visual, 0.028, Vector3(0.07, 1.75, -0.19), boots_dark)

	# Arms (right arm holds compact plasma sidearm)
	_add_box(visual, Vector3(0.15, 0.54, 0.15), Vector3(-0.34, 1.16, 0), suit_navy, Vector3(0, 0, 8))
	_add_sphere(visual, 0.075, Vector3(-0.37, 0.87, 0), skin)

	var right_arm := Node3D.new()
	right_arm.position = Vector3(0.34, 1.36, 0)
	visual.add_child(right_arm)
	_add_box(right_arm, Vector3(0.15, 0.15, 0.50), Vector3(0, 0, -0.22), suit_navy)
	_add_sphere(right_arm, 0.07, Vector3(0, 0, -0.48), skin)
	_add_box(right_arm, Vector3(0.10, 0.14, 0.30), Vector3(0, 0.03, -0.64), boots_dark)
	_add_box(right_arm, Vector3(0.08, 0.04, 0.16), Vector3(0, 0.09, -0.66), comms_cyan)

	# Legs
	var l_leg := Node3D.new()
	l_leg.position = Vector3(-0.15, 0.80, 0)
	visual.add_child(l_leg)
	_add_box(l_leg, Vector3(0.17, 0.76, 0.19), Vector3(0, -0.38, 0), suit_navy)
	_add_box(l_leg, Vector3(0.19, 0.22, 0.30), Vector3(0, -0.69, -0.04), boots_dark)

	var r_leg := Node3D.new()
	r_leg.position = Vector3(0.15, 0.80, 0)
	visual.add_child(r_leg)
	_add_box(r_leg, Vector3(0.17, 0.76, 0.19), Vector3(0, -0.38, 0), suit_navy)
	_add_box(r_leg, Vector3(0.19, 0.22, 0.30), Vector3(0, -0.69, -0.04), boots_dark)

	human_rig = {"visual": visual, "left_leg": l_leg, "right_leg": r_leg, "right_arm": right_arm}


func _attach_camera_to_active() -> void:
	if cam_pivot == null:
		cam_pivot = Node3D.new()
		cam_pivot.position = Vector3(0.85, 1.9, 0.0)
		camera = Camera3D.new()
		camera.position = Vector3(0.55, 0.55, 4.3)
		camera.fov = 62.0
		camera.current = true
		cam_pivot.add_child(camera)

		muzzle_flash = OmniLight3D.new()
		muzzle_flash.light_color = Color(0.25, 0.95, 1.0)
		muzzle_flash.light_energy = 0.0
		muzzle_flash.omni_range = 8.0
		add_child(muzzle_flash)
	else:
		cam_pivot.get_parent().remove_child(cam_pivot)

	var target_body := human_body if active_is_human else robot_body
	target_body.add_child(cam_pivot)


func _spawn_ambient_sparks() -> void:
	var gold_spark := _make_mat(Color(1.0, 0.9, 0.4), 0.0, 0.1, Color(1.0, 0.78, 0.2), 6.0)
	var cyan_spark := _make_mat(Color(0.3, 0.98, 1.0), 0.0, 0.1, Color(0.2, 0.95, 1.0), 5.5)

	# 40 golden plasma sparks swirling around the fusion core
	for i in range(40):
		var s := _add_box(self, Vector3(0.08, 0.08, 0.08), Vector3(4.5, 4.2, -13.0), gold_spark)
		ambient_sparks.append({
			"node": s,
			"center": Vector3(4.5, 4.2, -13.0),
			"radius": randf_range(2.4, 5.2),
			"angle": randf_range(0.0, TAU),
			"speed": randf_range(0.6, 1.8),
			"y_off": randf_range(-2.8, 3.8),
			"rise": randf_range(0.6, 1.9),
		})

	# 26 cyan coolant sparks rising along the left cyan tower
	for i in range(26):
		var s := _add_box(self, Vector3(0.07, 0.16, 0.07), Vector3(-9.5, 2.0, -11.5), cyan_spark)
		ambient_sparks.append({
			"node": s,
			"center": Vector3(-9.5, 5.0, -11.5),
			"radius": randf_range(2.2, 3.6),
			"angle": randf_range(0.0, TAU),
			"speed": randf_range(-1.2, -0.4),
			"y_off": randf_range(-4.0, 8.0),
			"rise": randf_range(1.2, 2.5),
		})


func _spawn_explosion_burst(pos: Vector3) -> void:
	var burst_mat := _make_mat(Color(1.0, 0.65, 0.18), 0.0, 0.1, Color(1.0, 0.42, 0.08), 6.5)
	for i in range(16):
		var p := _add_box(self, Vector3(0.14, 0.14, 0.14), pos, burst_mat)
		var vel := Vector3(randf_range(-6.5, 6.5), randf_range(-2.5, 7.5), randf_range(-6.5, 6.5))
		burst_particles.append({"node": p, "vel": vel, "life": randf_range(0.35, 0.75)})


func _spawn_drones() -> void:
	var hull_mat := _make_mat(Color(0.20, 0.22, 0.26), 0.85, 0.25)
	var eye_mat := _make_mat(Color(1.0, 0.2, 0.3), 0.1, 0.1, Color(1.0, 0.18, 0.35), 4.8)

	for i in range(4):
		var d := Node3D.new()
		var angle := i * TAU / 4.0
		d.position = Vector3(cos(angle) * 6.5, 3.6 + (i % 2) * 1.4, -7.5 + sin(angle) * 3.5)
		add_child(d)
		_add_sphere(d, 0.52, Vector3.ZERO, hull_mat, Vector3(1.0, 0.75, 1.0))
		_add_box(d, Vector3(0.32, 0.16, 0.25), Vector3(0, 0, 0.42), eye_mat)
		drones.append({"node": d, "phase": angle})


func _build_hud() -> void:
	var cl := CanvasLayer.new()
	add_child(cl)

	var panel := PanelContainer.new()
	panel.position = Vector2(18, 18)
	panel.size = Vector2(820, 118)
	cl.add_child(panel)

	hud_label = Label.new()
	panel.add_child(hud_label)

	var sub_panel := PanelContainer.new()
	sub_panel.position = Vector2(280, 730)
	sub_panel.size = Vector2(880, 56)
	cl.add_child(sub_panel)

	subtitle_label = Label.new()
	subtitle_label.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	sub_panel.add_child(subtitle_label)

	_refresh_hud()


func _refresh_hud() -> void:
	var active_name := "Commander Elena (Human)" if active_is_human else "Unit-07 (Robot Armor)"
	var mode_str := "AUTO-PATROL" if autopilot_enabled else "MANUAL"
	hud_label.text = (
		"BOLU ENGINE 3D // %s\n" % AximRuntime.get_status_banner()
		+ "%s\n" % pipeline_summary
		+ "Active Unit: %s [%s] | Score: %d | Drones: %d\n" % [active_name, mode_str, score, drones.size()]
		+ "Controls: WASD Move | Space Jump | Click Shoot | [C] Swap Human/Robot | [P] Toggle Auto-Patrol | [V] Voice | [Tab] Mouse Look"
	)


func _input(event: InputEvent) -> void:
	if event is InputEventKey and event.pressed and not event.echo:
		if event.keycode == KEY_TAB:
			mouse_captured = !mouse_captured
			Input.mouse_mode = Input.MOUSE_MODE_CAPTURED if mouse_captured else Input.MOUSE_MODE_VISIBLE
		elif event.keycode == KEY_C:
			active_is_human = !active_is_human
			_attach_camera_to_active()
			_play_voice(wav_swap, "Commander Elena: \"Switching active field unit.\"")
			_refresh_hud()
		elif event.keycode == KEY_V:
			_play_voice(wav_welcome, "Commander Elena: \"AXIM-OS fusion core stabilized. Watch those patrol drones!\"")
		elif event.keycode == KEY_P:
			autopilot_enabled = !autopilot_enabled
			_refresh_hud()
	if event is InputEventMouseMotion and mouse_captured:
		yaw -= event.relative.x * 0.003
		pitch = clampf(pitch - event.relative.y * 0.003, -0.75, 0.45)
	if event is InputEventMouseButton and event.pressed and event.button_index == MOUSE_BUTTON_LEFT:
		_fire_plasma_bolt()


func _fire_plasma_bolt(shooter_rig: Dictionary = {}, target_pos: Vector3 = Vector3.ZERO) -> void:
	var rig := shooter_rig if not shooter_rig.is_empty() else (human_rig if active_is_human else robot_rig)
	var arm: Node3D = rig["right_arm"]
	var bolt := _add_sphere(self, 0.14, Vector3.ZERO, _make_mat(Color(0.3, 0.96, 1.0), 0.0, 0.1, Color(0.2, 0.94, 1.0), 6.5))
	var dir := (target_pos - arm.global_position).normalized() if target_pos != Vector3.ZERO else -camera.global_transform.basis.z.normalized()
	bolt.global_position = arm.global_position + dir * 0.95
	bolts.append({"node": bolt, "vel": dir * 30.0, "life": 2.4})

	if muzzle_flash:
		muzzle_flash.global_position = bolt.global_position
		muzzle_flash.light_energy = 8.0
		muzzle_timer = 0.07
	if sfx_shot:
		sfx_shot.play()


func _animate_character(body: CharacterBody3D, rig: Dictionary, move_vec: Vector3, delta: float) -> void:
	var visual: Node3D = rig["visual"]
	var l_leg: Node3D = rig["left_leg"]
	var r_leg: Node3D = rig["right_leg"]
	var r_arm: Node3D = rig["right_arm"]
	if move_vec.length() > 0.1:
		visual.rotation.y = lerp_angle(visual.rotation.y, atan2(-move_vec.x, -move_vec.z), delta * 10.0)
		var swing := sin(time_acc * 11.5) * 0.55
		l_leg.rotation.x = swing
		r_leg.rotation.x = -swing
		visual.position.y = absf(sin(time_acc * 11.5)) * 0.07
		r_arm.rotation.x = sin(time_acc * 5.5) * 0.12
	else:
		l_leg.rotation.x = lerpf(l_leg.rotation.x, 0.0, delta * 8.0)
		r_leg.rotation.x = lerpf(r_leg.rotation.x, 0.0, delta * 8.0)
		visual.position.y = sin(time_acc * 2.8) * 0.025


func _step_patrol_velocity(body: CharacterBody3D, wp_idx: int, speed: float) -> Dictionary:
	var target := patrol_waypoints[wp_idx]
	var diff := target - body.global_position
	diff.y = 0.0
	if diff.length() < 0.85:
		wp_idx = (wp_idx + 1) % patrol_waypoints.size()
		target = patrol_waypoints[wp_idx]
		diff = target - body.global_position
		diff.y = 0.0
	var dir := diff.normalized() if diff.length() > 0.05 else Vector3.ZERO
	return {"vel": dir * speed, "dir": dir, "wp_idx": wp_idx}


func _physics_process(delta: float) -> void:
	time_acc += delta

	# Reactor & containment rings animation
	reactor_core.scale = Vector3.ONE * (1.0 + sin(time_acc * 3.4) * 0.08)
	reactor_ring_a.rotation_degrees += Vector3(18, 42, 12) * delta
	reactor_ring_b.rotation_degrees += Vector3(-28, -32, 24) * delta
	reactor_light.light_energy = 11.5 + sin(time_acc * 4.5) * 1.5
	cyan_light.light_energy = 7.4 + cos(time_acc * 2.4) * 0.8

	if muzzle_timer > 0.0:
		muzzle_timer -= delta
		if muzzle_timer <= 0.0 and muzzle_flash:
			muzzle_flash.light_energy = 0.0

	if subtitle_timer > 0.0:
		subtitle_timer -= delta
		if subtitle_timer <= 0.0 and subtitle_label:
			subtitle_label.text = ""

	# Camera & active character control (manual WASD takes over immediately; auto-patrol runs when idle)
	var in_dir := Vector2.ZERO
	if Input.is_key_pressed(KEY_W) or Input.is_key_pressed(KEY_UP): in_dir.y -= 1
	if Input.is_key_pressed(KEY_S) or Input.is_key_pressed(KEY_DOWN): in_dir.y += 1
	if Input.is_key_pressed(KEY_A) or Input.is_key_pressed(KEY_LEFT): in_dir.x -= 1
	if Input.is_key_pressed(KEY_D) or Input.is_key_pressed(KEY_RIGHT): in_dir.x += 1

	var has_manual_input := in_dir.length() > 0.0 or Input.is_key_pressed(KEY_SPACE)
	if has_manual_input:
		manual_idle_timer = 0.0
	else:
		manual_idle_timer += delta

	var use_auto_for_active := autopilot_enabled and (manual_idle_timer > 1.5 or time_acc < 1.5)
	if use_auto_for_active and not mouse_captured:
		yaw = -0.15 + sin(time_acc * 0.35) * 0.28
	cam_pivot.rotation = Vector3(pitch, yaw, 0)

	var active_body := human_body if active_is_human else robot_body
	var active_rig := human_rig if active_is_human else robot_rig
	var companion_body := robot_body if active_is_human else human_body
	var companion_rig := robot_rig if active_is_human else human_rig

	var move_vec := Vector3.ZERO
	if use_auto_for_active:
		var wp_i := human_wp_idx if active_is_human else robot_wp_idx
		var step := _step_patrol_velocity(active_body, wp_i, 4.4)
		if active_is_human:
			human_wp_idx = step["wp_idx"]
		else:
			robot_wp_idx = step["wp_idx"]
		active_body.velocity.x = step["vel"].x
		active_body.velocity.z = step["vel"].z
		move_vec = step["dir"]
	else:
		var cam_basis := Basis(Vector3.UP, yaw)
		move_vec = (cam_basis * Vector3(in_dir.x, 0, in_dir.y)).normalized()
		active_body.velocity.x = move_vec.x * MOVE_SPEED
		active_body.velocity.z = move_vec.z * MOVE_SPEED

	if not active_body.is_on_floor():
		active_body.velocity.y -= GRAVITY * delta
	elif Input.is_key_pressed(KEY_SPACE):
		active_body.velocity.y = JUMP_VEL
	active_body.move_and_slide()
	_animate_character(active_body, active_rig, move_vec, delta)

	# Companion actively patrols its own tactical route on the catwalk & bridge
	var comp_wp_i := robot_wp_idx if active_is_human else human_wp_idx
	var comp_step := _step_patrol_velocity(companion_body, comp_wp_i, 4.1)
	if active_is_human:
		robot_wp_idx = comp_step["wp_idx"]
	else:
		human_wp_idx = comp_step["wp_idx"]
	companion_body.velocity.x = comp_step["vel"].x
	companion_body.velocity.z = comp_step["vel"].z
	if not companion_body.is_on_floor():
		companion_body.velocity.y -= GRAVITY * delta
	companion_body.move_and_slide()
	_animate_character(companion_body, companion_rig, comp_step["dir"], delta)

	# Autonomous combat engagement against orbiting drones during patrol
	if autopilot_enabled and not drones.is_empty():
		auto_fire_cooldown -= delta
		if auto_fire_cooldown <= 0.0:
			auto_fire_cooldown = randf_range(1.3, 2.2)
			var target_drone: Node3D = drones[0]["node"]
			var shooter := active_rig if (randi() % 2 == 0) else companion_rig
			_fire_plasma_bolt(shooter, target_drone.global_position)

	# Animate swirling reactor & coolant sparks
	for sp in ambient_sparks:
		sp["angle"] += sp["speed"] * delta
		sp["y_off"] += sp["rise"] * delta
		if sp["y_off"] > 6.5:
			sp["y_off"] = -3.2
		var c: Vector3 = sp["center"]
		var r: float = sp["radius"]
		var a: float = sp["angle"]
		var n: Node3D = sp["node"]
		n.position = Vector3(c.x + cos(a) * r, c.y + sp["y_off"], c.z + sin(a) * r)

	# Animate explosion burst particles
	var keep_bursts: Array[Dictionary] = []
	for bp in burst_particles:
		var bn: Node3D = bp["node"]
		bp["vel"].y -= 12.0 * delta
		bn.position += bp["vel"] * delta
		bp["life"] -= delta
		if bp["life"] <= 0.0:
			bn.queue_free()
		else:
			bn.scale = Vector3.ONE * clampf(bp["life"] * 2.0, 0.05, 1.0)
			keep_bursts.append(bp)
	burst_particles = keep_bursts

	# Patrol drones
	for d in drones:
		var node: Node3D = d["node"]
		var ph: float = d["phase"] + time_acc * 0.9
		node.position.x = cos(ph) * 6.5
		node.position.y = 3.8 + sin(ph * 2.0) * 0.8
		node.look_at(active_body.global_position + Vector3(0, 1.2, 0), Vector3.UP)

	# Plasma bolts & drone hits
	var keep_bolts: Array[Dictionary] = []
	for b in bolts:
		var bn: Node3D = b["node"]
		bn.global_position += b["vel"] * delta
		b["life"] -= delta
		var hit := false
		for i in range(drones.size() - 1, -1, -1):
			var dn: Node3D = drones[i]["node"]
			if bn.global_position.distance_to(dn.global_position) < 0.95:
				hit = true
				score += 100
				_spawn_explosion_burst(dn.global_position)
				if sfx_boom:
					sfx_boom.play()
				_play_voice(wav_drone_down, "Commander Elena: \"Drone neutralized. Tactical pattern saved to AXIM memory.\"")
				if npc_memory:
					npc_memory.store("reactor_ai", "Drone hit at %s" % str(dn.global_position), PackedFloat32Array([dn.global_position.x * 0.1, dn.global_position.y * 0.1, dn.global_position.z * 0.1, 1.0]))
				dn.queue_free()
				drones.remove_at(i)
				_refresh_hud()
				break
		if hit or b["life"] <= 0.0:
			bn.queue_free()
		else:
			keep_bolts.append(b)
	bolts = keep_bolts
	if drones.is_empty():
		_spawn_drones()
		_refresh_hud()

	if not capture_preview_path.is_empty():
		frame_counter += 1
		if frame_counter == 45:
			var img := get_viewport().get_texture().get_image()
			if img:
				img.save_png(capture_preview_path)
			get_tree().quit()
