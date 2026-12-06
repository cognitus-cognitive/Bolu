# LightmapperRD

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Lightmapper](class_lightmapper.md)

**The built-in GPU-based lightmapper for use with [LightmapGI](class_lightmapgi.md).**

## Description

LightmapperRD ("RD" stands for [RenderingDevice](class_renderingdevice.md)) is the built-in GPU-based lightmapper for use with [LightmapGI](class_lightmapgi.md). On most dedicated GPUs, it can bake lightmaps much faster than most CPU-based lightmappers. LightmapperRD uses compute shaders to bake lightmaps, so it does not require CUDA or OpenCL libraries to be installed to be usable.
		**Note:** This lightmapper requires the GPU to support the [RenderingDevice](class_renderingdevice.md) backend (Forward+ and Mobile renderers). When using the Compatibility renderer, baking will use a temporary [RenderingDevice](class_renderingdevice.md). Support for [RenderingDevice](class_renderingdevice.md) is not required to *render* lightmaps that were already baked beforehand.
