extends Node3D

## Reactor Core 3D — Bolu Engine (AXIM-OS Exclusive)
## Procedural 3D PBR Sci-Fi Reactor Room inspired by high-end 3D engine showcases:
##   - Articulated white/chrome third-person Robot with plasma blaster (WASD + Mouse + Click + Space)
##   - Towering glowing cyan Coolant Column with multi-tier catwalks on the left
##   - Giant golden Fusion Reactor Core suspended between 4 angled industrial clamp arms
##   - Metallic catwalk deck with guardrails, dark industrial bulkheads, ReflectionProbe & Bloom/Glow
##   - Hovering Security Drones powered by AXIM-OS AximNPCMemory

var player_root: CharacterBody3D
var robot_visual: Node3D
var left_leg: Node3D
var right_leg: Node3D
var right_arm: Node3D
var cam_pivot: Node3D
var camera: Camera3D

var reactor_core: MeshInstance3D
var reactor_light: OmniLight3D
var cyan_light: OmniLight3D

var drones: Array[Dictionary] = []
var bolts: Array[Dictionary] = []
var score := 0
var time_acc := 0.0
var yaw := -0.15
var pitch := -0.18
var mouse_captured := false

var hud_label: Label
var npc_memory: AximNPCMemory

const MOVE_SPEED := 7.5
const JUMP_VEL := 6.8
const GRAVITY := 18.0


func _ready() -> void:
	# Verify AXIM-OS runtime
	assert(AximRuntime.is_verified(), "Bolu Engine requires verified AXIM-OS runtime")

	npc_memory = AximNPCMemory.new()
	npc_memory.open(ProjectSettings.globalize_path("user://reactor_3d_memory.json"))

	_setup_environment()
	_build_reactor_chamber()
	_build_fusion_reactor()
	_build_cyan_coolant_tower()
	_build_foreground_catwalk()
	_build_player_robot()
	_spawn_drones()
	_build_hud()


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


func _setup_environment() -> void:
	var we := WorldEnvironment.new()
	var env := Environment.new()
	env.background_mode = Environment.BG_COLOR
	env.background_color = Color(0.035, 0.025, 0.02)
	env.ambient_light_source = Environment.AMBIENT_SOURCE_COLOR
	env.ambient_light_color = Color(0.18, 0.14, 0.10)
	env.ambient_light_energy = 0.65
	env.tonemap_mode = Environment.TONE_MAPPER_ACES
	env.glow_enabled = true
	env.glow_intensity = 0.9
	env.glow_bloom = 0.35
	env.glow_hdr_threshold = 0.85
	env.fog_enabled = true
	env.fog_light_color = Color(0.16, 0.10, 0.05)
	env.fog_density = 0.014
	we.environment = env
	add_child(we)

	# Warm overhead industrial fill
	var dir_light := DirectionalLight3D.new()
	dir_light.light_color = Color(1.0, 0.78, 0.48)
	dir_light.light_energy = 0.55
	dir_light.rotation_degrees = Vector3(-55, 35, 0)
	dir_light.shadow_enabled = true
	add_child(dir_light)

	# ReflectionProbe for metallic PBR specular highlights
	var probe := ReflectionProbe.new()
	probe.size = Vector3(44, 28, 44)
	probe.position = Vector3(0, 7, -6)
	probe.intensity = 1.1
	add_child(probe)


