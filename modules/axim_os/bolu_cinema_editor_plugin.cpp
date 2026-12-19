#ifdef TOOLS_ENABLED

#include "bolu_cinema_editor_plugin.h"

#include "core/config/project_settings.h"
#include "core/io/dir_access.h"
#include "core/io/file_access.h"
#include "core/io/image.h"
#include "core/io/json.h"
#include "core/object/callable_mp.h"
#include "core/os/os.h"
#include "editor/editor_main_screen.h"
#include "editor/editor_node.h"
#include "editor/editor_string_names.h"
#include "editor/file_system/editor_file_system.h"
#include "editor/gui/editor_file_dialog.h"
#include "editor/settings/editor_settings.h"
#include "editor/themes/editor_scale.h"
#include "scene/3d/camera_3d.h"
#include "scene/animation/animation_player.h"
#include "scene/audio/audio_stream_player.h"
#include "scene/gui/box_container.h"
#include "scene/gui/button.h"
#include "scene/gui/check_box.h"
#include "scene/gui/item_list.h"
#include "scene/gui/label.h"
#include "scene/gui/line_edit.h"
#include "scene/gui/option_button.h"
#include "scene/gui/rich_text_label.h"
#include "scene/gui/scroll_container.h"
#include "scene/gui/separator.h"
#include "scene/gui/slider.h"
#include "scene/gui/spin_box.h"
#include "scene/gui/split_container.h"
#include "scene/gui/tab_container.h"
#include "scene/gui/text_edit.h"
#include "scene/gui/texture_rect.h"
#include "scene/gui/tree.h"
#include "scene/main/canvas_layer.h"
#include "scene/main/timer.h"
#include "scene/resources/animation.h"
#include "scene/resources/animation_library.h"
#include "scene/resources/image_texture.h"
#include "servers/audio/audio_server.h"
#include "servers/audio/audio_stream.h"

static const char *SAMPLE_SCREENPLAY =
		"TITLE: REACTOR AWAKENING\n"
		"CREDIT: Written in Bólú Cinema Studio\n\n"
		"INT. FUSION REACTOR CHAMBER - NIGHT\n"
		"WIDE ESTABLISHING SHOT. Golden plasma pulses inside the containment core. Cyan coolant towers hum.\n\n"
		"COMMANDER ELENA\n"
		"(calm, resolute)\n"
		"Unit Seven, stabilize the magnetic rings before the surge peaks.\n\n"
		"CUT TO:\n\n"
		"INT. REACTOR CATWALK - CONTINUOUS\n"
		"MEDIUM SHOT. Unit-07 Robot pivots toward the blazing core, chrome armor catching warm gold reflections.\n\n"
		"UNIT-07\n"
		"Acknowledged, Commander. Engaging AXIM harmonic dampening.\n\n"
		"CUT TO:\n\n"
		"EXT. UPPER OBSERVATION DECK - MOMENTS LATER\n"
		"CLOSE-UP. Sparks cascade safely across the floor as the core locks into steady golden resonance.\n\n"
		"COMMANDER ELENA\n"
		"That's it. Power grid nominal. Welcome to Bólú.\n";

void BoluCinemaEditorPlugin::_log(const String &p_msg) {
	if (!cinema_log) {
		return;
	}
	cinema_log->append_text(p_msg + "\n");
	cinema_log->scroll_to_line(cinema_log->get_line_count() - 1);
}

String BoluCinemaEditorPlugin::_ensure_cinema_subdir(const String &p_sub) const {
	const String root = ProjectSettings::get_singleton()->globalize_path("res://cinema");
	const String target = p_sub.is_empty() ? root : root.path_join(p_sub);
	DirAccess::make_dir_recursive_absolute(target);
	return target;
}

String BoluCinemaEditorPlugin::_resolve_ffmpeg() const {
	if (EditorSettings::get_singleton() && EditorSettings::get_singleton()->has_setting("bolu/cinema/ffmpeg_path")) {
		String custom = String(EditorSettings::get_singleton()->get_setting("bolu/cinema/ffmpeg_path")).strip_edges();
		if (!custom.is_empty() && FileAccess::exists(custom)) {
			return custom;
		}
	}
	Vector<String> candidates;
	candidates.push_back("/opt/homebrew/bin/ffmpeg");
	candidates.push_back("/usr/local/bin/ffmpeg");
	candidates.push_back("/usr/bin/ffmpeg");
	for (const String &c : candidates) {
		if (FileAccess::exists(c)) {
			return c;
		}
	}
	return "ffmpeg";
}

String BoluCinemaEditorPlugin::_resolve_ffprobe() const {
	Vector<String> candidates;
	candidates.push_back("/opt/homebrew/bin/ffprobe");
	candidates.push_back("/usr/local/bin/ffprobe");
	candidates.push_back("/usr/bin/ffprobe");
	for (const String &c : candidates) {
		if (FileAccess::exists(c)) {
			return c;
		}
	}
	return "ffprobe";
}

bool BoluCinemaEditorPlugin::_media_has_audio(const String &p_path) const {
	if (!FileAccess::exists(p_path)) {
		return false;
	}
	List<String> args;
	args.push_back("-v");
	args.push_back("error");
	args.push_back("-select_streams");
	args.push_back("a");
	args.push_back("-show_entries");
	args.push_back("stream=codec_type");
	args.push_back("-of");
	args.push_back("csv=p=0");
	args.push_back(p_path);
	String out;
	int code = 0;
	Error err = OS::get_singleton()->execute(_resolve_ffprobe(), args, &out, &code, true);
	return err == OK && code == 0 && out.strip_edges().contains("audio");
}

void BoluCinemaEditorPlugin::_on_layout_preset(int p_mode) {
	if (!story_hsplit) {
		return;
	}
	if (p_mode == 0) {
		// Make Left Script frame smaller, Right Storyboard bigger
		story_hsplit->set_split_offset(-140 * EDSCALE);
	} else if (p_mode == 1) {
		// Balanced 50/50 middle split
		story_hsplit->set_split_offset(0);
	} else if (p_mode == 2) {
		// Make Left Script frame bigger, Right Storyboard smaller
		story_hsplit->set_split_offset(140 * EDSCALE);
	}
}

void BoluCinemaEditorPlugin::_on_toggle_log_drawer() {
	if (!cinema_log) {
		return;
	}
	cinema_log->set_visible(!cinema_log->is_visible());
}

String BoluCinemaEditorPlugin::_resolve_mcp_dir() const {
	if (EditorSettings::get_singleton() && EditorSettings::get_singleton()->has_setting("bolu/mcp/server_path")) {
		String custom = String(EditorSettings::get_singleton()->get_setting("bolu/mcp/server_path")).strip_edges();
		if (!custom.is_empty() && FileAccess::exists(custom)) {
			return custom.get_base_dir();
		}
	}
	const String exe_dir = OS::get_singleton()->get_executable_path().get_base_dir();
	const String proj_dir = ProjectSettings::get_singleton()->globalize_path("res://");
	Vector<String> candidates;
	candidates.push_back(exe_dir.path_join("../Resources/bolu_mcp").simplify_path());
	candidates.push_back(exe_dir.path_join("bolu_mcp").simplify_path());
	candidates.push_back(exe_dir.path_join("../tools/bolu_mcp").simplify_path());
	candidates.push_back(proj_dir.path_join("tools/bolu_mcp").simplify_path());
	candidates.push_back(proj_dir.path_join("../../tools/bolu_mcp").simplify_path());
	for (const String &dir : candidates) {
		if (FileAccess::exists(dir.path_join("server.py"))) {
			return dir;
		}
	}
	return String();
}

String BoluCinemaEditorPlugin::_resolve_cinematic_studio_dir() const {
	if (EditorSettings::get_singleton() && EditorSettings::get_singleton()->has_setting("bolu/cinema/studio_dir")) {
		String custom = String(EditorSettings::get_singleton()->get_setting("bolu/cinema/studio_dir")).strip_edges();
		if (!custom.is_empty() && FileAccess::exists(custom.path_join("bolu_engine_bridge.py"))) {
			return custom;
		}
	}
	const String exe_dir = OS::get_singleton()->get_executable_path().get_base_dir();
	const String proj_dir = ProjectSettings::get_singleton()->globalize_path("res://");
	Vector<String> candidates;
	candidates.push_back(exe_dir.path_join("../Resources/bolu_cinematic").simplify_path());
	candidates.push_back(exe_dir.path_join("bolu_cinematic").simplify_path());
	candidates.push_back(exe_dir.path_join("../tools/bolu_cinematic").simplify_path());
	candidates.push_back(exe_dir.path_join("../../tools/bolu_cinematic").simplify_path());
	candidates.push_back(proj_dir.path_join("tools/bolu_cinematic").simplify_path());
	candidates.push_back(proj_dir.path_join("../tools/bolu_cinematic").simplify_path());
	candidates.push_back(proj_dir.path_join("../../tools/bolu_cinematic").simplify_path());
	for (const String &dir : candidates) {
		if (FileAccess::exists(dir.path_join("bolu_engine_bridge.py"))) {
			return dir;
		}
	}
	return String();
}

String BoluCinemaEditorPlugin::_resolve_cloud_url() const {
	if (EditorSettings::get_singleton() && EditorSettings::get_singleton()->has_setting("bolu/cinema/cloud_url")) {
		String custom = String(EditorSettings::get_singleton()->get_setting("bolu/cinema/cloud_url")).strip_edges();
		if (!custom.is_empty()) {
			return custom;
		}
	}
	return "https://bolu.grrn.ng";
}

void BoluCinemaEditorPlugin::_ensure_audio_buses() {
	AudioServer *as = AudioServer::get_singleton();
	if (!as) {
		return;
	}
	const char *buses[] = { "Voiceover", "SFX", "Music", "BoluMicRecord" };
	for (const char *bname : buses) {
		if (as->get_bus_index(bname) == -1) {
			int idx = as->get_bus_count();
			as->add_bus(idx);
			as->set_bus_name(idx, bname);
			as->set_bus_send(idx, "Master");
		}
	}
	int rec_idx = as->get_bus_index("BoluMicRecord");
	if (rec_idx != -1) {
		as->set_bus_mute(rec_idx, true); // Prevent speaker feedback while recording mic
		bool has_rec = false;
		for (int i = 0; i < as->get_bus_effect_count(rec_idx); i++) {
			Ref<AudioEffectRecord> eff = as->get_bus_effect(rec_idx, i);
			if (eff.is_valid()) {
				mic_record_effect = eff;
				has_rec = true;
				break;
			}
		}
		if (!has_rec) {
			mic_record_effect.instantiate();
			as->add_bus_effect(rec_idx, mic_record_effect);
		}
	}
}

// Helper: wrap any wide horizontal bar in a smooth left/right ScrollContainer for small PC screens
static ScrollContainer *_wrap_hscroll(Control *p_bar, float p_min_height) {
	ScrollContainer *sc = memnew(ScrollContainer);
	sc->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	sc->set_horizontal_scroll_mode(ScrollContainer::SCROLL_MODE_AUTO);
	sc->set_vertical_scroll_mode(ScrollContainer::SCROLL_MODE_DISABLED);
	sc->set_custom_minimum_size(Size2(0, p_min_height));
	p_bar->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	sc->add_child(p_bar);
	return sc;
}

// Helper: wrap any panel in a full 2D (up/down + left/right) ScrollContainer for small PC screens
static ScrollContainer *_wrap_hvscroll(Control *p_panel, const String &p_name = String()) {
	ScrollContainer *sc = memnew(ScrollContainer);
	if (!p_name.is_empty()) {
		sc->set_name(p_name);
	}
	sc->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	sc->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	sc->set_horizontal_scroll_mode(ScrollContainer::SCROLL_MODE_AUTO);
	sc->set_vertical_scroll_mode(ScrollContainer::SCROLL_MODE_AUTO);
	sc->add_child(p_panel);
	return sc;
}

// ============================================================================
// TAB 1: STORY & STORYBOARD (Trelby-inspired)
// ============================================================================

void BoluCinemaEditorPlugin::_build_story_tab(TabContainer *p_tabs) {
	story_hsplit = memnew(HSplitContainer);
	story_hsplit->set_name("StoryStoryboard");
	story_hsplit->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	story_hsplit->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	story_hsplit->set_clip_contents(true);
	story_hsplit->set_dragger_visibility(SplitContainer::DRAGGER_VISIBLE);
	story_hsplit->add_theme_constant_override("separation", 10 * EDSCALE);
	p_tabs->add_child(story_hsplit);
	p_tabs->set_tab_title(p_tabs->get_tab_count() - 1, "1. Story & Storyboard");

	// Left: Screenplay Script Frame
	VBoxContainer *left_vb = memnew(VBoxContainer);
	left_vb->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	left_vb->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	left_vb->set_clip_contents(true);
	left_vb->set_custom_minimum_size(Size2(80 * EDSCALE, 80 * EDSCALE));
	story_hsplit->add_child(left_vb);

	Label *script_title = memnew(Label("Screenplay Script Frame (Fountain / Trelby Workflow)"));
	script_title->set_theme_type_variation("HeaderSmall");
	script_title->set_clip_text(true);
	left_vb->add_child(script_title);

	HBoxContainer *el_bar = memnew(HBoxContainer);
	left_vb->add_child(_wrap_hscroll(el_bar, 38 * EDSCALE));

	// Free AI Story Assistant Bar (Write / Summarize / Update via https://bolu.grrn.ng/v1/ai/assist)
	HBoxContainer *story_ai_bar = memnew(HBoxContainer);
	story_ai_bar->add_theme_constant_override("separation", 6 * EDSCALE);
	left_vb->add_child(_wrap_hscroll(story_ai_bar, 36 * EDSCALE));

	story_ai_prompt_edit = memnew(LineEdit);
	story_ai_prompt_edit->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	story_ai_prompt_edit->set_custom_minimum_size(Size2(180 * EDSCALE, 0));
	story_ai_prompt_edit->set_placeholder("Free AI Story Assistant: e.g. Write a tense Lagos rooftop chase scene...");
	story_ai_bar->add_child(story_ai_prompt_edit);

	Button *btn_ai_write = memnew(Button(String::utf8("✦ AI Write")));
	btn_ai_write->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_story_ai_assist).bind(String("story_write")));
	story_ai_bar->add_child(btn_ai_write);

	Button *btn_ai_sum = memnew(Button(String::utf8("✦ AI Summarize")));
	btn_ai_sum->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_story_ai_assist).bind(String("story_summarize")));
	story_ai_bar->add_child(btn_ai_sum);

	Button *btn_ai_upd = memnew(Button(String::utf8("✦ AI Update")));
	btn_ai_upd->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_story_ai_assist).bind(String("story_update")));
	story_ai_bar->add_child(btn_ai_upd);

	Button *btn_scene = memnew(Button("+ Scene"));
	btn_scene->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_insert_script_block).bind("\nINT. LOCATION - DAY\n"));
	el_bar->add_child(btn_scene);

	Button *btn_action = memnew(Button("+ Action"));
	btn_action->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_insert_script_block).bind("\nWIDE SHOT. Describe the visual action here.\n"));
	el_bar->add_child(btn_action);

	Button *btn_char = memnew(Button("+ Character"));
	btn_char->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_insert_script_block).bind("\nCHARACTER NAME\nDialogue line here.\n"));
	el_bar->add_child(btn_char);

	Button *btn_trans = memnew(Button("+ Transition"));
	btn_trans->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_insert_script_block).bind("\nCUT TO:\n"));
	el_bar->add_child(btn_trans);

	Button *btn_sample = memnew(Button("Sample Script"));
	btn_sample->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_load_sample_script));
	el_bar->add_child(btn_sample);

	Button *btn_save = memnew(Button("Save Script"));
	btn_save->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_save_script));
	el_bar->add_child(btn_save);

	script_edit = memnew(TextEdit);
	script_edit->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	script_edit->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	script_edit->set_line_wrapping_mode(TextEdit::LINE_WRAPPING_BOUNDARY);
	script_edit->set_placeholder("Write your story / screenplay here (INT./EXT. headings, action, CHARACTER, dialogue)...");
	// Load existing script if present, else starter sample
	const String existing_script = ProjectSettings::get_singleton()->globalize_path("res://cinema/story_script.fountain");
	if (FileAccess::exists(existing_script)) {
		script_edit->set_text(FileAccess::get_file_as_string(existing_script));
	} else {
		script_edit->set_text(String::utf8(SAMPLE_SCREENPLAY));
	}
	left_vb->add_child(script_edit);

	// Right: Visual Storyboard Board + Imprint Engine
	VBoxContainer *right_vb = memnew(VBoxContainer);
	right_vb->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	right_vb->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	right_vb->set_clip_contents(true);
	right_vb->set_custom_minimum_size(Size2(80 * EDSCALE, 80 * EDSCALE));
	story_hsplit->add_child(right_vb);

	Label *board_title = memnew(Label("Visual Storyboard & Scene Imprint"));
	board_title->set_theme_type_variation("HeaderSmall");
	board_title->set_clip_text(true);
	right_vb->add_child(board_title);

	HBoxContainer *imprint_bar = memnew(HBoxContainer);
	right_vb->add_child(_wrap_hscroll(imprint_bar, 38 * EDSCALE));

	Button *btn_parse = memnew(Button("Parse Storyboard"));
	btn_parse->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_parse_script_to_shots));
	imprint_bar->add_child(btn_parse);

	Button *btn_imprint = memnew(Button("Imprint to Scene (Auto-Setup)"));
	btn_imprint->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_imprint_to_scene));
	imprint_bar->add_child(btn_imprint);

	Button *btn_ai_imprint = memnew(Button("AI Imprint via Bolu MCP"));
	btn_ai_imprint->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_ai_imprint_mcp));
	imprint_bar->add_child(btn_ai_imprint);

	storyboard_tree = memnew(Tree);
	storyboard_tree->set_columns(5);
	storyboard_tree->set_column_titles_visible(true);
	storyboard_tree->set_column_title(0, "Shot");
	storyboard_tree->set_column_title(1, "Scene Heading");
	storyboard_tree->set_column_title(2, "Framing");
	storyboard_tree->set_column_title(3, "Dur (s)");
	storyboard_tree->set_column_title(4, "Dialogue / Action");
	storyboard_tree->set_column_expand(0, false);
	storyboard_tree->set_column_custom_minimum_width(0, 60 * EDSCALE);
	storyboard_tree->set_column_expand(3, false);
	storyboard_tree->set_column_custom_minimum_width(3, 65 * EDSCALE);
	storyboard_tree->set_hide_root(true);
	storyboard_tree->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	storyboard_tree->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	right_vb->add_child(storyboard_tree);

	_parse_script_to_shots();
}

