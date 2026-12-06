# Compositor

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Stores attributes used to customize how a Viewport is rendered.**

## Description

The compositor resource stores attributes used to customize how a [Viewport](class_viewport.md) is rendered.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| `CompositorEffect[]` | `compositor_effects` | `[]` |

## Property Descriptions

### `compositor_effects` (`CompositorEffect[]`)

The custom [CompositorEffect](class_compositoreffect.md)s that are applied during rendering of viewports using this compositor.
