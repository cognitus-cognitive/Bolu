# Expression

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**A class that stores an expression you can execute.**

## Description

An expression can be made of any arithmetic operation, built-in math function call, method call of a passed instance, or built-in type construction call.
		An example expression text using the built-in math functions could be `sqrt(pow(3, 2) + pow(4, 2))`.
		In the following example we use a [LineEdit](class_lineedit.md) node to write our expression and show the result.
		

```gdscript
var expression = Expression.new()

		func _ready():
			$LineEdit.text_submitted.connect(self._on_text_submitted)

		func _on_text_submitted(command):
			var error = expression.parse(command)
			if error != OK:
				print(expression.get_error_text())
				return
			var result = expression.execute()
			if not expression.has_execute_failed():
				$LineEdit.text = str(result)
```

		
```csharp
private Expression _expression = new Expression();

		public override void _Ready()
		{
			GetNode<LineEdit>("LineEdit").TextSubmitted += OnTextEntered;
		}

		private void OnTextEntered(string command)
		{
			Error error = _expression.Parse(command);
			if (error != Error.Ok)
			{
				GD.Print(_expression.GetErrorText());
				return;
			}
			Variant result = _expression.Execute();
			if (!_expression.HasExecuteFailed())
			{
				GetNode<LineEdit>("LineEdit").Text = result.ToString();
			}
		}
```

## Methods

| Return | Signature |
| :--- | :--- |
| [Variant](class_variant.md) | `execute(inputs: Array = [], base_instance: Object = null, show_error: bool = true, const_calls_only: bool = false)` |
| [String](class_string.md) | `get_error_text() const` |
| [bool](class_bool.md) | `has_execute_failed() const` |
| [int](class_int.md) | `parse(expression: String, input_names: PackedStringArray = PackedStringArray())` |

## Method Descriptions

### `execute(inputs: Array = [], base_instance: Object = null, show_error: bool = true, const_calls_only: bool = false)`

Executes the expression that was previously parsed by `parse` and returns the result. Before you use the returned object, you should check if the method failed by calling `has_execute_failed`.
				If you defined input variables in `parse`, you can specify their values in the inputs array, in the same order.

### `get_error_text() const`

Returns the error text if `parse` or `execute` has failed.

### `has_execute_failed() const`

Returns `true` if `execute` has failed.

### `parse(expression: String, input_names: PackedStringArray = PackedStringArray())`

Parses the expression and returns an `Error` code.
				You can optionally specify names of variables that may appear in the expression with `input_names`, so that you can bind them when it gets executed.
