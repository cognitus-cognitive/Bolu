# Light2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node2D](class_node2d.md)

**Casts light in a 2D environment.**

## Description

Casts light in a 2D environment. A light is defined as a color, an energy value, a mode (see constants), and various other parameters (range and shadows-related).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `blend_mode` | `0` |
| [Color](class_color.md) | `color` | `Color(1, 1, 1, 1)` |
| [bool](class_bool.md) | `editor_only` | `false` |
| [bool](class_bool.md) | `enabled` | `true` |
| [float](class_float.md) | `energy` | `1.0` |
| [int](class_int.md) | `range_item_cull_mask` | `1` |
| [int](class_int.md) | `range_layer_max` | `0` |
| [int](class_int.md) | `range_layer_min` | `0` |
| [int](class_int.md) | `range_z_max` | `1024` |
| [int](class_int.md) | `range_z_min` | `-1024` |
| [Color](class_color.md) | `shadow_color` | `Color(0, 0, 0, 0)` |
| [bool](class_bool.md) | `shadow_enabled` | `false` |
| [int](class_int.md) | `shadow_filter` | `0` |
| [float](class_float.md) | `shadow_filter_smooth` | `0.0` |
| [int](class_int.md) | `shadow_item_cull_mask` | `1` |

## Methods

| Return | Signature |
| :--- | :--- |
| [float](class_float.md) | `get_height() const` |
| `void` | `set_height(height: float)` |

## Enumerations & Constants

- [ShadowFilter] `SHADOW_FILTER_NONE = 0` — No filter applies to the shadow map. This provides hard shadow edges and is the fastest to render. See `shadow_filter`.
- [ShadowFilter] `SHADOW_FILTER_PCF5 = 1` — Percentage closer filtering (5 samples) applies to the shadow map. This is slower compared to hard shadow rendering. See `shadow_filter`.
- [ShadowFilter] `SHADOW_FILTER_PCF13 = 2` — Percentage closer filtering (13 samples) applies to the shadow map. This is the slowest shadow filtering mode, and should be used sparingly. See `shadow_filter`.
- [BlendMode] `BLEND_MODE_ADD = 0` — Adds the value of pixels corresponding to the Light2D to the values of pixels under it. This is the common behavior of a light.
- [BlendMode] `BLEND_MODE_SUB = 1` — Subtracts the value of pixels corresponding to the Light2D to the values of pixels under it, resulting in inversed light effect.
- [BlendMode] `BLEND_MODE_MIX = 2` — Mix the value of pixels corresponding to the Light2D to the values of pixels under it by linear interpolation.

## Property Descriptions

### `blend_mode` (`int`)

The Light2D's blend mode.

### `color` (`Color`)

The Light2D's [Color](class_color.md).

### `editor_only` (`bool`)

If `true`, Light2D will only appear when editing the scene.

### `enabled` (`bool`)

If `true`, Light2D will emit light.

### `energy` (`float`)

The Light2D's energy value. The larger the value, the stronger the light.

### `range_item_cull_mask` (`int`)

The layer mask. Only objects with a matching `CanvasItem.light_mask` will be affected by the Light2D. See also `shadow_item_cull_mask`, which affects which objects can cast shadows.
			**Note:** `range_item_cull_mask` is ignored by [DirectionalLight2D](class_directionallight2d.md), which will always light a 2D node regardless of the 2D node's `CanvasItem.light_mask`.

### `range_layer_max` (`int`)

Maximum layer value of objects that are affected by the Light2D.

### `range_layer_min` (`int`)

Minimum layer value of objects that are affected by the Light2D.

### `range_z_max` (`int`)

Maximum `z` value of objects that are affected by the Light2D.

### `range_z_min` (`int`)

Minimum `z` value of objects that are affected by the Light2D.

### `shadow_color` (`Color`)

[Color](class_color.md) of shadows cast by the Light2D.

### `shadow_enabled` (`bool`)

If `true`, the Light2D will cast shadows.

### `shadow_filter` (`int`)

Shadow filter type.

### `shadow_filter_smooth` (`float`)

Smoothing value for shadows. Higher values will result in softer shadows, at the cost of visible streaks that can appear in shadow rendering. `shadow_filter_smooth` only has an effect if `shadow_filter` is `SHADOW_FILTER_PCF5` or `SHADOW_FILTER_PCF13`.

### `shadow_item_cull_mask` (`int`)

The shadow mask. Used with [LightOccluder2D](class_lightoccluder2d.md) to cast shadows. Only occluders with a matching `CanvasItem.light_mask` will cast shadows. See also `range_item_cull_mask`, which affects which objects can *receive* the light.

## Method Descriptions

### `get_height() const`

Returns the light's height, which is used in 2D normal mapping. See `PointLight2D.height` and `DirectionalLight2D.height`.

### `set_height(height: float)`

Sets the light's height, which is used in 2D normal mapping. See `PointLight2D.height` and `DirectionalLight2D.height`.
