# RDFramebufferPass

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Framebuffer pass attachment description (used by [RenderingDevice](class_renderingdevice.md)).**

## Description

This class contains the list of attachment descriptions for a framebuffer pass. Each points with an index to a previously supplied list of texture attachments.
		Multipass framebuffers can optimize some configurations in mobile. On desktop, they provide little to no advantage.
		This object is used by [RenderingDevice](class_renderingdevice.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [PackedInt32Array](class_packedint32array.md) | `color_attachments` | `PackedInt32Array()` |
| [int](class_int.md) | `depth_attachment` | `-1` |
| [PackedInt32Array](class_packedint32array.md) | `input_attachments` | `PackedInt32Array()` |
| [PackedInt32Array](class_packedint32array.md) | `preserve_attachments` | `PackedInt32Array()` |
| [PackedInt32Array](class_packedint32array.md) | `resolve_attachments` | `PackedInt32Array()` |

## Enumerations & Constants

- `ATTACHMENT_UNUSED = -1` — Attachment is unused.

## Property Descriptions

### `color_attachments` (`PackedInt32Array`)

Color attachments in order starting from 0. If this attachment is not used by the shader, pass ATTACHMENT_UNUSED to skip.

### `depth_attachment` (`int`)

Depth attachment. ATTACHMENT_UNUSED should be used if no depth buffer is required for this pass.

### `input_attachments` (`PackedInt32Array`)

Used for multipass framebuffers (more than one render pass). Converts an attachment to an input. Make sure to also supply it properly in the [RDUniform](class_rduniform.md) for the uniform set.

### `preserve_attachments` (`PackedInt32Array`)

Attachments to preserve in this pass (otherwise they are erased).

### `resolve_attachments` (`PackedInt32Array`)

If the color attachments are multisampled, non-multisampled resolve attachments can be provided.