func _build_reactor_chamber() -> void:
	var steel_dark := _make_mat(Color(0.10, 0.10, 0.11), 0.78, 0.42)
	var wall_amber := _make_mat(Color(0.22, 0.13, 0.06), 0.65, 0.48)
	var strip_red := _make_mat(Color(0.45, 0.08, 0.06), 0.4, 0.5)
	var amber_light_strip := _make_mat(Color(1.0, 0.7, 0.25), 0.1, 0.2, Color(1.0, 0.65, 0.2), 3.0)

	# Deep lower pit floor
	_add_box(self, Vector3(46, 1, 46), Vector3(0, -6.5, -10), steel_dark, Vector3.ZERO, true)
	# Back & side industrial bulkhead walls
	_add_box(self, Vector3(46, 26, 1.5), Vector3(0, 6, -24), wall_amber)
	_add_box(self, Vector3(46, 2.2, 1.8), Vector3(0, 4.5, -23.6), strip_red)
	_add_box(self, Vector3(1.5, 26, 46), Vector3(-20, 6, -6), wall_amber)
	_add_box(self, Vector3(1.5, 26, 46), Vector3(20, 6, -6), wall_amber)
	# Ceiling ribs
	for z in [-20, -13, -6, 1]:
		_add_box(self, Vector3(42, 1.6, 1.4), Vector3(0, 17.5, z), steel_dark)
	# Vertical rib buttresses along back wall
	for x in [-14, -7, 0, 7, 14]:
		_add_box(self, Vector3(1.2, 24, 1.8), Vector3(x, 6, -22.8), steel_dark)
	# Glowing amber ceiling vents
	for x in [-9, 9]:
		_add_box(self, Vector3(3.5, 0.3, 1.0), Vector3(x, 12.5, -22.5), amber_light_strip)


func _build_fusion_reactor() -> void:
	var reactor_root := Node3D.new()
	reactor_root.position = Vector3(4.5, 4.2, -13.0)
	add_child(reactor_root)

	var gunmetal := _make_mat(Color(0.14, 0.13, 0.14), 0.85, 0.32)
	var brass := _make_mat(Color(0.68, 0.42, 0.12), 0.82, 0.35)
	var hazard_orange := _make_mat(Color(0.95, 0.42, 0.08), 0.3, 0.35, Color(1.0, 0.38, 0.05), 1.8)
	var core_mat := _make_mat(Color(1.0, 0.96, 0.72), 0.0, 0.1, Color(1.0, 0.86, 0.32), 6.5)

	# Glowing yellow-gold fusion plasma sphere
	reactor_core = MeshInstance3D.new()
	var sphere := SphereMesh.new()
	sphere.radius = 2.05
	sphere.height = 4.1
	sphere.radial_segments = 36
	sphere.rings = 24
	reactor_core.mesh = sphere
	reactor_core.material_override = core_mat
	reactor_root.add_child(reactor_core)

	# Intense warm golden core light
	reactor_light = OmniLight3D.new()
	reactor_light.light_color = Color(1.0, 0.78, 0.30)
	reactor_light.light_energy = 11.5
	reactor_light.omni_range = 36.0
	reactor_light.omni_attenuation = 1.2
	reactor_light.shadow_enabled = true
	reactor_root.add_child(reactor_light)

	# Upper emitter crown
	_add_cyl(reactor_root, 2.8, 3.2, Vector3(0, 6.2, 0), gunmetal)
	_add_cyl(reactor_root, 2.0, 1.4, Vector3(0, 4.2, 0), brass)
	# Lower pedestal
	_add_cyl(reactor_root, 3.6, 5.5, Vector3(0, -6.5, 0), gunmetal)
	_add_cyl(reactor_root, 2.1, 1.5, Vector3(0, -3.5, 0), brass)

	# 4 Massive angled mechanical clamp arms gripping the plasma sphere
	var arm_angles := [
		Vector3(0, 0, -40),   # Top-right
		Vector3(0, 0, 40),    # Top-left
		Vector3(0, 0, -140),  # Bottom-right
		Vector3(0, 0, 140),   # Bottom-left
	]
	for rot in arm_angles:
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

	var cyan_core := _make_mat(Color(0.35, 0.96, 1.0), 0.1, 0.15, Color(0.15, 0.92, 1.0), 5.0)
	var frame_teal := _make_mat(Color(0.14, 0.24, 0.28), 0.8, 0.35)
	var rail_gold := _make_mat(Color(0.52, 0.46, 0.18), 0.7, 0.4)

	# Tall glowing cyan reactor column
	_add_cyl(tower, 1.9, 20.0, Vector3(0, 6.5, 0), cyan_core)
	# Structural dark rings & multi-tier spiral catwalk platforms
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
	cyan_light.light_energy = 7.5
	cyan_light.omni_range = 24.0
	cyan_light.position = Vector3(0, 7.5, 2.0)
	tower.add_child(cyan_light)


