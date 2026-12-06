# @GlobalScope

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Global scope constants and functions.**

## Description

A list of global scope enumerated constants and built-in functions. This is all that resides in the globals, constants regarding error codes, keycodes, property hints, etc.
		Singletons are also documented here, since they can be accessed from anywhere.
		For the entries that can only be accessed from scripts written in GDScript, see [@GDScript](class_@gdscript.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [AccessibilityServer](class_accessibilityserver.md) | `AccessibilityServer` | `—` |
| [AudioServer](class_audioserver.md) | `AudioServer` | `—` |
| [CameraServer](class_cameraserver.md) | `CameraServer` | `—` |
| [ClassDB](class_classdb.md) | `ClassDB` | `—` |
| [DisplayServer](class_displayserver.md) | `DisplayServer` | `—` |
| [EditorInterface](class_editorinterface.md) | `EditorInterface` | `—` |
| [Engine](class_engine.md) | `Engine` | `—` |
| [EngineDebugger](class_enginedebugger.md) | `EngineDebugger` | `—` |
| [GDExtensionManager](class_gdextensionmanager.md) | `GDExtensionManager` | `—` |
| [GDScriptLanguageProtocol](class_gdscriptlanguageprotocol.md) | `GDScriptLanguageProtocol` | `—` |
| [Geometry2D](class_geometry2d.md) | `Geometry2D` | `—` |
| [Geometry3D](class_geometry3d.md) | `Geometry3D` | `—` |
| [IP](class_ip.md) | `IP` | `—` |
| [Input](class_input.md) | `Input` | `—` |
| [InputMap](class_inputmap.md) | `InputMap` | `—` |
| [JavaClassWrapper](class_javaclasswrapper.md) | `JavaClassWrapper` | `—` |
| [JavaScriptBridge](class_javascriptbridge.md) | `JavaScriptBridge` | `—` |
| [Marshalls](class_marshalls.md) | `Marshalls` | `—` |
| [NativeMenu](class_nativemenu.md) | `NativeMenu` | `—` |
| [NavigationMeshGenerator](class_navigationmeshgenerator.md) | `NavigationMeshGenerator` | `—` |
| [NavigationServer2D](class_navigationserver2d.md) | `NavigationServer2D` | `—` |
| [NavigationServer2DManager](class_navigationserver2dmanager.md) | `NavigationServer2DManager` | `—` |
| [NavigationServer3D](class_navigationserver3d.md) | `NavigationServer3D` | `—` |
| [NavigationServer3DManager](class_navigationserver3dmanager.md) | `NavigationServer3DManager` | `—` |
| [OS](class_os.md) | `OS` | `—` |
| [Performance](class_performance.md) | `Performance` | `—` |
| [PhysicsServer2D](class_physicsserver2d.md) | `PhysicsServer2D` | `—` |
| [PhysicsServer2DManager](class_physicsserver2dmanager.md) | `PhysicsServer2DManager` | `—` |
| [PhysicsServer3D](class_physicsserver3d.md) | `PhysicsServer3D` | `—` |
| [PhysicsServer3DManager](class_physicsserver3dmanager.md) | `PhysicsServer3DManager` | `—` |
| [ProjectSettings](class_projectsettings.md) | `ProjectSettings` | `—` |
| [RenderingServer](class_renderingserver.md) | `RenderingServer` | `—` |
| [ResourceLoader](class_resourceloader.md) | `ResourceLoader` | `—` |
| [ResourceSaver](class_resourcesaver.md) | `ResourceSaver` | `—` |
| [ResourceUID](class_resourceuid.md) | `ResourceUID` | `—` |
| [TextServerManager](class_textservermanager.md) | `TextServerManager` | `—` |
| [ThemeDB](class_themedb.md) | `ThemeDB` | `—` |
| [Time](class_time.md) | `Time` | `—` |
| [TranslationServer](class_translationserver.md) | `TranslationServer` | `—` |
| [WorkerThreadPool](class_workerthreadpool.md) | `WorkerThreadPool` | `—` |
| [XRServer](class_xrserver.md) | `XRServer` | `—` |

## Methods

| Return | Signature |
| :--- | :--- |
| [Variant](class_variant.md) | `abs(x: Variant)` |
| [float](class_float.md) | `absf(x: float)` |
| [int](class_int.md) | `absi(x: int)` |
| [float](class_float.md) | `acos(x: float)` |
| [float](class_float.md) | `acosh(x: float)` |
| [float](class_float.md) | `angle_difference(from: float, to: float)` |
| [float](class_float.md) | `asin(x: float)` |
| [float](class_float.md) | `asinh(x: float)` |
| [float](class_float.md) | `atan(x: float)` |
| [float](class_float.md) | `atan2(y: float, x: float)` |
| [float](class_float.md) | `atanh(x: float)` |
| [float](class_float.md) | `bezier_derivative(start: float, control_1: float, control_2: float, end: float, t: float)` |
| [float](class_float.md) | `bezier_interpolate(start: float, control_1: float, control_2: float, end: float, t: float)` |
| [Variant](class_variant.md) | `bytes_to_var(bytes: PackedByteArray)` |
| [Variant](class_variant.md) | `bytes_to_var_with_objects(bytes: PackedByteArray)` |
| [Variant](class_variant.md) | `ceil(x: Variant)` |
| [float](class_float.md) | `ceilf(x: float)` |
| [int](class_int.md) | `ceili(x: float)` |
| [Variant](class_variant.md) | `clamp(value: Variant, min: Variant, max: Variant)` |
| [float](class_float.md) | `clampf(value: float, min: float, max: float)` |
| [int](class_int.md) | `clampi(value: int, min: int, max: int)` |
| [float](class_float.md) | `cos(angle_rad: float)` |
| [float](class_float.md) | `cosh(x: float)` |
| [float](class_float.md) | `cubic_interpolate(from: float, to: float, pre: float, post: float, weight: float)` |
| [float](class_float.md) | `cubic_interpolate_angle(from: float, to: float, pre: float, post: float, weight: float)` |
| [float](class_float.md) | `cubic_interpolate_angle_in_time(from: float, to: float, pre: float, post: float, weight: float, to_t: float, pre_t: float, post_t: float)` |
| [float](class_float.md) | `cubic_interpolate_in_time(from: float, to: float, pre: float, post: float, weight: float, to_t: float, pre_t: float, post_t: float)` |
| [float](class_float.md) | `db_to_linear(db: float)` |
| [float](class_float.md) | `deg_to_rad(deg: float)` |
| [float](class_float.md) | `ease(x: float, curve: float)` |
| [String](class_string.md) | `error_string(error: int)` |
| [float](class_float.md) | `exp(x: float)` |
| [Variant](class_variant.md) | `floor(x: Variant)` |
| [float](class_float.md) | `floorf(x: float)` |
| [int](class_int.md) | `floori(x: float)` |
| [float](class_float.md) | `fmod(x: float, y: float)` |
| [float](class_float.md) | `fposmod(x: float, y: float)` |
| [int](class_int.md) | `hash(variable: Variant)` |
| [Object](class_object.md) | `instance_from_id(instance_id: int)` |
| [float](class_float.md) | `inverse_lerp(from: float, to: float, weight: float)` |
| [bool](class_bool.md) | `is_equal_approx(a: float, b: float)` |
| [bool](class_bool.md) | `is_finite(x: float)` |
| [bool](class_bool.md) | `is_inf(x: float)` |
| [bool](class_bool.md) | `is_instance_id_valid(id: int)` |
| [bool](class_bool.md) | `is_instance_valid(instance: Variant)` |
| [bool](class_bool.md) | `is_nan(x: float)` |
| [bool](class_bool.md) | `is_same(a: Variant, b: Variant)` |
| [bool](class_bool.md) | `is_zero_approx(x: float)` |
| [Variant](class_variant.md) | `lerp(from: Variant, to: Variant, weight: Variant)` |
| [float](class_float.md) | `lerp_angle(from: float, to: float, weight: float)` |
| [float](class_float.md) | `lerpf(from: float, to: float, weight: float)` |
| [float](class_float.md) | `linear_to_db(lin: float)` |
| [float](class_float.md) | `log(x: float)` |
| [Variant](class_variant.md) | `max() vararg` |
| [float](class_float.md) | `maxf(a: float, b: float)` |
| [int](class_int.md) | `maxi(a: int, b: int)` |
| [Variant](class_variant.md) | `min() vararg` |
| [float](class_float.md) | `minf(a: float, b: float)` |
| [int](class_int.md) | `mini(a: int, b: int)` |
| [float](class_float.md) | `move_toward(from: float, to: float, delta: float)` |
| [int](class_int.md) | `nearest_po2(value: int)` |
| [float](class_float.md) | `pingpong(value: float, length: float)` |
| [int](class_int.md) | `posmod(x: int, y: int)` |
| [float](class_float.md) | `pow(base: float, exp: float)` |
| `void` | `print() vararg` |
| `void` | `print_rich() vararg` |
| `void` | `print_verbose() vararg` |
| `void` | `printerr() vararg` |
| `void` | `printraw() vararg` |
| `void` | `prints() vararg` |
| `void` | `printt() vararg` |
| `void` | `push_error() vararg` |
| `void` | `push_warning() vararg` |
| [float](class_float.md) | `rad_to_deg(rad: float)` |
| [PackedInt64Array](class_packedint64array.md) | `rand_from_seed(seed: int)` |
| [float](class_float.md) | `randf()` |
| [float](class_float.md) | `randf_range(from: float, to: float)` |
| [float](class_float.md) | `randfn(mean: float, deviation: float)` |
| [int](class_int.md) | `randi()` |
| [int](class_int.md) | `randi_range(from: int, to: int)` |
| `void` | `randomize()` |
| [float](class_float.md) | `remap(value: float, istart: float, istop: float, ostart: float, ostop: float)` |
| [int](class_int.md) | `rid_allocate_id()` |
| [RID](class_rid.md) | `rid_from_int64(base: int)` |
| [float](class_float.md) | `rotate_toward(from: float, to: float, delta: float)` |
| [Variant](class_variant.md) | `round(x: Variant)` |
| [float](class_float.md) | `roundf(x: float)` |
| [int](class_int.md) | `roundi(x: float)` |
| `void` | `seed(base: int)` |
| [Variant](class_variant.md) | `sign(x: Variant)` |
| [float](class_float.md) | `signf(x: float)` |
| [int](class_int.md) | `signi(x: int)` |
| [float](class_float.md) | `sin(angle_rad: float)` |
| [float](class_float.md) | `sinh(x: float)` |
| [float](class_float.md) | `smoothstep(from: float, to: float, x: float)` |
| [Variant](class_variant.md) | `snapped(x: Variant, step: Variant)` |
| [float](class_float.md) | `snappedf(x: float, step: float)` |
| [int](class_int.md) | `snappedi(x: float, step: int)` |
| [float](class_float.md) | `sqrt(x: float)` |
| [int](class_int.md) | `step_decimals(x: float)` |
| [String](class_string.md) | `str() vararg` |
| [Variant](class_variant.md) | `str_to_var(string: String)` |
| [float](class_float.md) | `tan(angle_rad: float)` |
| [float](class_float.md) | `tanh(x: float)` |
| [Variant](class_variant.md) | `type_convert(variant: Variant, type: int)` |
| [String](class_string.md) | `type_string(type: int)` |
| [int](class_int.md) | `typeof(variable: Variant)` |
| [PackedByteArray](class_packedbytearray.md) | `var_to_bytes(variable: Variant)` |
| [PackedByteArray](class_packedbytearray.md) | `var_to_bytes_with_objects(variable: Variant)` |
| [String](class_string.md) | `var_to_str(variable: Variant)` |
| [Variant](class_variant.md) | `weakref(obj: Variant)` |
| [Variant](class_variant.md) | `wrap(value: Variant, min: Variant, max: Variant)` |
| [float](class_float.md) | `wrapf(value: float, min: float, max: float)` |
| [int](class_int.md) | `wrapi(value: int, min: int, max: int)` |

## Enumerations & Constants

- [Side] `SIDE_LEFT = 0` — Left side, usually used for [Control](class_control.md) or [StyleBox](class_stylebox.md)-derived classes.
- [Side] `SIDE_TOP = 1` — Top side, usually used for [Control](class_control.md) or [StyleBox](class_stylebox.md)-derived classes.
- [Side] `SIDE_RIGHT = 2` — Right side, usually used for [Control](class_control.md) or [StyleBox](class_stylebox.md)-derived classes.
- [Side] `SIDE_BOTTOM = 3` — Bottom side, usually used for [Control](class_control.md) or [StyleBox](class_stylebox.md)-derived classes.
- [Corner] `CORNER_TOP_LEFT = 0` — Top-left corner.
- [Corner] `CORNER_TOP_RIGHT = 1` — Top-right corner.
- [Corner] `CORNER_BOTTOM_RIGHT = 2` — Bottom-right corner.
- [Corner] `CORNER_BOTTOM_LEFT = 3` — Bottom-left corner.
- [Orientation] `VERTICAL = 1` — General vertical alignment, usually used for [Separator](class_separator.md), [ScrollBar](class_scrollbar.md), [Slider](class_slider.md), etc.
- [Orientation] `HORIZONTAL = 0` — General horizontal alignment, usually used for [Separator](class_separator.md), [ScrollBar](class_scrollbar.md), [Slider](class_slider.md), etc.
- [ClockDirection] `CLOCKWISE = 0` — Clockwise rotation. Used by some methods (e.g. `Image.rotate_90`).
- [ClockDirection] `COUNTERCLOCKWISE = 1` — Counter-clockwise rotation. Used by some methods (e.g. `Image.rotate_90`).
- [HorizontalAlignment] `HORIZONTAL_ALIGNMENT_LEFT = 0` — Horizontal left alignment, usually for text-derived classes.
- [HorizontalAlignment] `HORIZONTAL_ALIGNMENT_CENTER = 1` — Horizontal center alignment, usually for text-derived classes.
- [HorizontalAlignment] `HORIZONTAL_ALIGNMENT_RIGHT = 2` — Horizontal right alignment, usually for text-derived classes.
- [HorizontalAlignment] `HORIZONTAL_ALIGNMENT_FILL = 3` — Expand row to fit width, usually for text-derived classes.
- [VerticalAlignment] `VERTICAL_ALIGNMENT_TOP = 0` — Vertical top alignment, usually for text-derived classes.
- [VerticalAlignment] `VERTICAL_ALIGNMENT_CENTER = 1` — Vertical center alignment, usually for text-derived classes.
- [VerticalAlignment] `VERTICAL_ALIGNMENT_BOTTOM = 2` — Vertical bottom alignment, usually for text-derived classes.
- [VerticalAlignment] `VERTICAL_ALIGNMENT_FILL = 3` — Expand rows to fit height, usually for text-derived classes.
- [InlineAlignment] `INLINE_ALIGNMENT_TOP_TO = 0` — Aligns the top of the inline object (e.g. image, table) to the position of the text specified by `INLINE_ALIGNMENT_TO_*` constant.
- [InlineAlignment] `INLINE_ALIGNMENT_CENTER_TO = 1` — Aligns the center of the inline object (e.g. image, table) to the position of the text specified by `INLINE_ALIGNMENT_TO_*` constant.
- [InlineAlignment] `INLINE_ALIGNMENT_BASELINE_TO = 3` — Aligns the baseline (user defined) of the inline object (e.g. image, table) to the position of the text specified by `INLINE_ALIGNMENT_TO_*` constant.
- [InlineAlignment] `INLINE_ALIGNMENT_BOTTOM_TO = 2` — Aligns the bottom of the inline object (e.g. image, table) to the position of the text specified by `INLINE_ALIGNMENT_TO_*` constant.
- [InlineAlignment] `INLINE_ALIGNMENT_TO_TOP = 0` — Aligns the position of the inline object (e.g. image, table) specified by `INLINE_ALIGNMENT_*_TO` constant to the top of the text.
- [InlineAlignment] `INLINE_ALIGNMENT_TO_CENTER = 4` — Aligns the position of the inline object (e.g. image, table) specified by `INLINE_ALIGNMENT_*_TO` constant to the center of the text.
- [InlineAlignment] `INLINE_ALIGNMENT_TO_BASELINE = 8` — Aligns the position of the inline object (e.g. image, table) specified by `INLINE_ALIGNMENT_*_TO` constant to the baseline of the text.
- [InlineAlignment] `INLINE_ALIGNMENT_TO_BOTTOM = 12` — Aligns inline object (e.g. image, table) to the bottom of the text.
- [InlineAlignment] `INLINE_ALIGNMENT_TOP = 0` — Aligns top of the inline object (e.g. image, table) to the top of the text. Equivalent to `INLINE_ALIGNMENT_TOP_TO | INLINE_ALIGNMENT_TO_TOP`.
- [InlineAlignment] `INLINE_ALIGNMENT_CENTER = 5` — Aligns center of the inline object (e.g. image, table) to the center of the text. Equivalent to `INLINE_ALIGNMENT_CENTER_TO | INLINE_ALIGNMENT_TO_CENTER`.
- [InlineAlignment] `INLINE_ALIGNMENT_BOTTOM = 14` — Aligns bottom of the inline object (e.g. image, table) to the bottom of the text. Equivalent to `INLINE_ALIGNMENT_BOTTOM_TO | INLINE_ALIGNMENT_TO_BOTTOM`.
- [InlineAlignment] `INLINE_ALIGNMENT_IMAGE_MASK = 3` — A bit mask for `INLINE_ALIGNMENT_*_TO` alignment constants.
- [InlineAlignment] `INLINE_ALIGNMENT_TEXT_MASK = 12` — A bit mask for `INLINE_ALIGNMENT_TO_*` alignment constants.
- [EulerOrder] `EULER_ORDER_XYZ = 0` — Specifies that Euler angles should be in intrinsic XYZ order. When composing, the rotations happen around the local X, Y, and Z axes, in that order. When decomposing, the order is reversed, first Z, then Y, and X last.
- [EulerOrder] `EULER_ORDER_XZY = 1` — Specifies that Euler angles should be in intrinsic XZY order. When composing, the rotations happen around the local X, Z, and Y axes, in that order. When decomposing, the order is reversed, first Y, then Z, and X last.
- [EulerOrder] `EULER_ORDER_YXZ = 2` — Specifies that Euler angles should be in intrinsic YXZ order. When composing, the rotations happen around the local Y, X, and Z axes, in that order. When decomposing, the order is reversed, first Z, then X, and Y last.
- [EulerOrder] `EULER_ORDER_YZX = 3` — Specifies that Euler angles should be in intrinsic YZX order. When composing, the rotations happen around the local Y, Z, and X axes, in that order. When decomposing, the order is reversed, first X, then Z, and Y last.
- [EulerOrder] `EULER_ORDER_ZXY = 4` — Specifies that Euler angles should be in intrinsic ZXY order. When composing, the rotations happen around the local Z, X, and Y axes, in that order. When decomposing, the order is reversed, first Y, then X, and Z last.
- [EulerOrder] `EULER_ORDER_ZYX = 5` — Specifies that Euler angles should be in intrinsic ZYX order. When composing, the rotations happen around the local Z, Y, and X axes, in that order. When decomposing, the order is reversed, first X, then Y, and Z last.
- [Key] `KEY_NONE = 0` — Enum value which doesn't correspond to any key. This is used to initialize `Key` properties with a generic state.
- [Key] `KEY_SPECIAL = 4194304` — Keycodes with this bit applied are non-printable.
- [Key] `KEY_ESCAPE = 4194305` — Escape key.
- [Key] `KEY_TAB = 4194306` — Tab key.
- [Key] `KEY_BACKTAB = 4194307` — Shift + Tab key.
- [Key] `KEY_BACKSPACE = 4194308` — Backspace key.
- [Key] `KEY_ENTER = 4194309` — Return key (on the main keyboard).
- [Key] `KEY_KP_ENTER = 4194310` — Enter key on the numeric keypad.
- [Key] `KEY_INSERT = 4194311` — Insert key.
- [Key] `KEY_DELETE = 4194312` — Delete key.
- [Key] `KEY_PAUSE = 4194313` — Pause key.
- [Key] `KEY_PRINT = 4194314` — Print Screen key.
- [Key] `KEY_SYSREQ = 4194315` — System Request key.
- [Key] `KEY_CLEAR = 4194316` — Clear key.
- [Key] `KEY_HOME = 4194317` — Home key.
- [Key] `KEY_END = 4194318` — End key.
- [Key] `KEY_LEFT = 4194319` — Left arrow key.
- [Key] `KEY_UP = 4194320` — Up arrow key.
- [Key] `KEY_RIGHT = 4194321` — Right arrow key.
- [Key] `KEY_DOWN = 4194322` — Down arrow key.
- [Key] `KEY_PAGEUP = 4194323` — Page Up key.
- [Key] `KEY_PAGEDOWN = 4194324` — Page Down key.
- [Key] `KEY_SHIFT = 4194325` — Shift key.
- [Key] `KEY_CTRL = 4194326` — Control key.
- [Key] `KEY_META = 4194327` — Meta key.
- [Key] `KEY_ALT = 4194328` — Alt key.
- [Key] `KEY_CAPSLOCK = 4194329` — Caps Lock key.
- [Key] `KEY_NUMLOCK = 4194330` — Num Lock key.
- [Key] `KEY_SCROLLLOCK = 4194331` — Scroll Lock key.
- [Key] `KEY_F1 = 4194332` — F1 key.
- [Key] `KEY_F2 = 4194333` — F2 key.
- [Key] `KEY_F3 = 4194334` — F3 key.
- [Key] `KEY_F4 = 4194335` — F4 key.
- [Key] `KEY_F5 = 4194336` — F5 key.
- [Key] `KEY_F6 = 4194337` — F6 key.
- [Key] `KEY_F7 = 4194338` — F7 key.
- [Key] `KEY_F8 = 4194339` — F8 key.
- [Key] `KEY_F9 = 4194340` — F9 key.
- [Key] `KEY_F10 = 4194341` — F10 key.
- [Key] `KEY_F11 = 4194342` — F11 key.
- [Key] `KEY_F12 = 4194343` — F12 key.
- [Key] `KEY_F13 = 4194344` — F13 key.
- [Key] `KEY_F14 = 4194345` — F14 key.
- [Key] `KEY_F15 = 4194346` — F15 key.
- [Key] `KEY_F16 = 4194347` — F16 key.
- [Key] `KEY_F17 = 4194348` — F17 key.
- [Key] `KEY_F18 = 4194349` — F18 key.
- [Key] `KEY_F19 = 4194350` — F19 key.
- [Key] `KEY_F20 = 4194351` — F20 key.
- [Key] `KEY_F21 = 4194352` — F21 key.
- [Key] `KEY_F22 = 4194353` — F22 key.
- [Key] `KEY_F23 = 4194354` — F23 key.
- [Key] `KEY_F24 = 4194355` — F24 key.
- [Key] `KEY_F25 = 4194356` — F25 key. Only supported on macOS and Linux due to a Windows limitation.
- [Key] `KEY_F26 = 4194357` — F26 key. Only supported on macOS and Linux due to a Windows limitation.
- [Key] `KEY_F27 = 4194358` — F27 key. Only supported on macOS and Linux due to a Windows limitation.
- [Key] `KEY_F28 = 4194359` — F28 key. Only supported on macOS and Linux due to a Windows limitation.
- [Key] `KEY_F29 = 4194360` — F29 key. Only supported on macOS and Linux due to a Windows limitation.
- [Key] `KEY_F30 = 4194361` — F30 key. Only supported on macOS and Linux due to a Windows limitation.
- [Key] `KEY_F31 = 4194362` — F31 key. Only supported on macOS and Linux due to a Windows limitation.
- [Key] `KEY_F32 = 4194363` — F32 key. Only supported on macOS and Linux due to a Windows limitation.
- [Key] `KEY_F33 = 4194364` — F33 key. Only supported on macOS and Linux due to a Windows limitation.
- [Key] `KEY_F34 = 4194365` — F34 key. Only supported on macOS and Linux due to a Windows limitation.
- [Key] `KEY_F35 = 4194366` — F35 key. Only supported on macOS and Linux due to a Windows limitation.
- [Key] `KEY_KP_MULTIPLY = 4194433` — Multiply (*) key on the numeric keypad.
- [Key] `KEY_KP_DIVIDE = 4194434` — Divide (/) key on the numeric keypad.
- [Key] `KEY_KP_SUBTRACT = 4194435` — Subtract (-) key on the numeric keypad.
- [Key] `KEY_KP_PERIOD = 4194436` — Period (.) key on the numeric keypad.
- [Key] `KEY_KP_ADD = 4194437` — Add (+) key on the numeric keypad.
- [Key] `KEY_KP_0 = 4194438` — Number 0 on the numeric keypad.
- [Key] `KEY_KP_1 = 4194439` — Number 1 on the numeric keypad.
- [Key] `KEY_KP_2 = 4194440` — Number 2 on the numeric keypad.
- [Key] `KEY_KP_3 = 4194441` — Number 3 on the numeric keypad.
- [Key] `KEY_KP_4 = 4194442` — Number 4 on the numeric keypad.
- [Key] `KEY_KP_5 = 4194443` — Number 5 on the numeric keypad.
- [Key] `KEY_KP_6 = 4194444` — Number 6 on the numeric keypad.
- [Key] `KEY_KP_7 = 4194445` — Number 7 on the numeric keypad.
- [Key] `KEY_KP_8 = 4194446` — Number 8 on the numeric keypad.
- [Key] `KEY_KP_9 = 4194447` — Number 9 on the numeric keypad.
- [Key] `KEY_MENU = 4194370` — Context menu key.
- [Key] `KEY_HYPER = 4194371` — Hyper key. (On Linux/X11 only).

## Property Descriptions

### `AccessibilityServer` (`AccessibilityServer`)

The [AccessibilityServer](class_accessibilityserver.md) singleton.

### `AudioServer` (`AudioServer`)

The [AudioServer](class_audioserver.md) singleton.

### `CameraServer` (`CameraServer`)

The [CameraServer](class_cameraserver.md) singleton.

### `ClassDB` (`ClassDB`)

The [ClassDB](class_classdb.md) singleton.

### `DisplayServer` (`DisplayServer`)

The [DisplayServer](class_displayserver.md) singleton.

### `EditorInterface` (`EditorInterface`)

The [EditorInterface](class_editorinterface.md) singleton.
			**Note:** Only available in editor builds.

### `Engine` (`Engine`)

The [Engine](class_engine.md) singleton.

### `EngineDebugger` (`EngineDebugger`)

The [EngineDebugger](class_enginedebugger.md) singleton.

### `GDExtensionManager` (`GDExtensionManager`)

The [GDExtensionManager](class_gdextensionmanager.md) singleton.

### `GDScriptLanguageProtocol` (`GDScriptLanguageProtocol`)

The [GDScriptLanguageProtocol](class_gdscriptlanguageprotocol.md) singleton.
			**Note:** Only available in editor builds.

### `Geometry2D` (`Geometry2D`)

The [Geometry2D](class_geometry2d.md) singleton.

### `Geometry3D` (`Geometry3D`)

The [Geometry3D](class_geometry3d.md) singleton.

### `IP` (`IP`)

The [IP](class_ip.md) singleton.

### `Input` (`Input`)

The [Input](class_input.md) singleton.

### `InputMap` (`InputMap`)

The [InputMap](class_inputmap.md) singleton.

### `JavaClassWrapper` (`JavaClassWrapper`)

The [JavaClassWrapper](class_javaclasswrapper.md) singleton.
			**Note:** Only implemented on Android.

### `JavaScriptBridge` (`JavaScriptBridge`)

The [JavaScriptBridge](class_javascriptbridge.md) singleton.
			**Note:** Only implemented on the Web platform.

### `Marshalls` (`Marshalls`)

The [Marshalls](class_marshalls.md) singleton.

### `NativeMenu` (`NativeMenu`)

The [NativeMenu](class_nativemenu.md) singleton.
			**Note:** Only implemented on macOS.

### `NavigationMeshGenerator` (`NavigationMeshGenerator`)

The [NavigationMeshGenerator](class_navigationmeshgenerator.md) singleton.

### `NavigationServer2D` (`NavigationServer2D`)

The [NavigationServer2D](class_navigationserver2d.md) singleton.

### `NavigationServer2DManager` (`NavigationServer2DManager`)

The [NavigationServer2DManager](class_navigationserver2dmanager.md) singleton.

### `NavigationServer3D` (`NavigationServer3D`)

The [NavigationServer3D](class_navigationserver3d.md) singleton.

### `NavigationServer3DManager` (`NavigationServer3DManager`)

The [NavigationServer3DManager](class_navigationserver3dmanager.md) singleton.

### `OS` (`OS`)

The [OS](class_os.md) singleton.

### `Performance` (`Performance`)

The [Performance](class_performance.md) singleton.

### `PhysicsServer2D` (`PhysicsServer2D`)

The [PhysicsServer2D](class_physicsserver2d.md) singleton.

### `PhysicsServer2DManager` (`PhysicsServer2DManager`)

The [PhysicsServer2DManager](class_physicsserver2dmanager.md) singleton.

### `PhysicsServer3D` (`PhysicsServer3D`)

The [PhysicsServer3D](class_physicsserver3d.md) singleton.

### `PhysicsServer3DManager` (`PhysicsServer3DManager`)

The [PhysicsServer3DManager](class_physicsserver3dmanager.md) singleton.

### `ProjectSettings` (`ProjectSettings`)

The [ProjectSettings](class_projectsettings.md) singleton.

### `RenderingServer` (`RenderingServer`)

The [RenderingServer](class_renderingserver.md) singleton.

### `ResourceLoader` (`ResourceLoader`)

The [ResourceLoader](class_resourceloader.md) singleton.

### `ResourceSaver` (`ResourceSaver`)

The [ResourceSaver](class_resourcesaver.md) singleton.

### `ResourceUID` (`ResourceUID`)

The [ResourceUID](class_resourceuid.md) singleton.

### `TextServerManager` (`TextServerManager`)

The [TextServerManager](class_textservermanager.md) singleton.

### `ThemeDB` (`ThemeDB`)

The [ThemeDB](class_themedb.md) singleton.

### `Time` (`Time`)

The [Time](class_time.md) singleton.

### `TranslationServer` (`TranslationServer`)

The [TranslationServer](class_translationserver.md) singleton.

### `WorkerThreadPool` (`WorkerThreadPool`)

The [WorkerThreadPool](class_workerthreadpool.md) singleton.

### `XRServer` (`XRServer`)

The [XRServer](class_xrserver.md) singleton.

## Method Descriptions

### `abs(x: Variant)`

Returns the absolute value of a [Variant](class_variant.md) parameter `x` (i.e. non-negative value). Supported types: [int](class_int.md), [float](class_float.md), [Vector2](class_vector2.md), [Vector2i](class_vector2i.md), [Vector3](class_vector3.md), [Vector3i](class_vector3i.md), [Vector4](class_vector4.md), [Vector4i](class_vector4i.md).
				
var a = abs(-1)
				# a is 1

				var b = abs(-1.2)
				# b is 1.2

				var c = abs(Vector2(-3.5, -4))
				# c is (3.5, 4)

				var d = abs(Vector2i(-5, -6))
				# d is (5, 6)

				var e = abs(Vector3(-7, 8.5, -3.8))
				# e is (7, 8.5, 3.8)

				var f = abs(Vector3i(-7, -8, -9))
				# f is (7, 8, 9)

				**Note:** For better type safety, use `absf`, `absi`, `Vector2.abs`, `Vector2i.abs`, `Vector3.abs`, `Vector3i.abs`, `Vector4.abs`, or `Vector4i.abs`.

### `absf(x: float)`

Returns the absolute value of float parameter `x` (i.e. positive value).
				
# a is 1.2
				var a = absf(-1.2)

### `absi(x: int)`

Returns the absolute value of int parameter `x` (i.e. positive value).
				
# a is 1
				var a = absi(-1)

### `acos(x: float)`

Returns the arc cosine of `x` in radians. Use to get the angle of cosine `x`. `x` will be clamped between `-1.0` and `1.0` (inclusive), in order to prevent `acos` from returning `@GDScript.NAN`.
				
# c is 0.523599 or 30 degrees if converted with rad_to_deg(c)
				var c = acos(0.866025)

### `acosh(x: float)`

Returns the hyperbolic arc (also called inverse) cosine of `x`, returning a value in radians. Use it to get the angle from an angle's cosine in hyperbolic space if `x` is larger or equal to 1. For values of `x` lower than 1, it will return 0, in order to prevent `acosh` from returning `@GDScript.NAN`.
				
var a = acosh(2) # Returns 1.31695789692482
				cosh(a) # Returns 2

				var b = acosh(-1) # Returns 0

### `angle_difference(from: float, to: float)`

Returns the difference between the two angles (in radians), in the range of `[-PI, +PI]`. When `from` and `to` are opposite, returns `-PI` if `from` is smaller than `to`, or `PI` otherwise.

### `asin(x: float)`

Returns the arc sine of `x` in radians. Use to get the angle of sine `x`. `x` will be clamped between `-1.0` and `1.0` (inclusive), in order to prevent `asin` from returning `@GDScript.NAN`.
				
# s is 0.523599 or 30 degrees if converted with rad_to_deg(s)
				var s = asin(0.5)

### `asinh(x: float)`

Returns the hyperbolic arc (also called inverse) sine of `x`, returning a value in radians. Use it to get the angle from an angle's sine in hyperbolic space.
				
var a = asinh(0.9) # Returns 0.8088669356527824
				sinh(a) # Returns 0.9

### `atan(x: float)`

Returns the arc tangent of `x` in radians. Use it to get the angle from an angle's tangent in trigonometry.
				The method cannot know in which quadrant the angle should fall. See `atan2` if you have both `y` and [code skip-lint]x[/code].
				
var a = atan(0.5) # a is 0.463648

				If `x` is between `-PI / 2` and `PI / 2` (inclusive), `atan(tan(x))` is equal to `x`.

### `atan2(y: float, x: float)`

Returns the arc tangent of `y/x` in radians. Use to get the angle of tangent `y/x`. To compute the value, the method takes into account the sign of both arguments in order to determine the quadrant.
				Important note: The Y coordinate comes first, by convention.
				
var a = atan2(0, -1) # a is 3.141593

### `atanh(x: float)`

Returns the hyperbolic arc (also called inverse) tangent of `x`, returning a value in radians. Use it to get the angle from an angle's tangent in hyperbolic space if `x` is between -1 and 1 (non-inclusive).
				In mathematics, the inverse hyperbolic tangent is only defined for -1 < `x` < 1 in the real set, so values equal or lower to -1 for `x` return negative `@GDScript.INF` and values equal or higher than 1 return positive `@GDScript.INF` in order to prevent `atanh` from returning `@GDScript.NAN`.
				
var a = atanh(0.9) # Returns 1.47221948958322
				tanh(a) # Returns 0.9

				var b = atanh(-2) # Returns -inf
				tanh(b) # Returns -1

### `bezier_derivative(start: float, control_1: float, control_2: float, end: float, t: float)`

Returns the derivative at the given `t` on a one-dimensional [Bézier curve](https://en.wikipedia.org/wiki/B%C3%A9zier_curve) defined by the given `control_1`, `control_2`, and `end` points.

### `bezier_interpolate(start: float, control_1: float, control_2: float, end: float, t: float)`

Returns the point at the given `t` on a one-dimensional [Bézier curve](https://en.wikipedia.org/wiki/B%C3%A9zier_curve) defined by the given `control_1`, `control_2`, and `end` points.

### `bytes_to_var(bytes: PackedByteArray)`

Decodes a byte array back to a [Variant](class_variant.md) value, without decoding objects.
				**Note:** If you need object deserialization, see `bytes_to_var_with_objects`.

### `bytes_to_var_with_objects(bytes: PackedByteArray)`

Decodes a byte array back to a [Variant](class_variant.md) value. Decoding objects is allowed.
				**Warning:** Deserialized object can contain code which gets executed. Do not use this option if the serialized object comes from untrusted sources to avoid potential security threats (remote code execution).

### `ceil(x: Variant)`

Rounds `x` upward (towards positive infinity), returning the smallest whole number that is not less than `x`. Supported types: [int](class_int.md), [float](class_float.md), [Vector2](class_vector2.md), [Vector2i](class_vector2i.md), [Vector3](class_vector3.md), [Vector3i](class_vector3i.md), [Vector4](class_vector4.md), [Vector4i](class_vector4i.md).
				
var i = ceil(1.45) # i is 2.0
				i = ceil(1.001)    # i is 2.0

				See also `floor`, `round`, and `snapped`.
				**Note:** For better type safety, use `ceilf`, `ceili`, `Vector2.ceil`, `Vector3.ceil`, or `Vector4.ceil`.

### `ceilf(x: float)`

Rounds `x` upward (towards positive infinity), returning the smallest whole number that is not less than `x`.
				A type-safe version of `ceil`, returning a [float](class_float.md).

### `ceili(x: float)`

Rounds `x` upward (towards positive infinity), returning the smallest whole number that is not less than `x`.
				A type-safe version of `ceil`, returning an [int](class_int.md).

### `clamp(value: Variant, min: Variant, max: Variant)`

Clamps the `value`, returning a [Variant](class_variant.md) not less than `min` and not more than `max`. Any values that can be compared with the less than and greater than operators will work.
				
var a = clamp(-10, -1, 5)
				# a is -1

				var b = clamp(8.1, 0.9, 5.5)
				# b is 5.5

				**Note:** For better type safety, use `clampf`, `clampi`, `Vector2.clamp`, `Vector2i.clamp`, `Vector3.clamp`, `Vector3i.clamp`, `Vector4.clamp`, `Vector4i.clamp`, or `Color.clamp` (not currently supported by this method).
				**Note:** When using this on vectors it will *not* perform component-wise clamping, and will pick `min` if `value < min` or `max` if `value > max`. To perform component-wise clamping use the methods listed above.

### `clampf(value: float, min: float, max: float)`

Clamps the `value`, returning a [float](class_float.md) not less than `min` and not more than `max`.
				
var speed = 42.1
				var a = clampf(speed, 1.0, 20.5) # a is 20.5

				speed = -10.0
				var b = clampf(speed, -1.0, 1.0) # b is -1.0

### `clampi(value: int, min: int, max: int)`

Clamps the `value`, returning an [int](class_int.md) not less than `min` and not more than `max`.
				
var speed = 42
				var a = clampi(speed, 1, 20) # a is 20

				speed = -10
				var b = clampi(speed, -1, 1) # b is -1

### `cos(angle_rad: float)`

Returns the cosine of angle `angle_rad` in radians.
				
cos(PI * 2)         # Returns 1.0
				cos(PI)             # Returns -1.0
				cos(deg_to_rad(90)) # Returns 0.0

### `cosh(x: float)`

Returns the hyperbolic cosine of `x` in radians.
				
print(cosh(1)) # Prints 1.543081

### `cubic_interpolate(from: float, to: float, pre: float, post: float, weight: float)`

Cubic interpolates between two values by the factor defined in `weight` with `pre` and `post` values.

### `cubic_interpolate_angle(from: float, to: float, pre: float, post: float, weight: float)`

Cubic interpolates between two rotation values with shortest path by the factor defined in `weight` with `pre` and `post` values. See also `lerp_angle`.

### `cubic_interpolate_angle_in_time(from: float, to: float, pre: float, post: float, weight: float, to_t: float, pre_t: float, post_t: float)`

Cubic interpolates between two rotation values with shortest path by the factor defined in `weight` with `pre` and `post` values. See also `lerp_angle`.
				It can perform smoother interpolation than `cubic_interpolate` by the time values.

### `cubic_interpolate_in_time(from: float, to: float, pre: float, post: float, weight: float, to_t: float, pre_t: float, post_t: float)`

Cubic interpolates between two values by the factor defined in `weight` with `pre` and `post` values.
				It can perform smoother interpolation than `cubic_interpolate` by the time values.

### `db_to_linear(db: float)`

Converts from decibels to linear energy (audio).

### `deg_to_rad(deg: float)`

Converts an angle expressed in degrees to radians.
				
var r = deg_to_rad(180) # r is 3.141593

### `ease(x: float, curve: float)`

Returns an "eased" value of `x` based on an easing function defined with `curve`. This easing function is based on an exponent. The `curve` can be any floating-point number, with specific values leading to the following behaviors:
				
```gdscript
- Lower than -1.0 (exclusive): Ease in-out
				- -1.0: Linear
				- Between -1.0 and 0.0 (exclusive): Ease out-in
				- 0.0: Constant
				- Between 0.0 to 1.0 (exclusive): Ease out
				- 1.0: Linear
				- Greater than 1.0 (exclusive): Ease in
```

				[ease() curve values cheatsheet](https://raw.githubusercontent.com/godotengine/godot-docs/master/img/ease_cheatsheet.png)
				See also `smoothstep`. If you need to perform more advanced transitions, use `Tween.interpolate_value`.

### `error_string(error: int)`

Returns a human-readable name for the given `Error` code.
				
print(OK)                              # Prints 0
				print(error_string(OK))                # Prints "OK"
				print(error_string(ERR_BUSY))          # Prints "Busy"
				print(error_string(ERR_OUT_OF_MEMORY)) # Prints "Out of memory"

### `exp(x: float)`

The natural exponential function. It raises the mathematical constant *e* to the power of `x` and returns it.
				*e* has an approximate value of 2.71828, and can be obtained with `exp(1)`.
				For exponents to other bases use the method `pow`.
				
var a = exp(2) # Approximately 7.39

### `floor(x: Variant)`

Rounds `x` downward (towards negative infinity), returning the largest whole number that is not more than `x`. Supported types: [int](class_int.md), [float](class_float.md), [Vector2](class_vector2.md), [Vector2i](class_vector2i.md), [Vector3](class_vector3.md), [Vector3i](class_vector3i.md), [Vector4](class_vector4.md), [Vector4i](class_vector4i.md).
				
var a = floor(2.99) # a is 2.0
				a = floor(-2.99)    # a is -3.0

				See also `ceil`, `round`, and `snapped`.
				**Note:** For better type safety, use `floorf`, `floori`, `Vector2.floor`, `Vector3.floor`, or `Vector4.floor`.

### `floorf(x: float)`

Rounds `x` downward (towards negative infinity), returning the largest whole number that is not more than `x`.
				A type-safe version of `floor`, returning a [float](class_float.md).

### `floori(x: float)`

Rounds `x` downward (towards negative infinity), returning the largest whole number that is not more than `x`.
				A type-safe version of `floor`, returning an [int](class_int.md).
				**Note:** This function is *not* the same as `int(x)`, which rounds towards 0.

### `fmod(x: float, y: float)`

Returns the floating-point remainder of `x` divided by `y`, keeping the sign of `x`.
				
var remainder = fmod(7, 5.5) # remainder is 1.5

				For the integer remainder operation, use the `%` operator.

### `fposmod(x: float, y: float)`

Returns the floating-point modulus of `x` divided by `y`, wrapping equally in positive and negative.
				
print(" (x)  (fmod(x, 1.5))   (fposmod(x, 1.5))")
				for i in 7:
					var x = i * 0.5 - 1.5
					print("%4.1f           %4.1f  | %4.1f" % [x, fmod(x, 1.5), fposmod(x, 1.5)])

				Prints:
				
```gdscript
(x)  (fmod(x, 1.5))   (fposmod(x, 1.5))
				-1.5           -0.0  |  0.0
				-1.0           -1.0  |  0.5
				-0.5           -0.5  |  1.0
				 0.0            0.0  |  0.0
				 0.5            0.5  |  0.5
				 1.0            1.0  |  1.0
				 1.5            0.0  |  0.0
```

### `hash(variable: Variant)`

Returns the integer hash of the passed `variable`.
				

```gdscript
print(hash("a")) # Prints 177670
```

				
```csharp
GD.Print(GD.Hash("a")); // Prints 177670
```

### `instance_from_id(instance_id: int)`

Returns the [Object](class_object.md) that corresponds to `instance_id`. All Objects have a unique instance ID. See also `Object.get_instance_id`.
				

```gdscript
var drink = "water"

				func _ready():
					var id = get_instance_id()
					var instance = instance_from_id(id)
					print(instance.drink) # Prints "water"
```

				
```csharp
public partial class MyNode : Node
				{
					public string Drink { get; set; } = "water";

					public override void _Ready()
					{
						ulong id = GetInstanceId();
						var instance = (MyNode)InstanceFromId(Id);
						GD.Print(instance.Drink); // Prints "water"
					}
				}
```

### `inverse_lerp(from: float, to: float, weight: float)`

Returns an interpolation or extrapolation factor considering the range specified in `from` and `to`, and the interpolated value specified in `weight`. The returned value will be between `0.0` and `1.0` if `weight` is between `from` and `to` (inclusive). If `weight` is located outside this range, then an extrapolation factor will be returned (return value lower than `0.0` or greater than `1.0`). Use `clamp` on the result of `inverse_lerp` if this is not desired.
				
# The interpolation ratio in the `lerp()` call below is 0.75.
				var middle = lerp(20, 30, 0.75)
				# middle is now 27.5.

				# Now, we pretend to have forgotten the original ratio and want to get it back.
				var ratio = inverse_lerp(20, 30, 27.5)
				# ratio is now 0.75.

				See also `lerp`, which performs the reverse of this operation, and `remap` to map a continuous series of values to another.

### `is_equal_approx(a: float, b: float)`

Returns `true` if `a` and `b` are approximately equal to each other.
				Here, "approximately equal" means that `a` and `b` are within a small internal epsilon of each other, which scales with the magnitude of the numbers.
				Infinity values of the same sign are considered equal.

### `is_finite(x: float)`

Returns whether `x` is a finite value, i.e. it is not `@GDScript.NAN`, positive infinity, or negative infinity. See also `is_inf` and `is_nan`.

### `is_inf(x: float)`

Returns `true` if `x` is either positive infinity or negative infinity. See also `is_finite` and `is_nan`.

### `is_instance_id_valid(id: int)`

Returns `true` if the Object that corresponds to `id` is a valid object (e.g. has not been deleted from memory). All Objects have a unique instance ID.

### `is_instance_valid(instance: Variant)`

Returns `true` if `instance` is a valid Object (e.g. has not been deleted from memory).

### `is_nan(x: float)`

Returns `true` if `x` is a NaN ("Not a Number" or invalid) value. This method is needed as `@GDScript.NAN` is not equal to itself, which means `x == NAN` can't be used to check whether a value is a NaN.

### `is_same(a: Variant, b: Variant)`

Returns `true`, for value types, if `a` and `b` share the same value. Returns `true`, for reference types, if the references of `a` and `b` are the same.
				
# Vector2 is a value type
				var vec2_a = Vector2(0, 0)
				var vec2_b = Vector2(0, 0)
				var vec2_c = Vector2(1, 1)
				is_same(vec2_a, vec2_a)  # true
				is_same(vec2_a, vec2_b)  # true
				is_same(vec2_a, vec2_c)  # false

				# Array is a reference type
				var arr_a = []
				var arr_b = []
				is_same(arr_a, arr_a)  # true
				is_same(arr_a, arr_b)  # false

				These are [Variant](class_variant.md) value types: `null`, [bool](class_bool.md), [int](class_int.md), [float](class_float.md), [String](class_string.md), [StringName](class_stringname.md), [Vector2](class_vector2.md), [Vector2i](class_vector2i.md), [Vector3](class_vector3.md), [Vector3i](class_vector3i.md), [Vector4](class_vector4.md), [Vector4i](class_vector4i.md), [Rect2](class_rect2.md), [Rect2i](class_rect2i.md), [Transform2D](class_transform2d.md), [Transform3D](class_transform3d.md), [Plane](class_plane.md), [Quaternion](class_quaternion.md), [AABB](class_aabb.md), [Basis](class_basis.md), [Projection](class_projection.md), [Color](class_color.md), [NodePath](class_nodepath.md), [RID](class_rid.md), [Callable](class_callable.md) and [Signal](class_signal.md).
				These are [Variant](class_variant.md) reference types: [Object](class_object.md), [Dictionary](class_dictionary.md), [Array](class_array.md), [PackedByteArray](class_packedbytearray.md), [PackedInt32Array](class_packedint32array.md), [PackedInt64Array](class_packedint64array.md), [PackedFloat32Array](class_packedfloat32array.md), [PackedFloat64Array](class_packedfloat64array.md), [PackedStringArray](class_packedstringarray.md), [PackedVector2Array](class_packedvector2array.md), [PackedVector3Array](class_packedvector3array.md), [PackedVector4Array](class_packedvector4array.md), and [PackedColorArray](class_packedcolorarray.md).

### `is_zero_approx(x: float)`

Returns `true` if `x` is zero or almost zero. The comparison is done using a tolerance calculation with a small internal epsilon.
				This function is faster than using `is_equal_approx` with one value as zero.

### `lerp(from: Variant, to: Variant, weight: Variant)`

Linearly interpolates between two values by the factor defined in `weight`. To perform interpolation, `weight` should be between `0.0` and `1.0` (inclusive). However, values outside this range are allowed and can be used to perform *extrapolation*. If this is not desired, use `clampf` to limit `weight`.
				Both `from` and `to` must be the same type. Supported types: [int](class_int.md), [float](class_float.md), [Vector2](class_vector2.md), [Vector3](class_vector3.md), [Vector4](class_vector4.md), [Color](class_color.md), [Quaternion](class_quaternion.md), [Basis](class_basis.md), [Transform2D](class_transform2d.md), [Transform3D](class_transform3d.md).
				
lerp(0, 4, 0.75) # Returns 3.0

				See also `inverse_lerp` which performs the reverse of this operation. To perform eased interpolation with `lerp`, combine it with `ease` or `smoothstep`. See also `remap` to map a continuous series of values to another.
				**Note:** For better type safety, use `lerpf`, `Vector2.lerp`, `Vector3.lerp`, `Vector4.lerp`, `Color.lerp`, `Quaternion.slerp`, `Basis.slerp`, `Transform2D.interpolate_with`, or `Transform3D.interpolate_with`.

### `lerp_angle(from: float, to: float, weight: float)`

Linearly interpolates between two angles (in radians) by a `weight` value between 0.0 and 1.0.
				Similar to `lerp`, but interpolates correctly when the angles wrap around `@GDScript.TAU`. To perform eased interpolation with `lerp_angle`, combine it with `ease` or `smoothstep`.
				
extends Sprite
				var elapsed = 0.0
				func _process(delta):
					var min_angle = deg_to_rad(0.0)
					var max_angle = deg_to_rad(90.0)
					rotation = lerp_angle(min_angle, max_angle, elapsed)
					elapsed += delta

				**Note:** This function lerps through the shortest path between `from` and `to`. However, when these two angles are approximately `PI + k * TAU` apart for any integer `k`, it's not obvious which way they lerp due to floating-point precision errors. For example, `lerp_angle(0, PI, weight)` lerps counter-clockwise, while `lerp_angle(0, PI + 5 * TAU, weight)` lerps clockwise.

### `lerpf(from: float, to: float, weight: float)`

Linearly interpolates between two values by the factor defined in `weight`. To perform interpolation, `weight` should be between `0.0` and `1.0` (inclusive). However, values outside this range are allowed and can be used to perform *extrapolation*. If this is not desired, use `clampf` on the result of this function.
				
lerpf(0, 4, 0.75) # Returns 3.0

				See also `inverse_lerp` which performs the reverse of this operation. To perform eased interpolation with `lerp`, combine it with `ease` or `smoothstep`.

### `linear_to_db(lin: float)`

Converts from linear energy to decibels (audio). Since volume is not normally linear, this can be used to implement volume sliders that behave as expected.
				**Example:** Change the Master bus's volume through a [Slider](class_slider.md) node, which ranges from `0.0` to `1.0`:
				
AudioServer.set_bus_volume_db(AudioServer.get_bus_index("Master"), linear_to_db($Slider.value))

### `log(x: float)`

Returns the [natural logarithm](https://en.wikipedia.org/wiki/Natural_logarithm) of `x` (base `e`(https://en.wikipedia.org/wiki/E_(mathematical_constant)), with *e* being approximately 2.71828). This is the amount of time needed to reach a certain level of continuous growth.
				**Note:** This is not the same as the "log" function on most calculators, which uses a base 10 logarithm. To use base 10 logarithm, use `log(x) / log(10)`.
				
log(10) # Returns 2.302585

				**Note:** The logarithm of `0` returns `-inf`, while negative values return `-nan`.

### `max() vararg`

Returns the maximum of the given numeric values. This function can take any number of arguments.
				
max(1, 7, 3, -6, 5) # Returns 7

				**Note:** When using this on vectors it will *not* perform component-wise maximum, and will pick the largest value when compared using `x < y`. To perform component-wise maximum, use `Vector2.max`, `Vector2i.max`, `Vector3.max`, `Vector3i.max`, `Vector4.max`, and `Vector4i.max`.

### `maxf(a: float, b: float)`

Returns the maximum of two [float](class_float.md) values.
				
maxf(3.6, 24)   # Returns 24.0
				maxf(-3.99, -4) # Returns -3.99

### `maxi(a: int, b: int)`

Returns the maximum of two [int](class_int.md) values.
				
maxi(1, 2)   # Returns 2
				maxi(-3, -4) # Returns -3

### `min() vararg`

Returns the minimum of the given numeric values. This function can take any number of arguments.
				
min(1, 7, 3, -6, 5) # Returns -6

				**Note:** When using this on vectors it will *not* perform component-wise minimum, and will pick the smallest value when compared using `x < y`. To perform component-wise minimum, use `Vector2.min`, `Vector2i.min`, `Vector3.min`, `Vector3i.min`, `Vector4.min`, and `Vector4i.min`.

### `minf(a: float, b: float)`

Returns the minimum of two [float](class_float.md) values.
				
minf(3.6, 24)   # Returns 3.6
				minf(-3.99, -4) # Returns -4.0

### `mini(a: int, b: int)`

Returns the minimum of two [int](class_int.md) values.
				
mini(1, 2)   # Returns 1
				mini(-3, -4) # Returns -4

### `move_toward(from: float, to: float, delta: float)`

Moves `from` toward `to` by the `delta` amount. Will not go past `to`.
				Use a negative `delta` value to move away.
				
move_toward(5, 10, 4)    # Returns 9
				move_toward(10, 5, 4)    # Returns 6
				move_toward(5, 10, 9)    # Returns 10
				move_toward(10, 5, -1.5) # Returns 11.5

### `nearest_po2(value: int)`

Returns the smallest integer power of 2 that is greater than or equal to `value`.
				
nearest_po2(3) # Returns 4
				nearest_po2(4) # Returns 4
				nearest_po2(5) # Returns 8

				nearest_po2(0)  # Returns 0 (this may not be expected)
				nearest_po2(-1) # Returns 0 (this may not be expected)

				**Warning:** Due to its implementation, this method returns `0` rather than `1` for values less than or equal to `0`, with an exception for `value` being the smallest negative 64-bit integer (`-9223372036854775808`) in which case the `value` is returned unchanged.

### `pingpong(value: float, length: float)`

Wraps `value` between `0` and the `length`. If the limit is reached, the next value the function returns is decreased to the `0` side or increased to the `length` side (like a triangle wave). If `length` is less than zero, it becomes positive.
				
pingpong(-3.0, 3.0) # Returns 3.0
				pingpong(-2.0, 3.0) # Returns 2.0
				pingpong(-1.0, 3.0) # Returns 1.0
				pingpong(0.0, 3.0)  # Returns 0.0
				pingpong(1.0, 3.0)  # Returns 1.0
				pingpong(2.0, 3.0)  # Returns 2.0
				pingpong(3.0, 3.0)  # Returns 3.0
				pingpong(4.0, 3.0)  # Returns 2.0
				pingpong(5.0, 3.0)  # Returns 1.0
				pingpong(6.0, 3.0)  # Returns 0.0

### `posmod(x: int, y: int)`

Returns the integer modulus of `x` divided by `y` that wraps equally in positive and negative.
				
print("#(i)  (i % 3)   (posmod(i, 3))")
				for i in range(-3, 4):
					print("%2d       %2d  | %2d" % [i, i % 3, posmod(i, 3)])

				Prints:
				
```gdscript
(i)  (i % 3)   (posmod(i, 3))
				-3        0  |  0
				-2       -2  |  1
				-1       -1  |  2
				 0        0  |  0
				 1        1  |  1
				 2        2  |  2
				 3        0  |  0
```

### `pow(base: float, exp: float)`

Returns the result of `base` raised to the power of `exp`.
				In GDScript, this is the equivalent of the `**` operator.
				
pow(2, 5)   # Returns 32.0
				pow(4, 1.5) # Returns 8.0

### `print() vararg`

Converts one or more arguments of any type to string in the best way possible and prints them to the console.
				

```gdscript
var a = [1, 2, 3]
				print("a", "b", a) # Prints "ab[1, 2, 3]"
```

				
```csharp
Bolu.Collections.Array a = [1, 2, 3];
				GD.Print("a", "b", a); // Prints "ab[1, 2, 3]"
```

				**Note:** Consider using `push_error` and `push_warning` to print error and warning messages instead of `print` or `print_rich`. This distinguishes them from print messages used for debugging purposes, while also displaying a stack trace when an error or warning is printed. See also `Engine.print_to_stdout` and `ProjectSettings.application/run/disable_stdout`.

### `print_rich() vararg`

Converts one or more arguments of any type to string in the best way possible and prints them to the console.
				The following BBCode tags are supported: `b`, `i`, `u`, `s`, `indent`, `code`, `url`, `center`, `right`, `color`, `bgcolor`, `fgcolor`.
				URL tags only support URLs wrapped by a URL tag, not URLs with a different title.
				When printing to standard output, the supported subset of BBCode is converted to ANSI escape codes for the terminal emulator to display. Support for ANSI escape codes varies across terminal emulators, especially for italic and strikethrough. In standard output, `code` is represented with faint text but without any font change. Unsupported tags are left as-is in standard output.
				
[gdscript skip-lint]
				print_rich("[color=green]**Hello world!**[/color]") # Prints "Hello world!", in green with a bold font.
				[/gdscript]
				[csharp skip-lint]
				GD.PrintRich("[color=green]**Hello world!**[/color]"); // Prints "Hello world!", in green with a bold font.
				[/csharp]

				**Note:** Consider using `push_error` and `push_warning` to print error and warning messages instead of `print` or `print_rich`. This distinguishes them from print messages used for debugging purposes, while also displaying a stack trace when an error or warning is printed.
				**Note:** Output displayed in the editor supports clickable [code skip-lint]`text`(address)[/code] tags. The [code skip-lint]`url`[/code] tag's `address` value is handled by `OS.shell_open` when clicked.

### `print_verbose() vararg`

If verbose mode is enabled (`OS.is_stdout_verbose` returning `true`), converts one or more arguments of any type to string in the best way possible and prints them to the console.

### `printerr() vararg`

Prints one or more arguments to strings in the best way possible to standard error line.
				

```gdscript
printerr("prints to stderr")
```

				
```csharp
GD.PrintErr("prints to stderr");
```

### `printraw() vararg`

Prints one or more arguments to strings in the best way possible to the OS terminal. Unlike `print`, no newline is automatically added at the end.
				**Note:** The OS terminal is *not* the same as the editor's Output dock. The output sent to the OS terminal can be seen when running Bolu from a terminal. On Windows, this requires using the `console.exe` executable.
				

```gdscript
# Prints "ABC" to terminal.
				printraw("A")
				printraw("B")
				printraw("C")
```

				
```csharp
// Prints "ABC" to terminal.
				GD.PrintRaw("A");
				GD.PrintRaw("B");
				GD.PrintRaw("C");
```

### `prints() vararg`

Prints one or more arguments to the console with a space between each argument.
				

```gdscript
prints("A", "B", "C") # Prints "A B C"
```

				
```csharp
GD.PrintS("A", "B", "C"); // Prints "A B C"
```

### `printt() vararg`

Prints one or more arguments to the console with a tab between each argument.
				

```gdscript
printt("A", "B", "C") # Prints "A       B       C"
```

				
```csharp
GD.PrintT("A", "B", "C"); // Prints "A       B       C"
```

### `push_error() vararg`

Pushes an error message to Bolu's built-in debugger and to the OS terminal.
				

```gdscript
push_error("test error") # Prints "test error" to debugger and terminal as an error.
```

				
```csharp
GD.PushError("test error"); // Prints "test error" to debugger and terminal as an error.
```

				**Note:** This function does not pause project execution. To print an error message and pause project execution in debug builds, use `assert(false, "test error")` instead.

### `push_warning() vararg`

Pushes a warning message to Bolu's built-in debugger and to the OS terminal.
				

```gdscript
push_warning("test warning") # Prints "test warning" to debugger and terminal as a warning.
```

				
```csharp
GD.PushWarning("test warning"); // Prints "test warning" to debugger and terminal as a warning.
```

### `rad_to_deg(rad: float)`

Converts an angle expressed in radians to degrees.
				
rad_to_deg(0.523599) # Returns 30
				rad_to_deg(PI)       # Returns 180
				rad_to_deg(PI * 2)   # Returns 360

### `rand_from_seed(seed: int)`

Given a `seed`, returns a [PackedInt64Array](class_packedint64array.md) of size `2`, where its first element is the randomized [int](class_int.md) value, and the second element is the same as `seed`. Passing the same `seed` consistently returns the same array.
				**Note:** "Seed" here refers to the internal state of the pseudo random number generator, currently implemented as a 64 bit integer.
				
var a = rand_from_seed(4)

				print(a`0`) # Prints 2879024997
				print(a`1`) # Prints 4

### `randf()`

Returns a random floating-point value between `0.0` and `1.0` (inclusive).
				

```gdscript
randf() # Returns e.g. 0.375671
```

				
```csharp
GD.Randf(); // Returns e.g. 0.375671
```

### `randf_range(from: float, to: float)`

Returns a random floating-point value between `from` and `to` (inclusive).
				

```gdscript
randf_range(0, 20.5) # Returns e.g. 7.45315
				randf_range(-10, 10) # Returns e.g. -3.844535
```

				
```csharp
GD.RandRange(0.0, 20.5);   // Returns e.g. 7.45315
				GD.RandRange(-10.0, 10.0); // Returns e.g. -3.844535
```

### `randfn(mean: float, deviation: float)`

Returns a [normally-distributed](https://en.wikipedia.org/wiki/Normal_distribution), pseudo-random floating-point value from the specified `mean` and a standard `deviation`. This is also known as a Gaussian distribution.
				**Note:** This method uses the [Box-Muller transform](https://en.wikipedia.org/wiki/Box%E2%80%93Muller_transform) algorithm.

### `randi()`

Returns a random unsigned 32-bit integer. Use remainder to obtain a random value in the interval `[0, N - 1]` (where N is smaller than 2^32).
				

```gdscript
randi()           # Returns random integer between 0 and 2^32 - 1
				randi() % 20      # Returns random integer between 0 and 19
				randi() % 100     # Returns random integer between 0 and 99
				randi() % 100 + 1 # Returns random integer between 1 and 100
```

				
```csharp
GD.Randi();           // Returns random integer between 0 and 2^32 - 1
				GD.Randi() % 20;      // Returns random integer between 0 and 19
				GD.Randi() % 100;     // Returns random integer between 0 and 99
				GD.Randi() % 100 + 1; // Returns random integer between 1 and 100
```

### `randi_range(from: int, to: int)`

Returns a random signed 32-bit integer between `from` and `to` (inclusive). If `to` is lesser than `from`, they are swapped.
				

```gdscript
randi_range(0, 1)      # Returns either 0 or 1
				randi_range(-10, 1000) # Returns random integer between -10 and 1000
```

				
```csharp
GD.RandRange(0, 1);      // Returns either 0 or 1
				GD.RandRange(-10, 1000); // Returns random integer between -10 and 1000
```

### `randomize()`

Randomizes the seed (or the internal state) of the random number generator. The current implementation uses a number based on the device's time.
				**Note:** This function is called automatically when the project is run. If you need to fix the seed to have consistent, reproducible results, use `seed` to initialize the random number generator.

### `remap(value: float, istart: float, istop: float, ostart: float, ostop: float)`

Maps a `value` from range `[istart, istop]` to `[ostart, ostop]`. See also `lerp` and `inverse_lerp`. If `value` is outside `[istart, istop]`, then the resulting value will also be outside `[ostart, ostop]`. If this is not desired, use `clamp` on the result of this function.
				
remap(75, 0, 100, -1, 1) # Returns 0.5

				For complex use cases where multiple ranges are needed, consider using [Curve](class_curve.md) or [Gradient](class_gradient.md) instead.
				**Note:** If `istart == istop`, the return value is undefined (most likely NaN, INF, or -INF).

### `rid_allocate_id()`

Allocates a unique ID which can be used by the implementation to construct an RID. This is used mainly from native extensions to implement servers.

### `rid_from_int64(base: int)`

Creates an RID from a `base`. This is used mainly from native extensions to build servers.

### `rotate_toward(from: float, to: float, delta: float)`

Rotates `from` toward `to` by the `delta` amount. Will not go past `to`.
				Similar to `move_toward`, but interpolates correctly when the angles wrap around `@GDScript.TAU`.
				If `delta` is negative, this function will rotate away from `to`, toward the opposite angle, and will not go past the opposite angle.

### `round(x: Variant)`

Rounds `x` to the nearest whole number, with halfway cases rounded away from 0. Supported types: [int](class_int.md), [float](class_float.md), [Vector2](class_vector2.md), [Vector2i](class_vector2i.md), [Vector3](class_vector3.md), [Vector3i](class_vector3i.md), [Vector4](class_vector4.md), [Vector4i](class_vector4i.md).
				
round(2.4) # Returns 2
				round(2.5) # Returns 3
				round(2.6) # Returns 3

				See also `floor`, `ceil`, and `snapped`.
				**Note:** For better type safety, use `roundf`, `roundi`, `Vector2.round`, `Vector3.round`, or `Vector4.round`.

### `roundf(x: float)`

Rounds `x` to the nearest whole number, with halfway cases rounded away from 0.
				A type-safe version of `round`, returning a [float](class_float.md).

### `roundi(x: float)`

Rounds `x` to the nearest whole number, with halfway cases rounded away from 0.
				A type-safe version of `round`, returning an [int](class_int.md).

### `seed(base: int)`

Sets the seed for the random number generator to `base`. Setting the seed manually can ensure consistent, repeatable results for most random functions.
				

```gdscript
var my_seed = "Bolu Rocks".hash()
				seed(my_seed)
				var a = randf() + randi()
				seed(my_seed)
				var b = randf() + randi()
				# a and b are now identical
```

				
```csharp
ulong mySeed = (ulong)GD.Hash("Bolu Rocks");
				GD.Seed(mySeed);
				var a = GD.Randf() + GD.Randi();
				GD.Seed(mySeed);
				var b = GD.Randf() + GD.Randi();
				// a and b are now identical
```

### `sign(x: Variant)`

Returns the same type of [Variant](class_variant.md) as `x`, with `-1` for negative values, `1` for positive values, and `0` for zeros. For `nan` values it returns 0.
				Supported types: [int](class_int.md), [float](class_float.md), [Vector2](class_vector2.md), [Vector2i](class_vector2i.md), [Vector3](class_vector3.md), [Vector3i](class_vector3i.md), [Vector4](class_vector4.md), [Vector4i](class_vector4i.md).
				
sign(-6.0) # Returns -1
				sign(0.0)  # Returns 0
				sign(6.0)  # Returns 1
				sign(NAN)  # Returns 0

				sign(Vector3(-6.0, 0.0, 6.0)) # Returns (-1, 0, 1)

				**Note:** For better type safety, use `signf`, `signi`, `Vector2.sign`, `Vector2i.sign`, `Vector3.sign`, `Vector3i.sign`, `Vector4.sign`, or `Vector4i.sign`.

### `signf(x: float)`

Returns `-1.0` if `x` is negative, `1.0` if `x` is positive, and `0.0` if `x` is zero. For `nan` values of `x` it returns 0.0.
				
signf(-6.5) # Returns -1.0
				signf(0.0)  # Returns 0.0
				signf(6.5)  # Returns 1.0
				signf(NAN)  # Returns 0.0

### `signi(x: int)`

Returns `-1` if `x` is negative, `1` if `x` is positive, and `0` if `x` is zero.
				
signi(-6) # Returns -1
				signi(0)  # Returns 0
				signi(6)  # Returns 1

### `sin(angle_rad: float)`

Returns the sine of angle `angle_rad` in radians.
				
sin(0.523599)       # Returns 0.5
				sin(deg_to_rad(90)) # Returns 1.0

### `sinh(x: float)`

Returns the hyperbolic sine of `x`.
				
var a = log(2.0) # Returns 0.693147
				sinh(a) # Returns 0.75

### `smoothstep(from: float, to: float, x: float)`

Returns a smooth cubic Hermite interpolation between `0` and `1`.
				For positive ranges (when `from <= to`) the return value is `0` when `x <= from`, and `1` when `x >= to`. If `x` lies between `from` and `to`, the return value follows an S-shaped curve that smoothly transitions from `0` to `1`.
				For negative ranges (when `from > to`) the function is mirrored and returns `1` when `x <= to` and `0` when `x >= from`.
				This S-shaped curve is the cubic Hermite interpolator, given by `f(y) = 3*y^2 - 2*y^3` where `y = (x-from) / (to-from)`.
				
smoothstep(0, 2, -5.0) # Returns 0.0
				smoothstep(0, 2, 0.5) # Returns 0.15625
				smoothstep(0, 2, 1.0) # Returns 0.5
				smoothstep(0, 2, 2.0) # Returns 1.0

				Compared to `ease` with a curve value of `-1.6521`, `smoothstep` returns the smoothest possible curve with no sudden changes in the derivative. If you need to perform more advanced transitions, use [Tween](class_tween.md) or [AnimationPlayer](class_animationplayer.md).
				[Comparison between smoothstep() and ease(x, -1.6521) return values](https://raw.githubusercontent.com/godotengine/godot-docs/master/img/smoothstep_ease_comparison.png)
				[Smoothstep() return values with positive, zero, and negative ranges](https://raw.githubusercontent.com/godotengine/godot-docs/master/img/smoothstep_range.webp)

### `snapped(x: Variant, step: Variant)`

Returns the multiple of `step` that is the closest to `x`. This can also be used to round a floating-point number to an arbitrary number of decimals.
				The returned value is the same type of [Variant](class_variant.md) as `step`. Supported types: [int](class_int.md), [float](class_float.md), [Vector2](class_vector2.md), [Vector2i](class_vector2i.md), [Vector3](class_vector3.md), [Vector3i](class_vector3i.md), [Vector4](class_vector4.md), [Vector4i](class_vector4i.md).
				
snapped(100, 32)  # Returns 96
				snapped(3.14159, 0.01)  # Returns 3.14

				snapped(Vector2(34, 70), Vector2(8, 8))  # Returns (32, 72)

				See also `ceil`, `floor`, and `round`.
				**Note:** For better type safety, use `snappedf`, `snappedi`, `Vector2.snapped`, `Vector2i.snapped`, `Vector3.snapped`, `Vector3i.snapped`, `Vector4.snapped`, or `Vector4i.snapped`.

### `snappedf(x: float, step: float)`

Returns the multiple of `step` that is the closest to `x`. This can also be used to round a floating-point number to an arbitrary number of decimals.
				A type-safe version of `snapped`, returning a [float](class_float.md).
				
snappedf(32.0, 2.5)  # Returns 32.5
				snappedf(3.14159, 0.01)  # Returns 3.14

### `snappedi(x: float, step: int)`

Returns the multiple of `step` that is the closest to `x`.
				A type-safe version of `snapped`, returning an [int](class_int.md).
				
snappedi(53, 16)  # Returns 48
				snappedi(4096, 100)  # Returns 4100

### `sqrt(x: float)`

Returns the square root of `x`, where `x` is a non-negative number.
				
sqrt(9)     # Returns 3
				sqrt(10.24) # Returns 3.2
				sqrt(-1)    # Returns NaN

				**Note:** Negative values of `x` return NaN ("Not a Number"). In C#, if you need negative inputs, use `System.Numerics.Complex`.

### `step_decimals(x: float)`

Returns the position of the first non-zero digit, after the decimal point. Note that the maximum return value is 10, which is a design decision in the implementation.
				
var n = step_decimals(5)       # n is 0
				n = step_decimals(1.0005)      # n is 4
				n = step_decimals(0.000000005) # n is 9

### `str() vararg`

Converts one or more arguments of any [Variant](class_variant.md) type to a [String](class_string.md) in the best way possible.
				
var a = [10, 20, 30]
				var b = str(a)
				print(len(a)) # Prints 3 (the number of elements in the array).
				print(len(b)) # Prints 12 (the length of the string "[10, 20, 30]").

### `str_to_var(string: String)`

Converts a formatted `string` that was returned by `var_to_str` to the original [Variant](class_variant.md).
				

```gdscript
var data = '{ "a": 1, "b": 2 }' # data is a String
				var dict = str_to_var(data)     # dict is a Dictionary
				print(dict["a"])                # Prints 1
```

				
```csharp
string data = "{ \"a\": 1, \"b\": 2 }";           // data is a string
				var dict = GD.StrToVar(data).AsGodotDictionary(); // dict is a Dictionary
				GD.Print(dict["a"]);                              // Prints 1
```

### `tan(angle_rad: float)`

Returns the tangent of angle `angle_rad` in radians.
				
tan(deg_to_rad(45)) # Returns 1

### `tanh(x: float)`

Returns the hyperbolic tangent of `x`.
				
var a = log(2.0) # Returns 0.693147
				tanh(a)          # Returns 0.6

### `type_convert(variant: Variant, type: int)`

Converts the given `variant` to the given `type`, using the `Variant.Type` values. This method is generous with how it handles types, it can automatically convert between array types, convert numeric [String](class_string.md)s to [int](class_int.md), and converting most things to [String](class_string.md).
				If the type conversion cannot be done, this method will return the default value for that type, for example converting [Rect2](class_rect2.md) to [Vector2](class_vector2.md) will always return `Vector2.ZERO`. This method will never show error messages as long as `type` is a valid Variant type.
				The returned value is a [Variant](class_variant.md), but the data inside and its type will be the same as the requested type.
				
type_convert("Hi!", TYPE_INT) # Returns 0
				type_convert("123", TYPE_INT) # Returns 123
				type_convert(123.4, TYPE_INT) # Returns 123
				type_convert(5, TYPE_VECTOR2) # Returns (0, 0)
				type_convert("Hi!", TYPE_NIL) # Returns null

### `type_string(type: int)`

Returns a human-readable name of the given `type`, using the `Variant.Type` values.
				
print(TYPE_INT) # Prints 2
				print(type_string(TYPE_INT)) # Prints "int"
				print(type_string(TYPE_STRING)) # Prints "String"

				See also `typeof`.

### `typeof(variable: Variant)`

Returns the internal type of the given `variable`, using the `Variant.Type` values.
				
var json = JSON.new()
				json.parse('["a", "b", "c"]')
				var result = json.get_data()
				if typeof(result) == TYPE_ARRAY:
					print(result`0`) # Prints "a"
				else:
					print("Unexpected result!")

				See also `type_string`.

### `var_to_bytes(variable: Variant)`

Encodes a [Variant](class_variant.md) value to a byte array, without encoding objects. Deserialization can be done with `bytes_to_var`.
				**Note:** If you need object serialization, see `var_to_bytes_with_objects`.
				**Note:** Encoding [Callable](class_callable.md) is not supported and will result in an empty value, regardless of the data.

### `var_to_bytes_with_objects(variable: Variant)`

Encodes a [Variant](class_variant.md) value to a byte array. Encoding objects is allowed (and can potentially include executable code). Deserialization can be done with `bytes_to_var_with_objects`.
				**Note:** Encoding [Callable](class_callable.md) is not supported and will result in an empty value, regardless of the data.

### `var_to_str(variable: Variant)`

Converts a [Variant](class_variant.md) `variable` to a formatted [String](class_string.md) that can then be parsed using `str_to_var`.
				

```gdscript
var a = { "a": 1, "b": 2 }
				print(var_to_str(a))
```

				
```csharp
var a = new Bolu.Collections.Dictionary { ["a"] = 1, ["b"] = 2 };
				GD.Print(GD.VarToStr(a));
```

				Prints:
				
```gdscript
{
					"a": 1,
					"b": 2
				}
```

				**Note:** Converting [Signal](class_signal.md) or [Callable](class_callable.md) is not supported and will result in an empty value for these types, regardless of their data.

### `weakref(obj: Variant)`

Returns a [WeakRef](class_weakref.md) instance holding a weak reference to `obj`. Returns an empty [WeakRef](class_weakref.md) instance if `obj` is `null`. Prints an error and returns `null` if `obj` is neither [Object](class_object.md)-derived nor `null`.
				A weak reference to an object is not enough to keep the object alive: when the only remaining references to a referent are weak references, garbage collection is free to destroy the referent and reuse its memory for something else. However, until the object is actually destroyed the weak reference may return the object even if there are no strong references to it.

### `wrap(value: Variant, min: Variant, max: Variant)`

Wraps the [Variant](class_variant.md) `value` between `min` and `max`. `min` is *inclusive* while `max` is *exclusive*. This can be used for creating loop-like behavior or infinite surfaces.
				Variant types [int](class_int.md) and [float](class_float.md) are supported. If any of the arguments is [float](class_float.md), this function returns a [float](class_float.md), otherwise it returns an [int](class_int.md).
				
var a = wrap(4, 5, 10)
				# a is 9 (int)

				var a = wrap(7, 5, 10)
				# a is 7 (int)

				var a = wrap(10.5, 5, 10)
				# a is 5.5 (float)

### `wrapf(value: float, min: float, max: float)`

Wraps the float `value` between `min` and `max`. `min` is *inclusive* while `max` is *exclusive*. This can be used for creating loop-like behavior or infinite surfaces.
				
# Infinite loop between 5.0 and 9.9
				value = wrapf(value + 0.1, 5.0, 10.0)

				
# Infinite rotation (in radians)
				angle = wrapf(angle + 0.1, 0.0, TAU)

				
# Infinite rotation (in radians)
				angle = wrapf(angle + 0.1, -PI, PI)

				**Note:** If `min` is `0`, this is equivalent to `fposmod`, so prefer using that instead. `wrapf` is more flexible than using the `fposmod` approach by giving the user control over the minimum value.

### `wrapi(value: int, min: int, max: int)`

Wraps the integer `value` between `min` and `max`. `min` is *inclusive* while `max` is *exclusive*. This can be used for creating loop-like behavior or infinite surfaces.
				
# Infinite loop between 5 and 9
				frame = wrapi(frame + 1, 5, 10)

				
# result is -2
				var result = wrapi(-6, -5, -1)
