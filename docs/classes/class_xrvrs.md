# XRVRS

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Object](class_object.md)

**Helper class for XR interfaces that generates VRS images.**

## Description

This class is used by various XR interfaces to generate VRS textures that can be used to speed up rendering.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `vrs_min_radius` | `20.0` |
| [Rect2i](class_rect2i.md) | `vrs_render_region` | `Rect2i(0, 0, 0, 0)` |
| [float](class_float.md) | `vrs_strength` | `1.0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [RID](class_rid.md) | `make_vrs_texture(target_size: Vector2, eye_foci: PackedVector2Array)` |

## Property Descriptions

### `vrs_min_radius` (`float`)

The minimum radius around the focal point where full quality is guaranteed if VRS is used as a percentage of screen size.

### `vrs_render_region` (`Rect2i`)

The render region that the VRS texture will be scaled to when generated.

### `vrs_strength` (`float`)

The strength used to calculate the VRS density map. The greater this value, the more noticeable VRS is.

## Method Descriptions

### `make_vrs_texture(target_size: Vector2, eye_foci: PackedVector2Array)`

Generates the VRS texture based on a render `target_size` adjusted by our VRS tile size. For each eyes focal point passed in `eye_foci` a layer is created. Focal point should be in NDC.
				The result will be cached, requesting a VRS texture with unchanged parameters and settings will return the cached RID.
