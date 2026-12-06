# SkeletonProfileHumanoid

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [SkeletonProfile](class_skeletonprofile.md)

**A humanoid [SkeletonProfile](class_skeletonprofile.md) preset.**

## Description

A [SkeletonProfile](class_skeletonprofile.md) as a preset that is optimized for the human form. This exists for standardization, so all parameters are read-only.
		A humanoid skeleton profile contains 56 bones divided into 4 groups: `"Body"`, `"Face"`, `"LeftHand"`, and `"RightHand"`. It is structured as follows:
		
```gdscript
Root
		└─ Hips
		    ├─ LeftUpperLeg
		    │  └─ LeftLowerLeg
		    │     └─ LeftFoot
		    │        └─ LeftToes
		    ├─ RightUpperLeg
		    │  └─ RightLowerLeg
		    │     └─ RightFoot
		    │        └─ RightToes
		    └─ Spine
		        └─ Chest
		            └─ UpperChest
		                ├─ Neck
		                │   └─ Head
		                │       ├─ Jaw
		                │       ├─ LeftEye
		                │       └─ RightEye
		                ├─ LeftShoulder
		                │  └─ LeftUpperArm
		                │     └─ LeftLowerArm
		                │        └─ LeftHand
		                │           ├─ LeftThumbMetacarpal
		                │           │  └─ LeftThumbProximal
		                │           │    └─ LeftThumbDistal
		                │           ├─ LeftIndexProximal
		                │           │  └─ LeftIndexIntermediate
		                │           │    └─ LeftIndexDistal
		                │           ├─ LeftMiddleProximal
		                │           │  └─ LeftMiddleIntermediate
		                │           │    └─ LeftMiddleDistal
		                │           ├─ LeftRingProximal
		                │           │  └─ LeftRingIntermediate
		                │           │    └─ LeftRingDistal
		                │           └─ LeftLittleProximal
		                │              └─ LeftLittleIntermediate
		                │                └─ LeftLittleDistal
		                └─ RightShoulder
		                   └─ RightUpperArm
		                      └─ RightLowerArm
		                         └─ RightHand
		                            ├─ RightThumbMetacarpal
		                            │  └─ RightThumbProximal
		                            │     └─ RightThumbDistal
		                            ├─ RightIndexProximal
		                            │  └─ RightIndexIntermediate
		                            │     └─ RightIndexDistal
		                            ├─ RightMiddleProximal
		                            │  └─ RightMiddleIntermediate
		                            │     └─ RightMiddleDistal
		                            ├─ RightRingProximal
		                            │  └─ RightRingIntermediate
		                            │     └─ RightRingDistal
		                            └─ RightLittleProximal
		                               └─ RightLittleIntermediate
		                                 └─ RightLittleDistal
```

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `bone_size` | `56` |
| [int](class_int.md) | `group_size` | `4` |
| [StringName](class_stringname.md) | `root_bone` | `&"Root"` |
| [StringName](class_stringname.md) | `scale_base_bone` | `&"Hips"` |

## Property Descriptions
