# OggPacketSequence

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**A sequence of Ogg packets.**

## Description

A sequence of Ogg packets.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [PackedInt64Array](class_packedint64array.md) | `granule_positions` | `PackedInt64Array()` |
| `Array[]` | `packet_data` | `[]` |
| [float](class_float.md) | `sampling_rate` | `0.0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [float](class_float.md) | `get_length() const` |

## Property Descriptions

### `granule_positions` (`PackedInt64Array`)

Contains the granule positions for each page in this packet sequence.

### `packet_data` (`Array[]`)

Contains the raw packets that make up this OggPacketSequence.

### `sampling_rate` (`float`)

Holds sample rate information about this sequence. Must be set by another class that actually understands the codec.

## Method Descriptions

### `get_length() const`

The length of this stream, in seconds.
