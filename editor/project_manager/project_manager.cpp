/**************************************************************************/
/*  project_manager.cpp                                                   */
/**************************************************************************/
/*                         This file is part of:                          */
/*                             GODOT ENGINE                               */
/*                        https://godotengine.org                         */
/**************************************************************************/
/* Copyright (c) 2014-present Godot Engine contributors (see AUTHORS.md). */
/* Copyright (c) 2007-2014 Juan Linietsky, Ariel Manzur.                  */
/*                                                                        */
/* Permission is hereby granted, free of charge, to any person obtaining  */
/* a copy of this software and associated documentation files (the        */
/* "Software"), to deal in the Software without restriction, including    */
/* without limitation the rights to use, copy, modify, merge, publish,    */
/* distribute, sublicense, and/or sell copies of the Software, and to     */
/* permit persons to whom the Software is furnished to do so, subject to  */
/* the following conditions:                                              */
/*                                                                        */
/* The above copyright notice and this permission notice shall be         */
/* included in all copies or substantial portions of the Software.        */
/*                                                                        */
/* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,        */
/* EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF     */
/* MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. */
/* IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY   */
/* CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,   */
/* TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE      */
/* SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.                 */
/**************************************************************************/

#include "project_manager.h"

#include "core/config/engine.h"
#include "core/config/project_settings.h"
#include "core/input/input.h"
#include "core/io/config_file.h"
#include "core/io/dir_access.h"
#include "core/io/file_access.h"
#include "core/io/json.h"
#include "core/object/callable_mp.h"
#include "core/os/keyboard.h"
#include "core/os/os.h"
#include "core/version.h"
#include "editor/asset_library/asset_library_editor_plugin.h"
#include "editor/doc/editor_help.h"
#include "editor/editor_string_names.h"
#include "editor/gui/editor_about.h"
#include "editor/gui/editor_file_dialog.h"
#include "editor/gui/editor_title_bar.h"
#include "editor/gui/editor_version_button.h"
#include "editor/inspector/editor_inspector.h"
#include "editor/project_manager/engine_update_label.h"
#include "editor/project_manager/project_dialog.h"
#include "editor/project_manager/project_list.h"
#include "editor/project_manager/project_tag.h"
#include "editor/project_manager/quick_settings_dialog.h"
#include "editor/settings/editor_settings.h"
#include "editor/themes/editor_scale.h"
#include "editor/themes/editor_theme_manager.h"
#include "main/main.h"
#include "scene/gui/check_box.h"
#include "scene/gui/flow_container.h"
#include "scene/gui/item_list.h"
#include "scene/gui/line_edit.h"
#include "scene/gui/link_button.h"
#include "scene/gui/margin_container.h"
#include "scene/gui/menu_bar.h"
#include "scene/gui/option_button.h"
#include "scene/gui/panel_container.h"
#include "scene/gui/rich_text_label.h"
#include "scene/gui/separator.h"
#include "scene/gui/spin_box.h"
#include "scene/gui/tab_container.h"
#include "scene/gui/text_edit.h"
#include "scene/gui/texture_rect.h"
#include "scene/main/scene_tree.h"
#include "scene/main/timer.h"
#include "scene/main/window.h"
#include "scene/resources/image_texture.h"
#include "scene/resources/style_box_flat.h"
#include "scene/theme/theme_db.h"
#include "servers/display/display_server.h"
#include "servers/navigation_3d/navigation_server_3d.h"

#ifndef PHYSICS_2D_DISABLED
#include "servers/physics_2d/physics_server_2d.h"
#endif // PHYSICS_2D_DISABLED

#ifndef PHYSICS_3D_DISABLED
#include "servers/physics_3d/physics_server_3d.h"
#endif // PHYSICS_3D_DISABLED

#include "modules/modules_enabled.gen.h" // For gdscript, mono. (For editor help highlighter).

constexpr int GODOT4_CONFIG_VERSION = 5;

ProjectManager *ProjectManager::singleton = nullptr;

// Notifications.

void ProjectManager::_notification(int p_what) {
	switch (p_what) {
		case NOTIFICATION_ENTER_TREE: {
			Engine::get_singleton()->set_editor_hint(false);

			Window *main_window = get_window();
			if (main_window) {
				// Handle macOS fullscreen and extend-to-title changes.
				main_window->connect("titlebar_changed", callable_mp(this, &ProjectManager::_titlebar_resized));
			}

			// Theme has already been created in the constructor, so we can skip that step.
			_update_theme(true);
		} break;

		case NOTIFICATION_READY: {
			DisplayServer::get_singleton()->screen_set_keep_on(EDITOR_GET("interface/editor/display/keep_screen_on"));
			const int default_sorting = (int)EDITOR_GET("project_manager/sorting_order");
			filter_option->select(default_sorting);
			project_list->set_order_option(default_sorting, false);

			_select_main_view(MAIN_VIEW_PROJECTS);
			_update_list_placeholder();
			_titlebar_resized();
		} break;

		case NOTIFICATION_TRANSLATION_CHANGED: {
			// TRANSLATORS: This refers to the application where users manage their Godot projects.
			SceneTree::get_singleton()->get_root()->set_title(GODOT_VERSION_NAME + String(" - ") + TTR("Project Manager", "Application"));

			const String line1 = TTR("You don't have any projects yet.");
			const String line2 = TTR("Get started by creating a new one,\nimporting one that exists, or by downloading a project template from the Asset Store!");
			empty_list_message->set_text(vformat("[center][b]%s[/b] %s[/center]", line1, line2));

			_titlebar_resized();
		} break;

		case NOTIFICATION_VISIBILITY_CHANGED: {
			set_process_shortcut_input(is_visible_in_tree());
		} break;

		case NOTIFICATION_WM_CLOSE_REQUEST: {
			_dim_window();
		} break;

		case NOTIFICATION_WM_ABOUT: {
			_show_about();
		} break;

		case EditorSettings::NOTIFICATION_EDITOR_SETTINGS_CHANGED: {
			if (EditorThemeManager::is_generated_theme_outdated()) {
				_update_theme();
			}
			_update_list_placeholder();
		} break;
		case NOTIFICATION_RESIZED: {
			project_list->resize_project_titles();
		} break;
	}
}

// Utility data.

Ref<Texture2D> ProjectManager::_file_dialog_get_icon(const String &p_path) {
	if (p_path.has_extension("godot")) {
		return singleton->icon_type_cache["GodotMonochrome"];
	}

	return singleton->icon_type_cache["Object"];
}

Ref<Texture2D> ProjectManager::_file_dialog_get_thumbnail(const String &p_path) {
	if (p_path.has_extension("godot")) {
		return singleton->icon_type_cache["GodotFile"];
	}

	return Ref<Texture2D>();
}

void ProjectManager::_build_icon_type_cache(Ref<Theme> p_theme) {
	if (p_theme.is_null()) {
		return;
	}
	List<StringName> tl;
	p_theme->get_icon_list(EditorStringName(EditorIcons), &tl);
	for (const StringName &name : tl) {
		icon_type_cache[name] = p_theme->get_icon(name, EditorStringName(EditorIcons));
	}
}

// Main layout.

void ProjectManager::_update_size_limits() {
	const Size2 minimum_size = Size2(720, 450) * EDSCALE;

	// Define a minimum window size to prevent UI elements from overlapping or being cut off.
	Window *w = Object::cast_to<Window>(SceneTree::get_singleton()->get_root());
	if (w) {
		// Calling Window methods this early doesn't sync properties with DS.
		w->set_min_size(minimum_size);
		DisplayServer::get_singleton()->window_set_min_size(minimum_size);
	}
	Size2 real_size = DisplayServer::get_singleton()->window_get_size();

	Rect2i screen_rect = DisplayServer::get_singleton()->screen_get_usable_rect(DisplayServer::get_singleton()->window_get_current_screen());
	if (screen_rect.size != Vector2i()) {
		// Center the window on the screen.
		Vector2i window_position;
		window_position.x = screen_rect.position.x + (screen_rect.size.x - real_size.x) / 2;
		window_position.y = screen_rect.position.y + (screen_rect.size.y - real_size.y) / 2;

		// Limit popup menus to prevent unusably long lists.
		// We try to set it to half the screen resolution, but no smaller than the minimum window size.
		Size2 half_screen_rect = (screen_rect.size * EDSCALE) / 2;
		Size2 maximum_popup_size = half_screen_rect.max(minimum_size);
		quick_settings_dialog->update_size_limits(maximum_popup_size);
	}
}

void ProjectManager::_update_theme(bool p_skip_creation) {
	if (!p_skip_creation) {
		theme = EditorThemeManager::generate_theme(theme);
		DisplayServer::set_early_window_clear_color_override(true, theme->get_color("background", EditorStringName(Editor)));
	}

	Vector<Ref<Theme>> editor_themes;
	editor_themes.push_back(theme);
	editor_themes.push_back(ThemeDB::get_singleton()->get_default_theme());

	ThemeContext *node_tc = ThemeDB::get_singleton()->get_theme_context(this);
	if (node_tc) {
		node_tc->set_themes(editor_themes);
	} else {
		ThemeDB::get_singleton()->create_theme_context(this, editor_themes);
	}

	Window *owner_window = get_window();
	if (owner_window) {
		ThemeContext *window_tc = ThemeDB::get_singleton()->get_theme_context(owner_window);
		if (window_tc) {
			window_tc->set_themes(editor_themes);
		} else {
			ThemeDB::get_singleton()->create_theme_context(owner_window, editor_themes);
		}
	}

	// Update styles.
	{
		const int top_bar_separation = get_theme_constant("top_bar_separation", EditorStringName(Editor));
		root_container->add_theme_constant_override("margin_left", top_bar_separation);
		root_container->add_theme_constant_override("margin_top", top_bar_separation);
		root_container->add_theme_constant_override("margin_bottom", top_bar_separation);
		root_container->add_theme_constant_override("margin_right", top_bar_separation);
		main_vbox->add_theme_constant_override("separation", top_bar_separation);

		background_panel->add_theme_style_override(SceneStringName(panel), get_theme_stylebox("Background", EditorStringName(EditorStyles)));
		main_view_container->add_theme_style_override(SceneStringName(panel), get_theme_stylebox("panel_container", "ProjectManager"));

		title_bar_logo->set_button_icon(get_editor_theme_icon("TitleBarLogo"));

		_set_main_view_icon(MAIN_VIEW_PROJECTS, get_editor_theme_icon("ProjectList"));
		_set_main_view_icon(MAIN_VIEW_CINEMATIC, get_editor_theme_icon("AnimationPlayer"));
		_set_main_view_icon(MAIN_VIEW_ASSETLIB, get_editor_theme_icon("AssetStore"));

		// Project list.
		{
			loading_label->add_theme_font_override(SceneStringName(font), get_theme_font("bold", EditorStringName(EditorFonts)));
			project_list_panel->add_theme_style_override(SceneStringName(panel), get_theme_stylebox("project_list", "ProjectManager"));

			empty_list_create_project->set_button_icon(get_editor_theme_icon("Add"));
			empty_list_import_project->set_button_icon(get_editor_theme_icon("Load"));
			empty_list_open_assetlib->set_button_icon(get_editor_theme_icon("AssetStore"));

			empty_list_online_warning->add_theme_font_override(SceneStringName(font), get_theme_font("italic", EditorStringName(EditorFonts)));
			empty_list_online_warning->add_theme_color_override(SceneStringName(font_color), get_theme_color("font_placeholder_color", EditorStringName(Editor)));

			// Top bar.
			search_box->set_right_icon(get_editor_theme_icon("Search"));
			quick_settings_button->set_button_icon(get_editor_theme_icon("Tools"));

			// Sidebar.
			create_btn->set_button_icon(get_editor_theme_icon("Add"));
			import_btn->set_button_icon(get_editor_theme_icon("Load"));
			scan_btn->set_button_icon(get_editor_theme_icon("Search"));
			open_btn->set_button_icon(get_editor_theme_icon("Edit"));
			open_options_btn->set_button_icon(get_editor_theme_icon("Collapse"));
			run_btn->set_button_icon(get_editor_theme_icon("Play"));
			rename_btn->set_button_icon(get_editor_theme_icon("Rename"));
			duplicate_btn->set_button_icon(get_editor_theme_icon("Duplicate"));
			manage_tags_btn->set_button_icon(get_editor_theme_icon("Script"));
			erase_btn->set_button_icon(get_editor_theme_icon("Remove"));
			erase_missing_btn->set_button_icon(get_editor_theme_icon("Clear"));
			create_tag_btn->set_button_icon(get_editor_theme_icon("Add"));
			if (donate_btn) {
				donate_btn->set_button_icon(get_editor_theme_icon("AnimationPlayer"));
			}

			tag_error->add_theme_color_override(SceneStringName(font_color), get_theme_color("error_color", EditorStringName(Editor)));
			tag_edit_error->add_theme_color_override(SceneStringName(font_color), get_theme_color("error_color", EditorStringName(Editor)));

			const int h_separation = get_theme_constant("sidebar_button_icon_separation", "ProjectManager");
			create_btn->add_theme_constant_override("h_separation", h_separation);
			import_btn->add_theme_constant_override("h_separation", h_separation);
			scan_btn->add_theme_constant_override("h_separation", h_separation);
			open_btn->add_theme_constant_override("h_separation", h_separation);
			run_btn->add_theme_constant_override("h_separation", h_separation);
			rename_btn->add_theme_constant_override("h_separation", h_separation);
			duplicate_btn->add_theme_constant_override("h_separation", h_separation);
			manage_tags_btn->add_theme_constant_override("h_separation", h_separation);
			erase_btn->add_theme_constant_override("h_separation", h_separation);
			erase_missing_btn->add_theme_constant_override("h_separation", h_separation);

			open_btn_container->add_theme_constant_override("separation", 0);
			open_options_popup->set_item_icon(0, get_editor_theme_icon("Notification"));
			open_options_popup->set_item_icon(1, get_editor_theme_icon("NodeWarning"));
		}

		// Dialogs.
		migration_guide_button->set_button_icon(get_editor_theme_icon("ExternalLink"));

		// Asset store popup.
		if (asset_library && EDITOR_GET("interface/theme/style") == "Classic") {
			// Removes extra border margins.
			asset_library->add_theme_style_override(SceneStringName(panel), memnew(StyleBoxEmpty));
		}
	}
#ifdef ANDROID_ENABLED
	DisplayServer::get_singleton()->window_set_color(theme->get_color("background", EditorStringName(Editor)));
#endif
}

Button *ProjectManager::_add_main_view(MainViewTab p_id, const String &p_name, const Ref<Texture2D> &p_icon, Control *p_view_control) {
	ERR_FAIL_INDEX_V(p_id, MAIN_VIEW_MAX, nullptr);
	ERR_FAIL_COND_V(main_view_map.has(p_id), nullptr);
	ERR_FAIL_COND_V(main_view_toggle_map.has(p_id), nullptr);

	Button *toggle_button = memnew(Button);
	toggle_button->set_flat(true);
	toggle_button->set_theme_type_variation("MainScreenButton");
	toggle_button->set_toggle_mode(true);
	toggle_button->set_button_group(main_view_toggles_group);
	toggle_button->set_text(p_name);
	toggle_button->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_select_main_view).bind((int)p_id));

	main_view_toggles->add_child(toggle_button);
	main_view_toggle_map[p_id] = toggle_button;

	_set_main_view_icon(p_id, p_icon);

	p_view_control->set_visible(false);
	main_view_container->add_child(p_view_control);
	main_view_map[p_id] = p_view_control;

	return toggle_button;
}

void ProjectManager::_set_main_view_icon(MainViewTab p_id, const Ref<Texture2D> &p_icon) {
	ERR_FAIL_INDEX(p_id, MAIN_VIEW_MAX);
	ERR_FAIL_COND(!main_view_toggle_map.has(p_id));

	Button *toggle_button = main_view_toggle_map[p_id];

	Ref<Texture2D> old_icon = toggle_button->get_button_icon();
	if (old_icon.is_valid()) {
		old_icon->disconnect_changed(callable_mp((Control *)toggle_button, &Control::update_minimum_size));
	}

	if (p_icon.is_valid()) {
		toggle_button->set_button_icon(p_icon);
		// Make sure the control is updated if the icon is reimported.
		p_icon->connect_changed(callable_mp((Control *)toggle_button, &Control::update_minimum_size));
	} else {
		toggle_button->set_button_icon(Ref<Texture2D>());
	}
}

void ProjectManager::_select_main_view(int p_id) {
	MainViewTab view_id = (MainViewTab)p_id;

	ERR_FAIL_INDEX(view_id, MAIN_VIEW_MAX);
	ERR_FAIL_COND(!main_view_map.has(view_id));
	ERR_FAIL_COND(!main_view_toggle_map.has(view_id));

	if (current_main_view != view_id) {
		main_view_toggle_map[current_main_view]->set_pressed_no_signal(false);
		main_view_map[current_main_view]->set_visible(false);
		current_main_view = view_id;
	}
	main_view_toggle_map[current_main_view]->set_pressed_no_signal(true);
	main_view_map[current_main_view]->set_visible(true);

#ifndef ANDROID_ENABLED
	if (current_main_view == MAIN_VIEW_PROJECTS && search_box->is_inside_tree()) {
		// Automatically grab focus when the user moves from the Templates tab
		// back to the Projects tab.
		// Needs to be deferred, otherwise the focus outline is always drawn.
		callable_mp((Control *)search_box, &Control::grab_focus).call_deferred(true);
	}

	// The Templates tab's search field is focused on display in the asset
	// library editor plugin code.
#endif
}

void ProjectManager::_show_about() {
	about_dialog->popup_centered(Size2(780, 500) * EDSCALE);
}

void ProjectManager::_open_asset_library_confirmed() {
	const int network_mode = EDITOR_GET("network/connection/network_mode");
	if (network_mode == EditorSettings::NETWORK_OFFLINE) {
		EditorSettings::get_singleton()->set_setting("network/connection/network_mode", EditorSettings::NETWORK_ONLINE);
		EditorSettings::get_singleton()->notify_changes();
		EditorSettings::get_singleton()->save();
	}

	_select_main_view(MAIN_VIEW_ASSETLIB);
}

void ProjectManager::_project_list_menu_option(int p_option) {
	switch (p_option) {
		case ProjectList::MENU_EDIT:
			_open_selected_projects();
			break;

		case ProjectList::MENU_EDIT_VERBOSE:
			open_in_verbose_mode = true;
			_open_selected_projects_check_warnings();
			break;

		case ProjectList::MENU_EDIT_RECOVERY:
			_open_recovery_mode_ask(true);
			break;

		case ProjectList::MENU_RUN:
			_run_project_confirm();
			break;

		case ProjectList::MENU_SHOW_IN_FILE_MANAGER:
			_show_project_in_file_manager();
			break;

		case ProjectList::MENU_COPY_PATH: {
			const Vector<ProjectList::Item> &selected_list = project_list->get_selected_projects();
			if (selected_list.is_empty()) {
				return;
			}
			DisplayServer::get_singleton()->clipboard_set(selected_list[0].path);
		} break;

		case ProjectList::MENU_RENAME:
			_rename_project();
			break;

		case ProjectList::MENU_MANAGE_TAGS:
			_manage_project_tags();
			break;

		case ProjectList::MENU_DUPLICATE:
			_duplicate_project();
			break;

		case ProjectList::MENU_REMOVE:
			_erase_project();
			break;
	}
}

