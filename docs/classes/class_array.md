# Array

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**A built-in data structure that holds a sequence of elements.**

## Description

An array data structure that can contain a sequence of elements of any [Variant](class_variant.md) type by default. Values can optionally be constrained to a specific type by creating a *typed array*. Elements are accessed by a numerical index starting at `0`. Negative indices are used to count from the back (`-1` is the last element, `-2` is the second to last, etc.).
		

```gdscript
var array = ["First", 2, 3, "Last"]
		print(array`0`)  # Prints "First"
		print(array`2`)  # Prints 3
		print(array[-1]) # Prints "Last"

		array`1` = "Second"
		print(array`1`)  # Prints "Second"
		print(array[-3]) # Prints "Second"

		# This typed array can only contain integers.
		# Attempting to add any other type will result in an error.
		var typed_array: Array[int](class_int.md) = [1, 2, 3]
```

		
```csharp
Bolu.Collections.Array array = ["First", 2, 3, "Last"];
		GD.Print(array`0`); // Prints "First"
		GD.Print(array`2`); // Prints 3
		GD.Print(array[^1]); // Prints "Last"

		array`1` = "Second";
		GD.Print(array`1`); // Prints "Second"
		GD.Print(array[^3]); // Prints "Second"

		// This typed array can only contain integers.
		// Attempting to add any other type will result in an error.
		Bolu.Collections.Array<int> typedArray = [1, 2, 3];
```

		**Note:** Arrays are always passed by **reference**. To get a copy of an array that can be modified independently of the original array, use `duplicate`.
		**Note:** Erasing elements while iterating over arrays is **not** supported and will result in unpredictable behavior.
		**Note:** In a boolean context, an array will evaluate to `false` if it's empty (`[]`). Otherwise, an array will always evaluate to `true`.
		**Differences between packed arrays, typed arrays, and untyped arrays:** Packed arrays are generally faster to iterate on and modify compared to a typed array of the same type (e.g. [PackedInt64Array](class_packedint64array.md) versus `Array[int](class_int.md)`). Also, packed arrays consume less memory. As a downside, packed arrays are less flexible as they don't offer as many convenience methods such as `Array.map`. Typed arrays are in turn faster to iterate on and modify than untyped arrays.

## Methods

| Return | Signature |
| :--- | :--- |
| [bool](class_bool.md) | `all(method: Callable) const` |
| [bool](class_bool.md) | `any(method: Callable) const` |
| `void` | `append(value: Variant)` |
| `void` | `append_array(array: Array)` |
| `void` | `assign(array: Array)` |
| [Variant](class_variant.md) | `back() const` |
| [int](class_int.md) | `bsearch(value: Variant, before: bool = true) const` |
| [int](class_int.md) | `bsearch_custom(value: Variant, func: Callable, before: bool = true) const` |
| `void` | `clear()` |
| [int](class_int.md) | `count(value: Variant) const` |
| [Array](class_array.md) | `duplicate(deep: bool = false) const` |
| [Array](class_array.md) | `duplicate_deep(deep_subresources_mode: int = 1) const` |
| `void` | `erase(value: Variant)` |
| `void` | `fill(value: Variant)` |
| [Array](class_array.md) | `filter(method: Callable) const` |
| [int](class_int.md) | `find(what: Variant, from: int = 0) const` |
| [int](class_int.md) | `find_custom(method: Callable, from: int = 0) const` |
| [Variant](class_variant.md) | `front() const` |
| [Variant](class_variant.md) | `get(index: int) const` |
| [int](class_int.md) | `get_typed_builtin() const` |
| [StringName](class_stringname.md) | `get_typed_class_name() const` |
| [Variant](class_variant.md) | `get_typed_script() const` |
| [bool](class_bool.md) | `has(value: Variant) const` |
| [int](class_int.md) | `hash() const` |
| [int](class_int.md) | `insert(position: int, value: Variant)` |
| [bool](class_bool.md) | `is_empty() const` |
| [bool](class_bool.md) | `is_read_only() const` |
| [bool](class_bool.md) | `is_same_typed(array: Array) const` |
| [bool](class_bool.md) | `is_typed() const` |
| `void` | `make_read_only()` |
| [Array](class_array.md) | `map(method: Callable) const` |
| [Variant](class_variant.md) | `max() const` |
| [Variant](class_variant.md) | `min() const` |
| [Variant](class_variant.md) | `pick_random() const` |
| [Variant](class_variant.md) | `pop_at(position: int)` |
| [Variant](class_variant.md) | `pop_back()` |
| [Variant](class_variant.md) | `pop_front()` |
| `void` | `push_back(value: Variant)` |
| `void` | `push_front(value: Variant)` |
| [Variant](class_variant.md) | `reduce(method: Callable, accum: Variant = null) const` |
| `void` | `remove_at(position: int)` |
| [int](class_int.md) | `resize(size: int)` |
| `void` | `reverse()` |
| [int](class_int.md) | `rfind(what: Variant, from: int = -1) const` |
| [int](class_int.md) | `rfind_custom(method: Callable, from: int = -1) const` |
| `void` | `set(index: int, value: Variant)` |
| `void` | `shuffle()` |
| [int](class_int.md) | `size() const` |
| [Array](class_array.md) | `slice(begin: int, end: int = 2147483647, step: int = 1, deep: bool = false) const` |
| `void` | `sort()` |
| `void` | `sort_custom(func: Callable)` |

