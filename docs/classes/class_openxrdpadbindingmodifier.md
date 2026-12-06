# OpenXRDpadBindingModifier

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [OpenXRIPBindingModifier](class_openxripbindingmodifier.md)

**The DPad binding modifier converts an axis input to a dpad output.**

## Description

The DPad binding modifier converts an axis input to a dpad output, emulating a DPad. New input paths for each dpad direction will be added to the interaction profile. When bound to actions the DPad emulation will be activated. You should **not** combine dpad inputs with normal inputs in the same action set for the same control, this will result in an error being returned when suggested bindings are submitted to OpenXR.
		See `XR_EXT_dpad_binding`(https://registry.khronos.org/OpenXR/specs/1.1/html/xrspec.html#XR_EXT_dpad_binding) for in-depth details.
		**Note:** If the DPad binding modifier extension is enabled, all dpad binding paths will be available in the action map. Adding the modifier to an interaction profile allows you to further customize the behavior.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [OpenXRActionSet](class_openxractionset.md) | `action_set` | `—` |
| [float](class_float.md) | `center_region` | `0.1` |
| [String](class_string.md) | `input_path` | `""` |
| [bool](class_bool.md) | `is_sticky` | `false` |
| [OpenXRHapticBase](class_openxrhapticbase.md) | `off_haptic` | `—` |
| [OpenXRHapticBase](class_openxrhapticbase.md) | `on_haptic` | `—` |
| [float](class_float.md) | `threshold` | `0.6` |
| [float](class_float.md) | `threshold_released` | `0.4` |
| [float](class_float.md) | `wedge_angle` | `1.5707964` |

## Property Descriptions

### `action_set` (`OpenXRActionSet`)

Action set for which this dpad binding modifier is active.

### `center_region` (`float`)

Center region in which our center position of our dpad return `true`.

### `input_path` (`String`)

Input path for this dpad binding modifier.

### `is_sticky` (`bool`)

If `false`, when the joystick enters a new dpad zone this becomes `true`.
			If `true`, when the joystick remains in active dpad zone, this remains `true` even if we overlap with another zone.

### `off_haptic` (`OpenXRHapticBase`)

Haptic pulse to emit when the user releases the input.

### `on_haptic` (`OpenXRHapticBase`)

Haptic pulse to emit when the user presses the input.

### `threshold` (`float`)

When our input value is equal or larger than this value, our dpad in that direction becomes `true`. It stays `true` until it falls under the `threshold_released` value.

### `threshold_released` (`float`)

When our input value falls below this, our output becomes `false`.

### `wedge_angle` (`float`)

The angle of each wedge that identifies the 4 directions of the emulated dpad.