void ProjectManager::_show_error(const String &p_message, const Size2 &p_min_size) {
	error_dialog->set_text(p_message);
	error_dialog->popup_centered(p_min_size);
}

void ProjectManager::_dim_window() {
	// This method must be called before calling `get_tree()->quit()`.
	// Otherwise, its effect won't be visible

	// Dim the project manager window while it's quitting to make it clearer that it's busy.
	// No transition is applied, as the effect needs to be visible immediately
	float c = 0.5f;
	Color dim_color = Color(c, c, c);
	set_modulate(dim_color);
}

// Quick settings.

void ProjectManager::_show_quick_settings() {
	quick_settings_dialog->popup_centered(Size2(640, 200) * EDSCALE);
}

void ProjectManager::_restart_confirmed() {
	List<String> args = OS::get_singleton()->get_cmdline_args();
	Error err = OS::get_singleton()->create_instance(args);
	ERR_FAIL_COND(err);

	_dim_window();
	get_tree()->quit();
}

// Project list.

void ProjectManager::_update_list_placeholder() {
	if (project_list->get_project_count() > 0) {
		empty_list_placeholder->hide();
		return;
	}

	empty_list_open_assetlib->set_visible(asset_library);

	const int network_mode = EDITOR_GET("network/connection/network_mode");
	if (network_mode == EditorSettings::NETWORK_OFFLINE) {
		empty_list_open_assetlib->set_text(TTRC("Go Online and Open Asset Store"));
		empty_list_online_warning->set_visible(true);
	} else {
		empty_list_open_assetlib->set_text(TTRC("Open Asset Store"));
		empty_list_online_warning->set_visible(false);
	}

	empty_list_placeholder->show();
}

void ProjectManager::_scan_projects() {
	scan_dir->popup_file_dialog();
}

void ProjectManager::_run_project() {
	const HashSet<String> &selected_list = project_list->get_selected_project_keys();

	if (selected_list.size() < 1) {
		return;
	}

	if (selected_list.size() > 1) {
		multi_run_ask->set_text(vformat(TTR("Are you sure to run %d projects at once?"), selected_list.size()));
		multi_run_ask->popup_centered();
	} else {
		_run_project_confirm();
	}
}

void ProjectManager::_run_project_confirm() {
	Vector<ProjectList::Item> selected_list = project_list->get_selected_projects();

	for (int i = 0; i < selected_list.size(); ++i) {
		const String &selected_main = selected_list[i].main_scene;
		if (selected_main.is_empty()) {
			_show_error(TTRC("Can't run project: Project has no main scene defined.\nPlease edit the project and set the main scene in the Project Settings under the \"Application\" category."));
			continue;
		}

		const String &path = selected_list[i].path;

		// `.substr(6)` on `ProjectSettings::get_singleton()->get_imported_files_path()` strips away the leading "res://".
		if (!DirAccess::exists(path.path_join(ProjectSettings::get_singleton()->get_imported_files_path().substr(6)))) {
			_show_error(TTRC("Can't run project: Assets need to be imported first.\nPlease edit the project to trigger the initial import."));
			continue;
		}

		print_line("Running project: " + path);

		List<String> args;

		for (const String &a : Main::get_forwardable_cli_arguments(Main::CLI_SCOPE_PROJECT)) {
			args.push_back(a);
		}

		args.push_back("--path");
		args.push_back(path);

		Error err = OS::get_singleton()->create_instance(args);
		ERR_FAIL_COND(err);
	}
}

void ProjectManager::_open_selected_projects() {
	// Show loading text to tell the user that the project manager is busy loading.
	// This is especially important for the Web project manager.
	loading_label->show();

	const HashSet<String> &selected_list = project_list->get_selected_project_keys();
	for (const String &path : selected_list) {
		String conf = path.path_join("project.godot");

		if (!FileAccess::exists(conf)) {
			loading_label->hide();
			_show_error(vformat(TTR("Can't open project at '%s'.\nProject file doesn't exist or is inaccessible."), path));
			return;
		}

		print_line("Editing project: " + path);

		List<String> args;

		for (const String &a : Main::get_forwardable_cli_arguments(Main::CLI_SCOPE_TOOL)) {
			args.push_back(a);
		}

		args.push_back("--path");
		args.push_back(path);

		args.push_back("--editor");

		if (open_in_recovery_mode) {
			args.push_back("--recovery-mode");
		}

		if (open_in_verbose_mode) {
			args.push_back("--verbose");
		}

		Error err = OS::get_singleton()->create_instance(args);
		if (err != OK) {
			loading_label->hide();
			_show_error(vformat(TTR("Can't open project at '%s'.\nFailed to start the editor."), path));
			ERR_PRINT(vformat("Failed to start an editor instance for the project at '%s', error code %d.", path, err));
			return;
		}
	}

	project_list->project_opening_initiated = true;

	_dim_window();
	get_tree()->quit();
}

void ProjectManager::_open_selected_projects_check_warnings() {
	const HashSet<String> &selected_list = project_list->get_selected_project_keys();
	if (selected_list.size() < 1) {
		return;
	}

	const Size2i popup_min_size = Size2i(400.0 * EDSCALE, 0);

	if (selected_list.size() > 1) {
		multi_open_ask->set_text(vformat(TTR("You requested to open %d projects in parallel. Do you confirm?\nNote that usual checks for engine version compatibility will be bypassed."), selected_list.size()));
		multi_open_ask->popup_centered(popup_min_size);
		return;
	}

	ProjectList::Item project = project_list->get_selected_projects()[0];
	if (project.missing) {
		return;
	}

	// Update the project settings or don't open.
	const int config_version = project.version;
	PackedStringArray unsupported_features = project.unsupported_features;

	ask_update_label->set_horizontal_alignment(HORIZONTAL_ALIGNMENT_LEFT); // Reset in case of previous center align.
	ask_update_backup->set_pressed(false);
	full_convert_button->hide();
	migration_guide_button->hide();
	ask_update_backup->hide();

	ask_update_settings->get_ok_button()->set_text("OK");

	// Check if the config_version property was empty or 0.
	if (config_version == 0) {
		ask_update_label->set_text(vformat(TTR("The selected project \"%s\" does not specify its supported Godot version in its configuration file (\"project.godot\").\n\nProject path: %s\n\nIf you proceed with opening it, it will be converted to Godot's current configuration file format.\n\nWarning: You won't be able to open the project with previous versions of the engine anymore."), project.project_name, project.path));
		ask_update_settings->popup_centered(popup_min_size);
		return;
	}
	// Check if we need to convert project settings from an earlier engine version.
	if (config_version < ProjectSettings::CONFIG_VERSION) {
		if (config_version == GODOT4_CONFIG_VERSION - 1 && ProjectSettings::CONFIG_VERSION == GODOT4_CONFIG_VERSION) { // Conversion from Godot 3 to 4.
			full_convert_button->show();
			ask_update_label->set_text(vformat(TTR("The selected project \"%s\" was generated by Godot 3.x, and needs to be converted for Godot 4.x.\n\nProject path: %s\n\nYou have three options:\n- Convert only the configuration file (\"project.godot\"). Use this to open the project without attempting to convert its scenes, resources and scripts.\n- Convert the entire project including its scenes, resources and scripts (recommended if you are upgrading).\n- Do nothing and go back.\n\nWarning: If you select a conversion option, you won't be able to open the project with previous versions of the engine anymore."), project.project_name, project.path));
			ask_update_settings->get_ok_button()->set_text(TTRC("Convert project.godot Only"));
		} else {
			ask_update_label->set_text(vformat(TTR("The selected project \"%s\" was generated by an older engine version, and needs to be converted for this version.\n\nProject path: %s\n\nDo you want to convert it?\n\nWarning: You won't be able to open the project with previous versions of the engine anymore."), project.project_name, project.path));
			ask_update_settings->get_ok_button()->set_text(TTRC("Convert project.godot"));
		}
		ask_update_backup->show();
		migration_guide_button->show();
		ask_update_settings->popup_centered(popup_min_size);
		ask_update_settings->get_cancel_button()->grab_focus(); // To prevent accidents.
		return;
	}
	// Check if the file was generated by a newer, incompatible engine version.
	if (config_version > ProjectSettings::CONFIG_VERSION) {
		_show_error(vformat(TTR("Can't open project \"%s\" at the following path:\n\n%s\n\nThe project settings were created by a newer engine version, whose settings are not compatible with this version."), project.project_name, project.path), popup_min_size);
		return;
	}
	// Check if the project is using features not supported by this build of Godot.
	if (!unsupported_features.is_empty()) {
		String warning_message = "";
		for (int i = 0; i < unsupported_features.size(); i++) {
			const String &feature = unsupported_features[i];
			if (feature == "Double Precision") {
				ask_update_backup->show();
				warning_message += TTR("Warning: This project uses double precision floats, but this version of\nBolu uses single precision floats. Opening this project may cause data loss.\n\n");
				unsupported_features.remove_at(i);
				i--;
			} else if (feature == "C#") {
				warning_message += TTR("Warning: This project uses C#, but this build of Bolu does not have\nthe Mono module. If you proceed you will not be able to use any C# scripts.\n\n");
				unsupported_features.remove_at(i);
				i--;
			} else if (ProjectList::project_feature_looks_like_version(feature)) {
				ask_update_backup->show();
				migration_guide_button->show();
				version_convert_feature = feature;
				warning_message += vformat(TTR("Warning: This project was last edited in Bolu %s. Opening will change it to Bolu %s.\n\n"), Variant(feature), Variant(GODOT_VERSION_BRANCH));
				unsupported_features.remove_at(i);
				i--;
			}
		}
		if (!unsupported_features.is_empty()) {
			String unsupported_features_str = String(", ").join(unsupported_features);
			warning_message += vformat(TTR("Warning: This project uses the following features not supported by this build of Bolu:\n\n%s\n\n"), unsupported_features_str);
		}
		warning_message += TTR("Open anyway? Project will be modified.");
		ask_update_label->set_horizontal_alignment(HORIZONTAL_ALIGNMENT_CENTER);
		ask_update_label->set_text(warning_message);
		ask_update_settings->popup_centered(popup_min_size);
		return;
	}

	// Open if the project is up-to-date.
	_open_selected_projects();
}

void ProjectManager::_open_selected_projects_check_recovery_mode() {
	Vector<ProjectList::Item> selected_projects = project_list->get_selected_projects();

	if (selected_projects.is_empty()) {
		return;
	}

	const ProjectList::Item &project = selected_projects[0];
	if (project.missing) {
		return;
	}

	open_in_verbose_mode = false;
	open_in_recovery_mode = false;
	// Check if the project failed to load during last startup.
	if (project.recovery_mode) {
		_open_recovery_mode_ask(false);
		return;
	}

	_open_selected_projects_check_warnings();
}

void ProjectManager::_open_selected_projects_with_migration() {
	if (ask_update_backup->is_pressed() && project_list->get_selected_projects().size() == 1) {
		ask_update_settings->hide();
		ask_update_backup->set_pressed(false);

		_duplicate_project_with_action(POST_DUPLICATE_ACTION_OPEN);
		return;
	}

#ifndef DISABLE_DEPRECATED
	if (project_list->get_selected_projects().size() == 1) {
		// Only migrate if a single project is opened.
		_minor_project_migrate();
	}
#endif
	_open_selected_projects();
}

void ProjectManager::_install_project(const String &p_zip_path, const String &p_title) {
	project_dialog->set_mode(ProjectDialog::MODE_INSTALL);
	project_dialog->set_zip_path(p_zip_path);
	project_dialog->set_zip_title(p_title);
	project_dialog->show_dialog();
}

void ProjectManager::_import_project() {
	project_dialog->set_mode(ProjectDialog::MODE_IMPORT);
	project_dialog->ask_for_path_and_show();
}

void ProjectManager::_new_project() {
	project_dialog->set_mode(ProjectDialog::MODE_NEW);
	project_dialog->show_dialog();
}

void ProjectManager::_rename_project() {
	const Vector<ProjectList::Item> &selected_list = project_list->get_selected_projects();

	if (selected_list.is_empty()) {
		return;
	}

	for (const ProjectList::Item &E : selected_list) {
		project_dialog->set_project_name(E.project_name);
		project_dialog->set_project_path(E.path);
		project_dialog->set_mode(ProjectDialog::MODE_RENAME);
		project_dialog->show_dialog();
	}
}

void ProjectManager::_duplicate_project() {
	_duplicate_project_with_action(POST_DUPLICATE_ACTION_NONE);
}

void ProjectManager::_duplicate_project_with_action(PostDuplicateAction p_post_action) {
	Vector<ProjectList::Item> selected_projects = project_list->get_selected_projects();
	if (selected_projects.is_empty()) {
		return;
	}

	post_duplicate_action = p_post_action;

	const ProjectList::Item &project = selected_projects[0];

	project_dialog->set_mode(ProjectDialog::MODE_DUPLICATE);
	project_dialog->set_project_name(vformat("%s (%s)", project.project_name, p_post_action == POST_DUPLICATE_ACTION_NONE ? "Copy" : project.project_version));
	project_dialog->set_original_project_path(project.path);
	project_dialog->set_duplicate_can_edit(p_post_action == POST_DUPLICATE_ACTION_NONE);
	project_dialog->show_dialog(false);
}

void ProjectManager::_show_project_in_file_manager() {
	const Vector<ProjectList::Item> &selected_list = project_list->get_selected_projects();
	if (selected_list.is_empty()) {
		return;
	}

	for (const ProjectList::Item &E : selected_list) {
		OS::get_singleton()->shell_show_in_file_manager(E.path, true);
	}
}

void ProjectManager::_erase_project() {
	const HashSet<String> &selected_list = project_list->get_selected_project_keys();

	if (selected_list.is_empty()) {
		return;
	}

	String confirm_message;
	if (selected_list.size() >= 2) {
		confirm_message = vformat(TTR("Remove %d projects from the list?"), selected_list.size());
	} else {
		confirm_message = TTRC("Remove this project from the list?");
	}

	erase_ask_label->set_text(confirm_message);
	//delete_project_contents->set_pressed(false);
	erase_ask->popup_centered();
}

void ProjectManager::_erase_missing_projects() {
	erase_missing_ask->set_text(TTRC("Remove all missing projects from the list?\nThe project folders' contents won't be modified."));
	erase_missing_ask->popup_centered();
}

void ProjectManager::_erase_project_confirm() {
	project_list->erase_selected_projects(false);
	_update_project_buttons();
	_update_list_placeholder();
}

void ProjectManager::_erase_missing_projects_confirm() {
	project_list->erase_missing_projects();
	_update_project_buttons();
	_update_list_placeholder();
}

void ProjectManager::_update_project_buttons() {
	Vector<ProjectList::Item> selected_projects = project_list->get_selected_projects();
	bool empty_selection = selected_projects.is_empty();

	bool is_missing_project_selected = false;
	for (int i = 0; i < selected_projects.size(); ++i) {
		if (selected_projects[i].missing) {
			is_missing_project_selected = true;
			break;
		}
	}

	erase_btn->set_disabled(empty_selection);
	open_btn->set_disabled(empty_selection || is_missing_project_selected);
	open_options_btn->set_disabled(empty_selection || is_missing_project_selected);
	rename_btn->set_disabled(empty_selection || is_missing_project_selected);
	duplicate_btn->set_disabled(empty_selection || is_missing_project_selected);
	manage_tags_btn->set_disabled(empty_selection || is_missing_project_selected || selected_projects.size() > 1);
	run_btn->set_disabled(empty_selection || is_missing_project_selected);

	erase_missing_btn->set_disabled(!project_list->is_any_project_missing());
}

void ProjectManager::_open_options_popup() {
	Rect2 rect = open_btn_container->get_screen_rect();
	rect.position.y += rect.size.height;
	open_options_popup->set_size(Size2(rect.size.width, 0));
	open_options_popup->set_position(rect.position);

	open_options_popup->popup();
}

void ProjectManager::_open_recovery_mode_ask(bool manual) {
	String recovery_mode_details;

	// Only show the initial crash preamble if this popup wasn't manually triggered.
	if (!manual) {
		recovery_mode_details +=
				TTR("It looks like Bolu crashed when opening this project the last time. If you're having problems editing this project, you can try to open it in Recovery Mode.") +
				String::utf8("\n\n");
	}

	recovery_mode_details +=
			TTR("Recovery Mode is a special mode that may help to recover projects that crash the engine during initialization. This mode temporarily disables the following features:") +
			String::utf8("\n\n•  ") + TTR("Tool scripts") +
			String::utf8("\n•  ") + TTR("Editor plugins") +
			String::utf8("\n•  ") + TTR("GDExtension addons") +
			String::utf8("\n•  ") + TTR("Automatic scene restoring") +
			String::utf8("\n\n") + TTR("This mode is intended only for basic editing to troubleshoot such issues, and therefore it will not be possible to run the project during this mode. It is also a good idea to make a backup of your project before proceeding.") +
			String::utf8("\n\n") + TTR("Edit the project in Recovery Mode?");

	open_recovery_mode_ask->set_text(recovery_mode_details);
	open_recovery_mode_ask->popup_centered(Size2(550, 70) * EDSCALE);
}

void ProjectManager::_on_projects_updated() {
	Vector<ProjectList::Item> selected_projects = project_list->get_selected_projects();
	int index = 0;
	for (int i = 0; i < selected_projects.size(); ++i) {
		index = project_list->refresh_project(selected_projects[i].path);
	}
	if (index != -1) {
		project_list->ensure_project_visible(index);
	}

	project_list->update_dock_menu();
}

void ProjectManager::_on_open_options_selected(int p_option) {
	switch (p_option) {
		case 0: // Edit in verbose mode.
			open_in_verbose_mode = true;
			_open_selected_projects_check_warnings();
			break;
		case 1: // Edit in recovery mode.
			_open_recovery_mode_ask(true);
			break;
	}
}

void ProjectManager::_on_recovery_mode_popup_open_normal() {
	open_recovery_mode_ask->hide();
	open_in_recovery_mode = false;
	_open_selected_projects_check_warnings();
}

void ProjectManager::_on_recovery_mode_popup_open_recovery() {
	open_in_recovery_mode = true;
	_open_selected_projects_check_warnings();
}

