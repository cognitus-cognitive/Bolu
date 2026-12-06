# NavigationPathQueryResult3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Represents the result of a 3D pathfinding query.**

## Description

This class stores the result of a 3D navigation path query from the [NavigationServer3D](class_navigationserver3d.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [PackedVector3Array](class_packedvector3array.md) | `path` | `PackedVector3Array()` |
| [float](class_float.md) | `path_length` | `0.0` |
| [PackedInt64Array](class_packedint64array.md) | `path_owner_ids` | `PackedInt64Array()` |
| `RID[]` | `path_rids` | `[]` |
| [PackedInt32Array](class_packedint32array.md) | `path_types` | `PackedInt32Array()` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `reset()` |

## Enumerations & Constants

- [PathSegmentType] `PATH_SEGMENT_TYPE_REGION = 0` — This segment of the path goes through a region.
- [PathSegmentType] `PATH_SEGMENT_TYPE_LINK = 1` — This segment of the path goes through a link.

## Property Descriptions

### `path` (`PackedVector3Array`)

The resulting path array from the navigation query. All path array positions are in global coordinates. Without customized query parameters this is the same path as returned by `NavigationServer3D.map_get_path`.

### `path_length` (`float`)

Returns the length of the path.

### `path_owner_ids` (`PackedInt64Array`)

The `ObjectID`s of the [Object](class_object.md)s which manage the regions and links each point of the path goes through.

### `path_rids` (`RID[]`)

The [RID](class_rid.md)s of the regions and links that each point of the path goes through.

### `path_types` (`PackedInt32Array`)

The type of navigation primitive (region or link) that each point of the path goes through.

## Method Descriptions

### `reset()`

Reset the result object to its initial state. This is useful to reuse the object across multiple queries.
