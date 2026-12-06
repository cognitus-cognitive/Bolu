# Lightmapper

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Abstract class extended by lightmappers, for use in [LightmapGI](class_lightmapgi.md).**

## Description

This class should be extended by custom lightmapper classes. Lightmappers can then be used with [LightmapGI](class_lightmapgi.md) to provide fast baked global illumination in 3D.
		Bolu contains a built-in GPU-based lightmapper [LightmapperRD](class_lightmapperrd.md) that uses compute shaders, but custom lightmappers can be implemented by C++ modules.