void ProjectManager::_on_project_created(const String &dir, bool edit) {
	project_list->add_project(dir, false);
	project_list->save_config();
	search_box->clear();

	int i = project_list->refresh_project(dir);
	project_list->ensure_project_visible(i);
	_update_list_placeholder();

	if (edit) {
		_open_selected_projects_check_warnings();
	}

	project_list->update_dock_menu();
}

void ProjectManager::_on_project_duplicated(const String &p_original_path, const String &p_duplicate_path, bool p_edit) {
	if (post_duplicate_action == POST_DUPLICATE_ACTION_NONE) {
		_on_project_created(p_duplicate_path, p_edit);
	} else {
		project_list->add_project(p_duplicate_path, false);
		project_list->save_config();

		if (post_duplicate_action == POST_DUPLICATE_ACTION_OPEN) {
			_open_selected_projects_with_migration();
		} else if (post_duplicate_action == POST_DUPLICATE_ACTION_FULL_CONVERSION) {
			_full_convert_button_pressed();
		}

		project_list->update_dock_menu();
	}

	post_duplicate_action = POST_DUPLICATE_ACTION_NONE;
}

void ProjectManager::_on_order_option_changed(int p_idx) {
	if (is_inside_tree()) {
		project_list->set_order_option(p_idx, true);
	}
}

void ProjectManager::_on_search_term_changed(const String &p_term) {
	project_list->set_search_term(p_term);
	project_list->sort_projects();

	// Select the first visible project in the list.
	// This makes it possible to open a project without ever touching the mouse,
	// as the search field is automatically focused on startup.
	project_list->select_first_visible_project();
	_update_project_buttons();
}

void ProjectManager::_on_search_term_submitted(const String &p_text) {
	if (current_main_view != MAIN_VIEW_PROJECTS) {
		return;
	}

	_open_selected_projects_check_recovery_mode();
}

LineEdit *ProjectManager::get_search_box() {
	return search_box;
}

// Project tag management.

void ProjectManager::_manage_project_tags() {
	for (int i = 0; i < project_tags->get_child_count(); i++) {
		project_tags->get_child(i)->queue_free();
	}

	const ProjectList::Item item = project_list->get_selected_projects()[0];
	current_project_tags = item.tags;
	for (const String &tag : current_project_tags) {
		ProjectTag *tag_control = memnew(ProjectTag(tag, true));
		project_tags->add_child(tag_control);
		tag_control->connect_button_to(callable_mp(this, &ProjectManager::_delete_project_tag).bind(tag));
	}

	tag_edit_error->hide();
	tag_manage_dialog->popup_centered(Vector2i(500, 0) * EDSCALE);
}

void ProjectManager::_add_project_tag(const String &p_tag) {
	if (current_project_tags.has(p_tag)) {
		return;
	}
	current_project_tags.append(p_tag);

	ProjectTag *tag_control = memnew(ProjectTag(p_tag, true));
	project_tags->add_child(tag_control);
	tag_control->connect_button_to(callable_mp(this, &ProjectManager::_delete_project_tag).bind(p_tag));
}

void ProjectManager::_delete_project_tag(const String &p_tag) {
	current_project_tags.erase(p_tag);
	for (int i = 0; i < project_tags->get_child_count(); i++) {
		ProjectTag *tag_control = Object::cast_to<ProjectTag>(project_tags->get_child(i));
		if (tag_control && tag_control->get_tag() == p_tag) {
			memdelete(tag_control);
			break;
		}
	}
}

void ProjectManager::_apply_project_tags() {
	PackedStringArray tags;
	for (int i = 0; i < project_tags->get_child_count(); i++) {
		ProjectTag *tag_control = Object::cast_to<ProjectTag>(project_tags->get_child(i));
		if (tag_control) {
			tags.append(tag_control->get_tag());
		}
	}

	const String project_godot = project_list->get_selected_projects()[0].path.path_join("project.godot");
	ProjectSettings *cfg = memnew(ProjectSettings(project_godot));
	if (!cfg->is_project_loaded()) {
		memdelete(cfg);
		tag_edit_error->set_text(vformat(TTR("Couldn't load project at '%s'. It may be missing or corrupted."), project_godot));
		tag_edit_error->show();
		callable_mp((Window *)tag_manage_dialog, &Window::show).call_deferred(); // Make sure the dialog does not disappear.
		return;
	} else {
		tags.sort();
		cfg->set("application/config/tags", tags);
		Error err = cfg->save_custom(project_godot);
		memdelete(cfg);

		if (err != OK) {
			tag_edit_error->set_text(vformat(TTR("Couldn't save project at '%s' (error %d)."), project_godot, err));
			tag_edit_error->show();
			callable_mp((Window *)tag_manage_dialog, &Window::show).call_deferred();
			return;
		}
	}

	_on_projects_updated();
}

void ProjectManager::_set_new_tag_name(const String p_name) {
	create_tag_dialog->get_ok_button()->set_disabled(true);
	if (p_name.strip_edges().is_empty()) {
		tag_error->set_text(TTRC("Tag name can't be empty."));
		return;
	}

	if (p_name[0] == '_' || p_name[p_name.length() - 1] == '_') {
		tag_error->set_text(TTRC("Tag name can't begin or end with underscore."));
		return;
	}

	bool was_underscore = false;
	for (const char32_t &c : p_name.span()) {
		// Treat spaces as underscores, as we convert spaces to underscores automatically in the tag input field.
		if (c == '_' || c == ' ') {
			if (was_underscore) {
				tag_error->set_text(TTRC("Tag name can't contain consecutive underscores or spaces."));
				return;
			}
			was_underscore = true;
		} else {
			was_underscore = false;
		}
	}

	for (const String &c : forbidden_tag_characters) {
		if (p_name.contains(c)) {
			tag_error->set_text(vformat(TTR("These characters are not allowed in tags: %s."), String(" ").join(forbidden_tag_characters)));
			return;
		}
	}

	tag_error->set_text("");
	create_tag_dialog->get_ok_button()->set_disabled(false);
}

void ProjectManager::_create_new_tag() {
	if (!tag_error->get_text().is_empty()) {
		return;
	}
	create_tag_dialog->hide(); // When using text_submitted, need to hide manually.

	// Enforce a valid tag name (no spaces, lowercase only) automatically.
	// The project manager displays underscores as spaces, and capitalization is performed automatically.
	const String new_tag = new_tag_name->get_text().strip_edges().to_lower().replace_char(' ', '_');
	add_new_tag(new_tag);
	_add_project_tag(new_tag);
}

void ProjectManager::add_new_tag(const String &p_tag) {
	if (!tag_set.has(p_tag)) {
		tag_set.insert(p_tag);
		ProjectTag *tag_control = memnew(ProjectTag(p_tag));
		all_tags->add_child(tag_control);
		all_tags->move_child(tag_control, -2);
		tag_control->connect_button_to(callable_mp(this, &ProjectManager::_add_project_tag).bind(p_tag));
	}
}

// Project converter/migration tool.

#ifndef DISABLE_DEPRECATED
void ProjectManager::_minor_project_migrate() {
	const ProjectList::Item migrated_project = project_list->get_selected_projects()[0];

	if (version_convert_feature.begins_with("4.3")) {
		// Migrate layout after scale changes.
		const float edscale = EDSCALE;
		if (edscale != 1.0) {
			Ref<ConfigFile> layout_file;
			layout_file.instantiate();

			const String layout_path = migrated_project.path.path_join(".godot/editor/editor_layout.cfg");
			Error err = layout_file->load(layout_path);
			if (err == OK) {
				for (int i = 0; i < 4; i++) {
					const String key = "dock_hsplit_" + itos(i + 1);
					int old_value = layout_file->get_value("docks", key, 0);
					if (old_value != 0) {
						layout_file->set_value("docks", key, old_value / edscale);
					}
				}
				layout_file->save(layout_path);
			}
		}
	}
}
#endif

void ProjectManager::_full_convert_button_pressed() {
	ask_update_settings->hide();

	if (ask_update_backup->is_pressed()) {
		ask_update_backup->set_pressed(false);

		_duplicate_project_with_action(POST_DUPLICATE_ACTION_FULL_CONVERSION);
		return;
	}

	ask_full_convert_dialog->popup_centered(Size2i(600.0 * EDSCALE, 0));
	ask_full_convert_dialog->get_cancel_button()->grab_focus();
}

void ProjectManager::_migration_guide_button_pressed() {
	const String url = "https://github.com/cognitus-cognitive/Bolu/tree/main/docs";
	OS::get_singleton()->shell_open(url);
}

void ProjectManager::_perform_full_project_conversion() {
	Vector<ProjectList::Item> selected_list = project_list->get_selected_projects();
	if (selected_list.is_empty()) {
		return;
	}

	const String &path = selected_list[0].path;

	print_line("Converting project: " + path);
	List<String> args;
	args.push_back("--path");
	args.push_back(path);
	args.push_back("--convert-3to4");
	args.push_back("--rendering-driver");
	args.push_back(OS::get_singleton()->get_current_rendering_driver_name());

	Error err = OS::get_singleton()->create_instance(args);
	ERR_FAIL_COND(err);

	project_list->set_project_version(path, GODOT4_CONFIG_VERSION);
}

// Input and I/O.

void ProjectManager::shortcut_input(const Ref<InputEvent> &p_ev) {
	ERR_FAIL_COND(p_ev.is_null());

	Ref<InputEventKey> k = p_ev;

	if (k.is_valid()) {
		if (!k->is_pressed()) {
			return;
		}

		// Pressing Command + Q quits the Project Manager
		// This is handled by the platform implementation on macOS,
		// so only define the shortcut on other platforms
#ifndef MACOS_ENABLED
		if (k->get_keycode_with_modifiers() == (KeyModifierMask::META | Key::Q)) {
			_dim_window();
			get_tree()->quit();
		}
#endif

		if (current_main_view != MAIN_VIEW_PROJECTS) {
			return;
		}

		bool keycode_handled = true;

		switch (k->get_keycode()) {
			case Key::ENTER: {
				_open_selected_projects_check_recovery_mode();
			} break;
			case Key::HOME: {
				if (project_list->get_project_count() > 0) {
					project_list->ensure_project_visible(0);
				}

			} break;
			case Key::END: {
				if (project_list->get_project_count() > 0) {
					project_list->ensure_project_visible(project_list->get_project_count() - 1);
				}

			} break;
			case Key::F: {
				if (k->is_command_or_control_pressed()) {
					search_box->grab_focus();
				} else {
					keycode_handled = false;
				}
			} break;
			case Key::A: {
				if (k->is_command_or_control_pressed()) {
					if (k->is_shift_pressed()) {
						project_list->deselect_all_visible_projects();
					} else {
						project_list->select_all_visible_projects();
					}
					_update_project_buttons();
				}
			} break;
			default: {
				keycode_handled = false;
			} break;
		}

		if (keycode_handled) {
			accept_event();
		}
	}
}

void ProjectManager::_files_dropped(PackedStringArray p_files) {
	// TODO: Support installing multiple ZIPs at the same time?
	if (p_files.size() == 1 && p_files[0].ends_with(".zip")) {
		const String &file = p_files[0];
		_install_project(file, file.get_file().get_basename().capitalize());
		return;
	}

	HashSet<String> folders_set;
	Ref<DirAccess> da = DirAccess::create(DirAccess::ACCESS_FILESYSTEM);
	for (int i = 0; i < p_files.size(); i++) {
		const String &file = p_files[i];
		folders_set.insert(da->dir_exists(file) ? file : file.get_base_dir());
	}
	ERR_FAIL_COND(folders_set.is_empty()); // This can't really happen, we consume every dropped file path above.

	PackedStringArray folders;
	for (const String &E : folders_set) {
		folders.push_back(E);
	}
	project_list->find_projects_multiple(folders);
}

void ProjectManager::_titlebar_resized() {
	DisplayServer::get_singleton()->window_set_window_buttons_offset(Vector2i(title_bar->get_global_position().y + title_bar->get_size().y / 2, title_bar->get_global_position().y + title_bar->get_size().y / 2), DisplayServerEnums::MAIN_WINDOW_ID);
	const Vector3i &margin = DisplayServer::get_singleton()->window_get_safe_title_margins(DisplayServerEnums::MAIN_WINDOW_ID);
	if (left_menu_spacer) {
		int w = (root_container->is_layout_rtl()) ? margin.y : margin.x;
		left_menu_spacer->set_custom_minimum_size(Size2(w, 0));
	}
	if (right_menu_spacer) {
		int w = (root_container->is_layout_rtl()) ? margin.x : margin.y;
		right_menu_spacer->set_custom_minimum_size(Size2(w, 0));
	}
	if (title_bar) {
		title_bar->set_custom_minimum_size(Size2(0, margin.z - title_bar->get_global_position().y));
	}
}

void ProjectManager::_open_donate_page() {
	_select_main_view(MAIN_VIEW_CINEMATIC);
}

// ============================================================================
// FIRST-LAUNCH 1-YEAR LICENSE GATE & NATIVE BOLU CINEMATIC STUDIO HOMEPAGE
// ============================================================================

String ProjectManager::_resolve_bolu_bridge() const {
	const String exe_dir = OS::get_singleton()->get_executable_path().get_base_dir();
	Vector<String> candidates;
	candidates.push_back(exe_dir.path_join("../tools/bolu_cinematic/bolu_engine_bridge.py").simplify_path());
	candidates.push_back(exe_dir.path_join("../../tools/bolu_cinematic/bolu_engine_bridge.py").simplify_path());
	candidates.push_back(exe_dir.path_join("../Resources/bolu_cinematic/bolu_engine_bridge.py").simplify_path());
	for (const String &c : candidates) {
		if (FileAccess::exists(c)) {
			return c;
		}
	}
	return String();
}

String ProjectManager::_ensure_bolu_media_dir(const String &p_sub) const {
	String base = OS::get_singleton()->get_system_dir(OS::SYSTEM_DIR_DOCUMENTS).path_join("BoluCinematic");
	String target = p_sub.is_empty() ? base : base.path_join(p_sub);
	DirAccess::make_dir_recursive_absolute(target);
	return target;
}

void ProjectManager::_cine_log(const String &p_msg) {
	if (!cine_log) {
		return;
	}
	cine_log->append_text(p_msg + "\n");
	cine_log->scroll_to_line(cine_log->get_line_count() - 1);
}

bool ProjectManager::_check_saved_license_on_startup() {
	if (OS::get_singleton()->get_environment("BOLU_DEV_SKIP_GATE") == "1") {
		bolu_license_verified = true;
		return true;
	}
	if (EditorSettings::get_singleton()) {
		if (EditorSettings::get_singleton()->has_setting("bolu/cinema/account_email")) {
			bolu_account_email = String(EditorSettings::get_singleton()->get_setting("bolu/cinema/account_email")).strip_edges();
		}
		if (EditorSettings::get_singleton()->has_setting("bolu/cinema/license_key")) {
			bolu_license_key = String(EditorSettings::get_singleton()->get_setting("bolu/cinema/license_key")).strip_edges();
		}
	}
	if (bolu_license_key.is_empty()) {
		return false;
	}
	String bridge = _resolve_bolu_bridge();
	if (bridge.is_empty()) {
		return false;
	}
	List<String> args;
	args.push_back(bridge);
	args.push_back("--cloud-url");
	args.push_back("https://bolu.grrn.ng");
	args.push_back("--license-key");
	args.push_back(bolu_license_key);
	args.push_back("verify-license");

	String out;
	int exit_code = 0;
	OS::get_singleton()->execute("python3", args, &out, &exit_code, true);
	Variant parsed = JSON::parse_string(out.strip_edges());
	if (exit_code == 0 && parsed.get_type() == Variant::DICTIONARY) {
		Dictionary d = parsed;
		if (d.get("ok", false) || d.get("valid", false)) {
			bolu_license_verified = true;
			return true;
		}
	}
	return false;
}

void ProjectManager::_unlock_bolu_home() {
	bolu_license_verified = true;
	if (license_gate_panel) {
		license_gate_panel->hide();
	}
	if (main_vbox) {
		main_vbox->show();
	}
	_on_cine_refresh_wallet();
	_on_cine_refresh_media_list();
}

void ProjectManager::_show_gate_notice(const String &p_msg, bool p_is_warning) {
	if (!gate_notice_panel || !gate_status_label) {
		return;
	}
	Ref<StyleBoxFlat> nb;
	nb.instantiate();
	if (p_is_warning) {
		nb->set_bg_color(Color(0.996, 0.953, 0.780)); // Soft light cream-amber (#fef3c7)
		nb->set_border_color(Color(0.851, 0.467, 0.024)); // Warm amber border (#d97706)
		gate_status_label->add_theme_color_override("font_color", Color(0.271, 0.102, 0.012)); // Crisp dark text (#451a03)
	} else {
		nb->set_bg_color(Color(0.863, 0.988, 0.906)); // Soft light mint (#dcfce7)
		nb->set_border_color(Color(0.086, 0.639, 0.290)); // Green border (#16a34a)
		gate_status_label->add_theme_color_override("font_color", Color(0.078, 0.325, 0.176)); // Dark green text (#14532d)
	}
	nb->set_border_width_all(1 * EDSCALE);
	nb->set_border_width(SIDE_LEFT, 4 * EDSCALE);
	nb->set_corner_radius_all(6 * EDSCALE);
	nb->set_content_margin(SIDE_LEFT, 12 * EDSCALE);
	nb->set_content_margin(SIDE_RIGHT, 12 * EDSCALE);
	nb->set_content_margin(SIDE_TOP, 8 * EDSCALE);
	nb->set_content_margin(SIDE_BOTTOM, 8 * EDSCALE);
	gate_notice_panel->add_theme_style_override("panel", nb);
	gate_status_label->set_text(p_msg);
	gate_notice_panel->show();
}

void ProjectManager::_on_bolu_sign_out() {
	bolu_license_verified = false;
	bolu_account_email = String();
	bolu_license_key = String();
	bolu_wallet_usd = 0.0;
	if (EditorSettings::get_singleton()) {
		EditorSettings::get_singleton()->set_setting("bolu/cinema/account_email", String());
		EditorSettings::get_singleton()->set_setting("bolu/cinema/license_key", String());
		EditorSettings::get_singleton()->save();
	}
	if (gate_email_edit) {
		gate_email_edit->set_text(String());
	}
	if (gate_password_edit) {
		gate_password_edit->set_text(String());
	}
	if (gate_license_edit) {
		gate_license_edit->set_text(String());
	}
	_show_gate_notice(String::utf8("Signed out. Complete Step 1 and Step 2 to enter Bólú."), false);
	if (main_vbox) {
		main_vbox->hide();
	}
	if (license_gate_panel) {
		license_gate_panel->show();
	}
}

