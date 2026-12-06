#ifdef TOOLS_ENABLED

#include "bolu_mcp_editor_plugin.h"

#include "axim_runtime.h"

#include "core/config/project_settings.h"
#include "core/io/dir_access.h"
#include "core/io/file_access.h"
#include "core/object/callable_mp.h"
#include "core/os/os.h"
#include "editor/file_system/editor_file_system.h"
#include "editor/settings/editor_settings.h"
#include "editor/themes/editor_scale.h"
#include "scene/gui/box_container.h"
#include "scene/gui/button.h"
#include "scene/gui/label.h"
#include "scene/gui/line_edit.h"
#include "scene/gui/option_button.h"
#include "scene/gui/rich_text_label.h"
#include "scene/gui/scroll_container.h"
#include "scene/gui/separator.h"
#include "scene/gui/split_container.h"
#include "scene/gui/text_edit.h"
#include "servers/display/display_server.h"

String BoluMCPEditorPlugin::_resolve_mcp_dir() const {
	if (EditorSettings::get_singleton() && EditorSettings::get_singleton()->has_setting("bolu/mcp/server_path")) {
		String custom = String(EditorSettings::get_singleton()->get_setting("bolu/mcp/server_path")).strip_edges();
		if (!custom.is_empty() && FileAccess::exists(custom)) {
			return custom.get_base_dir();
		}
	}
	const String exe_dir = OS::get_singleton()->get_executable_path().get_base_dir();
	const String proj_dir = ProjectSettings::get_singleton()->globalize_path("res://");

	Vector<String> candidates;
	// 1. Standalone macOS Bolu.app bundle Resources/bolu_mcp
	candidates.push_back(exe_dir.path_join("../Resources/bolu_mcp").simplify_path());
	// 2. Standalone Windows / Linux bolu_mcp next to executable
	candidates.push_back(exe_dir.path_join("bolu_mcp").simplify_path());
	// 3. Repo checkout: bin/../tools/bolu_mcp
	candidates.push_back(exe_dir.path_join("../tools/bolu_mcp").simplify_path());
	// 4. Project-local tools/bolu_mcp or examples/<proj>/../../tools/bolu_mcp
	candidates.push_back(proj_dir.path_join("tools/bolu_mcp").simplify_path());
	candidates.push_back(proj_dir.path_join("../../tools/bolu_mcp").simplify_path());

	for (const String &dir : candidates) {
		if (FileAccess::exists(dir.path_join("server.py"))) {
			return dir;
		}
	}
	return String();
}

String BoluMCPEditorPlugin::_resolve_python_bin() const {
#ifdef WINDOWS_ENABLED
	return "python";
#else
	return "python3";
#endif
}

void BoluMCPEditorPlugin::_append_log(const String &p_line) {
	if (!output_log) {
		return;
	}
	output_log->append_text(p_line + "\n");
	output_log->scroll_to_line(output_log->get_line_count() - 1);
}

void BoluMCPEditorPlugin::_load_settings_from_editor() {
	EditorSettings *es = EditorSettings::get_singleton();
	if (!es) {
		return;
	}
	if (es->has_setting("bolu/mcp/provider")) {
		String prov = es->get_setting("bolu/mcp/provider");
		if (prov == "OpenAI") {
			provider_option->select(1);
		} else if (prov == "OpenRouter") {
			provider_option->select(2);
		} else if (prov == "Google Gemini") {
			provider_option->select(3);
		} else if (prov == "Custom") {
			provider_option->select(4);
		} else {
			provider_option->select(0);
		}
	}
	if (es->has_setting("bolu/mcp/base_url")) {
		String url = String(es->get_setting("bolu/mcp/base_url")).strip_edges();
		if (!url.is_empty()) {
			base_url_edit->set_text(url);
		}
	}
	if (es->has_setting("bolu/mcp/model")) {
		String m = String(es->get_setting("bolu/mcp/model")).strip_edges();
		if (!m.is_empty()) {
			model_edit->set_text(m);
		}
	}
	if (es->has_setting("bolu/mcp/api_key")) {
		api_key_edit->set_text(String(es->get_setting("bolu/mcp/api_key")));
	}
}