void BoluCinemaEditorPlugin::_insert_script_block(const String &p_block) {
	if (!script_edit) {
		return;
	}
	script_edit->insert_text_at_caret(p_block);
	script_edit->grab_focus();
	_parse_script_to_shots();
}

void BoluCinemaEditorPlugin::_on_load_sample_script() {
	if (script_edit) {
		script_edit->set_text(String::utf8(SAMPLE_SCREENPLAY));
		_parse_script_to_shots();
		_log("[color=#bd8b50]Loaded sample screenplay into Script Frame.[/color]");
	}
}

void BoluCinemaEditorPlugin::_on_save_script() {
	if (!script_edit) {
		return;
	}
	const String dir = _ensure_cinema_subdir("");
	const String path = dir.path_join("story_script.fountain");
	Ref<FileAccess> f = FileAccess::open(path, FileAccess::WRITE);
	if (f.is_valid()) {
		f->store_string(script_edit->get_text());
		f->close();
		_log("[color=#6ee7b7]Saved screenplay to res://cinema/story_script.fountain[/color]");
		if (EditorFileSystem::get_singleton()) {
			EditorFileSystem::get_singleton()->scan();
		}
	}
}

void BoluCinemaEditorPlugin::_parse_script_to_shots() {
	parsed_shots.clear();
	if (!script_edit) {
		return;
	}

	Vector<String> lines = script_edit->get_text().split("\n");
	StoryShot current;
	bool has_shot = false;
	String pending_char;

	for (int i = 0; i < lines.size(); i++) {
		String line = lines[i].strip_edges();
		if (line.is_empty() || line.begins_with("TITLE:") || line.begins_with("CREDIT:")) {
			pending_char = "";
			continue;
		}
		if (line.begins_with("INT.") || line.begins_with("EXT.") || line.begins_with("INT/EXT.")) {
			if (has_shot) {
				parsed_shots.push_back(current);
			}
			current = StoryShot();
			current.index = parsed_shots.size() + 1;
			current.heading = line;
			current.framing = "Medium Shot";
			current.duration = 4.5;
			has_shot = true;
			pending_char = "";
			continue;
		}
		if (line.ends_with("TO:") || line == "FADE OUT." || line == "FADE IN:") {
			pending_char = "";
			continue;
		}
		if (!has_shot) {
			current = StoryShot();
			current.index = 1;
			current.heading = "INT. SCENE 1 - DAY";
			current.framing = "Wide Establishing";
			current.duration = 4.5;
			has_shot = true;
		}

		// Detect framing hints
		String upper = line.to_upper();
		if (upper.contains("WIDE") || upper.contains("ESTABLISHING")) {
			current.framing = "Wide Establishing";
		} else if (upper.contains("CLOSE-UP") || upper.contains("CLOSE UP")) {
			current.framing = "Close-Up";
		} else if (upper.contains("MEDIUM")) {
			current.framing = "Medium Shot";
		} else if (upper.contains("OVERHEAD") || upper.contains("AERIAL")) {
			current.framing = "Overhead / Crane";
		}

		// Character cue (ALL CAPS, short, not parenthetical)
		if (line == upper && line.length() <= 32 && !line.begins_with("(") && !line.contains(".")) {
			pending_char = line;
			if (current.character.is_empty()) {
				current.character = line;
			}
			continue;
		}
		if (line.begins_with("(") && line.ends_with(")")) {
			continue; // Parenthetical
		}
		if (!pending_char.is_empty()) {
			if (!current.dialogue.is_empty()) {
				current.dialogue += " ";
			}
			current.dialogue += pending_char + ": \"" + line + "\"";
			current.duration = MAX(current.duration, 3.0 + double(line.length()) * 0.055);
		} else {
			if (!current.action.is_empty()) {
				current.action += " ";
			}
			current.action += line;
		}
	}
	if (has_shot) {
		parsed_shots.push_back(current);
	}

	_refresh_storyboard_tree();
}

void BoluCinemaEditorPlugin::_refresh_storyboard_tree() {
	if (!storyboard_tree) {
		return;
	}
	storyboard_tree->clear();
	TreeItem *root = storyboard_tree->create_item();
	for (const StoryShot &s : parsed_shots) {
		TreeItem *item = storyboard_tree->create_item(root);
		item->set_text(0, vformat("#%02d", s.index));
		item->set_text(1, s.heading);
		item->set_text(2, s.framing);
		item->set_text(3, String::num(s.duration, 1));
		String summary = !s.dialogue.is_empty() ? s.dialogue : s.action;
		item->set_text(4, summary);
	}
}

void BoluCinemaEditorPlugin::_on_imprint_to_scene() {
	_on_save_script();
	_parse_script_to_shots();

	if (parsed_shots.is_empty()) {
		_log("[color=#f0c36d]Write at least one scene heading or action line before clicking Imprint.[/color]");
		return;
	}

	// 1. Save storyboard.json manifest
	Array shots_json;
	for (const StoryShot &s : parsed_shots) {
		Dictionary d;
		d["shot"] = s.index;
		d["heading"] = s.heading;
		d["framing"] = s.framing;
		d["duration"] = s.duration;
		d["character"] = s.character;
		d["dialogue"] = s.dialogue;
		d["action"] = s.action;
		shots_json.push_back(d);
	}
	const String manifest_path = _ensure_cinema_subdir("").path_join("storyboard.json");
	Ref<FileAccess> mf = FileAccess::open(manifest_path, FileAccess::WRITE);
	if (mf.is_valid()) {
		mf->store_string(JSON::stringify(shots_json, "  "));
		mf->close();
	}

	// 2. Imprint directly into the active edited scene in Bolu
	Node *scene_root = EditorNode::get_singleton()->get_edited_scene();
	if (!scene_root) {
		_log("[color=#f0c36d]Storyboard saved to res://cinema/storyboard.json. Open a 3D/2D scene first to imprint Camera3D & AnimationPlayer nodes directly into the scene tree.[/color]");
	} else {
		Node *old_rig = scene_root->get_node_or_null(NodePath("BoluCinemaRig"));
		if (old_rig) {
			scene_root->remove_child(old_rig);
			memdelete(old_rig);
		}

		Node3D *rig = memnew(Node3D);
		rig->set_name("BoluCinemaRig");
		scene_root->add_child(rig);
		rig->set_owner(scene_root);

		// Subtitle / Dialogue overlay CanvasLayer
		CanvasLayer *sub_layer = memnew(CanvasLayer);
		sub_layer->set_name("CinemaSubtitleLayer");
		rig->add_child(sub_layer);
		sub_layer->set_owner(scene_root);

		Label *sub_label = memnew(Label);
		sub_label->set_name("SubtitleLabel");
		sub_label->set_text(parsed_shots[0].dialogue.is_empty() ? parsed_shots[0].heading : parsed_shots[0].dialogue);
		sub_label->set_anchors_preset(Control::PRESET_BOTTOM_WIDE);
		sub_label->set_offset(SIDE_TOP, -84);
		sub_label->set_offset(SIDE_BOTTOM, -20);
		sub_label->set_horizontal_alignment(HORIZONTAL_ALIGNMENT_CENTER);
		sub_label->set_autowrap_mode(TextServer::AUTOWRAP_WORD_SMART);
		sub_label->add_theme_font_size_override("font_size", 26);
		sub_label->add_theme_constant_override("outline_size", 5);
		sub_label->add_theme_color_override("font_outline_color", Color(0.0, 0.0, 0.0, 0.88));
		sub_layer->add_child(sub_label);
		sub_label->set_owner(scene_root);

		// Voiceover AudioStreamPlayer routed to Voiceover bus
		AudioStreamPlayer *vo_player = memnew(AudioStreamPlayer);
		vo_player->set_name("CinemaVoiceoverPlayer");
		vo_player->set_bus(SNAME("Voiceover"));
		rig->add_child(vo_player);
		vo_player->set_owner(scene_root);

		// AnimationPlayer with timed camera & subtitle cuts
		AnimationPlayer *director = memnew(AnimationPlayer);
		director->set_name("CinemaDirector");
		director->set_root_node(NodePath(".."));
		rig->add_child(director);
		director->set_owner(scene_root);

		Ref<Animation> cut_anim;
		cut_anim.instantiate();

		int sub_track = cut_anim->add_track(Animation::TYPE_VALUE);
		cut_anim->track_set_path(sub_track, NodePath("CinemaSubtitleLayer/SubtitleLabel:text"));
		cut_anim->value_track_set_update_mode(sub_track, Animation::UPDATE_DISCRETE);

		double t_cursor = 0.0;
		for (int i = 0; i < parsed_shots.size(); i++) {
			const StoryShot &s = parsed_shots[i];
			Camera3D *cam = memnew(Camera3D);
			cam->set_name(vformat("ShotCam_%02d", s.index));

			// Place cameras along a clean cinematic arc based on framing
			double angle = -0.65 + (double(i) * 0.55);
			double dist = 10.0;
			double height = 3.2;
			if (s.framing == "Wide Establishing") {
				dist = 14.5;
				height = 5.0;
				cam->set_fov(65.0);
			} else if (s.framing == "Close-Up") {
				dist = 5.2;
				height = 2.0;
				cam->set_fov(40.0);
			} else if (s.framing == "Overhead / Crane") {
				dist = 11.0;
				height = 9.5;
				cam->set_fov(60.0);
			} else {
				cam->set_fov(50.0);
			}

			Vector3 pos(Math::sin(angle) * dist, height, Math::cos(angle) * dist);
			Transform3D xform;
			xform.origin = pos;
			xform = xform.looking_at(Vector3(0, 1.5, 0), Vector3(0, 1, 0));
			cam->set_transform(xform);
			if (i == 0) {
				cam->set_current(true);
			}
			rig->add_child(cam);
			cam->set_owner(scene_root);

			// Keyframe camera current toggle in CinemaDirector
			int cam_track = cut_anim->add_track(Animation::TYPE_VALUE);
			cut_anim->track_set_path(cam_track, NodePath(String(cam->get_name()) + ":current"));
			cut_anim->value_track_set_update_mode(cam_track, Animation::UPDATE_DISCRETE);
			cut_anim->track_insert_key(cam_track, t_cursor, true);
			if (t_cursor > 0.0) {
				cut_anim->track_insert_key(cam_track, 0.0, false);
			}

			// Keyframe subtitle text
			String cue_text = !s.dialogue.is_empty() ? s.dialogue : s.heading;
			cut_anim->track_insert_key(sub_track, t_cursor, cue_text);

			t_cursor += s.duration;
		}
		cut_anim->set_length(MAX(t_cursor, 1.0));

		Ref<AnimationLibrary> lib;
		lib.instantiate();
		lib->add_animation(SNAME("cinema_cut"), cut_anim);
		director->add_animation_library(SNAME(""), lib);
		director->set_autoplay("cinema_cut");

		// Replace previously imprinted Beat # V2 Title clips so repeated clicks don't duplicate
		for (int i = timeline_clips.size() - 1; i >= 0; i--) {
			if (timeline_clips[i].track == "V2 Title" && timeline_clips[i].name.begins_with("Beat #")) {
				timeline_clips.remove_at(i);
			}
		}
		// Auto-add subtitle/title beats to the Video Editor timeline
		for (const StoryShot &s : parsed_shots) {
			TimelineClip tc;
			tc.name = vformat("Beat #%02d: %s", s.index, s.heading.left(28));
			tc.track = "V2 Title";
			tc.overlay_text = !s.dialogue.is_empty() ? s.dialogue : s.heading;
			tc.trim_in = 0.0;
			tc.trim_out = s.duration;
			tc.transition = "Fade In/Out";
			timeline_clips.push_back(tc);
		}
		_refresh_timeline_tree();

		_log(vformat(String::utf8("[color=#6ee7b7]✔ Imprinted %d storyboard shots into active scene under BoluCinemaRig (ShotCam_01..%02d, CinemaDirector animation %.1fs, SubtitleLayer, VoiceoverPlayer)![/color]"),
				parsed_shots.size(), parsed_shots.size(), t_cursor));
	}

	if (EditorFileSystem::get_singleton()) {
		EditorFileSystem::get_singleton()->scan();
	}
}

void BoluCinemaEditorPlugin::_on_ai_imprint_mcp() {
	_on_imprint_to_scene();
	const String mcp_dir = _resolve_mcp_dir();
	if (mcp_dir.is_empty()) {
		_log("[color=#f0c36d]Bolu MCP not found for AI Imprint. Deterministic scene imprint succeeded above.[/color]");
		return;
	}
	const String proj_dir = ProjectSettings::get_singleton()->globalize_path("res://");
	const String script_snippet = script_edit ? script_edit->get_text().left(1200) : String();

	// Sync MCP connector configuration from Editor Settings -> Bolu -> Mcp
	if (EditorSettings::get_singleton()) {
		EditorSettings *es = EditorSettings::get_singleton();
		if (es->has_setting("bolu/mcp/base_url")) {
			String url = String(es->get_setting("bolu/mcp/base_url")).strip_edges();
			if (!url.is_empty()) {
				OS::get_singleton()->set_environment("BYOM_BASE_URL", url);
			}
		}
		if (es->has_setting("bolu/mcp/model")) {
			String model = String(es->get_setting("bolu/mcp/model")).strip_edges();
			if (!model.is_empty()) {
				OS::get_singleton()->set_environment("BYOM_MODEL", model);
			}
		}
		if (es->has_setting("bolu/mcp/api_key")) {
			OS::get_singleton()->set_environment("BYOM_API_KEY", String(es->get_setting("bolu/mcp/api_key")).strip_edges());
		}
	}
	OS::get_singleton()->set_environment("BOLU_PROJECT_DIR", proj_dir);

	_log(String::utf8("[color=#bd8b50]▶ Sending storyboard to Bolu AI / MCP for 3D set dressing & AXIM-OS preview...[/color]"));

	List<String> args;
	args.push_back(mcp_dir.path_join("byom_agent.py"));
	args.push_back("Populate Bolu project '" + proj_dir + "' based on this cinema script and render an AXIM-OS preview:\n" + script_snippet);

	String output;
	int exit_code = 0;
#ifdef WINDOWS_ENABLED
	const String py = "python";
#else
	const String py = "python3";
#endif
	Error err = OS::get_singleton()->execute(py, args, &output, &exit_code, true);
	if (err != OK || exit_code != 0) {
		_log("[color=#f0c36d]AI MCP note (configure in Editor Settings -> Bolu -> Mcp or Bolu AI / MCP dock):[/color] " + output.strip_edges().left(360));
	} else {
		_log(String::utf8("[color=#6ee7b7]✔ AI MCP Imprint completed:[/color]\n") + output.strip_edges());
		// If MCP rendered a preview PNG, display it directly on the Cinema Video Preview Monitor
		int key_pos = output.find("\"preview_png\"");
		if (key_pos != -1) {
			int colon = output.find(":", key_pos);
			int q1 = output.find("\"", colon + 1);
			int q2 = output.find("\"", q1 + 1);
			if (q1 != -1 && q2 > q1) {
				String png_path = output.substr(q1 + 1, q2 - q1 - 1);
				if (FileAccess::exists(png_path)) {
					_load_preview_image(png_path, "MCP 3D Preview: " + png_path.get_file());
				}
			}
		}
	}
}

// ============================================================================
// TAB 2: VIDEO RECORDING & NON-LINEAR TIMELINE EDITOR (Kdenlive / Resolve)
// ============================================================================