func _build_foreground_catwalk() -> void:
	var deck_mat := _make_mat(Color(0.12, 0.14, 0.18), 0.75, 0.38)
	var rail_mat := _make_mat(Color(0.25, 0.28, 0.32), 0.85, 0.3)
	var grid_glow := _make_mat(Color(0.32, 0.52, 1.0), 0.1, 0.2, Color(0.28, 0.48, 1.0), 2.4)

	# Main playable catwalk platform
	_add_box(self, Vector3(18.0, 0.6, 10.0), Vector3(0, -0.3, 2.0), deck_mat, Vector3.ZERO, true)
	# Bridge extending toward reactor
	_add_box(self, Vector3(5.0, 0.5, 9.0), Vector3(0, -0.3, -6.5), deck_mat, Vector3.ZERO, true)

	# Glowing sci-fi floor grid lines on the foreground deck
	for x in range(-8, 9, 2):
		_add_box(self, Vector3(0.03, 0.02, 9.6), Vector3(x, 0.02, 2.0), grid_glow)
	for z in range(-2, 7, 2):
		_add_box(self, Vector3(17.6, 0.02, 0.03), Vector3(0, 0.02, z), grid_glow)

	# Safety guardrails along front edges
	_add_box(self, Vector3(6.2, 0.12, 0.12), Vector3(-5.8, 1.05, -2.8), rail_mat)
	_add_box(self, Vector3(6.2, 0.12, 0.12), Vector3(5.8, 1.05, -2.8), rail_mat)
	for px in [-8.6, -5.8, -3.0, 3.0, 5.8, 8.6]:
		_add_box(self, Vector3(0.14, 1.1, 0.14), Vector3(px, 0.55, -2.8), rail_mat)


func _build_player_robot() -> void:
	player_root = CharacterBody3D.new()
	player_root.position = Vector3(-1.8, 0.1, 2.8)
	add_child(player_root)

	var col := CollisionShape3D.new()
	var cap := CapsuleShape3D.new()
	cap.radius = 0.45
	cap.height = 1.9
	col.shape = cap
	col.position = Vector3(0, 0.95, 0)
	player_root.add_child(col)

	robot_visual = Node3D.new()
	player_root.add_child(robot_visual)

	var armor_white := _make_mat(Color(0.88, 0.91, 0.94), 0.35, 0.25)
	var joint_dark := _make_mat(Color(0.12, 0.14, 0.17), 0.85, 0.35)
	var visor_cyan := _make_mat(Color(0.12, 0.85, 1.0), 0.1, 0.1, Color(0.15, 0.9, 1.0), 3.8)

	# Torso & backpack
	_add_box(robot_visual, Vector3(0.62, 0.72, 0.42), Vector3(0, 1.18, 0), armor_white)
	_add_box(robot_visual, Vector3(0.46, 0.52, 0.22), Vector3(0, 1.20, 0.28), joint_dark)
	# Rounded sci-fi robot head & visor
	var head := MeshInstance3D.new()
	var hm := SphereMesh.new()
	hm.radius = 0.32
	hm.height = 0.56
	head.mesh = hm
	head.material_override = armor_white
	head.position = Vector3(0, 1.82, 0)
	robot_visual.add_child(head)
	_add_box(robot_visual, Vector3(0.44, 0.16, 0.20), Vector3(0, 1.84, -0.22), visor_cyan)

	# Arms (right arm aims plasma blaster forward)
	_add_box(robot_visual, Vector3(0.22, 0.58, 0.22), Vector3(-0.46, 1.16, 0), armor_white, Vector3(0, 0, 10))
	right_arm = Node3D.new()
	right_arm.position = Vector3(0.46, 1.38, 0)
	robot_visual.add_child(right_arm)
	_add_box(right_arm, Vector3(0.22, 0.22, 0.62), Vector3(0, 0, -0.28), armor_white)
	_add_box(right_arm, Vector3(0.16, 0.16, 0.38), Vector3(0, 0.02, -0.68), joint_dark)
	_add_box(right_arm, Vector3(0.10, 0.10, 0.10), Vector3(0, 0.02, -0.88), visor_cyan)

	# Legs
	left_leg = Node3D.new()
	left_leg.position = Vector3(-0.20, 0.80, 0)
	robot_visual.add_child(left_leg)
	_add_box(left_leg, Vector3(0.22, 0.78, 0.26), Vector3(0, -0.39, 0), armor_white)
	_add_box(left_leg, Vector3(0.24, 0.18, 0.38), Vector3(0, -0.72, -0.06), joint_dark)

	right_leg = Node3D.new()
	right_leg.position = Vector3(0.20, 0.80, 0)
	robot_visual.add_child(right_leg)
	_add_box(right_leg, Vector3(0.22, 0.78, 0.26), Vector3(0, -0.39, 0), armor_white)
	_add_box(right_leg, Vector3(0.24, 0.18, 0.38), Vector3(0, -0.72, -0.06), joint_dark)

	# Third-person over-the-shoulder camera matching the reference framing
	cam_pivot = Node3D.new()
	cam_pivot.position = Vector3(0.8, 1.9, 0.0)
	player_root.add_child(cam_pivot)

	camera = Camera3D.new()
	camera.position = Vector3(0.5, 0.55, 4.2)
	camera.fov = 62.0
	camera.current = true
	cam_pivot.add_child(camera)