void BoluMCPEditorPlugin::_save_settings_to_editor() {
	EditorSettings *es = EditorSettings::get_singleton();
	if (!es) {
		return;
	}
	const char *prov_names[] = { "Ollama (Local)", "OpenAI", "OpenRouter", "Google Gemini", "Custom" };
	int pidx = CLAMP(provider_option->get_selected(), 0, 4);
	es->set_setting("bolu/mcp/provider", String(prov_names[pidx]));
	es->set_setting("bolu/mcp/base_url", base_url_edit->get_text().strip_edges());
	es->set_setting("bolu/mcp/model", model_edit->get_text().strip_edges());
	es->set_setting("bolu/mcp/api_key", api_key_edit->get_text().strip_edges());
	es->save();
}

void BoluMCPEditorPlugin::_on_save_settings_pressed() {
	_save_settings_to_editor();
	_append_log(String::utf8("[color=#6ee7b7]✔ Saved MCP Connector settings to Editor Settings → Bolu → Mcp.[/color]"));
}

void BoluMCPEditorPlugin::_on_test_connection_pressed() {
	_save_settings_to_editor();
	const String mcp_dir = _resolve_mcp_dir();
	if (mcp_dir.is_empty()) {
		_append_log("[color=#ff6b6b]Error: bolu_mcp/server.py not found.[/color]");
		return;
	}
	OS::get_singleton()->set_environment("BYOM_BASE_URL", base_url_edit->get_text().strip_edges());
	OS::get_singleton()->set_environment("BYOM_MODEL", model_edit->get_text().strip_edges());
	OS::get_singleton()->set_environment("BYOM_API_KEY", api_key_edit->get_text().strip_edges());

	_append_log(String::utf8("[color=#bd8b50]▶ Testing Bolu MCP Server & AI Connector...[/color]"));
	List<String> args;
	args.push_back(mcp_dir.path_join("byom_agent.py"));
	args.push_back("--test");
	String out;
	int code = 0;
	OS::get_singleton()->execute(_resolve_python_bin(), args, &out, &code, true);
	_append_log(out.strip_edges());
}

void BoluMCPEditorPlugin::_on_provider_selected(int p_index) {
	switch (p_index) {
		case 0: // Ollama (Local)
			base_url_edit->set_text("http://localhost:11434/v1");
			model_edit->set_text("qwen2.5:7b");
			break;
		case 1: // OpenAI
			base_url_edit->set_text("https://api.openai.com/v1");
			model_edit->set_text("gpt-4o-mini");
			break;
		case 2: // OpenRouter
			base_url_edit->set_text("https://openrouter.ai/api/v1");
			model_edit->set_text("anthropic/claude-3.5-sonnet");
			break;
		case 3: // Gemini OpenAI-compatible
			base_url_edit->set_text("https://generativelanguage.googleapis.com/v1beta/openai");
			model_edit->set_text("gemini-2.5-flash");
			break;
		default:
			break;
	}
}

