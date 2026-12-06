#ifndef BOLU_MCP_EDITOR_PLUGIN_H
#define BOLU_MCP_EDITOR_PLUGIN_H

#ifdef TOOLS_ENABLED

#include "editor/plugins/editor_plugin.h"

class Button;
class Label;
class LineEdit;
class OptionButton;
class RichTextLabel;
class ScrollContainer;
class TextEdit;
class VBoxContainer;

class BoluMCPEditorPlugin : public EditorPlugin {
	GDCLASS(BoluMCPEditorPlugin, EditorPlugin);

	ScrollContainer *dock_scroll = nullptr;
	VBoxContainer *dock_root = nullptr;
	Label *status_label = nullptr;
	Label *mcp_path_label = nullptr;
	OptionButton *provider_option = nullptr;
	LineEdit *base_url_edit = nullptr;
	LineEdit *model_edit = nullptr;
	LineEdit *api_key_edit = nullptr;
	TextEdit *prompt_edit = nullptr;
	Button *run_ai_btn = nullptr;
	Button *quick_render_btn = nullptr;
	Button *save_settings_btn = nullptr;
	Button *test_conn_btn = nullptr;
	Button *copy_mcp_btn = nullptr;
	RichTextLabel *output_log = nullptr;

	String _resolve_mcp_dir() const;
	String _resolve_python_bin() const;
	void _append_log(const String &p_line);
	void _load_settings_from_editor();
	void _save_settings_to_editor();
	void _on_provider_selected(int p_index);
	void _on_save_settings_pressed();
	void _on_test_connection_pressed();
	void _on_run_ai_pressed();
	void _on_quick_render_pressed();
	void _on_copy_mcp_config_pressed();

protected:
	static void _bind_methods();

public:
	virtual String get_plugin_name() const override { return "Bolu AI / MCP"; }
	BoluMCPEditorPlugin();
	~BoluMCPEditorPlugin();
};

#endif // TOOLS_ENABLED

#endif // BOLU_MCP_EDITOR_PLUGIN_H