void ProjectManager::_on_cine_open_full_stage(const String &p_tab) {
	String bridge = _resolve_bolu_bridge();
	if (bridge.is_empty()) {
		_cine_log("[color=#ff6b6b]Bolu Studio bridge not found.[/color]");
		return;
	}
	List<String> args;
	args.push_back(bridge);
	args.push_back("--cloud-url");
	args.push_back("https://bolu.grrn.ng");
	args.push_back("--account");
	args.push_back(bolu_account_email);
	args.push_back("--license-key");
	args.push_back(bolu_license_key);
	args.push_back("open-studio-app");
	if (!p_tab.is_empty()) {
		args.push_back("--tab");
		args.push_back(p_tab);
	}
	String out;
	int code = 0;
	OS::get_singleton()->execute("python3", args, &out, &code, true);
	_cine_log(String::utf8("[color=#6ee7b7]Opened Full Bólú 3D Pose, 2D Sketch & Clips Studio window.[/color]"));
}

void ProjectManager::_on_cine_refresh_media_list() {
	if (!cine_media_list) {
		return;
	}
	cine_media_list->clear();
	const char *subs[3] = { "videos", "pictures", "voices" };
	const char *tags[3] = { "[VIDEO] ", "[PICTURE] ", "[VOICE] " };
	for (int i = 0; i < 3; i++) {
		String dir_path = _ensure_bolu_media_dir(subs[i]);
		Ref<DirAccess> da = DirAccess::open(dir_path);
		if (da.is_null()) {
			continue;
		}
		da->list_dir_begin();
		String fname = da->get_next();
		while (!fname.is_empty()) {
			if (!da->current_is_dir() && !fname.begins_with(".")) {
				String full = dir_path.path_join(fname);
				int idx = cine_media_list->add_item(String(tags[i]) + fname);
				cine_media_list->set_item_metadata(idx, full);
			}
			fname = da->get_next();
		}
		da->list_dir_end();
	}
}

void ProjectManager::_on_cine_open_selected_media() {
	if (!cine_media_list) {
		return;
	}
	Vector<int> sel = cine_media_list->get_selected_items();
	if (sel.is_empty()) {
		return;
	}
	String path = cine_media_list->get_item_metadata(sel[0]);
	if (!path.is_empty() && FileAccess::exists(path)) {
		OS::get_singleton()->shell_open("file://" + path);
	}
}

void ProjectManager::_on_cine_delete_selected_media() {
	if (!cine_media_list) {
		return;
	}
	Vector<int> sel = cine_media_list->get_selected_items();
	if (sel.is_empty()) {
		return;
	}
	String path = cine_media_list->get_item_metadata(sel[0]);
	if (!path.is_empty() && FileAccess::exists(path)) {
		DirAccess::remove_absolute(path);
		_cine_log("[color=#f5c759]Deleted:[/color] " + path.get_file());
		_on_cine_refresh_media_list();
	}
}

void ProjectManager::_on_cine_play_last_voice() {
	if (cine_last_voice_path.is_empty() || !FileAccess::exists(cine_last_voice_path)) {
		_cine_log("[color=#ff6b6b]Generate a Sunny Voice clip first.[/color]");
		return;
	}
	List<String> args;
	args.push_back(cine_last_voice_path);
	OS::get_singleton()->create_process("afplay", args);
	_cine_log("[color=#6ee7b7]Playing Sunny Voice:[/color] " + cine_last_voice_path.get_file());
}

void ProjectManager::_build_license_gate_panel() {
	license_gate_panel = memnew(ScrollContainer);
	license_gate_panel->set_h_size_flags(SIZE_EXPAND_FILL);
	license_gate_panel->set_v_size_flags(SIZE_EXPAND_FILL);
	root_container->add_child(license_gate_panel);

	VBoxContainer *outer = memnew(VBoxContainer);
	outer->set_h_size_flags(SIZE_EXPAND_FILL);
	outer->set_v_size_flags(SIZE_EXPAND_FILL);
	outer->set_alignment(BoxContainer::ALIGNMENT_CENTER);
	outer->add_theme_constant_override("separation", 12 * EDSCALE);
	license_gate_panel->add_child(outer);

	// Brand Header: Cognitus Logo + Bólú Logo
	HBoxContainer *brand_row = memnew(HBoxContainer);
	brand_row->set_alignment(BoxContainer::ALIGNMENT_CENTER);
	brand_row->add_theme_constant_override("separation", 18 * EDSCALE);
	outer->add_child(brand_row);

	String bridge_path = _resolve_bolu_bridge();
	String assets_dir = OS::get_singleton()->get_environment("BOLU_ASSETS_DIR");
	if (assets_dir.is_empty() && !bridge_path.is_empty()) {
		assets_dir = bridge_path.get_base_dir();
	}
	String cog_logo_path = assets_dir.is_empty() ? String() : assets_dir.path_join("cognitus_logo.png");
	if (!cog_logo_path.is_empty() && FileAccess::exists(cog_logo_path)) {
		Ref<Image> cog_img = Image::load_from_file(cog_logo_path);
		if (cog_img.is_valid() && !cog_img->is_empty()) {
			Ref<ImageTexture> cog_tex = ImageTexture::create_from_image(cog_img);
			TextureRect *cog_rect = memnew(TextureRect);
			cog_rect->set_texture(cog_tex);
			cog_rect->set_expand_mode(TextureRect::EXPAND_FIT_WIDTH_PROPORTIONAL);
			cog_rect->set_stretch_mode(TextureRect::STRETCH_KEEP_ASPECT_CENTERED);
			cog_rect->set_custom_minimum_size(Size2(150, 42) * EDSCALE);
			brand_row->add_child(cog_rect);
		}
	} else {
		Label *cog_fallback = memnew(Label("Cognitus"));
		cog_fallback->add_theme_font_size_override("font_size", 28 * EDSCALE);
		cog_fallback->add_theme_color_override("font_color", Color(0.95, 0.94, 0.89));
		brand_row->add_child(cog_fallback);
	}

	Label *brand_sep = memnew(Label(String::utf8("×")));
	brand_sep->add_theme_font_size_override("font_size", 22 * EDSCALE);
	brand_sep->add_theme_color_override("font_color", Color(0.74, 0.55, 0.31));
	brand_row->add_child(brand_sep);

	String bolu_svg_path = assets_dir.is_empty() ? String() : assets_dir.path_join("bolu_logo.svg");
	if (!bolu_svg_path.is_empty() && FileAccess::exists(bolu_svg_path)) {
		String svg_str = FileAccess::get_file_as_string(bolu_svg_path);
		Ref<Image> bolu_img;
		bolu_img.instantiate();
		if (bolu_img->load_svg_from_string(svg_str, 3.0f) == OK && !bolu_img->is_empty()) {
			Ref<ImageTexture> bolu_tex = ImageTexture::create_from_image(bolu_img);
			TextureRect *bolu_rect = memnew(TextureRect);
			bolu_rect->set_texture(bolu_tex);
			bolu_rect->set_expand_mode(TextureRect::EXPAND_FIT_WIDTH_PROPORTIONAL);
			bolu_rect->set_stretch_mode(TextureRect::STRETCH_KEEP_ASPECT_CENTERED);
			bolu_rect->set_custom_minimum_size(Size2(150, 44) * EDSCALE);
			brand_row->add_child(bolu_rect);
		}
	}

	auto style_gate_btn = [](Button *p_btn, const Color &p_base, const Color &p_text) {
		auto make_sb = [](const Color &p_bg, const Color &p_border, int p_bw) {
			Ref<StyleBoxFlat> sb;
			sb.instantiate();
			sb->set_bg_color(p_bg);
			sb->set_border_width_all(p_bw);
			sb->set_border_color(p_border);
			sb->set_corner_radius_all(6 * EDSCALE);
			sb->set_content_margin(SIDE_LEFT, 12 * EDSCALE);
			sb->set_content_margin(SIDE_RIGHT, 12 * EDSCALE);
			sb->set_content_margin(SIDE_TOP, 7 * EDSCALE);
			sb->set_content_margin(SIDE_BOTTOM, 7 * EDSCALE);
			return sb;
		};
		p_btn->add_theme_style_override("normal", make_sb(p_base, p_base.lightened(0.18), 1));
		p_btn->add_theme_style_override("hover", make_sb(p_base.darkened(0.24), p_base.lightened(0.35), 2));
		p_btn->add_theme_style_override("pressed", make_sb(p_base.darkened(0.45), p_base.lightened(0.20), 2));
		p_btn->add_theme_style_override("focus", make_sb(p_base.darkened(0.18), p_base.lightened(0.40), 2));
		p_btn->add_theme_color_override("font_color", p_text);
		p_btn->add_theme_color_override("font_hover_color", p_text);
		p_btn->add_theme_color_override("font_pressed_color", p_text);
		p_btn->add_theme_color_override("font_focus_color", p_text);
	};
	const Color COL_SLATE(0.28, 0.34, 0.44);
	const Color TXT_LIGHT(0.98, 0.98, 0.99);

	Label *powered_lbl = memnew(Label(String::utf8("A Cognitus Lab Product · Bólú Engine v0.0.1")));
	powered_lbl->set_horizontal_alignment(HORIZONTAL_ALIGNMENT_CENTER);
	powered_lbl->add_theme_font_size_override("font_size", 13 * EDSCALE);
	powered_lbl->add_theme_color_override("font_color", Color(0.82, 0.65, 0.36));
	outer->add_child(powered_lbl);

	Label *title = memnew(Label(String::utf8("Account & 1-Year License Activation")));
	title->set_theme_type_variation("HeaderLarge");
	title->set_horizontal_alignment(HORIZONTAL_ALIGNMENT_CENTER);
	outer->add_child(title);

	Label *sub = memnew(Label(String::utf8("Complete Step 1 and Step 2 below to unlock Bólú Game Engine & Bólú Cinematic Studio.")));
	sub->set_horizontal_alignment(HORIZONTAL_ALIGNMENT_CENTER);
	sub->set_autowrap_mode(TextServer::AUTOWRAP_WORD_SMART);
	outer->add_child(sub);

	// Light Notification Banner (hidden until user needs guidance or confirmation)
	gate_notice_panel = memnew(PanelContainer);
	gate_notice_panel->set_h_size_flags(SIZE_EXPAND_FILL);
	gate_notice_panel->hide();
	outer->add_child(gate_notice_panel);

	gate_status_label = memnew(Label);
	gate_status_label->set_autowrap_mode(TextServer::AUTOWRAP_WORD_SMART);
	gate_status_label->add_theme_font_size_override("font_size", 14 * EDSCALE);
	gate_notice_panel->add_child(gate_status_label);

	// Unified Main Frame (Warm Black-Gold Card holding STEP 1 + STEP 2)
	PanelContainer *main_card = memnew(PanelContainer);
	Ref<StyleBoxFlat> main_card_style;
	main_card_style.instantiate();
	main_card_style->set_bg_color(Color(0.15, 0.135, 0.10, 0.95));
	main_card_style->set_border_width(SIDE_LEFT, 4 * EDSCALE);
	main_card_style->set_border_color(Color(0.96, 0.78, 0.35));
	main_card_style->set_corner_radius_all(6 * EDSCALE);
	main_card_style->set_content_margin_all(14 * EDSCALE);
	main_card->add_theme_style_override("panel", main_card_style);
	outer->add_child(main_card);

	VBoxContainer *card_box = memnew(VBoxContainer);
	card_box->add_theme_constant_override("separation", 10 * EDSCALE);
	main_card->add_child(card_box);

	// STEP 1 — Register or Sign In
	Label *s1 = memnew(Label(String::utf8("STEP 1 — Register or Sign In")));
	s1->add_theme_font_size_override("font_size", 20 * EDSCALE);
	s1->add_theme_color_override("font_color", Color(0.96, 0.78, 0.35));
	card_box->add_child(s1);

	HBoxContainer *auth_row = memnew(HBoxContainer);
	auth_row->add_theme_constant_override("separation", 8 * EDSCALE);
	card_box->add_child(auth_row);

	auth_row->add_child(memnew(Label("Email:")));
	gate_email_edit = memnew(LineEdit);
	gate_email_edit->set_h_size_flags(SIZE_EXPAND_FILL);
	gate_email_edit->set_placeholder("you@domain.com");
	if (!bolu_account_email.is_empty()) {
		gate_email_edit->set_text(bolu_account_email);
	}
	auth_row->add_child(gate_email_edit);

	auth_row->add_child(memnew(Label("Username:")));
	gate_username_edit = memnew(LineEdit);
	gate_username_edit->set_custom_minimum_size(Size2(140 * EDSCALE, 0));
	gate_username_edit->set_placeholder("Unique username");
	auth_row->add_child(gate_username_edit);

	auth_row->add_child(memnew(Label("Password:")));
	gate_password_edit = memnew(LineEdit);
	gate_password_edit->set_secret(true);
	gate_password_edit->set_custom_minimum_size(Size2(140 * EDSCALE, 0));
	gate_password_edit->set_placeholder("min 8 chars");
	auth_row->add_child(gate_password_edit);

	Button *btn_reg = memnew(Button("Register"));
	style_gate_btn(btn_reg, COL_SLATE, TXT_LIGHT);
	btn_reg->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_on_gate_register));
	auth_row->add_child(btn_reg);

	Button *btn_login = memnew(Button("Sign In"));
	style_gate_btn(btn_login, COL_SLATE, TXT_LIGHT);
	btn_login->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_on_gate_login));
	auth_row->add_child(btn_login);

	// Required Cognitus Lab Legal Policies Acceptance Row
	HBoxContainer *legal_row = memnew(HBoxContainer);
	legal_row->add_theme_constant_override("separation", 8 * EDSCALE);
	card_box->add_child(legal_row);

	gate_terms_checkbox = memnew(CheckBox);
	gate_terms_checkbox->set_text("I accept the Cognitus Lab");
	legal_row->add_child(gate_terms_checkbox);

	auto add_legal_link = [&](const String &p_label, const String &p_uri) {
		LinkButton *lb = memnew(LinkButton);
		lb->set_text(p_label);
		lb->set_uri(p_uri);
		lb->set_underline_mode(LinkButton::UNDERLINE_MODE_ALWAYS);
		lb->add_theme_color_override("font_color", Color(0.96, 0.78, 0.35));
		lb->add_theme_color_override("font_hover_color", Color(1.0, 0.90, 0.55));
		legal_row->add_child(lb);
	};
	add_legal_link("Disclaimer", "https://cognitus.grrn.io/disclaimer");
	legal_row->add_child(memnew(Label(String::utf8("·"))));
	add_legal_link("Terms and Conditions", "https://cognitus.grrn.io/terms-and-conditions");
	legal_row->add_child(memnew(Label(String::utf8("·"))));
	add_legal_link("Terms of Use", "https://cognitus.grrn.io/terms-of-use");
	legal_row->add_child(memnew(Label(String::utf8("·"))));
	add_legal_link("Privacy Policy", "https://cognitus.grrn.io/privacy-policy");

	card_box->add_child(memnew(HSeparator));

	// STEP 2 — 1-Year Bólú License ($25/year) & Machine Activation
	Label *s2 = memnew(Label(String::utf8("STEP 2 — 1-Year Bólú License ($25/year) & Machine Activation")));
	s2->add_theme_font_size_override("font_size", 20 * EDSCALE);
	s2->add_theme_color_override("font_color", Color(0.96, 0.78, 0.35));
	card_box->add_child(s2);

	HBoxContainer *lic_row = memnew(HBoxContainer);
	lic_row->add_theme_constant_override("separation", 8 * EDSCALE);
	card_box->add_child(lic_row);

	Button *btn_pay_yr = memnew(Button("Pay 1-Year License ($25/yr with Square)"));
	style_gate_btn(btn_pay_yr, COL_SLATE, TXT_LIGHT);
	btn_pay_yr->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_on_gate_pay_yearly));
	lic_row->add_child(btn_pay_yr);

	Label *auto_note = memnew(Label(String::utf8("Opens Square Secure Payment Overlay — once paid, your license activates and opens Bólú automatically.")));
	auto_note->set_h_size_flags(SIZE_EXPAND_FILL);
	auto_note->set_autowrap_mode(TextServer::AUTOWRAP_WORD_SMART);
	lic_row->add_child(auto_note);

	HBoxContainer *key_row = memnew(HBoxContainer);
	key_row->add_theme_constant_override("separation", 8 * EDSCALE);
	card_box->add_child(key_row);

	key_row->add_child(memnew(Label("Existing License Key:")));
	gate_license_edit = memnew(LineEdit);
	gate_license_edit->set_h_size_flags(SIZE_EXPAND_FILL);
	gate_license_edit->set_placeholder(String::utf8("Paste your existing Bólú License Key..."));
	if (!bolu_license_key.is_empty()) {
		gate_license_edit->set_text(bolu_license_key);
	}
	key_row->add_child(gate_license_edit);

	Button *btn_act = memnew(Button(String::utf8("Activate This PC & Enter Bólú")));
	style_gate_btn(btn_act, COL_SLATE, TXT_LIGHT);
	btn_act->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_on_gate_activate_license));
	key_row->add_child(btn_act);

	outer->add_child(memnew(HSeparator));

	// Password Reset (moved cleanly below the main frame)
	Label *rp_hdr = memnew(Label("Forgot / Reset Password"));
	rp_hdr->set_theme_type_variation("HeaderSmall");
	outer->add_child(rp_hdr);

	HBoxContainer *reset_row = memnew(HBoxContainer);
	reset_row->add_theme_constant_override("separation", 8 * EDSCALE);
	outer->add_child(reset_row);

	reset_row->add_child(memnew(Label("Recovery Phrase:")));
	gate_recovery_edit = memnew(LineEdit);
	gate_recovery_edit->set_h_size_flags(SIZE_EXPAND_FILL);
	gate_recovery_edit->set_placeholder("Recovery phrase (saved on Register) or existing License Key");
	reset_row->add_child(gate_recovery_edit);

	gate_new_pw_edit = memnew(LineEdit);
	gate_new_pw_edit->set_secret(true);
	gate_new_pw_edit->set_custom_minimum_size(Size2(160 * EDSCALE, 0));
	gate_new_pw_edit->set_placeholder("New password (8+ chars)");
	reset_row->add_child(gate_new_pw_edit);

	Button *btn_rp = memnew(Button("Reset Password"));
	style_gate_btn(btn_rp, COL_SLATE, TXT_LIGHT);
	btn_rp->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_on_gate_reset_pw));
	reset_row->add_child(btn_rp);

	// In-App Square Payment Overlay Status Dialog + Auto-Polling Timer
	square_overlay_dialog = memnew(AcceptDialog);
	square_overlay_dialog->set_title("Square Secure Checkout");
	square_overlay_dialog->set_ok_button_text("Cancel / Close");
	square_overlay_dialog->connect("confirmed", callable_mp(this, &ProjectManager::_on_square_overlay_closed));
	square_overlay_dialog->connect("canceled", callable_mp(this, &ProjectManager::_on_square_overlay_closed));
	add_child(square_overlay_dialog);

	square_poll_timer = memnew(Timer);
	square_poll_timer->set_wait_time(2.0);
	square_poll_timer->set_one_shot(false);
	square_poll_timer->connect("timeout", callable_mp(this, &ProjectManager::_on_square_poll_tick));
	add_child(square_poll_timer);
}

