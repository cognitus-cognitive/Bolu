# SpriteBase3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [GeometryInstance3D](class_geometryinstance3d.md)

**2D sprite node in 3D environment.**

## Description

A node that displays 2D texture information in a 3D environment. See also [Sprite3D](class_sprite3d.md) where many other properties are defined.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `alpha_antialiasing_edge` | `0.0` |
| [int](class_int.md) | `alpha_antialiasing_mode` | `0` |
| [int](class_int.md) | `alpha_cut` | `0` |
| [float](class_float.md) | `alpha_hash_scale` | `1.0` |
| [float](class_float.md) | `alpha_scissor_threshold` | `0.5` |
| [int](class_int.md) | `axis` | `2` |
| [int](class_int.md) | `billboard` | `0` |
| [bool](class_bool.md) | `centered` | `true` |
| [bool](class_bool.md) | `double_sided` | `true` |
| [bool](class_bool.md) | `fixed_size` | `false` |
| [bool](class_bool.md) | `flip_h` | `false` |
| [bool](class_bool.md) | `flip_v` | `false` |
| [Color](class_color.md) | `modulate` | `Color(1, 1, 1, 1)` |
| [bool](class_bool.md) | `no_depth_test` | `false` |
| [Vector2](class_vector2.md) | `offset` | `Vector2(0, 0)` |
| [float](class_float.md) | `pixel_size` | `0.01` |
| [int](class_int.md) | `render_priority` | `0` |
| [bool](class_bool.md) | `shaded` | `false` |
| [int](class_int.md) | `texture_filter` | `3` |
| [bool](class_bool.md) | `transparent` | `true` |

## Methods

| Return | Signature |
| :--- | :--- |
| [TriangleMesh](class_trianglemesh.md) | `generate_triangle_mesh() const` |
| [bool](class_bool.md) | `get_draw_flag(flag: int) const` |
| [Rect2](class_rect2.md) | `get_item_rect() const` |
| `void` | `set_draw_flag(flag: int, enabled: bool)` |

## Enumerations & Constants

- [DrawFlags] `FLAG_TRANSPARENT = 0` — If set, the texture's transparency and the opacity are used to make those parts of the sprite invisible.
- [DrawFlags] `FLAG_SHADED = 1` — If set, lights in the environment affect the sprite.
- [DrawFlags] `FLAG_DOUBLE_SIDED = 2` — If set, texture can be seen from the back as well. If not, the texture is invisible when looking at it from behind.
- [DrawFlags] `FLAG_DISABLE_DEPTH_TEST = 3` — Disables the depth test, so this object is drawn on top of all others. However, objects drawn after it in the draw order may cover it.
- [DrawFlags] `FLAG_FIXED_SIZE = 4` — Label is scaled by depth so that it always appears the same size on screen.
- [DrawFlags] `FLAG_MAX = 5` — Represents the size of the `DrawFlags` enum.
- [AlphaCutMode] `ALPHA_CUT_DISABLED = 0` — This mode performs standard alpha blending. It can display translucent areas, but transparency sorting issues may be visible when multiple transparent materials are overlapping.
- [AlphaCutMode] `ALPHA_CUT_DISCARD = 1` — This mode only allows fully transparent or fully opaque pixels. Harsh edges will be visible unless some form of screen-space antialiasing is enabled (see `ProjectSettings.rendering/anti_aliasing/quality/screen_space_aa`). On the bright side, this mode doesn't suffer from transparency sorting issues when multiple transparent materials are overlapping. This mode is also known as *alpha testing* or *1-bit transparency*.
- [AlphaCutMode] `ALPHA_CUT_OPAQUE_PREPASS = 2` — This mode draws fully opaque pixels in the depth prepass. This is slower than `ALPHA_CUT_DISABLED` or `ALPHA_CUT_DISCARD`, but it allows displaying translucent areas and smooth edges while using proper sorting.
- [AlphaCutMode] `ALPHA_CUT_HASH = 3` — This mode draws cuts off all values below a spatially-deterministic threshold, the rest will remain opaque.

## Property Descriptions

### `alpha_antialiasing_edge` (`float`)

