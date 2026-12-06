# DampedSpringJoint2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Joint2D](class_joint2d.md)

**A physics joint that connects two 2D physics bodies with a spring-like force.**

## Description

A physics joint that connects two 2D physics bodies with a spring-like force. This behaves like a spring that always wants to stretch to a given length.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `damping` | `1.0` |
| [float](class_float.md) | `length` | `50.0` |
| [float](class_float.md) | `rest_length` | `0.0` |
| [float](class_float.md) | `stiffness` | `20.0` |

## Property Descriptions

### `damping` (`float`)

The spring joint's damping ratio. A value between `0` and `1`. When the two bodies move into different directions the system tries to align them to the spring axis again. A high `damping` value forces the attached bodies to align faster.

### `length` (`float`)

The spring joint's maximum length. The two attached bodies cannot stretch it past this value.

### `rest_length` (`float`)

When the bodies attached to the spring joint move they stretch or squash it. The joint always tries to resize towards this length.

### `stiffness` (`float`)

The higher the value, the less the bodies attached to the joint will deform it. The joint applies an opposing force to the bodies, the product of the stiffness multiplied by the size difference from its resting length.
