#include "axim_asset_pipeline.h"
#include "bolu_axim_gate.h"

#include "core/io/file_access.h"
#include "core/io/json.h"
#include "core/object/class_db.h"

AximAssetPipeline *AximAssetPipeline::singleton = nullptr;

AximAssetPipeline::AximAssetPipeline() {
	singleton = this;
}

AximAssetPipeline::~AximAssetPipeline() {
	if (singleton == this) {
		singleton = nullptr;
	}
}

Dictionary AximAssetPipeline::inspect_aseprite(const String &p_path) const {
	Dictionary result;
	result["tool"] = "Aseprite";
	result["valid"] = false;
	ERR_FAIL_COND_V(!axim_gate_is_verified(), result);

	Ref<FileAccess> f = FileAccess::open(p_path, FileAccess::READ);
	if (f.is_null() || f->get_length() < 16) {
		result["error"] = "File not readable or too small for Aseprite header";
		return result;
	}

	uint32_t file_size = f->get_32();
	uint16_t magic = f->get_16();
	uint16_t frames = f->get_16();
	uint16_t width = f->get_16();
	uint16_t height = f->get_16();
	uint16_t color_depth = f->get_16();

	if (magic != 0xA5E0) {
		result["error"] = "Invalid Aseprite magic number (expected 0xA5E0)";
		return result;
	}

	result["valid"] = true;
	result["file_size"] = (int64_t)file_size;
	result["frames"] = (int)frames;
	result["width"] = (int)width;
	result["height"] = (int)height;
	result["color_depth_bpp"] = (int)color_depth;
	return result;
}

Dictionary AximAssetPipeline::inspect_gimp_xcf(const String &p_path) const {
	Dictionary result;
	result["tool"] = "GIMP";
	result["valid"] = false;
	ERR_FAIL_COND_V(!axim_gate_is_verified(), result);

	Ref<FileAccess> f = FileAccess::open(p_path, FileAccess::READ);
	if (f.is_null() || f->get_length() < 26) {
		result["error"] = "File not readable or too small for GIMP XCF header";
		return result;
	}

	PackedByteArray magic_bytes = f->get_buffer(9);
	String magic = String::utf8((const char *)magic_bytes.ptr(), magic_bytes.size());
	if (magic != "gimp xcf ") {
		result["error"] = "Invalid GIMP XCF signature";
		return result;
	}

	PackedByteArray ver_bytes = f->get_buffer(5);
	String version = String::utf8((const char *)ver_bytes.ptr(), 4);

	// XCF stores width/height/base_type as big-endian 32-bit integers
	f->set_big_endian(true);
	uint32_t width = f->get_32();
	uint32_t height = f->get_32();
	uint32_t base_type = f->get_32();

	result["valid"] = true;
	result["xcf_version"] = version;
	result["width"] = (int64_t)width;
	result["height"] = (int64_t)height;
	result["color_mode"] = base_type == 0 ? "RGB" : (base_type == 1 ? "Grayscale" : "Indexed");
	return result;
}

Dictionary AximAssetPipeline::load_level_manifest(const String &p_path) const {
	Dictionary result;
	result["valid"] = false;
	ERR_FAIL_COND_V(!axim_gate_is_verified(), result);

	Ref<FileAccess> f = FileAccess::open(p_path, FileAccess::READ);
	if (f.is_null()) {
		result["error"] = "Cannot open level manifest file";
		return result;
	}

	String text = f->get_as_text();
	Ref<JSON> json;
	json.instantiate();
	if (json->parse(text) != OK) {
		result["error"] = String("JSON parse error: ") + json->get_error_message();
		return result;
	}

	Variant parsed = json->get_data();
	if (parsed.get_type() != Variant::DICTIONARY) {
		result["error"] = "Level manifest root must be a JSON object";
		return result;
	}

	Dictionary root = parsed;
	result["valid"] = true;
	if (root.has("tiledversion")) {
		result["format"] = "Tiled";
	} else if (root.has("__header__") || root.has("levels")) {
		result["format"] = "LDtk";
	} else {
		result["format"] = "BoluLevel";
	}
	result["data"] = root;
	return result;
}

Dictionary AximAssetPipeline::inspect_asset(const String &p_path) const {
	String ext = p_path.get_extension().to_lower();
	if (ext == "ase" || ext == "aseprite") {
		return inspect_aseprite(p_path);
	}
	if (ext == "xcf") {
		return inspect_gimp_xcf(p_path);
	}
	if (ext == "tmj" || ext == "ldtk" || ext == "json") {
		return load_level_manifest(p_path);
	}

	Dictionary result;
	result["path"] = p_path;
	result["extension"] = ext;
	result["exists"] = FileAccess::exists(p_path);

	if (ext == "hda" || ext == "usd" || ext == "usda" || ext == "usdc" || ext == "gltf" || ext == "glb" || ext == "abc") {
		result["category"] = "3D / Houdini";
		result["valid"] = FileAccess::exists(p_path);
	} else if (ext == "wav" || ext == "ogg" || ext == "flac" || ext == "mid" || ext == "midi") {
		result["category"] = "Audio / DAW";
		result["valid"] = FileAccess::exists(p_path);
	} else if (ext == "png" || ext == "webp" || ext == "svg") {
		result["category"] = "2D Texture";
		result["valid"] = FileAccess::exists(p_path);
	} else {
		result["category"] = "Unknown";
		result["valid"] = false;
	}
	return result;
}

Dictionary AximAssetPipeline::get_supported_pipeline() const {
	Dictionary pipe;
	pipe["2d_tools"] = "Aseprite (.ase/.aseprite), GIMP (.xcf), PNG/WebP/SVG";
	pipe["3d_tools"] = "Houdini (.hda/.usd/.abc/.gltf/.glb), Blender (glTF 2.0 / FBX)";
	pipe["audio_tools"] = "DAW Stems (WAV/OGG/FLAC), MIDI (.mid), Real-time Audio Buses";
	pipe["level_tools"] = "Bolu Built-in 2D/3D Scene Editor, Tiled (.tmj), LDtk (.ldtk)";
	pipe["compute_backend"] = "AXIM-OS Exclusive (Vulkan SPIR-V / Metal / CPU SIMD — Zero CUDA)";
	return pipe;
}

void AximAssetPipeline::_bind_methods() {
	ClassDB::bind_method(D_METHOD("inspect_asset", "path"), &AximAssetPipeline::inspect_asset);
	ClassDB::bind_method(D_METHOD("inspect_aseprite", "path"), &AximAssetPipeline::inspect_aseprite);
	ClassDB::bind_method(D_METHOD("inspect_gimp_xcf", "path"), &AximAssetPipeline::inspect_gimp_xcf);
	ClassDB::bind_method(D_METHOD("load_level_manifest", "path"), &AximAssetPipeline::load_level_manifest);
	ClassDB::bind_method(D_METHOD("get_supported_pipeline"), &AximAssetPipeline::get_supported_pipeline);
}
