# LightOccluder2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node2D](class_node2d.md)

**Occludes light cast by a Light2D, casting shadows.**

## Description

Occludes light cast by a Light2D, casting shadows. The LightOccluder2D must be provided with an [OccluderPolygon2D](class_occluderpolygon2d.md) in order for the shadow to be computed.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [OccluderPolygon2D](class_occluderpolygon2d.md) | `occluder` | `—` |
| [int](class_int.md) | `occluder_light_mask` | `1` |
| [bool](class_bool.md) | `sdf_collision` | `true` |

## Property Descriptions

### `occluder` (`OccluderPolygon2D`)

The [OccluderPolygon2D](class_occluderpolygon2d.md) used to compute the shadow.

### `occluder_light_mask` (`int`)

The LightOccluder2D's occluder light mask. The LightOccluder2D will cast shadows only from Light2D(s) that have the same light mask(s).

### `sdf_collision` (`bool`)

If enabled, the occluder will be part of a real-time generated signed distance field that can be used in custom shaders.
