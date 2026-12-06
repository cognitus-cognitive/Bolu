# OpenXRAnalogThresholdModifier

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [OpenXRActionBindingModifier](class_openxractionbindingmodifier.md)

**The analog threshold binding modifier can modify a float input to a boolean input with specified thresholds.**

## Description

The analog threshold binding modifier can modify a float input to a boolean input with specified thresholds.
		See `XR_VALVE_analog_threshold`(https://registry.khronos.org/OpenXR/specs/1.1/html/xrspec.html#XR_VALVE_analog_threshold) for in-depth details.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [OpenXRHapticBase](class_openxrhapticbase.md) | `off_haptic` | `—` |
| [float](class_float.md) | `off_threshold` | `0.4` |
| [OpenXRHapticBase](class_openxrhapticbase.md) | `on_haptic` | `—` |
| [float](class_float.md) | `on_threshold` | `0.6` |

## Property Descriptions

### `off_haptic` (`OpenXRHapticBase`)

Haptic pulse to emit when the user releases the input.

### `off_threshold` (`float`)

When our input value falls below this, our output becomes `false`.

### `on_haptic` (`OpenXRHapticBase`)

Haptic pulse to emit when the user presses the input.

### `on_threshold` (`float`)

When our input value is equal or larger than this value, our output becomes `true`. It stays `true` until it falls under the `off_threshold` value.