void BoluMCPEditorPlugin::_on_run_ai_pressed() {
	const String mcp_dir = _resolve_mcp_dir();
	if (mcp_dir.is_empty()) {
		_append_log("[color=#ff6b6b]Error: bolu_mcp/server.py not found.[/color]");
		return;
	}

	const String prompt = prompt_edit->get_text().strip_edges();
	if (prompt.is_empty()) {
		_append_log("[color=#f0c36d]Enter a prompt describing what AI should build or render.[/color]");
		return;
	}

	const String proj_dir = ProjectSettings::get_singleton()->globalize_path("res://");
	const String agent_script = mcp_dir.path_join("byom_agent.py");

	_save_settings_to_editor();
	OS::get_singleton()->set_environment("BYOM_BASE_URL", base_url_edit->get_text().strip_edges());
	OS::get_singleton()->set_environment("BYOM_MODEL", model_edit->get_text().strip_edges());
	OS::get_singleton()->set_environment("BYOM_API_KEY", api_key_edit->get_text().strip_edges());
	OS::get_singleton()->set_environment("BOLU_PROJECT_DIR", proj_dir);

	_append_log(String::utf8("[color=#bd8b50]▶ Running Bolu AI MCP Agent...[/color]"));
	_append_log("Model: " + model_edit->get_text().strip_edges() + " | Project: " + proj_dir);

	List<String> args;
	args.push_back(agent_script);
	args.push_back("Working in Bolu project directory '" + proj_dir + "': " + prompt);

	String output;
	int exit_code = 0;
	Error err = OS::get_singleton()->execute(_resolve_python_bin(), args, &output, &exit_code, true);
	if (err != OK || exit_code != 0) {
		_append_log("[color=#ff6b6b]MCP Agent exited with code " + itos(exit_code) + ":[/color]\n" + output.strip_edges());
	} else {
		_append_log(String::utf8("[color=#6ee7b7]✔ AI MCP completed:[/color]\n") + output.strip_edges());
		if (EditorFileSystem::get_singleton()) {
			EditorFileSystem::get_singleton()->scan();
		}
	}
}

void BoluMCPEditorPlugin::_on_quick_render_pressed() {
	const String mcp_dir = _resolve_mcp_dir();
	if (mcp_dir.is_empty()) {
		_append_log("[color=#ff6b6b]Error: bolu_mcp/server.py not found.[/color]");
		return;
	}

	const String proj_dir = ProjectSettings::get_singleton()->globalize_path("res://");
	const String server_script = mcp_dir.path_join("server.py");
	_append_log(String::utf8("[color=#bd8b50]▶ Triggering AXIM-OS GPU Preview Render via Bolu MCP...[/color]"));

	// Invoke bolu_render_preview directly via JSON-RPC over stdio to server.py
	const String py_code =
			"import json, subprocess, sys; "
			"p = subprocess.Popen([sys.executable, sys.argv[1]], stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True); "
			"reqs = ["
			"{\"jsonrpc\":\"2.0\",\"id\":1,\"method\":\"initialize\",\"params\":{\"protocolVersion\":\"2024-11-05\",\"capabilities\":{},\"clientInfo\":{\"name\":\"bolu-editor\",\"version\":\"0.1.0\"}}},"
			"{\"jsonrpc\":\"2.0\",\"method\":\"notifications/initialized\",\"params\":{}},"
			"{\"jsonrpc\":\"2.0\",\"id\":2,\"method\":\"tools/call\",\"params\":{\"name\":\"bolu_render_preview\",\"arguments\":{\"project_dir\":sys.argv[2]}}}"
			"]; "
			"p.stdin.write('\\n'.join(json.dumps(r) for r in reqs) + '\\n'); p.stdin.flush(); p.stdin.close(); "
			"lines = [l for l in p.stdout.read().splitlines() if l.strip()]; "
			"print(lines[-1] if lines else 'No response')";

	List<String> args;
	args.push_back("-c");
	args.push_back(py_code);
	args.push_back(server_script);
	args.push_back(proj_dir);

	String output;
	int exit_code = 0;
	Error err = OS::get_singleton()->execute(_resolve_python_bin(), args, &output, &exit_code, true);
	if (err != OK || exit_code != 0) {
		_append_log("[color=#ff6b6b]Render failed (code " + itos(exit_code) + "):[/color]\n" + output.strip_edges());
	} else {
		_append_log(String::utf8("[color=#6ee7b7]✔ AXIM-OS MCP Render Response:[/color]\n") + output.strip_edges());
		if (EditorFileSystem::get_singleton()) {
			EditorFileSystem::get_singleton()->scan();
		}
	}
}

