# @GDScript

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Built-in GDScript constants, functions, and annotations.**

## Description

A list of utility functions and annotations accessible from any script written in GDScript.
		For the list of global functions and constants that can be accessed in any scripting language, see [@GlobalScope](class_@globalscope.md).

## Methods

| Return | Signature |
| :--- | :--- |
| [Color](class_color.md) | `Color8(r8: int, g8: int, b8: int, a8: int = 255)` |
| `void` | `assert(condition: bool, message: String = "")` |
| [String](class_string.md) | `char(code: int)` |
| [Variant](class_variant.md) | `convert(what: Variant, type: int)` |
| [Object](class_object.md) | `dict_to_inst(dictionary: Dictionary)` |
| [Array](class_array.md) | `get_stack()` |
| [Dictionary](class_dictionary.md) | `inst_to_dict(instance: Object)` |
| [bool](class_bool.md) | `is_instance_of(value: Variant, type: Variant)` |
| [int](class_int.md) | `len(var: Variant)` |
| [Resource](class_resource.md) | `load(path: String)` |
| [int](class_int.md) | `ord(char: String)` |
| [Resource](class_resource.md) | `preload(path: String)` |
| `void` | `print_debug() vararg` |
| `void` | `print_stack()` |
| [Array](class_array.md) | `range() vararg` |
| [bool](class_bool.md) | `type_exists(type: StringName)` |

## Enumerations & Constants

- `PI = 3.14159265358979` — Constant that represents how many times the diameter of a circle fits around its perimeter. This is equivalent to `TAU / 2`, or 180 degrees in rotations.
- `TAU = 6.28318530717959` — The circle constant, the circumference of the unit circle in radians. This is equivalent to `PI * 2`, or 360 degrees in rotations.
- `INF = inf` — Positive floating-point infinity. This is the result of floating-point division when the divisor is `0.0`. For negative infinity, use `-INF`. Dividing by `-0.0` will result in negative infinity if the numerator is positive, so dividing by `0.0` is not the same as dividing by `-0.0` (despite `0.0 == -0.0` returning `true`).
			**Warning:** Numeric infinity is only a concept with floating-point numbers, and has no equivalent for integers. Dividing an integer number by `0` will not result in `INF` and will result in a run-time error instead.
- `NAN = nan` — "Not a Number", an invalid floating-point value. It is returned by some invalid operations, such as dividing floating-point `0.0` by `0.0`.
			`NAN` has special properties, including that `!=` always returns `true`, while other comparison operators always return `false`. This is true even when comparing with itself (`NAN == NAN` returns `false` and `NAN != NAN` returns `true`). Due to this, you must use `@GlobalScope.is_nan` to check whether a number is equal to `NAN`.
			**Warning:** "Not a Number" is only a concept with floating-point numbers, and has no equivalent for integers. Dividing an integer `0` by `0` will not result in `NAN` and will result in a run-time error instead.

## Method Descriptions

### `Color8(r8: int, g8: int, b8: int, a8: int = 255)`

Returns a [Color](class_color.md) constructed from red (`r8`), green (`g8`), blue (`b8`), and optionally alpha (`a8`) integer channels, each divided by `255.0` for their final value. Using `Color8` instead of the standard [Color](class_color.md) constructor is useful when you need to match exact color values in an [Image](class_image.md).
				
var red = Color8(255, 0, 0)             # Same as Color(1, 0, 0).
				var dark_blue = Color8(0, 0, 51)        # Same as Color(0, 0, 0.2).
				var my_color = Color8(306, 255, 0, 102) # Same as Color(1.2, 1, 0, 0.4).

				**Note:** Due to the lower precision of `Color8` compared to the standard [Color](class_color.md) constructor, a color created with `Color8` will generally not be equal to the same color created with the standard [Color](class_color.md) constructor. Use `Color.is_equal_approx` for comparisons to avoid issues with floating-point precision error.

### `assert(condition: bool, message: String = "")`

Asserts that the `condition` is `true`. If the `condition` is `false`, an error is generated and the current method returns a default value. When running from the editor, failed asserts also cause a debugger break. This can be used as a stronger form of `@GlobalScope.push_error` for reporting errors to project developers or add-on users.
				An optional `message` can be shown in addition to the generic "Assertion failed" message. You can use this to provide additional details about why the assertion failed.
				**Warning:** For performance reasons, the code inside `assert` is only executed in debug builds or when running the project from the editor. Don't include code that has side effects in an `assert` call. Otherwise, the project will behave differently when exported in release mode.
				
# Imagine we always want speed to be between 0 and 20.
				var speed = -10
				assert(speed < 20) # True, the program will continue.
				assert(speed >= 0) # False, the program will stop.
				assert(speed >= 0 and speed < 20) # You can also combine the two conditional statements in one check.
				assert(speed < 20, "the speed limit is 20") # Show a message.

				**Note:** `assert` is a keyword, not a function. So you cannot access it as a [Callable](class_callable.md) or use it inside expressions.

