# DirectionalLight2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Light2D](class_light2d.md)

**Directional 2D light from a distance.**

## Description

A directional light is a type of [Light2D](class_light2d.md) node that models an infinite number of parallel rays covering the entire scene. It is used for lights with strong intensity that are located far away from the scene (for example: to model sunlight or moonlight).
		Light is emitted in the +Y direction of the node's global basis. For an unrotated light, this means that the light is emitted downwards. The position of the node is ignored; only the basis is used to determine light direction.
		**Note:** [DirectionalLight2D](class_directionallight2d.md) does not support light cull masks (but it supports shadow cull masks). It will always light up 2D nodes, regardless of the 2D node's `CanvasItem.light_mask`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `height` | `0.0` |
| [float](class_float.md) | `max_distance` | `10000.0` |

## Property Descriptions

### `height` (`float`)

The height of the light. Used with 2D normal mapping. Ranges from 0 (parallel to the plane) to 1 (perpendicular to the plane).

### `max_distance` (`float`)

The maximum distance from the camera center objects can be before their shadows are culled (in pixels). Decreasing this value can prevent objects located outside the camera from casting shadows (while also improving performance). `Camera2D.zoom` is not taken into account by `max_distance`, which means that at higher zoom values, shadows will appear to fade out sooner when zooming onto a given point.