void BoluCinemaEditorPlugin::_build_edit_tab(TabContainer *p_tabs) {
	// Draggable vertical split between Scene Video Recorder (top) and Multi-Track Timeline (bottom)
	edit_vsplit = memnew(VSplitContainer);
	edit_vsplit->set_name("VideoRecordEdit");
	edit_vsplit->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	edit_vsplit->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	edit_vsplit->set_clip_contents(true);
	edit_vsplit->set_dragger_visibility(SplitContainer::DRAGGER_VISIBLE);
	edit_vsplit->add_theme_constant_override("separation", 10 * EDSCALE);
	p_tabs->add_child(edit_vsplit);
	p_tabs->set_tab_title(p_tabs->get_tab_count() - 1, "2. Video Record & Edit");

	// Top Pane: Real-Time Scene Video Recorder (scrollable H/V)
	VBoxContainer *top_vb = memnew(VBoxContainer);
	top_vb->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	top_vb->add_theme_constant_override("separation", 6 * EDSCALE);
	ScrollContainer *top_sc = _wrap_hvscroll(top_vb);
	top_sc->set_custom_minimum_size(Size2(0, 74 * EDSCALE));
	top_sc->set_v_size_flags(Control::SIZE_FILL);
	edit_vsplit->add_child(top_sc);

	Label *rec_title = memnew(Label("Scene Video Recorder (Native MovieWriter + FFmpeg H.264)"));
	rec_title->set_theme_type_variation("HeaderSmall");
	top_vb->add_child(rec_title);

	HBoxContainer *rec_bar = memnew(HBoxContainer);
	top_vb->add_child(rec_bar);

	rec_res_option = memnew(OptionButton);
	rec_res_option->add_item("1280x720 (HD)", 0);
	rec_res_option->add_item("1920x1080 (Full HD)", 1);
	rec_res_option->add_item("1080x1920 (Vertical)", 2);
	if (EditorSettings::get_singleton() && EditorSettings::get_singleton()->has_setting("bolu/cinema/default_resolution")) {
		String def_res = EditorSettings::get_singleton()->get_setting("bolu/cinema/default_resolution");
		if (def_res == "1920x1080") {
			rec_res_option->select(1);
		} else if (def_res == "1080x1920") {
			rec_res_option->select(2);
		}
	}
	rec_bar->add_child(rec_res_option);

	rec_fps_option = memnew(OptionButton);
	rec_fps_option->add_item("24 FPS (Cinema)", 0);
	rec_fps_option->add_item("30 FPS", 1);
	rec_fps_option->add_item("60 FPS", 2);
	rec_fps_option->select(1);
	if (EditorSettings::get_singleton() && EditorSettings::get_singleton()->has_setting("bolu/cinema/default_fps")) {
		int def_fps = int(EditorSettings::get_singleton()->get_setting("bolu/cinema/default_fps"));
		if (def_fps == 24) {
			rec_fps_option->select(0);
		} else if (def_fps == 60) {
			rec_fps_option->select(2);
		}
	}
	rec_bar->add_child(rec_fps_option);

	rec_bar->add_child(memnew(Label("Sec:")));
	rec_duration_spin = memnew(SpinBox);
	rec_duration_spin->set_min(1.0);
	rec_duration_spin->set_max(300.0);
	rec_duration_spin->set_step(1.0);
	rec_duration_spin->set_value(5.0);
	rec_bar->add_child(rec_duration_spin);

	rec_name_edit = memnew(LineEdit);
	rec_name_edit->set_text("scene_take_01.mp4");
	rec_name_edit->set_custom_minimum_size(Size2(180 * EDSCALE, 0));
	rec_bar->add_child(rec_name_edit);

	rec_overlay_vo_check = memnew(CheckBox);
	rec_overlay_vo_check->set_text("Overlay Latest Voiceover");
	bool auto_vo = true;
	if (EditorSettings::get_singleton() && EditorSettings::get_singleton()->has_setting("bolu/cinema/auto_overlay_voiceover")) {
		auto_vo = bool(EditorSettings::get_singleton()->get_setting("bolu/cinema/auto_overlay_voiceover"));
	}
	rec_overlay_vo_check->set_pressed(auto_vo);
	rec_bar->add_child(rec_overlay_vo_check);

	Button *btn_rec = memnew(Button("Record Scene Video"));
	btn_rec->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_record_scene_video));
	rec_bar->add_child(btn_rec);

	// Bottom Pane: Draggable Horizontal Split (Left = Timeline, Right = Cinema Video Preview Monitor)
	edit_hsplit = memnew(HSplitContainer);
	edit_hsplit->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	edit_hsplit->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	edit_hsplit->set_clip_contents(true);
	edit_hsplit->set_dragger_visibility(SplitContainer::DRAGGER_VISIBLE);
	edit_hsplit->add_theme_constant_override("separation", 10 * EDSCALE);
	edit_vsplit->add_child(edit_hsplit);

	VBoxContainer *vb = memnew(VBoxContainer);
	vb->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	vb->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	vb->set_clip_contents(true);
	vb->set_custom_minimum_size(Size2(120 * EDSCALE, 80 * EDSCALE));
	vb->add_theme_constant_override("separation", 6 * EDSCALE);
	edit_hsplit->add_child(vb);

	Label *tl_title = memnew(Label(String::utf8("Multi-Track Cinema Timeline (V1 Video • V2 Titles • A1 Voiceover • A2 Music/SFX)")));
	tl_title->set_theme_type_variation("HeaderSmall");
	tl_title->set_clip_text(true);
	vb->add_child(tl_title);

	HBoxContainer *tl_bar = memnew(HBoxContainer);
	vb->add_child(_wrap_hscroll(tl_bar, 38 * EDSCALE));

	Button *btn_add_v = memnew(Button("+ Video Clip (V1)"));
	btn_add_v->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_add_media_requested).bind("V1 Video"));
	tl_bar->add_child(btn_add_v);

	Button *btn_add_t = memnew(Button("+ Title/Subtitle (V2)"));
	btn_add_t->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_add_title_clip));
	tl_bar->add_child(btn_add_t);

	Button *btn_add_vo = memnew(Button("+ Voiceover (A1)"));
	btn_add_vo->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_add_media_requested).bind("A1 Voiceover"));
	tl_bar->add_child(btn_add_vo);

	Button *btn_add_sfx = memnew(Button("+ Music/SFX (A2)"));
	btn_add_sfx->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_add_media_requested).bind("A2 Music/SFX"));
	tl_bar->add_child(btn_add_sfx);

	Button *btn_up = memnew(Button("Move Up"));
	btn_up->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_move_clip_up));
	tl_bar->add_child(btn_up);

	Button *btn_dn = memnew(Button("Move Down"));
	btn_dn->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_move_clip_down));
	tl_bar->add_child(btn_dn);

	Button *btn_rm = memnew(Button("Remove"));
	btn_rm->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_remove_clip));
	tl_bar->add_child(btn_rm);

	Button *btn_clr = memnew(Button("Clear"));
	btn_clr->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_clear_timeline));
	tl_bar->add_child(btn_clr);

	timeline_tree = memnew(Tree);
	timeline_tree->set_columns(6);
	timeline_tree->set_column_titles_visible(true);
	timeline_tree->set_column_title(0, "Track");
	timeline_tree->set_column_title(1, "Clip / Overlay");
	timeline_tree->set_column_title(2, "Trim In (s)");
	timeline_tree->set_column_title(3, "Trim Out (s)");
	timeline_tree->set_column_title(4, "Vol (dB)");
	timeline_tree->set_column_title(5, "Transition");
	timeline_tree->set_hide_root(true);
	timeline_tree->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	timeline_tree->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	timeline_tree->connect("item_selected", callable_mp(this, &BoluCinemaEditorPlugin::_on_timeline_selected));
	vb->add_child(timeline_tree);

	// Selected Clip Trim / Edit Inspector Bar (scrollable left/right on small screens)
	HBoxContainer *edit_row = memnew(HBoxContainer);
	vb->add_child(_wrap_hscroll(edit_row, 40 * EDSCALE));

	edit_row->add_child(memnew(Label("Trim In:")));
	clip_trim_in_spin = memnew(SpinBox);
	clip_trim_in_spin->set_min(0.0);
	clip_trim_in_spin->set_max(3600.0);
	clip_trim_in_spin->set_step(0.1);
	edit_row->add_child(clip_trim_in_spin);

	edit_row->add_child(memnew(Label("Trim Out (0=Full):")));
	clip_trim_out_spin = memnew(SpinBox);
	clip_trim_out_spin->set_min(0.0);
	clip_trim_out_spin->set_max(3600.0);
	clip_trim_out_spin->set_step(0.1);
	edit_row->add_child(clip_trim_out_spin);

	edit_row->add_child(memnew(Label("Vol dB:")));
	clip_vol_spin = memnew(SpinBox);
	clip_vol_spin->set_min(-48.0);
	clip_vol_spin->set_max(12.0);
	clip_vol_spin->set_step(0.5);
	edit_row->add_child(clip_vol_spin);

	edit_row->add_child(memnew(Label("Title:")));
	clip_text_edit = memnew(LineEdit);
	clip_text_edit->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	clip_text_edit->set_placeholder("Overlay text for V2 Title clips");
	edit_row->add_child(clip_text_edit);

	clip_trans_option = memnew(OptionButton);
	clip_trans_option->add_item("Cut", 0);
	clip_trans_option->add_item("Fade In/Out", 1);
	edit_row->add_child(clip_trans_option);

	Button *btn_apply = memnew(Button("Apply Edit"));
	btn_apply->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_apply_clip_edit));
	edit_row->add_child(btn_apply);

	media_file_dialog = memnew(EditorFileDialog);
	media_file_dialog->set_file_mode(EditorFileDialog::FILE_MODE_OPEN_FILE);
	media_file_dialog->set_access(EditorFileDialog::ACCESS_FILESYSTEM);
	media_file_dialog->add_filter("*.mp4,*.mov,*.avi,*.mkv,*.webm", "Video Clips");
	media_file_dialog->add_filter("*.wav,*.mp3,*.ogg,*.flac", "Audio Clips");
	media_file_dialog->connect("file_selected", callable_mp(this, &BoluCinemaEditorPlugin::_on_media_file_selected));
	vb->add_child(media_file_dialog);

	// Right Pane: In-Editor Cinema Video Preview Monitor (Video + Mixed Voiceover + Color Grade)
	VBoxContainer *mon_vb = memnew(VBoxContainer);
	mon_vb->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	mon_vb->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	mon_vb->set_clip_contents(true);
	mon_vb->set_custom_minimum_size(Size2(140 * EDSCALE, 100 * EDSCALE));
	mon_vb->add_theme_constant_override("separation", 6 * EDSCALE);
	edit_hsplit->add_child(mon_vb);

	Label *mon_title = memnew(Label(String::utf8("Cinema Video Preview Monitor (Video • Voiceover • Color)")));
	mon_title->set_theme_type_variation("HeaderSmall");
	mon_title->set_clip_text(true);
	mon_vb->add_child(mon_title);

	preview_rect = memnew(TextureRect);
	preview_rect->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	preview_rect->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	preview_rect->set_expand_mode(TextureRect::EXPAND_IGNORE_SIZE);
	preview_rect->set_stretch_mode(TextureRect::STRETCH_KEEP_ASPECT_CENTERED);
	preview_rect->set_custom_minimum_size(Size2(140 * EDSCALE, 100 * EDSCALE));
	preview_rect->set_clip_contents(true);
	mon_vb->add_child(preview_rect);

	preview_info_label = memnew(Label(String::utf8("No video loaded — Record a scene, load a V1 clip, or click Render & Export.")));
	preview_info_label->set_clip_text(true);
	mon_vb->add_child(preview_info_label);

	preview_scrub_slider = memnew(HSlider);
	preview_scrub_slider->set_min(0);
	preview_scrub_slider->set_max(0);
	preview_scrub_slider->set_step(1);
	preview_scrub_slider->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	preview_scrub_slider->connect("value_changed", callable_mp(this, &BoluCinemaEditorPlugin::_on_preview_scrub));
	mon_vb->add_child(preview_scrub_slider);

	HBoxContainer *mon_bar = memnew(HBoxContainer);
	mon_vb->add_child(_wrap_hscroll(mon_bar, 38 * EDSCALE));

	preview_play_btn = memnew(Button(String::utf8("▶ Play")));
	preview_play_btn->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_preview_play_pause));
	mon_bar->add_child(preview_play_btn);

	Button *btn_pstop = memnew(Button(String::utf8("■ Stop")));
	btn_pstop->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_preview_stop));
	mon_bar->add_child(btn_pstop);

	Button *btn_pload = memnew(Button("Load V1 Clip"));
	btn_pload->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_preview_load_selected));
	mon_bar->add_child(btn_pload);

	Button *btn_pgrade = memnew(Button("Preview Grade"));
	btn_pgrade->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_preview_apply_color_grade));
	mon_bar->add_child(btn_pgrade);

	Button *btn_popen = memnew(Button("Open External"));
	btn_popen->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_preview_open_external));
	mon_bar->add_child(btn_popen);
}

void BoluCinemaEditorPlugin::_on_record_scene_video() {
	const String rec_dir = _ensure_cinema_subdir("recordings");
	const String raw_avi = rec_dir.path_join("_bolu_raw_capture.avi");
	String out_name = rec_name_edit->get_text().strip_edges();
	if (out_name.is_empty()) {
		out_name = "scene_take_01.mp4";
	}
	if (!out_name.ends_with(".mp4")) {
		out_name += ".mp4";
	}
	const String out_mp4 = rec_dir.path_join(out_name);

	const int fps_vals[] = { 24, 30, 60 };
	int fps = fps_vals[CLAMP(rec_fps_option->get_selected(), 0, 2)];
	int frames = MAX(1, int(rec_duration_spin->get_value() * fps));

	String res_str = "1280x720";
	if (rec_res_option->get_selected() == 1) {
		res_str = "1920x1080";
	} else if (rec_res_option->get_selected() == 2) {
		res_str = "1080x1920";
	}

	const String proj_dir = ProjectSettings::get_singleton()->globalize_path("res://");
	const String bolu_exe = OS::get_singleton()->get_executable_path();

	_log(vformat(String::utf8("[color=#bd8b50]▶ Recording %d frames (%s @ %d FPS) using native Bólú MovieWriter...[/color]"), frames, res_str, fps));

	List<String> rec_args;
	rec_args.push_back("--path");
	rec_args.push_back(proj_dir);
	rec_args.push_back("--write-movie");
	rec_args.push_back(raw_avi);
	rec_args.push_back("--fixed-fps");
	rec_args.push_back(itos(fps));
	rec_args.push_back("--quit-after");
	rec_args.push_back(itos(frames));
	rec_args.push_back("--resolution");
	rec_args.push_back(res_str);

	String output;
	int exit_code = 0;
	Error err = OS::get_singleton()->execute(bolu_exe, rec_args, &output, &exit_code, true);
	if (err != OK || !FileAccess::exists(raw_avi)) {
		_log("[color=#ff6b6b]MovieWriter capture failed (code " + itos(exit_code) + "):[/color] " + output.strip_edges().left(400));
		return;
	}

	// Transcode to H.264 MP4 (and optionally overlay latest voiceover WAV!)
	List<String> ff_args;
	ff_args.push_back("-y");
	ff_args.push_back("-i");
	ff_args.push_back(raw_avi);
	const bool use_vo = rec_overlay_vo_check && rec_overlay_vo_check->is_pressed() && !latest_vo_path.is_empty() && FileAccess::exists(latest_vo_path);
	const bool raw_has_audio = _media_has_audio(raw_avi);
	if (use_vo) {
		ff_args.push_back("-i");
		ff_args.push_back(latest_vo_path);
		if (raw_has_audio) {
			ff_args.push_back("-filter_complex");
			ff_args.push_back("[0:a][1:a]amix=inputs=2:duration=first:dropout_transition=2[aout]");
			ff_args.push_back("-map");
			ff_args.push_back("0:v");
			ff_args.push_back("-map");
			ff_args.push_back("[aout]");
		} else {
			ff_args.push_back("-map");
			ff_args.push_back("0:v");
			ff_args.push_back("-map");
			ff_args.push_back("1:a");
			ff_args.push_back("-shortest");
		}
	}
	ff_args.push_back("-c:v");
	ff_args.push_back("libx264");
	ff_args.push_back("-pix_fmt");
	ff_args.push_back("yuv420p");
	if (use_vo || raw_has_audio) {
		ff_args.push_back("-c:a");
		ff_args.push_back("aac");
	}
	ff_args.push_back(out_mp4);

	String ff_out;
	int ff_code = 0;
	OS::get_singleton()->execute(_resolve_ffmpeg(), ff_args, &ff_out, &ff_code, true);
	DirAccess::remove_absolute(raw_avi);

	if (ff_code != 0 || !FileAccess::exists(out_mp4)) {
		_log("[color=#ff6b6b]FFmpeg MP4 encode failed:[/color] " + ff_out.strip_edges().left(400));
		return;
	}

	TimelineClip clip;
	clip.name = out_name;
	clip.track = "V1 Video";
	clip.file_path = out_mp4;
	clip.trim_in = 0.0;
	clip.trim_out = rec_duration_spin->get_value();
	timeline_clips.push_back(clip);
	_refresh_timeline_tree();

	if (EditorFileSystem::get_singleton()) {
		EditorFileSystem::get_singleton()->scan();
	}
	_log(String::utf8("[color=#6ee7b7]✔ Recorded & added to V1 Timeline:[/color] ") + out_mp4 + (use_vo ? " (with Voiceover overlay)" : ""));
	_load_preview_video(out_mp4);
}

void BoluCinemaEditorPlugin::_refresh_timeline_tree() {
	if (!timeline_tree) {
		return;
	}
	timeline_tree->clear();
	TreeItem *root = timeline_tree->create_item();
	for (int i = 0; i < timeline_clips.size(); i++) {
		const TimelineClip &c = timeline_clips[i];
		TreeItem *item = timeline_tree->create_item(root);
		item->set_metadata(0, i);
		item->set_text(0, c.track);
		item->set_text(1, c.track == "V2 Title" ? (c.name + " [" + c.overlay_text.left(24) + "]") : c.name);
		item->set_text(2, String::num(c.trim_in, 1));
		item->set_text(3, c.trim_out <= 0.0 ? "Full" : String::num(c.trim_out, 1));
		item->set_text(4, String::num(c.volume_db, 1));
		item->set_text(5, c.transition);
	}
}

void BoluCinemaEditorPlugin::_on_timeline_selected() {
	TreeItem *sel = timeline_tree ? timeline_tree->get_selected() : nullptr;
	if (!sel) {
		return;
	}
	int idx = int(sel->get_metadata(0));
	if (idx < 0 || idx >= timeline_clips.size()) {
		return;
	}
	const TimelineClip &c = timeline_clips[idx];
	clip_trim_in_spin->set_value(c.trim_in);
	clip_trim_out_spin->set_value(c.trim_out);
	clip_vol_spin->set_value(c.volume_db);
	clip_text_edit->set_text(c.overlay_text);
	clip_trans_option->select(c.transition == "Fade In/Out" ? 1 : 0);
}

void BoluCinemaEditorPlugin::_on_add_media_requested(const String &p_track) {
	pending_add_track = p_track;
	if (media_file_dialog) {
		media_file_dialog->set_current_dir(_ensure_cinema_subdir(""));
		media_file_dialog->popup_file_dialog();
	}
}

void BoluCinemaEditorPlugin::_on_media_file_selected(const String &p_path) {
	TimelineClip clip;
	clip.name = p_path.get_file();
	clip.track = pending_add_track.is_empty() ? String("V1 Video") : pending_add_track;
	clip.file_path = p_path;
	timeline_clips.push_back(clip);
	_refresh_timeline_tree();
	_log("[color=#6ee7b7]Added to " + clip.track + ":[/color] " + clip.name);
}

void BoluCinemaEditorPlugin::_on_add_title_clip() {
	TimelineClip clip;
	clip.name = vformat("Title #%d", timeline_clips.size() + 1);
	clip.track = "V2 Title";
	clip.overlay_text = String::utf8("BÓLÚ CINEMA STUDIO");
	clip.trim_in = 0.0;
	clip.trim_out = 4.0;
	clip.transition = "Fade In/Out";
	timeline_clips.push_back(clip);
	_refresh_timeline_tree();
}

void BoluCinemaEditorPlugin::_on_apply_clip_edit() {
	TreeItem *sel = timeline_tree ? timeline_tree->get_selected() : nullptr;
	if (!sel) {
		return;
	}
	int idx = int(sel->get_metadata(0));
	if (idx < 0 || idx >= timeline_clips.size()) {
		return;
	}
	TimelineClip &c = timeline_clips.write[idx];
	c.trim_in = clip_trim_in_spin->get_value();
	c.trim_out = clip_trim_out_spin->get_value();
	c.volume_db = clip_vol_spin->get_value();
	c.overlay_text = clip_text_edit->get_text();
	c.transition = clip_trans_option->get_selected() == 1 ? "Fade In/Out" : "Cut";
	_refresh_timeline_tree();
}

