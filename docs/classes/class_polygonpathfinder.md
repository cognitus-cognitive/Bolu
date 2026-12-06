# PolygonPathFinder

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

## Methods

| Return | Signature |
| :--- | :--- |
| [PackedVector2Array](class_packedvector2array.md) | `find_path(from: Vector2, to: Vector2)` |
| [Rect2](class_rect2.md) | `get_bounds() const` |
| [Vector2](class_vector2.md) | `get_closest_point(point: Vector2) const` |
| [PackedVector2Array](class_packedvector2array.md) | `get_intersections(from: Vector2, to: Vector2) const` |
| [float](class_float.md) | `get_point_penalty(idx: int) const` |
| [bool](class_bool.md) | `is_point_inside(point: Vector2) const` |
| `void` | `set_point_penalty(idx: int, penalty: float)` |
| `void` | `setup(points: PackedVector2Array, connections: PackedInt32Array)` |

## Method Descriptions

### `is_point_inside(point: Vector2) const`

Returns `true` if `point` falls inside the polygon area.
				

```gdscript
var polygon_path_finder = PolygonPathFinder.new()
				var points = [Vector2(0.0, 0.0), Vector2(1.0, 0.0), Vector2(0.0, 1.0)]
				var connections = [0, 1, 1, 2, 2, 0]
				polygon_path_finder.setup(points, connections)
				print(polygon_path_finder.is_point_inside(Vector2(0.2, 0.2))) # Prints true
				print(polygon_path_finder.is_point_inside(Vector2(1.0, 1.0))) # Prints false
```

				
```csharp
var polygonPathFinder = new PolygonPathFinder();
				Vector2[] points =
				[
					new Vector2(0.0f, 0.0f),
					new Vector2(1.0f, 0.0f),
					new Vector2(0.0f, 1.0f)
				];
				int[] connections = [0, 1, 1, 2, 2, 0];
				polygonPathFinder.Setup(points, connections);
				GD.Print(polygonPathFinder.IsPointInside(new Vector2(0.2f, 0.2f))); // Prints True
				GD.Print(polygonPathFinder.IsPointInside(new Vector2(1.0f, 1.0f))); // Prints False
```

### `setup(points: PackedVector2Array, connections: PackedInt32Array)`

Sets up [PolygonPathFinder](class_polygonpathfinder.md) with an array of points that define the vertices of the polygon, and an array of indices that determine the edges of the polygon.
				The length of `connections` must be even, returns an error if odd.
				

```gdscript
var polygon_path_finder = PolygonPathFinder.new()
				var points = [Vector2(0.0, 0.0), Vector2(1.0, 0.0), Vector2(0.0, 1.0)]
				var connections = [0, 1, 1, 2, 2, 0]
				polygon_path_finder.setup(points, connections)
```

				
```csharp
var polygonPathFinder = new PolygonPathFinder();
				Vector2[] points =
				[
					new Vector2(0.0f, 0.0f),
					new Vector2(1.0f, 0.0f),
					new Vector2(0.0f, 1.0f)
				];
				int[] connections = [0, 1, 1, 2, 2, 0];
				polygonPathFinder.Setup(points, connections);
```
