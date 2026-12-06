# OpenXRHapticVibration

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [OpenXRHapticBase](class_openxrhapticbase.md)

**Vibration haptic feedback.**

## Description

This haptic feedback resource makes it possible to define a vibration based haptic feedback pulse that can be triggered through actions in the OpenXR action map.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `amplitude` | `1.0` |
| [int](class_int.md) | `duration` | `-1` |
| [float](class_float.md) | `frequency` | `0.0` |

## Property Descriptions

### `amplitude` (`float`)

The amplitude of the pulse between `0.0` and `1.0`.

### `duration` (`int`)

The duration of the pulse in nanoseconds. Use `-1` for a minimum duration pulse for the current XR runtime.

### `frequency` (`float`)

The frequency of the pulse in Hz. `0.0` will let the XR runtime chose an optimal frequency for the device used.
