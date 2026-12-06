# OccluderPolygon2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Defines a 2D polygon for LightOccluder2D.**

## Description

Editor facility that helps you draw a 2D polygon used as resource for [LightOccluder2D](class_lightoccluder2d.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `closed` | `true` |
| [int](class_int.md) | `cull_mode` | `0` |
| [PackedVector2Array](class_packedvector2array.md) | `polygon` | `PackedVector2Array()` |

## Enumerations & Constants

- [CullMode] `CULL_DISABLED = 0` — Culling is disabled. See `cull_mode`.
- [CullMode] `CULL_CLOCKWISE = 1` — Culling is performed in the clockwise direction. See `cull_mode`.
- [CullMode] `CULL_COUNTER_CLOCKWISE = 2` — Culling is performed in the counterclockwise direction. See `cull_mode`.

## Property Descriptions

### `closed` (`bool`)

If `true`, closes the polygon. A closed OccluderPolygon2D occludes the light coming from any direction. An opened OccluderPolygon2D occludes the light only at its outline's direction.

### `cull_mode` (`int`)

The culling mode to use.

### `polygon` (`PackedVector2Array`)

A [Vector2](class_vector2.md) array with the index for polygon's vertices positions.