void BoluCinemaEditorPlugin::_on_move_clip_up() {
	TreeItem *sel = timeline_tree ? timeline_tree->get_selected() : nullptr;
	if (!sel) {
		return;
	}
	int idx = int(sel->get_metadata(0));
	if (idx <= 0 || idx >= timeline_clips.size()) {
		return;
	}
	SWAP(timeline_clips.write[idx], timeline_clips.write[idx - 1]);
	_refresh_timeline_tree();
}

void BoluCinemaEditorPlugin::_on_move_clip_down() {
	TreeItem *sel = timeline_tree ? timeline_tree->get_selected() : nullptr;
	if (!sel) {
		return;
	}
	int idx = int(sel->get_metadata(0));
	if (idx < 0 || idx >= timeline_clips.size() - 1) {
		return;
	}
	SWAP(timeline_clips.write[idx], timeline_clips.write[idx + 1]);
	_refresh_timeline_tree();
}

void BoluCinemaEditorPlugin::_on_remove_clip() {
	TreeItem *sel = timeline_tree ? timeline_tree->get_selected() : nullptr;
	if (!sel) {
		return;
	}
	int idx = int(sel->get_metadata(0));
	if (idx >= 0 && idx < timeline_clips.size()) {
		timeline_clips.remove_at(idx);
		_refresh_timeline_tree();
	}
}

void BoluCinemaEditorPlugin::_on_clear_timeline() {
	timeline_clips.clear();
	_refresh_timeline_tree();
}

// ============================================================================
// IN-EDITOR CINEMA VIDEO PREVIEW MONITOR
// ============================================================================

void BoluCinemaEditorPlugin::_load_preview_image(const String &p_img_path, const String &p_label) {
	_on_preview_stop();
	preview_frame_paths.clear();
	preview_audio_wav = "";
	preview_source_video = p_img_path;
	if (!FileAccess::exists(p_img_path)) {
		return;
	}
	Ref<Image> img = Image::load_from_file(p_img_path);
	if (img.is_valid() && !img->is_empty() && preview_rect) {
		Ref<ImageTexture> tex = ImageTexture::create_from_image(img);
		preview_rect->set_texture(tex);
		preview_scrub_slider->set_min(0);
		preview_scrub_slider->set_max(0);
		preview_scrub_slider->set_value_no_signal(0);
		if (preview_info_label) {
			preview_info_label->set_text(p_label.is_empty() ? p_img_path.get_file() : p_label);
		}
	}
}

void BoluCinemaEditorPlugin::_load_preview_video(const String &p_video_path) {
	if (!FileAccess::exists(p_video_path)) {
		_log("[color=#f0c36d]Preview video not found:[/color] " + p_video_path);
		return;
	}
	_on_preview_stop();
	preview_source_video = p_video_path;
	preview_frame_paths.clear();
	preview_audio_wav = "";
	preview_frame_idx = 0;

	const String cache_dir = _ensure_cinema_subdir(".preview_cache");
	// Remove previous cached preview frames & audio
	Ref<DirAccess> da = DirAccess::open(cache_dir);
	if (da.is_valid()) {
		da->list_dir_begin();
		String f = da->get_next();
		while (!f.is_empty()) {
			if (!da->current_is_dir() && (f.ends_with(".jpg") || f.ends_with(".wav"))) {
				da->remove(f);
			}
			f = da->get_next();
		}
		da->list_dir_end();
	}

	// Extract 10 FPS scaled JPEG frames for smooth in-editor playback + scrubbing
	const String frame_pattern = cache_dir.path_join("frame_%04d.jpg");
	List<String> vf_args;
	vf_args.push_back("-y");
	vf_args.push_back("-i");
	vf_args.push_back(p_video_path);
	vf_args.push_back("-vf");
	vf_args.push_back("fps=10,scale=640:-2");
	vf_args.push_back("-q:v");
	vf_args.push_back("4");
	vf_args.push_back(frame_pattern);
	String vf_out;
	int vf_code = 0;
	OS::get_singleton()->execute(_resolve_ffmpeg(), vf_args, &vf_out, &vf_code, true);

	// Collect sorted frames
	Vector<String> names;
	Ref<DirAccess> da2 = DirAccess::open(cache_dir);
	if (da2.is_valid()) {
		da2->list_dir_begin();
		String f = da2->get_next();
		while (!f.is_empty()) {
			if (!da2->current_is_dir() && f.begins_with("frame_") && f.ends_with(".jpg")) {
				names.push_back(f);
			}
			f = da2->get_next();
		}
		da2->list_dir_end();
	}
	names.sort();
	for (const String &n : names) {
		preview_frame_paths.push_back(cache_dir.path_join(n));
	}

	// Extract mixed audio WAV track for synchronized monitor playback
	if (_media_has_audio(p_video_path)) {
		String wav_path = cache_dir.path_join("preview_audio.wav");
		List<String> af_args;
		af_args.push_back("-y");
		af_args.push_back("-i");
		af_args.push_back(p_video_path);
		af_args.push_back("-vn");
		af_args.push_back("-ac");
		af_args.push_back("2");
		af_args.push_back("-ar");
		af_args.push_back("44100");
		af_args.push_back(wav_path);
		String af_out;
		int af_code = 0;
		OS::get_singleton()->execute(_resolve_ffmpeg(), af_args, &af_out, &af_code, true);
		if (af_code == 0 && FileAccess::exists(wav_path)) {
			preview_audio_wav = wav_path;
		}
	}

	if (preview_frame_paths.is_empty()) {
		if (preview_info_label) {
			preview_info_label->set_text("Preview extract failed for " + p_video_path.get_file());
		}
		return;
	}

	if (preview_scrub_slider) {
		preview_scrub_slider->set_min(0);
		preview_scrub_slider->set_max(preview_frame_paths.size() - 1);
		preview_scrub_slider->set_value_no_signal(0);
	}
	_show_preview_frame(0);
}

void BoluCinemaEditorPlugin::_show_preview_frame(int p_idx) {
	if (preview_frame_paths.is_empty() || !preview_rect) {
		return;
	}
	preview_frame_idx = CLAMP(p_idx, 0, preview_frame_paths.size() - 1);
	Ref<Image> img = Image::load_from_file(preview_frame_paths[preview_frame_idx]);
	if (img.is_valid() && !img->is_empty()) {
		Ref<ImageTexture> tex = ImageTexture::create_from_image(img);
		preview_rect->set_texture(tex);
	}
	if (preview_info_label) {
		double cur_s = double(preview_frame_idx) * 0.1;
		double tot_s = double(preview_frame_paths.size()) * 0.1;
		preview_info_label->set_text(vformat("%s  |  %.1fs / %.1fs%s",
				preview_source_video.get_file(), cur_s, tot_s,
				preview_audio_wav.is_empty() ? " (No Audio)" : " (Audio Ready)"));
	}
}

void BoluCinemaEditorPlugin::_on_preview_play_pause() {
	if (preview_frame_paths.is_empty()) {
		_on_preview_load_selected();
		if (preview_frame_paths.is_empty()) {
			return;
		}
	}
	preview_playing = !preview_playing;
	if (preview_playing) {
		if (preview_frame_idx >= preview_frame_paths.size() - 1) {
			preview_frame_idx = 0;
		}
		if (preview_play_btn) {
			preview_play_btn->set_text(String::utf8("⏸ Pause"));
		}
		if (preview_timer) {
			preview_timer->start();
		}
		if (!preview_audio_wav.is_empty() && FileAccess::exists(preview_audio_wav) && preview_audio_player) {
			Ref<AudioStreamWAV> wav = AudioStreamWAV::load_from_file(preview_audio_wav, Dictionary());
			if (wav.is_valid()) {
				preview_audio_player->set_stream(wav);
				preview_audio_player->play(double(preview_frame_idx) * 0.1);
			}
		}
	} else {
		if (preview_play_btn) {
			preview_play_btn->set_text(String::utf8("▶ Play"));
		}
		if (preview_timer) {
			preview_timer->stop();
		}
		if (preview_audio_player) {
			preview_audio_player->stop();
		}
	}
}

void BoluCinemaEditorPlugin::_on_preview_stop() {
	preview_playing = false;
	if (preview_play_btn) {
		preview_play_btn->set_text(String::utf8("▶ Play"));
	}
	if (preview_timer) {
		preview_timer->stop();
	}
	if (preview_audio_player) {
		preview_audio_player->stop();
	}
	preview_frame_idx = 0;
	if (preview_scrub_slider) {
		preview_scrub_slider->set_value_no_signal(0);
	}
	if (!preview_frame_paths.is_empty()) {
		_show_preview_frame(0);
	}
}

void BoluCinemaEditorPlugin::_on_preview_timer_tick() {
	if (!preview_playing || preview_frame_paths.is_empty()) {
		return;
	}
	int next_idx = preview_frame_idx + 1;
	if (next_idx >= preview_frame_paths.size()) {
		_on_preview_stop();
		return;
	}
	_show_preview_frame(next_idx);
	if (preview_scrub_slider) {
		preview_scrub_slider->set_value_no_signal(next_idx);
	}
}

void BoluCinemaEditorPlugin::_on_preview_scrub(double p_val) {
	int idx = int(p_val);
	_show_preview_frame(idx);
	if (preview_playing && preview_audio_player && !preview_audio_wav.is_empty()) {
		preview_audio_player->seek(double(idx) * 0.1);
	}
}

void BoluCinemaEditorPlugin::_on_preview_load_selected() {
	TreeItem *sel = timeline_tree ? timeline_tree->get_selected() : nullptr;
	if (sel) {
		int idx = int(sel->get_metadata(0));
		if (idx >= 0 && idx < timeline_clips.size() && timeline_clips[idx].track == "V1 Video") {
			_load_preview_video(timeline_clips[idx].file_path);
			return;
		}
	}
	for (int i = timeline_clips.size() - 1; i >= 0; i--) {
		if (timeline_clips[i].track == "V1 Video" && FileAccess::exists(timeline_clips[i].file_path)) {
			_load_preview_video(timeline_clips[i].file_path);
			return;
		}
	}
	_log(String::utf8("[color=#f0c36d]No V1 Video clip on timeline yet — record a scene or click + Video Clip (V1).[/color]"));
}

void BoluCinemaEditorPlugin::_on_preview_apply_color_grade() {
	if (preview_frame_paths.is_empty()) {
		_on_preview_load_selected();
		if (preview_frame_paths.is_empty()) {
			return;
		}
	}
	_on_preview_stop();
	const String src = preview_frame_paths[CLAMP(preview_frame_idx, 0, preview_frame_paths.size() - 1)];
	const String graded_jpg = _ensure_cinema_subdir(".preview_cache").path_join("graded_preview.jpg");

	List<String> args;
	args.push_back("-y");
	args.push_back("-i");
	args.push_back(src);
	args.push_back("-vf");
	args.push_back(_build_ffmpeg_color_filter());
	args.push_back(graded_jpg);

	String out;
	int code = 0;
	OS::get_singleton()->execute(_resolve_ffmpeg(), args, &out, &code, true);
	if (code == 0 && FileAccess::exists(graded_jpg)) {
		Ref<Image> img = Image::load_from_file(graded_jpg);
		if (img.is_valid() && !img->is_empty() && preview_rect) {
			preview_rect->set_texture(ImageTexture::create_from_image(img));
			if (preview_info_label) {
				preview_info_label->set_text("Color Grade Preview: " + preview_source_video.get_file());
			}
			if (studio_tabs) {
				studio_tabs->set_current_tab(1);
			}
			_log(String::utf8("[color=#6ee7b7]✔ Live Color Grade applied to Video Preview Monitor.[/color]"));
		}
	}
}

void BoluCinemaEditorPlugin::_on_preview_open_external() {
	if (!preview_source_video.is_empty() && FileAccess::exists(preview_source_video)) {
		OS::get_singleton()->shell_open("file://" + preview_source_video);
	}
}

// ============================================================================
// TAB 3: COLOR GRADING (DaVinci Resolve Color-inspired)
// ============================================================================

void BoluCinemaEditorPlugin::_build_color_tab(TabContainer *p_tabs) {
	VBoxContainer *vb = memnew(VBoxContainer);
	vb->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	vb->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	vb->add_theme_constant_override("separation", 8 * EDSCALE);
	ScrollContainer *sc = _wrap_hvscroll(vb, "ColorGrade");
	p_tabs->add_child(sc);
	p_tabs->set_tab_title(p_tabs->get_tab_count() - 1, "3. Color Grade");

	Label *title = memnew(Label("DaVinci-Style Cinema Color Grading & LUT Looks"));
	title->set_theme_type_variation("HeaderSmall");
	vb->add_child(title);

	HBoxContainer *preset_row = memnew(HBoxContainer);
	vb->add_child(preset_row);
	preset_row->add_child(memnew(Label("Cinema Look / LUT Preset:")));

	lut_preset_option = memnew(OptionButton);
	lut_preset_option->add_item("Neutral (Rec.709)", 0);
	lut_preset_option->add_item(String::utf8("Warm Bólú Cinema"), 1);
	lut_preset_option->add_item("Teal & Orange Blockbuster", 2);
	lut_preset_option->add_item("Noir Monochrome", 3);
	lut_preset_option->add_item("Golden Hour Film", 4);
	lut_preset_option->add_item("Cyberpunk Neon", 5);
	lut_preset_option->connect("item_selected", callable_mp(this, &BoluCinemaEditorPlugin::_on_lut_preset_selected));
	preset_row->add_child(lut_preset_option);

	auto add_slider_row = [&](const String &p_label, double p_min, double p_max, double p_val, double p_step) -> HSlider * {
		HBoxContainer *r = memnew(HBoxContainer);
		Label *l = memnew(Label(p_label));
		l->set_custom_minimum_size(Size2(180 * EDSCALE, 0));
		r->add_child(l);
		HSlider *s = memnew(HSlider);
		s->set_min(p_min);
		s->set_max(p_max);
		s->set_step(p_step);
		s->set_value(p_val);
		s->set_h_size_flags(Control::SIZE_EXPAND_FILL);
		s->connect("value_changed", callable_mp(this, &BoluCinemaEditorPlugin::_on_grade_changed));
		r->add_child(s);
		vb->add_child(r);
		return s;
	};

	grade_brightness = add_slider_row("Exposure / Brightness", -0.5, 0.5, 0.0, 0.02);
	grade_contrast = add_slider_row("Contrast", 0.5, 1.8, 1.0, 0.02);
	grade_saturation = add_slider_row("Saturation", 0.0, 2.0, 1.0, 0.02);
	grade_gamma = add_slider_row("Lift / Gamma", 0.5, 1.8, 1.0, 0.02);
	grade_warmth = add_slider_row(String::utf8("Color Temp (Cool ↔ Warm)"), -0.35, 0.35, 0.0, 0.01);

	HBoxContainer *fx_row = memnew(HBoxContainer);
	vb->add_child(fx_row);

	grade_vignette_check = memnew(CheckBox);
	grade_vignette_check->set_text("Cinematic Lens Vignette");
	grade_vignette_check->connect("toggled", callable_mp(this, &BoluCinemaEditorPlugin::_on_grade_toggled));
	fx_row->add_child(grade_vignette_check);

	grade_letterbox_check = memnew(CheckBox);
	grade_letterbox_check->set_text("2.39:1 Anamorphic Letterbox Bars");
	grade_letterbox_check->connect("toggled", callable_mp(this, &BoluCinemaEditorPlugin::_on_grade_toggled));
	fx_row->add_child(grade_letterbox_check);

	grade_summary_label = memnew(Label);
	grade_summary_label->set_autowrap_mode(TextServer::AUTOWRAP_WORD_SMART);
	vb->add_child(grade_summary_label);

	Button *btn_preview_grade = memnew(Button("Preview Color Grade on Video Monitor"));
	btn_preview_grade->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_preview_apply_color_grade));
	vb->add_child(btn_preview_grade);

	_update_grade_summary();
}

void BoluCinemaEditorPlugin::_on_lut_preset_selected(int p_idx) {
	switch (p_idx) {
		case 0: // Neutral
			grade_brightness->set_value(0.0);
			grade_contrast->set_value(1.0);
			grade_saturation->set_value(1.0);
			grade_gamma->set_value(1.0);
			grade_warmth->set_value(0.0);
			grade_vignette_check->set_pressed(false);
			break;
		case 1: // Warm Bolu Cinema
			grade_brightness->set_value(0.02);
			grade_contrast->set_value(1.12);
			grade_saturation->set_value(1.08);
			grade_gamma->set_value(0.96);
			grade_warmth->set_value(0.14);
			grade_vignette_check->set_pressed(true);
			break;
		case 2: // Teal & Orange
			grade_brightness->set_value(0.0);
			grade_contrast->set_value(1.22);
			grade_saturation->set_value(1.25);
			grade_gamma->set_value(0.94);
			grade_warmth->set_value(0.08);
			grade_vignette_check->set_pressed(true);
			break;
		case 3: // Noir Monochrome
			grade_brightness->set_value(-0.04);
			grade_contrast->set_value(1.38);
			grade_saturation->set_value(0.0);
			grade_gamma->set_value(0.90);
			grade_warmth->set_value(0.0);
			grade_vignette_check->set_pressed(true);
			break;
		case 4: // Golden Hour
			grade_brightness->set_value(0.05);
			grade_contrast->set_value(1.08);
			grade_saturation->set_value(1.18);
			grade_gamma->set_value(1.04);
			grade_warmth->set_value(0.22);
			grade_vignette_check->set_pressed(true);
			break;
		case 5: // Cyberpunk Neon
			grade_brightness->set_value(-0.02);
			grade_contrast->set_value(1.28);
			grade_saturation->set_value(1.45);
			grade_gamma->set_value(0.92);
			grade_warmth->set_value(-0.16);
			grade_vignette_check->set_pressed(true);
			break;
	}
	_update_grade_summary();
}

void BoluCinemaEditorPlugin::_on_grade_changed(double p_val) {
	_update_grade_summary();
}

void BoluCinemaEditorPlugin::_on_grade_toggled(bool p_pressed) {
	_update_grade_summary();
}

void BoluCinemaEditorPlugin::_update_grade_summary() {
	if (!grade_summary_label) {
		return;
	}
	grade_summary_label->set_text("Active Color Pipeline: " + _build_ffmpeg_color_filter());
}

