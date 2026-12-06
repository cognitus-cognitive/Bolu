# Callable

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**A built-in type representing a method or a standalone function.**

## Description

[Callable](class_callable.md) is a built-in [Variant](class_variant.md) type that represents a function. It can either be a method within an [Object](class_object.md) instance, or a custom callable used for different purposes (see `is_custom`). Like all [Variant](class_variant.md) types, it can be stored in variables and passed to other functions. It is most commonly used for signal callbacks.
		

```gdscript
func print_args(arg1, arg2, arg3 = ""):
			prints(arg1, arg2, arg3)

		func test():
			var callable = Callable(self, "print_args")
			callable.call("hello", "world")  # Prints "hello world ".
			callable.call(Vector2.UP, 42, callable)  # Prints "(0.0, -1.0) 42 Node(node.gd)::print_args"
			callable.call("invalid")  # Invalid call, should have at least 2 arguments.
```

		
```csharp
// Default parameter values are not supported.
		public void PrintArgs(Variant arg1, Variant arg2, Variant arg3 = default)
		{
			GD.PrintS(arg1, arg2, arg3);
		}

		public void Test()
		{
			// Invalid calls fail silently.
			Callable callable = new Callable(this, MethodName.PrintArgs);
			callable.Call("hello", "world"); // Default parameter values are not supported, should have 3 arguments.
			callable.Call(Vector2.Up, 42, callable); // Prints "(0, -1) 42 Node(Node.cs)::PrintArgs"
			callable.Call("invalid"); // Invalid call, should have 3 arguments.
		}
```

		In GDScript, it's possible to create lambda functions within a method. Lambda functions are custom callables that are not associated with an [Object](class_object.md) instance. Optionally, lambda functions can also be named. The name will be displayed in the debugger, or when calling `get_method`.
		
func _init():
			var my_lambda = func (message):
				print(message)

			# Prints "Hello everyone!"
			my_lambda.call("Hello everyone!")

			# Prints "Attack!", when the button_pressed signal is emitted.
			button_pressed.connect(func(): print("Attack!"))

		In GDScript, you can access methods and global functions as [Callable](class_callable.md)s:
		
tween.tween_callback(node.queue_free)  # Object methods.
		tween.tween_callback(array.clear)  # Methods of built-in types.
		tween.tween_callback(print.bind("Test"))  # Global functions.

		**Note:** [Dictionary](class_dictionary.md) does not support the above due to ambiguity with keys.
		
var dictionary = { "hello": "world" }

		# This will not work, `clear` is treated as a key.
		tween.tween_callback(dictionary.clear)

		# This will work.
		tween.tween_callback(Callable.create(dictionary, "clear"))

		**Note:** In a boolean context, a callable will evaluate to `false` if it's null (see `is_null`). Otherwise, a callable will always evaluate to `true`.

## Methods

| Return | Signature |
| :--- | :--- |
| [Callable](class_callable.md) | `bind() vararg const` |
| [Callable](class_callable.md) | `bindv(arguments: Array)` |
| [Variant](class_variant.md) | `call() vararg const` |
| `void` | `call_deferred() vararg const` |
| [Variant](class_variant.md) | `callv(arguments: Array) const` |
| [Callable](class_callable.md) | `create(variant: Variant, method: StringName) static` |
| [int](class_int.md) | `get_argument_count() const` |
| [Array](class_array.md) | `get_bound_arguments() const` |
| [int](class_int.md) | `get_bound_arguments_count() const` |
| [StringName](class_stringname.md) | `get_method() const` |
| [Object](class_object.md) | `get_object() const` |
| [int](class_int.md) | `get_object_id() const` |
| [int](class_int.md) | `get_unbound_arguments_count() const` |
| [int](class_int.md) | `hash() const` |
| [bool](class_bool.md) | `is_custom() const` |
| [bool](class_bool.md) | `is_null() const` |
| [bool](class_bool.md) | `is_standard() const` |
| [bool](class_bool.md) | `is_valid() const` |
| `void` | `rpc() vararg const` |
| `void` | `rpc_id(peer_id: int) vararg const` |
| [Callable](class_callable.md) | `unbind(argcount: int) const` |

## Method Descriptions

### `bind() vararg const`

Returns a copy of this [Callable](class_callable.md) with one or more arguments bound. When called, the bound arguments are passed *after* the arguments supplied by `call`. See also `unbind`.
				**Note:** When this method is chained with other similar methods, the order in which the argument list is modified is read from right to left.

### `bindv(arguments: Array)`

Returns a copy of this [Callable](class_callable.md) with one or more arguments bound, reading them from an array. When called, the bound arguments are passed *after* the arguments supplied by `call`. See also `unbind`.
				**Note:** When this method is chained with other similar methods, the order in which the argument list is modified is read from right to left.

### `call() vararg const`

Calls the method represented by this [Callable](class_callable.md). Arguments can be passed and should match the method's signature.

### `call_deferred() vararg const`

Calls the method represented by this [Callable](class_callable.md) in deferred mode, i.e. at the end of the current frame. Arguments can be passed and should match the method's signature.
				

```gdscript
func _ready():
					grab_focus.call_deferred()
```

				
```csharp
public override void _Ready()
				{
					Callable.From(GrabFocus).CallDeferred();
				}
```

				**Note:** Deferred calls are processed at idle time. Idle time happens mainly at the end of process and physics frames. In it, deferred calls will be run until there are none left, which means you can defer calls from other deferred calls and they'll still be run in the current idle time cycle. This means you should not call a method deferred from itself (or from a method called by it), as this causes infinite recursion the same way as if you had called the method directly.
				See also `Object.call_deferred`.

