# RDPipelineRasterizationState

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Pipeline rasterization state (used by [RenderingDevice](class_renderingdevice.md)).**

## Description

This object is used by [RenderingDevice](class_renderingdevice.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `cull_mode` | `0` |
| [float](class_float.md) | `depth_bias_clamp` | `0.0` |
| [float](class_float.md) | `depth_bias_constant_factor` | `0.0` |
| [bool](class_bool.md) | `depth_bias_enabled` | `false` |
| [float](class_float.md) | `depth_bias_slope_factor` | `0.0` |
| [bool](class_bool.md) | `discard_primitives` | `false` |
| [bool](class_bool.md) | `enable_depth_clamp` | `false` |
| [int](class_int.md) | `front_face` | `0` |
| [float](class_float.md) | `line_width` | `1.0` |
| [int](class_int.md) | `patch_control_points` | `1` |
| [bool](class_bool.md) | `wireframe` | `false` |

## Property Descriptions

### `cull_mode` (`int`)

The cull mode to use when drawing polygons, which determines whether front faces or backfaces are hidden.

### `depth_bias_clamp` (`float`)

A limit for how much each depth value can be offset. If negative, it serves as a minimum value, but if positive, it serves as a maximum value.

### `depth_bias_constant_factor` (`float`)

A constant offset added to each depth value. Applied after `depth_bias_slope_factor`.

### `depth_bias_enabled` (`bool`)

If `true`, each generated depth value will by offset by some amount. The specific amount is generated per polygon based on the values of `depth_bias_slope_factor` and `depth_bias_constant_factor`.

### `depth_bias_slope_factor` (`float`)

A constant scale applied to the slope of each polygons' depth. Applied before `depth_bias_constant_factor`.

### `discard_primitives` (`bool`)

If `true`, primitives are discarded immediately before the rasterization stage.

### `enable_depth_clamp` (`bool`)

If `true`, clamps depth values according to the minimum and maximum depth of the associated viewport.

### `front_face` (`int`)

The winding order to use to determine which face of a triangle is considered its front face.

### `line_width` (`float`)

The line width to use when drawing lines (in pixels). Thick lines may not be supported on all hardware.

### `patch_control_points` (`int`)

The number of control points to use when drawing a patch with tessellation enabled. Higher values result in higher quality at the cost of performance.

### `wireframe` (`bool`)

If `true`, performs wireframe rendering for triangles instead of flat or textured rendering.