String BoluCinemaEditorPlugin::_build_ffmpeg_color_filter() const {
	Vector<String> parts;
	parts.push_back(vformat("eq=brightness=%.2f:contrast=%.2f:saturation=%.2f:gamma=%.2f",
			grade_brightness ? grade_brightness->get_value() : 0.0,
			grade_contrast ? grade_contrast->get_value() : 1.0,
			grade_saturation ? grade_saturation->get_value() : 1.0,
			grade_gamma ? grade_gamma->get_value() : 1.0));
	double w = grade_warmth ? grade_warmth->get_value() : 0.0;
	if (Math::abs(w) > 0.005) {
		parts.push_back(vformat("colorbalance=rm=%.2f:bm=%.2f", w, -w));
	}
	if (grade_vignette_check && grade_vignette_check->is_pressed()) {
		parts.push_back("vignette=PI/4");
	}
	if (grade_letterbox_check && grade_letterbox_check->is_pressed()) {
		parts.push_back("drawbox=x=0:y=0:w=iw:h=ih*0.11:color=black@1:t=fill,drawbox=x=0:y=ih*0.89:w=iw:h=ih*0.11:color=black@1:t=fill");
	}
	return String(",").join(parts);
}

// ============================================================================
// TAB 4: SOUND MIXING & VOICE RECORDING (Ardour / Fairlight-inspired)
// ============================================================================

void BoluCinemaEditorPlugin::_build_sound_tab(TabContainer *p_tabs) {
	// Draggable vertical split between Voiceover Studio (top) and Multi-Track Mixer (bottom)
	sound_vsplit = memnew(VSplitContainer);
	sound_vsplit->set_name("SoundVoiceover");
	sound_vsplit->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	sound_vsplit->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	sound_vsplit->set_clip_contents(true);
	sound_vsplit->set_dragger_visibility(SplitContainer::DRAGGER_VISIBLE);
	sound_vsplit->add_theme_constant_override("separation", 10 * EDSCALE);
	p_tabs->add_child(sound_vsplit);
	p_tabs->set_tab_title(p_tabs->get_tab_count() - 1, "4. Sound & Voiceover");

	VBoxContainer *vo_vb = memnew(VBoxContainer);
	vo_vb->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	vo_vb->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	vo_vb->add_theme_constant_override("separation", 6 * EDSCALE);
	sound_vsplit->add_child(_wrap_hvscroll(vo_vb));

	// Voiceover Recorder
	Label *vo_title = memnew(Label("Voiceover Microphone Studio (Record & Overlay onto Video / Scene)"));
	vo_title->set_theme_type_variation("HeaderSmall");
	vo_vb->add_child(vo_title);

	HBoxContainer *vo_bar = memnew(HBoxContainer);
	vo_vb->add_child(_wrap_hscroll(vo_bar, 38 * EDSCALE));

	vo_bar->add_child(memnew(Label("Take Name:")));
	vo_take_name_edit = memnew(LineEdit);
	vo_take_name_edit->set_text("voiceover_take_01");
	vo_take_name_edit->set_custom_minimum_size(Size2(180 * EDSCALE, 0));
	vo_bar->add_child(vo_take_name_edit);

	vo_record_btn = memnew(Button("Record Voiceover"));
	vo_record_btn->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_vo_record_start));
	vo_bar->add_child(vo_record_btn);

	vo_stop_btn = memnew(Button("Stop & Save WAV"));
	vo_stop_btn->set_disabled(true);
	vo_stop_btn->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_vo_record_stop));
	vo_bar->add_child(vo_stop_btn);

	Button *btn_play = memnew(Button("Play Take"));
	btn_play->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_vo_play_selected));
	vo_bar->add_child(btn_play);

	Button *btn_overlay = memnew(Button("+ Overlay on Video Timeline"));
	btn_overlay->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_vo_overlay_on_timeline));
	vo_bar->add_child(btn_overlay);

	vo_status_label = memnew(Label(String::utf8("Mic Ready — Click Record Voiceover to capture live narration.")));
	vo_vb->add_child(vo_status_label);

	vo_takes_list = memnew(ItemList);
	vo_takes_list->set_custom_minimum_size(Size2(0, 90 * EDSCALE));
	vo_takes_list->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	vo_takes_list->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	vo_vb->add_child(vo_takes_list);

	// Bottom Pane: Multi-Track Sound Mixer (scrollable H/V)
	VBoxContainer *vb = memnew(VBoxContainer);
	vb->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	vb->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	vb->add_theme_constant_override("separation", 8 * EDSCALE);
	sound_vsplit->add_child(_wrap_hvscroll(vb));

	// Multi-Track Sound Mixer (Ardour-inspired channel strips)
	Label *mix_title = memnew(Label("Multi-Track Sound Mixer (Ardour / Fairlight Bus Console)"));
	mix_title->set_theme_type_variation("HeaderSmall");
	vb->add_child(mix_title);

	const char *strip_names[] = { "Master", "Voiceover", "SFX", "Music" };
	mixer_strips.clear();
	for (int i = 0; i < 4; i++) {
		MixerStrip st;
		st.bus_name = strip_names[i];

		HBoxContainer *row = memnew(HBoxContainer);
		vb->add_child(row);

		Label *name_lbl = memnew(Label(st.bus_name));
		name_lbl->set_custom_minimum_size(Size2(110 * EDSCALE, 0));
		row->add_child(name_lbl);

		st.vol_slider = memnew(HSlider);
		st.vol_slider->set_min(-48.0);
		st.vol_slider->set_max(6.0);
		st.vol_slider->set_step(0.5);
		st.vol_slider->set_value(0.0);
		st.vol_slider->set_h_size_flags(Control::SIZE_EXPAND_FILL);
		st.vol_slider->connect("value_changed", callable_mp(this, &BoluCinemaEditorPlugin::_on_mixer_volume_changed).bind(i));
		row->add_child(st.vol_slider);

		st.db_label = memnew(Label("0.0 dB"));
		st.db_label->set_custom_minimum_size(Size2(64 * EDSCALE, 0));
		row->add_child(st.db_label);

		st.mute_btn = memnew(Button("M"));
		st.mute_btn->set_toggle_mode(true);
		st.mute_btn->connect("toggled", callable_mp(this, &BoluCinemaEditorPlugin::_on_mixer_mute_toggled).bind(i));
		row->add_child(st.mute_btn);

		st.solo_btn = memnew(Button("S"));
		st.solo_btn->set_toggle_mode(true);
		st.solo_btn->connect("toggled", callable_mp(this, &BoluCinemaEditorPlugin::_on_mixer_solo_toggled).bind(i));
		row->add_child(st.solo_btn);

		mixer_strips.push_back(st);
	}

	_refresh_vo_takes_list();
}

void BoluCinemaEditorPlugin::_refresh_vo_takes_list() {
	if (!vo_takes_list) {
		return;
	}
	vo_takes_list->clear();
	const String audio_dir = _ensure_cinema_subdir("audio");
	Ref<DirAccess> da = DirAccess::open(audio_dir);
	if (da.is_valid()) {
		da->list_dir_begin();
		String f = da->get_next();
		while (!f.is_empty()) {
			if (!da->current_is_dir() && (f.ends_with(".wav") || f.ends_with(".ogg") || f.ends_with(".mp3"))) {
				vo_takes_list->add_item(f);
				vo_takes_list->set_item_metadata(vo_takes_list->get_item_count() - 1, audio_dir.path_join(f));
			}
			f = da->get_next();
		}
		da->list_dir_end();
	}
}

void BoluCinemaEditorPlugin::_on_vo_record_start() {
	_ensure_audio_buses();
	if (!mic_record_effect.is_valid()) {
		_log("[color=#ff6b6b]AudioEffectRecord unavailable.[/color]");
		return;
	}

	if (!mic_capture_player) {
		mic_capture_player = memnew(AudioStreamPlayer);
		Ref<AudioStreamMicrophone> mic;
		mic.instantiate();
		mic_capture_player->set_stream(mic);
		mic_capture_player->set_bus(SNAME("BoluMicRecord"));
		cinema_root->add_child(mic_capture_player);
	}
	if (!mic_capture_player->is_playing()) {
		mic_capture_player->play();
	}
	mic_record_effect->set_recording_active(true);
	vo_record_btn->set_disabled(true);
	vo_stop_btn->set_disabled(false);
	vo_status_label->set_text("RECORDING LIVE MICROPHONE... Click 'Stop & Save WAV' when finished.");
	_log(String::utf8("[color=#ff6b6b]● Recording live voiceover microphone...[/color]"));
}

void BoluCinemaEditorPlugin::_on_vo_record_stop() {
	if (!mic_record_effect.is_valid() || !mic_record_effect->is_recording_active()) {
		return;
	}
	mic_record_effect->set_recording_active(false);
	if (mic_capture_player) {
		mic_capture_player->stop();
	}
	vo_record_btn->set_disabled(false);
	vo_stop_btn->set_disabled(true);

	Ref<AudioStreamWAV> wav = mic_record_effect->get_recording();
	if (wav.is_null()) {
		vo_status_label->set_text(String::utf8("No audio captured — ensure macOS/OS microphone permission is enabled."));
		_log("[color=#f0c36d]No mic frames captured (check OS Microphone permission for Bolu).[/color]");
		return;
	}

	String name = vo_take_name_edit->get_text().strip_edges();
	if (name.is_empty()) {
		name = "voiceover_take";
	}
	if (!name.ends_with(".wav")) {
		name += ".wav";
	}
	const String save_path = _ensure_cinema_subdir("audio").path_join(name);
	Error err = wav->save_to_wav(save_path);
	if (err == OK) {
		latest_vo_path = save_path;
		vo_status_label->set_text("Saved voiceover take: res://cinema/audio/" + name);
		_refresh_vo_takes_list();
		// Auto-select the newly saved take so Play Take & Overlay work with 1 click
		for (int i = 0; i < vo_takes_list->get_item_count(); i++) {
			if (String(vo_takes_list->get_item_metadata(i)) == save_path) {
				vo_takes_list->select(i);
				break;
			}
		}
		if (EditorFileSystem::get_singleton()) {
			EditorFileSystem::get_singleton()->scan();
		}
		_log(String::utf8("[color=#6ee7b7]✔ Saved voiceover WAV:[/color] ") + save_path);
	} else {
		_log("[color=#ff6b6b]Failed to save WAV file (error " + itos(err) + ").[/color]");
	}
}

void BoluCinemaEditorPlugin::_on_vo_play_selected() {
	Vector<int> sel = vo_takes_list->get_selected_items();
	if (sel.is_empty()) {
		return;
	}
	String path = vo_takes_list->get_item_metadata(sel[0]);
	Ref<AudioStreamWAV> wav = AudioStreamWAV::load_from_file(path, Dictionary());
	if (wav.is_null()) {
		_log("[color=#f0c36d]Unable to load WAV preview:[/color] " + path);
		return;
	}
	if (!vo_preview_player) {
		vo_preview_player = memnew(AudioStreamPlayer);
		vo_preview_player->set_bus(SNAME("Voiceover"));
		cinema_root->add_child(vo_preview_player);
	}
	vo_preview_player->set_stream(wav);
	vo_preview_player->play();
	_log(String::utf8("[color=#bd8b50]▶ Playing voiceover take:[/color] ") + path.get_file());
}

void BoluCinemaEditorPlugin::_on_vo_overlay_on_timeline() {
	Vector<int> sel = vo_takes_list->get_selected_items();
	String path = latest_vo_path;
	if (!sel.is_empty()) {
		path = vo_takes_list->get_item_metadata(sel[0]);
	}
	if (path.is_empty() || !FileAccess::exists(path)) {
		_log("[color=#f0c36d]Record or select a voiceover take first.[/color]");
		return;
	}
	TimelineClip clip;
	clip.name = path.get_file();
	clip.track = "A1 Voiceover";
	clip.file_path = path;
	clip.volume_db = mixer_strips.size() > 1 ? mixer_strips[1].vol_slider->get_value() : 0.0;
	timeline_clips.push_back(clip);
	_refresh_timeline_tree();
	_log(String::utf8("[color=#6ee7b7]✔ Layered voiceover onto A1 Timeline:[/color] ") + clip.name);
}

void BoluCinemaEditorPlugin::_on_mixer_volume_changed(double p_val, int p_strip_idx) {
	if (p_strip_idx < 0 || p_strip_idx >= mixer_strips.size()) {
		return;
	}
	MixerStrip &st = mixer_strips.write[p_strip_idx];
	st.db_label->set_text(String::num(p_val, 1) + " dB");
	int bus_idx = AudioServer::get_singleton()->get_bus_index(st.bus_name);
	if (bus_idx != -1) {
		AudioServer::get_singleton()->set_bus_volume_db(bus_idx, p_val);
	}
}

void BoluCinemaEditorPlugin::_on_mixer_mute_toggled(bool p_muted, int p_strip_idx) {
	if (p_strip_idx < 0 || p_strip_idx >= mixer_strips.size()) {
		return;
	}
	int bus_idx = AudioServer::get_singleton()->get_bus_index(mixer_strips[p_strip_idx].bus_name);
	if (bus_idx != -1) {
		AudioServer::get_singleton()->set_bus_mute(bus_idx, p_muted);
	}
}

void BoluCinemaEditorPlugin::_on_mixer_solo_toggled(bool p_solo, int p_strip_idx) {
	if (p_strip_idx < 0 || p_strip_idx >= mixer_strips.size()) {
		return;
	}
	int bus_idx = AudioServer::get_singleton()->get_bus_index(mixer_strips[p_strip_idx].bus_name);
	if (bus_idx != -1) {
		AudioServer::get_singleton()->set_bus_solo(bus_idx, p_solo);
	}
}

// ============================================================================
// DELIVER / FINAL CINEMA MP4 RENDER (FFmpeg Multi-Track + Color Grade + Audio Mix)
// ============================================================================

