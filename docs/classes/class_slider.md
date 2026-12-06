# Slider

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Range](class_range.md)

**Abstract base class for sliders.**

## Description

Abstract base class for sliders, used to adjust a value by moving a grabber along a horizontal or vertical axis. Sliders are [Range](class_range.md)-based controls.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `editable` | `true` |
| [int](class_int.md) | `focus_mode` | `2` |
| [bool](class_bool.md) | `scrollable` | `true` |
| [float](class_float.md) | `step` | `1.0` |
| [int](class_int.md) | `tick_count` | `0` |
| [bool](class_bool.md) | `ticks_on_borders` | `false` |
| [int](class_int.md) | `ticks_position` | `0` |

## Signals

- **`drag_ended(value_changed: bool)`** — Emitted when the grabber stops being dragged. If `value_changed` is `true`, `Range.value` is different from the value when the dragging was started.
- **`drag_started()`** — Emitted when the grabber starts being dragged. This is emitted before the corresponding `Range.value_changed` signal.

## Enumerations & Constants

- [TickPosition] `TICK_POSITION_BOTTOM_RIGHT = 0` — Places the ticks at the bottom of the [HSlider](class_hslider.md), or right of the [VSlider](class_vslider.md).
- [TickPosition] `TICK_POSITION_TOP_LEFT = 1` — Places the ticks at the top of the [HSlider](class_hslider.md), or left of the [VSlider](class_vslider.md).
- [TickPosition] `TICK_POSITION_BOTH = 2` — Places the ticks at the both sides of the slider.
- [TickPosition] `TICK_POSITION_CENTER = 3` — Places the ticks at the center of the slider.

## Property Descriptions

### `editable` (`bool`)

If `true`, the slider can be interacted with. If `false`, the value can be changed only by code.

### `scrollable` (`bool`)

If `true`, the value can be changed using the mouse wheel.

### `tick_count` (`int`)

Number of ticks displayed on the slider, including border ticks. Ticks are uniformly-distributed value markers.

### `ticks_on_borders` (`bool`)

If `true`, the slider will display ticks for minimum and maximum values.

### `ticks_position` (`int`)

Sets the position of the ticks. See `TickPosition` for details.