### `callv(arguments: Array) const`

Calls the method represented by this [Callable](class_callable.md). Unlike `call`, this method expects all arguments to be contained inside the `arguments` [Array](class_array.md).

### `create(variant: Variant, method: StringName) static`

Creates a new [Callable](class_callable.md) for the method named `method` in the specified `variant`. To represent a method of a built-in [Variant](class_variant.md) type, a custom callable is used (see `is_custom`). If `variant` is [Object](class_object.md), then a standard callable will be created instead.
				**Note:** This method is always necessary for the [Dictionary](class_dictionary.md) type, as property syntax is used to access its entries. You may also use this method when `variant`'s type is not known in advance (for polymorphism).

### `get_argument_count() const`

Returns the total number of arguments this [Callable](class_callable.md) should take, including optional arguments. This means that any arguments bound with `bind` are *subtracted* from the result, and any arguments unbound with `unbind` are *added* to the result.

### `get_bound_arguments() const`

Returns the array of arguments bound via successive `bind` or `unbind` calls. These arguments will be added *after* the arguments passed to the call, from which `get_unbound_arguments_count` arguments on the right have been previously excluded.
				
func get_effective_arguments(callable, call_args):
					assert(call_args.size() - callable.get_unbound_arguments_count() >= 0)
					var result = call_args.slice(0, call_args.size() - callable.get_unbound_arguments_count())
					result.append_array(callable.get_bound_arguments())
					return result

### `get_bound_arguments_count() const`

Returns the total amount of arguments bound via successive `bind` or `unbind` calls. This is the same as the size of the array returned by `get_bound_arguments`. See `get_bound_arguments` for details.
				**Note:** The `get_bound_arguments_count` and `get_unbound_arguments_count` methods can both return positive values.

### `get_method() const`

Returns the name of the method represented by this [Callable](class_callable.md). If the callable is a GDScript lambda function, returns the function's name or `"<anonymous lambda>"`.

### `get_object() const`

Returns the object on which this [Callable](class_callable.md) is called.

### `get_object_id() const`

Returns the ID of this [Callable](class_callable.md)'s object (see `Object.get_instance_id`).

### `get_unbound_arguments_count() const`

Returns the total amount of arguments unbound via successive `bind` or `unbind` calls. See `get_bound_arguments` for details.
				**Note:** The `get_bound_arguments_count` and `get_unbound_arguments_count` methods can both return positive values.

### `hash() const`

Returns the 32-bit hash value of this [Callable](class_callable.md)'s object.
				**Note:** [Callable](class_callable.md)s with equal content will always produce identical hash values. However, the reverse is not true. Returning identical hash values does *not* imply the callables are equal, because different callables can have identical hash values due to hash collisions. The engine uses a 32-bit hash algorithm for `hash`.

### `is_custom() const`

Returns `true` if this [Callable](class_callable.md) is a custom callable. Custom callables are used:
				- for binding/unbinding arguments (see `bind` and `unbind`);
				- for representing methods of built-in [Variant](class_variant.md) types (see `create`);
				- for representing global, lambda, and RPC functions in GDScript;
				- for other purposes in the core, GDExtension, and C#.

### `is_null() const`

Returns `true` if this [Callable](class_callable.md) has no target to call the method on. Equivalent to `callable == Callable()`.
				**Note:** This is *not* the same as `not is_valid()` and using `not is_null()` will *not* guarantee that this callable can be called. Use `is_valid` instead.

### `is_standard() const`

Returns `true` if this [Callable](class_callable.md) is a standard callable. This method is the opposite of `is_custom`. Returns `false` if this callable is a lambda function.

### `is_valid() const`

Returns `true` if the callable's object exists and has a valid method name assigned, or is a custom callable.

### `rpc() vararg const`

Perform an RPC (Remote Procedure Call) on all connected peers. This is used for multiplayer and is normally not available, unless the function being called has been marked as *RPC* (using `@GDScript.@rpc` or `Node.rpc_config`). Calling this method on unsupported functions will result in an error. See `Node.rpc`.

### `rpc_id(peer_id: int) vararg const`

Perform an RPC (Remote Procedure Call) on a specific peer ID (see multiplayer documentation for reference). This is used for multiplayer and is normally not available unless the function being called has been marked as *RPC* (using `@GDScript.@rpc` or `Node.rpc_config`). Calling this method on unsupported functions will result in an error. See `Node.rpc_id`.

### `unbind(argcount: int) const`

Returns a copy of this [Callable](class_callable.md) with a number of arguments unbound. In other words, when the new callable is called the last few arguments supplied by the user are ignored, according to `argcount`. The remaining arguments are passed to the callable. This allows to use the original callable in a context that attempts to pass more arguments than this callable can handle, e.g. a signal with a fixed number of arguments. See also `bind`.
				**Note:** When this method is chained with other similar methods, the order in which the argument list is modified is read from right to left.
				
func _ready():
					foo.unbind(1).call(1, 2) # Calls foo(1).
					foo.bind(3, 4).unbind(1).call(1, 2) # Calls foo(1, 3, 4), note that it does not change the arguments from bind.
