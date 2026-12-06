# OpenXRVisibilityMask

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualInstance3D](class_visualinstance3d.md)

**Draws a stereo correct visibility mask.**

## Description

The visibility mask allows us to black out the part of the render result that is invisible due to lens distortion.
		As this is rendered first, it prevents fragments with expensive lighting calculations to be processed as they are discarded through z-checking.