void BoluCinemaEditorPlugin::_on_render_export_cinema() {
	Vector<TimelineClip> v1_clips;
	Vector<TimelineClip> v2_titles;
	Vector<TimelineClip> a_clips;

	for (const TimelineClip &c : timeline_clips) {
		if (c.track == "V1 Video" && FileAccess::exists(c.file_path)) {
			v1_clips.push_back(c);
		} else if (c.track == "V2 Title") {
			v2_titles.push_back(c);
		} else if ((c.track == "A1 Voiceover" || c.track == "A2 Music/SFX") && FileAccess::exists(c.file_path)) {
			a_clips.push_back(c);
		}
	}

	if (v1_clips.is_empty()) {
		_log("[color=#f0c36d]Add or record at least one V1 Video clip before exporting final cinema MP4.[/color]");
		return;
	}

	const String export_dir = _ensure_cinema_subdir("exports");
	String out_name = export_path_edit->get_text().strip_edges();
	if (out_name.is_empty()) {
		out_name = "bolu_cinema_cut.mp4";
	}
	if (!out_name.ends_with(".mp4")) {
		out_name += ".mp4";
	}
	const String out_path = export_dir.path_join(out_name);

	// Generate transparent PNG title cards for V2 Title clips so overlays render cleanly via FFmpeg overlay
	Vector<String> title_pngs;
	Vector<double> title_starts;
	Vector<double> title_ends;
	if (!v2_titles.is_empty()) {
		const String tmp_dir = _ensure_cinema_subdir(".tmp_titles");
		double cursor_t = 0.0;
		for (int i = 0; i < v2_titles.size(); i++) {
			const TimelineClip &tc = v2_titles[i];
			double dur = tc.trim_out > tc.trim_in ? (tc.trim_out - tc.trim_in) : 4.0;
			String png_path = tmp_dir.path_join(vformat("title_%02d.png", i));
			String py_script =
					"import os, sys; from PIL import Image, ImageDraw, ImageFont; "
					"text, out = sys.argv[1], sys.argv[2]; "
					"img = Image.new('RGBA', (1280, 720), (0, 0, 0, 0)); d = ImageDraw.Draw(img); "
					"fp = next((p for p in ['/System/Library/Fonts/SFNS.ttf','/System/Library/Fonts/HelveticaNeue.ttc','/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf'] if os.path.exists(p)), None); "
					"font = ImageFont.truetype(fp, 34) if fp else ImageFont.load_default(); "
					"bb = d.textbbox((0, 0), text, font=font); tw, th = bb[2]-bb[0], bb[3]-bb[1]; "
					"pad = 18; x0 = max(20, (1280 - tw)//2 - pad); y0 = 605; "
					"d.rounded_rectangle([x0, y0, min(1260, x0 + tw + pad*2), y0 + th + pad], radius=10, fill=(11, 16, 32, 185), outline=(189, 139, 80, 220), width=2); "
					"d.text(((1280 - tw)//2, y0 + pad//2), text, fill=(243, 239, 228, 255), font=font); "
					"img.save(out)";
			List<String> py_args;
			py_args.push_back("-c");
			py_args.push_back(py_script);
			py_args.push_back(tc.overlay_text.left(90));
			py_args.push_back(png_path);
			String py_out;
			int py_code = 0;
#ifdef WINDOWS_ENABLED
			const String py_bin = "python";
#else
			const String py_bin = "python3";
#endif
			if (OS::get_singleton()->execute(py_bin, py_args, &py_out, &py_code, true) == OK && py_code == 0 && FileAccess::exists(png_path)) {
				title_pngs.push_back(png_path);
				title_starts.push_back(cursor_t);
				title_ends.push_back(cursor_t + dur);
			}
			cursor_t += dur;
		}
	}

	// Build FFmpeg multi-track filtergraph (Video concat + Fade + Color Grade + V2 Title Overlays + Mixer Audio)
	List<String> args;
	args.push_back("-y");
	for (const TimelineClip &vc : v1_clips) {
		if (vc.trim_in > 0.0) {
			args.push_back("-ss");
			args.push_back(String::num(vc.trim_in, 2));
		}
		if (vc.trim_out > vc.trim_in) {
			args.push_back("-t");
			args.push_back(String::num(vc.trim_out - vc.trim_in, 2));
		}
		args.push_back("-i");
		args.push_back(vc.file_path);
	}
	int title_base_idx = v1_clips.size();
	for (const String &tp : title_pngs) {
		args.push_back("-i");
		args.push_back(tp);
	}
	int audio_base_idx = title_base_idx + title_pngs.size();
	for (const TimelineClip &ac : a_clips) {
		args.push_back("-i");
		args.push_back(ac.file_path);
	}

	String fc;
	for (int i = 0; i < v1_clips.size(); i++) {
		String fade_fx = (v1_clips[i].transition == "Fade In/Out") ? ",fade=t=in:st=0:d=0.45" : "";
		fc += vformat("[%d:v]scale=1280:720:force_original_aspect_ratio=decrease,pad=1280:720:(ow-iw)/2:(oh-ih)/2,setsar=1%s[v%d];", i, fade_fx, i);
	}
	for (int i = 0; i < v1_clips.size(); i++) {
		fc += vformat("[v%d]", i);
	}
	fc += vformat("concat=n=%d:v=1:a=0[vcat];", v1_clips.size());

	// Apply DaVinci-style color grading filtergraph
	String grade_chain = _build_ffmpeg_color_filter();
	String cur_v = title_pngs.is_empty() ? String("vout") : String("vgraded");
	fc += "[vcat]" + grade_chain + "[" + cur_v + "]";

	// Composite V2 Title / Subtitle overlays cleanly with timed enable windows
	for (int i = 0; i < title_pngs.size(); i++) {
		String next_v = (i == title_pngs.size() - 1) ? String("vout") : vformat("vt%d", i);
		fc += vformat(";%s[%d:v]overlay=0:0:enable='between(t,%.2f,%.2f)'[%s]",
				"[" + cur_v + "]", title_base_idx + i, title_starts[i], title_ends[i], next_v);
		cur_v = next_v;
	}

	// Collect live Sound Mixer dB & Mute states (Master=0, Voiceover=1, SFX=2, Music=3)
	double master_db = mixer_strips.size() > 0 ? mixer_strips[0].vol_slider->get_value() : 0.0;
	bool master_muted = mixer_strips.size() > 0 && mixer_strips[0].mute_btn->is_pressed();
	double vo_bus_db = mixer_strips.size() > 1 ? mixer_strips[1].vol_slider->get_value() : 0.0;
	bool vo_muted = mixer_strips.size() > 1 && mixer_strips[1].mute_btn->is_pressed();
	double music_bus_db = mixer_strips.size() > 3 ? mixer_strips[3].vol_slider->get_value() : 0.0;
	bool music_muted = mixer_strips.size() > 3 && mixer_strips[3].mute_btn->is_pressed();

	// Mix overlaid voiceover + music/SFX tracks + V1 source audio if present
	Vector<String> audio_labels;
	if (!master_muted) {
		for (int i = 0; i < a_clips.size(); i++) {
			bool is_vo = (a_clips[i].track == "A1 Voiceover");
			if ((is_vo && vo_muted) || (!is_vo && music_muted)) {
				continue;
			}
			double total_db = a_clips[i].volume_db + (is_vo ? vo_bus_db : music_bus_db) + master_db;
			int in_idx = audio_base_idx + i;
			String lbl = vformat("a%d", i);
			fc += vformat(";[%d:a]volume=%.1fdB[%s]", in_idx, total_db, lbl);
			audio_labels.push_back(lbl);
		}
		if (audio_labels.is_empty() && v1_clips.size() == 1 && _media_has_audio(v1_clips[0].file_path)) {
			fc += vformat(";[0:a]volume=%.1fdB[a0]", master_db);
			audio_labels.push_back("a0");
		}
		if (audio_labels.size() == 1) {
			fc += vformat(";[%s]anull[aout]", audio_labels[0]);
		} else if (audio_labels.size() > 1) {
			fc += ";";
			for (const String &lbl : audio_labels) {
				fc += "[" + lbl + "]";
			}
			fc += vformat("amix=inputs=%d:duration=longest:dropout_transition=2[aout]", audio_labels.size());
		}
	}

	args.push_back("-filter_complex");
	args.push_back(fc);
	args.push_back("-map");
	args.push_back("[vout]");
	if (!audio_labels.is_empty()) {
		args.push_back("-map");
		args.push_back("[aout]");
		args.push_back("-c:a");
		args.push_back("aac");
		args.push_back("-b:a");
		args.push_back("192k");
	}
	args.push_back("-c:v");
	args.push_back("libx264");
	args.push_back("-crf");
	args.push_back(export_quality_option->get_selected() == 0 ? "16" : "21");
	args.push_back("-pix_fmt");
	args.push_back("yuv420p");
	args.push_back(out_path);

	_log(String::utf8("[color=#bd8b50]▶ Rendering final Cinema MP4 (Color Grade + Titles + Multi-Track Audio Mix)...[/color]"));
	String output;
	int exit_code = 0;
	OS::get_singleton()->execute(_resolve_ffmpeg(), args, &output, &exit_code, true);
	if (exit_code != 0 || !FileAccess::exists(out_path)) {
		_log("[color=#ff6b6b]Cinema Export failed (code " + itos(exit_code) + "):[/color] " + output.strip_edges().right(450));
		return;
	}

	if (EditorFileSystem::get_singleton()) {
		EditorFileSystem::get_singleton()->scan();
	}
	_log(String::utf8("[color=#6ee7b7]✔ Final Cinema MP4 exported:[/color] ") + out_path);
	_load_preview_video(out_path);
	if (studio_tabs) {
		studio_tabs->set_current_tab(1);
	}
}

void BoluCinemaEditorPlugin::_on_open_exports_folder() {
	OS::get_singleton()->shell_open("file://" + _ensure_cinema_subdir("exports"));
}

// ============================================================================
// TAB 5: AI CINEMATIC STUDIO & GAME ASSET AUTOMATION
// ============================================================================

void BoluCinemaEditorPlugin::_build_ai_studio_tab(TabContainer *p_tabs) {
	VBoxContainer *root = memnew(VBoxContainer);
	root->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	root->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	root->add_theme_constant_override("separation", 8 * EDSCALE);

	ScrollContainer *sc = _wrap_hvscroll(root, "AICinematicStudio");
	p_tabs->add_child(sc);
	p_tabs->set_tab_title(p_tabs->get_tab_count() - 1, String::utf8("5. AI Cinematic Studio"));

	// Top Banner: Native Desktop Pricing & Wallet Summary (zero external website needed)
	HBoxContainer *top_bar = memnew(HBoxContainer);
	top_bar->add_theme_constant_override("separation", 8 * EDSCALE);
	root->add_child(_wrap_hscroll(top_bar, 36 * EDSCALE));

	Label *pricing_lbl = memnew(Label(String::utf8("Bólú Desktop AI  •  Sunny Voice & AI Pictures: FREE  •  Whole-App Pro License: $25/yr  •  AI Video / Game Cutscenes: $0.90/sec ($5 min wallet)")));
	pricing_lbl->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	top_bar->add_child(pricing_lbl);

	ai_wallet_label = memnew(Label("Wallet: $0.00"));
	top_bar->add_child(ai_wallet_label);

	Button *btn_w_refresh = memnew(Button("Refresh Wallet"));
	btn_w_refresh->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_ai_refresh_wallet));
	top_bar->add_child(btn_w_refresh);

	// Prompt & AI Scene Director
	HBoxContainer *prompt_hdr = memnew(HBoxContainer);
	root->add_child(prompt_hdr);

	Label *plbl = memnew(Label("Game Cutscene / Animation / Voice / Concept Art Prompt:"));
	plbl->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	prompt_hdr->add_child(plbl);

	Button *btn_expand = memnew(Button(String::utf8("✦ AI Expand Scene (Free)")));
	btn_expand->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_ai_expand_prompt));
	prompt_hdr->add_child(btn_expand);

	ai_prompt_edit = memnew(TextEdit);
	ai_prompt_edit->set_custom_minimum_size(Size2(0, 110 * EDSCALE));
	ai_prompt_edit->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	ai_prompt_edit->set_line_wrapping_mode(TextEdit::LINE_WRAPPING_BOUNDARY);
	ai_prompt_edit->set_placeholder("Describe your game cutscene, character voice line, or concept art... e.g. Hero knight enters a glowing fusion chamber as sparks rain down.");
	root->add_child(ai_prompt_edit);

	// Generation Parameters Bar
	HBoxContainer *params = memnew(HBoxContainer);
	params->add_theme_constant_override("separation", 8 * EDSCALE);
	root->add_child(_wrap_hscroll(params, 36 * EDSCALE));

	params->add_child(memnew(Label("Duration (sec):")));
	ai_duration_spin = memnew(SpinBox);
	ai_duration_spin->set_min(1);
	ai_duration_spin->set_max(15);
	ai_duration_spin->set_step(1);
	ai_duration_spin->set_value(5);
	ai_duration_spin->connect("value_changed", callable_mp(this, &BoluCinemaEditorPlugin::_on_ai_duration_changed));
	params->add_child(ai_duration_spin);

	params->add_child(memnew(Label("Aspect:")));
	ai_aspect_option = memnew(OptionButton);
	ai_aspect_option->add_item("16:9", 0);
	ai_aspect_option->add_item("9:16", 1);
	ai_aspect_option->add_item("1:1", 2);
	ai_aspect_option->add_item("4:3", 3);
	params->add_child(ai_aspect_option);

	params->add_child(memnew(Label("Resolution:")));
	ai_resolution_option = memnew(OptionButton);
	ai_resolution_option->add_item("720P", 0);
	ai_resolution_option->add_item("480P", 1);
	ai_resolution_option->add_item("1080P", 2);
	params->add_child(ai_resolution_option);

	params->add_child(memnew(Label("Sunny Voice:")));
	ai_voice_option = memnew(OptionButton);
	ai_voice_option->add_item("Sunny Narrator", 0);
	ai_voice_option->set_item_metadata(0, "sunny_narrator");
	ai_voice_option->add_item("Sunny Warm", 1);
	ai_voice_option->set_item_metadata(1, "sunny_warm");
	ai_voice_option->add_item("Sunny Hero", 2);
	ai_voice_option->set_item_metadata(2, "sunny_hero");
	ai_voice_option->add_item("Sunny Cinematic", 3);
	ai_voice_option->set_item_metadata(3, "sunny_cinematic");
	params->add_child(ai_voice_option);

	ai_cost_label = memnew(Label("Est. Video Cost: $4.50 (5s x $0.90/s)"));
	params->add_child(ai_cost_label);

	// Action Buttons: Free Voice, Free Picture, Paid Video/Game Animation
	HBoxContainer *actions = memnew(HBoxContainer);
	actions->add_theme_constant_override("separation", 10 * EDSCALE);
	root->add_child(_wrap_hscroll(actions, 40 * EDSCALE));

	Button *btn_voice = memnew(Button(String::utf8("🎙 Generate Voice (FREE · Sunny 24kHz)")));
	btn_voice->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_ai_generate_voice));
	actions->add_child(btn_voice);

	Button *btn_pic = memnew(Button(String::utf8("🖼 Generate Picture / Concept Art (FREE)")));
	btn_pic->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_ai_generate_picture));
	actions->add_child(btn_pic);

	Button *btn_vid = memnew(Button(String::utf8("🎬 Generate AI Video / Game Cutscene ($0.90/sec)")));
	btn_vid->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_ai_generate_video));
	actions->add_child(btn_vid);

	// --- Native Account Registration, Login & Password Reset ---
	root->add_child(memnew(HSeparator));
	Label *acct_hdr = memnew(Label(String::utf8("Bólú Account, Whole-App License ($25/yr) & In-App Video Wallet ($5+ min)")));
	acct_hdr->set_theme_type_variation("HeaderSmall");
	root->add_child(acct_hdr);

	HBoxContainer *auth_bar = memnew(HBoxContainer);
	auth_bar->add_theme_constant_override("separation", 6 * EDSCALE);
	root->add_child(_wrap_hscroll(auth_bar, 38 * EDSCALE));

	auth_bar->add_child(memnew(Label("Email:")));
	ai_email_edit = memnew(LineEdit);
	ai_email_edit->set_custom_minimum_size(Size2(180 * EDSCALE, 0));
	ai_email_edit->set_placeholder("you@domain.com");
	if (EditorSettings::get_singleton() && EditorSettings::get_singleton()->has_setting("bolu/cinema/account_email")) {
		active_account_email = String(EditorSettings::get_singleton()->get_setting("bolu/cinema/account_email")).strip_edges();
		ai_email_edit->set_text(active_account_email);
	}
	auth_bar->add_child(ai_email_edit);

	auth_bar->add_child(memnew(Label("Username:")));
	ai_username_edit = memnew(LineEdit);
	ai_username_edit->set_custom_minimum_size(Size2(130 * EDSCALE, 0));
	ai_username_edit->set_placeholder("CreatorName");
	auth_bar->add_child(ai_username_edit);

	auth_bar->add_child(memnew(Label("Password:")));
	ai_password_edit = memnew(LineEdit);
	ai_password_edit->set_secret(true);
	ai_password_edit->set_custom_minimum_size(Size2(130 * EDSCALE, 0));
	ai_password_edit->set_placeholder("min 8 chars");
	auth_bar->add_child(ai_password_edit);

	Button *btn_reg = memnew(Button("Register"));
	btn_reg->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_ai_register));
	auth_bar->add_child(btn_reg);

	Button *btn_login = memnew(Button("Sign In"));
	btn_login->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_ai_login));
	auth_bar->add_child(btn_login);

	Button *btn_logout = memnew(Button("Sign Out"));
	btn_logout->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_ai_logout));
	auth_bar->add_child(btn_logout);

	// Forgot / Reset Password Bar
	HBoxContainer *reset_bar = memnew(HBoxContainer);
	reset_bar->add_theme_constant_override("separation", 6 * EDSCALE);
	root->add_child(_wrap_hscroll(reset_bar, 36 * EDSCALE));

	Button *btn_forgot = memnew(Button("Forgot Password (Send Code)"));
	btn_forgot->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_ai_forgot_password));
	reset_bar->add_child(btn_forgot);

	reset_bar->add_child(memnew(Label("6-Digit Code:")));
	ai_reset_code_edit = memnew(LineEdit);
	ai_reset_code_edit->set_custom_minimum_size(Size2(90 * EDSCALE, 0));
	ai_reset_code_edit->set_placeholder("123456");
	reset_bar->add_child(ai_reset_code_edit);

	reset_bar->add_child(memnew(Label("New Password:")));
	ai_new_password_edit = memnew(LineEdit);
	ai_new_password_edit->set_secret(true);
	ai_new_password_edit->set_custom_minimum_size(Size2(130 * EDSCALE, 0));
	ai_new_password_edit->set_placeholder("min 8 chars");
	reset_bar->add_child(ai_new_password_edit);

	Button *btn_reset = memnew(Button("Reset Password"));
	btn_reset->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_ai_reset_password));
	reset_bar->add_child(btn_reset);

	// In-App Wallet Funding ($5+ min via Square) & Whole-App Keygen License Bar
	HBoxContainer *wallet_bar = memnew(HBoxContainer);
	wallet_bar->add_theme_constant_override("separation", 8 * EDSCALE);
	root->add_child(_wrap_hscroll(wallet_bar, 38 * EDSCALE));

	wallet_bar->add_child(memnew(Label("Fund Wallet (USD, min $5):")));
	ai_wallet_fund_spin = memnew(SpinBox);
	ai_wallet_fund_spin->set_min(5);
	ai_wallet_fund_spin->set_max(1000);
	ai_wallet_fund_spin->set_step(1);
	ai_wallet_fund_spin->set_value(5);
	wallet_bar->add_child(ai_wallet_fund_spin);

	Button *btn_fund = memnew(Button("Fund Wallet via Square ($5+)"));
	btn_fund->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_ai_fund_wallet));
	wallet_bar->add_child(btn_fund);

	wallet_bar->add_child(memnew(Label("Order ID:")));
	ai_order_id_edit = memnew(LineEdit);
	ai_order_id_edit->set_custom_minimum_size(Size2(180 * EDSCALE, 0));
	ai_order_id_edit->set_placeholder("Auto-filled after Checkout");
	wallet_bar->add_child(ai_order_id_edit);

	Button *btn_confirm = memnew(Button("Confirm Payment"));
	btn_confirm->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_ai_confirm_payment));
	wallet_bar->add_child(btn_confirm);

	// Subscription & Keygen Machine-Bound License Bar
	HBoxContainer *billing_bar = memnew(HBoxContainer);
	billing_bar->add_theme_constant_override("separation", 8 * EDSCALE);
	root->add_child(_wrap_hscroll(billing_bar, 38 * EDSCALE));

	billing_bar->add_child(memnew(Label(String::utf8("Bólú License Key:"))));
	ai_license_edit = memnew(LineEdit);
	ai_license_edit->set_custom_minimum_size(Size2(240 * EDSCALE, 0));
	ai_license_edit->set_placeholder("Paste Keygen license key");
	if (EditorSettings::get_singleton() && EditorSettings::get_singleton()->has_setting("bolu/cinema/license_key")) {
		ai_license_edit->set_text(String(EditorSettings::get_singleton()->get_setting("bolu/cinema/license_key")));
	}
	billing_bar->add_child(ai_license_edit);

	Button *btn_activate = memnew(Button("Activate This PC (Keygen)"));
	btn_activate->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_ai_activate_license));
	billing_bar->add_child(btn_activate);

	Button *btn_sub = memnew(Button("Subscribe Pro ($25/yr)"));
	btn_sub->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_ai_open_subscription));
	billing_bar->add_child(btn_sub);

	Button *btn_check = memnew(Button("Check Status"));
	btn_check->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_ai_check_billing));
	billing_bar->add_child(btn_check);

	ai_billing_status_label = memnew(Label("Free Sunny Voice & AI Pictures ready • Fund wallet ($5+ min) for $0.90/sec AI Video"));
	root->add_child(ai_billing_status_label);
}