Threshold at which antialiasing will be applied on the alpha channel.

### `alpha_antialiasing_mode` (`int`)

The type of alpha antialiasing to apply.

### `alpha_cut` (`int`)

The alpha cutting mode to use for the sprite.

### `alpha_hash_scale` (`float`)

The hashing scale for Alpha Hash. Recommended values between `0` and `2`.

### `alpha_scissor_threshold` (`float`)

Threshold at which the alpha scissor will discard values.

### `axis` (`int`)

The direction in which the front of the texture faces.

### `billboard` (`int`)

The billboard mode to use for the sprite.
			**Note:** When billboarding is enabled and the material also casts shadows, billboards will face **the** camera in the scene when rendering shadows. In scenes with multiple cameras, the intended shadow cannot be determined and this will result in undefined behavior. See [GitHub Pull Request #72638](https://github.com/godotengine/godot/pull/72638) for details.

### `centered` (`bool`)

If `true`, texture will be centered.

### `double_sided` (`bool`)

If `true`, texture can be seen from the back as well, if `false`, it is invisible when looking at it from behind.

### `fixed_size` (`bool`)

If `true`, the texture is rendered at the same size regardless of distance. The texture's size on screen is the same as if the camera was `1.0` units away from the texture's origin, regardless of the actual distance from the camera. The [Camera3D](class_camera3d.md)'s field of view (or `Camera3D.size` when in orthogonal/frustum mode) still affects the size the sprite is drawn at.

### `flip_h` (`bool`)

If `true`, texture is flipped horizontally.

### `flip_v` (`bool`)

If `true`, texture is flipped vertically.

### `modulate` (`Color`)

A color value used to *multiply* the texture's colors. Can be used for mood-coloring or to simulate the color of ambient light.
			**Note:** Unlike `CanvasItem.modulate` for 2D, colors with values above `1.0` (overbright) are not supported.
			**Note:** If a `GeometryInstance3D.material_override` is defined on the [SpriteBase3D](class_spritebase3d.md), the material override must be configured to take vertex colors into account for albedo. Otherwise, the color defined in `modulate` will be ignored. For a [BaseMaterial3D](class_basematerial3d.md), `BaseMaterial3D.vertex_color_use_as_albedo` must be `true`. For a [ShaderMaterial](class_shadermaterial.md), `ALBEDO *= COLOR.rgb;` must be inserted in the shader's `fragment()` function.

### `no_depth_test` (`bool`)

If `true`, depth testing is disabled and the object will be drawn in render order.

### `offset` (`Vector2`)

The texture's drawing offset.
			**Note:** When you increase `offset`.y in Sprite3D, the sprite moves upward in world space (i.e., +Y is up).

### `pixel_size` (`float`)

The size of one pixel's width on the sprite to scale it in 3D.

### `render_priority` (`int`)

Sets the render priority for the sprite. Higher priority objects will be sorted in front of lower priority objects.
			**Note:** This only applies if `alpha_cut` is set to `ALPHA_CUT_DISABLED` (default value).
			**Note:** This only applies to sorting of transparent objects. This will not impact how transparent objects are sorted relative to opaque objects. This is because opaque objects are not sorted, while transparent objects are sorted from back to front (subject to priority).

### `shaded` (`bool`)

If `true`, the [Light3D](class_light3d.md) in the [Environment](class_environment.md) has effects on the sprite.

### `texture_filter` (`int`)

Filter flags for the texture.
			**Note:** Linear filtering may cause artifacts around the edges, which are especially noticeable on opaque textures. To prevent this, use textures with transparent or identical colors around the edges.

### `transparent` (`bool`)

If `true`, the texture's transparency and the opacity are used to make those parts of the sprite invisible.

## Method Descriptions

### `generate_triangle_mesh() const`

Returns a [TriangleMesh](class_trianglemesh.md) with the sprite's vertices following its current configuration (such as its `axis` and `pixel_size`).

### `get_draw_flag(flag: int) const`

Returns the value of the specified flag.

### `get_item_rect() const`

Returns the rectangle representing this sprite.

### `set_draw_flag(flag: int, enabled: bool)`

If `true`, the specified flag will be enabled.