## Method Descriptions

### `all(method: Callable) const`

Calls the given [Callable](class_callable.md) on each element in the array and returns `true` if the [Callable](class_callable.md) returns `true` for *all* elements in the array. If the [Callable](class_callable.md) returns `false` for one array element or more, this method returns `false`.
				The `method` should take one [Variant](class_variant.md) parameter (the current array element) and return a [bool](class_bool.md).
				

```gdscript
func greater_than_5(number):
					return number > 5

				func _ready():
					print([6, 10, 6].all(greater_than_5)) # Prints true (3/3 elements evaluate to true).
					print([4, 10, 4].all(greater_than_5)) # Prints false (1/3 elements evaluate to true).
					print([4, 4, 4].all(greater_than_5))  # Prints false (0/3 elements evaluate to true).
					print([].all(greater_than_5))         # Prints true (0/0 elements evaluate to true).

					# Same as the first line above, but using a lambda function.
					print([6, 10, 6].all(func(element): return element > 5)) # Prints true
```

				
```csharp
private static bool GreaterThan5(int number)
				{
					return number > 5;
				}

				public override void _Ready()
				{
					// Prints True (3/3 elements evaluate to true).
					GD.Print(new Bolu.Collections.Array<int> { 6, 10, 6 }.All(GreaterThan5));
					// Prints False (1/3 elements evaluate to true).
					GD.Print(new Bolu.Collections.Array<int> { 4, 10, 4 }.All(GreaterThan5));
					// Prints False (0/3 elements evaluate to true).
					GD.Print(new Bolu.Collections.Array<int> { 4, 4, 4 }.All(GreaterThan5));
					// Prints True (0/0 elements evaluate to true).
					GD.Print(new Bolu.Collections.Array<int> { }.All(GreaterThan5));

					// Same as the first line above, but using a lambda function.
					GD.Print(new Bolu.Collections.Array<int> { 6, 10, 6 }.All(element => element > 5)); // Prints True
				}
```

				See also `any`, `filter`, `map` and `reduce`.
				**Note:** Unlike relying on the size of an array returned by `filter`, this method will return as early as possible to improve performance (especially with large arrays).
				**Note:** For an empty array, this method `always`(https://en.wikipedia.org/wiki/Vacuous_truth) returns `true`.

### `any(method: Callable) const`

Calls the given [Callable](class_callable.md) on each element in the array and returns `true` if the [Callable](class_callable.md) returns `true` for *one or more* elements in the array. If the [Callable](class_callable.md) returns `false` for all elements in the array, this method returns `false`.
				The `method` should take one [Variant](class_variant.md) parameter (the current array element) and return a [bool](class_bool.md).
				
func greater_than_5(number):
					return number > 5

				func _ready():
					print([6, 10, 6].any(greater_than_5)) # Prints true (3 elements evaluate to true).
					print([4, 10, 4].any(greater_than_5)) # Prints true (1 elements evaluate to true).
					print([4, 4, 4].any(greater_than_5))  # Prints false (0 elements evaluate to true).
					print([].any(greater_than_5))         # Prints false (0 elements evaluate to true).

					# Same as the first line above, but using a lambda function.
					print([6, 10, 6].any(func(number): return number > 5)) # Prints true

				See also `all`, `filter`, `map` and `reduce`.
				**Note:** Unlike relying on the size of an array returned by `filter`, this method will return as early as possible to improve performance (especially with large arrays).
				**Note:** For an empty array, this method always returns `false`.

### `append(value: Variant)`

Appends `value` at the end of the array (alias of `push_back`).

### `append_array(array: Array)`

Appends another `array` at the end of this array.
				
var numbers = [1, 2, 3]
				var extra = [4, 5, 6]
				numbers.append_array(extra)
				print(numbers) # Prints [1, 2, 3, 4, 5, 6]

### `assign(array: Array)`

Assigns elements of another `array` into the array. Resizes the array to match `array`. Performs type conversions if the array is typed.

### `back() const`

Returns the last element of the array. If the array is empty, fails and returns `null`. See also `front`.
				**Note:** Unlike with the `[]` operator (`array[-1]`), an error is generated without stopping project execution.

### `bsearch(value: Variant, before: bool = true) const`

Returns the index of `value` in the sorted array. If it cannot be found, returns where `value` should be inserted to keep the array sorted. The algorithm used is [binary search](https://en.wikipedia.org/wiki/Binary_search_algorithm).
				If `before` is `true` (as by default), the returned index comes before all existing elements equal to `value` in the array.
				
var numbers = [2, 4, 8, 10]
				var idx = numbers.bsearch(7)

				numbers.insert(idx, 7)
				print(numbers) # Prints [2, 4, 7, 8, 10]

				var fruits = ["Apple", "Lemon", "Lemon", "Orange"]
				print(fruits.bsearch("Lemon", true))  # Prints 1, points at the first "Lemon".
				print(fruits.bsearch("Lemon", false)) # Prints 3, points at "Orange".

				**Note:** Calling `bsearch` on an *unsorted* array will result in unexpected behavior. Use `sort` before calling this method.

### `bsearch_custom(value: Variant, func: Callable, before: bool = true) const`

Returns the index of `value` in the sorted array. If it cannot be found, returns where `value` should be inserted to keep the array sorted (using `func` for the comparisons). The algorithm used is [binary search](https://en.wikipedia.org/wiki/Binary_search_algorithm).
				Similar to `sort_custom`, `func` is called as many times as necessary, receiving one array element and `value` as arguments. The function should return `true` if the array element should be *behind* `value`, otherwise it should return `false`.
				If `before` is `true` (as by default), the returned index comes before all existing elements equal to `value` in the array.
				
func sort_by_amount(a, b):
					if a`1` < b`1`:
						return true
					return false

				func _ready():
					var my_items = [["Tomato", 2], ["Kiwi", 5], ["Rice", 9]]

					var apple = ["Apple", 5]
					# "Apple" is inserted before "Kiwi".
					my_items.insert(my_items.bsearch_custom(apple, sort_by_amount, true), apple)

					var banana = ["Banana", 5]
					# "Banana" is inserted after "Kiwi".
					my_items.insert(my_items.bsearch_custom(banana, sort_by_amount, false), banana)

					# Prints [["Tomato", 2], ["Apple", 5], ["Kiwi", 5], ["Banana", 5], ["Rice", 9]]
					print(my_items)

				**Note:** Calling `bsearch_custom` on an *unsorted* array will result in unexpected behavior. Use `sort_custom` with `func` before calling this method.

### `clear()`

Removes all elements from the array. This is equivalent to using `resize` with a size of `0`.

### `count(value: Variant) const`

Returns the number of times an element is in the array.
				To count how many elements in an array satisfy a condition, see `reduce`.

### `duplicate(deep: bool = false) const`

Returns a new copy of the array.
				By default, a **shallow** copy is returned: all nested [Array](class_array.md), [Dictionary](class_dictionary.md), and [Resource](class_resource.md) elements are shared with the original array. Modifying any of those in one array will also affect them in the other.
				If `deep` is `true`, a **deep** copy is returned: all nested arrays and dictionaries are also duplicated (recursively). Any [Resource](class_resource.md) is still shared with the original array, though.

### `duplicate_deep(deep_subresources_mode: int = 1) const`

Duplicates this array, deeply, like `duplicate` when passing `true`, with extra control over how subresources are handled.
				`deep_subresources_mode` must be one of the values from `Resource.DeepDuplicateMode`. By default, only internal resources will be duplicated (recursively).

### `erase(value: Variant)`

Finds and removes the first occurrence of `value` from the array. If `value` does not exist in the array, nothing happens. To remove an element by index, use `remove_at` instead.
				**Note:** This method shifts every element's index after the removed `value` back, which may have a noticeable performance cost, especially on larger arrays.
				**Note:** Erasing elements while iterating over arrays is **not** supported and will result in unpredictable behavior.

### `fill(value: Variant)`

Assigns the given `value` to all elements in the array.
				This method can often be combined with `resize` to create an array with a given size and initialized elements:
				

```gdscript
var array = []
				array.resize(5)
				array.fill(2)
				print(array) # Prints [2, 2, 2, 2, 2]
```

				
```csharp
Bolu.Collections.Array array = [];
				array.Resize(5);
				array.Fill(2);
				GD.Print(array); // Prints [2, 2, 2, 2, 2]
```

				**Note:** If `value` is a [Variant](class_variant.md) passed by reference ([Object](class_object.md)-derived, [Array](class_array.md), [Dictionary](class_dictionary.md), etc.), the array will be filled with references to the same `value`, which are not duplicates.

### `filter(method: Callable) const`

Calls the given [Callable](class_callable.md) on each element in the array and returns a new, filtered [Array](class_array.md).
				The `method` receives one of the array elements as an argument, and should return `true` to add the element to the filtered array, or `false` to exclude it.
				
func is_even(number):
					return number % 2 == 0

				func _ready():
					print([1, 4, 5, 8].filter(is_even)) # Prints [4, 8]

					# Same as above, but using a lambda function.
					print([1, 4, 5, 8].filter(func(number): return number % 2 == 0))

				See also `any`, `all`, `map` and `reduce`.

### `find(what: Variant, from: int = 0) const`

Returns the index of the **first** occurrence of `what` in this array, or `-1` if there are none. The search's start can be specified with `from`, continuing to the end of the array.
				**Note:** If you just want to know whether the array contains `what`, use `has` (`Contains` in C#). In GDScript, you may also use the `in` operator.
				**Note:** For performance reasons, the search is affected by `what`'s `Variant.Type`. For example, `7` ([int](class_int.md)) and `7.0` ([float](class_float.md)) are not considered equal for this method.

### `find_custom(method: Callable, from: int = 0) const`

Returns the index of the **first** element in the array that causes `method` to return `true`, or `-1` if there are none. The search's start can be specified with `from`, continuing to the end of the array.
				`method` is a callable that takes an element of the array, and returns a [bool](class_bool.md).
				**Note:** If you just want to know whether the array contains *anything* that satisfies `method`, use `any`.
				

```gdscript
func is_even(number):
					return number % 2 == 0

				func _ready():
					print([1, 3, 4, 7].find_custom(is_even.bind())) # Prints 2

				# Another example using `bind()` to pass an additional parameter:
				func is_specific_number(number, expected):
					return number == expected

				func _ready():
					print([1, 3, 4, 7].find_custom(is_specific_number.bind(4))) # Prints 2
```

### `front() const`

Returns the first element of the array. If the array is empty, fails and returns `null`. See also `back`.
				**Note:** Unlike with the `[]` operator (`array`0``), an error is generated without stopping project execution.

### `get(index: int) const`

Returns the element at the given `index` in the array. If `index` is out-of-bounds or negative, this method fails and returns `null`.
				This method is similar (but not identical) to the `[]` operator. Most notably, when this method fails, it doesn't pause project execution if run from the editor.

### `get_typed_builtin() const`

Returns the built-in [Variant](class_variant.md) type of the typed array as a `Variant.Type` constant. If the array is not typed, returns `TYPE_NIL`. See also `is_typed`.

### `get_typed_class_name() const`

Returns the **built-in** class name of the typed array, if the built-in [Variant](class_variant.md) type `TYPE_OBJECT`. Otherwise, returns an empty [StringName](class_stringname.md). See also `is_typed` and `Object.get_class`.

### `get_typed_script() const`

Returns the [Script](class_script.md) instance associated with this typed array, or `null` if it does not exist. See also `is_typed`.

### `has(value: Variant) const`

Returns `true` if the array contains the given `value`.
				

```gdscript
print(["inside", 7].has("inside"))  # Prints true
				print(["inside", 7].has("outside")) # Prints false
				print(["inside", 7].has(7))         # Prints true
				print(["inside", 7].has("7"))       # Prints false
```

				
```csharp
Bolu.Collections.Array arr = ["inside", 7];
				// By C# convention, this method is renamed to `Contains`.
				GD.Print(arr.Contains("inside"));  // Prints True
				GD.Print(arr.Contains("outside")); // Prints False
				GD.Print(arr.Contains(7));         // Prints True
				GD.Print(arr.Contains("7"));       // Prints False
```

				In GDScript, this is equivalent to the `in` operator:
				
if 4 in [2, 4, 6, 8]:
					print("4 is here!") # Will be printed.

				**Note:** For performance reasons, the search is affected by the `value`'s `Variant.Type`. For example, `7` ([int](class_int.md)) and `7.0` ([float](class_float.md)) are not considered equal for this method.

### `hash() const`

Returns a hashed 32-bit integer value representing the array and its contents.
				**Note:** Arrays with equal hash values are *not* guaranteed to be the same, as a result of hash collisions. On the contrary, arrays with different hash values are guaranteed to be different.

### `insert(position: int, value: Variant)`

Inserts a new element (`value`) at a given index (`position`) in the array. `position` should be between `0` and the array's `size`. If negative, `position` is considered relative to the end of the array.
				Returns `OK` on success, or one of the other `Error` constants if this method fails.
				**Note:** Every element's index after `position` needs to be shifted forward, which may have a noticeable performance cost, especially on larger arrays.

### `is_empty() const`

Returns `true` if the array is empty (`[]`). See also `size`.

### `is_read_only() const`

Returns `true` if the array is read-only. See `make_read_only`.
				In GDScript, arrays are automatically read-only if declared with the `const` keyword.

### `is_same_typed(array: Array) const`

Returns `true` if this array is typed the same as the given `array`. See also `is_typed`.

### `is_typed() const`

Returns `true` if the array is typed. Typed arrays can only contain elements of a specific type, as defined by the typed array constructor. The methods of a typed array are still expected to return a generic [Variant](class_variant.md).
				In GDScript, it is possible to define a typed array with static typing:
				
var numbers: Array[float](class_float.md) = [0.2, 4.2, -2.0]
				print(numbers.is_typed()) # Prints true

### `make_read_only()`

Makes the array read-only. The array's elements cannot be overridden with different values, and their order cannot change. Does not apply to nested elements, such as dictionaries.
				In GDScript, arrays are automatically read-only if declared with the `const` keyword.

### `map(method: Callable) const`

Calls the given [Callable](class_callable.md) for each element in the array and returns a new array filled with values returned by the `method`.
				The `method` should take one [Variant](class_variant.md) parameter (the current array element) and can return any [Variant](class_variant.md).
				
func double(number):
					return number * 2

				func _ready():
					print([1, 2, 3].map(double)) # Prints [2, 4, 6]

					# Same as above, but using a lambda function.
					print([1, 2, 3].map(func(element): return element * 2))

				See also `filter`, `reduce`, `any` and `all`.

### `max() const`

Returns the maximum value contained in the array, if all elements can be compared. Otherwise, returns `null`. See also `min`.
				To find the maximum value using a custom comparator, you can use `reduce`.

### `min() const`

Returns the minimum value contained in the array, if all elements can be compared. Otherwise, returns `null`. See also `max`.

### `pick_random() const`

Returns a random element from the array. Generates an error and returns `null` if the array is empty.
				

```gdscript
# May print 1, 2, 3.25, or "Hi".
				print([1, 2, 3.25, "Hi"].pick_random())
```

				
```csharp
Bolu.Collections.Array array = [1, 2, 3.25f, "Hi"];
				GD.Print(array.PickRandom()); // May print 1, 2, 3.25, or "Hi".
```

				**Note:** Like many similar functions in the engine (such as `@GlobalScope.randi` or `shuffle`), this method uses a common, global random seed. To get a predictable outcome from this method, see `@GlobalScope.seed`.

### `pop_at(position: int)`

Removes and returns the element of the array at index `position`. If negative, `position` is considered relative to the end of the array. Returns `null` if the array is empty. If `position` is out of bounds, an error message is also generated.
				**Note:** This method shifts every element's index after `position` back, which may have a noticeable performance cost, especially on larger arrays.

### `pop_back()`

Removes and returns the last element of the array. Returns `null` if the array is empty, without generating an error. See also `pop_front`.

### `pop_front()`

Removes and returns the first element of the array. Returns `null` if the array is empty, without generating an error. See also `pop_back`.
				**Note:** This method shifts every other element's index back, which may have a noticeable performance cost, especially on larger arrays.

### `push_back(value: Variant)`

Appends an element at the end of the array. See also `push_front`.

### `push_front(value: Variant)`

Adds an element at the beginning of the array. See also `push_back`.
				**Note:** This method shifts every other element's index forward, which may have a noticeable performance cost, especially on larger arrays.

### `reduce(method: Callable, accum: Variant = null) const`

Calls the given [Callable](class_callable.md) for each element in array, accumulates the result in `accum`, then returns it.
				The `method` takes two arguments: the current value of `accum` and the current array element. If `accum` is `null` (as by default), the iteration will start from the second element, with the first one used as initial value of `accum`.
				
func sum(accum, number):
					return accum + number

				func _ready():
					print([1, 2, 3].reduce(sum, 0))  # Prints 6
					print([1, 2, 3].reduce(sum, 10)) # Prints 16

					# Same as above, but using a lambda function.
					print([1, 2, 3].reduce(func(accum, number): return accum + number, 10))

				If `max` is not desirable, this method may also be used to implement a custom comparator:
				
func _ready():
					var arr = [Vector2i(5, 0), Vector2i(3, 4), Vector2i(1, 2)]

					var longest_vec = arr.reduce(func(max, vec): return vec if is_length_greater(vec, max) else max)
					print(longest_vec) # Prints (3, 4)

				func is_length_greater(a, b):
					return a.length() > b.length()

				This method can also be used to count how many elements in an array satisfy a certain condition, similar to `count`:
				
func is_even(number):
					return number % 2 == 0

				func _ready():
					var arr = [1, 2, 3, 4, 5]
					# If the current element is even, increment count, otherwise leave count the same.
					var even_count = arr.reduce(func(count, next): return count + 1 if is_even(next) else count, 0)
					print(even_count) # Prints 2

				See also `map`, `filter`, `any`, and `all`.

### `remove_at(position: int)`

Removes the element from the array at the given index (`position`). If the index is out of bounds, this method fails. If the index is negative, `position` is considered relative to the end of the array.
				If you need to return the removed element, use `pop_at`. To remove an element by value, use `erase` instead.
				**Note:** This method shifts every element's index after `position` back, which may have a noticeable performance cost, especially on larger arrays.

### `resize(size: int)`

Sets the array's number of elements to `size`. If `size` is smaller than the array's current size, the elements at the end are removed. If `size` is greater, new default elements (usually `null`) are added, depending on the array's type.
				Returns `OK` on success, or one of the following `Error` constants if this method fails: `ERR_LOCKED` if the array is read-only, `ERR_INVALID_PARAMETER` if the size is negative, or `ERR_OUT_OF_MEMORY` if allocations fail. Use `size` to find the actual size of the array after resize.
				**Note:** Calling this method once and assigning the new values is faster than calling `append` for every new element.

### `reverse()`

Reverses the order of all elements in the array.

### `rfind(what: Variant, from: int = -1) const`

Returns the index of the **last** occurrence of `what` in this array, or `-1` if there are none. The search's start can be specified with `from`, continuing to the beginning of the array. This method is the reverse of `find`.

### `rfind_custom(method: Callable, from: int = -1) const`

Returns the index of the **last** element of the array that causes `method` to return `true`, or `-1` if there are none. The search's start can be specified with `from`, continuing to the beginning of the array. This method is the reverse of `find_custom`.

### `set(index: int, value: Variant)`

Sets the value of the element at the given `index` to the given `value`. This will not change the size of the array, it only changes the value at an index already in the array. This is the same as using the `[]` operator (`array`index` = value`).

### `shuffle()`

Shuffles all elements of the array in a random order.
				**Note:** Like many similar functions in the engine (such as `@GlobalScope.randi` or `pick_random`), this method uses a common, global random seed. To get a predictable outcome from this method, see `@GlobalScope.seed`.

### `size() const`

Returns the number of elements in the array. Empty arrays (`[]`) always return `0`. See also `is_empty`.

### `slice(begin: int, end: int = 2147483647, step: int = 1, deep: bool = false) const`

Returns a new [Array](class_array.md) containing this array's elements, from index `begin` (inclusive) to `end` (exclusive), every `step` elements.
				If either `begin` or `end` are negative, their value is relative to the end of the array.
				If `step` is negative, this method iterates through the array in reverse, returning a slice ordered backwards. For this to work, `begin` must be greater than `end`.
				If `deep` is `true`, all nested [Array](class_array.md) and [Dictionary](class_dictionary.md) elements in the slice are duplicated from the original, recursively. See also `duplicate`.
				
var letters = ["A", "B", "C", "D", "E", "F"]

				print(letters.slice(0, 2))  # Prints ["A", "B"]
				print(letters.slice(2, -2)) # Prints ["C", "D"]
				print(letters.slice(-2, 6)) # Prints ["E", "F"]

				print(letters.slice(0, 6, 2))  # Prints ["A", "C", "E"]
				print(letters.slice(4, 1, -1)) # Prints ["E", "D", "C"]

### `sort()`

Sorts the array in ascending order. The final order is dependent on the "less than" (`<`) comparison between elements.
				

```gdscript
var numbers = [10, 5, 2.5, 8]
				numbers.sort()
				print(numbers) # Prints [2.5, 5, 8, 10]
```

				
```csharp
Bolu.Collections.Array numbers = [10, 5, 2.5, 8];
				numbers.Sort();
				GD.Print(numbers); // Prints [2.5, 5, 8, 10]
```

				**Note:** The sorting algorithm used is not `stable`(https://en.wikipedia.org/wiki/Sorting_algorithm#Stability). This means that equivalent elements (such as `2` and `2.0`) may have their order changed when calling `sort`.

### `sort_custom(func: Callable)`

Sorts the array using a custom [Callable](class_callable.md).
				`func` is called as many times as necessary, receiving two array elements as arguments. The function should return `true` if the first element should be moved *before* the second one, otherwise it should return `false`.
				
func sort_ascending(a, b):
					if a`1` < b`1`:
						return true
					return false

				func _ready():
					var my_items = [["Tomato", 5], ["Apple", 9], ["Rice", 4]]
					my_items.sort_custom(sort_ascending)
					print(my_items) # Prints [["Rice", 4], ["Tomato", 5], ["Apple", 9]]

					# Sort descending, using a lambda function.
					my_items.sort_custom(func(a, b): return a`1` > b`1`)
					print(my_items) # Prints [["Apple", 9], ["Tomato", 5], ["Rice", 4]]

				It may also be necessary to use this method to sort strings by natural order, with `String.naturalnocasecmp_to`, as in the following example:
				
var files = ["newfile1", "newfile2", "newfile10", "newfile11"]
				files.sort_custom(func(a, b): return a.naturalnocasecmp_to(b) < 0)
				print(files) # Prints ["newfile1", "newfile2", "newfile10", "newfile11"]

				**Note:** In C#, this method is not supported.
				**Note:** The sorting algorithm used is not `stable`(https://en.wikipedia.org/wiki/Sorting_algorithm#Stability). This means that values considered equal may have their order changed when calling this method.
				**Note:** You should not randomize the return value of `func`, as the heapsort algorithm expects a consistent result. Randomizing the return value will result in unexpected behavior.
