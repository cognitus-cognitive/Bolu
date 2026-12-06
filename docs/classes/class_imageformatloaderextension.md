# ImageFormatLoaderExtension

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [ImageFormatLoader](class_imageformatloader.md)

**Base class for creating [ImageFormatLoader](class_imageformatloader.md) extensions (adding support for extra image formats).**

## Description

The engine supports multiple image formats out of the box (PNG, SVG, JPEG, WebP to name a few), but you can choose to implement support for additional image formats by extending this class.
		Be sure to respect the documented return types and values. You should create an instance of it, and call `add_format_loader` to register that loader during the initialization phase.

## Methods

| Return | Signature |
| :--- | :--- |
| [PackedStringArray](class_packedstringarray.md) | `_get_recognized_extensions() virtual const` |
| [int](class_int.md) | `_load_image(image: Image, fileaccess: FileAccess, flags: int, scale: float) virtual` |
| `void` | `add_format_loader()` |
| `void` | `remove_format_loader()` |

## Method Descriptions

### `_get_recognized_extensions() virtual const`

Returns the list of file extensions for this image format. Files with the given extensions will be treated as image file and loaded using this class.

### `_load_image(image: Image, fileaccess: FileAccess, flags: int, scale: float) virtual`

Loads the content of `fileaccess` into the provided `image`.

### `add_format_loader()`

Add this format loader to the engine, allowing it to recognize the file extensions returned by `_get_recognized_extensions`.

### `remove_format_loader()`

Remove this format loader from the engine.