void ProjectManager::_build_bolu_cinematic_home() {
	bolu_cinematic_view = memnew(ScrollContainer);
	bolu_cinematic_view->set_name("BoluCinematicStudioTab");
	bolu_cinematic_view->set_h_size_flags(SIZE_EXPAND_FILL);
	bolu_cinematic_view->set_v_size_flags(SIZE_EXPAND_FILL);

	VBoxContainer *vb = memnew(VBoxContainer);
	vb->set_h_size_flags(SIZE_EXPAND_FILL);
	vb->set_v_size_flags(SIZE_EXPAND_FILL);
	vb->add_theme_constant_override("separation", 10 * EDSCALE);
	bolu_cinematic_view->add_child(vb);

	// Header & Live Shared Wallet + Full 3D/2D Studio Window
	HBoxContainer *hdr = memnew(HBoxContainer);
	hdr->add_theme_constant_override("separation", 10 * EDSCALE);
	vb->add_child(hdr);

	Label *brand = memnew(Label(String::utf8("BÓLÚ CINEMATIC STUDIO — 3D Pose · 2D Sketch · AI Pictures · Voice · Live Video · Clips")));
	brand->set_theme_type_variation("HeaderMedium");
	brand->set_h_size_flags(SIZE_EXPAND_FILL);
	hdr->add_child(brand);

	Button *btn_full_studio = memnew(Button(String::utf8("Open Full 3D Pose & 2D Sketch Studio")));
	btn_full_studio->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_on_cine_open_full_stage).bind(String("stage3d")));
	hdr->add_child(btn_full_studio);

	cine_wallet_label = memnew(Label("Wallet: $0.00"));
	hdr->add_child(cine_wallet_label);

	Button *btn_ref = memnew(Button("Refresh Wallet"));
	btn_ref->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_on_cine_refresh_wallet));
	hdr->add_child(btn_ref);

	// 5-Tab Unified Native Studio Container (All features preserved inside Bólú Desktop)
	TabContainer *studio_tabs = memnew(TabContainer);
	studio_tabs->set_h_size_flags(SIZE_EXPAND_FILL);
	studio_tabs->set_v_size_flags(SIZE_EXPAND_FILL);
	vb->add_child(studio_tabs);

	// --- TAB 1: Story, AI Pictures, Voice & Live AI Video ---
	VBoxContainer *tab_main = memnew(VBoxContainer);
	tab_main->set_name("TabStoryVideo");
	tab_main->add_theme_constant_override("separation", 8 * EDSCALE);
	studio_tabs->add_child(tab_main);
	studio_tabs->set_tab_title(studio_tabs->get_tab_count() - 1, "Story & Live Video");

	HBoxContainer *pbar = memnew(HBoxContainer);
	pbar->add_theme_constant_override("separation", 6 * EDSCALE);
	tab_main->add_child(pbar);

	Label *pl = memnew(Label("Story / Screenplay / Voice / Picture / Video Prompt:"));
	pl->set_h_size_flags(SIZE_EXPAND_FILL);
	pbar->add_child(pl);

	Button *b_sw = memnew(Button(String::utf8("✦ AI Write Story (Free)")));
	b_sw->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_on_cine_story_assist).bind(String("story_write")));
	pbar->add_child(b_sw);

	Button *b_ss = memnew(Button(String::utf8("✦ AI Summarize (Free)")));
	b_ss->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_on_cine_story_assist).bind(String("story_summarize")));
	pbar->add_child(b_ss);

	Button *b_su = memnew(Button(String::utf8("✦ AI Rewrite / Polish (Free)")));
	b_su->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_on_cine_story_assist).bind(String("story_update")));
	pbar->add_child(b_su);

	cine_prompt_edit = memnew(TextEdit);
	cine_prompt_edit->set_custom_minimum_size(Size2(0, 125 * EDSCALE));
	cine_prompt_edit->set_h_size_flags(SIZE_EXPAND_FILL);
	cine_prompt_edit->set_line_wrapping_mode(TextEdit::LINE_WRAPPING_BOUNDARY);
	cine_prompt_edit->set_placeholder("Write your story, dialogue, concept art, or game/cinema video prompt here...");
	tab_main->add_child(cine_prompt_edit);

	// Parameters
	HBoxContainer *params = memnew(HBoxContainer);
	params->add_theme_constant_override("separation", 8 * EDSCALE);
	tab_main->add_child(params);

	params->add_child(memnew(Label("Duration (sec):")));
	cine_duration_spin = memnew(SpinBox);
	cine_duration_spin->set_min(1);
	cine_duration_spin->set_max(15);
	cine_duration_spin->set_value(5);
	cine_duration_spin->connect(SceneStringName(value_changed), callable_mp(this, &ProjectManager::_on_cine_duration_changed));
	params->add_child(cine_duration_spin);

	params->add_child(memnew(Label("Aspect:")));
	cine_aspect_option = memnew(OptionButton);
	cine_aspect_option->add_item("16:9", 0);
	cine_aspect_option->add_item("9:16", 1);
	cine_aspect_option->add_item("1:1", 2);
	cine_aspect_option->add_item("4:3", 3);
	params->add_child(cine_aspect_option);

	params->add_child(memnew(Label("Resolution:")));
	cine_res_option = memnew(OptionButton);
	cine_res_option->add_item("720P", 0);
	cine_res_option->add_item("480P", 1);
	cine_res_option->add_item("1080P", 2);
	params->add_child(cine_res_option);

	params->add_child(memnew(Label("Sunny Voice:")));
	cine_voice_option = memnew(OptionButton);
	cine_voice_option->add_item("Sunny Narrator", 0);
	cine_voice_option->set_item_metadata(0, "sunny_narrator");
	cine_voice_option->add_item("Sunny Warm", 1);
	cine_voice_option->set_item_metadata(1, "sunny_warm");
	cine_voice_option->add_item("Sunny Hero", 2);
	cine_voice_option->set_item_metadata(2, "sunny_hero");
	cine_voice_option->add_item("Sunny Cinematic", 3);
	cine_voice_option->set_item_metadata(3, "sunny_cinematic");
	params->add_child(cine_voice_option);

	cine_cost_label = memnew(Label("Est. Video Cost: $4.50 (5s x $0.90/s)"));
	params->add_child(cine_cost_label);

	// Generate Buttons
	HBoxContainer *acts = memnew(HBoxContainer);
	acts->add_theme_constant_override("separation", 10 * EDSCALE);
	tab_main->add_child(acts);

	Button *b_v = memnew(Button(String::utf8("Generate Sunny Voice (FREE)")));
	b_v->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_on_cine_gen_voice));
	acts->add_child(b_v);

	Button *b_play_v = memnew(Button("Play Last Voice"));
	b_play_v->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_on_cine_play_last_voice));
	acts->add_child(b_play_v);

	Button *b_p = memnew(Button(String::utf8("Generate AI Picture (FREE)")));
	b_p->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_on_cine_gen_picture));
	acts->add_child(b_p);

	Button *b_vid = memnew(Button(String::utf8("Generate Live AI Video ($0.90/sec)")));
	b_vid->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_on_cine_gen_video));
	acts->add_child(b_vid);

	// Shared In-App Wallet Top-Up Bar
	HBoxContainer *wbar = memnew(HBoxContainer);
	wbar->add_theme_constant_override("separation", 8 * EDSCALE);
	tab_main->add_child(wbar);

	wbar->add_child(memnew(Label("Load Wallet (USD, min $5):")));
	cine_wallet_spin = memnew(SpinBox);
	cine_wallet_spin->set_min(5);
	cine_wallet_spin->set_max(1000);
	cine_wallet_spin->set_value(5);
	wbar->add_child(cine_wallet_spin);

	Button *b_wf = memnew(Button("Fund Wallet with Square ($5+)"));
	b_wf->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_on_gate_fund_wallet).bind(false));
	wbar->add_child(b_wf);

	Label *wauto = memnew(Label(String::utf8("Wallet updates automatically as soon as Square confirms payment.")));
	wbar->add_child(wauto);

	cine_log = memnew(RichTextLabel);
	cine_log->set_use_bbcode(true);
	cine_log->set_scroll_follow(true);
	cine_log->set_selection_enabled(true);
	cine_log->set_v_size_flags(SIZE_EXPAND_FILL);
	cine_log->set_custom_minimum_size(Size2(0, 120 * EDSCALE));
	cine_log->append_text(String::utf8("[color=#bd8b50]Bólú Cinematic Studio ready.[/color] Outputs save to Documents/BoluCinematic/. Sunny Voice, AI Pictures & AI Story Writer are FREE; Live AI Video deducts $0.90/sec from your shared wallet.\n"));
	tab_main->add_child(cine_log);

	// --- TAB 2: 3D Pose & Animation Stage ---
	VBoxContainer *tab_3d = memnew(VBoxContainer);
	tab_3d->set_name("Tab3DStage");
	tab_3d->add_theme_constant_override("separation", 10 * EDSCALE);
	studio_tabs->add_child(tab_3d);
	studio_tabs->set_tab_title(studio_tabs->get_tab_count() - 1, "3D Pose & Animation");

	Label *l3d = memnew(Label(String::utf8("Interactive 3D Pose & Keyframe Animation Stage (Humans, Crowds, Animals, Vehicles, Sci-Fi, Auto-KF, Joint Inspector & Local SQLite Save/Load)")));
	l3d->set_autowrap_mode(TextServer::AUTOWRAP_WORD_SMART);
	tab_3d->add_child(l3d);

	Button *btn_launch_3d = memnew(Button(String::utf8("Launch Interactive 3D Pose & Animation Stage Window")));
	btn_launch_3d->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_on_cine_open_full_stage).bind(String("stage3d")));
	tab_3d->add_child(btn_launch_3d);

	// --- TAB 3: 2D Sketch Board ---
	VBoxContainer *tab_2d = memnew(VBoxContainer);
	tab_2d->set_name("Tab2DSketch");
	tab_2d->add_theme_constant_override("separation", 10 * EDSCALE);
	studio_tabs->add_child(tab_2d);
	studio_tabs->set_tab_title(studio_tabs->get_tab_count() - 1, "2D Sketch");

	Label *l2d = memnew(Label(String::utf8("Interactive 2D Storyboard Sketch Canvas — Draw scenes, characters, and camera layouts and send directly to AI Pictures or Live Video.")));
	l2d->set_autowrap_mode(TextServer::AUTOWRAP_WORD_SMART);
	tab_2d->add_child(l2d);

	Button *btn_launch_2d = memnew(Button(String::utf8("Launch Interactive 2D Sketch Canvas Window")));
	btn_launch_2d->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_on_cine_open_full_stage).bind(String("sketch")));
	tab_2d->add_child(btn_launch_2d);

	// --- TAB 4: AI Pictures (FREE) Live Preview ---
	VBoxContainer *tab_pic = memnew(VBoxContainer);
	tab_pic->set_name("TabAIPictures");
	tab_pic->add_theme_constant_override("separation", 8 * EDSCALE);
	studio_tabs->add_child(tab_pic);
	studio_tabs->set_tab_title(studio_tabs->get_tab_count() - 1, "AI Pictures (FREE)");

	HBoxContainer *pic_bar = memnew(HBoxContainer);
	tab_pic->add_child(pic_bar);
	Button *btn_pic_gen2 = memnew(Button(String::utf8("Generate AI Picture from Prompt (FREE)")));
	btn_pic_gen2->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_on_cine_gen_picture));
	pic_bar->add_child(btn_pic_gen2);
	Button *btn_pic_full = memnew(Button("Open Full Picture Gallery Window"));
	btn_pic_full->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_on_cine_open_full_stage).bind(String("pictures")));
	pic_bar->add_child(btn_pic_full);

	cine_pic_preview = memnew(TextureRect);
	cine_pic_preview->set_h_size_flags(SIZE_EXPAND_FILL);
	cine_pic_preview->set_v_size_flags(SIZE_EXPAND_FILL);
	cine_pic_preview->set_expand_mode(TextureRect::EXPAND_IGNORE_SIZE);
	cine_pic_preview->set_stretch_mode(TextureRect::STRETCH_KEEP_ASPECT_CENTERED);
	cine_pic_preview->set_custom_minimum_size(Size2(0, 260 * EDSCALE));
	tab_pic->add_child(cine_pic_preview);

	// --- TAB 5: Clips, Pictures & Voices Library (with Delete) ---
	VBoxContainer *tab_lib = memnew(VBoxContainer);
	tab_lib->set_name("TabClipsLibrary");
	tab_lib->add_theme_constant_override("separation", 8 * EDSCALE);
	studio_tabs->add_child(tab_lib);
	studio_tabs->set_tab_title(studio_tabs->get_tab_count() - 1, "Clips & Media Library");

	HBoxContainer *lib_bar = memnew(HBoxContainer);
	lib_bar->add_theme_constant_override("separation", 8 * EDSCALE);
	tab_lib->add_child(lib_bar);

	Button *btn_lib_ref = memnew(Button("Refresh Library"));
	btn_lib_ref->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_on_cine_refresh_media_list));
	lib_bar->add_child(btn_lib_ref);

	Button *btn_lib_open = memnew(Button("Open / Play Selected"));
	btn_lib_open->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_on_cine_open_selected_media));
	lib_bar->add_child(btn_lib_open);

	Button *btn_lib_del = memnew(Button("Delete Selected"));
	btn_lib_del->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_on_cine_delete_selected_media));
	lib_bar->add_child(btn_lib_del);

	cine_media_list = memnew(ItemList);
	cine_media_list->set_h_size_flags(SIZE_EXPAND_FILL);
	cine_media_list->set_v_size_flags(SIZE_EXPAND_FILL);
	cine_media_list->set_custom_minimum_size(Size2(0, 240 * EDSCALE));
	tab_lib->add_child(cine_media_list);

	_add_main_view(MAIN_VIEW_CINEMATIC, String::utf8("Bolu Cinematic Studio"), Ref<Texture2D>(), bolu_cinematic_view);
}

void ProjectManager::_on_gate_register() {
	String bridge = _resolve_bolu_bridge();
	if (bridge.is_empty() || !gate_email_edit || !gate_username_edit || !gate_password_edit) {
		return;
	}
	String email = gate_email_edit->get_text().strip_edges();
	String uname = gate_username_edit->get_text().strip_edges();
	String pw = gate_password_edit->get_text();
	Vector<String> missing;
	Control *first_focus = nullptr;
	if (email.is_empty() || !email.contains("@") || !email.contains(".")) {
		missing.push_back("valid Email");
		if (!first_focus) {
			first_focus = gate_email_edit;
		}
	}
	if (uname.length() < 2) {
		missing.push_back("Username (min 2 chars)");
		if (!first_focus) {
			first_focus = gate_username_edit;
		}
	}
	if (pw.length() < 8) {
		missing.push_back("Password (min 8 chars)");
		if (!first_focus) {
			first_focus = gate_password_edit;
		}
	}
	if (!missing.is_empty()) {
		_show_gate_notice(String::utf8("Please complete Step 1 — missing: ") + String(", ").join(missing) + ".", true);
		if (first_focus) {
			first_focus->grab_focus();
		}
		return;
	}
	if (gate_terms_checkbox && !gate_terms_checkbox->is_pressed()) {
		_show_gate_notice(String::utf8("Please accept the Cognitus Lab Disclaimer, Terms and Conditions, Terms of Use, and Privacy Policy before registering."), true);
		gate_terms_checkbox->grab_focus();
		return;
	}

	String rec = gate_recovery_edit ? gate_recovery_edit->get_text().strip_edges() : String();
	List<String> args;
	args.push_back(bridge);
	args.push_back("--cloud-url");
	args.push_back("https://bolu.grrn.ng");
	args.push_back("register");
	args.push_back("--email");
	args.push_back(email);
	args.push_back("--name");
	args.push_back(uname);
	args.push_back("--password");
	args.push_back(pw);
	if (!rec.is_empty()) {
		args.push_back("--recovery-phrase");
		args.push_back(rec);
	}
	String out;
	int code = 0;
	OS::get_singleton()->execute("python3", args, &out, &code, true);
	Variant parsed = JSON::parse_string(out.strip_edges());
	if (parsed.get_type() == Variant::DICTIONARY) {
		Dictionary d = parsed;
		if (d.get("ok", false)) {
			bolu_account_email = email.to_lower();
			if (EditorSettings::get_singleton()) {
				EditorSettings::get_singleton()->set_setting("bolu/cinema/account_email", bolu_account_email);
			}
			_show_gate_notice(String::utf8("Step 1 complete! Registered ") + bolu_account_email + String::utf8(". Remaining: Step 2 — click 'Pay 1-Year License ($25/yr with Square)' or activate an existing key."), false);
			return;
		}
		_show_gate_notice("Step 1 Error: " + String(d.get("error", "Registration failed.")), true);
	} else {
		_show_gate_notice(String::utf8("Could not reach Bólú server. Please check your internet connection and try again."), true);
	}
}

void ProjectManager::_on_gate_login() {
	String bridge = _resolve_bolu_bridge();
	if (bridge.is_empty() || !gate_email_edit || !gate_password_edit) {
		return;
	}
	String email = gate_email_edit->get_text().strip_edges();
	String pw = gate_password_edit->get_text();
	Vector<String> missing;
	Control *first_focus = nullptr;
	if (email.is_empty() || !email.contains("@")) {
		missing.push_back("Email");
		if (!first_focus) {
			first_focus = gate_email_edit;
		}
	}
	if (pw.is_empty()) {
		missing.push_back("Password");
		if (!first_focus) {
			first_focus = gate_password_edit;
		}
	}
	if (!missing.is_empty()) {
		_show_gate_notice(String::utf8("Please fill Step 1 to Sign In — missing: ") + String(", ").join(missing) + ".", true);
		if (first_focus) {
			first_focus->grab_focus();
		}
		return;
	}

	List<String> args;
	args.push_back(bridge);
	args.push_back("--cloud-url");
	args.push_back("https://bolu.grrn.ng");
	args.push_back("login");
	args.push_back("--email");
	args.push_back(email);
	args.push_back("--password");
	args.push_back(pw);
	String out;
	int code = 0;
	OS::get_singleton()->execute("python3", args, &out, &code, true);
	Variant parsed = JSON::parse_string(out.strip_edges());
	if (parsed.get_type() == Variant::DICTIONARY) {
		Dictionary d = parsed;
		if (d.get("ok", false)) {
			Dictionary u = d.get("user", Dictionary());
			bolu_account_email = String(u.get("email", email)).to_lower();
			bolu_wallet_usd = double(u.get("wallet_balance_usd", 0.0));
			String lic = String(u.get("license_key", ""));
			if (EditorSettings::get_singleton()) {
				EditorSettings::get_singleton()->set_setting("bolu/cinema/account_email", bolu_account_email);
			}
			if (!lic.is_empty() && gate_license_edit) {
				gate_license_edit->set_text(lic);
				bolu_license_key = lic;
				_on_gate_activate_license();
				return;
			}
			_show_gate_notice(String::utf8("Step 1 complete! Signed in as ") + bolu_account_email + String::utf8(". Remaining: Step 2 — pay for or activate your 1-Year Bólú License ($25/yr)."), false);
			return;
		}
		_show_gate_notice("Sign-In Error: " + String(d.get("error", "Invalid email or password.")), true);
	} else {
		_show_gate_notice(String::utf8("Could not reach Bólú server. Please check your internet connection."), true);
	}
}

