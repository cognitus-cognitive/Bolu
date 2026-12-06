#include "register_types.h"

#include "axim_asset_pipeline.h"
#include "axim_npc_memory.h"
#include "axim_runtime.h"
#ifdef TOOLS_ENABLED
#include "bolu_cinema_editor_plugin.h"
#include "bolu_mcp_editor_plugin.h"
#include "editor/plugins/editor_plugin.h"
#endif

#include "core/config/engine.h"
#include "core/object/class_db.h"

static AximRuntime *axim_runtime_singleton = nullptr;
static AximAssetPipeline *axim_pipeline_singleton = nullptr;

void initialize_axim_os_module(ModuleInitializationLevel p_level) {
	if (p_level == MODULE_INITIALIZATION_LEVEL_CORE) {
		GDREGISTER_CLASS(AximRuntime);
		GDREGISTER_CLASS(AximNPCMemory);
		GDREGISTER_CLASS(AximAssetPipeline);
		axim_runtime_singleton = memnew(AximRuntime);
		axim_pipeline_singleton = memnew(AximAssetPipeline);
		Engine::get_singleton()->add_singleton(Engine::Singleton("AximRuntime", AximRuntime::get_singleton()));
		Engine::get_singleton()->add_singleton(Engine::Singleton("AximAssetPipeline", AximAssetPipeline::get_singleton()));
	}
#ifdef TOOLS_ENABLED
	if (p_level == MODULE_INITIALIZATION_LEVEL_EDITOR) {
		EditorPlugins::add_by_type<BoluMCPEditorPlugin>();
		EditorPlugins::add_by_type<BoluCinemaEditorPlugin>();
	}
#endif
}

void uninitialize_axim_os_module(ModuleInitializationLevel p_level) {
	if (p_level == MODULE_INITIALIZATION_LEVEL_CORE) {
		if (axim_pipeline_singleton) {
			Engine::get_singleton()->remove_singleton("AximAssetPipeline");
			memdelete(axim_pipeline_singleton);
			axim_pipeline_singleton = nullptr;
		}
		if (axim_runtime_singleton) {
			Engine::get_singleton()->remove_singleton("AximRuntime");
			memdelete(axim_runtime_singleton);
			axim_runtime_singleton = nullptr;
		}
	}
}
