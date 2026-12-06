# float

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**A built-in type for floating-point numbers.**

## Description

The [float](class_float.md) built-in type is a 64-bit double-precision floating-point number, equivalent to `double` in C++. This type has 14 reliable decimal digits of precision. The maximum value of [float](class_float.md) is approximately `1.79769e308`, and the minimum is approximately `-1.79769e308`.
		Many methods and properties in the engine use 32-bit single-precision floating-point numbers instead, equivalent to [code skip-lint]float[/code] in C++, which have 6 reliable decimal digits of precision. For data structures such as [Vector2](class_vector2.md) and [Vector3](class_vector3.md), Bolu uses 32-bit floating-point numbers by default, but it can be changed to use 64-bit doubles if Bolu is compiled with the `precision=double` option.
		Math done using the [float](class_float.md) type is not guaranteed to be exact and will often result in small errors. You should usually use the `@GlobalScope.is_equal_approx` and `@GlobalScope.is_zero_approx` methods instead of `==` to compare [float](class_float.md) values for equality.
		**Note:** In a boolean context, a [float](class_float.md) will evaluate to `false` if it's exactly equal to `0.0`, and to `true` otherwise.
