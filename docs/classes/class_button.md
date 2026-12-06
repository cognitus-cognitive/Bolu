# Button

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [BaseButton](class_basebutton.md)

**A themed button that can contain text and an icon.**

## Description

[Button](class_button.md) is the standard themed button. It can contain text and an icon, and it will display them according to the current [Theme](class_theme.md).
		**Example:** Create a button and connect a method that will be called when the button is pressed:
		

```gdscript
func _ready():
			var button = Button.new()
			button.text = "Click me"
			button.pressed.connect(_button_pressed)
			add_child(button)

		func _button_pressed():
			print("Hello world!")
```

		
```csharp
public override void _Ready()
		{
			var button = new Button();
			button.Text = "Click me";
			button.Pressed += ButtonPressed;
			AddChild(button);
		}

		private void ButtonPressed()
		{
			GD.Print("Hello world!");
		}
```

		See also [BaseButton](class_basebutton.md) which contains common properties and methods associated with this node.
		**Note:** Buttons support multitouch via touch input, allowing multiple buttons to be pressed at the same time. Otherwise, mouse input is used, limiting interaction to one button press at a time.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `alignment` | `1` |
| [int](class_int.md) | `autowrap_mode` | `0` |
| [int](class_int.md) | `autowrap_trim_flags` | `128` |
| [bool](class_bool.md) | `clip_text` | `false` |
| [bool](class_bool.md) | `expand_icon` | `false` |
| [bool](class_bool.md) | `flat` | `false` |
| [Texture2D](class_texture2d.md) | `icon` | `—` |
| [int](class_int.md) | `icon_alignment` | `0` |
| [String](class_string.md) | `language` | `""` |
| [String](class_string.md) | `text` | `""` |
| [int](class_int.md) | `text_direction` | `0` |
| [int](class_int.md) | `text_overrun_behavior` | `0` |
| [int](class_int.md) | `vertical_icon_alignment` | `1` |

## Property Descriptions

### `alignment` (`int`)

Text alignment policy for the button's text.

### `autowrap_mode` (`int`)

If set to something other than `TextServer.AUTOWRAP_OFF`, the text gets wrapped inside the node's bounding rectangle.

### `autowrap_trim_flags` (`int`)

Autowrap space trimming flags. See `TextServer.BREAK_TRIM_START_EDGE_SPACES` and `TextServer.BREAK_TRIM_END_EDGE_SPACES` for more info.

### `clip_text` (`bool`)

If `true`, text that is too large to fit the button is clipped horizontally. If `false`, the button will always be wide enough to hold the text. The text is not vertically clipped, and the button's height is not affected by this property.

### `expand_icon` (`bool`)

When enabled, the button's icon will expand/shrink to fit the button's size while keeping its aspect. See also `icon_max_width`.

### `flat` (`bool`)

Flat buttons don't display decoration.

### `icon` (`Texture2D`)

Button's icon, if text is present the icon will be placed before the text.
			To edit margin and spacing of the icon, use `h_separation` theme property and `content_margin_*` properties of the used [StyleBox](class_stylebox.md)es.

### `icon_alignment` (`int`)

Specifies if the icon should be aligned horizontally to the left, right, or center of a button. Uses the same `HorizontalAlignment` constants as the text alignment. If centered horizontally and vertically, text will draw on top of the icon.

### `language` (`String`)

Language code used for line-breaking and text shaping algorithms. If left empty, the current locale is used instead.

### `text` (`String`)

The button's text that will be displayed inside the button's area.

### `text_direction` (`int`)

Base text writing direction.

### `text_overrun_behavior` (`int`)

Sets the clipping behavior when the text exceeds the node's bounding rectangle.

### `vertical_icon_alignment` (`int`)

Specifies if the icon should be aligned vertically to the top, bottom, or center of a button. Uses the same `VerticalAlignment` constants as the text alignment. If centered horizontally and vertically, text will draw on top of the icon.
