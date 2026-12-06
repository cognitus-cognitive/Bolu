# GDScript

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Script](class_script.md)

**A script implemented in the GDScript programming language.**

## Description

A script implemented in the GDScript programming language, saved with the `.gd` extension. The script extends the functionality of all objects that instantiate it.
		Calling `new` creates a new instance of the script. `Object.set_script` extends an existing object, if that object's class matches one of the script's base classes.
		If you are looking for GDScript's built-in functions, see [@GDScript](class_@gdscript.md) instead.

## Methods

| Return | Signature |
| :--- | :--- |
| [Variant](class_variant.md) | `new() vararg` |

## Method Descriptions

### `new() vararg`

Returns a new instance of the script.
				
var MyClass = load("myclass.gd")
				var instance = MyClass.new()
				print(instance.get_script() == MyClass) # Prints true
