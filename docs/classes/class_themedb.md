# ThemeDB

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Object](class_object.md)

**A singleton that provides access to static information about [Theme](class_theme.md) resources used by the engine and by your project.**

## Description

This singleton provides access to static information about [Theme](class_theme.md) resources used by the engine and by your projects. You can fetch the default engine theme, as well as your project configured theme.
		[ThemeDB](class_themedb.md) also contains fallback values for theme properties.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `fallback_base_scale` | `1.0` |
| [Font](class_font.md) | `fallback_font` | `—` |
| [int](class_int.md) | `fallback_font_size` | `16` |
| [Texture2D](class_texture2d.md) | `fallback_icon` | `—` |
| [StyleBox](class_stylebox.md) | `fallback_stylebox` | `—` |

## Methods

| Return | Signature |
| :--- | :--- |
| [Theme](class_theme.md) | `get_default_theme()` |
| [Theme](class_theme.md) | `get_project_theme()` |

## Signals

- **`fallback_changed()`** — Emitted when one of the fallback values had been changed. Use it to refresh the look of controls that may rely on the fallback theme items.

## Property Descriptions

### `fallback_base_scale` (`float`)

The fallback base scale factor of every [Control](class_control.md) node and [Theme](class_theme.md) resource. Used when no other value is available to the control.
			See also `Theme.default_base_scale`.

### `fallback_font` (`Font`)

The fallback font of every [Control](class_control.md) node and [Theme](class_theme.md) resource. Used when no other value is available to the control.
			See also `Theme.default_font`.

### `fallback_font_size` (`int`)

The fallback font size of every [Control](class_control.md) node and [Theme](class_theme.md) resource. Used when no other value is available to the control.
			See also `Theme.default_font_size`.

### `fallback_icon` (`Texture2D`)

The fallback icon of every [Control](class_control.md) node and [Theme](class_theme.md) resource. Used when no other value is available to the control.

### `fallback_stylebox` (`StyleBox`)

The fallback stylebox of every [Control](class_control.md) node and [Theme](class_theme.md) resource. Used when no other value is available to the control.

## Method Descriptions

### `get_default_theme()`

Returns a reference to the default engine [Theme](class_theme.md). This theme resource is responsible for the out-of-the-box look of [Control](class_control.md) nodes and cannot be overridden.

### `get_project_theme()`

Returns a reference to the custom project [Theme](class_theme.md). This theme resources allows to override the default engine theme for every control node in the project.
				To set the project theme, see `ProjectSettings.gui/theme/custom`.