void BoluCinemaEditorPlugin::_on_story_ai_assist(const String &p_mode) {
	String studio_dir = _resolve_cinematic_studio_dir();
	if (studio_dir.is_empty()) {
		_log("[color=#ff6b6b]bolu_engine_bridge.py not found in tools/bolu_cinematic.[/color]");
		return;
	}
	String prompt = story_ai_prompt_edit ? story_ai_prompt_edit->get_text().strip_edges() : String();
	String current = script_edit ? script_edit->get_text() : String();
	if (p_mode == "story_write" && prompt.is_empty() && current.strip_edges().is_empty()) {
		_log("[color=#ff6b6b]Enter a story idea in the AI Story Assistant box first.[/color]");
		return;
	}
	String tmp_file = _ensure_cinema_subdir("tmp").path_join("story_assist_in.txt");
	{
		Ref<FileAccess> fa = FileAccess::open(tmp_file, FileAccess::WRITE);
		if (fa.is_valid()) {
			fa->store_string(current);
		}
	}

	List<String> args;
	args.push_back(studio_dir.path_join("bolu_engine_bridge.py"));
	args.push_back("--cloud-url");
	args.push_back(_resolve_cloud_url());
	args.push_back("assist");
	args.push_back("--mode");
	args.push_back(p_mode);
	args.push_back("--prompt");
	args.push_back(prompt);
	args.push_back("--content-file");
	args.push_back(tmp_file);

	_log(String::utf8("[color=#bd8b50]✦ Running Free Bólú AI Story Assistant (") + p_mode + ")...[/color]");
	String out;
	int exit_code = 0;
	OS::get_singleton()->execute("python3", args, &out, &exit_code, true);
	Variant parsed = JSON::parse_string(out.strip_edges());
	if (exit_code == 0 && parsed.get_type() == Variant::DICTIONARY) {
		Dictionary d = parsed;
		if (d.get("ok", false)) {
			String text = String(d.get("text", "")).strip_edges();
			if (p_mode == "story_summarize") {
				_log(String::utf8("[color=#6ee7b7]✔ AI Story Summary (FREE):[/color]\n") + text);
			} else if (script_edit && !text.is_empty()) {
				script_edit->set_text(text);
				_parse_script_to_shots();
				_log(String::utf8("[color=#6ee7b7]✔ Screenplay updated by Free Bólú AI & Storyboard parsed.[/color]"));
			}
			return;
		}
	}
	_log("[color=#ff6b6b]AI Story Assistant note:[/color] " + out.strip_edges().right(350));
}

void BoluCinemaEditorPlugin::_on_ai_duration_changed(double p_val) {
	if (!ai_cost_label) {
		return;
	}
	int secs = MAX(1, MIN(15, (int)Math::round(p_val)));
	double cost = secs * 0.90;
	ai_cost_label->set_text(vformat("Est. Video Cost: $%.2f (%ds x $0.90/s)", cost, secs));
}

void BoluCinemaEditorPlugin::_on_launch_ai_cinematic_studio() {
	if (studio_tabs) {
		studio_tabs->set_current_tab(studio_tabs->get_tab_count() - 1);
	}
	_log(String::utf8("[color=#6ee7b7]✦ Opened native Bólú AI Cinematic Studio inside desktop editor.[/color]"));
}

void BoluCinemaEditorPlugin::_on_ai_expand_prompt() {
	String prompt = ai_prompt_edit ? ai_prompt_edit->get_text().strip_edges() : String();
	if (prompt.is_empty()) {
		_log("[color=#ff6b6b]Enter a short game scene idea first.[/color]");
		return;
	}
	String studio_dir = _resolve_cinematic_studio_dir();
	if (studio_dir.is_empty()) {
		_log("[color=#ff6b6b]bolu_engine_bridge.py not found in tools/bolu_cinematic.[/color]");
		return;
	}
	String license_key = ai_license_edit ? ai_license_edit->get_text().strip_edges() : String();
	List<String> args;
	args.push_back(studio_dir.path_join("bolu_engine_bridge.py"));
	args.push_back("--cloud-url");
	args.push_back(_resolve_cloud_url());
	if (!license_key.is_empty()) {
		args.push_back("--license-key");
		args.push_back(license_key);
	}
	args.push_back("direct");
	args.push_back("--prompt");
	args.push_back(prompt);
	args.push_back("--aspect");
	args.push_back(ai_aspect_option ? ai_aspect_option->get_item_text(ai_aspect_option->get_selected()) : "16:9");

	_log(String::utf8("[color=#bd8b50]✦ Expanding scene with Free Bolu AI Director...[/color]"));
	String out;
	int exit_code = 0;
	OS::get_singleton()->execute("python3", args, &out, &exit_code, true);
	Variant parsed = JSON::parse_string(out.strip_edges());
	if (exit_code == 0 && parsed.get_type() == Variant::DICTIONARY) {
		Dictionary d = parsed;
		if (d.get("ok", false)) {
			String directed = String(d.get("directed_prompt", prompt));
			if (ai_prompt_edit && !directed.is_empty()) {
				ai_prompt_edit->set_text(directed);
			}
			_log(String::utf8("[color=#6ee7b7]✔ Scene expanded (FREE).[/color]"));
			return;
		}
	}
	_log("[color=#ff6b6b]AI Expand failed:[/color] " + out.strip_edges().right(350));
}

void BoluCinemaEditorPlugin::_on_ai_generate_voice() {
	String text = ai_prompt_edit ? ai_prompt_edit->get_text().strip_edges() : String();
	if (text.is_empty()) {
		_log("[color=#ff6b6b]Enter dialogue or narration text in the prompt box first.[/color]");
		return;
	}
	String studio_dir = _resolve_cinematic_studio_dir();
	if (studio_dir.is_empty()) {
		_log("[color=#ff6b6b]bolu_engine_bridge.py not found in tools/bolu_cinematic.[/color]");
		return;
	}
	String vo_dir = _ensure_cinema_subdir("vo");
	String out_path = vo_dir.path_join("sunny_vo_" + itos(OS::get_singleton()->get_unix_time()) + ".wav");
	String voice = "sunny_narrator";
	if (ai_voice_option && ai_voice_option->get_selected() >= 0) {
		Variant vmeta = ai_voice_option->get_selected_metadata();
		if (vmeta.get_type() == Variant::STRING && !String(vmeta).is_empty()) {
			voice = String(vmeta);
		}
	}
	String license_key = ai_license_edit ? ai_license_edit->get_text().strip_edges() : String();

	List<String> args;
	args.push_back(studio_dir.path_join("bolu_engine_bridge.py"));
	args.push_back("--cloud-url");
	args.push_back(_resolve_cloud_url());
	if (!license_key.is_empty()) {
		args.push_back("--license-key");
		args.push_back(license_key);
	}
	args.push_back("voice");
	args.push_back("--text");
	args.push_back(text);
	args.push_back("--voice");
	args.push_back(voice);
	args.push_back("--out");
	args.push_back(out_path);

	_log(String::utf8("[color=#bd8b50]🎙 Generating Free Sunny 24kHz Voice...[/color]"));
	String out;
	int exit_code = 0;
	OS::get_singleton()->execute("python3", args, &out, &exit_code, true);
	if (exit_code == 0 && FileAccess::exists(out_path)) {
		latest_vo_path = out_path;
		TimelineClip clip;
		clip.name = out_path.get_file();
		clip.track = "A1 Voiceover";
		clip.file_path = out_path;
		timeline_clips.push_back(clip);
		_refresh_timeline_tree();
		_refresh_vo_takes_list();
		if (EditorFileSystem::get_singleton()) {
			EditorFileSystem::get_singleton()->scan();
		}
		_log(String::utf8("[color=#6ee7b7]✔ Free Sunny Voice saved & added to A1 Voiceover:[/color] ") + out_path);
		return;
	}
	_log("[color=#ff6b6b]Sunny Voice generation failed:[/color] " + out.strip_edges().right(350));
}

void BoluCinemaEditorPlugin::_on_ai_generate_picture() {
	String prompt = ai_prompt_edit ? ai_prompt_edit->get_text().strip_edges() : String();
	if (prompt.is_empty()) {
		_log("[color=#ff6b6b]Enter a concept art or storyboard prompt first.[/color]");
		return;
	}
	String studio_dir = _resolve_cinematic_studio_dir();
	if (studio_dir.is_empty()) {
		_log("[color=#ff6b6b]bolu_engine_bridge.py not found in tools/bolu_cinematic.[/color]");
		return;
	}
	String pic_dir = _ensure_cinema_subdir("pictures");
	String out_path = pic_dir.path_join("bolu_pic_" + itos(OS::get_singleton()->get_unix_time()) + ".jpg");
	String aspect = ai_aspect_option ? ai_aspect_option->get_item_text(ai_aspect_option->get_selected()) : "16:9";
	String license_key = ai_license_edit ? ai_license_edit->get_text().strip_edges() : String();

	List<String> args;
	args.push_back(studio_dir.path_join("bolu_engine_bridge.py"));
	args.push_back("--cloud-url");
	args.push_back(_resolve_cloud_url());
	if (!license_key.is_empty()) {
		args.push_back("--license-key");
		args.push_back(license_key);
	}
	args.push_back("picture");
	args.push_back("--prompt");
	args.push_back(prompt);
	args.push_back("--aspect");
	args.push_back(aspect);
	args.push_back("--out");
	args.push_back(out_path);

	_log(String::utf8("[color=#bd8b50]🖼 Generating Free AI Picture / Concept Art...[/color]"));
	String out;
	int exit_code = 0;
	OS::get_singleton()->execute("python3", args, &out, &exit_code, true);
	if (exit_code == 0 && FileAccess::exists(out_path)) {
		if (EditorFileSystem::get_singleton()) {
			EditorFileSystem::get_singleton()->scan();
		}
		_load_preview_image(out_path, "AI Picture (FREE): " + out_path.get_file());
		_log(String::utf8("[color=#6ee7b7]✔ Free AI Picture saved to project:[/color] ") + out_path);
		if (studio_tabs) {
			studio_tabs->set_current_tab(1);
		}
		return;
	}
	_log("[color=#ff6b6b]AI Picture generation failed:[/color] " + out.strip_edges().right(350));
}

void BoluCinemaEditorPlugin::_on_ai_generate_video() {
	String prompt = ai_prompt_edit ? ai_prompt_edit->get_text().strip_edges() : String();
	if (prompt.is_empty()) {
		_log("[color=#ff6b6b]Enter a game cutscene or animation prompt first.[/color]");
		return;
	}
	String studio_dir = _resolve_cinematic_studio_dir();
	if (studio_dir.is_empty()) {
		_log("[color=#ff6b6b]bolu_engine_bridge.py not found in tools/bolu_cinematic.[/color]");
		return;
	}
	String license_key = ai_license_edit ? ai_license_edit->get_text().strip_edges() : String();
	if (EditorSettings::get_singleton() && !license_key.is_empty()) {
		EditorSettings::get_singleton()->set_setting("bolu/cinema/license_key", license_key);
	}
	int duration = ai_duration_spin ? MAX(1, MIN(15, (int)Math::round(ai_duration_spin->get_value()))) : 5;
	String aspect = ai_aspect_option ? ai_aspect_option->get_item_text(ai_aspect_option->get_selected()) : "16:9";
	String res = ai_resolution_option ? ai_resolution_option->get_item_text(ai_resolution_option->get_selected()) : "720P";
	String renders_dir = _ensure_cinema_subdir("renders");
	String out_path = renders_dir.path_join("bolu_cutscene_" + itos(OS::get_singleton()->get_unix_time()) + ".mp4");

	String acct = active_account_email.is_empty() && ai_email_edit ? ai_email_edit->get_text().strip_edges() : active_account_email;
	List<String> args;
	args.push_back(studio_dir.path_join("bolu_engine_bridge.py"));
	args.push_back("--cloud-url");
	args.push_back(_resolve_cloud_url());
	if (!license_key.is_empty()) {
		args.push_back("--license-key");
		args.push_back(license_key);
	}
	if (!acct.is_empty()) {
		args.push_back("--account");
		args.push_back(acct);
	}
	args.push_back("video");
	args.push_back("--prompt");
	args.push_back(prompt);
	args.push_back("--duration");
	args.push_back(itos(duration));
	args.push_back("--aspect");
	args.push_back(aspect);
	args.push_back("--resolution");
	args.push_back(res);
	args.push_back("--out");
	args.push_back(out_path);

	_log(vformat("[color=#bd8b50]Generating AI Game Cutscene (%ds, %s, est. $%.2f)...[/color]", duration, res, duration * 0.90));
	String out;
	int exit_code = 0;
	OS::get_singleton()->execute("python3", args, &out, &exit_code, true);
	if (exit_code == 0 && FileAccess::exists(out_path)) {
		TimelineClip clip;
		clip.name = out_path.get_file();
		clip.track = "V1 Video";
		clip.file_path = out_path;
		timeline_clips.push_back(clip);
		_refresh_timeline_tree();
		if (EditorFileSystem::get_singleton()) {
			EditorFileSystem::get_singleton()->scan();
		}
		_load_preview_video(out_path);
		_log(String::utf8("[color=#6ee7b7]✔ AI Game Cutscene saved & added to V1 Video:[/color] ") + out_path);
		if (studio_tabs) {
			studio_tabs->set_current_tab(1);
		}
		return;
	}
	Variant parsed_err = JSON::parse_string(out.strip_edges());
	if (parsed_err.get_type() == Variant::DICTIONARY) {
		Dictionary ed = parsed_err;
		String emsg = String(ed.get("error", ""));
		if (!emsg.is_empty()) {
			if (ai_billing_status_label) {
				ai_billing_status_label->set_text(emsg);
			}
			_log("[color=#ff6b6b]" + emsg + "[/color]");
			return;
		}
	}
	_log("[color=#ff6b6b]AI Video generation note:[/color] " + out.strip_edges().right(420));
}

void BoluCinemaEditorPlugin::_on_ai_register() {
	String studio_dir = _resolve_cinematic_studio_dir();
	if (studio_dir.is_empty() || !ai_email_edit || !ai_username_edit || !ai_password_edit) {
		return;
	}
	String email = ai_email_edit->get_text().strip_edges();
	String uname = ai_username_edit->get_text().strip_edges();
	String pw = ai_password_edit->get_text();
	List<String> args;
	args.push_back(studio_dir.path_join("bolu_engine_bridge.py"));
	args.push_back("--cloud-url");
	args.push_back(_resolve_cloud_url());
	args.push_back("register");
	args.push_back("--email");
	args.push_back(email);
	args.push_back("--name");
	args.push_back(uname);
	args.push_back("--password");
	args.push_back(pw);

	String out;
	int exit_code = 0;
	OS::get_singleton()->execute("python3", args, &out, &exit_code, true);
	Variant parsed = JSON::parse_string(out.strip_edges());
	if (parsed.get_type() == Variant::DICTIONARY) {
		Dictionary d = parsed;
		if (d.get("ok", false)) {
			active_account_email = email.to_lower();
			active_wallet_usd = 0.0;
			if (EditorSettings::get_singleton()) {
				EditorSettings::get_singleton()->set_setting("bolu/cinema/account_email", active_account_email);
			}
			if (ai_wallet_label) {
				ai_wallet_label->set_text("Wallet: $0.00");
			}
			if (ai_billing_status_label) {
				ai_billing_status_label->set_text(String::utf8("Registered ") + active_account_email + String::utf8(" · Fund wallet ($5+ min) for paid AI Video."));
			}
			_log("[color=#6ee7b7]Account registered:[/color] " + active_account_email);
			return;
		}
		String err = String(d.get("error", "Registration failed"));
		if (ai_billing_status_label) {
			ai_billing_status_label->set_text(err);
		}
		_log("[color=#ff6b6b]" + err + "[/color]");
		return;
	}
	_log("[color=#ff6b6b]Registration error:[/color] " + out.strip_edges().right(300));
}

void BoluCinemaEditorPlugin::_on_ai_login() {
	String studio_dir = _resolve_cinematic_studio_dir();
	if (studio_dir.is_empty() || !ai_email_edit || !ai_password_edit) {
		return;
	}
	String email = ai_email_edit->get_text().strip_edges();
	String pw = ai_password_edit->get_text();
	List<String> args;
	args.push_back(studio_dir.path_join("bolu_engine_bridge.py"));
	args.push_back("--cloud-url");
	args.push_back(_resolve_cloud_url());
	args.push_back("login");
	args.push_back("--email");
	args.push_back(email);
	args.push_back("--password");
	args.push_back(pw);

	String out;
	int exit_code = 0;
	OS::get_singleton()->execute("python3", args, &out, &exit_code, true);
	Variant parsed = JSON::parse_string(out.strip_edges());
	if (parsed.get_type() == Variant::DICTIONARY) {
		Dictionary d = parsed;
		if (d.get("ok", false)) {
			Dictionary u = d.get("user", Dictionary());
			active_account_email = String(u.get("email", email)).to_lower();
			active_wallet_usd = double(u.get("wallet_balance_usd", 0.0));
			String lic = String(u.get("license_key", ""));
			if (EditorSettings::get_singleton()) {
				EditorSettings::get_singleton()->set_setting("bolu/cinema/account_email", active_account_email);
				if (!lic.is_empty()) {
					EditorSettings::get_singleton()->set_setting("bolu/cinema/license_key", lic);
				}
			}
			if (ai_license_edit && !lic.is_empty()) {
				ai_license_edit->set_text(lic);
			}
			if (ai_wallet_label) {
				ai_wallet_label->set_text(vformat("Wallet: $%.2f", active_wallet_usd));
			}
			if (ai_billing_status_label) {
				ai_billing_status_label->set_text(vformat(String::utf8("Signed in as %s · Wallet: $%.2f"), active_account_email, active_wallet_usd));
			}
			_log(vformat("[color=#6ee7b7]Signed in as %s (Wallet: $%.2f)[/color]", active_account_email, active_wallet_usd));
			return;
		}
		String err = String(d.get("error", "Sign-in failed"));
		if (ai_billing_status_label) {
			ai_billing_status_label->set_text(err);
		}
		_log("[color=#ff6b6b]" + err + "[/color]");
	}
}

void BoluCinemaEditorPlugin::_on_ai_logout() {
	active_account_email = String();
	active_wallet_usd = 0.0;
	if (EditorSettings::get_singleton()) {
		EditorSettings::get_singleton()->set_setting("bolu/cinema/account_email", "");
	}
	if (ai_wallet_label) {
		ai_wallet_label->set_text("Wallet: $0.00");
	}
	if (ai_billing_status_label) {
		ai_billing_status_label->set_text("Signed out.");
	}
	_log(String::utf8("Signed out of Bólú Account."));
}