void BoluMCPEditorPlugin::_on_copy_mcp_config_pressed() {
	const String mcp_dir = _resolve_mcp_dir();
	const String server_path = mcp_dir.is_empty() ? String("tools/bolu_mcp/server.py") : mcp_dir.path_join("server.py");
	const String escaped_path = server_path.replace("\\", "\\\\");
	const String config_json =
			"{\n"
			"  \"mcpServers\": {\n"
			"    \"bolu-engine\": {\n"
			"      \"command\": \"" + _resolve_python_bin() + "\",\n"
			"      \"args\": [\"" + escaped_path + "\"]\n"
			"    }\n"
			"  }\n"
			"}";

	if (DisplayServer::get_singleton()) {
		DisplayServer::get_singleton()->clipboard_set(config_json);
	}
	_append_log(String::utf8("[color=#6ee7b7]✔ Copied Bolu MCP Server JSON config to clipboard:[/color]\n") + config_json);
}

void BoluMCPEditorPlugin::_bind_methods() {
}

BoluMCPEditorPlugin::BoluMCPEditorPlugin() {
	dock_scroll = memnew(ScrollContainer);
	dock_scroll->set_name("Bolu AI / MCP");
	dock_scroll->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	dock_scroll->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	dock_scroll->set_horizontal_scroll_mode(ScrollContainer::SCROLL_MODE_AUTO);
	dock_scroll->set_vertical_scroll_mode(ScrollContainer::SCROLL_MODE_AUTO);

	dock_root = memnew(VBoxContainer);
	dock_root->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	dock_root->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	dock_root->add_theme_constant_override("separation", 6 * EDSCALE);
	dock_scroll->add_child(dock_root);

	Label *title = memnew(Label);
	title->set_text(String::utf8("Bólú AI & MCP Render Studio"));
	title->set_theme_type_variation("HeaderSmall");
	dock_root->add_child(title);

	status_label = memnew(Label);
	status_label->set_autowrap_mode(TextServer::AUTOWRAP_WORD_SMART);
	if (AximRuntime::get_singleton() && AximRuntime::get_singleton()->is_verified()) {
		String backend = AximRuntime::get_singleton()->get_gfx_backend_name();
		String device = AximRuntime::get_singleton()->get_gfx_device_name();
		status_label->set_text("AXIM-OS Verified: " + (backend.is_empty() ? String("Native GPU") : backend) +
				(device.is_empty() ? String("") : (" (" + device + ")")));
	} else {
		status_label->set_text("AXIM-OS Runtime Ready (Zero CUDA)");
	}
	dock_root->add_child(status_label);

	mcp_path_label = memnew(Label);
	mcp_path_label->set_autowrap_mode(TextServer::AUTOWRAP_WORD_SMART);
	const String resolved_mcp = _resolve_mcp_dir();
	mcp_path_label->set_text(resolved_mcp.is_empty() ? "MCP Server: Not found" : ("MCP Server: " + resolved_mcp.path_join("server.py")));
	mcp_path_label->add_theme_font_size_override("font_size", 11 * EDSCALE);
	dock_root->add_child(mcp_path_label);

	dock_root->add_child(memnew(HSeparator));

	Label *prov_lbl = memnew(Label);
	prov_lbl->set_text("AI Model Provider (BYOM)");
	dock_root->add_child(prov_lbl);

	provider_option = memnew(OptionButton);
	provider_option->add_item(String::utf8("Ollama (Local — Free)"), 0);
	provider_option->add_item("OpenAI (GPT-4o / o3)", 1);
	provider_option->add_item("OpenRouter (Claude / Multi)", 2);
	provider_option->add_item("Google Gemini", 3);
	provider_option->add_item("Custom OpenAI-Compatible", 4);
	provider_option->connect("item_selected", callable_mp(this, &BoluMCPEditorPlugin::_on_provider_selected));
	dock_root->add_child(provider_option);

	base_url_edit = memnew(LineEdit);
	base_url_edit->set_placeholder("OpenAI-compatible Base URL");
	base_url_edit->set_text("http://localhost:11434/v1");
	dock_root->add_child(base_url_edit);

	model_edit = memnew(LineEdit);
	model_edit->set_placeholder("Model name (e.g. qwen2.5:7b, gpt-4o-mini)");
	model_edit->set_text("qwen2.5:7b");
	dock_root->add_child(model_edit);

	api_key_edit = memnew(LineEdit);
	api_key_edit->set_placeholder("API Key (optional for local Ollama)");
	api_key_edit->set_secret(true);
	dock_root->add_child(api_key_edit);

	_load_settings_from_editor();

	HBoxContainer *conn_row = memnew(HBoxContainer);
	dock_root->add_child(conn_row);

	save_settings_btn = memnew(Button("Save Settings"));
	save_settings_btn->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	save_settings_btn->connect("pressed", callable_mp(this, &BoluMCPEditorPlugin::_on_save_settings_pressed));
	conn_row->add_child(save_settings_btn);

	test_conn_btn = memnew(Button("Test MCP / AI"));
	test_conn_btn->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	test_conn_btn->connect("pressed", callable_mp(this, &BoluMCPEditorPlugin::_on_test_connection_pressed));
	conn_row->add_child(test_conn_btn);

	Label *prompt_lbl = memnew(Label);
	prompt_lbl->set_text("Describe Scene / Render Request:");
	dock_root->add_child(prompt_lbl);

	prompt_edit = memnew(TextEdit);
	prompt_edit->set_placeholder("e.g. Add glowing fusion crystals and render an AXIM-OS GPU preview...");
	prompt_edit->set_custom_minimum_size(Size2(0, 88 * EDSCALE));
	prompt_edit->set_line_wrapping_mode(TextEdit::LINE_WRAPPING_BOUNDARY);
	dock_root->add_child(prompt_edit);

	run_ai_btn = memnew(Button);
	run_ai_btn->set_text("AI Build & Render (MCP)");
	run_ai_btn->connect("pressed", callable_mp(this, &BoluMCPEditorPlugin::_on_run_ai_pressed));
	dock_root->add_child(run_ai_btn);

	quick_render_btn = memnew(Button);
	quick_render_btn->set_text("Quick AXIM-OS GPU Render");
	quick_render_btn->connect("pressed", callable_mp(this, &BoluMCPEditorPlugin::_on_quick_render_pressed));
	dock_root->add_child(quick_render_btn);

	copy_mcp_btn = memnew(Button);
	copy_mcp_btn->set_text("Copy MCP Server Config (Claude / Cursor)");
	copy_mcp_btn->connect("pressed", callable_mp(this, &BoluMCPEditorPlugin::_on_copy_mcp_config_pressed));
	dock_root->add_child(copy_mcp_btn);

	dock_root->add_child(memnew(HSeparator));

	output_log = memnew(RichTextLabel);
	output_log->set_use_bbcode(true);
	output_log->set_scroll_follow(true);
	output_log->set_selection_enabled(true);
	output_log->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	output_log->set_custom_minimum_size(Size2(0, 120 * EDSCALE));
	output_log->append_text(String::utf8("[color=#bd8b50]Bólú AI / MCP Dock ready.[/color] Connect any model or click [b]Quick AXIM-OS GPU Render[/b].\n"));
	dock_root->add_child(output_log);

	add_control_to_dock(DOCK_SLOT_RIGHT_UL, dock_scroll);
}

BoluMCPEditorPlugin::~BoluMCPEditorPlugin() {
	if (dock_scroll) {
		remove_control_from_docks(dock_scroll);
		memdelete(dock_scroll);
		dock_scroll = nullptr;
		dock_root = nullptr;
	}
}

#endif // TOOLS_ENABLED