func _spawn_drones() -> void:
	var hull_mat := _make_mat(Color(0.20, 0.22, 0.26), 0.85, 0.25)
	var eye_mat := _make_mat(Color(1.0, 0.2, 0.3), 0.1, 0.1, Color(1.0, 0.18, 0.35), 4.5)

	for i in range(4):
		var d := Node3D.new()
		var angle := i * TAU / 4.0
		d.position = Vector3(cos(angle) * 6.5, 3.6 + (i % 2) * 1.4, -7.5 + sin(angle) * 3.5)
		add_child(d)
		var body := MeshInstance3D.new()
		var sm := SphereMesh.new()
		sm.radius = 0.52
		sm.height = 0.75
		body.mesh = sm
		body.material_override = hull_mat
		d.add_child(body)
		_add_box(d, Vector3(0.32, 0.16, 0.25), Vector3(0, 0, 0.42), eye_mat)
		drones.append({"node": d, "phase": angle, "hp": 2})


func _build_hud() -> void:
	var cl := CanvasLayer.new()
	add_child(cl)
	var panel := PanelContainer.new()
	panel.position = Vector2(18, 18)
	panel.size = Vector2(680, 96)
	cl.add_child(panel)

	hud_label = Label.new()
	panel.add_child(hud_label)
	_refresh_hud()


func _refresh_hud() -> void:
	hud_label.text = (
		"BOLU ENGINE 3D // %s\n" % AximRuntime.get_status_banner()
		+ "Score: %d | Active Drones: %d | Controls: WASD Move | Space Jump | Click Shoot | Tab Toggle Mouse Look" % [score, drones.size()]
	)


func _input(event: InputEvent) -> void:
	if event is InputEventKey and event.pressed and event.keycode == KEY_TAB:
		mouse_captured = !mouse_captured
		Input.mouse_mode = Input.MOUSE_MODE_CAPTURED if mouse_captured else Input.MOUSE_MODE_VISIBLE
	if event is InputEventMouseMotion and mouse_captured:
		yaw -= event.relative.x * 0.003
		pitch = clampf(pitch - event.relative.y * 0.003, -0.75, 0.45)
	if event is InputEventMouseButton and event.pressed and event.button_index == MOUSE_BUTTON_LEFT:
		_fire_plasma_bolt()