### `char(code: int)`

Returns a single character (as a [String](class_string.md) of length 1) of the given Unicode code point `code`.
				
print(char(65))     # Prints "A"
				print(char(129302)) # Prints "🤖" (robot face emoji)

				This is the inverse of `ord`. See also `String.chr` and `String.unicode_at`.

### `convert(what: Variant, type: int)`

Converts `what` to `type` in the best way possible. The `type` uses the `Variant.Type` values.
				
var a = [4, 2.5, 1.2]
				print(a is Array) # Prints true

				var b = convert(a, TYPE_PACKED_BYTE_ARRAY)
				print(b)          # Prints [4, 2, 1]
				print(b is Array) # Prints false

### `dict_to_inst(dictionary: Dictionary)`

Converts a `dictionary` (created with `inst_to_dict`) back to an Object instance. Can be useful for deserializing.

### `get_stack()`

Returns an array of dictionaries representing the current call stack.
				
func _ready():
					foo()

				func foo():
					bar()

				func bar():
					print(get_stack())

				Starting from `_ready()`, `bar()` would print:
				
```gdscript
[{function:bar, line:12, source:res://script.gd}, {function:foo, line:9, source:res://script.gd}, {function:_ready, line:6, source:res://script.gd}]
```

				See also `print_debug`, `print_stack`, and `Engine.capture_script_backtraces`.
				**Note:** By default, backtraces are only available in editor builds and debug builds. To enable them for release builds as well, you need to enable `ProjectSettings.debug/settings/gdscript/always_track_call_stacks`.

### `inst_to_dict(instance: Object)`

Returns the passed `instance` converted to a [Dictionary](class_dictionary.md). Can be useful for serializing.
				
var foo = "bar"
				func _ready():
					var d = inst_to_dict(self)
					print(d.keys())
					print(d.values())

				Prints out:
				
```gdscript
[@subpath, @path, foo]
				[, res://test.gd, bar]
```

				**Note:** This function can only be used to serialize objects with an attached [GDScript](class_gdscript.md) stored in a separate file. Objects without an attached script, with a script written in another language, or with a built-in script are not supported.
				**Note:** This function is not recursive, which means that nested objects will not be represented as dictionaries. Also, properties passed by reference ([Object](class_object.md), [Dictionary](class_dictionary.md), [Array](class_array.md), and packed arrays) are copied by reference, not duplicated.

### `is_instance_of(value: Variant, type: Variant)`

Returns `true` if `value` is an instance of `type`. The `type` value must be one of the following:
				- A constant from the `Variant.Type` enumeration, for example `TYPE_INT`.
				- An [Object](class_object.md)-derived class which exists in [ClassDB](class_classdb.md), for example [Node](class_node.md).
				- A [Script](class_script.md) (you can use any class, including inner one).
				Unlike the right operand of the `is` operator, `type` can be a non-constant value. The `is` operator supports more features (such as typed arrays and dictionaries). Use the operator instead of this method if you do not need to check the type dynamically.
				**Examples:**
				
print(is_instance_of(a, TYPE_INT))
				print(is_instance_of(a, Node))
				print(is_instance_of(a, MyClass))
				print(is_instance_of(a, MyClass.InnerClass))

				**Note:** If `value` and/or `type` are freed objects (see `@GlobalScope.is_instance_valid`), or `type` is not one of the above options, this method will raise a runtime error.
				See also `@GlobalScope.typeof`, `Object.is_class`, `Object.get_script`, `Array.is_same_typed` (and other [Array](class_array.md) methods), `Dictionary.is_same_typed` (and other [Dictionary](class_dictionary.md) methods).

### `len(var: Variant)`

Returns the length of the given Variant `var`. The length can be the character count of a [String](class_string.md) or [StringName](class_stringname.md), the element count of any array type, or the size of a [Dictionary](class_dictionary.md). For every other Variant type, a run-time error is generated and execution is stopped.
				
var a = [1, 2, 3, 4]
				len(a) # Returns 4

				var b = "Hello!"
				len(b) # Returns 6

### `load(path: String)`

Returns a [Resource](class_resource.md) from the filesystem located at the absolute `path`. Unless it's already referenced elsewhere (such as in another script or in the scene), the resource is loaded from disk on function call, which might cause a slight delay, especially when loading large scenes. To avoid unnecessary delays when loading something multiple times, either store the resource in a variable or use `preload`. This method is equivalent of using `ResourceLoader.load` with `ResourceLoader.CACHE_MODE_REUSE`.
				**Note:** Resource paths can be obtained by right-clicking on a resource in the FileSystem dock and choosing "Copy Path", or by dragging the file from the FileSystem dock into the current script.
				
