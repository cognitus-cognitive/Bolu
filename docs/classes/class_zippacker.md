# ZIPPacker

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Allows the creation of ZIP files.**

## Description

This class implements a writer that allows storing the multiple blobs in a ZIP archive. See also [ZIPReader](class_zipreader.md) and [PCKPacker](class_pckpacker.md).
		
# Create a ZIP archive with a single file at its root.
		func write_zip_file():
			var writer = ZIPPacker.new()
			var err = writer.open("user://archive.zip")
			if err != OK:
				return err
			writer.start_file("hello.txt")
			writer.write_file("Hello World".to_utf8_buffer())
			writer.close_file()

			writer.close()
			return OK

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `compression_level` | `-1` |

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `add_directory(path: String, permissions: int = 493, modified_time: int = 0)` |
| [int](class_int.md) | `close()` |
| [int](class_int.md) | `close_file()` |
| [int](class_int.md) | `open(path: String, append: int = 0)` |
| [int](class_int.md) | `start_file(path: String, permissions: int = 420, modified_time: int = 0)` |
| [int](class_int.md) | `write_file(data: PackedByteArray)` |

## Enumerations & Constants

- [ZipAppend] `APPEND_CREATE = 0` — Create a new zip archive at the given path.
- [ZipAppend] `APPEND_CREATEAFTER = 1` — Append a new zip archive to the end of the already existing file at the given path.
- [ZipAppend] `APPEND_ADDINZIP = 2` — Add new files to the existing zip archive at the given path.
- [CompressionLevel] `COMPRESSION_DEFAULT = -1` — Start a file with the default Deflate compression level (`6`). This is a good compromise between speed and file size.
- [CompressionLevel] `COMPRESSION_NONE = 0` — Start a file with no compression. This is also known as the "Store" compression mode and is the fastest method of packing files inside a ZIP archive. Consider using this mode for files that are already compressed (such as JPEG, PNG, MP3, or Ogg Vorbis files).
- [CompressionLevel] `COMPRESSION_FAST = 1` — Start a file with the fastest Deflate compression level (`1`). This is fast to compress, but results in larger file sizes than `COMPRESSION_DEFAULT`. Decompression speed is generally unaffected by the chosen compression level.
- [CompressionLevel] `COMPRESSION_BEST = 9` — Start a file with the best Deflate compression level (`9`). This is slow to compress, but results in smaller file sizes than `COMPRESSION_DEFAULT`. Decompression speed is generally unaffected by the chosen compression level.

## Property Descriptions

### `compression_level` (`int`)

The compression level used when `start_file` is called. Use `ZIPPacker.CompressionLevel` as a reference.

## Method Descriptions

### `add_directory(path: String, permissions: int = 493, modified_time: int = 0)`

Adds directory to the archive. If `modified_time` is set to `0`, current system time is used.
				**Note:** Directories are automatically created when `start_file` is called, use this function before adding files to create directories with custom permissions and modification time.

### `close()`

Closes the underlying resources used by this instance.

### `close_file()`

Stops writing to a file within the archive.
				It will fail if there is no open file.

### `open(path: String, append: int = 0)`

Opens a zip file for writing at the given path using the specified write mode.
				This must be called before everything else.

### `start_file(path: String, permissions: int = 420, modified_time: int = 0)`

Starts writing to a file within the archive. Only one file can be written at the same time. If `modified_time` is set to `0`, current system time is used.
				Must be called after `open`.

### `write_file(data: PackedByteArray)`

Write the given `data` to the file.
				Needs to be called after `start_file`.
