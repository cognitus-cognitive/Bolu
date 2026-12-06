# FastNoiseLite

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Noise](class_noise.md)

**Generates noise using the FastNoiseLite library.**

## Description

This class generates noise using the FastNoiseLite library, which is a collection of several noise algorithms including Cellular, Perlin, Value, and more.
		Most generated noise values are in the range of `[-1, 1]`, but not always. Some of the cellular noise algorithms return results above `1`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `cellular_distance_function` | `0` |
| [float](class_float.md) | `cellular_jitter` | `1.0` |
| [int](class_int.md) | `cellular_return_type` | `1` |
| [float](class_float.md) | `domain_warp_amplitude` | `30.0` |
| [bool](class_bool.md) | `domain_warp_enabled` | `false` |
| [float](class_float.md) | `domain_warp_fractal_gain` | `0.5` |
| [float](class_float.md) | `domain_warp_fractal_lacunarity` | `6.0` |
| [int](class_int.md) | `domain_warp_fractal_octaves` | `5` |
| [int](class_int.md) | `domain_warp_fractal_type` | `1` |
| [float](class_float.md) | `domain_warp_frequency` | `0.05` |
| [int](class_int.md) | `domain_warp_type` | `0` |
| [float](class_float.md) | `fractal_gain` | `0.5` |
| [float](class_float.md) | `fractal_lacunarity` | `2.0` |
| [int](class_int.md) | `fractal_octaves` | `5` |
| [float](class_float.md) | `fractal_ping_pong_strength` | `2.0` |
| [int](class_int.md) | `fractal_type` | `1` |
| [float](class_float.md) | `fractal_weighted_strength` | `0.0` |
| [float](class_float.md) | `frequency` | `0.01` |
| [int](class_int.md) | `noise_type` | `1` |
| [Vector3](class_vector3.md) | `offset` | `Vector3(0, 0, 0)` |
| [int](class_int.md) | `seed` | `0` |

## Enumerations & Constants

- [NoiseType] `TYPE_VALUE = 5` — A lattice of points are assigned random values then interpolated based on neighboring values.
- [NoiseType] `TYPE_VALUE_CUBIC = 4` — Similar to value noise (`TYPE_VALUE`), but slower. Has more variance in peaks and valleys.
			Cubic noise can be used to avoid certain artifacts when using value noise to create a bumpmap. In general, you should always use this mode if the value noise is being used for a heightmap or bumpmap.
- [NoiseType] `TYPE_PERLIN = 3` — A lattice of random gradients. Their dot products are interpolated to obtain values in between the lattices.
- [NoiseType] `TYPE_CELLULAR = 2` — Cellular includes both Worley noise and Voronoi diagrams which creates various regions of the same value.
- [NoiseType] `TYPE_SIMPLEX = 0` — As opposed to `TYPE_PERLIN`, gradients exist in a simplex lattice rather than a grid lattice, avoiding directional artifacts. Internally uses FastNoiseLite's OpenSimplex2 noise type.
- [NoiseType] `TYPE_SIMPLEX_SMOOTH = 1` — Modified, higher quality version of `TYPE_SIMPLEX`, but slower. Internally uses FastNoiseLite's OpenSimplex2S noise type.
- [FractalType] `FRACTAL_NONE = 0` — No fractal noise.
- [FractalType] `FRACTAL_FBM = 1` — Method using Fractional Brownian Motion to combine octaves into a fractal.
- [FractalType] `FRACTAL_RIDGED = 2` — Method of combining octaves into a fractal resulting in a "ridged" look.
- [FractalType] `FRACTAL_PING_PONG = 3` — Method of combining octaves into a fractal with a ping pong effect.
- [CellularDistanceFunction] `DISTANCE_EUCLIDEAN = 0` — Euclidean distance to the nearest point.
- [CellularDistanceFunction] `DISTANCE_EUCLIDEAN_SQUARED = 1` — Squared Euclidean distance to the nearest point.
- [CellularDistanceFunction] `DISTANCE_MANHATTAN = 2` — Manhattan distance (taxicab metric) to the nearest point.
- [CellularDistanceFunction] `DISTANCE_HYBRID = 3` — Blend of `DISTANCE_EUCLIDEAN` and `DISTANCE_MANHATTAN` to give curved cell boundaries.
- [CellularReturnType] `RETURN_CELL_VALUE = 0` — The cellular distance function will return the same value for all points within a cell.
- [CellularReturnType] `RETURN_DISTANCE = 1` — The cellular distance function will return a value determined by the distance to the nearest point.
- [CellularReturnType] `RETURN_DISTANCE2 = 2` — The cellular distance function returns the distance to the second-nearest point.
- [CellularReturnType] `RETURN_DISTANCE2_ADD = 3` — The distance to the nearest point is added to the distance to the second-nearest point.
- [CellularReturnType] `RETURN_DISTANCE2_SUB = 4` — The distance to the nearest point is subtracted from the distance to the second-nearest point.
- [CellularReturnType] `RETURN_DISTANCE2_MUL = 5` — The distance to the nearest point is multiplied with the distance to the second-nearest point.
- [CellularReturnType] `RETURN_DISTANCE2_DIV = 6` — The distance to the nearest point is divided by the distance to the second-nearest point.
- [DomainWarpType] `DOMAIN_WARP_SIMPLEX = 0` — The domain is warped using the simplex noise algorithm.
- [DomainWarpType] `DOMAIN_WARP_SIMPLEX_REDUCED = 1` — The domain is warped using a simplified version of the simplex noise algorithm.
- [DomainWarpType] `DOMAIN_WARP_BASIC_GRID = 2` — The domain is warped using a simple noise grid (not as smooth as the other methods, but more performant).
- [DomainWarpFractalType] `DOMAIN_WARP_FRACTAL_NONE = 0` — No fractal noise for warping the space.
- [DomainWarpFractalType] `DOMAIN_WARP_FRACTAL_PROGRESSIVE = 1` — Warping the space progressively, octave for octave, resulting in a more "liquified" distortion.
- [DomainWarpFractalType] `DOMAIN_WARP_FRACTAL_INDEPENDENT = 2` — Warping the space independently for each octave, resulting in a more chaotic distortion.