# Load a scene called "main" located in the root of the project directory and cache it in a variable.
				var main = load("res://main.tscn") # main will contain a PackedScene resource.

				**Important:** Relative paths are *not* relative to the script calling this method, instead it is prefixed with `"res://"`. Loading from relative paths might not work as expected.
				This function is a simplified version of `ResourceLoader.load`, which can be used for more advanced scenarios.
				**Note:** Files have to be imported into the engine first to load them using this function. If you want to load [Image](class_image.md)s at run-time, you may use `Image.load`. If you want to import audio files, you can use the snippet described in `AudioStreamMP3.data`.
				**Note:** If `ProjectSettings.editor/export/convert_text_resources_to_binary` is `true`, `@GDScript.load` will not be able to read converted files in an exported project. If you rely on run-time loading of files present within the PCK, set `ProjectSettings.editor/export/convert_text_resources_to_binary` to `false`.

### `ord(char: String)`

Returns an integer representing the Unicode code point of the given character `char`, which should be a string of length 1.
				
print(ord("A")) # Prints 65
				print(ord("🤖")) # Prints 129302

				This is the inverse of `char`. See also `String.chr` and `String.unicode_at`.

### `preload(path: String)`

Returns a [Resource](class_resource.md) from the filesystem located at `path`. During run-time, the resource is loaded when the script is being parsed. This function effectively acts as a reference to that resource. Note that this function requires `path` to be a constant [String](class_string.md). If you want to load a resource from a dynamic/variable path, use `load`.
				**Note:** Resource paths can be obtained by right-clicking on a resource in the Assets Panel and choosing "Copy Path", or by dragging the file from the FileSystem dock into the current script.
				
# Create instance of a scene.
				var diamond = preload("res://diamond.tscn").instantiate()

				**Note:** `preload` is a keyword, not a function. So you cannot access it as a [Callable](class_callable.md).

### `print_debug() vararg`

Like `@GlobalScope.print`, but includes the current stack frame when running with the debugger turned on.
				The output in the console may look like the following:
				
```gdscript
Test print
				At: res://test.gd:15:_process()
```

				See also `print_stack`, `get_stack`, and `Engine.capture_script_backtraces`.
				**Note:** By default, backtraces are only available in editor builds and debug builds. To enable them for release builds as well, you need to enable `ProjectSettings.debug/settings/gdscript/always_track_call_stacks`.

### `print_stack()`

Prints a stack trace at the current code location.
				The output in the console may look like the following:
				
```gdscript
Frame 0 - res://test.gd:16 in function '_process'
```

				See also `print_debug`, `get_stack`, and `Engine.capture_script_backtraces`.
				**Note:** By default, backtraces are only available in editor builds and debug builds. To enable them for release builds as well, you need to enable `ProjectSettings.debug/settings/gdscript/always_track_call_stacks`.

### `range() vararg`

Returns an array with the given range. `range` can be called in three ways:
				`range(n: int)`: Starts from 0, increases by steps of 1, and stops *before* `n`. The argument `n` is **exclusive**.
				`range(b: int, n: int)`: Starts from `b`, increases by steps of 1, and stops *before* `n`. The arguments `b` and `n` are **inclusive** and **exclusive**, respectively.
				`range(b: int, n: int, s: int)`: Starts from `b`, increases/decreases by steps of `s`, and stops *before* `n`. The arguments `b` and `n` are **inclusive** and **exclusive**, respectively. The argument `s` **can** be negative, but not `0`. If `s` is `0`, an error message is printed.
				`range` converts all arguments to [int](class_int.md) before processing.
				**Note:** Returns an empty array if no value meets the value constraint (e.g. `range(2, 5, -1)` or `range(5, 5, 1)`).
				**Examples:**
				
print(range(4))        # Prints [0, 1, 2, 3]
				print(range(2, 5))     # Prints [2, 3, 4]
				print(range(0, 6, 2))  # Prints [0, 2, 4]
				print(range(4, 1, -1)) # Prints [4, 3, 2]

				To iterate over an [Array](class_array.md) backwards, use:
				
var array = [3, 6, 9]
				for i in range(array.size() - 1, -1, -1):
					print(array`i`)

				Output:
				
```gdscript
9
				6
				3
```

				To iterate over [float](class_float.md), convert them in the loop.
				
for i in range (3, 0, -1):
					print(i / 10.0)

				Output:
				
```gdscript
0.3
				0.2
				0.1
```

### `type_exists(type: StringName)`

Returns `true` if the given [Object](class_object.md)-derived class exists in [ClassDB](class_classdb.md). Note that [Variant](class_variant.md) data types are not registered in [ClassDB](class_classdb.md).
				
type_exists("Sprite2D") # Returns true
				type_exists("NonExistentClass") # Returns false
