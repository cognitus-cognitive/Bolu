#ifndef BOLU_CINEMA_EDITOR_PLUGIN_H
#define BOLU_CINEMA_EDITOR_PLUGIN_H

#ifdef TOOLS_ENABLED

#include "editor/plugins/editor_plugin.h"
#include "scene/resources/audio_stream_wav.h"
#include "servers/audio/effects/audio_effect_record.h"

class AudioStreamPlayer;
class Button;
class CheckBox;
class EditorFileDialog;
class HSlider;
class HSplitContainer;
class ItemList;
class Label;
class LineEdit;
class OptionButton;
class RichTextLabel;
class SpinBox;
class TabContainer;
class TextEdit;
class TextureRect;
class Timer;
class Tree;
class VBoxContainer;
class VSplitContainer;

class BoluCinemaEditorPlugin : public EditorPlugin {
	GDCLASS(BoluCinemaEditorPlugin, EditorPlugin);

public:
	struct StoryShot {
		int index = 0;
		String heading;
		String framing;
		double duration = 4.0;
		String character;
		String dialogue;
		String action;
	};

	struct TimelineClip {
		String name;
		String track; // "V1 Video", "V2 Title", "A1 Voiceover", "A2 Music/SFX"
		String file_path;
		String overlay_text;
		double trim_in = 0.0;
		double trim_out = 0.0; // 0 = full length
		double volume_db = 0.0;
		String transition = "Cut"; // "Cut", "Fade In/Out"
	};

	struct MixerStrip {
		String bus_name;
		HSlider *vol_slider = nullptr;
		Label *db_label = nullptr;
		Button *mute_btn = nullptr;
		Button *solo_btn = nullptr;
	};

private:
	VBoxContainer *cinema_root = nullptr;
	Label *header_status_label = nullptr;
	VSplitContainer *main_vsplit = nullptr;
	HSplitContainer *story_hsplit = nullptr;
	VSplitContainer *edit_vsplit = nullptr;
	HSplitContainer *edit_hsplit = nullptr;
	VSplitContainer *sound_vsplit = nullptr;
	VBoxContainer *bottom_drawer = nullptr;
	TabContainer *studio_tabs = nullptr;
	RichTextLabel *cinema_log = nullptr;

	// --- Tab 1: Story & Storyboard (Trelby-inspired) ---
	TextEdit *script_edit = nullptr;
	LineEdit *story_ai_prompt_edit = nullptr;
	Tree *storyboard_tree = nullptr;
	Vector<StoryShot> parsed_shots;

	// --- Tab 2: Video Recording & Timeline Editor (Kdenlive / Resolve Edit) ---
	OptionButton *rec_res_option = nullptr;
	OptionButton *rec_fps_option = nullptr;
	SpinBox *rec_duration_spin = nullptr;
	LineEdit *rec_name_edit = nullptr;
	CheckBox *rec_overlay_vo_check = nullptr;

	Tree *timeline_tree = nullptr;
	Vector<TimelineClip> timeline_clips;
	SpinBox *clip_trim_in_spin = nullptr;
	SpinBox *clip_trim_out_spin = nullptr;
	SpinBox *clip_vol_spin = nullptr;
	LineEdit *clip_text_edit = nullptr;
	OptionButton *clip_trans_option = nullptr;
	EditorFileDialog *media_file_dialog = nullptr;
	String pending_add_track;

	// --- In-Editor Cinema Video Preview Monitor ---
	TextureRect *preview_rect = nullptr;
	Label *preview_info_label = nullptr;
	HSlider *preview_scrub_slider = nullptr;
	Button *preview_play_btn = nullptr;
	Timer *preview_timer = nullptr;
	AudioStreamPlayer *preview_audio_player = nullptr;
	Vector<String> preview_frame_paths;
	String preview_source_video;
	String preview_audio_wav;
	int preview_frame_idx = 0;
	bool preview_playing = false;

	// --- Tab 3: Color Grading (DaVinci Resolve Color-inspired) ---
	OptionButton *lut_preset_option = nullptr;
	HSlider *grade_brightness = nullptr;
	HSlider *grade_contrast = nullptr;
	HSlider *grade_saturation = nullptr;
	HSlider *grade_gamma = nullptr;
	HSlider *grade_warmth = nullptr;
	CheckBox *grade_vignette_check = nullptr;
	CheckBox *grade_letterbox_check = nullptr;
	Label *grade_summary_label = nullptr;

	// --- Tab 4: Sound Mixing & Voice Recording (Ardour / Fairlight-inspired) ---
	LineEdit *vo_take_name_edit = nullptr;
	Button *vo_record_btn = nullptr;
	Button *vo_stop_btn = nullptr;
	Label *vo_status_label = nullptr;
	ItemList *vo_takes_list = nullptr;
	AudioStreamPlayer *mic_capture_player = nullptr;
	AudioStreamPlayer *vo_preview_player = nullptr;
	Ref<AudioEffectRecord> mic_record_effect;
	String latest_vo_path;
	Vector<MixerStrip> mixer_strips;