## Property Descriptions

### `cellular_distance_function` (`int`)

Determines how the distance to the nearest/second-nearest point is computed.

### `cellular_jitter` (`float`)

Maximum distance a point can move off of its grid position. Set to `0` for an even grid.

### `cellular_return_type` (`int`)

Return type from cellular noise calculations.

### `domain_warp_amplitude` (`float`)

Sets the maximum warp distance from the origin.

### `domain_warp_enabled` (`bool`)

If enabled, another FastNoiseLite instance is used to warp the space, resulting in a distortion of the noise.

### `domain_warp_fractal_gain` (`float`)

Determines the strength of each subsequent layer of the noise which is used to warp the space.
			A low value places more emphasis on the lower frequency base layers, while a high value puts more emphasis on the higher frequency layers.

### `domain_warp_fractal_lacunarity` (`float`)

The change in frequency between octaves, also known as "lacunarity", of the fractal noise which warps the space. Increasing this value results in higher octaves, producing noise with finer details and a rougher appearance.

### `domain_warp_fractal_octaves` (`int`)

The number of noise layers that are sampled to get the final value for the fractal noise which warps the space.

### `domain_warp_fractal_type` (`int`)

The method for combining octaves into a fractal which is used to warp the space.

### `domain_warp_frequency` (`float`)

Frequency of the noise which warps the space. Low frequency results in smooth noise while high frequency results in rougher, more granular noise.

### `domain_warp_type` (`int`)

The warp algorithm.

### `fractal_gain` (`float`)

Determines the strength of each subsequent layer of noise in fractal noise.
			A low value places more emphasis on the lower frequency base layers, while a high value puts more emphasis on the higher frequency layers.

### `fractal_lacunarity` (`float`)

Frequency multiplier between subsequent octaves. Increasing this value results in higher octaves producing noise with finer details and a rougher appearance.

### `fractal_octaves` (`int`)

The number of noise layers that are sampled to get the final value for fractal noise types.

### `fractal_ping_pong_strength` (`float`)

Sets the strength of the fractal ping pong type.

### `fractal_type` (`int`)

The method for combining octaves into a fractal.

### `fractal_weighted_strength` (`float`)

Higher weighting means higher octaves have less impact if lower octaves have a large impact.

### `frequency` (`float`)

The frequency for all noise types. Low frequency results in smooth noise while high frequency results in rougher, more granular noise.

### `noise_type` (`int`)

The noise algorithm used.

### `offset` (`Vector3`)

Translate the noise input coordinates by the given [Vector3](class_vector3.md).

### `seed` (`int`)

The random number seed for all noise types.
