# TextServerFallback

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [TextServerExtension](class_textserverextension.md)

**A fallback implementation of Bolu's text server, without support for BiDi and complex text layout.**

## Description

A fallback implementation of Bolu's text server. This fallback is faster than [TextServerAdvanced](class_textserveradvanced.md) for processing a lot of text, but it does not support BiDi and complex text layout.
		**Note:** This text server is not part of official Bolu binaries. If you want to use it, compile the engine with the option `module_text_server_fb_enabled=yes`. When building with [TextServerFallback](class_textserverfallback.md), consider also disabling [TextServerAdvanced](class_textserveradvanced.md) with `module_text_server_adv_enabled=no` to reduce binary size.
