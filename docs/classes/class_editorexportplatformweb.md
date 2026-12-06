# EditorExportPlatformWeb

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [EditorExportPlatform](class_editorexportplatform.md)

**Exporter for the Web.**

## Description

The Web exporter customizes how a web build is handled. In the editor's "Export" window, it is created when adding a new "Web" preset.
		**Note:** Bolu on Web is rendered inside a `<canvas>` tag. Normally, the canvas cannot be positioned or resized manually, but otherwise acts as the main [Window](class_window.md) of the application.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [String](class_string.md) | `custom_template/debug` | `—` |
| [String](class_string.md) | `custom_template/release` | `—` |
| [int](class_int.md) | `html/canvas_resize_policy` | `—` |
| [String](class_string.md) | `html/custom_html_shell` | `—` |
| [bool](class_bool.md) | `html/experimental_virtual_keyboard` | `—` |
| [bool](class_bool.md) | `html/export_icon` | `—` |
| [bool](class_bool.md) | `html/focus_canvas_on_start` | `—` |
| [String](class_string.md) | `html/head_include` | `—` |
| [Color](class_color.md) | `progressive_web_app/background_color` | `—` |
| [int](class_int.md) | `progressive_web_app/display` | `—` |
| [bool](class_bool.md) | `progressive_web_app/enabled` | `—` |
| [bool](class_bool.md) | `progressive_web_app/ensure_cross_origin_isolation_headers` | `—` |
| [String](class_string.md) | `progressive_web_app/icon_144x144` | `—` |
| [String](class_string.md) | `progressive_web_app/icon_180x180` | `—` |
| [String](class_string.md) | `progressive_web_app/icon_512x512` | `—` |
| [String](class_string.md) | `progressive_web_app/offline_page` | `—` |
| [int](class_int.md) | `progressive_web_app/orientation` | `—` |
| [int](class_int.md) | `threads/emscripten_pool_size` | `—` |
| [int](class_int.md) | `threads/godot_pool_size` | `—` |
| [bool](class_bool.md) | `variant/extensions_support` | `—` |
| [bool](class_bool.md) | `variant/thread_support` | `—` |
| [bool](class_bool.md) | `vram_texture_compression/for_desktop` | `—` |
| [bool](class_bool.md) | `vram_texture_compression/for_mobile` | `—` |

## Property Descriptions

### `custom_template/debug` (`String`)

File path to the custom export template used for debug builds. If left empty, the default template is used.

### `custom_template/release` (`String`)

File path to the custom export template used for release builds. If left empty, the default template is used.

### `html/canvas_resize_policy` (`int`)

Determines how the canvas should be resized by Bolu.
			- **None:** The canvas is not automatically resized.
			- **Project:** The size of the canvas is dependent on the [ProjectSettings](class_projectsettings.md).
			- **Adaptive:** The canvas is automatically resized to fit as much of the web page as possible.

### `html/custom_html_shell` (`String`)

The custom HTML page that wraps the exported web build. If left empty, the default HTML shell is used.
			For more information, see the [Customizing HTML5 Shell](https://github.com/cognitus-cognitive/Bolu/tree/main/docs/tutorials/platform/web/customizing_html5_shell.html) tutorial.

### `html/experimental_virtual_keyboard` (`bool`)

If `true`, embeds support for a virtual keyboard into the web page, which is shown when necessary on touchscreen devices.

### `html/export_icon` (`bool`)

If `true`, the project icon will be used as the favicon for this application's web page.

### `html/focus_canvas_on_start` (`bool`)

If `true`, the canvas will be focused as soon as the application is loaded, if the browser window is already in focus.

### `html/head_include` (`String`)

Additional HTML tags to include inside the `<head>`, such as `<meta>` tags.
			**Note:** You do not need to add a `<title>` tag, as it is automatically included based on the project's name.

### `progressive_web_app/background_color` (`Color`)

The background color used behind the web application.

### `progressive_web_app/display` (`int`)

The [display mode](https://developer.mozilla.org/en-US/docs/Web/Manifest/display/) to use for this progressive web application. Different browsers and platforms may not behave the same.
			- **Fullscreen:** Displays the app in fullscreen and hides all of the browser's UI elements.
			- **Standalone:** Displays the app in a separate window and hides all of the browser's UI elements.
			- **Minimal UI:** Displays the app in a separate window and only shows the browser's UI elements for navigation.
			- **Browser:** Displays the app as a normal web page.

### `progressive_web_app/enabled` (`bool`)

If `true`, turns this web build into a [progressive web application](https://en.wikipedia.org/wiki/Progressive_web_app) (PWA).

### `progressive_web_app/ensure_cross_origin_isolation_headers` (`bool`)

When enabled, the progressive web app will make sure that each request has cross-origin isolation headers (COEP/COOP).
			This can simplify the setup to serve the exported game.

### `progressive_web_app/icon_144x144` (`String`)

File path to the smallest icon for this web application. If not defined, defaults to the project icon.
			**Note:** If the icon is not 144×144, it will be automatically resized for the final build.

### `progressive_web_app/icon_180x180` (`String`)

File path to the small icon for this web application. If not defined, defaults to the project icon.
			**Note:** If the icon is not 180×180, it will be automatically resized for the final build.

### `progressive_web_app/icon_512x512` (`String`)

File path to the largest icon for this web application. If not defined, defaults to the project icon.
			**Note:** If the icon is not 512×512, it will be automatically resized for the final build.

### `progressive_web_app/offline_page` (`String`)

The page to display, should the server hosting the page not be available. This page is saved in the client's machine.

### `progressive_web_app/orientation` (`int`)

The orientation to use when the web application is run through a mobile device.
			- **Any:** No orientation is forced.
			- **Landscape:** Forces a horizontal layout (wider than it is taller).
			- **Portrait:** Forces a vertical layout (taller than it is wider).

### `threads/emscripten_pool_size` (`int`)

The number of threads that emscripten will allocate at startup. A smaller value will allocate fewer threads and consume fewer system resources, but you may run the risk of running out of threads in the pool and needing to allocate more threads at run time which may cause a deadlock.
			**Note:** Some browsers have a hard cap on the number of threads that can be allocated, so it is best to be cautious and keep this number low.

### `threads/godot_pool_size` (`int`)

Override for the default size of the [WorkerThreadPool](class_workerthreadpool.md). This setting is used when `ProjectSettings.threading/worker_pool/max_threads` size is set to `-1` (which it is by default). This size must be smaller than `threads/emscripten_pool_size` otherwise deadlocks may occur.
			When using threads, this size needs to be large enough to accommodate features that rely on having a dedicated thread like `ProjectSettings.physics/2d/run_on_separate_thread` or `ProjectSettings.rendering/driver/threads/thread_model`. In general, it is best to ensure that this is at least `4` and is at least `2` or `3` less than `threads/emscripten_pool_size`.

### `variant/extensions_support` (`bool`)

If `true` enables [GDExtension](class_gdextension.md) support for this web build.

### `variant/thread_support` (`bool`)

If `true`, the exported game will support threads. It requires [a "cross-origin isolated" website](https://web.dev/articles/coop-coep), which may be difficult to set up and is limited for security reasons (such as not being able to communicate with third-party websites).
			If `false`, the exported game will not support threads. As a result, it is more prone to performance and audio issues, but will only require to be run on an HTTPS website.

### `vram_texture_compression/for_desktop` (`bool`)

If `true`, allows textures to be optimized for desktop through the S3TC/BPTC algorithm.

### `vram_texture_compression/for_mobile` (`bool`)

If `true` allows textures to be optimized for mobile through the ETC2/ASTC algorithm.