void ProjectManager::_on_gate_reset_pw() {
	String bridge = _resolve_bolu_bridge();
	if (bridge.is_empty() || !gate_email_edit || !gate_username_edit || !gate_recovery_edit || !gate_new_pw_edit) {
		return;
	}
	String email = gate_email_edit->get_text().strip_edges();
	String uname = gate_username_edit->get_text().strip_edges();
	String rec = gate_recovery_edit->get_text().strip_edges();
	String npw = gate_new_pw_edit->get_text();
	Vector<String> missing;
	if (email.is_empty() || !email.contains("@")) {
		missing.push_back("Email (in Step 1)");
	}
	if (uname.is_empty()) {
		missing.push_back("Username (in Step 1)");
	}
	if (rec.is_empty()) {
		missing.push_back("Recovery Phrase or License Key");
	}
	if (npw.length() < 8) {
		missing.push_back("New Password (min 8 chars)");
	}
	if (!missing.is_empty()) {
		_show_gate_notice(String::utf8("Please fill all Reset Password fields — missing: ") + String(", ").join(missing) + ".", true);
		return;
	}

	List<String> args;
	args.push_back(bridge);
	args.push_back("--cloud-url");
	args.push_back("https://bolu.grrn.ng");
	args.push_back("reset-password");
	args.push_back("--email");
	args.push_back(email);
	args.push_back("--username");
	args.push_back(uname);
	args.push_back("--recovery-phrase");
	args.push_back(rec);
	args.push_back("--new-password");
	args.push_back(npw);
	String out;
	int code = 0;
	OS::get_singleton()->execute("python3", args, &out, &code, true);
	Variant parsed = JSON::parse_string(out.strip_edges());
	if (parsed.get_type() == Variant::DICTIONARY) {
		Dictionary d = parsed;
		bool ok = d.get("ok", false);
		_show_gate_notice(ok ? String(d.get("message", "Password updated. You can now Sign In.")) : ("Reset Error: " + String(d.get("error", "Reset failed"))), !ok);
	}
}

void ProjectManager::_start_square_payment_overlay(const String &p_order_id, const String &p_pay_url, const String &p_kind, bool p_from_gate) {
	pending_square_order_id = p_order_id;
	pending_square_kind = p_kind;
	pending_square_from_gate = p_from_gate;

	String bridge = _resolve_bolu_bridge();
	if (!bridge.is_empty()) {
		List<String> ov_args;
		ov_args.push_back(bridge);
		ov_args.push_back("open-square-overlay");
		ov_args.push_back("--url");
		ov_args.push_back(p_pay_url);
		String ov_out;
		int ov_code = 0;
		OS::get_singleton()->execute("python3", ov_args, &ov_out, &ov_code, true);
	} else {
		OS::get_singleton()->shell_open(p_pay_url);
	}

	if (square_overlay_dialog) {
		if (p_kind == "subscription") {
			square_overlay_dialog->set_text(String::utf8("Square Secure Payment Overlay is open.\n\nComplete your $25.00 1-Year Bólú License payment in the Square window.\nOnce confirmed by Square webhook, your license will register automatically and bring you straight to the Bólú Homepage."));
		} else {
			square_overlay_dialog->set_text(String::utf8("Square Secure Payment Overlay is open.\n\nComplete your wallet top-up in the Square window.\nYour shared video wallet balance will update automatically as soon as Square confirms payment."));
		}
		square_overlay_dialog->popup_centered(Size2(500, 180) * EDSCALE);
	}
	if (square_poll_timer) {
		square_poll_timer->start();
	}
}

void ProjectManager::_on_square_overlay_closed() {
	if (square_poll_timer) {
		square_poll_timer->stop();
	}
	pending_square_order_id = String();
}

void ProjectManager::_on_square_poll_tick() {
	if (pending_square_order_id.is_empty()) {
		if (square_poll_timer) {
			square_poll_timer->stop();
		}
		return;
	}
	String bridge = _resolve_bolu_bridge();
	if (bridge.is_empty()) {
		return;
	}
	List<String> args;
	args.push_back(bridge);
	args.push_back("--cloud-url");
	args.push_back("https://bolu.grrn.ng");
	args.push_back("order-status");
	args.push_back("--order-id");
	args.push_back(pending_square_order_id);
	String out;
	int code = 0;
	OS::get_singleton()->execute("python3", args, &out, &code, true);
	Variant parsed = JSON::parse_string(out.strip_edges());
	if (parsed.get_type() != Variant::DICTIONARY) {
		return;
	}
	Dictionary d = parsed;
	if (!d.get("paid", false)) {
		return;
	}

	// Payment confirmed by Square / Webhook! Stop polling & close overlay.
	if (square_poll_timer) {
		square_poll_timer->stop();
	}
	if (square_overlay_dialog) {
		square_overlay_dialog->hide();
	}
	pending_square_order_id = String();

	String kind = String(d.get("kind", pending_square_kind));
	String lic = String(d.get("license_key", ""));
	bolu_wallet_usd = double(d.get("wallet_balance_usd", bolu_wallet_usd));
	if (cine_wallet_label) {
		cine_wallet_label->set_text(vformat("Wallet: $%.2f", bolu_wallet_usd));
	}

	if (kind == "subscription" && !lic.is_empty()) {
		bolu_license_key = lic;
		if (gate_license_edit) {
			gate_license_edit->set_text(lic);
		}
		if (EditorSettings::get_singleton()) {
			EditorSettings::get_singleton()->set_setting("bolu/cinema/license_key", lic);
		}
		if (gate_status_label) {
			gate_status_label->set_text(String::utf8("Payment confirmed! Activating your 1-Year Bólú License on this PC..."));
		}
		_on_gate_activate_license();
		return;
	}

	_on_cine_refresh_wallet();
	if (pending_square_from_gate && gate_status_label) {
		gate_status_label->set_text(vformat("Wallet funded! Current balance: $%.2f.", bolu_wallet_usd));
	} else {
		_cine_log(vformat("[color=#6ee7b7]Square payment confirmed! Wallet balance: $%.2f[/color]", bolu_wallet_usd));
	}
}

void ProjectManager::_on_gate_pay_yearly() {
	String bridge = _resolve_bolu_bridge();
	if (bridge.is_empty()) {
		return;
	}
	if (bolu_account_email.is_empty()) {
		String email = gate_email_edit ? gate_email_edit->get_text().strip_edges() : String();
		String uname = gate_username_edit ? gate_username_edit->get_text().strip_edges() : String();
		String pw = gate_password_edit ? gate_password_edit->get_text() : String();
		Vector<String> missing;
		Control *first_focus = nullptr;
		if (email.is_empty() || !email.contains("@")) {
			missing.push_back("Email");
			if (!first_focus) {
				first_focus = gate_email_edit;
			}
		}
		if (uname.length() < 2) {
			missing.push_back("Username");
			if (!first_focus) {
				first_focus = gate_username_edit;
			}
		}
		if (pw.length() < 8) {
			missing.push_back("Password (min 8 chars)");
			if (!first_focus) {
				first_focus = gate_password_edit;
			}
		}
		if (!missing.is_empty()) {
			_show_gate_notice(String::utf8("Please complete Step 1 before Step 2 — missing: ") + String(", ").join(missing) + String::utf8(", then click Register or Sign In."), true);
		} else {
			_show_gate_notice(String::utf8("Almost there! Please click Register or Sign In in Step 1 first before paying in Step 2."), true);
		}
		if (first_focus) {
			first_focus->grab_focus();
		}
		return;
	}
	String acct = bolu_account_email;
	List<String> args;
	args.push_back(bridge);
	args.push_back("--cloud-url");
	args.push_back("https://bolu.grrn.ng");
	args.push_back("--account");
	args.push_back(acct);
	args.push_back("checkout");
	args.push_back("--kind");
	args.push_back("subscription");
	String out;
	int code = 0;
	OS::get_singleton()->execute("python3", args, &out, &code, true);
	Variant parsed = JSON::parse_string(out.strip_edges());
	if (parsed.get_type() == Variant::DICTIONARY) {
		Dictionary d = parsed;
		if (d.get("ok", false)) {
			String oid = String(d.get("order_id", ""));
			String pay_url = String(d.get("pay_url", d.get("checkout_url", "")));
			_show_gate_notice(String::utf8("Square Payment Overlay opened — complete payment and your 1-Year Bólú License will activate automatically."), false);
			_start_square_payment_overlay(oid, pay_url, "subscription", true);
			return;
		}
		_show_gate_notice("Checkout error: " + String(d.get("error", "Failed")), true);
	}
}

void ProjectManager::_on_gate_fund_wallet(bool p_from_gate) {
	String bridge = _resolve_bolu_bridge();
	String acct = bolu_account_email.is_empty() && gate_email_edit ? gate_email_edit->get_text().strip_edges() : bolu_account_email;
	if (bridge.is_empty() || acct.is_empty()) {
		String msg = "Register or sign in with your email first.";
		if (p_from_gate && gate_status_label) {
			gate_status_label->set_text(msg);
		} else {
			_cine_log("[color=#ff6b6b]" + msg + "[/color]");
		}
		return;
	}
	double amt = p_from_gate ? (gate_wallet_spin ? gate_wallet_spin->get_value() : 5.0) : (cine_wallet_spin ? cine_wallet_spin->get_value() : 5.0);
	List<String> args;
	args.push_back(bridge);
	args.push_back("--cloud-url");
	args.push_back("https://bolu.grrn.ng");
	args.push_back("--account");
	args.push_back(acct);
	args.push_back("checkout");
	args.push_back("--kind");
	args.push_back("topup");
	args.push_back("--amount");
	args.push_back(String::num(amt, 2));
	String out;
	int code = 0;
	OS::get_singleton()->execute("python3", args, &out, &code, true);
	Variant parsed = JSON::parse_string(out.strip_edges());
	if (parsed.get_type() == Variant::DICTIONARY) {
		Dictionary d = parsed;
		if (d.get("ok", false)) {
			String oid = String(d.get("order_id", ""));
			String pay_url = String(d.get("pay_url", d.get("checkout_url", "")));
			if (p_from_gate && gate_status_label) {
				gate_status_label->set_text(vformat(String::utf8("Square Wallet Overlay ($%.2f) opened — waiting for confirmation..."), amt));
			} else {
				_cine_log(vformat(String::utf8("[color=#6ee7b7]Square Wallet Overlay ($%.2f) opened — balance will update automatically after payment.[/color]"), amt));
			}
			_start_square_payment_overlay(oid, pay_url, "topup", p_from_gate);
			return;
		}
		String err = String(d.get("error", "Checkout failed"));
		if (p_from_gate && gate_status_label) {
			gate_status_label->set_text(err);
		} else {
			_cine_log("[color=#ff6b6b]" + err + "[/color]");
		}
	}
}

void ProjectManager::_on_gate_activate_license() {
	String bridge = _resolve_bolu_bridge();
	if (bridge.is_empty()) {
		return;
	}
	String lic = gate_license_edit ? gate_license_edit->get_text().strip_edges() : bolu_license_key;
	if (bolu_account_email.is_empty() && lic.is_empty()) {
		_show_gate_notice(String::utf8("Please complete Step 1 (Register or Sign In) and Step 2 (Pay $25/yr or paste your Bólú License Key)."), true);
		if (gate_email_edit) {
			gate_email_edit->grab_focus();
		}
		return;
	}
	if (lic.is_empty()) {
		_show_gate_notice(String::utf8("Remaining in Step 2: please paste your 1-Year Bólú License Key or click 'Pay 1-Year License ($25/yr with Square)' above."), true);
		if (gate_license_edit) {
			gate_license_edit->grab_focus();
		}
		return;
	}
	List<String> args;
	args.push_back(bridge);
	args.push_back("--cloud-url");
	args.push_back("https://bolu.grrn.ng");
	args.push_back("--license-key");
	args.push_back(lic);
	args.push_back("activate-license");
	String out;
	int code = 0;
	OS::get_singleton()->execute("python3", args, &out, &code, true);
	Variant parsed = JSON::parse_string(out.strip_edges());
	if (parsed.get_type() == Variant::DICTIONARY) {
		Dictionary d = parsed;
		if (d.get("ok", false)) {
			bolu_license_key = lic;
			if (EditorSettings::get_singleton()) {
				EditorSettings::get_singleton()->set_setting("bolu/cinema/license_key", lic);
			}
			_unlock_bolu_home();
			return;
		}
		_show_gate_notice("License Activation Failed: " + String(d.get("error", "Invalid license key.")), true);
	} else {
		_show_gate_notice("Could not verify license right now. Check your internet connection.", true);
	}
}

void ProjectManager::_on_cine_refresh_wallet() {
	String bridge = _resolve_bolu_bridge();
	if (bridge.is_empty() || bolu_account_email.is_empty()) {
		return;
	}
	List<String> args;
	args.push_back(bridge);
	args.push_back("--cloud-url");
	args.push_back("https://bolu.grrn.ng");
	args.push_back("--account");
	args.push_back(bolu_account_email);
	args.push_back("wallet");
	String out;
	int code = 0;
	OS::get_singleton()->execute("python3", args, &out, &code, true);
	Variant parsed = JSON::parse_string(out.strip_edges());
	if (parsed.get_type() == Variant::DICTIONARY) {
		Dictionary d = parsed;
		if (d.get("ok", false)) {
			bolu_wallet_usd = double(d.get("balance_usd", 0.0));
			if (cine_wallet_label) {
				cine_wallet_label->set_text(vformat("Wallet: $%.2f", bolu_wallet_usd));
			}
		}
	}
}

void ProjectManager::_on_cine_duration_changed(double p_val) {
	if (!cine_cost_label) {
		return;
	}
	int secs = MAX(1, MIN(15, (int)Math::round(p_val)));
	cine_cost_label->set_text(vformat("Est. Video Cost: $%.2f (%ds x $0.90/s)", secs * 0.90, secs));
}

void ProjectManager::_on_cine_story_assist(const String &p_mode) {
	String bridge = _resolve_bolu_bridge();
	if (bridge.is_empty() || !cine_prompt_edit) {
		return;
	}
	String cur = cine_prompt_edit->get_text();
	String tmp = _ensure_bolu_media_dir("tmp").path_join("pm_story_in.txt");
	{
		Ref<FileAccess> fa = FileAccess::open(tmp, FileAccess::WRITE);
		if (fa.is_valid()) {
			fa->store_string(cur);
		}
	}
	List<String> args;
	args.push_back(bridge);
	args.push_back("--cloud-url");
	args.push_back("https://bolu.grrn.ng");
	args.push_back("assist");
	args.push_back("--mode");
	args.push_back(p_mode);
	args.push_back("--prompt");
	args.push_back(cur.strip_edges().left(600));
	args.push_back("--content-file");
	args.push_back(tmp);
	String out;
	int code = 0;
	OS::get_singleton()->execute("python3", args, &out, &code, true);
	Variant parsed = JSON::parse_string(out.strip_edges());
	if (code == 0 && parsed.get_type() == Variant::DICTIONARY) {
		Dictionary d = parsed;
		if (d.get("ok", false)) {
			String txt = String(d.get("text", "")).strip_edges();
			if (p_mode == "story_summarize") {
				_cine_log(String::utf8("[color=#6ee7b7]AI Story Summary (FREE):[/color]\n") + txt);
			} else if (!txt.is_empty()) {
				cine_prompt_edit->set_text(txt);
				_cine_log(String::utf8("[color=#6ee7b7]Story updated by Free Bólú AI.[/color]"));
			}
			return;
		}
	}
	_cine_log("[color=#ff6b6b]AI Story error:[/color] " + out.strip_edges().right(300));
}

void ProjectManager::_on_cine_gen_voice() {
	String bridge = _resolve_bolu_bridge();
	String txt = cine_prompt_edit ? cine_prompt_edit->get_text().strip_edges() : String();
	if (bridge.is_empty() || txt.is_empty()) {
		_cine_log("[color=#ff6b6b]Enter text in the prompt box first.[/color]");
		return;
	}
	String out_path = _ensure_bolu_media_dir("voices").path_join("sunny_" + itos(OS::get_singleton()->get_unix_time()) + ".wav");
	List<String> args;
	args.push_back(bridge);
	args.push_back("--cloud-url");
	args.push_back("https://bolu.grrn.ng");
	args.push_back("voice");
	args.push_back("--text");
	args.push_back(txt);
	args.push_back("--voice");
	String voice_id = "sunny_narrator";
	if (cine_voice_option && cine_voice_option->get_selected() >= 0) {
		Variant vmeta = cine_voice_option->get_selected_metadata();
		if (vmeta.get_type() == Variant::STRING && !String(vmeta).is_empty()) {
			voice_id = String(vmeta);
		}
	}
	args.push_back(voice_id);
	args.push_back("--out");
	args.push_back(out_path);
	String out;
	int code = 0;
	OS::get_singleton()->execute("python3", args, &out, &code, true);
	if (code == 0 && FileAccess::exists(out_path)) {
		cine_last_voice_path = out_path;
		_cine_log(String::utf8("[color=#6ee7b7]Free Sunny Voice saved:[/color] ") + out_path);
		_on_cine_refresh_media_list();
		OS::get_singleton()->shell_open("file://" + out_path);
	} else {
		_cine_log("[color=#ff6b6b]Voice error:[/color] " + out.strip_edges().right(300));
	}
}

