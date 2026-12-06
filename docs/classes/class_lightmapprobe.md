# LightmapProbe

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node3D](class_node3d.md)

**Represents a single manually placed probe for dynamic object lighting with [LightmapGI](class_lightmapgi.md).**

## Description

[LightmapProbe](class_lightmapprobe.md) represents the position of a single manually placed probe for dynamic object lighting with [LightmapGI](class_lightmapgi.md). Lightmap probes affect the lighting of [GeometryInstance3D](class_geometryinstance3d.md)-derived nodes that have their `GeometryInstance3D.gi_mode` set to `GeometryInstance3D.GI_MODE_DYNAMIC`.
		Typically, [LightmapGI](class_lightmapgi.md) probes are placed automatically by setting `LightmapGI.generate_probes_subdiv` to a value other than `LightmapGI.GENERATE_PROBES_DISABLED`. By creating [LightmapProbe](class_lightmapprobe.md) nodes before baking lightmaps, you can add more probes in specific areas for greater detail, or disable automatic generation and rely only on manually placed probes instead.
		**Note:** [LightmapProbe](class_lightmapprobe.md) nodes that are placed after baking lightmaps are ignored by dynamic objects. You must bake lightmaps again after creating or modifying [LightmapProbe](class_lightmapprobe.md)s for the probes to be effective.