void BoluCinemaEditorPlugin::_on_ai_forgot_password() {
	String studio_dir = _resolve_cinematic_studio_dir();
	if (studio_dir.is_empty() || !ai_email_edit) {
		return;
	}
	String email = ai_email_edit->get_text().strip_edges();
	List<String> args;
	args.push_back(studio_dir.path_join("bolu_engine_bridge.py"));
	args.push_back("--cloud-url");
	args.push_back(_resolve_cloud_url());
	args.push_back("forgot-password");
	args.push_back("--email");
	args.push_back(email);

	String out;
	int exit_code = 0;
	OS::get_singleton()->execute("python3", args, &out, &exit_code, true);
	Variant parsed = JSON::parse_string(out.strip_edges());
	if (parsed.get_type() == Variant::DICTIONARY) {
		Dictionary d = parsed;
		if (d.get("ok", false)) {
			String code = String(d.get("reset_code", ""));
			if (!code.is_empty() && ai_reset_code_edit) {
				ai_reset_code_edit->set_text(code);
			}
			String msg = String(d.get("message", "Reset code sent."));
			if (ai_billing_status_label) {
				ai_billing_status_label->set_text(msg);
			}
			_log("[color=#6ee7b7]" + msg + "[/color]");
			return;
		}
		_log("[color=#ff6b6b]" + String(d.get("error", "Reset request failed")) + "[/color]");
	}
}

void BoluCinemaEditorPlugin::_on_ai_reset_password() {
	String studio_dir = _resolve_cinematic_studio_dir();
	if (studio_dir.is_empty() || !ai_email_edit || !ai_reset_code_edit || !ai_new_password_edit) {
		return;
	}
	List<String> args;
	args.push_back(studio_dir.path_join("bolu_engine_bridge.py"));
	args.push_back("--cloud-url");
	args.push_back(_resolve_cloud_url());
	args.push_back("reset-password");
	args.push_back("--email");
	args.push_back(ai_email_edit->get_text().strip_edges());
	args.push_back("--code");
	args.push_back(ai_reset_code_edit->get_text().strip_edges());
	args.push_back("--new-password");
	args.push_back(ai_new_password_edit->get_text());

	String out;
	int exit_code = 0;
	OS::get_singleton()->execute("python3", args, &out, &exit_code, true);
	Variant parsed = JSON::parse_string(out.strip_edges());
	if (parsed.get_type() == Variant::DICTIONARY) {
		Dictionary d = parsed;
		if (d.get("ok", false)) {
			String msg = String(d.get("message", "Password updated."));
			if (ai_billing_status_label) {
				ai_billing_status_label->set_text(msg);
			}
			_log("[color=#6ee7b7]" + msg + "[/color]");
			return;
		}
		_log("[color=#ff6b6b]" + String(d.get("error", "Password reset failed")) + "[/color]");
	}
}

void BoluCinemaEditorPlugin::_on_ai_refresh_wallet() {
	String studio_dir = _resolve_cinematic_studio_dir();
	String acct = active_account_email.is_empty() && ai_email_edit ? ai_email_edit->get_text().strip_edges() : active_account_email;
	if (studio_dir.is_empty() || acct.is_empty()) {
		return;
	}
	List<String> args;
	args.push_back(studio_dir.path_join("bolu_engine_bridge.py"));
	args.push_back("--cloud-url");
	args.push_back(_resolve_cloud_url());
	args.push_back("--account");
	args.push_back(acct);
	args.push_back("wallet");

	String out;
	int exit_code = 0;
	OS::get_singleton()->execute("python3", args, &out, &exit_code, true);
	Variant parsed = JSON::parse_string(out.strip_edges());
	if (parsed.get_type() == Variant::DICTIONARY) {
		Dictionary d = parsed;
		if (d.get("ok", false)) {
			active_wallet_usd = double(d.get("balance_usd", 0.0));
			if (ai_wallet_label) {
				ai_wallet_label->set_text(vformat("Wallet: $%.2f", active_wallet_usd));
			}
			_log(vformat("[color=#6ee7b7]Wallet Balance (%s): $%.2f[/color]", acct, active_wallet_usd));
		}
	}
}

void BoluCinemaEditorPlugin::_on_ai_fund_wallet() {
	String studio_dir = _resolve_cinematic_studio_dir();
	String acct = active_account_email.is_empty() && ai_email_edit ? ai_email_edit->get_text().strip_edges() : active_account_email;
	if (studio_dir.is_empty() || acct.is_empty()) {
		_log("[color=#ff6b6b]Sign in or enter your account email first before funding your wallet.[/color]");
		return;
	}
	double amt = ai_wallet_fund_spin ? ai_wallet_fund_spin->get_value() : 5.0;
	if (amt < 5.0) {
		_log("[color=#ff6b6b]Minimum wallet funding amount is $5.00.[/color]");
		return;
	}
	List<String> args;
	args.push_back(studio_dir.path_join("bolu_engine_bridge.py"));
	args.push_back("--cloud-url");
	args.push_back(_resolve_cloud_url());
	args.push_back("--account");
	args.push_back(acct);
	args.push_back("checkout");
	args.push_back("--kind");
	args.push_back("topup");
	args.push_back("--amount");
	args.push_back(String::num(amt, 2));

	String out;
	int exit_code = 0;
	OS::get_singleton()->execute("python3", args, &out, &exit_code, true);
	Variant parsed = JSON::parse_string(out.strip_edges());
	if (parsed.get_type() == Variant::DICTIONARY) {
		Dictionary d = parsed;
		if (d.get("ok", false)) {
			String url = String(d.get("checkout_url", ""));
			String oid = String(d.get("order_id", ""));
			if (ai_order_id_edit) {
				ai_order_id_edit->set_text(oid);
			}
			_log(vformat("[color=#6ee7b7]Square Checkout ($%.2f) opened. Complete payment then click Confirm Payment.[/color]", amt));
			OS::get_singleton()->shell_open(url);
			return;
		}
		_log("[color=#ff6b6b]" + String(d.get("error", "Checkout failed")) + "[/color]");
	}
}

void BoluCinemaEditorPlugin::_on_ai_confirm_payment() {
	String studio_dir = _resolve_cinematic_studio_dir();
	String oid = ai_order_id_edit ? ai_order_id_edit->get_text().strip_edges() : String();
	if (studio_dir.is_empty() || oid.is_empty()) {
		_log("[color=#ff6b6b]No Square Order ID to confirm yet.[/color]");
		return;
	}
	List<String> args;
	args.push_back(studio_dir.path_join("bolu_engine_bridge.py"));
	args.push_back("--cloud-url");
	args.push_back(_resolve_cloud_url());
	args.push_back("confirm");
	args.push_back("--order-id");
	args.push_back(oid);

	String out;
	int exit_code = 0;
	OS::get_singleton()->execute("python3", args, &out, &exit_code, true);
	Variant parsed = JSON::parse_string(out.strip_edges());
	if (parsed.get_type() == Variant::DICTIONARY) {
		Dictionary d = parsed;
		if (d.get("ok", false)) {
			String lic = String(d.get("license_key", ""));
			if (!lic.is_empty() && ai_license_edit) {
				ai_license_edit->set_text(lic);
				if (EditorSettings::get_singleton()) {
					EditorSettings::get_singleton()->set_setting("bolu/cinema/license_key", lic);
				}
			}
			_on_ai_refresh_wallet();
			_log("[color=#6ee7b7]Square payment confirmed & credited to your account![/color]");
			return;
		}
		_log("[color=#ff6b6b]" + String(d.get("message", d.get("error", "Payment not completed yet."))) + "[/color]");
	}
}

void BoluCinemaEditorPlugin::_on_ai_activate_license() {
	String studio_dir = _resolve_cinematic_studio_dir();
	String lic = ai_license_edit ? ai_license_edit->get_text().strip_edges() : String();
	if (studio_dir.is_empty() || lic.is_empty()) {
		_log(String::utf8("[color=#ff6b6b]Paste your Bólú Keygen License Key first.[/color]"));
		return;
	}
	if (EditorSettings::get_singleton()) {
		EditorSettings::get_singleton()->set_setting("bolu/cinema/license_key", lic);
	}
	List<String> args;
	args.push_back(studio_dir.path_join("bolu_engine_bridge.py"));
	args.push_back("--cloud-url");
	args.push_back(_resolve_cloud_url());
	args.push_back("--license-key");
	args.push_back(lic);
	args.push_back("activate-license");

	String out;
	int exit_code = 0;
	OS::get_singleton()->execute("python3", args, &out, &exit_code, true);
	Variant parsed = JSON::parse_string(out.strip_edges());
	if (parsed.get_type() == Variant::DICTIONARY) {
		Dictionary d = parsed;
		if (d.get("ok", false)) {
			if (ai_billing_status_label) {
				ai_billing_status_label->set_text(String::utf8("Whole-App Bólú Pro License activated on this PC!"));
			}
			_log(String::utf8("[color=#6ee7b7]Bólú Pro License bound to this machine via Keygen.[/color]"));
			return;
		}
		String err = String(d.get("error", "Activation failed"));
		if (ai_billing_status_label) {
			ai_billing_status_label->set_text(err);
		}
		_log("[color=#ff6b6b]" + err + "[/color]");
	}
}

void BoluCinemaEditorPlugin::_on_ai_check_billing() {
	String studio_dir = _resolve_cinematic_studio_dir();
	if (studio_dir.is_empty()) {
		return;
	}
	String license_key = ai_license_edit ? ai_license_edit->get_text().strip_edges() : String();
	if (EditorSettings::get_singleton() && !license_key.is_empty()) {
		EditorSettings::get_singleton()->set_setting("bolu/cinema/license_key", license_key);
	}
	List<String> args;
	args.push_back(studio_dir.path_join("bolu_engine_bridge.py"));
	args.push_back("--cloud-url");
	args.push_back(_resolve_cloud_url());
	if (!license_key.is_empty()) {
		args.push_back("--license-key");
		args.push_back(license_key);
	}
	args.push_back("billing");

	String out;
	int exit_code = 0;
	OS::get_singleton()->execute("python3", args, &out, &exit_code, true);
	Variant parsed = JSON::parse_string(out.strip_edges());
	if (exit_code == 0 && parsed.get_type() == Variant::DICTIONARY) {
		Dictionary d = parsed;
		String status = String(d.get("subscription_status", "testing_open"));
		double bal = double(d.get("video_balance_usd", 0.0));
		String summary = vformat(String::utf8("Plan: %s ($25/yr) · Video Wallet: $%.2f ($0.90/sec) · Voice & Pictures: FREE"), status, bal);
		if (ai_billing_status_label) {
			ai_billing_status_label->set_text(summary);
		}
		_log("[color=#6ee7b7]Billing Status:[/color] " + summary);
		return;
	}
	_log("[color=#ff6b6b]Billing check failed:[/color] " + out.strip_edges().right(300));
}

void BoluCinemaEditorPlugin::_on_ai_open_subscription() {
	String studio_dir = _resolve_cinematic_studio_dir();
	String acct = active_account_email.is_empty() && ai_email_edit ? ai_email_edit->get_text().strip_edges() : active_account_email;
	if (studio_dir.is_empty()) {
		return;
	}
	List<String> args;
	args.push_back(studio_dir.path_join("bolu_engine_bridge.py"));
	args.push_back("--cloud-url");
	args.push_back(_resolve_cloud_url());
	if (!acct.is_empty()) {
		args.push_back("--account");
		args.push_back(acct);
	}
	args.push_back("checkout");
	args.push_back("--kind");
	args.push_back("subscription");

	String out;
	int exit_code = 0;
	OS::get_singleton()->execute("python3", args, &out, &exit_code, true);
	Variant parsed = JSON::parse_string(out.strip_edges());
	if (parsed.get_type() == Variant::DICTIONARY) {
		Dictionary d = parsed;
		if (d.get("ok", false)) {
			if (ai_order_id_edit) {
				ai_order_id_edit->set_text(String(d.get("order_id", "")));
			}
			_log(String::utf8("[color=#6ee7b7]Opening Square Checkout for Bólú Pro ($25/year)...[/color]"));
			OS::get_singleton()->shell_open(String(d.get("checkout_url", "")));
			return;
		}
	}
	_log("[color=#ff6b6b]Subscription checkout error:[/color] " + out.strip_edges().right(300));
}

// ============================================================================
// PLUGIN LIFECYCLE
// ============================================================================

const Ref<Texture2D> BoluCinemaEditorPlugin::get_plugin_icon() const {
	return EditorNode::get_singleton()->get_editor_theme()->get_icon(SNAME("AnimationPlayer"), EditorStringName(EditorIcons));
}

void BoluCinemaEditorPlugin::make_visible(bool p_visible) {
	if (cinema_root) {
		cinema_root->set_visible(p_visible);
	}
}

void BoluCinemaEditorPlugin::_bind_methods() {
}

BoluCinemaEditorPlugin::BoluCinemaEditorPlugin() {
	_ensure_audio_buses();

	cinema_root = memnew(VBoxContainer);
	cinema_root->set_name("BoluCinemaStudio");
	cinema_root->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	cinema_root->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	cinema_root->set_clip_contents(true);
	cinema_root->set_custom_minimum_size(Size2(0, 0));
	cinema_root->add_theme_constant_override("separation", 6 * EDSCALE);

	// Top Studio Header (scrollable horizontally on narrow screens + quick middle-frame resize buttons)
	HBoxContainer *header = memnew(HBoxContainer);
	cinema_root->add_child(_wrap_hscroll(header, 34 * EDSCALE));

	Label *brand = memnew(Label(String::utf8("BÓLÚ CINEMA STUDIO  —  Story • Edit • Color • Sound • AI Studio • Deliver")));
	brand->set_theme_type_variation("HeaderMedium");
	brand->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	header->add_child(brand);

	Button *btn_ai_studio = memnew(Button(String::utf8("✦ Create Cinematic / AI Studio")));
	btn_ai_studio->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_launch_ai_cinematic_studio));
	header->add_child(btn_ai_studio);

	Button *btn_split_left = memnew(Button(String::utf8("◀ Script Smaller")));
	btn_split_left->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_layout_preset).bind(0));
	header->add_child(btn_split_left);

	Button *btn_split_mid = memnew(Button("50 / 50"));
	btn_split_mid->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_layout_preset).bind(1));
	header->add_child(btn_split_mid);

	Button *btn_split_right = memnew(Button(String::utf8("Script Bigger ▶")));
	btn_split_right->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_layout_preset).bind(2));
	header->add_child(btn_split_right);

	Button *btn_toggle_log = memnew(Button(String::utf8("Toggle Log ↕")));
	btn_toggle_log->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_toggle_log_drawer));
	header->add_child(btn_toggle_log);

	header_status_label = memnew(Label("FFmpeg: " + _resolve_ffmpeg()));
	header->add_child(header_status_label);

	// Main Vertical Draggable Split: Top = 4 Studio Pages, Bottom = Deliver & Render Log
	main_vsplit = memnew(VSplitContainer);
	main_vsplit->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	main_vsplit->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	main_vsplit->set_clip_contents(true);
	main_vsplit->set_dragger_visibility(SplitContainer::DRAGGER_VISIBLE);
	main_vsplit->add_theme_constant_override("separation", 10 * EDSCALE);
	cinema_root->add_child(main_vsplit);

	// 4 Studio Pages
	studio_tabs = memnew(TabContainer);
	studio_tabs->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	studio_tabs->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	studio_tabs->set_clip_contents(true);
	studio_tabs->set_custom_minimum_size(Size2(0, 140 * EDSCALE));
	main_vsplit->add_child(studio_tabs);

	_build_story_tab(studio_tabs);
	_build_edit_tab(studio_tabs);
	_build_color_tab(studio_tabs);
	_build_sound_tab(studio_tabs);
	_build_ai_studio_tab(studio_tabs);

	// Bottom Drawer: Deliver / Export Bar + Cinema Console Log
	bottom_drawer = memnew(VBoxContainer);
	bottom_drawer->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	bottom_drawer->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	bottom_drawer->set_clip_contents(true);
	bottom_drawer->set_custom_minimum_size(Size2(0, 44 * EDSCALE));
	bottom_drawer->add_theme_constant_override("separation", 4 * EDSCALE);
	main_vsplit->add_child(bottom_drawer);

	HBoxContainer *deliver_bar = memnew(HBoxContainer);
	bottom_drawer->add_child(_wrap_hscroll(deliver_bar, 40 * EDSCALE));

	deliver_bar->add_child(memnew(Label("Deliver Export:")));
	export_path_edit = memnew(LineEdit);
	export_path_edit->set_text("bolu_cinema_cut.mp4");
	export_path_edit->set_custom_minimum_size(Size2(220 * EDSCALE, 0));
	deliver_bar->add_child(export_path_edit);

	export_quality_option = memnew(OptionButton);
	export_quality_option->add_item("Cinema Master (H.264 CRF 16)", 0);
	export_quality_option->add_item("Web / YouTube (H.264 CRF 21)", 1);
	deliver_bar->add_child(export_quality_option);

	Button *btn_render = memnew(Button("Render & Export Final Cinema MP4"));
	btn_render->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_render_export_cinema));
	deliver_bar->add_child(btn_render);

	Button *btn_open = memnew(Button("Open Exports Folder"));
	btn_open->connect("pressed", callable_mp(this, &BoluCinemaEditorPlugin::_on_open_exports_folder));
	deliver_bar->add_child(btn_open);

	cinema_log = memnew(RichTextLabel);
	cinema_log->set_use_bbcode(true);
	cinema_log->set_scroll_follow(true);
	cinema_log->set_selection_enabled(true);
	cinema_log->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	cinema_log->set_custom_minimum_size(Size2(0, 64 * EDSCALE));
	cinema_log->append_text(String::utf8("[color=#bd8b50]Bólú Cinema Studio ready.[/color] Drag any divider up/down or left/right to make middle frames smaller or bigger. Write your story in Tab 1 and click [b]Imprint to Scene[/b], record voiceover in Tab 4, color grade in Tab 3, and export final MP4 below.\n"));
	bottom_drawer->add_child(cinema_log);

	preview_timer = memnew(Timer);
	preview_timer->set_wait_time(0.1);
	preview_timer->set_one_shot(false);
	preview_timer->connect("timeout", callable_mp(this, &BoluCinemaEditorPlugin::_on_preview_timer_tick));
	cinema_root->add_child(preview_timer);

	preview_audio_player = memnew(AudioStreamPlayer);
	preview_audio_player->set_bus(SNAME("Master"));
	cinema_root->add_child(preview_audio_player);

	EditorNode::get_singleton()->get_editor_main_screen()->get_control()->add_child(cinema_root);
	cinema_root->hide();
}

BoluCinemaEditorPlugin::~BoluCinemaEditorPlugin() {
	if (cinema_root) {
		cinema_root->queue_free();
		cinema_root = nullptr;
	}
}

#endif // TOOLS_ENABLED