void ProjectManager::_on_cine_gen_picture() {
	String bridge = _resolve_bolu_bridge();
	String txt = cine_prompt_edit ? cine_prompt_edit->get_text().strip_edges() : String();
	if (bridge.is_empty() || txt.is_empty()) {
		_cine_log("[color=#ff6b6b]Enter a picture prompt first.[/color]");
		return;
	}
	String out_path = _ensure_bolu_media_dir("pictures").path_join("bolu_pic_" + itos(OS::get_singleton()->get_unix_time()) + ".jpg");
	List<String> args;
	args.push_back(bridge);
	args.push_back("--cloud-url");
	args.push_back("https://bolu.grrn.ng");
	args.push_back("picture");
	args.push_back("--prompt");
	args.push_back(txt);
	args.push_back("--aspect");
	args.push_back(cine_aspect_option ? cine_aspect_option->get_item_text(cine_aspect_option->get_selected()) : "16:9");
	args.push_back("--out");
	args.push_back(out_path);
	String out;
	int code = 0;
	OS::get_singleton()->execute("python3", args, &out, &code, true);
	if (code == 0 && FileAccess::exists(out_path)) {
		_cine_log(String::utf8("[color=#6ee7b7]Free AI Picture saved:[/color] ") + out_path);
		if (cine_pic_preview && FileAccess::exists(out_path)) {
			Ref<Image> pic_img = Image::load_from_file(out_path);
			if (pic_img.is_valid() && !pic_img->is_empty()) {
				cine_pic_preview->set_texture(ImageTexture::create_from_image(pic_img));
			}
		}
		_on_cine_refresh_media_list();
		OS::get_singleton()->shell_open("file://" + out_path);
	} else {
		_cine_log("[color=#ff6b6b]Picture error:[/color] " + out.strip_edges().right(300));
	}
}

void ProjectManager::_on_cine_gen_video() {
	String bridge = _resolve_bolu_bridge();
	String txt = cine_prompt_edit ? cine_prompt_edit->get_text().strip_edges() : String();
	if (bridge.is_empty() || txt.is_empty()) {
		_cine_log("[color=#ff6b6b]Enter a video prompt first.[/color]");
		return;
	}
	int dur = cine_duration_spin ? MAX(1, MIN(15, (int)Math::round(cine_duration_spin->get_value()))) : 5;
	String out_path = _ensure_bolu_media_dir("videos").path_join("bolu_video_" + itos(OS::get_singleton()->get_unix_time()) + ".mp4");
	List<String> args;
	args.push_back(bridge);
	args.push_back("--cloud-url");
	args.push_back("https://bolu.grrn.ng");
	if (!bolu_license_key.is_empty()) {
		args.push_back("--license-key");
		args.push_back(bolu_license_key);
	}
	if (!bolu_account_email.is_empty()) {
		args.push_back("--account");
		args.push_back(bolu_account_email);
	}
	args.push_back("video");
	args.push_back("--prompt");
	args.push_back(txt);
	args.push_back("--duration");
	args.push_back(itos(dur));
	args.push_back("--aspect");
	args.push_back(cine_aspect_option ? cine_aspect_option->get_item_text(cine_aspect_option->get_selected()) : "16:9");
	args.push_back("--resolution");
	args.push_back(cine_res_option ? cine_res_option->get_item_text(cine_res_option->get_selected()) : "720P");
	args.push_back("--out");
	args.push_back(out_path);
	String out;
	int code = 0;
	OS::get_singleton()->execute("python3", args, &out, &code, true);
	if (code == 0 && FileAccess::exists(out_path)) {
		_on_cine_refresh_wallet();
		_cine_log(String::utf8("[color=#6ee7b7]Live AI Video saved:[/color] ") + out_path);
		_on_cine_refresh_media_list();
		OS::get_singleton()->shell_open("file://" + out_path);
		return;
	}
	Variant parsed = JSON::parse_string(out.strip_edges());
	if (parsed.get_type() == Variant::DICTIONARY) {
		Dictionary d = parsed;
		String emsg = String(d.get("error", ""));
		if (!emsg.is_empty()) {
			_cine_log("[color=#ff6b6b]" + emsg + "[/color]");
			return;
		}
	}
	_cine_log("[color=#ff6b6b]Video note:[/color] " + out.strip_edges().right(350));
}

// Object methods.