	// --- Tab 5: AI Cinematic Studio, Native Account, License & Wallet ---
	TextEdit *ai_prompt_edit = nullptr;
	SpinBox *ai_duration_spin = nullptr;
	OptionButton *ai_aspect_option = nullptr;
	OptionButton *ai_resolution_option = nullptr;
	OptionButton *ai_voice_option = nullptr;
	LineEdit *ai_email_edit = nullptr;
	LineEdit *ai_username_edit = nullptr;
	LineEdit *ai_password_edit = nullptr;
	LineEdit *ai_reset_code_edit = nullptr;
	LineEdit *ai_new_password_edit = nullptr;
	LineEdit *ai_license_edit = nullptr;
	SpinBox *ai_wallet_fund_spin = nullptr;
	LineEdit *ai_order_id_edit = nullptr;
	Label *ai_cost_label = nullptr;
	Label *ai_wallet_label = nullptr;
	Label *ai_billing_status_label = nullptr;
	String active_account_email;
	double active_wallet_usd = 0.0;

	// --- Deliver / Export Bar (DaVinci Resolve Deliver-inspired) ---
	LineEdit *export_path_edit = nullptr;
	OptionButton *export_quality_option = nullptr;

	// Helpers
	void _log(const String &p_msg);
	String _ensure_cinema_subdir(const String &p_sub) const;
	String _resolve_ffmpeg() const;
	String _resolve_ffprobe() const;
	bool _media_has_audio(const String &p_path) const;
	String _resolve_mcp_dir() const;
	String _resolve_cinematic_studio_dir() const;
	String _resolve_cloud_url() const;
	void _ensure_audio_buses();
	void _on_layout_preset(int p_mode);
	void _on_toggle_log_drawer();

	// Storyboard & Imprint
	void _build_story_tab(TabContainer *p_tabs);
	void _insert_script_block(const String &p_block);
	void _on_load_sample_script();
	void _on_save_script();
	void _parse_script_to_shots();
	void _refresh_storyboard_tree();
	void _on_imprint_to_scene();
	void _on_ai_imprint_mcp();
	void _on_story_ai_assist(const String &p_mode);

	// Video Recording & Timeline Editor
	void _build_edit_tab(TabContainer *p_tabs);
	void _on_record_scene_video();
	void _refresh_timeline_tree();
	void _on_timeline_selected();
	void _on_add_media_requested(const String &p_track);
	void _on_media_file_selected(const String &p_path);
	void _on_add_title_clip();
	void _on_apply_clip_edit();
	void _on_move_clip_up();
	void _on_move_clip_down();
	void _on_remove_clip();
	void _on_clear_timeline();

	// Video Preview Monitor
	void _load_preview_image(const String &p_img_path, const String &p_label = String());
	void _load_preview_video(const String &p_video_path);
	void _show_preview_frame(int p_idx);
	void _on_preview_play_pause();
	void _on_preview_stop();
	void _on_preview_timer_tick();
	void _on_preview_scrub(double p_val);
	void _on_preview_load_selected();
	void _on_preview_apply_color_grade();
	void _on_preview_open_external();

	// Color Grading
	void _build_color_tab(TabContainer *p_tabs);
	void _on_lut_preset_selected(int p_idx);
	void _on_grade_changed(double p_val);
	void _on_grade_toggled(bool p_pressed);
	void _update_grade_summary();
	String _build_ffmpeg_color_filter() const;

	// Sound Mixing & Voiceover
	void _build_sound_tab(TabContainer *p_tabs);
	void _refresh_vo_takes_list();
	void _on_vo_record_start();
	void _on_vo_record_stop();
	void _on_vo_play_selected();
	void _on_vo_overlay_on_timeline();
	void _on_mixer_volume_changed(double p_val, int p_strip_idx);
	void _on_mixer_mute_toggled(bool p_muted, int p_strip_idx);
	void _on_mixer_solo_toggled(bool p_solo, int p_strip_idx);

	// AI Cinematic Studio & Native Account / License / Wallet (Tab 5)
	void _build_ai_studio_tab(TabContainer *p_tabs);
	void _on_launch_ai_cinematic_studio();
	void _on_ai_duration_changed(double p_val);
	void _on_ai_expand_prompt();
	void _on_ai_generate_voice();
	void _on_ai_generate_picture();
	void _on_ai_generate_video();
	void _on_ai_register();
	void _on_ai_login();
	void _on_ai_logout();
	void _on_ai_forgot_password();
	void _on_ai_reset_password();
	void _on_ai_refresh_wallet();
	void _on_ai_fund_wallet();
	void _on_ai_confirm_payment();
	void _on_ai_activate_license();
	void _on_ai_check_billing();
	void _on_ai_open_subscription();

	// Deliver / Export
	void _on_render_export_cinema();
	void _on_open_exports_folder();

protected:
	static void _bind_methods();

public:
	virtual String get_plugin_name() const override { return "Cinema"; }
	virtual const Ref<Texture2D> get_plugin_icon() const override;
	virtual bool has_main_screen() const override { return true; }
	virtual void make_visible(bool p_visible) override;

	BoluCinemaEditorPlugin();
	~BoluCinemaEditorPlugin();
};

#endif // TOOLS_ENABLED

#endif // BOLU_CINEMA_EDITOR_PLUGIN_H