func _fire_plasma_bolt() -> void:
	var bolt := MeshInstance3D.new()
	var sm := SphereMesh.new()
	sm.radius = 0.14
	sm.height = 0.28
	bolt.mesh = sm
	bolt.material_override = _make_mat(Color(0.3, 0.95, 1.0), 0.0, 0.1, Color(0.2, 0.92, 1.0), 6.0)
	var origin := right_arm.global_position + (-camera.global_transform.basis.z * 0.9)
	bolt.global_position = origin
	add_child(bolt)
	var dir := -camera.global_transform.basis.z.normalized()
	bolts.append({"node": bolt, "vel": dir * 28.0, "life": 2.5})


func _physics_process(delta: float) -> void:
	time_acc += delta

	# Pulse reactor & cyan tower lighting
	var pulse := 1.0 + sin(time_acc * 3.2) * 0.08
	reactor_core.scale = Vector3.ONE * pulse
	reactor_light.light_energy = 11.0 + sin(time_acc * 4.5) * 1.4
	cyan_light.light_energy = 7.2 + cos(time_acc * 2.4) * 0.7

	# Camera orbit
	cam_pivot.rotation = Vector3(pitch, yaw, 0)

	# Player WASD movement relative to camera yaw
	var in_dir := Vector2.ZERO
	if Input.is_key_pressed(KEY_W) or Input.is_key_pressed(KEY_UP): in_dir.y -= 1
	if Input.is_key_pressed(KEY_S) or Input.is_key_pressed(KEY_DOWN): in_dir.y += 1
	if Input.is_key_pressed(KEY_A) or Input.is_key_pressed(KEY_LEFT): in_dir.x -= 1
	if Input.is_key_pressed(KEY_D) or Input.is_key_pressed(KEY_RIGHT): in_dir.x += 1

	var cam_basis := Basis(Vector3.UP, yaw)
	var move_vec := (cam_basis * Vector3(in_dir.x, 0, in_dir.y)).normalized()

	player_root.velocity.x = move_vec.x * MOVE_SPEED
	player_root.velocity.z = move_vec.z * MOVE_SPEED
	if not player_root.is_on_floor():
		player_root.velocity.y -= GRAVITY * delta
	elif Input.is_key_pressed(KEY_SPACE):
		player_root.velocity.y = JUMP_VEL

	player_root.move_and_slide()

	# Simple leg stride & torso facing animation
	if move_vec.length() > 0.1:
		robot_visual.rotation.y = lerp_angle(robot_visual.rotation.y, atan2(-move_vec.x, -move_vec.z), delta * 10.0)
		var swing := sin(time_acc * 11.0) * 0.45
		left_leg.rotation.x = swing
		right_leg.rotation.x = -swing
	else:
		left_leg.rotation.x = lerpf(left_leg.rotation.x, 0.0, delta * 8.0)
		right_leg.rotation.x = lerpf(right_leg.rotation.x, 0.0, delta * 8.0)

	# Update patrol drones
	for d in drones:
		var node: Node3D = d["node"]
		var ph: float = d["phase"] + time_acc * 0.9
		node.position.x = cos(ph) * 6.5
		node.position.y = 3.8 + sin(ph * 2.0) * 0.8
		node.look_at(player_root.global_position + Vector3(0, 1.2, 0), Vector3.UP)

	# Update plasma bolts & hit detection
	var keep_bolts: Array[Dictionary] = []
	for b in bolts:
		var bn: Node3D = b["node"]
		bn.global_position += b["vel"] * delta
		b["life"] -= delta
		var hit := false
		for i in range(drones.size() - 1, -1, -1):
			var dn: Node3D = drones[i]["node"]
			if bn.global_position.distance_to(dn.global_position) < 0.85:
				hit = true
				score += 100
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
