# RDPipelineDepthStencilState

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Pipeline depth/stencil state (used by [RenderingDevice](class_renderingdevice.md)).**

## Description

[RDPipelineDepthStencilState](class_rdpipelinedepthstencilstate.md) controls the way depth and stencil comparisons are performed when sampling those values using [RenderingDevice](class_renderingdevice.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `back_op_compare` | `7` |
| [int](class_int.md) | `back_op_compare_mask` | `0` |
| [int](class_int.md) | `back_op_depth_fail` | `1` |
| [int](class_int.md) | `back_op_fail` | `1` |
| [int](class_int.md) | `back_op_pass` | `1` |
| [int](class_int.md) | `back_op_reference` | `0` |
| [int](class_int.md) | `back_op_write_mask` | `0` |
| [int](class_int.md) | `depth_compare_operator` | `7` |
| [float](class_float.md) | `depth_range_max` | `0.0` |
| [float](class_float.md) | `depth_range_min` | `0.0` |
| [bool](class_bool.md) | `enable_depth_range` | `false` |
| [bool](class_bool.md) | `enable_depth_test` | `false` |
| [bool](class_bool.md) | `enable_depth_write` | `false` |
| [bool](class_bool.md) | `enable_stencil` | `false` |
| [int](class_int.md) | `front_op_compare` | `7` |
| [int](class_int.md) | `front_op_compare_mask` | `0` |
| [int](class_int.md) | `front_op_depth_fail` | `1` |
| [int](class_int.md) | `front_op_fail` | `1` |
| [int](class_int.md) | `front_op_pass` | `1` |
| [int](class_int.md) | `front_op_reference` | `0` |
| [int](class_int.md) | `front_op_write_mask` | `0` |

## Property Descriptions

### `back_op_compare` (`int`)

The method used for comparing the previous back stencil value and `back_op_reference`.

### `back_op_compare_mask` (`int`)

Selects which bits from the back stencil value will be compared.

### `back_op_depth_fail` (`int`)

The operation to perform on the stencil buffer for back pixels that pass the stencil test but fail the depth test.

### `back_op_fail` (`int`)

The operation to perform on the stencil buffer for back pixels that fail the stencil test.

### `back_op_pass` (`int`)

The operation to perform on the stencil buffer for back pixels that pass the stencil test.

### `back_op_reference` (`int`)

The value the previous back stencil value will be compared to.

### `back_op_write_mask` (`int`)

Selects which bits from the back stencil value will be changed.

### `depth_compare_operator` (`int`)

The method used for comparing the previous and current depth values.

### `depth_range_max` (`float`)

The maximum depth that returns `true` for `enable_depth_range`.

### `depth_range_min` (`float`)

The minimum depth that returns `true` for `enable_depth_range`.

### `enable_depth_range` (`bool`)

If `true`, each depth value will be tested to see if it is between `depth_range_min` and `depth_range_max`. If it is outside of these values, it is discarded.

### `enable_depth_test` (`bool`)

If `true`, enables depth testing which allows objects to be automatically occluded by other objects based on their depth. This also allows objects to be partially occluded by other objects. If `false`, objects will appear in the order they were drawn (like in Bolu's 2D renderer).

### `enable_depth_write` (`bool`)

If `true`, writes to the depth buffer whenever the depth test returns `true`. Only works when enable_depth_test is also `true`.

### `enable_stencil` (`bool`)

If `true`, enables stencil testing. There are separate stencil buffers for front-facing triangles and back-facing triangles. See properties that begin with "front_op" and properties with "back_op" for each.

### `front_op_compare` (`int`)

The method used for comparing the previous front stencil value and `front_op_reference`.

### `front_op_compare_mask` (`int`)

Selects which bits from the front stencil value will be compared.

### `front_op_depth_fail` (`int`)

The operation to perform on the stencil buffer for front pixels that pass the stencil test but fail the depth test.

### `front_op_fail` (`int`)

The operation to perform on the stencil buffer for front pixels that fail the stencil test.

### `front_op_pass` (`int`)

The operation to perform on the stencil buffer for front pixels that pass the stencil test.

### `front_op_reference` (`int`)

The value the previous front stencil value will be compared to.

### `front_op_write_mask` (`int`)

Selects which bits from the front stencil value will be changed.
