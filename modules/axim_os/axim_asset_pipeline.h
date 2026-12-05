#ifndef AXIM_ASSET_PIPELINE_H
#define AXIM_ASSET_PIPELINE_H

#include "core/object/object.h"
#include "core/variant/dictionary.h"
#include "core/variant/variant.h"

class AximAssetPipeline : public Object {
	GDCLASS(AximAssetPipeline, Object);

	static AximAssetPipeline *singleton;

protected:
	static void _bind_methods();

public:
	static AximAssetPipeline *get_singleton() { return singleton; }

	// Inspect and validate external creative tool assets:
	// - 2D: Aseprite (.ase / .aseprite), GIMP (.xcf)
	// - 3D: Houdini (.hda / .usd / .usda / .usdc / .glb / .gltf / .abc)
	// - Audio / DAW: WAV, OGG, FLAC, MIDI (.mid)
	// - Level / Map Editors: Tiled (.tmj / .tmx), LDtk (.ldtk / .json)
	Dictionary inspect_asset(const String &p_path) const;

	// Parse an Aseprite binary header (magic 0xA5E0) to extract width, height, frames, color depth
	Dictionary inspect_aseprite(const String &p_path) const;

	// Parse a GIMP XCF binary header ("gimp xcf ") to extract version, width, height, color mode
	Dictionary inspect_gimp_xcf(const String &p_path) const;

	// Parse a JSON level/map file (Tiled .tmj or LDtk .ldtk) into a normalized Bolu level Dictionary
	Dictionary load_level_manifest(const String &p_path) const;

	// Return the full list of supported external tool formats
	Dictionary get_supported_pipeline() const;

	AximAssetPipeline();
	~AximAssetPipeline();
};

#endif // AXIM_ASSET_PIPELINE_H