ProjectManager::ProjectManager() {
	singleton = this;

	// Turn off some servers we aren't going to be using in the Project Manager.
	NavigationServer3D::get_singleton()->set_active(false);
	PhysicsServer3D::get_singleton()->set_active(false);
	PhysicsServer2D::get_singleton()->set_active(false);

	// Initialize settings.
	{
		if (!EditorSettings::get_singleton()) {
			EditorSettings::create();
		}
		EditorSettings::get_singleton()->set_optimize_save(false); // Just write settings as they come.

		{
			bool agile_input_event_flushing = EDITOR_GET("input/buffering/agile_event_flushing");
			bool use_accumulated_input = EDITOR_GET("input/buffering/use_accumulated_input");

			Input::get_singleton()->set_agile_input_event_flushing(agile_input_event_flushing);
			Input::get_singleton()->set_use_accumulated_input(use_accumulated_input);
		}

		int display_scale = EDITOR_GET("interface/editor/appearance/display_scale");

		switch (display_scale) {
			case 0:
				// Try applying a suitable display scale automatically.
				EditorScale::set_scale(EditorSettings::get_auto_display_scale());
				break;
			case 1:
				EditorScale::set_scale(0.75);
				break;
			case 2:
				EditorScale::set_scale(1.0);
				break;
			case 3:
				EditorScale::set_scale(1.25);
				break;
			case 4:
				EditorScale::set_scale(1.5);
				break;
			case 5:
				EditorScale::set_scale(1.75);
				break;
			case 6:
				EditorScale::set_scale(2.0);
				break;
			default:
				EditorScale::set_scale(EDITOR_GET("interface/editor/appearance/custom_display_scale"));
				break;
		}
		FileDialog::set_get_icon_callback(callable_mp_static(ProjectManager::_file_dialog_get_icon));
		FileDialog::set_get_thumbnail_callback(callable_mp_static(ProjectManager::_file_dialog_get_thumbnail));

		FileDialog::set_default_show_hidden_files(EDITOR_GET("filesystem/file_dialog/show_hidden_files"));
		FileDialog::set_default_display_mode((FileDialog::DisplayMode)EDITOR_GET("filesystem/file_dialog/display_mode").operator int());

		int swap_cancel_ok = EDITOR_GET("interface/editor/appearance/accept_dialog_cancel_ok_buttons");
		if (swap_cancel_ok != 0) { // 0 is auto, set in register_scene based on DisplayServer.
			// Swap on means OK first.
			AcceptDialog::set_swap_cancel_ok(swap_cancel_ok == 2);
		}

		OS::get_singleton()->set_low_processor_usage_mode(true);
	}

#if defined(MODULE_GDSCRIPT_ENABLED) || defined(MODULE_MONO_ENABLED)
	EditorHelpHighlighter::create_singleton();
#endif

	SceneTree::get_singleton()->get_root()->connect("files_dropped", callable_mp(this, &ProjectManager::_files_dropped));

	// Initialize UI.
	{
		int pm_root_dir = EDITOR_GET("interface/editor/localization/ui_layout_direction");
		Control::set_root_layout_direction(pm_root_dir);
		Window::set_root_layout_direction(pm_root_dir);

		EditorThemeManager::initialize();
		theme = EditorThemeManager::generate_theme();
		DisplayServer::set_early_window_clear_color_override(true, theme->get_color(SNAME("background"), EditorStringName(Editor)));

		set_anchors_and_offsets_preset(Control::PRESET_FULL_RECT);

		_build_icon_type_cache(theme);
	}

	// Project manager layout.

	background_panel = memnew(Panel);
	add_child(background_panel);
	background_panel->set_anchors_and_offsets_preset(Control::PRESET_FULL_RECT);

	root_container = memnew(MarginContainer);
	add_child(root_container);
	root_container->set_anchors_and_offsets_preset(Control::PRESET_FULL_RECT);

	main_vbox = memnew(VBoxContainer);
	root_container->add_child(main_vbox);

	// Title bar.
	bool can_expand = bool(EDITOR_GET("interface/editor/appearance/expand_to_title")) && DisplayServer::get_singleton()->has_feature(DisplayServerEnums::FEATURE_EXTEND_TO_TITLE);

	{
		title_bar = memnew(EditorTitleBar);
		main_vbox->add_child(title_bar);

		if (can_expand) {
			// Add spacer to avoid other controls under window minimize/maximize/close buttons (left side).
			left_menu_spacer = memnew(Control);
			left_menu_spacer->set_mouse_filter(Control::MOUSE_FILTER_PASS);
			title_bar->add_child(left_menu_spacer);
		}

		HBoxContainer *left_hbox = memnew(HBoxContainer);
		left_hbox->set_alignment(BoxContainer::ALIGNMENT_BEGIN);
		left_hbox->set_h_size_flags(Control::SIZE_EXPAND_FILL);
		left_hbox->set_stretch_ratio(1.0);
		title_bar->add_child(left_hbox);

		title_bar_logo = memnew(Button);
		title_bar_logo->set_flat(true);
		title_bar_logo->set_tooltip_text(TTR("About Bolu"));
		left_hbox->add_child(title_bar_logo);
		title_bar_logo->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_show_about));

		bool global_menu = !bool(EDITOR_GET("interface/editor/appearance/use_embedded_menu")) && NativeMenu::get_singleton()->has_feature(NativeMenu::FEATURE_GLOBAL_MENU);
		if (global_menu) {
			MenuBar *main_menu_bar = memnew(MenuBar);
			main_menu_bar->set_start_index(0); // Main menu, add to the start of global menu.
			main_menu_bar->set_prefer_global_menu(true);
			left_hbox->add_child(main_menu_bar);

			if (NativeMenu::get_singleton()->has_system_menu(NativeMenu::WINDOW_MENU_ID)) {
				PopupMenu *window_menu = memnew(PopupMenu);
				window_menu->set_system_menu(NativeMenu::WINDOW_MENU_ID);
				window_menu->set_name(TTRC("Window"));
				main_menu_bar->add_child(window_menu);
			}
			if (NativeMenu::get_singleton()->has_system_menu(NativeMenu::HELP_MENU_ID)) {
				PopupMenu *help_menu = memnew(PopupMenu);
				help_menu->set_system_menu(NativeMenu::HELP_MENU_ID);
				help_menu->set_name(TTRC("Help"));
				main_menu_bar->add_child(help_menu);
			}
		}
		if (can_expand) {
			// Spacer to center main toggles.
			left_spacer = memnew(Control);
			left_spacer->set_mouse_filter(Control::MOUSE_FILTER_PASS);
			title_bar->add_child(left_spacer);
		}

		main_view_toggles = memnew(HBoxContainer);
		main_view_toggles->set_alignment(BoxContainer::ALIGNMENT_CENTER);
		main_view_toggles->set_h_size_flags(Control::SIZE_EXPAND_FILL);
		main_view_toggles->set_stretch_ratio(2.0);
		title_bar->add_child(main_view_toggles);
		title_bar->set_center_control(main_view_toggles);

		if (can_expand) {
			// Spacer to center main toggles.
			right_spacer = memnew(Control);
			right_spacer->set_mouse_filter(Control::MOUSE_FILTER_PASS);
			title_bar->add_child(right_spacer);
		}

		main_view_toggles_group.instantiate();

		HBoxContainer *right_hbox = memnew(HBoxContainer);
		right_hbox->set_alignment(BoxContainer::ALIGNMENT_END);
		right_hbox->set_h_size_flags(Control::SIZE_EXPAND_FILL);
		right_hbox->set_stretch_ratio(1.0);
		title_bar->add_child(right_hbox);

		quick_settings_button = memnew(Button);
		quick_settings_button->set_flat(true);
		quick_settings_button->set_text(TTRC("Settings"));
		right_hbox->add_child(quick_settings_button);
		quick_settings_button->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_show_quick_settings));

		sign_out_button = memnew(Button);
		sign_out_button->set_flat(true);
		sign_out_button->set_text("Sign Out");
		sign_out_button->add_theme_color_override("font_color", Color(0.95, 0.55, 0.45));
		right_hbox->add_child(sign_out_button);
		sign_out_button->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_on_bolu_sign_out));

		if (can_expand) {
			// Add spacer to avoid other controls under the window minimize/maximize/close buttons (right side).
			right_menu_spacer = memnew(Control);
			right_menu_spacer->set_mouse_filter(Control::MOUSE_FILTER_PASS);
			title_bar->add_child(right_menu_spacer);
		}
	}

	main_view_container = memnew(PanelContainer);
	main_view_container->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	main_vbox->add_child(main_view_container);

	// Project list view.
	{
		local_projects_vb = memnew(VBoxContainer);
		local_projects_vb->set_name("LocalProjectsTab");
		_add_main_view(MAIN_VIEW_PROJECTS, TTRC("Projects"), Ref<Texture2D>(), local_projects_vb);

		// Project list's top bar.
		{
			HBoxContainer *hb = memnew(HBoxContainer);
			hb->set_h_size_flags(Control::SIZE_EXPAND_FILL);
			local_projects_vb->add_child(hb);

			create_btn = memnew(Button);
			create_btn->set_text(TTRC("Create"));
			create_btn->set_shortcut(ED_SHORTCUT("project_manager/new_project", TTRC("New Project"), KeyModifierMask::CMD_OR_CTRL | Key::N));
			create_btn->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_new_project));
			hb->add_child(create_btn);

			import_btn = memnew(Button);
			import_btn->set_text(TTRC("Import"));
			import_btn->set_shortcut(ED_SHORTCUT("project_manager/import_project", TTRC("Import Project"), KeyModifierMask::CMD_OR_CTRL | Key::I));
			import_btn->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_import_project));
			hb->add_child(import_btn);

			scan_btn = memnew(Button);
			scan_btn->set_text(TTRC("Scan"));
			scan_btn->set_shortcut(ED_SHORTCUT("project_manager/scan_projects", TTRC("Scan Projects"), KeyModifierMask::CMD_OR_CTRL | Key::S));
			scan_btn->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_scan_projects));
			hb->add_child(scan_btn);

			loading_label = memnew(Label(TTRC("Loading, please wait...")));
			loading_label->set_accessibility_live(AccessibilityServerEnums::AccessibilityLiveMode::LIVE_ASSERTIVE);
			loading_label->set_h_size_flags(Control::SIZE_EXPAND_FILL);
			loading_label->hide();
			hb->add_child(loading_label);

			search_box = memnew(LineEdit);
			search_box->set_placeholder(TTRC("Filter Projects"));
			search_box->set_accessibility_name(TTRC("Filter Projects"));
			search_box->set_tooltip_text(TTRC("This field filters projects by name and last path component.\nTo filter projects by name and full path, the query must contain at least one `/` character."));
			search_box->set_clear_button_enabled(true);
			search_box->connect(SceneStringName(text_changed), callable_mp(this, &ProjectManager::_on_search_term_changed));
			search_box->connect(SceneStringName(text_submitted), callable_mp(this, &ProjectManager::_on_search_term_submitted));
			search_box->set_h_size_flags(Control::SIZE_EXPAND_FILL);
			hb->add_child(search_box);

			sort_label = memnew(Label);
			sort_label->set_text(TTRC("Sort:"));
			hb->add_child(sort_label);

			filter_option = memnew(OptionButton);
			filter_option->set_clip_text(true);
			filter_option->set_fit_to_longest_item(false);
			filter_option->set_h_size_flags(Control::SIZE_EXPAND_FILL);
			filter_option->set_stretch_ratio(0.3);
			filter_option->set_accessibility_name(TTRC("Sort:"));
			filter_option->connect(SceneStringName(item_selected), callable_mp(this, &ProjectManager::_on_order_option_changed));
			hb->add_child(filter_option);

			filter_option->add_item(TTRC("Last Edited"));
			filter_option->add_item(TTRC("Name"));
			filter_option->add_item(TTRC("Path"));
			filter_option->add_item(TTRC("Tags"));
		}

		// Project list and its sidebar.
		{
			HBoxContainer *project_list_hbox = memnew(HBoxContainer);
			local_projects_vb->add_child(project_list_hbox);
			project_list_hbox->set_v_size_flags(Control::SIZE_EXPAND_FILL);

			project_list_panel = memnew(PanelContainer);
			project_list_panel->set_h_size_flags(Control::SIZE_EXPAND_FILL);
			project_list_hbox->add_child(project_list_panel);

			project_list = memnew(ProjectList);
			project_list->set_horizontal_scroll_mode(ScrollContainer::SCROLL_MODE_DISABLED);
			project_list_panel->add_child(project_list);
			project_list->connect(ProjectList::SIGNAL_LIST_CHANGED, callable_mp(this, &ProjectManager::_update_project_buttons));
			project_list->connect(ProjectList::SIGNAL_LIST_CHANGED, callable_mp(this, &ProjectManager::_update_list_placeholder));
			project_list->connect(ProjectList::SIGNAL_SELECTION_CHANGED, callable_mp(this, &ProjectManager::_update_project_buttons));
			project_list->connect(ProjectList::SIGNAL_PROJECT_ASK_OPEN, callable_mp(this, &ProjectManager::_open_selected_projects_check_recovery_mode));
			project_list->connect(ProjectList::SIGNAL_MENU_OPTION_SELECTED, callable_mp(this, &ProjectManager::_project_list_menu_option));

			// Empty project list placeholder.
			{
				empty_list_placeholder = memnew(VBoxContainer);
				empty_list_placeholder->set_v_size_flags(Control::SIZE_SHRINK_CENTER);
				empty_list_placeholder->add_theme_constant_override("separation", 16 * EDSCALE);
				empty_list_placeholder->hide();
				project_list_panel->add_child(empty_list_placeholder);

				empty_list_message = memnew(RichTextLabel);
				empty_list_message->set_auto_translate_mode(AUTO_TRANSLATE_MODE_DISABLED);
				empty_list_message->set_use_bbcode(true);
				empty_list_message->set_fit_content(true);
				empty_list_message->set_h_size_flags(SIZE_EXPAND_FILL);
				empty_list_message->add_theme_style_override(CoreStringName(normal), memnew(StyleBoxEmpty));

				empty_list_placeholder->add_child(empty_list_message);

				FlowContainer *empty_list_actions = memnew(FlowContainer);
				empty_list_actions->set_alignment(FlowContainer::ALIGNMENT_CENTER);
				empty_list_placeholder->add_child(empty_list_actions);

				empty_list_create_project = memnew(Button);
				empty_list_create_project->set_text(TTRC("Create New Project"));
				empty_list_create_project->set_theme_type_variation("PanelBackgroundButton");
				empty_list_actions->add_child(empty_list_create_project);
				empty_list_create_project->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_new_project));

				empty_list_import_project = memnew(Button);
				empty_list_import_project->set_text(TTRC("Import Existing Project"));
				empty_list_import_project->set_theme_type_variation("PanelBackgroundButton");
				empty_list_actions->add_child(empty_list_import_project);
				empty_list_import_project->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_import_project));

				empty_list_open_assetlib = memnew(Button);
				empty_list_open_assetlib->set_text(TTRC("Open Asset Store"));
				empty_list_open_assetlib->set_theme_type_variation("PanelBackgroundButton");
				empty_list_actions->add_child(empty_list_open_assetlib);
				empty_list_open_assetlib->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_open_asset_library_confirmed));

				empty_list_online_warning = memnew(Label);
				empty_list_online_warning->set_focus_mode(FOCUS_ACCESSIBILITY);
				empty_list_online_warning->set_horizontal_alignment(HorizontalAlignment::HORIZONTAL_ALIGNMENT_CENTER);
				empty_list_online_warning->set_custom_minimum_size(Size2(220, 0) * EDSCALE);
				empty_list_online_warning->set_autowrap_mode(TextServer::AUTOWRAP_WORD);
				empty_list_online_warning->set_h_size_flags(Control::SIZE_EXPAND_FILL);
				empty_list_online_warning->set_text(TTRC("Note: The Asset Store requires an online connection and involves sending data over the internet."));
				empty_list_placeholder->add_child(empty_list_online_warning);
			}

			// The side bar with the edit, run, rename, etc. buttons.
			VBoxContainer *project_list_sidebar = memnew(VBoxContainer);
			project_list_sidebar->set_custom_minimum_size(Size2(120, 120));
			project_list_hbox->add_child(project_list_sidebar);

			project_list_sidebar->add_child(memnew(HSeparator));

			ScrollContainer *sidebar_scroll_containter = memnew(ScrollContainer);
			sidebar_scroll_containter->set_horizontal_scroll_mode(ScrollContainer::SCROLL_MODE_DISABLED);
			sidebar_scroll_containter->set_v_size_flags(Control::SIZE_EXPAND_FILL);
			project_list_sidebar->add_child(sidebar_scroll_containter);
			VBoxContainer *sidebar_buttons_containter = memnew(VBoxContainer);
			sidebar_scroll_containter->add_child(sidebar_buttons_containter);

			open_btn_container = memnew(HBoxContainer);
			open_btn_container->set_anchors_preset(Control::PRESET_FULL_RECT);
			sidebar_buttons_containter->add_child(open_btn_container);

			open_btn = memnew(Button);
			open_btn->set_text(TTRC("Edit"));
			open_btn->set_shortcut(ED_SHORTCUT("project_manager/edit_project", TTRC("Edit Project"), KeyModifierMask::CMD_OR_CTRL | Key::E));
			open_btn->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_open_selected_projects_check_recovery_mode));
			open_btn->set_h_size_flags(Control::SIZE_EXPAND_FILL);
			open_btn_container->add_child(open_btn);

			open_btn_container->add_child(memnew(VSeparator));

			open_options_btn = memnew(Button);
			open_options_btn->set_accessibility_name(TTRC("Options"));
			open_options_btn->set_icon_alignment(HorizontalAlignment::HORIZONTAL_ALIGNMENT_CENTER);
			open_options_btn->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_open_options_popup));
			open_btn_container->add_child(open_options_btn);

			open_options_popup = memnew(PopupMenu);
			open_options_popup->add_item(TTRC("Edit in verbose mode"));
			open_options_popup->add_item(TTRC("Edit in recovery mode"));
			open_options_popup->connect(SceneStringName(id_pressed), callable_mp(this, &ProjectManager::_on_open_options_selected));
			open_options_btn->add_child(open_options_popup);

			open_btn_container->set_custom_minimum_size(Size2(120, open_btn->get_combined_minimum_size().y));

			run_btn = memnew(Button);
			run_btn->set_text(TTRC("Run"));
			run_btn->set_shortcut(ED_SHORTCUT("project_manager/run_project", TTRC("Run Project"), KeyModifierMask::CMD_OR_CTRL | Key::R));
			run_btn->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_run_project));
			sidebar_buttons_containter->add_child(run_btn);

			rename_btn = memnew(Button);
			rename_btn->set_text(TTRC("Rename"));
			// The F2 shortcut isn't overridden with Enter on macOS as Enter is already used to edit a project.
			rename_btn->set_shortcut(ED_SHORTCUT("project_manager/rename_project", TTRC("Rename Project"), Key::F2));
			rename_btn->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_rename_project));
			sidebar_buttons_containter->add_child(rename_btn);

			duplicate_btn = memnew(Button);
			duplicate_btn->set_text(TTRC("Duplicate"));
			duplicate_btn->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_duplicate_project));
			sidebar_buttons_containter->add_child(duplicate_btn);

			manage_tags_btn = memnew(Button);
			manage_tags_btn->set_text(TTRC("Manage Tags"));
			manage_tags_btn->set_shortcut(ED_SHORTCUT("project_manager/project_tags", TTRC("Manage Tags"), KeyModifierMask::CMD_OR_CTRL | Key::T));
			sidebar_buttons_containter->add_child(manage_tags_btn);

			erase_btn = memnew(Button);
			erase_btn->set_text(TTRC("Remove"));
			erase_btn->set_shortcut(ED_SHORTCUT("project_manager/remove_project", TTRC("Remove Project"), Key::KEY_DELETE));
			erase_btn->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_erase_project));
			sidebar_buttons_containter->add_child(erase_btn);

			erase_missing_btn = memnew(Button);
			erase_missing_btn->set_text(TTRC("Remove Missing"));
			erase_missing_btn->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_erase_missing_projects));
			sidebar_buttons_containter->add_child(erase_missing_btn);

			donate_btn = nullptr;
		}
	}

	// Native Bolu Cinematic Studio Homepage (right between Projects and Asset Store — zero website!)
	_build_bolu_cinematic_home();

	// Asset store view.
	if (AssetLibraryEditorPlugin::is_available()) {
		asset_library = memnew(EditorAssetLibrary(true));
		asset_library->set_name("AssetLibraryTab");
		_add_main_view(MAIN_VIEW_ASSETLIB, TTRC("Asset Store"), Ref<Texture2D>(), asset_library);
		asset_library->connect("install_asset", callable_mp(this, &ProjectManager::_install_project));
	} else {
		VBoxContainer *asset_library_filler = memnew(VBoxContainer);
		asset_library_filler->set_name("AssetLibraryTab");
		Button *asset_library_toggle = _add_main_view(MAIN_VIEW_ASSETLIB, TTRC("Asset Store"), Ref<Texture2D>(), asset_library_filler);
		asset_library_toggle->set_disabled(true);
		asset_library_toggle->set_tooltip_text(TTRC("Asset Store not available (due to using Web editor, or because SSL support disabled)."));
	}

	// Build First-Launch 1-Year License Activation Gate (locks both Projects & Bolu Cinematic Studio until activated)
	_build_license_gate_panel();
	if (_check_saved_license_on_startup()) {
		_unlock_bolu_home();
	} else {
		main_vbox->hide();
		if (license_gate_panel) {
			license_gate_panel->show();
		}
	}

	// Footer bar.
	{
		HBoxContainer *footer_bar = memnew(HBoxContainer);
		footer_bar->set_alignment(BoxContainer::ALIGNMENT_END);
		footer_bar->add_theme_constant_override("separation", 20 * EDSCALE);
		main_vbox->add_child(footer_bar);

#ifdef ENGINE_UPDATE_CHECK_ENABLED
		EngineUpdateLabel *update_label = memnew(EngineUpdateLabel);
		footer_bar->add_child(update_label);
		update_label->connect("offline_clicked", callable_mp(this, &ProjectManager::_show_quick_settings));
#endif

		EditorVersionButton *version_btn = memnew(EditorVersionButton(EditorVersionButton::FORMAT_WITH_BUILD));
		// Fade the version label to be less prominent, but still readable.
		version_btn->set_self_modulate(Color(1, 1, 1, 0.6));
		footer_bar->add_child(version_btn);
	}

	// Dialogs.
	{
		quick_settings_dialog = memnew(QuickSettingsDialog);
		add_child(quick_settings_dialog);
		quick_settings_dialog->connect("restart_required", callable_mp(this, &ProjectManager::_restart_confirmed));

		scan_dir = memnew(EditorFileDialog);
		scan_dir->set_access(EditorFileDialog::ACCESS_FILESYSTEM);
		scan_dir->set_file_mode(EditorFileDialog::FILE_MODE_OPEN_DIR);
		scan_dir->set_title(TTRC("Select a Folder to Scan")); // Must be after mode or it's overridden.
		scan_dir->set_current_dir(EDITOR_GET("filesystem/directories/default_project_path"));
		add_child(scan_dir);
		scan_dir->connect("dir_selected", callable_mp(project_list, &ProjectList::find_projects));

		erase_missing_ask = memnew(ConfirmationDialog);
		erase_missing_ask->set_ok_button_text(TTRC("Remove All"));
		erase_missing_ask->get_ok_button()->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_erase_missing_projects_confirm));
		add_child(erase_missing_ask);

		erase_ask = memnew(ConfirmationDialog);
		erase_ask->set_ok_button_text(TTRC("Remove"));
		erase_ask->get_ok_button()->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_erase_project_confirm));
		add_child(erase_ask);

		VBoxContainer *erase_ask_vb = memnew(VBoxContainer);
		erase_ask->add_child(erase_ask_vb);

		erase_ask_label = memnew(Label);
		erase_ask_label->set_focus_mode(FOCUS_ACCESSIBILITY);
		erase_ask_vb->add_child(erase_ask_label);

		// Comment out for now until we have a better warning system to
		// ensure users delete their project only.
		//delete_project_contents = memnew(CheckBox);
		//delete_project_contents->set_text(TTRC("Also delete project contents (no undo!)"));
		//erase_ask_vb->add_child(delete_project_contents);

		multi_open_ask = memnew(ConfirmationDialog);
		multi_open_ask->set_ok_button_text(TTRC("Edit"));
		multi_open_ask->get_ok_button()->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_open_selected_projects));
		add_child(multi_open_ask);

		multi_run_ask = memnew(ConfirmationDialog);
		multi_run_ask->set_ok_button_text(TTRC("Run"));
		multi_run_ask->get_ok_button()->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_run_project_confirm));
		add_child(multi_run_ask);

		open_recovery_mode_ask = memnew(ConfirmationDialog);
		open_recovery_mode_ask->set_min_size(Size2(550, 70) * EDSCALE);
		open_recovery_mode_ask->set_autowrap(true);
		open_recovery_mode_ask->add_button(TTRC("Edit normally"))->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_on_recovery_mode_popup_open_normal));
		open_recovery_mode_ask->set_ok_button_text(TTRC("Edit in Recovery Mode"));
		open_recovery_mode_ask->get_ok_button()->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_on_recovery_mode_popup_open_recovery));
		add_child(open_recovery_mode_ask);

		ask_update_settings = memnew(ConfirmationDialog);
		add_child(ask_update_settings);
		ask_update_vb = memnew(VBoxContainer);
		ask_update_settings->add_child(ask_update_vb);
		ask_update_label = memnew(Label);
		ask_update_label->set_focus_mode(FOCUS_ACCESSIBILITY);
		ask_update_label->set_custom_minimum_size(Size2(300 * EDSCALE, 1));
		ask_update_label->set_autowrap_mode(TextServer::AUTOWRAP_WORD);
		ask_update_label->set_v_size_flags(SIZE_EXPAND_FILL);
		ask_update_vb->add_child(ask_update_label);
		ask_update_backup = memnew(CheckBox);
		ask_update_backup->set_text(TTRC("Backup project first"));
		ask_update_backup->set_h_size_flags(SIZE_SHRINK_CENTER);
		ask_update_vb->add_child(ask_update_backup);
		ask_update_settings->get_ok_button()->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_open_selected_projects_with_migration));
		int ed_swap_cancel_ok = EDITOR_GET("interface/editor/appearance/accept_dialog_cancel_ok_buttons");
		if (ed_swap_cancel_ok == 0) {
			ed_swap_cancel_ok = DisplayServer::get_singleton()->get_swap_cancel_ok() ? 2 : 1;
		}
		full_convert_button = ask_update_settings->add_button(TTRC("Convert Full Project"), ed_swap_cancel_ok != 2);
		full_convert_button->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_full_convert_button_pressed));
		migration_guide_button = ask_update_settings->add_button(TTRC("See Migration Guide"), ed_swap_cancel_ok != 2);
		migration_guide_button->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_migration_guide_button_pressed));

		ask_full_convert_dialog = memnew(ConfirmationDialog);
		ask_full_convert_dialog->set_autowrap(true);
		ask_full_convert_dialog->set_text(TTRC("This option will perform full project conversion, updating scenes, resources and scripts from Godot 3 to work in Godot 4.\n\nNote that this is a best-effort conversion, i.e. it makes upgrading the project easier, but it will not open out-of-the-box and will still require manual adjustments.\n\nIMPORTANT: Make sure to backup your project before converting, as this operation makes it impossible to open it in older versions of Godot."));
		ask_full_convert_dialog->connect(SceneStringName(confirmed), callable_mp(this, &ProjectManager::_perform_full_project_conversion));
		add_child(ask_full_convert_dialog);

		project_dialog = memnew(ProjectDialog);
		project_dialog->connect("projects_updated", callable_mp(this, &ProjectManager::_on_projects_updated));
		project_dialog->connect("project_created", callable_mp(this, &ProjectManager::_on_project_created));
		project_dialog->connect("project_duplicated", callable_mp(this, &ProjectManager::_on_project_duplicated));
		add_child(project_dialog);

		error_dialog = memnew(AcceptDialog);
		error_dialog->set_title(TTRC("Error"));
		add_child(error_dialog);

		about_dialog = memnew(EditorAbout);
		add_child(about_dialog);
	}

	// Tag management.
	{
		tag_manage_dialog = memnew(ConfirmationDialog);
		add_child(tag_manage_dialog);
		tag_manage_dialog->set_title(TTRC("Manage Project Tags"));
		tag_manage_dialog->get_ok_button()->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_apply_project_tags));
		manage_tags_btn->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_manage_project_tags));

		VBoxContainer *tag_vb = memnew(VBoxContainer);
		tag_manage_dialog->add_child(tag_vb);

		Label *label = memnew(Label(TTRC("Project Tags")));
		tag_vb->add_child(label);
		label->set_theme_type_variation("HeaderMedium");
		label->set_horizontal_alignment(HORIZONTAL_ALIGNMENT_CENTER);

		label = memnew(Label(TTRC("Click tag to remove it from the project.")));
		tag_vb->add_child(label);
		label->set_horizontal_alignment(HORIZONTAL_ALIGNMENT_CENTER);

		project_tags = memnew(HFlowContainer);
		tag_vb->add_child(project_tags);
		project_tags->set_custom_minimum_size(Vector2(0, 100) * EDSCALE);

		tag_vb->add_child(memnew(HSeparator));

		label = memnew(Label(TTRC("All Tags")));
		tag_vb->add_child(label);
		label->set_theme_type_variation("HeaderMedium");
		label->set_horizontal_alignment(HORIZONTAL_ALIGNMENT_CENTER);

		label = memnew(Label(TTRC("Click tag to add it to the project.")));
		tag_vb->add_child(label);
		label->set_horizontal_alignment(HORIZONTAL_ALIGNMENT_CENTER);

		all_tags = memnew(HFlowContainer);
		tag_vb->add_child(all_tags);
		all_tags->set_custom_minimum_size(Vector2(0, 100) * EDSCALE);

		tag_edit_error = memnew(Label);
		tag_vb->add_child(tag_edit_error);
		tag_edit_error->set_autowrap_mode(TextServer::AUTOWRAP_WORD);

		create_tag_dialog = memnew(ConfirmationDialog);
		tag_manage_dialog->add_child(create_tag_dialog);
		create_tag_dialog->set_title(TTRC("Create New Tag"));
		create_tag_dialog->get_ok_button()->connect(SceneStringName(pressed), callable_mp(this, &ProjectManager::_create_new_tag));

		tag_vb = memnew(VBoxContainer);
		create_tag_dialog->add_child(tag_vb);

		Label *info = memnew(Label(TTRC("Tags are capitalized automatically when displayed.")));
		tag_vb->add_child(info);

		new_tag_name = memnew(LineEdit);
		tag_vb->add_child(new_tag_name);
		new_tag_name->set_accessibility_name(TTRC("New Tag Name"));
		new_tag_name->set_placeholder(TTRC("example_tag (will display as Example Tag)"));
		new_tag_name->connect(SceneStringName(text_changed), callable_mp(this, &ProjectManager::_set_new_tag_name));
		new_tag_name->connect(SceneStringName(text_submitted), callable_mp(this, &ProjectManager::_create_new_tag).unbind(1));
		create_tag_dialog->connect("about_to_popup", callable_mp(new_tag_name, &LineEdit::clear));
		create_tag_dialog->connect("about_to_popup", callable_mp((Control *)new_tag_name, &Control::grab_focus).bind(false), CONNECT_DEFERRED);

		tag_error = memnew(Label);
		tag_error->set_focus_mode(FOCUS_ACCESSIBILITY);
		tag_vb->add_child(tag_error);

		create_tag_btn = memnew(Button);
		create_tag_btn->set_accessibility_name(TTRC("Create Tag"));
		all_tags->add_child(create_tag_btn);
		create_tag_btn->connect(SceneStringName(pressed), callable_mp((Window *)create_tag_dialog, &Window::popup_centered).bind(Vector2i(500, 0) * EDSCALE));

		_set_new_tag_name("");
	}

	// Initialize project list.
	{
		project_list->load_project_list();

		Ref<DirAccess> dir_access = DirAccess::create(DirAccess::AccessType::ACCESS_FILESYSTEM);

		String default_project_path = EDITOR_GET("filesystem/directories/default_project_path");
		if (!default_project_path.is_empty() && !dir_access->dir_exists(default_project_path)) {
			Error error = dir_access->make_dir_recursive(default_project_path);
			if (error != OK) {
				ERR_PRINT("Could not create default project directory at: " + default_project_path);
			}
		}

		String autoscan_path = EDITOR_GET("filesystem/directories/autoscan_project_path");
		if (!autoscan_path.is_empty()) {
			if (dir_access->dir_exists(autoscan_path)) {
				project_list->find_projects(autoscan_path);
			} else {
				Error error = dir_access->make_dir_recursive(autoscan_path);
				if (error != OK) {
					ERR_PRINT("Could not create project autoscan directory at: " + autoscan_path);
				}
			}
		}
		project_list->update_project_list();
		initialized = true;
	}

	// Extend menu bar to window title.
	if (can_expand) {
		DisplayServer::get_singleton()->process_events();
		DisplayServer::get_singleton()->window_set_flag(DisplayServerEnums::WINDOW_FLAG_EXTEND_TO_TITLE, true, DisplayServerEnums::MAIN_WINDOW_ID);
		title_bar->set_can_move_window(true);
		title_bar->connect(SceneStringName(item_rect_changed), callable_mp(this, &ProjectManager::_titlebar_resized));
	}

	_update_size_limits();
}

ProjectManager::~ProjectManager() {
	singleton = nullptr;
	EditorInspector::cleanup_plugins();

#if defined(MODULE_GDSCRIPT_ENABLED) || defined(MODULE_MONO_ENABLED)
	EditorHelpHighlighter::free_singleton();
#endif

	if (EditorSettings::get_singleton()) {
		EditorSettings::destroy();
	}

	EditorThemeManager::finalize();
}
