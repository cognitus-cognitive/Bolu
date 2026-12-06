# ColorPicker

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VBoxContainer](class_vboxcontainer.md)

**A widget that provides an interface for selecting or modifying a color.**

## Description

A widget that provides an interface for selecting or modifying a color. It can optionally provide functionalities like a color sampler (eyedropper), color modes, and presets.
		**Note:** This control is the color picker widget itself. You can use a [ColorPickerButton](class_colorpickerbutton.md) instead if you need a button that brings up a [ColorPicker](class_colorpicker.md) in a popup.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `can_add_swatches` | `true` |
| [Color](class_color.md) | `color` | `Color(1, 1, 1, 1)` |
| [int](class_int.md) | `color_mode` | `0` |
| [bool](class_bool.md) | `color_modes_visible` | `true` |
| [bool](class_bool.md) | `deferred_mode` | `false` |
| [bool](class_bool.md) | `edit_alpha` | `true` |
| [bool](class_bool.md) | `edit_intensity` | `true` |
| [bool](class_bool.md) | `hex_visible` | `true` |
| [int](class_int.md) | `picker_shape` | `0` |
| [bool](class_bool.md) | `presets_visible` | `true` |
| [bool](class_bool.md) | `sampler_visible` | `true` |
| [bool](class_bool.md) | `sliders_visible` | `true` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_preset(color: Color)` |
| `void` | `add_recent_preset(color: Color)` |
| `void` | `erase_preset(color: Color)` |
| `void` | `erase_recent_preset(color: Color)` |
| [PackedColorArray](class_packedcolorarray.md) | `get_presets() const` |
| [PackedColorArray](class_packedcolorarray.md) | `get_recent_presets() const` |

## Signals

- **`color_changed(color: Color)`** — Emitted when the color is changed.
- **`preset_added(color: Color)`** — Emitted when a preset is added.
- **`preset_removed(color: Color)`** — Emitted when a preset is removed.

## Enumerations & Constants

- [ColorModeType] `MODE_RGB = 0` — Allows editing the color with Red/Green/Blue sliders in sRGB color space.
- [ColorModeType] `MODE_HSV = 1` — Allows editing the color with Hue/Saturation/Value sliders.
- [ColorModeType] `MODE_RAW = 2`
- [ColorModeType] `MODE_LINEAR = 2` — Allows editing the color with Red/Green/Blue sliders in linear color space.
- [ColorModeType] `MODE_OKHSL = 3` — Allows editing the color with Hue/Saturation/Lightness sliders.
			OKHSL is a new color space similar to HSL but that better match perception by leveraging the Oklab color space which is designed to be simple to use, while doing a good job at predicting perceived lightness, chroma and hue.
			[Okhsv and Okhsl color spaces](https://bottosson.github.io/posts/colorpicker/)
- [PickerShapeType] `SHAPE_HSV_RECTANGLE = 0` — HSV Color Model rectangle color space.
- [PickerShapeType] `SHAPE_HSV_WHEEL = 1` — HSV Color Model rectangle color space with a wheel.
- [PickerShapeType] `SHAPE_VHS_CIRCLE = 2` — HSV Color Model circle color space. Use Saturation as a radius.
- [PickerShapeType] `SHAPE_OKHSL_CIRCLE = 3` — HSL OK Color Model circle color space.
- [PickerShapeType] `SHAPE_NONE = 4` — The color space shape and the shape select button are hidden. Can't be selected from the shapes popup.
- [PickerShapeType] `SHAPE_OK_HS_RECTANGLE = 5` — OKHSL Color Model rectangle with constant lightness.
- [PickerShapeType] `SHAPE_OK_HL_RECTANGLE = 6` — OKHSL Color Model rectangle with constant saturation.

## Property Descriptions

### `can_add_swatches` (`bool`)

If `true`, it's possible to add presets under Swatches. If `false`, the button to add presets is disabled.

### `color` (`Color`)

The currently selected color.

### `color_mode` (`int`)

The currently selected color mode.

### `color_modes_visible` (`bool`)

If `true`, the color mode buttons are visible.

### `deferred_mode` (`bool`)

If `true`, the color will apply only after the user releases the mouse button, otherwise it will apply immediately even in mouse motion event (which can cause performance issues).

### `edit_alpha` (`bool`)

If `true`, shows an alpha channel slider (opacity).

### `edit_intensity` (`bool`)

If `true`, shows an intensity slider. The intensity is applied as follows: convert the color to linear encoding, multiply it by `2 ** intensity`, and then convert it back to nonlinear sRGB encoding.

### `hex_visible` (`bool`)

If `true`, the hex color code input field is visible.

### `picker_shape` (`int`)

The shape of the color space view.

### `presets_visible` (`bool`)

If `true`, the Swatches and Recent Colors presets are visible.

### `sampler_visible` (`bool`)

If `true`, the color sampler and color preview are visible.

### `sliders_visible` (`bool`)

If `true`, the color sliders are visible.

## Method Descriptions

### `add_preset(color: Color)`

Adds the given color to a list of color presets. The presets are displayed in the color picker and the user will be able to select them.
				**Note:** The presets list is only for *this* color picker.

### `add_recent_preset(color: Color)`

Adds the given color to a list of color recent presets so that it can be picked later. Recent presets are the colors that were picked recently, a new preset is automatically created and added to recent presets when you pick a new color.
				**Note:** The recent presets list is only for *this* color picker.

### `erase_preset(color: Color)`

Removes the given color from the list of color presets of this color picker.

### `erase_recent_preset(color: Color)`

Removes the given color from the list of color recent presets of this color picker.

### `get_presets() const`

Returns the list of colors in the presets of the color picker.

### `get_recent_presets() const`

Returns the list of colors in the recent presets of the color picker.
