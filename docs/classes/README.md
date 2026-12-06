# Bólú Engine — Class Reference

Complete API reference hosted directly on [cognitus-cognitive/Bolu](https://github.com/cognitus-cognitive/Bolu) (`AXIM-OS Exclusive`).

Total documented classes: **1078**

| Class | Description |
| :--- | :--- |
| [@GDScript](class_@gdscript.md) | Built-in GDScript constants, functions, and annotations. |
| [@GlobalScope](class_@globalscope.md) | Global scope constants and functions. |
| [AABB](class_aabb.md) | A 3D axis-aligned bounding box. |
| [AcceptDialog](class_acceptdialog.md) | A base dialog used for user notification. |
| [AccessibilityServer](class_accessibilityserver.md) | A server interface for screen reader support. |
| [AESContext](class_aescontext.md) | Provides access to AES encryption/decryption of raw data. |
| [AimModifier3D](class_aimmodifier3d.md) | The [AimModifier3D](class_aimmodifier3d.md) rotates a bone to look at a reference bone. |
| [AnimatableBody2D](class_animatablebody2d.md) | A 2D physics body that can't be moved by external forces. When moved manually, it affects other bodies in its path. |
| [AnimatableBody3D](class_animatablebody3d.md) | A 3D physics body that can't be moved by external forces. When moved manually, it affects other bodies in its path. |
| [AnimatedSprite2D](class_animatedsprite2d.md) | Sprite node that contains multiple textures as frames to play for animation. |
| [AnimatedSprite3D](class_animatedsprite3d.md) | 2D sprite node in 3D world, that can use multiple 2D textures for animation. |
| [AnimatedTexture](class_animatedtexture.md) | Proxy texture for simple frame-based animations. |
| [Animation](class_animation.md) | Holds data that can be used to animate anything in the engine. |
| [AnimationLibrary](class_animationlibrary.md) | Container for [Animation](class_animation.md) resources. |
| [AnimationMixer](class_animationmixer.md) | Base class for [AnimationPlayer](class_animationplayer.md) and [AnimationTree](class_animationtree.md). |
| [AnimationNode](class_animationnode.md) | Base class for [AnimationTree](class_animationtree.md) nodes. Not related to scene nodes. |
| [AnimationNodeAdd2](class_animationnodeadd2.md) | Blends two animations additively inside of an [AnimationNodeBlendTree](class_animationnodeblendtree.md). |
| [AnimationNodeAdd3](class_animationnodeadd3.md) | Blends two of three animations additively inside of an [AnimationNodeBlendTree](class_animationnodeblendtree.md). |
| [AnimationNodeAnimation](class_animationnodeanimation.md) | An input animation for an [AnimationNodeBlendTree](class_animationnodeblendtree.md). |
| [AnimationNodeBlend2](class_animationnodeblend2.md) | Blends two animations linearly inside of an [AnimationNodeBlendTree](class_animationnodeblendtree.md). |
| [AnimationNodeBlend3](class_animationnodeblend3.md) | Blends two of three animations linearly inside of an [AnimationNodeBlendTree](class_animationnodeblendtree.md). |
| [AnimationNodeBlendSpace1D](class_animationnodeblendspace1d.md) | A set of [AnimationRootNode](class_animationrootnode.md)s placed on a virtual axis, crossfading between the two adjacent ones. Used by [AnimationTree](class_animationtree.md). |
| [AnimationNodeBlendSpace2D](class_animationnodeblendspace2d.md) | A set of [AnimationRootNode](class_animationrootnode.md)s placed on 2D coordinates, crossfading between the three adjacent ones. Used by [AnimationTree](class_animationtree.md). |
| [AnimationNodeBlendTree](class_animationnodeblendtree.md) | A sub-tree of many type [AnimationNode](class_animationnode.md)s used for complex animations. Used by [AnimationTree](class_animationtree.md). |
| [AnimationNodeExtension](class_animationnodeextension.md) | Base class for extending [AnimationRootNode](class_animationrootnode.md)s from GDScript, C#, or C++. |
| [AnimationNodeOneShot](class_animationnodeoneshot.md) | Plays an animation once in an [AnimationNodeBlendTree](class_animationnodeblendtree.md). |
| [AnimationNodeOutput](class_animationnodeoutput.md) | The animation output node of an [AnimationNodeBlendTree](class_animationnodeblendtree.md). |
| [AnimationNodeStateMachine](class_animationnodestatemachine.md) | A state machine with multiple [AnimationRootNode](class_animationrootnode.md)s, used by [AnimationTree](class_animationtree.md). |
| [AnimationNodeStateMachinePlayback](class_animationnodestatemachineplayback.md) | Provides playback control for an [AnimationNodeStateMachine](class_animationnodestatemachine.md). |
| [AnimationNodeStateMachineTransition](class_animationnodestatemachinetransition.md) | A transition within an [AnimationNodeStateMachine](class_animationnodestatemachine.md) connecting two [AnimationRootNode](class_animationrootnode.md)s. |
| [AnimationNodeSub2](class_animationnodesub2.md) | Blends two animations subtractively inside of an [AnimationNodeBlendTree](class_animationnodeblendtree.md). |
| [AnimationNodeSync](class_animationnodesync.md) | Base class for [AnimationNode](class_animationnode.md)s with multiple input ports that must be synchronized. |
| [AnimationNodeTimeScale](class_animationnodetimescale.md) | A time-scaling animation node used in [AnimationTree](class_animationtree.md). |
| [AnimationNodeTimeSeek](class_animationnodetimeseek.md) | A time-seeking animation node used in [AnimationTree](class_animationtree.md). |
| [AnimationNodeTransition](class_animationnodetransition.md) | A transition within an [AnimationTree](class_animationtree.md) connecting two [AnimationNode](class_animationnode.md)s. |
| [AnimationPlayer](class_animationplayer.md) | A node used for animation playback. |
| [AnimationRootNode](class_animationrootnode.md) | Base class for [AnimationNode](class_animationnode.md)s that hold one or multiple composite animations. Usually used for `AnimationTree.tree_root`. |
| [AnimationTree](class_animationtree.md) | A node used for advanced animation transitions in an [AnimationPlayer](class_animationplayer.md). |
| [Area2D](class_area2d.md) | A region of 2D space that detects other [CollisionObject2D](class_collisionobject2d.md)s entering or exiting it. |
| [Area3D](class_area3d.md) | A region of 3D space that detects other [CollisionObject3D](class_collisionobject3d.md)s entering or exiting it. |
| [AreaLight3D](class_arealight3d.md) | An area light, such as a neon light tube or a screen. |
| [Array](class_array.md) | A built-in data structure that holds a sequence of elements. |
| [ArrayMesh](class_arraymesh.md) | [Mesh](class_mesh.md) type that provides utility for constructing a surface from arrays. |
| [ArrayOccluder3D](class_arrayoccluder3d.md) | 3D polygon shape for use with occlusion culling in [OccluderInstance3D](class_occluderinstance3d.md). |
| [AspectRatioContainer](class_aspectratiocontainer.md) | A container that preserves the proportions of its child controls. |
| [AStar2D](class_astar2d.md) | An implementation of A* for finding the shortest path between two vertices on a connected graph in 2D space. |
| [AStar3D](class_astar3d.md) | An implementation of A* for finding the shortest path between two vertices on a connected graph in 3D space. |
| [AStarGrid2D](class_astargrid2d.md) | An implementation of A* for finding the shortest path between two points on a partial 2D grid. |
| [AtlasTexture](class_atlastexture.md) | A texture that crops out part of another Texture2D. |
| [AudioBusLayout](class_audiobuslayout.md) | Stores information about the audio buses. |
| [AudioEffect](class_audioeffect.md) | Base class for audio effect resources. |
| [AudioEffectAmplify](class_audioeffectamplify.md) | Adds a volume manipulation audio effect to an audio bus. |
| [AudioEffectBandLimitFilter](class_audioeffectbandlimitfilter.md) | Adds a band-limit filter to an audio bus. |
| [AudioEffectBandPassFilter](class_audioeffectbandpassfilter.md) | Adds a band-pass filter to an audio bus. |
| [AudioEffectCapture](class_audioeffectcapture.md) | Exposes audio samples from an audio bus in real-time, such that it can be accessed as data. |
| [AudioEffectChorus](class_audioeffectchorus.md) | Adds a chorus audio effect to an audio bus. 		Gives the impression of multiple audio sources. |
| [AudioEffectCompressor](class_audioeffectcompressor.md) | Adds a downward compressor audio effect to an audio bus. 		Allows control of the dynamic range via a volume threshold and timing controls. |
| [AudioEffectDelay](class_audioeffectdelay.md) | Adds a delay audio effect to an audio bus. 		Emulates an echo by playing the input audio back after a period of time. |
| [AudioEffectDistortion](class_audioeffectdistortion.md) | Adds a distortion audio effect to an audio bus. 		Remaps audio samples using a nonlinear function to achieve a distorted sound. |
| [AudioEffectEQ](class_audioeffecteq.md) | Base class for audio equalizers (EQ). Gives you control over frequencies. 		Use it to create a custom equalizer if [AudioEffectEQ6](class_audioeffecteq6.md), [AudioEffectEQ10](class_audioeffecteq10.md), or [AudioEffectEQ21](class_audioeffecteq21.md) don't fit your needs. |
| [AudioEffectEQ10](class_audioeffecteq10.md) | Adds a 10-band equalizer audio effect to an audio bus. 		Gives you control over frequencies from 31 Hz to 16000 Hz. Each frequency can be modulated between -60/+24 dB. |
| [AudioEffectEQ21](class_audioeffecteq21.md) | Adds a 21-band equalizer audio effect to an audio bus. 		Gives you control over frequencies from 22 Hz to 22000 Hz. Each frequency can be modulated between -60/+24 dB. |
| [AudioEffectEQ6](class_audioeffecteq6.md) | Adds a 6-band equalizer audio effect to an audio bus. 		Gives you control over frequencies from 32 Hz to 10000 Hz. Each frequency can be modulated between -60/+24 dB. |
| [AudioEffectFilter](class_audioeffectfilter.md) | Base class for filters. Use effects that inherit this class instead of using it directly. |
| [AudioEffectHardLimiter](class_audioeffecthardlimiter.md) | Adds a limiter audio effect to an audio bus. 		Prevents audio signals from exceeding a specified volume level. |
| [AudioEffectHighPassFilter](class_audioeffecthighpassfilter.md) | Adds a high-pass filter to an audio bus. |
| [AudioEffectHighShelfFilter](class_audioeffecthighshelffilter.md) | Adds a high-shelf filter to an audio bus. |
| [AudioEffectInstance](class_audioeffectinstance.md) | Manipulates the audio it receives for a given effect. |
| [AudioEffectLimiter](class_audioeffectlimiter.md) | Adds a soft-clip limiter audio effect to an audio bus. |
| [AudioEffectLowPassFilter](class_audioeffectlowpassfilter.md) | Adds a low-pass filter to an audio bus. |
| [AudioEffectLowShelfFilter](class_audioeffectlowshelffilter.md) | Adds a low-shelf filter to an audio bus. |
| [AudioEffectNotchFilter](class_audioeffectnotchfilter.md) | Adds a notch filter to an audio bus. |
| [AudioEffectPanner](class_audioeffectpanner.md) | Adds a panner audio effect to an audio bus. 		Pans the sound left or right. |
| [AudioEffectPhaser](class_audioeffectphaser.md) | Adds a phaser audio effect to an audio bus. 		Creates several notch and peak filters that sweep across the spectrum. |
| [AudioEffectPitchShift](class_audioeffectpitchshift.md) | Adds a pitch-shifting audio effect to an audio bus. 		Raises or lowers the pitch of the input audio. |
| [AudioEffectRecord](class_audioeffectrecord.md) | Audio effect used for recording the sound from an audio bus. |
| [AudioEffectReverb](class_audioeffectreverb.md) | Adds a reverberation audio effect to an audio bus. 		Emulates an echo by playing a blurred version of the input audio. |
| [AudioEffectSpectrumAnalyzer](class_audioeffectspectrumanalyzer.md) | Creates an [AudioEffectInstance](class_audioeffectinstance.md) which performs frequency analysis and exposes results to be accessed in real-time. |
| [AudioEffectSpectrumAnalyzerInstance](class_audioeffectspectrumanalyzerinstance.md) | Queryable instance of an [AudioEffectSpectrumAnalyzer](class_audioeffectspectrumanalyzer.md). |
| [AudioEffectStereoEnhance](class_audioeffectstereoenhance.md) | Adds a stereo manipulation audio effect to an audio bus. 		Controls gain of the side channels, and widens the stereo image. |
| [AudioListener2D](class_audiolistener2d.md) | Overrides the location sounds are heard from. |
| [AudioListener3D](class_audiolistener3d.md) | Overrides the location sounds are heard from. |
| [AudioSample](class_audiosample.md) | Base class for audio samples. |
| [AudioSamplePlayback](class_audiosampleplayback.md) | Meta class for playing back audio samples. |
| [AudioServer](class_audioserver.md) | Server interface for low-level audio access. |
| [AudioStream](class_audiostream.md) | Base class for audio streams. |
| [AudioStreamGenerator](class_audiostreamgenerator.md) | An audio stream with utilities for procedural sound generation. |
| [AudioStreamGeneratorPlayback](class_audiostreamgeneratorplayback.md) | Plays back audio generated using [AudioStreamGenerator](class_audiostreamgenerator.md). |
| [AudioStreamInteractive](class_audiostreaminteractive.md) | Audio stream that can playback music interactively, combining clips and a transition table. |
| [AudioStreamMicrophone](class_audiostreammicrophone.md) | Plays real-time audio input data. |
| [AudioStreamMP3](class_audiostreammp3.md) | MP3 audio stream driver. |
| [AudioStreamOggVorbis](class_audiostreamoggvorbis.md) | A class representing an Ogg Vorbis audio stream. |
| [AudioStreamPlayback](class_audiostreamplayback.md) | Meta class for playing back audio. |
| [AudioStreamPlaybackInteractive](class_audiostreamplaybackinteractive.md) | Playback component of [AudioStreamInteractive](class_audiostreaminteractive.md). |
| [AudioStreamPlaybackOggVorbis](class_audiostreamplaybackoggvorbis.md) | Playback class used for [AudioStreamOggVorbis](class_audiostreamoggvorbis.md). |
| [AudioStreamPlaybackPlaylist](class_audiostreamplaybackplaylist.md) | Playback class used for [AudioStreamPlaylist](class_audiostreamplaylist.md). |
| [AudioStreamPlaybackPolyphonic](class_audiostreamplaybackpolyphonic.md) | Playback instance for [AudioStreamPolyphonic](class_audiostreampolyphonic.md). |
| [AudioStreamPlaybackResampled](class_audiostreamplaybackresampled.md) | Playback class used for resampled [AudioStream](class_audiostream.md)s. |
| [AudioStreamPlaybackSynchronized](class_audiostreamplaybacksynchronized.md) | Playback class used for [AudioStreamSynchronized](class_audiostreamsynchronized.md). |
| [AudioStreamPlayer](class_audiostreamplayer.md) | A node for audio playback. |
| [AudioStreamPlayer2D](class_audiostreamplayer2d.md) | Plays positional sound in 2D space. |
| [AudioStreamPlayer3D](class_audiostreamplayer3d.md) | Plays positional sound in 3D space. |
| [AudioStreamPlaylist](class_audiostreamplaylist.md) | [AudioStream](class_audiostream.md) that includes sub-streams and plays them back like a playlist. |
| [AudioStreamPolyphonic](class_audiostreampolyphonic.md) | AudioStream that lets the user play custom streams at any time from code, simultaneously using a single player. |
| [AudioStreamRandomizer](class_audiostreamrandomizer.md) | Wraps a pool of audio streams with pitch and volume shifting. |
| [AudioStreamSynchronized](class_audiostreamsynchronized.md) | Stream that can be fitted with sub-streams, which will be played in-sync. |
| [AudioStreamWAV](class_audiostreamwav.md) | Stores audio data loaded from WAV files. |
| [AwaitTweener](class_awaittweener.md) | Awaits a specified signal. |
| [BackBufferCopy](class_backbuffercopy.md) | A node that copies a region of the screen to a buffer for access in shader code. |
| [BaseButton](class_basebutton.md) | Abstract base class for GUI buttons. |
| [BaseMaterial3D](class_basematerial3d.md) | Abstract base class for defining the 3D rendering properties of meshes. |
| [Basis](class_basis.md) | A 3×3 matrix for representing 3D rotation and scale. |
| [BitMap](class_bitmap.md) | Boolean matrix. |
| [BlitMaterial](class_blitmaterial.md) | A material that processes blit calls to a DrawableTexture. |
| [Bone2D](class_bone2d.md) | A joint used with [Skeleton2D](class_skeleton2d.md) to control and animate other nodes. |
| [BoneAttachment3D](class_boneattachment3d.md) | А node that dynamically copies or overrides the 3D transform of a bone in its parent [Skeleton3D](class_skeleton3d.md). |
| [BoneConstraint3D](class_boneconstraint3d.md) | A node that may modify Skeleton3D's bone with associating the two bones. |
| [BoneMap](class_bonemap.md) | Describes a mapping of bone names for retargeting [Skeleton3D](class_skeleton3d.md) into common names defined by a [SkeletonProfile](class_skeletonprofile.md). |
| [BoneTwistDisperser3D](class_bonetwistdisperser3d.md) | A node that propagates and disperses the child bone's twist to the parent bones. |
| [bool](class_bool.md) | A built-in boolean type. |
| [BoxContainer](class_boxcontainer.md) | A container that arranges its child controls horizontally or vertically. |
| [BoxMesh](class_boxmesh.md) | Generate an axis-aligned box [PrimitiveMesh](class_primitivemesh.md). |
| [BoxOccluder3D](class_boxoccluder3d.md) | Cuboid shape for use with occlusion culling in [OccluderInstance3D](class_occluderinstance3d.md). |
| [BoxShape3D](class_boxshape3d.md) | A 3D box shape used for physics collision. |
| [Button](class_button.md) | A themed button that can contain text and an icon. |
| [ButtonGroup](class_buttongroup.md) | A group of buttons that doesn't allow more than one button to be pressed at a time. |
| [Callable](class_callable.md) | A built-in type representing a method or a standalone function. |
| [CallbackTweener](class_callbacktweener.md) | Calls the specified method after optional delay. |
| [Camera2D](class_camera2d.md) | Camera node for 2D scenes. |
| [Camera3D](class_camera3d.md) | Camera node, displays from a point of view. |
| [CameraAttributes](class_cameraattributes.md) | Parent class for camera settings. |
| [CameraAttributesPhysical](class_cameraattributesphysical.md) | Physically-based camera settings. |
| [CameraAttributesPractical](class_cameraattributespractical.md) | Camera settings in an easy to use format. |
| [CameraFeed](class_camerafeed.md) | A camera feed gives you access to a single physical camera attached to your device. |
| [CameraServer](class_cameraserver.md) | Server keeping track of different cameras accessible in Bolu. |
| [CameraTexture](class_cameratexture.md) | Texture provided by a [CameraFeed](class_camerafeed.md). |
| [CanvasGroup](class_canvasgroup.md) | Merges several 2D nodes into a single draw operation. |
| [CanvasItem](class_canvasitem.md) | Abstract base class for everything in 2D space. |
| [CanvasItemMaterial](class_canvasitemmaterial.md) | A material for [CanvasItem](class_canvasitem.md)s. |
| [CanvasLayer](class_canvaslayer.md) | A node used for independent rendering of objects within a 2D scene. |
| [CanvasModulate](class_canvasmodulate.md) | A node that applies a color tint to a canvas. |
| [CanvasTexture](class_canvastexture.md) | Texture with optional normal and specular maps for use in 2D rendering. |
| [CapsuleMesh](class_capsulemesh.md) | Class representing a capsule-shaped [PrimitiveMesh](class_primitivemesh.md). |
| [CapsuleShape2D](class_capsuleshape2d.md) | A 2D capsule shape used for physics collision. |
| [CapsuleShape3D](class_capsuleshape3d.md) | A 3D capsule shape used for physics collision. |
| [CCDIK3D](class_ccdik3d.md) | Rotation based cyclic coordinate descent inverse kinematics solver. |
| [CenterContainer](class_centercontainer.md) | A container that keeps child controls in its center. |
| [ChainIK3D](class_chainik3d.md) | A [SkeletonModifier3D](class_skeletonmodifier3d.md) to apply inverse kinematics to bone chains containing an arbitrary number of bones. |
| [CharacterBody2D](class_characterbody2d.md) | A 2D physics body specialized for characters moved by script. |
| [CharacterBody3D](class_characterbody3d.md) | A 3D physics body specialized for characters moved by script. |
| [CharFXTransform](class_charfxtransform.md) | Controls how an individual character will be displayed in a [RichTextEffect](class_richtexteffect.md). |
| [CheckBox](class_checkbox.md) | A button that represents a binary choice. |
| [CheckButton](class_checkbutton.md) | A button that represents a binary choice. |
| [CircleShape2D](class_circleshape2d.md) | A 2D circle shape used for physics collision. |
| [ClassDB](class_classdb.md) | A class information repository. |
| [CodeEdit](class_codeedit.md) | A multiline text editor designed for editing code. |
| [CodeHighlighter](class_codehighlighter.md) | A syntax highlighter intended for code. |
| [CollisionObject2D](class_collisionobject2d.md) | Abstract base class for 2D physics objects. |
| [CollisionObject3D](class_collisionobject3d.md) | Abstract base class for 3D physics objects. |
| [CollisionPolygon2D](class_collisionpolygon2d.md) | A node that provides a polygon shape to a [CollisionObject2D](class_collisionobject2d.md) parent. |
| [CollisionPolygon3D](class_collisionpolygon3d.md) | A node that provides a thickened polygon shape (a prism) to a [CollisionObject3D](class_collisionobject3d.md) parent. |
| [CollisionShape2D](class_collisionshape2d.md) | A node that provides a [Shape2D](class_shape2d.md) to a [CollisionObject2D](class_collisionobject2d.md) parent. |
| [CollisionShape3D](class_collisionshape3d.md) | A node that provides a [Shape3D](class_shape3d.md) to a [CollisionObject3D](class_collisionobject3d.md) parent. |
| [Color](class_color.md) | A color represented in RGBA format. |
| [ColorPalette](class_colorpalette.md) | A resource class for managing a palette of colors, which can be loaded and saved using [ColorPicker](class_colorpicker.md). |
| [ColorPicker](class_colorpicker.md) | A widget that provides an interface for selecting or modifying a color. |
| [ColorPickerButton](class_colorpickerbutton.md) | A button that brings up a [ColorPicker](class_colorpicker.md) when pressed. |
| [ColorRect](class_colorrect.md) | A control that displays a solid color rectangle. |
| [Compositor](class_compositor.md) | Stores attributes used to customize how a Viewport is rendered. |
| [CompositorEffect](class_compositoreffect.md) | This resource allows for creating a custom rendering effect. |
| [CompressedCubemap](class_compressedcubemap.md) | An optionally compressed [Cubemap](class_cubemap.md). |
| [CompressedCubemapArray](class_compressedcubemaparray.md) | An optionally compressed [CubemapArray](class_cubemaparray.md). |
| [CompressedTexture2D](class_compressedtexture2d.md) | Texture with 2 dimensions, optionally compressed. |
| [CompressedTexture2DArray](class_compressedtexture2darray.md) | Array of 2-dimensional textures, optionally compressed. |
| [CompressedTexture3D](class_compressedtexture3d.md) | Texture with 3 dimensions, optionally compressed. |
| [CompressedTextureLayered](class_compressedtexturelayered.md) | Base class for texture arrays that can optionally be compressed. |
| [ConcavePolygonShape2D](class_concavepolygonshape2d.md) | A 2D polyline shape used for physics collision. |
| [ConcavePolygonShape3D](class_concavepolygonshape3d.md) | A 3D trimesh shape used for physics collision. |
| [ConeTwistJoint3D](class_conetwistjoint3d.md) | A physics joint that connects two 3D physics bodies in a way that simulates a ball-and-socket joint. |
| [ConfigFile](class_configfile.md) | Helper class to handle INI-style files. |
| [ConfirmationDialog](class_confirmationdialog.md) | A dialog used for confirmation of actions. |
| [Container](class_container.md) | Base class for all GUI containers. |
| [Control](class_control.md) | Base class for all GUI controls. Adapts its position and size based on its parent control. |
| [ConvertTransformModifier3D](class_converttransformmodifier3d.md) | A [SkeletonModifier3D](class_skeletonmodifier3d.md) that apply transform to the bone which converted from reference. |
| [ConvexPolygonShape2D](class_convexpolygonshape2d.md) | A 2D convex polygon shape used for physics collision. |
| [ConvexPolygonShape3D](class_convexpolygonshape3d.md) | A 3D convex polyhedron shape used for physics collision. |
| [CopyTransformModifier3D](class_copytransformmodifier3d.md) | A [SkeletonModifier3D](class_skeletonmodifier3d.md) that apply transform to the bone which copied from reference. |
| [CPUParticles2D](class_cpuparticles2d.md) | A CPU-based 2D particle emitter. |
| [CPUParticles3D](class_cpuparticles3d.md) | A CPU-based 3D particle emitter. |
| [Crypto](class_crypto.md) | Provides access to advanced cryptographic functionalities. |
| [CryptoKey](class_cryptokey.md) | A cryptographic key (RSA or elliptic-curve). |
| [CSGBox3D](class_csgbox3d.md) | A CSG Box shape. |
| [CSGCombiner3D](class_csgcombiner3d.md) | A CSG node that allows you to combine other CSG modifiers. |
| [CSGCylinder3D](class_csgcylinder3d.md) | A CSG Cylinder shape. |
| [CSGMesh3D](class_csgmesh3d.md) | A CSG Mesh shape that uses a mesh resource. |
| [CSGPolygon3D](class_csgpolygon3d.md) | Extrudes a 2D polygon shape to create a 3D mesh. |
| [CSGPrimitive3D](class_csgprimitive3d.md) | Base class for CSG primitives. |
| [CSGShape3D](class_csgshape3d.md) | The CSG base class. |
| [CSGSphere3D](class_csgsphere3d.md) | A CSG Sphere shape. |
| [CSGTorus3D](class_csgtorus3d.md) | A CSG Torus shape. |
| [CSharpScript](class_csharpscript.md) | A script implemented in the C# programming language, saved with the `.cs` extension (Mono-enabled builds only). |
| [Cubemap](class_cubemap.md) | Six square textures representing the faces of a cube. Commonly used as a skybox. |
| [CubemapArray](class_cubemaparray.md) | An array of [Cubemap](class_cubemap.md)s, stored together and with a single reference. |
| [Curve](class_curve.md) | A mathematical curve. |
| [Curve2D](class_curve2d.md) | Describes a Bézier curve in 2D space. |
| [Curve3D](class_curve3d.md) | Describes a Bézier curve in 3D space. |
| [CurveTexture](class_curvetexture.md) | A 1D texture where pixel brightness corresponds to points on a curve. |
| [CurveXYZTexture](class_curvexyztexture.md) | A 1D texture where the red, green, and blue color channels correspond to points on 3 curves. |
| [CylinderMesh](class_cylindermesh.md) | Class representing a cylindrical [PrimitiveMesh](class_primitivemesh.md). |
| [CylinderShape3D](class_cylindershape3d.md) | A 3D cylinder shape used for physics collision. |
| [DampedSpringJoint2D](class_dampedspringjoint2d.md) | A physics joint that connects two 2D physics bodies with a spring-like force. |
| [Decal](class_decal.md) | Node that projects a texture onto a [MeshInstance3D](class_meshinstance3d.md). |
| [Dictionary](class_dictionary.md) | A built-in data structure that holds key-value pairs. |
| [DirAccess](class_diraccess.md) | Provides methods for managing directories and their content. |
| [DirectionalLight2D](class_directionallight2d.md) | Directional 2D light from a distance. |
| [DirectionalLight3D](class_directionallight3d.md) | Directional light from a distance, as from the Sun. |
| [DisplayServer](class_displayserver.md) | A server interface for low-level window management. |
| [DPITexture](class_dpitexture.md) | An automatically scalable [Texture2D](class_texture2d.md) based on an SVG image. |
| [DrawableTexture2D](class_drawabletexture2d.md) | A 2D texture that supports drawing to itself via Blit calls. |
| [DTLSServer](class_dtlsserver.md) | Helper class to implement a DTLS server. |
| [EditorCommandPalette](class_editorcommandpalette.md) | Bolu editor's command palette. |
| [EditorContextMenuPlugin](class_editorcontextmenuplugin.md) | Plugin for adding custom context menus in the editor. |
| [EditorDebuggerPlugin](class_editordebuggerplugin.md) | A base class to implement debugger plugins. |
| [EditorDebuggerSession](class_editordebuggersession.md) | A class to interact with the editor debugger. |
| [EditorDock](class_editordock.md) | Dockable container for the editor. |
| [EditorExportPlatform](class_editorexportplatform.md) | Identifies a supported export platform, and internally provides the functionality of exporting to that platform. |
| [EditorExportPlatformAndroid](class_editorexportplatformandroid.md) | Exporter for Android. |
| [EditorExportPlatformAppleEmbedded](class_editorexportplatformappleembedded.md) | Base class for the Apple embedded platform exporters (iOS and visionOS). |
| [EditorExportPlatformExtension](class_editorexportplatformextension.md) | Base class for custom [EditorExportPlatform](class_editorexportplatform.md) implementations (plugins). |
| [EditorExportPlatformIOS](class_editorexportplatformios.md) | Exporter for iOS. |
| [EditorExportPlatformLinuxBSD](class_editorexportplatformlinuxbsd.md) | Exporter for Linux/BSD. |
| [EditorExportPlatformMacOS](class_editorexportplatformmacos.md) | Exporter for macOS. |
| [EditorExportPlatformPC](class_editorexportplatformpc.md) | Base class for the desktop platform exporter (Windows and Linux/BSD). |
| [EditorExportPlatformVisionOS](class_editorexportplatformvisionos.md) | Exporter for visionOS. |
| [EditorExportPlatformWeb](class_editorexportplatformweb.md) | Exporter for the Web. |
| [EditorExportPlatformWindows](class_editorexportplatformwindows.md) | Exporter for Windows. |
| [EditorExportPlugin](class_editorexportplugin.md) | A script that is executed when exporting the project. |
| [EditorExportPreset](class_editorexportpreset.md) | Export preset configuration. |
| [EditorFeatureProfile](class_editorfeatureprofile.md) | An editor feature profile which can be used to disable specific features. |
| [EditorFileDialog](class_editorfiledialog.md) | A modified version of [FileDialog](class_filedialog.md) used by the editor. |
| [EditorFileSystem](class_editorfilesystem.md) | Resource filesystem, as the editor sees it. |
| [EditorFileSystemDirectory](class_editorfilesystemdirectory.md) | A directory for the resource filesystem. |
| [EditorFileSystemImportFormatSupportQuery](class_editorfilesystemimportformatsupportquery.md) | Used to query and configure import format support. |
| [EditorImportPlugin](class_editorimportplugin.md) | Registers a custom resource importer in the editor. Use the class to parse any file and import it as a new resource type. |
| [EditorInspector](class_editorinspector.md) | A control used to edit properties of an object. |
| [EditorInspectorPlugin](class_editorinspectorplugin.md) | Plugin for adding custom property editors on the inspector. |
| [EditorInterface](class_editorinterface.md) | Bolu editor's interface. |
| [EditorNode3DGizmo](class_editornode3dgizmo.md) | Gizmo for editing [Node3D](class_node3d.md) objects. |
| [EditorNode3DGizmoPlugin](class_editornode3dgizmoplugin.md) | A class used by the editor to define Node3D gizmo types. |
| [EditorPaths](class_editorpaths.md) | Editor-only singleton that returns paths to various OS-specific data folders and files. |
| [EditorPlugin](class_editorplugin.md) | Used by the editor to extend its functionality. |
| [EditorProperty](class_editorproperty.md) | Custom control for editing properties that can be added to the [EditorInspector](class_editorinspector.md). |
| [EditorResourceConversionPlugin](class_editorresourceconversionplugin.md) | Plugin for adding custom converters from one resource format to another in the editor resource picker context menu; for example, converting a [StandardMaterial3D](class_standardmaterial3d.md) to a [ShaderMaterial](class_shadermaterial.md). |
| [EditorResourcePicker](class_editorresourcepicker.md) | Bolu editor's control for selecting [Resource](class_resource.md) type properties. |
| [EditorResourcePreview](class_editorresourcepreview.md) | A node used to generate previews of resources or files. |
| [EditorResourcePreviewGenerator](class_editorresourcepreviewgenerator.md) | Custom generator of previews. |
| [EditorResourceTooltipPlugin](class_editorresourcetooltipplugin.md) | A plugin that advanced tooltip for its handled resource type. |
| [EditorSceneFormatImporter](class_editorsceneformatimporter.md) | Imports scenes from third-parties' 3D files. |
| [EditorSceneFormatImporterBlend](class_editorsceneformatimporterblend.md) | Importer for Blender's `.blend` scene file format. |
| [EditorSceneFormatImporterFBX2GLTF](class_editorsceneformatimporterfbx2gltf.md) | Importer for the `.fbx` scene file format. |
| [EditorSceneFormatImporterGLTF](class_editorsceneformatimportergltf.md) |  |
| [EditorSceneFormatImporterUFBX](class_editorsceneformatimporterufbx.md) | Import FBX files using the ufbx library. |
| [EditorScenePostImport](class_editorscenepostimport.md) | Post-processes scenes after import. |
| [EditorScenePostImportPlugin](class_editorscenepostimportplugin.md) | Plugin to control and modifying the process of importing a scene. |
| [EditorScript](class_editorscript.md) | Base script that can be used to add extension functions to the editor. |
| [EditorScriptPicker](class_editorscriptpicker.md) | Bolu editor's control for selecting the `script` property of a [Node](class_node.md). |
| [EditorSelection](class_editorselection.md) | Manages the SceneTree selection in the editor. |
| [EditorSettings](class_editorsettings.md) | Object that holds the project-independent editor settings. |
| [EditorSpinSlider](class_editorspinslider.md) | Bolu editor's control for editing numeric values. |
| [EditorSyntaxHighlighter](class_editorsyntaxhighlighter.md) | Base class for [SyntaxHighlighter](class_syntaxhighlighter.md) used by the [ScriptEditor](class_scripteditor.md). |
| [EditorToaster](class_editortoaster.md) | Manages toast notifications within the editor. |
| [EditorTranslationParserPlugin](class_editortranslationparserplugin.md) | Plugin for adding custom parsers to extract strings that are to be translated from custom files (.csv, .json etc.). |
| [EditorUndoRedoManager](class_editorundoredomanager.md) | Manages undo history of scenes opened in the editor. |
| [EditorVCSInterface](class_editorvcsinterface.md) | Version Control System (VCS) interface, which reads and writes to the local VCS in use. |
| [EncodedObjectAsID](class_encodedobjectasid.md) | Holds a reference to an [Object](class_object.md)'s instance ID. |
| [ENetConnection](class_enetconnection.md) | A wrapper class for an `ENetHost`(http://enet.bespin.org/group__host.html). |
| [ENetMultiplayerPeer](class_enetmultiplayerpeer.md) | A MultiplayerPeer implementation using the `ENet`(http://enet.bespin.org/index.html) library. |
| [ENetPacketPeer](class_enetpacketpeer.md) | A wrapper class for an `ENetPeer`(http://enet.bespin.org/group__peer.html). |
| [Engine](class_engine.md) | Provides access to engine properties. |
| [EngineDebugger](class_enginedebugger.md) | Exposes the internal debugger. |
| [EngineProfiler](class_engineprofiler.md) | Base class for creating custom profilers. |
| [Environment](class_environment.md) | Resource for environment nodes (like [WorldEnvironment](class_worldenvironment.md)) that define multiple rendering options. |
| [Expression](class_expression.md) | A class that stores an expression you can execute. |
| [ExternalTexture](class_externaltexture.md) | Texture which displays the content of an external buffer. |
| [FABRIK3D](class_fabrik3d.md) | Position based forward and backward reaching inverse kinematics solver. |
| [FastNoiseLite](class_fastnoiselite.md) | Generates noise using the FastNoiseLite library. |
| [FBXDocument](class_fbxdocument.md) | Handles FBX documents. |
| [FBXState](class_fbxstate.md) |  |
| [FileAccess](class_fileaccess.md) | Provides methods for file reading and writing operations. |
| [FileDialog](class_filedialog.md) | A dialog for selecting files or directories in the filesystem. |
| [FileSystemDock](class_filesystemdock.md) | Bolu editor's dock for managing files in the project. |
| [float](class_float.md) | A built-in type for floating-point numbers. |
| [FlowContainer](class_flowcontainer.md) | A container that arranges its child controls horizontally or vertically and wraps them around at the borders. |
| [FogMaterial](class_fogmaterial.md) | A material that controls how volumetric fog is rendered, to be assigned to a [FogVolume](class_fogvolume.md). |
| [FogVolume](class_fogvolume.md) | A region that contributes to the default volumetric fog from the world environment. |
| [FoldableContainer](class_foldablecontainer.md) | A container that can be expanded/collapsed. |
| [FoldableGroup](class_foldablegroup.md) | A group of foldable containers that doesn't allow more than one container to be expanded at a time. |
| [Font](class_font.md) | Abstract base class for fonts and font variations. |
| [FontFile](class_fontfile.md) | Holds font source data and prerendered glyph cache, imported from a dynamic or a bitmap font. |
| [FontVariation](class_fontvariation.md) | A variation of a font with additional settings. |
| [FramebufferCacheRD](class_framebuffercacherd.md) | Framebuffer cache manager for Rendering Device based renderers. |
| [GDExtension](class_gdextension.md) | A native library for GDExtension. |
| [GDExtensionManager](class_gdextensionmanager.md) | Provides access to GDExtension functionality. |
| [GDScript](class_gdscript.md) | A script implemented in the GDScript programming language. |
| [GDScriptLanguageProtocol](class_gdscriptlanguageprotocol.md) | GDScript language server. |
| [GDScriptSyntaxHighlighter](class_gdscriptsyntaxhighlighter.md) | A GDScript syntax highlighter that can be used with [TextEdit](class_textedit.md) and [CodeEdit](class_codeedit.md) nodes. |
| [GDScriptTextDocument](class_gdscripttextdocument.md) | Document related language server functionality. |
| [GDScriptWorkspace](class_gdscriptworkspace.md) | Workspace related language server functionality. |
| [Generic6DOFJoint3D](class_generic6dofjoint3d.md) | A physics joint that allows for complex movement and rotation between two 3D physics bodies. |
| [Geometry2D](class_geometry2d.md) | Provides methods for some common 2D geometric operations. |
| [Geometry3D](class_geometry3d.md) | Provides methods for some common 3D geometric operations. |
| [GeometryInstance3D](class_geometryinstance3d.md) | Base node for geometry-based visual instances. |
| [GLTFAccessor](class_gltfaccessor.md) | Represents a glTF accessor. |
| [GLTFAnimation](class_gltfanimation.md) |  |
| [GLTFBufferView](class_gltfbufferview.md) | Represents a glTF buffer view. |
| [GLTFCamera](class_gltfcamera.md) | Represents a glTF camera. |
| [GLTFDocument](class_gltfdocument.md) | Class for importing and exporting glTF files in and out of Bolu. |
| [GLTFDocumentExtension](class_gltfdocumentextension.md) | [GLTFDocument](class_gltfdocument.md) extension class. |
| [GLTFDocumentExtensionConvertImporterMesh](class_gltfdocumentextensionconvertimportermesh.md) |  |
| [GLTFLight](class_gltflight.md) | Represents a glTF light. |
| [GLTFMesh](class_gltfmesh.md) | GLTFMesh represents a glTF mesh. |
| [GLTFNode](class_gltfnode.md) | glTF node class. |
| [GLTFObjectModelProperty](class_gltfobjectmodelproperty.md) | Describes how to access a property as defined in the glTF object model. |
| [GLTFPhysicsBody](class_gltfphysicsbody.md) | Represents a glTF physics body. |
| [GLTFPhysicsShape](class_gltfphysicsshape.md) | Represents a glTF physics shape. |
| [GLTFSkeleton](class_gltfskeleton.md) |  |
| [GLTFSkin](class_gltfskin.md) |  |
| [GLTFSpecGloss](class_gltfspecgloss.md) | Archived glTF extension for specular/glossy materials. |
| [GLTFState](class_gltfstate.md) | Represents all data of a glTF file. |
| [GLTFTexture](class_gltftexture.md) | GLTFTexture represents a texture in a glTF file. |
| [GLTFTextureSampler](class_gltftexturesampler.md) | Represents a glTF texture sampler |
| [GodotInstance](class_godotinstance.md) | Provides access to an embedded Bolu instance. |
| [GPUParticles2D](class_gpuparticles2d.md) | A 2D particle emitter. |
| [GPUParticles3D](class_gpuparticles3d.md) | A 3D particle emitter. |
| [GPUParticlesAttractor3D](class_gpuparticlesattractor3d.md) | Abstract base class for 3D particle attractors. |
| [GPUParticlesAttractorBox3D](class_gpuparticlesattractorbox3d.md) | A box-shaped attractor that influences particles from [GPUParticles3D](class_gpuparticles3d.md) nodes. |
| [GPUParticlesAttractorSphere3D](class_gpuparticlesattractorsphere3d.md) | A spheroid-shaped attractor that influences particles from [GPUParticles3D](class_gpuparticles3d.md) nodes. |
| [GPUParticlesAttractorVectorField3D](class_gpuparticlesattractorvectorfield3d.md) | A box-shaped attractor with varying directions and strengths defined in it that influences particles from [GPUParticles3D](class_gpuparticles3d.md) nodes. |
| [GPUParticlesCollision3D](class_gpuparticlescollision3d.md) | Abstract base class for 3D particle collision shapes affecting [GPUParticles3D](class_gpuparticles3d.md) nodes. |
| [GPUParticlesCollisionBox3D](class_gpuparticlescollisionbox3d.md) | A box-shaped 3D particle collision shape affecting [GPUParticles3D](class_gpuparticles3d.md) nodes. |
| [GPUParticlesCollisionHeightField3D](class_gpuparticlescollisionheightfield3d.md) | A real-time heightmap-shaped 3D particle collision shape affecting [GPUParticles3D](class_gpuparticles3d.md) nodes. |
| [GPUParticlesCollisionSDF3D](class_gpuparticlescollisionsdf3d.md) | A baked signed distance field 3D particle collision shape affecting [GPUParticles3D](class_gpuparticles3d.md) nodes. |
| [GPUParticlesCollisionSphere3D](class_gpuparticlescollisionsphere3d.md) | A sphere-shaped 3D particle collision shape affecting [GPUParticles3D](class_gpuparticles3d.md) nodes. |
| [Gradient](class_gradient.md) | A color transition. |
| [GradientTexture1D](class_gradienttexture1d.md) | A 1D texture that uses colors obtained from a [Gradient](class_gradient.md). |
| [GradientTexture2D](class_gradienttexture2d.md) | A 2D texture that creates a pattern with colors obtained from a [Gradient](class_gradient.md). |
| [GraphEdit](class_graphedit.md) | An editor for graph-like structures, using [GraphNode](class_graphnode.md)s. |
| [GraphElement](class_graphelement.md) | A container that represents a basic element that can be placed inside a [GraphEdit](class_graphedit.md) control. |
| [GraphFrame](class_graphframe.md) | GraphFrame is a special [GraphElement](class_graphelement.md) that can be used to organize other [GraphElement](class_graphelement.md)s inside a [GraphEdit](class_graphedit.md). |
| [GraphNode](class_graphnode.md) | A container with connection ports, representing a node in a [GraphEdit](class_graphedit.md). |
| [GridContainer](class_gridcontainer.md) | A container that arranges its child controls in a grid layout. |
| [GridMap](class_gridmap.md) | Node for 3D tile-based maps. |
| [GridMapEditorPlugin](class_gridmapeditorplugin.md) | Editor for [GridMap](class_gridmap.md) nodes. |
| [GrooveJoint2D](class_groovejoint2d.md) | A physics joint that restricts the movement of two 2D physics bodies to a fixed axis. |
| [HashingContext](class_hashingcontext.md) | Provides functionality for computing cryptographic hashes chunk by chunk. |
| [HBoxContainer](class_hboxcontainer.md) | A container that arranges its child controls horizontally. |
| [HeightMapShape3D](class_heightmapshape3d.md) | A 3D heightmap shape used for physics collision. |
| [HFlowContainer](class_hflowcontainer.md) | A container that arranges its child controls horizontally and wraps them around at the borders. |
| [HingeJoint3D](class_hingejoint3d.md) | A physics joint that restricts the rotation of a 3D physics body around an axis relative to another physics body. |
| [HMACContext](class_hmaccontext.md) | Used to create an HMAC for a message using a key. |
| [HScrollBar](class_hscrollbar.md) | A horizontal scrollbar that goes from left (min) to right (max). |
| [HSeparator](class_hseparator.md) | A horizontal line used for separating other controls. |
| [HSlider](class_hslider.md) | A horizontal slider that goes from left (min) to right (max). |
| [HSplitContainer](class_hsplitcontainer.md) | A container that splits two child controls horizontally and provides a grabber for adjusting the split ratio. |
| [HTTPClient](class_httpclient.md) | Low-level hyper-text transfer protocol client. |
| [HTTPRequest](class_httprequest.md) | A node with the ability to send HTTP(S) requests. |
| [IKModifier3D](class_ikmodifier3d.md) | A node for inverse kinematics which may modify more than one bone. |
| [Image](class_image.md) | Image datatype. |
| [ImageFormatLoader](class_imageformatloader.md) | Base class to add support for specific image formats. |
| [ImageFormatLoaderExtension](class_imageformatloaderextension.md) | Base class for creating [ImageFormatLoader](class_imageformatloader.md) extensions (adding support for extra image formats). |
| [ImageTexture](class_imagetexture.md) | A [Texture2D](class_texture2d.md) based on an [Image](class_image.md). |
| [ImageTexture3D](class_imagetexture3d.md) | Texture with 3 dimensions. |
| [ImageTextureLayered](class_imagetexturelayered.md) | Base class for texture types which contain the data of multiple [ImageTexture](class_imagetexture.md)s. Each image is of the same size and format. |
| [ImmediateMesh](class_immediatemesh.md) | Mesh optimized for creating geometry manually. |
| [ImporterMesh](class_importermesh.md) | A [Resource](class_resource.md) that contains vertex array-based geometry during the import process. |
| [ImporterMeshInstance3D](class_importermeshinstance3d.md) |  |
| [Input](class_input.md) | A singleton for handling inputs. |
| [InputEvent](class_inputevent.md) | Abstract base class for input events. |
| [InputEventAction](class_inputeventaction.md) | An input event type for actions. |
| [InputEventFromWindow](class_inputeventfromwindow.md) | Abstract base class for [Viewport](class_viewport.md)-based input events. |
| [InputEventGesture](class_inputeventgesture.md) | Abstract base class for touch gestures. |
| [InputEventJoypadButton](class_inputeventjoypadbutton.md) | Represents a gamepad button being pressed or released. |
| [InputEventJoypadMotion](class_inputeventjoypadmotion.md) | Represents axis motions (such as joystick or analog triggers) from a gamepad. |
| [InputEventKey](class_inputeventkey.md) | Represents a key on a keyboard being pressed or released. |
| [InputEventMagnifyGesture](class_inputeventmagnifygesture.md) | Represents a magnifying touch gesture. |
| [InputEventMIDI](class_inputeventmidi.md) | Represents a MIDI message from a MIDI device, such as a musical keyboard. |
| [InputEventMouse](class_inputeventmouse.md) | Base input event type for mouse events. |
| [InputEventMouseButton](class_inputeventmousebutton.md) | Represents a mouse button being pressed or released. |
| [InputEventMouseMotion](class_inputeventmousemotion.md) | Represents a mouse or a pen movement. |
| [InputEventPanGesture](class_inputeventpangesture.md) | Represents a panning touch gesture. |
| [InputEventScreenDrag](class_inputeventscreendrag.md) | Represents a screen drag event. |
| [InputEventScreenTouch](class_inputeventscreentouch.md) | Represents a screen touch event. |
| [InputEventShortcut](class_inputeventshortcut.md) | Represents a triggered keyboard [Shortcut](class_shortcut.md). |
| [InputEventWithModifiers](class_inputeventwithmodifiers.md) | Abstract base class for input events affected by modifier keys like `Shift` and `Alt`. |
| [InputMap](class_inputmap.md) | A singleton that manages all [InputEventAction](class_inputeventaction.md)s. |
| [InstancePlaceholder](class_instanceplaceholder.md) | Placeholder for the root [Node](class_node.md) of a [PackedScene](class_packedscene.md). |
| [int](class_int.md) | A built-in type for integers. |
| [IntervalTweener](class_intervaltweener.md) | Creates an idle interval in a [Tween](class_tween.md) animation. |
| [IP](class_ip.md) | Internet protocol (IP) support functions such as DNS resolution. |
| [ItemList](class_itemlist.md) | A vertical list of selectable items with one or multiple columns. |
| [IterateIK3D](class_iterateik3d.md) | A [SkeletonModifier3D](class_skeletonmodifier3d.md) to approach the goal by repeating small rotations. |
| [JacobianIK3D](class_jacobianik3d.md) | Jacobian transpose based inverse kinematics solver. |
| [JavaClass](class_javaclass.md) | Represents a class from the Java Native Interface. |
| [JavaClassWrapper](class_javaclasswrapper.md) | Provides access to the Java Native Interface. |
| [JavaObject](class_javaobject.md) | Represents an object from the Java Native Interface. |
| [JavaScriptBridge](class_javascriptbridge.md) | Singleton that connects the engine with the browser's JavaScript context in Web export. |
| [JavaScriptObject](class_javascriptobject.md) | A wrapper class for web native JavaScript objects. |
| [JNISingleton](class_jnisingleton.md) | Singleton that connects the engine with Android plugins to interface with native Android code. |
| [Joint2D](class_joint2d.md) | Abstract base class for all 2D physics joints. |
| [Joint3D](class_joint3d.md) | Abstract base class for all 3D physics joints. |
| [JointLimitation3D](class_jointlimitation3d.md) | A base class of the limitation that interacts with [ChainIK3D](class_chainik3d.md). |
| [JointLimitationCone3D](class_jointlimitationcone3d.md) | A cone shape limitation that interacts with [ChainIK3D](class_chainik3d.md). |
| [JSON](class_json.md) | Helper class for creating and parsing JSON data. |
| [JSONRPC](class_jsonrpc.md) | A helper to handle dictionaries which look like JSONRPC documents. |
| [KinematicCollision2D](class_kinematiccollision2d.md) | Holds collision data from the movement of a [PhysicsBody2D](class_physicsbody2d.md). |
| [KinematicCollision3D](class_kinematiccollision3d.md) | Holds collision data from the movement of a [PhysicsBody3D](class_physicsbody3d.md). |
| [Label](class_label.md) | A control for displaying plain text. |
| [Label3D](class_label3d.md) | A node for displaying plain text in 3D space. |
| [LabelSettings](class_labelsettings.md) | Provides common settings to customize the text in a [Label](class_label.md). |
| [Light2D](class_light2d.md) | Casts light in a 2D environment. |
| [Light3D](class_light3d.md) | Provides a base class for different kinds of light nodes. |
| [LightmapGI](class_lightmapgi.md) | Computes and stores baked lightmaps for fast global illumination. |
| [LightmapGIData](class_lightmapgidata.md) | Contains baked lightmap and dynamic object probe data for [LightmapGI](class_lightmapgi.md). |
| [Lightmapper](class_lightmapper.md) | Abstract class extended by lightmappers, for use in [LightmapGI](class_lightmapgi.md). |
| [LightmapperRD](class_lightmapperrd.md) | The built-in GPU-based lightmapper for use with [LightmapGI](class_lightmapgi.md). |
| [LightmapProbe](class_lightmapprobe.md) | Represents a single manually placed probe for dynamic object lighting with [LightmapGI](class_lightmapgi.md). |
| [LightOccluder2D](class_lightoccluder2d.md) | Occludes light cast by a Light2D, casting shadows. |
| [LimitAngularVelocityModifier3D](class_limitangularvelocitymodifier3d.md) | Limit bone rotation angular velocity. |
| [Line2D](class_line2d.md) | A 2D polyline that can optionally be textured. |
| [LineEdit](class_lineedit.md) | An input field for single-line text. |
| [LinkButton](class_linkbutton.md) | A button that represents a link. |
| [Logger](class_logger.md) | Custom logger to receive messages from the internal error/warning stream. |
| [LookAtModifier3D](class_lookatmodifier3d.md) | The [LookAtModifier3D](class_lookatmodifier3d.md) rotates a bone to look at a target. |
| [MainLoop](class_mainloop.md) | Abstract base class for the game's main loop. |
| [MarginContainer](class_margincontainer.md) | A container that keeps a margin around its child controls. |
| [Marker2D](class_marker2d.md) | Generic 2D position hint for editing. |
| [Marker3D](class_marker3d.md) | Generic 3D position hint for editing. |
| [Marshalls](class_marshalls.md) | Data transformation (marshaling) and encoding helpers. |
| [Material](class_material.md) | Virtual base class for applying visual properties to an object, such as color and roughness. |
| [MenuBar](class_menubar.md) | A horizontal menu bar that creates a menu for each [PopupMenu](class_popupmenu.md) child. |
| [MenuButton](class_menubutton.md) | A button that brings up a [PopupMenu](class_popupmenu.md) when clicked. |
| [Mesh](class_mesh.md) | A [Resource](class_resource.md) that contains vertex array-based geometry. |
| [MeshConvexDecompositionSettings](class_meshconvexdecompositionsettings.md) | Parameters to be used with a [Mesh](class_mesh.md) convex decomposition operation. |
| [MeshDataTool](class_meshdatatool.md) | Helper tool to access and edit [Mesh](class_mesh.md) data. |
| [MeshInstance2D](class_meshinstance2d.md) | Node used for displaying a [Mesh](class_mesh.md) in 2D. |
| [MeshInstance3D](class_meshinstance3d.md) | Node that instances meshes into a scenario. |
| [MeshLibrary](class_meshlibrary.md) | Library of meshes. |
| [MeshTexture](class_meshtexture.md) | Simple texture that uses a mesh to draw itself. |
| [MethodTweener](class_methodtweener.md) | Interpolates an abstract value and supplies it to a method called over time. |
| [MissingNode](class_missingnode.md) | An internal editor class intended for keeping the data of unrecognized nodes. |
| [MissingResource](class_missingresource.md) | An internal editor class intended for keeping the data of unrecognized resources. |
| [MobileVRInterface](class_mobilevrinterface.md) | Generic mobile VR implementation. |
| [ModifierBoneTarget3D](class_modifierbonetarget3d.md) | А node that dynamically copies the 3D transform of a bone in its parent [Skeleton3D](class_skeleton3d.md). |
| [MovieWriter](class_moviewriter.md) | Abstract class for non-real-time video recording encoders. |
| [MultiMesh](class_multimesh.md) | Provides high-performance drawing of a mesh multiple times using GPU instancing. |
| [MultiMeshInstance2D](class_multimeshinstance2d.md) | Node that instances a [MultiMesh](class_multimesh.md) in 2D. |
| [MultiMeshInstance3D](class_multimeshinstance3d.md) | Node that instances a [MultiMesh](class_multimesh.md). |
| [MultiplayerAPI](class_multiplayerapi.md) | High-level multiplayer API interface. |
| [MultiplayerAPIExtension](class_multiplayerapiextension.md) | Base class used for extending the [MultiplayerAPI](class_multiplayerapi.md). |
| [MultiplayerPeer](class_multiplayerpeer.md) | Abstract class for specialized [PacketPeer](class_packetpeer.md)s used by the [MultiplayerAPI](class_multiplayerapi.md). |
| [MultiplayerPeerExtension](class_multiplayerpeerextension.md) | Class that can be inherited to implement custom multiplayer API networking layers via GDExtension. |
| [MultiplayerSpawner](class_multiplayerspawner.md) | Automatically replicates spawnable nodes from the authority to other multiplayer peers. |
| [MultiplayerSynchronizer](class_multiplayersynchronizer.md) | Synchronizes properties from the multiplayer authority to the remote peers. |
| [Mutex](class_mutex.md) | A binary [Semaphore](class_semaphore.md) for synchronization of multiple [Thread](class_thread.md)s. |
| [NativeMenu](class_nativemenu.md) | A server interface for OS native menus. |
| [NavigationAgent2D](class_navigationagent2d.md) | A 2D agent used to pathfind to a position while avoiding obstacles. |
| [NavigationAgent3D](class_navigationagent3d.md) | A 3D agent used to pathfind to a position while avoiding obstacles. |
| [NavigationLink2D](class_navigationlink2d.md) | A link between two positions on [NavigationRegion2D](class_navigationregion2d.md)s that agents can be routed through. |
| [NavigationLink3D](class_navigationlink3d.md) | A link between two positions on [NavigationRegion3D](class_navigationregion3d.md)s that agents can be routed through. |
| [NavigationMesh](class_navigationmesh.md) | A navigation mesh that defines traversable areas and obstacles. |
| [NavigationMeshGenerator](class_navigationmeshgenerator.md) | Helper class for creating and clearing navigation meshes. |
| [NavigationMeshSourceGeometryData2D](class_navigationmeshsourcegeometrydata2d.md) | Container for parsed source geometry data used in navigation mesh baking. |
| [NavigationMeshSourceGeometryData3D](class_navigationmeshsourcegeometrydata3d.md) | Container for parsed source geometry data used in navigation mesh baking. |
| [NavigationObstacle2D](class_navigationobstacle2d.md) | 2D obstacle used to affect navigation mesh baking or constrain velocities of avoidance controlled agents. |
| [NavigationObstacle3D](class_navigationobstacle3d.md) | 3D obstacle used to affect navigation mesh baking or constrain velocities of avoidance controlled agents. |
| [NavigationPathQueryParameters2D](class_navigationpathqueryparameters2d.md) | Provides parameters for 2D navigation path queries. |
| [NavigationPathQueryParameters3D](class_navigationpathqueryparameters3d.md) | Provides parameters for 3D navigation path queries. |
| [NavigationPathQueryResult2D](class_navigationpathqueryresult2d.md) | Represents the result of a 2D pathfinding query. |
| [NavigationPathQueryResult3D](class_navigationpathqueryresult3d.md) | Represents the result of a 3D pathfinding query. |
| [NavigationPolygon](class_navigationpolygon.md) | A 2D navigation mesh that describes a traversable surface for pathfinding. |
| [NavigationRegion2D](class_navigationregion2d.md) | A traversable 2D region that [NavigationAgent2D](class_navigationagent2d.md)s can use for pathfinding. |
| [NavigationRegion3D](class_navigationregion3d.md) | A traversable 3D region that [NavigationAgent3D](class_navigationagent3d.md)s can use for pathfinding. |
| [NavigationServer2D](class_navigationserver2d.md) | A server interface for low-level 2D navigation access. |
| [NavigationServer2DManager](class_navigationserver2dmanager.md) | A singleton for managing [NavigationServer2D](class_navigationserver2d.md) implementations. |
| [NavigationServer3D](class_navigationserver3d.md) | A server interface for low-level 3D navigation access. |
| [NavigationServer3DManager](class_navigationserver3dmanager.md) | A singleton for managing [NavigationServer3D](class_navigationserver3d.md) implementations. |
| [NinePatchRect](class_ninepatchrect.md) | A control that displays a texture by keeping its corners intact, but tiling its edges and center. |
| [Node](class_node.md) | Base class for all scene objects. |
| [Node2D](class_node2d.md) | A 2D game object, inherited by all 2D-related nodes. Has a position, rotation, scale, and skew. |
| [Node3D](class_node3d.md) | Base object in 3D space, inherited by all 3D nodes. |
| [Node3DGizmo](class_node3dgizmo.md) | Abstract class to expose editor gizmos for [Node3D](class_node3d.md). |
| [NodePath](class_nodepath.md) | A pre-parsed scene tree path. |
| [Noise](class_noise.md) | Abstract base class for noise generators. |
| [NoiseTexture2D](class_noisetexture2d.md) | A 2D texture filled with noise generated by a [Noise](class_noise.md) object. |
| [NoiseTexture3D](class_noisetexture3d.md) | A 3D texture filled with noise generated by a [Noise](class_noise.md) object. |
| [Object](class_object.md) | Base class for all other classes in the engine. |
| [Occluder3D](class_occluder3d.md) | Occluder shape resource for use with occlusion culling in [OccluderInstance3D](class_occluderinstance3d.md). |
| [OccluderInstance3D](class_occluderinstance3d.md) | Provides occlusion culling for 3D nodes, which improves performance in closed areas. |
| [OccluderPolygon2D](class_occluderpolygon2d.md) | Defines a 2D polygon for LightOccluder2D. |
| [OfflineMultiplayerPeer](class_offlinemultiplayerpeer.md) | A [MultiplayerPeer](class_multiplayerpeer.md) which is always connected and acts as a server. |
| [OggPacketSequence](class_oggpacketsequence.md) | A sequence of Ogg packets. |
| [OggPacketSequencePlayback](class_oggpacketsequenceplayback.md) |  |
| [OmniLight3D](class_omnilight3d.md) | Omnidirectional light, such as a light bulb or a candle. |
| [OpenXRAction](class_openxraction.md) | An OpenXR action. |
| [OpenXRActionBindingModifier](class_openxractionbindingmodifier.md) | Binding modifier that applies on individual actions related to an interaction profile. |
| [OpenXRActionMap](class_openxractionmap.md) | Collection of [OpenXRActionSet](class_openxractionset.md) and [OpenXRInteractionProfile](class_openxrinteractionprofile.md) resources for the OpenXR module. |
| [OpenXRActionSet](class_openxractionset.md) | Collection of [OpenXRAction](class_openxraction.md) resources that make up an action set. |
| [OpenXRAnalogThresholdModifier](class_openxranalogthresholdmodifier.md) | The analog threshold binding modifier can modify a float input to a boolean input with specified thresholds. |
| [OpenXRAnchorTracker](class_openxranchortracker.md) | Positional tracker for our spatial entity anchor extension. |
| [OpenXRAndroidThreadSettingsExtension](class_openxrandroidthreadsettingsextension.md) | Wraps the `XR_KHR_android_thread_settings`(https://registry.khronos.org/OpenXR/specs/1.1/html/xrspec.html#XR_KHR_android_thread_settings) extension. |
| [OpenXRAPIExtension](class_openxrapiextension.md) | Makes the OpenXR API available for GDExtension. |
| [OpenXRBindingModifier](class_openxrbindingmodifier.md) | Binding modifier base class. |
| [OpenXRBindingModifierEditor](class_openxrbindingmodifiereditor.md) | Binding modifier editor. |
| [OpenXRCompositionLayer](class_openxrcompositionlayer.md) | The parent class of all OpenXR composition layer nodes. |
| [OpenXRCompositionLayerCylinder](class_openxrcompositionlayercylinder.md) | An OpenXR composition layer that is rendered as an internal slice of a cylinder. |
| [OpenXRCompositionLayerEquirect](class_openxrcompositionlayerequirect.md) | An OpenXR composition layer that is rendered as an internal slice of a sphere. |
| [OpenXRCompositionLayerQuad](class_openxrcompositionlayerquad.md) | An OpenXR composition layer that is rendered as a quad. |
| [OpenXRDpadBindingModifier](class_openxrdpadbindingmodifier.md) | The DPad binding modifier converts an axis input to a dpad output. |
| [OpenXRExtensionWrapper](class_openxrextensionwrapper.md) | Allows implementing OpenXR extensions with GDExtension. |
| [OpenXRExtensionWrapperExtension](class_openxrextensionwrapperextension.md) | Allows implementing OpenXR extensions with GDExtension. |
| [OpenXRFrameSynthesisExtension](class_openxrframesynthesisextension.md) | The OpenXR Frame synthesis extension allows for advanced reprojection at low(er) framerates. |
| [OpenXRFutureExtension](class_openxrfutureextension.md) | The OpenXR Future extension allows for asynchronous APIs to be used. |
| [OpenXRFutureResult](class_openxrfutureresult.md) | Result object tracking the asynchronous result of an OpenXR Future object. |
| [OpenXRHand](class_openxrhand.md) | Node supporting hand and finger tracking in OpenXR. |
| [OpenXRHapticBase](class_openxrhapticbase.md) | OpenXR Haptic feedback base class. |
| [OpenXRHapticVibration](class_openxrhapticvibration.md) | Vibration haptic feedback. |
| [OpenXRInteractionProfile](class_openxrinteractionprofile.md) | Suggested bindings object for OpenXR. |
| [OpenXRInteractionProfileEditor](class_openxrinteractionprofileeditor.md) | Default OpenXR interaction profile editor. |
| [OpenXRInteractionProfileEditorBase](class_openxrinteractionprofileeditorbase.md) | Base class for editing interaction profiles. |
| [OpenXRInteractionProfileMetadata](class_openxrinteractionprofilemetadata.md) | Meta class registering supported devices in OpenXR. |
| [OpenXRInterface](class_openxrinterface.md) | Our OpenXR interface. |
| [OpenXRIPBinding](class_openxripbinding.md) | Defines a binding between an [OpenXRAction](class_openxraction.md) and an XR input or output. |
| [OpenXRIPBindingModifier](class_openxripbindingmodifier.md) | Binding modifier that applies directly on an interaction profile. |
| [OpenXRMarkerTracker](class_openxrmarkertracker.md) | Spatial entity tracker for our spatial entity marker tracking extension. |
| [OpenXRPlaneTracker](class_openxrplanetracker.md) | Spatial entity tracker for our spatial entity plane tracking extension. |
| [OpenXRRenderModel](class_openxrrendermodel.md) | This node will display an OpenXR render model. |
| [OpenXRRenderModelExtension](class_openxrrendermodelextension.md) | This class implements the OpenXR Render Model Extension. |
| [OpenXRRenderModelManager](class_openxrrendermodelmanager.md) | Helper node that will automatically manage displaying render models. |
| [OpenXRSpatialAnchorCapability](class_openxrspatialanchorcapability.md) | Implementation for handling spatial entity anchor logic. |
| [OpenXRSpatialCapabilityConfigurationAnchor](class_openxrspatialcapabilityconfigurationanchor.md) | Configuration header for spatial anchors. |
| [OpenXRSpatialCapabilityConfigurationAprilTag](class_openxrspatialcapabilityconfigurationapriltag.md) | Configuration header for April tag markers. |
| [OpenXRSpatialCapabilityConfigurationAruco](class_openxrspatialcapabilityconfigurationaruco.md) | Configuration header for Aruco markers. |
| [OpenXRSpatialCapabilityConfigurationBaseHeader](class_openxrspatialcapabilityconfigurationbaseheader.md) | Wrapper base class for OpenXR Spatial Capability Configuration headers. |
| [OpenXRSpatialCapabilityConfigurationMicroQrCode](class_openxrspatialcapabilityconfigurationmicroqrcode.md) | Configuration header for QR code markers. |
| [OpenXRSpatialCapabilityConfigurationPlaneTracking](class_openxrspatialcapabilityconfigurationplanetracking.md) | Configuration header for plane tracking. |
| [OpenXRSpatialCapabilityConfigurationQrCode](class_openxrspatialcapabilityconfigurationqrcode.md) | Configuration header for micro QR code markers. |
| [OpenXRSpatialComponentAnchorList](class_openxrspatialcomponentanchorlist.md) | Object for storing the queries anchor result data. |
| [OpenXRSpatialComponentBounded2DList](class_openxrspatialcomponentbounded2dlist.md) | Object for storing the queries bounded2d result data. |
| [OpenXRSpatialComponentBounded3DList](class_openxrspatialcomponentbounded3dlist.md) | Object for storing the queries bounded3d result data. |
| [OpenXRSpatialComponentData](class_openxrspatialcomponentdata.md) | Object for storing OpenXR spatial entity component data. |
| [OpenXRSpatialComponentMarkerList](class_openxrspatialcomponentmarkerlist.md) | Object for storing the queries marker result data. |
| [OpenXRSpatialComponentMesh2DList](class_openxrspatialcomponentmesh2dlist.md) | Object for storing the queries mesh2d result data. |
| [OpenXRSpatialComponentMesh3DList](class_openxrspatialcomponentmesh3dlist.md) | Object for storing the queries mesh3d result data. |
| [OpenXRSpatialComponentParentList](class_openxrspatialcomponentparentlist.md) | Object for storing the queries parent result data. |
| [OpenXRSpatialComponentPersistenceList](class_openxrspatialcomponentpersistencelist.md) | Object for storing the query persistence result data. |
| [OpenXRSpatialComponentPlaneAlignmentList](class_openxrspatialcomponentplanealignmentlist.md) | Object for storing the queries plane alignment result data. |
| [OpenXRSpatialComponentPlaneSemanticLabelList](class_openxrspatialcomponentplanesemanticlabellist.md) | Object for storing the queries plane semantic label result data. |
| [OpenXRSpatialComponentPolygon2DList](class_openxrspatialcomponentpolygon2dlist.md) | Object for storing the queries polygon2d result data. |
| [OpenXRSpatialContextPersistenceConfig](class_openxrspatialcontextpersistenceconfig.md) | Configuration header for spatial persistence. |
| [OpenXRSpatialEntityExtension](class_openxrspatialentityextension.md) | OpenXR extension that handles spatial entities. |
| [OpenXRSpatialEntityTracker](class_openxrspatialentitytracker.md) | Base class for Positional trackers managed by OpenXR's spatial entity extensions. |
| [OpenXRSpatialMarkerTrackingCapability](class_openxrspatialmarkertrackingcapability.md) | Implementation for handling spatial entity marker tracking logic. |
| [OpenXRSpatialPlaneTrackingCapability](class_openxrspatialplanetrackingcapability.md) | Implementation for handling spatial entity plane tracking logic. |
| [OpenXRSpatialQueryResultData](class_openxrspatialqueryresultdata.md) | Object for storing the main query result data. |
| [OpenXRStructureBase](class_openxrstructurebase.md) | Object for storing OpenXR structure data. |
| [OpenXRVisibilityMask](class_openxrvisibilitymask.md) | Draws a stereo correct visibility mask. |
| [OptimizedTranslation](class_optimizedtranslation.md) | An optimized translation. |
| [OptionButton](class_optionbutton.md) | A button that brings up a dropdown with selectable options when pressed. |
| [ORMMaterial3D](class_ormmaterial3d.md) | A PBR (Physically Based Rendering) material to be used on 3D objects. Uses an ORM texture. |
| [OS](class_os.md) | Provides access to common operating system functionalities. |
| [PackedByteArray](class_packedbytearray.md) | A packed array of bytes. |
| [PackedColorArray](class_packedcolorarray.md) | A packed array of [Color](class_color.md)s. |
| [PackedDataContainer](class_packeddatacontainer.md) | Efficiently packs and serializes [Array](class_array.md) or [Dictionary](class_dictionary.md). |
| [PackedDataContainerRef](class_packeddatacontainerref.md) | An internal class used by [PackedDataContainer](class_packeddatacontainer.md) to pack nested arrays and dictionaries. |
| [PackedFloat32Array](class_packedfloat32array.md) | A packed array of 32-bit floating-point values. |
| [PackedFloat64Array](class_packedfloat64array.md) | A packed array of 64-bit floating-point values. |
| [PackedInt32Array](class_packedint32array.md) | A packed array of 32-bit integers. |
| [PackedInt64Array](class_packedint64array.md) | A packed array of 64-bit integers. |
| [PackedScene](class_packedscene.md) | An abstraction of a serialized scene. |
| [PackedStringArray](class_packedstringarray.md) | A packed array of [String](class_string.md)s. |
| [PackedVector2Array](class_packedvector2array.md) | A packed array of [Vector2](class_vector2.md)s. |
| [PackedVector3Array](class_packedvector3array.md) | A packed array of [Vector3](class_vector3.md)s. |
| [PackedVector4Array](class_packedvector4array.md) | A packed array of [Vector4](class_vector4.md)s. |
| [PacketPeer](class_packetpeer.md) | Abstraction and base class for packet-based protocols. |
| [PacketPeerDTLS](class_packetpeerdtls.md) | DTLS packet peer. |
| [PacketPeerExtension](class_packetpeerextension.md) |  |
| [PacketPeerStream](class_packetpeerstream.md) | Wrapper to use a PacketPeer over a StreamPeer. |
| [PacketPeerUDP](class_packetpeerudp.md) | UDP packet peer. |
| [Panel](class_panel.md) | A GUI control that displays a [StyleBox](class_stylebox.md). |
| [PanelContainer](class_panelcontainer.md) | A container that keeps its child controls within the area of a [StyleBox](class_stylebox.md). |
| [PanoramaSkyMaterial](class_panoramaskymaterial.md) | A material that provides a special texture to a [Sky](class_sky.md), usually an HDR panorama. |
| [Parallax2D](class_parallax2d.md) | A node used to create a parallax scrolling background. |
| [ParallaxBackground](class_parallaxbackground.md) | A node used to create a parallax scrolling background. |
| [ParallaxLayer](class_parallaxlayer.md) | A parallax scrolling layer to be used with [ParallaxBackground](class_parallaxbackground.md). |
| [ParticleProcessMaterial](class_particleprocessmaterial.md) | Holds a particle configuration for [GPUParticles2D](class_gpuparticles2d.md) or [GPUParticles3D](class_gpuparticles3d.md) nodes. |
| [Path2D](class_path2d.md) | Contains a [Curve2D](class_curve2d.md) path for [PathFollow2D](class_pathfollow2d.md) nodes to follow. |
| [Path3D](class_path3d.md) | Contains a [Curve3D](class_curve3d.md) path for [PathFollow3D](class_pathfollow3d.md) nodes to follow. |
| [PathFollow2D](class_pathfollow2d.md) | Point sampler for a [Path2D](class_path2d.md). |
| [PathFollow3D](class_pathfollow3d.md) | Point sampler for a [Path3D](class_path3d.md). |
| [PCKPacker](class_pckpacker.md) | Creates packages that can be loaded into a running project. |
| [Performance](class_performance.md) | Exposes performance-related data. |
| [PhysicalBone2D](class_physicalbone2d.md) | A [RigidBody2D](class_rigidbody2d.md)-derived node used to make [Bone2D](class_bone2d.md)s in a [Skeleton2D](class_skeleton2d.md) react to physics. |
| [PhysicalBone3D](class_physicalbone3d.md) | A physics body used to make bones in a [Skeleton3D](class_skeleton3d.md) react to physics. |
| [PhysicalBoneSimulator3D](class_physicalbonesimulator3d.md) | Node that can be the parent of [PhysicalBone3D](class_physicalbone3d.md) and can apply the simulation results to [Skeleton3D](class_skeleton3d.md). |
| [PhysicalSkyMaterial](class_physicalskymaterial.md) | A material that defines a sky for a [Sky](class_sky.md) resource by a set of physical properties. |
| [PhysicsBody2D](class_physicsbody2d.md) | Abstract base class for 2D game objects affected by physics. |
| [PhysicsBody3D](class_physicsbody3d.md) | Abstract base class for 3D game objects affected by physics. |
| [PhysicsDirectBodyState2D](class_physicsdirectbodystate2d.md) | Provides direct access to a physics body in the [PhysicsServer2D](class_physicsserver2d.md). |
| [PhysicsDirectBodyState2DExtension](class_physicsdirectbodystate2dextension.md) | Provides virtual methods that can be overridden to create custom [PhysicsDirectBodyState2D](class_physicsdirectbodystate2d.md) implementations. |
| [PhysicsDirectBodyState3D](class_physicsdirectbodystate3d.md) | Provides direct access to a physics body in the [PhysicsServer3D](class_physicsserver3d.md). |
| [PhysicsDirectBodyState3DExtension](class_physicsdirectbodystate3dextension.md) | Provides virtual methods that can be overridden to create custom [PhysicsDirectBodyState3D](class_physicsdirectbodystate3d.md) implementations. |
| [PhysicsDirectSpaceState2D](class_physicsdirectspacestate2d.md) | Provides direct access to a physics space in the [PhysicsServer2D](class_physicsserver2d.md). |
| [PhysicsDirectSpaceState2DExtension](class_physicsdirectspacestate2dextension.md) | Provides virtual methods that can be overridden to create custom [PhysicsDirectSpaceState2D](class_physicsdirectspacestate2d.md) implementations. |
| [PhysicsDirectSpaceState3D](class_physicsdirectspacestate3d.md) | Provides direct access to a physics space in the [PhysicsServer3D](class_physicsserver3d.md). |
| [PhysicsDirectSpaceState3DExtension](class_physicsdirectspacestate3dextension.md) | Provides virtual methods that can be overridden to create custom [PhysicsDirectSpaceState3D](class_physicsdirectspacestate3d.md) implementations. |
| [PhysicsMaterial](class_physicsmaterial.md) | Holds physics-related properties of a surface, namely its roughness and bounciness. |
| [PhysicsPointQueryParameters2D](class_physicspointqueryparameters2d.md) | Provides parameters for `PhysicsDirectSpaceState2D.intersect_point`. |
| [PhysicsPointQueryParameters3D](class_physicspointqueryparameters3d.md) | Provides parameters for `PhysicsDirectSpaceState3D.intersect_point`. |
| [PhysicsRayQueryParameters2D](class_physicsrayqueryparameters2d.md) | Provides parameters for `PhysicsDirectSpaceState2D.intersect_ray`. |
| [PhysicsRayQueryParameters3D](class_physicsrayqueryparameters3d.md) | Provides parameters for `PhysicsDirectSpaceState3D.intersect_ray`. |
| [PhysicsServer2D](class_physicsserver2d.md) | A server interface for low-level 2D physics access. |
| [PhysicsServer2DExtension](class_physicsserver2dextension.md) | Provides virtual methods that can be overridden to create custom [PhysicsServer2D](class_physicsserver2d.md) implementations. |
| [PhysicsServer2DManager](class_physicsserver2dmanager.md) | A singleton for managing [PhysicsServer2D](class_physicsserver2d.md) implementations. |
| [PhysicsServer3D](class_physicsserver3d.md) | A server interface for low-level 3D physics access. |
| [PhysicsServer3DExtension](class_physicsserver3dextension.md) | Provides virtual methods that can be overridden to create custom [PhysicsServer3D](class_physicsserver3d.md) implementations. |
| [PhysicsServer3DManager](class_physicsserver3dmanager.md) | A singleton for managing [PhysicsServer3D](class_physicsserver3d.md) implementations. |
| [PhysicsServer3DRenderingServerHandler](class_physicsserver3drenderingserverhandler.md) | A class used to provide `PhysicsServer3DExtension._soft_body_update_rendering_server` with a rendering handler for soft bodies. |
| [PhysicsShapeQueryParameters2D](class_physicsshapequeryparameters2d.md) | Provides parameters for [PhysicsDirectSpaceState2D](class_physicsdirectspacestate2d.md)'s methods. |
| [PhysicsShapeQueryParameters3D](class_physicsshapequeryparameters3d.md) | Provides parameters for [PhysicsDirectSpaceState3D](class_physicsdirectspacestate3d.md)'s methods. |
| [PhysicsTestMotionParameters2D](class_physicstestmotionparameters2d.md) | Provides parameters for `PhysicsServer2D.body_test_motion`. |
| [PhysicsTestMotionParameters3D](class_physicstestmotionparameters3d.md) | Provides parameters for `PhysicsServer3D.body_test_motion`. |
| [PhysicsTestMotionResult2D](class_physicstestmotionresult2d.md) | Describes the motion and collision result from `PhysicsServer2D.body_test_motion`. |
| [PhysicsTestMotionResult3D](class_physicstestmotionresult3d.md) | Describes the motion and collision result from `PhysicsServer3D.body_test_motion`. |
| [PinJoint2D](class_pinjoint2d.md) | A physics joint that attaches two 2D physics bodies at a single point, allowing them to freely rotate. |
| [PinJoint3D](class_pinjoint3d.md) | A physics joint that attaches two 3D physics bodies at a single point, allowing them to freely rotate. |
| [PlaceholderCubemap](class_placeholdercubemap.md) | A [Cubemap](class_cubemap.md) without image data. |
| [PlaceholderCubemapArray](class_placeholdercubemaparray.md) | A [CubemapArray](class_cubemaparray.md) without image data. |
| [PlaceholderMaterial](class_placeholdermaterial.md) | Placeholder class for a material. |
| [PlaceholderMesh](class_placeholdermesh.md) | Placeholder class for a mesh. |
| [PlaceholderTexture2D](class_placeholdertexture2d.md) | Placeholder class for a 2-dimensional texture. |
| [PlaceholderTexture2DArray](class_placeholdertexture2darray.md) | Placeholder class for a 2-dimensional texture array. |
| [PlaceholderTexture3D](class_placeholdertexture3d.md) | Placeholder class for a 3-dimensional texture. |
| [PlaceholderTextureLayered](class_placeholdertexturelayered.md) | Placeholder class for a 2-dimensional texture array. |
| [Plane](class_plane.md) | A plane in Hessian normal form. |
| [PlaneMesh](class_planemesh.md) | Class representing a planar [PrimitiveMesh](class_primitivemesh.md). |
| [PointLight2D](class_pointlight2d.md) | Positional 2D light source. |
| [PointMesh](class_pointmesh.md) | Mesh with a single point primitive. |
| [Polygon2D](class_polygon2d.md) | A 2D polygon. |
| [PolygonOccluder3D](class_polygonoccluder3d.md) | Flat 2D polygon shape for use with occlusion culling in [OccluderInstance3D](class_occluderinstance3d.md). |
| [PolygonPathFinder](class_polygonpathfinder.md) |  |
| [Popup](class_popup.md) | Base class for contextual windows and panels with fixed position. |
| [PopupMenu](class_popupmenu.md) | A modal window used to display a list of options. |
| [PopupPanel](class_popuppanel.md) | A popup with a panel background. |
| [PortableCompressedTexture2D](class_portablecompressedtexture2d.md) | Provides a compressed texture for disk and/or VRAM in a way that is portable. |
| [PrimitiveMesh](class_primitivemesh.md) | Base class for all primitive meshes. Handles applying a [Material](class_material.md) to a primitive mesh. |
| [PrismMesh](class_prismmesh.md) | Class representing a prism-shaped [PrimitiveMesh](class_primitivemesh.md). |
| [ProceduralSkyMaterial](class_proceduralskymaterial.md) | A material that defines a simple sky for a [Sky](class_sky.md) resource. |
| [ProgressBar](class_progressbar.md) | A control used for visual representation of a percentage. |
| [Projection](class_projection.md) | A 4×4 matrix for 3D projective transformations. |
| [ProjectSettings](class_projectsettings.md) | Stores globally-accessible variables. |
| [PropertyTweener](class_propertytweener.md) | Interpolates an [Object](class_object.md)'s property over time. |
| [QuadMesh](class_quadmesh.md) | Class representing a square mesh facing the camera. |
| [QuadOccluder3D](class_quadoccluder3d.md) | Flat plane shape for use with occlusion culling in [OccluderInstance3D](class_occluderinstance3d.md). |
| [Quaternion](class_quaternion.md) | A unit quaternion used for representing 3D rotations. |
| [RandomNumberGenerator](class_randomnumbergenerator.md) | Provides methods for generating pseudo-random numbers. |
| [Range](class_range.md) | Abstract base class for controls that represent a number within a range. |
| [RayCast2D](class_raycast2d.md) | A ray in 2D space, used to find the first collision object it intersects. |
| [RayCast3D](class_raycast3d.md) | A ray in 3D space, used to find the first collision object it intersects. |
| [RDAccelerationStructureGeometry](class_rdaccelerationstructuregeometry.md) | Acceleration structure geometry (used by [RenderingDevice](class_renderingdevice.md)). |
| [RDAccelerationStructureInstance](class_rdaccelerationstructureinstance.md) | Acceleration structure instance (used by [RenderingDevice](class_renderingdevice.md)). |
| [RDAttachmentFormat](class_rdattachmentformat.md) | Attachment format (used by [RenderingDevice](class_renderingdevice.md)). |
| [RDFramebufferPass](class_rdframebufferpass.md) | Framebuffer pass attachment description (used by [RenderingDevice](class_renderingdevice.md)). |
| [RDHitGroup](class_rdhitgroup.md) | Hit group (used by [RenderingDevice](class_renderingdevice.md)). |
| [RDPipelineColorBlendState](class_rdpipelinecolorblendstate.md) | Pipeline color blend state (used by [RenderingDevice](class_renderingdevice.md)). |
| [RDPipelineColorBlendStateAttachment](class_rdpipelinecolorblendstateattachment.md) | Pipeline color blend state attachment (used by [RenderingDevice](class_renderingdevice.md)). |
| [RDPipelineDepthStencilState](class_rdpipelinedepthstencilstate.md) | Pipeline depth/stencil state (used by [RenderingDevice](class_renderingdevice.md)). |
| [RDPipelineMultisampleState](class_rdpipelinemultisamplestate.md) | Pipeline multisample state (used by [RenderingDevice](class_renderingdevice.md)). |
| [RDPipelineRasterizationState](class_rdpipelinerasterizationstate.md) | Pipeline rasterization state (used by [RenderingDevice](class_renderingdevice.md)). |
| [RDPipelineShader](class_rdpipelineshader.md) | Pipeline shader (used by [RenderingDevice](class_renderingdevice.md)). |
| [RDPipelineSpecializationConstant](class_rdpipelinespecializationconstant.md) | Pipeline specialization constant (used by [RenderingDevice](class_renderingdevice.md)). |
| [RDSamplerState](class_rdsamplerstate.md) | Sampler state (used by [RenderingDevice](class_renderingdevice.md)). |
| [RDShaderFile](class_rdshaderfile.md) | Compiled shader file in SPIR-V form (used by [RenderingDevice](class_renderingdevice.md)). Not to be confused with Bolu's own [Shader](class_shader.md). |
| [RDShaderSource](class_rdshadersource.md) | Shader source code (used by [RenderingDevice](class_renderingdevice.md)). |
| [RDShaderSPIRV](class_rdshaderspirv.md) | SPIR-V intermediate representation as part of an [RDShaderFile](class_rdshaderfile.md) (used by [RenderingDevice](class_renderingdevice.md)). |
| [RDTextureFormat](class_rdtextureformat.md) | Texture format (used by [RenderingDevice](class_renderingdevice.md)). |
| [RDTextureView](class_rdtextureview.md) | Texture view (used by [RenderingDevice](class_renderingdevice.md)). |
| [RDUniform](class_rduniform.md) | Shader uniform (used by [RenderingDevice](class_renderingdevice.md)). |
| [RDVertexAttribute](class_rdvertexattribute.md) | Vertex attribute (used by [RenderingDevice](class_renderingdevice.md)). |
| [Rect2](class_rect2.md) | A 2D axis-aligned bounding box using floating-point coordinates. |
| [Rect2i](class_rect2i.md) | A 2D axis-aligned bounding box using integer coordinates. |
| [RectangleShape2D](class_rectangleshape2d.md) | A 2D rectangle shape used for physics collision. |
| [RefCounted](class_refcounted.md) | Base class for reference-counted objects. |
| [ReferenceRect](class_referencerect.md) | A rectangular box for designing UIs. |
| [ReflectionProbe](class_reflectionprobe.md) | Captures its surroundings to create fast, accurate reflections from a given point. |
| [RegEx](class_regex.md) | Class for searching text for patterns using regular expressions. |
| [RegExMatch](class_regexmatch.md) | Contains the results of a [RegEx](class_regex.md) search. |
| [RemoteTransform2D](class_remotetransform2d.md) | RemoteTransform2D pushes its own [Transform2D](class_transform2d.md) to another [Node2D](class_node2d.md) derived node in the scene. |
| [RemoteTransform3D](class_remotetransform3d.md) | RemoteTransform3D pushes its own [Transform3D](class_transform3d.md) to another [Node3D](class_node3d.md) derived Node in the scene. |
| [RenderData](class_renderdata.md) | Abstract render data object, holds frame data related to rendering a single frame of a viewport. |
| [RenderDataExtension](class_renderdataextension.md) | This class allows for a RenderData implementation to be made in GDExtension. |
| [RenderDataRD](class_renderdatard.md) | Render data implementation for the RenderingDevice based renderers. |
| [RenderingDevice](class_renderingdevice.md) | Abstraction for working with modern low-level graphics APIs. |
| [RenderingServer](class_renderingserver.md) | Server for anything visible. |
| [RenderSceneBuffers](class_renderscenebuffers.md) | Abstract scene buffers object, created for each viewport for which 3D rendering is done. |
| [RenderSceneBuffersConfiguration](class_renderscenebuffersconfiguration.md) | Configuration object used to setup a [RenderSceneBuffers](class_renderscenebuffers.md) object. |
| [RenderSceneBuffersExtension](class_renderscenebuffersextension.md) | This class allows for a RenderSceneBuffer implementation to be made in GDExtension. |
| [RenderSceneBuffersRD](class_renderscenebuffersrd.md) | Render scene buffer implementation for the RenderingDevice based renderers. |
| [RenderSceneData](class_renderscenedata.md) | Abstract render data object, holds scene data related to rendering a single frame of a viewport. |
| [RenderSceneDataExtension](class_renderscenedataextension.md) | This class allows for a RenderSceneData implementation to be made in GDExtension. |
| [RenderSceneDataRD](class_renderscenedatard.md) | Render scene data implementation for the RenderingDevice based renderers. |
| [Resource](class_resource.md) | Base class for serializable objects. |
| [ResourceFormatLoader](class_resourceformatloader.md) | Loads a specific resource type from a file. |
| [ResourceFormatSaver](class_resourceformatsaver.md) | Saves a specific resource type to a file. |
| [ResourceImporter](class_resourceimporter.md) | Base class for resource importers. |
| [ResourceImporterBitMap](class_resourceimporterbitmap.md) | Imports a [BitMap](class_bitmap.md) resource (2D array of boolean values). |
| [ResourceImporterBMFont](class_resourceimporterbmfont.md) | Imports a bitmap font in the BMFont (`.fnt`) format. |
| [ResourceImporterCSVTranslation](class_resourceimportercsvtranslation.md) | Imports comma-separated values as [Translation](class_translation.md)s. |
| [ResourceImporterDynamicFont](class_resourceimporterdynamicfont.md) | Imports a TTF, TTC, OTF, OTC, WOFF or WOFF2 font file for font rendering that adapts to any size. |
| [ResourceImporterImage](class_resourceimporterimage.md) | Imports an image for use in scripting, with no rendering capabilities. |
| [ResourceImporterImageFont](class_resourceimporterimagefont.md) | Imports a bitmap font where all glyphs have the same width and height. |
| [ResourceImporterLayeredTexture](class_resourceimporterlayeredtexture.md) | Imports a 3-dimensional texture ([Texture3D](class_texture3d.md)), a [Texture2DArray](class_texture2darray.md), a [Cubemap](class_cubemap.md) or a [CubemapArray](class_cubemaparray.md). |
| [ResourceImporterMP3](class_resourceimportermp3.md) | Imports an MP3 audio file for playback. |
| [ResourceImporterOBJ](class_resourceimporterobj.md) | Imports an OBJ 3D model as an independent [Mesh](class_mesh.md) or scene. |
| [ResourceImporterOggVorbis](class_resourceimporteroggvorbis.md) | Imports an Ogg Vorbis audio file for playback. |
| [ResourceImporterScene](class_resourceimporterscene.md) | Imports a glTF, FBX, COLLADA, or Blender 3D scene. |
| [ResourceImporterShaderFile](class_resourceimportershaderfile.md) | Imports native GLSL shaders (not Bolu shaders) as an [RDShaderFile](class_rdshaderfile.md). |
| [ResourceImporterSVG](class_resourceimportersvg.md) | Imports an SVG file as an automatically scalable texture for use in UI elements and 2D rendering. |
| [ResourceImporterTexture](class_resourceimportertexture.md) | Imports an image for use in 2D or 3D rendering. |
| [ResourceImporterTextureAtlas](class_resourceimportertextureatlas.md) | Imports a collection of textures from a PNG image into an optimized [AtlasTexture](class_atlastexture.md) for 2D rendering. |
| [ResourceImporterWAV](class_resourceimporterwav.md) | Imports a WAV audio file for playback. |
| [ResourceLoader](class_resourceloader.md) | A singleton for loading resource files. |
| [ResourcePreloader](class_resourcepreloader.md) | A node used to preload sub-resources inside a scene. |
| [ResourceSaver](class_resourcesaver.md) | A singleton for saving [Resource](class_resource.md)s to the filesystem. |
| [ResourceUID](class_resourceuid.md) | A singleton that manages the unique identifiers of all resources within a project. |
| [RetargetModifier3D](class_retargetmodifier3d.md) | A modifier to transfer parent skeleton poses (or global poses) to child skeletons in model space with different rests. |
| [RibbonTrailMesh](class_ribbontrailmesh.md) | Represents a straight ribbon-shaped [PrimitiveMesh](class_primitivemesh.md) with variable width. |
| [RichTextEffect](class_richtexteffect.md) | A custom effect for a [RichTextLabel](class_richtextlabel.md). |
| [RichTextLabel](class_richtextlabel.md) | A control for displaying text that can contain different font styles, images, and basic formatting. |
| [RID](class_rid.md) | A handle for a [Resource](class_resource.md)'s unique identifier. |
| [RigidBody2D](class_rigidbody2d.md) | A 2D physics body that is moved by a physics simulation. |
| [RigidBody3D](class_rigidbody3d.md) | A 3D physics body that is moved by a physics simulation. |
| [RootMotionView](class_rootmotionview.md) | Editor-only helper for setting up root motion in [AnimationMixer](class_animationmixer.md). |
| [SceneMultiplayer](class_scenemultiplayer.md) | High-level multiplayer API implementation. |
| [SceneReplicationConfig](class_scenereplicationconfig.md) | Configuration for properties to synchronize with a [MultiplayerSynchronizer](class_multiplayersynchronizer.md). |
| [SceneState](class_scenestate.md) | Provides access to a scene file's information. |
| [SceneTree](class_scenetree.md) | Manages the game loop via a hierarchy of nodes. |
| [SceneTreeTimer](class_scenetreetimer.md) | One-shot timer. |
| [Script](class_script.md) | A class stored as a resource. |
| [ScriptBacktrace](class_scriptbacktrace.md) | A captured backtrace of a specific script language. |
| [ScriptCreateDialog](class_scriptcreatedialog.md) | Bolu editor's popup dialog for creating new [Script](class_script.md) files. |
| [ScriptEditor](class_scripteditor.md) | Bolu editor's script editor. |
| [ScriptEditorBase](class_scripteditorbase.md) | Base editor for editing scripts in the [ScriptEditor](class_scripteditor.md). |
| [ScriptExtension](class_scriptextension.md) |  |
| [ScriptLanguage](class_scriptlanguage.md) |  |
| [ScriptLanguageExtension](class_scriptlanguageextension.md) |  |
| [ScrollBar](class_scrollbar.md) | Abstract base class for scrollbars. |
| [ScrollContainer](class_scrollcontainer.md) | A container used to provide scrollbars to a child control when needed. |
| [SegmentShape2D](class_segmentshape2d.md) | A 2D line segment shape used for physics collision. |
| [Semaphore](class_semaphore.md) | A synchronization mechanism used to control access to a shared resource by [Thread](class_thread.md)s. |
| [SeparationRayShape2D](class_separationrayshape2d.md) | A 2D ray shape used for physics collision that tries to separate itself from any collider. |
| [SeparationRayShape3D](class_separationrayshape3d.md) | A 3D ray shape used for physics collision that tries to separate itself from any collider. |
| [Separator](class_separator.md) | Abstract base class for separators. |
| [Shader](class_shader.md) | A shader implemented in the Bolu shading language. |
| [ShaderGlobalsOverride](class_shaderglobalsoverride.md) | A node used to override global shader parameters' values in a scene. |
| [ShaderInclude](class_shaderinclude.md) | A snippet of shader code to be included in a [Shader](class_shader.md) with `#include`. |
| [ShaderIncludeDB](class_shaderincludedb.md) | Internal database of built in shader include files. |
| [ShaderMaterial](class_shadermaterial.md) | A material defined by a custom [Shader](class_shader.md) program and the values of its shader parameters. |
| [Shape2D](class_shape2d.md) | Abstract base class for 2D shapes used for physics collision. |
| [Shape3D](class_shape3d.md) | Abstract base class for 3D shapes used for physics collision. |
| [ShapeCast2D](class_shapecast2d.md) | A 2D shape that sweeps a region of space to detect [CollisionObject2D](class_collisionobject2d.md)s. |
| [ShapeCast3D](class_shapecast3d.md) | A 3D shape that sweeps a region of space to detect [CollisionObject3D](class_collisionobject3d.md)s. |
| [Shortcut](class_shortcut.md) | A shortcut for binding input. |
| [Signal](class_signal.md) | A built-in type representing a signal of an [Object](class_object.md). |
| [Skeleton2D](class_skeleton2d.md) | The parent of a hierarchy of [Bone2D](class_bone2d.md)s, used to create a 2D skeletal animation. |
| [Skeleton3D](class_skeleton3d.md) | A node containing a bone hierarchy, used to create a 3D skeletal animation. |
| [SkeletonIK3D](class_skeletonik3d.md) | A node used to rotate all bones of a [Skeleton3D](class_skeleton3d.md) bone chain a way that places the end bone at a desired 3D position. |
| [SkeletonModification2D](class_skeletonmodification2d.md) | Base class for resources that operate on [Bone2D](class_bone2d.md)s in a [Skeleton2D](class_skeleton2d.md). |
| [SkeletonModification2DCCDIK](class_skeletonmodification2dccdik.md) | A modification that uses CCDIK to manipulate a series of bones to reach a target in 2D. |
| [SkeletonModification2DFABRIK](class_skeletonmodification2dfabrik.md) | A modification that uses FABRIK to manipulate a series of [Bone2D](class_bone2d.md) nodes to reach a target. |
| [SkeletonModification2DJiggle](class_skeletonmodification2djiggle.md) | A modification that jiggles [Bone2D](class_bone2d.md) nodes as they move towards a target. |
| [SkeletonModification2DLookAt](class_skeletonmodification2dlookat.md) | A modification that rotates a [Bone2D](class_bone2d.md) node to look at a target. |
| [SkeletonModification2DPhysicalBones](class_skeletonmodification2dphysicalbones.md) | A modification that applies the transforms of [PhysicalBone2D](class_physicalbone2d.md) nodes to [Bone2D](class_bone2d.md) nodes. |
| [SkeletonModification2DStackHolder](class_skeletonmodification2dstackholder.md) | A modification that holds and executes a [SkeletonModificationStack2D](class_skeletonmodificationstack2d.md). |
| [SkeletonModification2DTwoBoneIK](class_skeletonmodification2dtwoboneik.md) | A modification that rotates two bones using the law of cosines to reach the target. |
| [SkeletonModificationStack2D](class_skeletonmodificationstack2d.md) | A resource that holds a stack of [SkeletonModification2D](class_skeletonmodification2d.md)s. |
| [SkeletonModifier3D](class_skeletonmodifier3d.md) | A node that may modify a Skeleton3D's bones. |
| [SkeletonProfile](class_skeletonprofile.md) | Base class for a profile of a virtual skeleton used as a target for retargeting. |
| [SkeletonProfileHumanoid](class_skeletonprofilehumanoid.md) | A humanoid [SkeletonProfile](class_skeletonprofile.md) preset. |
| [Skin](class_skin.md) |  |
| [SkinReference](class_skinreference.md) | A reference-counted holder object for a skeleton RID used in the [RenderingServer](class_renderingserver.md). |
| [Sky](class_sky.md) | Defines a 3D environment's background by using a [Material](class_material.md). |
| [Slider](class_slider.md) | Abstract base class for sliders. |
| [SliderJoint3D](class_sliderjoint3d.md) | A physics joint that restricts the movement of a 3D physics body along an axis relative to another physics body. |
| [SocketServer](class_socketserver.md) | An abstract class for servers based on sockets. |
| [SoftBody3D](class_softbody3d.md) | A deformable 3D physics mesh. |
| [SphereMesh](class_spheremesh.md) | Class representing a spherical [PrimitiveMesh](class_primitivemesh.md). |
| [SphereOccluder3D](class_sphereoccluder3d.md) | Spherical shape for use with occlusion culling in [OccluderInstance3D](class_occluderinstance3d.md). |
| [SphereShape3D](class_sphereshape3d.md) | A 3D sphere shape used for physics collision. |
| [SpinBox](class_spinbox.md) | An input field for numbers. |
| [SplineIK3D](class_splineik3d.md) | A [SkeletonModifier3D](class_skeletonmodifier3d.md) for aligning bones along a [Path3D](class_path3d.md). |
| [SplitContainer](class_splitcontainer.md) | A container that arranges child controls horizontally or vertically and provides grabbers for adjusting the split ratios between them. |
| [SpotLight3D](class_spotlight3d.md) | A spotlight, such as a reflector spotlight or a lantern. |
| [SpringArm3D](class_springarm3d.md) | A 3D raycast that dynamically moves its children near the collision point. |
| [SpringBoneCollision3D](class_springbonecollision3d.md) | A base class of the collision that interacts with [SpringBoneSimulator3D](class_springbonesimulator3d.md). |
| [SpringBoneCollisionCapsule3D](class_springbonecollisioncapsule3d.md) | A capsule shape collision that interacts with [SpringBoneSimulator3D](class_springbonesimulator3d.md). |
| [SpringBoneCollisionPlane3D](class_springbonecollisionplane3d.md) | An infinite plane collision that interacts with [SpringBoneSimulator3D](class_springbonesimulator3d.md). |
| [SpringBoneCollisionSphere3D](class_springbonecollisionsphere3d.md) | A sphere shape collision that interacts with [SpringBoneSimulator3D](class_springbonesimulator3d.md). |
| [SpringBoneSimulator3D](class_springbonesimulator3d.md) | A [SkeletonModifier3D](class_skeletonmodifier3d.md) to apply inertial wavering to bone chains. |
| [Sprite2D](class_sprite2d.md) | General-purpose sprite node. |
| [Sprite3D](class_sprite3d.md) | 2D sprite node in a 3D world. |
| [SpriteBase3D](class_spritebase3d.md) | 2D sprite node in 3D environment. |
| [SpriteFrames](class_spriteframes.md) | Sprite frame library for AnimatedSprite2D and AnimatedSprite3D. |
| [StandardMaterial3D](class_standardmaterial3d.md) | A PBR (Physically Based Rendering) material to be used on 3D objects. |
| [StaticBody2D](class_staticbody2d.md) | A 2D physics body that can't be moved by external forces. When moved manually, it doesn't affect other bodies in its path. |
| [StaticBody3D](class_staticbody3d.md) | A 3D physics body that can't be moved by external forces. When moved manually, it doesn't affect other bodies in its path. |
| [StatusIndicator](class_statusindicator.md) | Application status indicator (aka notification area icon). 		**Note:** Status indicator is implemented on macOS and Windows. |
| [StreamPeer](class_streampeer.md) | Abstract base class for interacting with streams. |
| [StreamPeerBuffer](class_streampeerbuffer.md) | A stream peer used to handle binary data streams. |
| [StreamPeerExtension](class_streampeerextension.md) |  |
| [StreamPeerGZIP](class_streampeergzip.md) | A stream peer that handles GZIP and deflate compression/decompression. |
| [StreamPeerSocket](class_streampeersocket.md) | Abstract base class for interacting with socket streams. |
| [StreamPeerTCP](class_streampeertcp.md) | A stream peer that handles TCP connections. |
| [StreamPeerTLS](class_streampeertls.md) | A stream peer that handles TLS connections. |
| [StreamPeerUDS](class_streampeeruds.md) | A stream peer that handles UNIX Domain Socket (UDS) connections. |
| [String](class_string.md) | A built-in type for strings. |
| [StringName](class_stringname.md) | A built-in type for unique strings. |
| [StyleBox](class_stylebox.md) | Abstract base class for defining stylized boxes for UI elements. |
| [StyleBoxEmpty](class_styleboxempty.md) | An empty [StyleBox](class_stylebox.md) (does not display anything). |
| [StyleBoxFlat](class_styleboxflat.md) | A customizable [StyleBox](class_stylebox.md) that doesn't use a texture. |
| [StyleBoxLine](class_styleboxline.md) | A [StyleBox](class_stylebox.md) that displays a single line of a given color and thickness. |
| [StyleBoxTexture](class_styleboxtexture.md) | A texture-based nine-patch [StyleBox](class_stylebox.md). |
| [SubtweenTweener](class_subtweentweener.md) | Runs a [Tween](class_tween.md) nested within another [Tween](class_tween.md). |
| [SubViewport](class_subviewport.md) | An interface to a game world that doesn't create a window or draw to the screen directly. |
| [SubViewportContainer](class_subviewportcontainer.md) | A container used for displaying the contents of a [SubViewport](class_subviewport.md). |
| [SurfaceTool](class_surfacetool.md) | Helper tool to create geometry. |
| [SyntaxHighlighter](class_syntaxhighlighter.md) | Base class for syntax highlighters. Provides syntax highlighting data to a [TextEdit](class_textedit.md). |
| [SystemFont](class_systemfont.md) | A font loaded from a system font. Falls back to a default theme font if not implemented on the host OS. |
| [TabBar](class_tabbar.md) | A control that provides a horizontal bar with tabs. |
| [TabContainer](class_tabcontainer.md) | A container that creates a tab for each child control, displaying only the active tab's control. |
| [TCPServer](class_tcpserver.md) | A TCP server. |
| [TextEdit](class_textedit.md) | A multiline text editor. |
| [TextLine](class_textline.md) | Holds a line of text. |
| [TextMesh](class_textmesh.md) | Generate a [PrimitiveMesh](class_primitivemesh.md) from the text. |
| [TextParagraph](class_textparagraph.md) | Holds a paragraph of text. |
| [TextServer](class_textserver.md) | A server interface for font management and text rendering. |
| [TextServerAdvanced](class_textserveradvanced.md) | An advanced text server with support for BiDi, complex text layout, and contextual OpenType features. Used in Bolu by default. |
| [TextServerDummy](class_textserverdummy.md) | A dummy text server that can't render text or manage fonts. |
| [TextServerExtension](class_textserverextension.md) | Base class for custom [TextServer](class_textserver.md) implementations (plugins). |
| [TextServerFallback](class_textserverfallback.md) | A fallback implementation of Bolu's text server, without support for BiDi and complex text layout. |
| [TextServerManager](class_textservermanager.md) | A singleton for managing [TextServer](class_textserver.md) implementations. |
| [Texture](class_texture.md) | Base class for all texture types. |
| [Texture2D](class_texture2d.md) | Texture for 2D and 3D. |
| [Texture2DArray](class_texture2darray.md) | A single texture resource which consists of multiple, separate images. Each image has the same dimensions and number of mipmap levels. |
| [Texture2DArrayRD](class_texture2darrayrd.md) | Texture Array for 2D that is bound to a texture created on the [RenderingDevice](class_renderingdevice.md). |
| [Texture2DRD](class_texture2drd.md) | Texture for 2D that is bound to a texture created on the [RenderingDevice](class_renderingdevice.md). |
| [Texture3D](class_texture3d.md) | Base class for 3-dimensional textures. |
| [Texture3DRD](class_texture3drd.md) | Texture for 3D that is bound to a texture created on the [RenderingDevice](class_renderingdevice.md). |
| [TextureButton](class_texturebutton.md) | Texture-based button. Supports Pressed, Hover, Disabled and Focused states. |
| [TextureCubemapArrayRD](class_texturecubemaparrayrd.md) | Texture Array for Cubemaps that is bound to a texture created on the [RenderingDevice](class_renderingdevice.md). |
| [TextureCubemapRD](class_texturecubemaprd.md) | Texture for Cubemap that is bound to a texture created on the [RenderingDevice](class_renderingdevice.md). |
| [TextureLayered](class_texturelayered.md) | Base class for texture types which contain the data of multiple [Image](class_image.md)s. Each image is of the same size and format. |
| [TextureLayeredRD](class_texturelayeredrd.md) | Abstract base class for layered texture RD types. |
| [TextureProgressBar](class_textureprogressbar.md) | Texture-based progress bar. Useful for loading screens and life or stamina bars. |
| [TextureRect](class_texturerect.md) | A control that displays a texture. |
| [Theme](class_theme.md) | A resource used for styling/skinning [Control](class_control.md)s and [Window](class_window.md)s. |
| [ThemeDB](class_themedb.md) | A singleton that provides access to static information about [Theme](class_theme.md) resources used by the engine and by your project. |
| [Thread](class_thread.md) | A unit of execution in a process. |
| [TileData](class_tiledata.md) | Settings for a single tile in a [TileSet](class_tileset.md). |
| [TileMap](class_tilemap.md) | Node for 2D tile-based maps. |
| [TileMapLayer](class_tilemaplayer.md) | Node for 2D tile-based maps. |
| [TileMapPattern](class_tilemappattern.md) | Holds a pattern to be copied from or pasted into [TileMap](class_tilemap.md)s. |
| [TileSet](class_tileset.md) | Tile library for tilemaps. |
| [TileSetAtlasSource](class_tilesetatlassource.md) | Exposes a 2D atlas texture as a set of tiles for a [TileSet](class_tileset.md) resource. |
| [TileSetScenesCollectionSource](class_tilesetscenescollectionsource.md) | Exposes a set of scenes as tiles for a [TileSet](class_tileset.md) resource. |
| [TileSetSource](class_tilesetsource.md) | Exposes a set of tiles for a [TileSet](class_tileset.md) resource. |
| [Time](class_time.md) | A singleton for working with time data. |
| [Timer](class_timer.md) | A countdown timer. |
| [TLSOptions](class_tlsoptions.md) | TLS configuration for clients and servers. |
| [TorusMesh](class_torusmesh.md) | Class representing a torus [PrimitiveMesh](class_primitivemesh.md). |
| [TouchScreenButton](class_touchscreenbutton.md) | Button for touch screen devices for gameplay use. |
| [Transform2D](class_transform2d.md) | A 2×3 matrix representing a 2D transformation. |
| [Transform3D](class_transform3d.md) | A 3×4 matrix representing a 3D transformation. |
| [Translation](class_translation.md) | A language translation that maps a collection of strings to their individual translations. |
| [TranslationDomain](class_translationdomain.md) | A self-contained collection of [Translation](class_translation.md) resources. |
| [TranslationServer](class_translationserver.md) | The server responsible for language translations. |
| [Tree](class_tree.md) | A control used to show a set of internal [TreeItem](class_treeitem.md)s in a hierarchical structure. |
| [TreeItem](class_treeitem.md) | An internal control for a single item inside [Tree](class_tree.md). |
| [TriangleMesh](class_trianglemesh.md) | Triangle geometry for efficient, physicsless intersection queries. |
| [TubeTrailMesh](class_tubetrailmesh.md) | Represents a straight tube-shaped [PrimitiveMesh](class_primitivemesh.md) with variable width. |
| [Tween](class_tween.md) | Lightweight object used for general-purpose animation via script, using [Tweener](class_tweener.md)s. |
| [Tweener](class_tweener.md) | Abstract class for all Tweeners used by [Tween](class_tween.md). |
| [TwoBoneIK3D](class_twoboneik3d.md) | Rotation based intersection of two circles inverse kinematics solver. |
| [UDPServer](class_udpserver.md) | Helper class to implement a UDP server. |
| [UDSServer](class_udsserver.md) | A Unix Domain Socket (UDS) server. |
| [UndoRedo](class_undoredo.md) | Provides a high-level interface for implementing undo and redo operations. |
| [UniformSetCacheRD](class_uniformsetcacherd.md) | Uniform set cache manager for Rendering Device based renderers. |
| [UPNP](class_upnp.md) | Universal Plug and Play (UPnP) functions for network device discovery, querying and port forwarding. |
| [UPNPDevice](class_upnpdevice.md) | Universal Plug and Play (UPnP) device. |
| [Variant](class_variant.md) | The most important data type in Bolu. |
| [VBoxContainer](class_vboxcontainer.md) | A container that arranges its child controls vertically. |
| [Vector2](class_vector2.md) | A 2D vector using floating-point coordinates. |
| [Vector2i](class_vector2i.md) | A 2D vector using integer coordinates. |
| [Vector3](class_vector3.md) | A 3D vector using floating-point coordinates. |
| [Vector3i](class_vector3i.md) | A 3D vector using integer coordinates. |
| [Vector4](class_vector4.md) | A 4D vector using floating-point coordinates. |
| [Vector4i](class_vector4i.md) | A 4D vector using integer coordinates. |
| [VehicleBody3D](class_vehiclebody3d.md) | A 3D physics body that simulates the behavior of a car. |
| [VehicleWheel3D](class_vehiclewheel3d.md) | A 3D physics body for a [VehicleBody3D](class_vehiclebody3d.md) that simulates the behavior of a wheel. |
| [VFlowContainer](class_vflowcontainer.md) | A container that arranges its child controls vertically and wraps them around at the borders. |
| [VideoStream](class_videostream.md) | Base resource for video streams. |
| [VideoStreamPlayback](class_videostreamplayback.md) | Internal class used by [VideoStream](class_videostream.md) to manage playback state when played from a [VideoStreamPlayer](class_videostreamplayer.md). |
| [VideoStreamPlayer](class_videostreamplayer.md) | A control used for video playback. |
| [VideoStreamTheora](class_videostreamtheora.md) | [VideoStream](class_videostream.md) resource for Ogg Theora videos. |
| [Viewport](class_viewport.md) | Abstract base class for viewports. Encapsulates drawing and interaction with a game world. |
| [ViewportTexture](class_viewporttexture.md) | Provides the content of a [Viewport](class_viewport.md) as a dynamic texture. |
| [VirtualJoystick](class_virtualjoystick.md) | A virtual joystick control for touchscreen devices. |
| [VisibleOnScreenEnabler2D](class_visibleonscreenenabler2d.md) | A rectangular region of 2D space that, when visible on screen, enables a target node. |
| [VisibleOnScreenEnabler3D](class_visibleonscreenenabler3d.md) | A box-shaped region of 3D space that, when visible on screen, enables a target node. |
| [VisibleOnScreenNotifier2D](class_visibleonscreennotifier2d.md) | A rectangular region of 2D space that detects whether it is visible on screen. |
| [VisibleOnScreenNotifier3D](class_visibleonscreennotifier3d.md) | A box-shaped region of 3D space that detects whether it is visible on screen. |
| [VisualInstance3D](class_visualinstance3d.md) | Parent of all visual 3D nodes. |
| [VisualShader](class_visualshader.md) | A custom shader program with a visual editor. |
| [VisualShaderNode](class_visualshadernode.md) | Base class for [VisualShader](class_visualshader.md) nodes. Not related to scene nodes. |
| [VisualShaderNodeBillboard](class_visualshadernodebillboard.md) | A node that controls how the object faces the camera to be used within the visual shader graph. |
| [VisualShaderNodeBooleanConstant](class_visualshadernodebooleanconstant.md) | A boolean constant to be used within the visual shader graph. |
| [VisualShaderNodeBooleanParameter](class_visualshadernodebooleanparameter.md) | A boolean parameter to be used within the visual shader graph. |
| [VisualShaderNodeClamp](class_visualshadernodeclamp.md) | Clamps a value within the visual shader graph. |
| [VisualShaderNodeColorConstant](class_visualshadernodecolorconstant.md) | A [Color](class_color.md) constant to be used within the visual shader graph. |
| [VisualShaderNodeColorFunc](class_visualshadernodecolorfunc.md) | A [Color](class_color.md) function to be used within the visual shader graph. |
| [VisualShaderNodeColorOp](class_visualshadernodecolorop.md) | A [Color](class_color.md) operator to be used within the visual shader graph. |
| [VisualShaderNodeColorParameter](class_visualshadernodecolorparameter.md) | A [Color](class_color.md) parameter to be used within the visual shader graph. |
| [VisualShaderNodeComment](class_visualshadernodecomment.md) | Only exists for compatibility. Use [VisualShaderNodeFrame](class_visualshadernodeframe.md) as a replacement. |
| [VisualShaderNodeCompare](class_visualshadernodecompare.md) | A comparison function for common types within the visual shader graph. |
| [VisualShaderNodeConstant](class_visualshadernodeconstant.md) | A base type for the constants within the visual shader graph. |
| [VisualShaderNodeCubemap](class_visualshadernodecubemap.md) | A [Cubemap](class_cubemap.md) sampling node to be used within the visual shader graph. |
| [VisualShaderNodeCubemapParameter](class_visualshadernodecubemapparameter.md) | A [Cubemap](class_cubemap.md) parameter node to be used within the visual shader graph. |
| [VisualShaderNodeCurveTexture](class_visualshadernodecurvetexture.md) | Performs a [CurveTexture](class_curvetexture.md) lookup within the visual shader graph. |
| [VisualShaderNodeCurveXYZTexture](class_visualshadernodecurvexyztexture.md) | Performs a [CurveXYZTexture](class_curvexyztexture.md) lookup within the visual shader graph. |
| [VisualShaderNodeCustom](class_visualshadernodecustom.md) | Virtual class to define custom [VisualShaderNode](class_visualshadernode.md)s for use in the Visual Shader Editor. |
| [VisualShaderNodeDerivativeFunc](class_visualshadernodederivativefunc.md) | Calculates a derivative within the visual shader graph. |
| [VisualShaderNodeDeterminant](class_visualshadernodedeterminant.md) | Calculates the determinant of a [Transform3D](class_transform3d.md) within the visual shader graph. |
| [VisualShaderNodeDistanceFade](class_visualshadernodedistancefade.md) | A visual shader node representing distance fade effect. |
| [VisualShaderNodeDotProduct](class_visualshadernodedotproduct.md) | Calculates a dot product of two vectors within the visual shader graph. |
| [VisualShaderNodeExpression](class_visualshadernodeexpression.md) | A custom visual shader graph expression written in Bolu Shading Language. |
| [VisualShaderNodeFaceForward](class_visualshadernodefaceforward.md) | Returns the vector that points in the same direction as a reference vector within the visual shader graph. |
| [VisualShaderNodeFloatConstant](class_visualshadernodefloatconstant.md) | A scalar floating-point constant to be used within the visual shader graph. |
| [VisualShaderNodeFloatFunc](class_visualshadernodefloatfunc.md) | A scalar floating-point function to be used within the visual shader graph. |
| [VisualShaderNodeFloatOp](class_visualshadernodefloatop.md) | A floating-point scalar operator to be used within the visual shader graph. |
| [VisualShaderNodeFloatParameter](class_visualshadernodefloatparameter.md) | A scalar float parameter to be used within the visual shader graph. |
| [VisualShaderNodeFrame](class_visualshadernodeframe.md) | A frame other visual shader nodes can be attached to for better organization. |
| [VisualShaderNodeFresnel](class_visualshadernodefresnel.md) | A Fresnel effect to be used within the visual shader graph. |
| [VisualShaderNodeGlobalExpression](class_visualshadernodeglobalexpression.md) | A custom global visual shader graph expression written in Bolu Shading Language. |
| [VisualShaderNodeGroupBase](class_visualshadernodegroupbase.md) | Base class for a family of nodes with variable number of input and output ports within the visual shader graph. |
| [VisualShaderNodeIf](class_visualshadernodeif.md) | Outputs a 3D vector based on the result of a floating-point comparison within the visual shader graph. |
| [VisualShaderNodeInput](class_visualshadernodeinput.md) | Represents the input shader parameter within the visual shader graph. |
| [VisualShaderNodeIntConstant](class_visualshadernodeintconstant.md) | A scalar integer constant to be used within the visual shader graph. |
| [VisualShaderNodeIntFunc](class_visualshadernodeintfunc.md) | A scalar integer function to be used within the visual shader graph. |
| [VisualShaderNodeIntOp](class_visualshadernodeintop.md) | An integer scalar operator to be used within the visual shader graph. |
| [VisualShaderNodeIntParameter](class_visualshadernodeintparameter.md) | A visual shader node for shader parameter (uniform) of type [int](class_int.md). |
| [VisualShaderNodeIs](class_visualshadernodeis.md) | A boolean comparison operator to be used within the visual shader graph. |
| [VisualShaderNodeLinearSceneDepth](class_visualshadernodelinearscenedepth.md) | A visual shader node that returns the depth value of the DEPTH_TEXTURE node in a linear space. |
| [VisualShaderNodeMix](class_visualshadernodemix.md) | Linearly interpolates between two values within the visual shader graph. |
| [VisualShaderNodeMultiplyAdd](class_visualshadernodemultiplyadd.md) | Performs a fused multiply-add operation within the visual shader graph. |
| [VisualShaderNodeOuterProduct](class_visualshadernodeouterproduct.md) | Calculates an outer product of two vectors within the visual shader graph. |
| [VisualShaderNodeOutput](class_visualshadernodeoutput.md) | Represents the output shader parameters within the visual shader graph. |
| [VisualShaderNodeParameter](class_visualshadernodeparameter.md) | A base type for the parameters within the visual shader graph. |
| [VisualShaderNodeParameterRef](class_visualshadernodeparameterref.md) | A reference to an existing [VisualShaderNodeParameter](class_visualshadernodeparameter.md). |
| [VisualShaderNodeParticleAccelerator](class_visualshadernodeparticleaccelerator.md) | A visual shader node that accelerates particles. |
| [VisualShaderNodeParticleBoxEmitter](class_visualshadernodeparticleboxemitter.md) | A visual shader node that makes particles emitted in a box shape. |
| [VisualShaderNodeParticleConeVelocity](class_visualshadernodeparticleconevelocity.md) | A visual shader node that makes particles move in a cone shape. |
| [VisualShaderNodeParticleEmit](class_visualshadernodeparticleemit.md) | A visual shader node that forces to emit a particle from a sub-emitter. |
| [VisualShaderNodeParticleEmitter](class_visualshadernodeparticleemitter.md) | A base class for particle emitters. |
| [VisualShaderNodeParticleMeshEmitter](class_visualshadernodeparticlemeshemitter.md) | A visual shader node that makes particles emitted in a shape defined by a [Mesh](class_mesh.md). |
| [VisualShaderNodeParticleMultiplyByAxisAngle](class_visualshadernodeparticlemultiplybyaxisangle.md) | A visual shader helper node for multiplying position and rotation of particles. |
| [VisualShaderNodeParticleOutput](class_visualshadernodeparticleoutput.md) | Visual shader node that defines output values for particle emitting. |
| [VisualShaderNodeParticleRandomness](class_visualshadernodeparticlerandomness.md) | Visual shader node for randomizing particle values. |
| [VisualShaderNodeParticleRingEmitter](class_visualshadernodeparticleringemitter.md) | A visual shader node that makes particles emitted in a ring shape. |
| [VisualShaderNodeParticleSphereEmitter](class_visualshadernodeparticlesphereemitter.md) | A visual shader node that makes particles emitted in a sphere shape. |
| [VisualShaderNodeProximityFade](class_visualshadernodeproximityfade.md) | A visual shader node representing proximity fade effect. |
| [VisualShaderNodeRandomRange](class_visualshadernoderandomrange.md) | A visual shader node that generates a pseudo-random scalar. |
| [VisualShaderNodeRemap](class_visualshadernoderemap.md) | A visual shader node for remap function. |
| [VisualShaderNodeReroute](class_visualshadernodereroute.md) | A node that allows rerouting a connection within the visual shader graph. |
| [VisualShaderNodeResizableBase](class_visualshadernoderesizablebase.md) | Base class for resizable nodes in a visual shader graph. |
| [VisualShaderNodeRotationByAxis](class_visualshadernoderotationbyaxis.md) | A visual shader node that modifies the rotation of the object using a rotation matrix. |
| [VisualShaderNodeSample3D](class_visualshadernodesample3d.md) | A base node for nodes which samples 3D textures in the visual shader graph. |
| [VisualShaderNodeScreenNormalWorldSpace](class_visualshadernodescreennormalworldspace.md) | A visual shader node that unpacks the screen normal texture in World Space. |
| [VisualShaderNodeScreenUVToSDF](class_visualshadernodescreenuvtosdf.md) | A function to convert screen UV to an SDF (signed-distance field), to be used within the visual shader graph. |
| [VisualShaderNodeSDFRaymarch](class_visualshadernodesdfraymarch.md) | SDF raymarching algorithm to be used within the visual shader graph. |
| [VisualShaderNodeSDFToScreenUV](class_visualshadernodesdftoscreenuv.md) | A function to convert an SDF (signed-distance field) to screen UV, to be used within the visual shader graph. |
| [VisualShaderNodeSmoothStep](class_visualshadernodesmoothstep.md) | Calculates a SmoothStep function within the visual shader graph. |
| [VisualShaderNodeStep](class_visualshadernodestep.md) | Calculates a Step function within the visual shader graph. |
| [VisualShaderNodeSwitch](class_visualshadernodeswitch.md) | A selector function for use within the visual shader graph. |
| [VisualShaderNodeTexture](class_visualshadernodetexture.md) | Performs a 2D texture lookup within the visual shader graph. |
| [VisualShaderNodeTexture2DArray](class_visualshadernodetexture2darray.md) | A 2D texture uniform array to be used within the visual shader graph. |
| [VisualShaderNodeTexture2DArrayParameter](class_visualshadernodetexture2darrayparameter.md) | A visual shader node for shader parameter (uniform) of type [Texture2DArray](class_texture2darray.md). |
| [VisualShaderNodeTexture2DParameter](class_visualshadernodetexture2dparameter.md) | Provides a 2D texture parameter within the visual shader graph. |
| [VisualShaderNodeTexture3D](class_visualshadernodetexture3d.md) | Performs a 3D texture lookup within the visual shader graph. |
| [VisualShaderNodeTexture3DParameter](class_visualshadernodetexture3dparameter.md) | Provides a 3D texture parameter within the visual shader graph. |
| [VisualShaderNodeTextureParameter](class_visualshadernodetextureparameter.md) | Performs a uniform texture lookup within the visual shader graph. |
| [VisualShaderNodeTextureParameterTriplanar](class_visualshadernodetextureparametertriplanar.md) | Performs a uniform texture lookup with triplanar within the visual shader graph. |
| [VisualShaderNodeTextureSDF](class_visualshadernodetexturesdf.md) | Performs an SDF (signed-distance field) texture lookup within the visual shader graph. |
| [VisualShaderNodeTextureSDFNormal](class_visualshadernodetexturesdfnormal.md) | Performs an SDF (signed-distance field) normal texture lookup within the visual shader graph. |
| [VisualShaderNodeTransformCompose](class_visualshadernodetransformcompose.md) | Composes a [Transform3D](class_transform3d.md) from four [Vector3](class_vector3.md)s within the visual shader graph. |
| [VisualShaderNodeTransformConstant](class_visualshadernodetransformconstant.md) | A [Transform3D](class_transform3d.md) constant for use within the visual shader graph. |
| [VisualShaderNodeTransformDecompose](class_visualshadernodetransformdecompose.md) | Decomposes a [Transform3D](class_transform3d.md) into four [Vector3](class_vector3.md)s within the visual shader graph. |
| [VisualShaderNodeTransformFunc](class_visualshadernodetransformfunc.md) | Computes a [Transform3D](class_transform3d.md) function within the visual shader graph. |
| [VisualShaderNodeTransformOp](class_visualshadernodetransformop.md) | A [Transform3D](class_transform3d.md) operator to be used within the visual shader graph. |
| [VisualShaderNodeTransformParameter](class_visualshadernodetransformparameter.md) | A [Transform3D](class_transform3d.md) parameter for use within the visual shader graph. |
| [VisualShaderNodeTransformVecMult](class_visualshadernodetransformvecmult.md) | Multiplies a [Transform3D](class_transform3d.md) and a [Vector3](class_vector3.md) within the visual shader graph. |
| [VisualShaderNodeUIntConstant](class_visualshadernodeuintconstant.md) | An unsigned scalar integer constant to be used within the visual shader graph. |
| [VisualShaderNodeUIntFunc](class_visualshadernodeuintfunc.md) | An unsigned scalar integer function to be used within the visual shader graph. |
| [VisualShaderNodeUIntOp](class_visualshadernodeuintop.md) | An unsigned integer scalar operator to be used within the visual shader graph. |
| [VisualShaderNodeUIntParameter](class_visualshadernodeuintparameter.md) | A visual shader node for shader parameter (uniform) of type unsigned [int](class_int.md). |
| [VisualShaderNodeUVFunc](class_visualshadernodeuvfunc.md) | Contains functions to modify texture coordinates (`uv`) to be used within the visual shader graph. |
| [VisualShaderNodeUVPolarCoord](class_visualshadernodeuvpolarcoord.md) | A visual shader node that modifies the texture UV using polar coordinates. |
| [VisualShaderNodeVarying](class_visualshadernodevarying.md) | A visual shader node that represents a "varying" shader value. |
| [VisualShaderNodeVaryingGetter](class_visualshadernodevaryinggetter.md) | A visual shader node that gets a value of a varying. |
| [VisualShaderNodeVaryingSetter](class_visualshadernodevaryingsetter.md) | A visual shader node that sets a value of a varying. |
| [VisualShaderNodeVec2Constant](class_visualshadernodevec2constant.md) | A [Vector2](class_vector2.md) constant to be used within the visual shader graph. |
| [VisualShaderNodeVec2Parameter](class_visualshadernodevec2parameter.md) | A [Vector2](class_vector2.md) parameter to be used within the visual shader graph. |
| [VisualShaderNodeVec3Constant](class_visualshadernodevec3constant.md) | A [Vector3](class_vector3.md) constant to be used within the visual shader graph. |
| [VisualShaderNodeVec3Parameter](class_visualshadernodevec3parameter.md) | A [Vector3](class_vector3.md) parameter to be used within the visual shader graph. |
| [VisualShaderNodeVec4Constant](class_visualshadernodevec4constant.md) | A 4D vector constant to be used within the visual shader graph. |
| [VisualShaderNodeVec4Parameter](class_visualshadernodevec4parameter.md) | A 4D vector parameter to be used within the visual shader graph. |
| [VisualShaderNodeVectorBase](class_visualshadernodevectorbase.md) | A base type for the nodes that perform vector operations within the visual shader graph. |
| [VisualShaderNodeVectorCompose](class_visualshadernodevectorcompose.md) | Composes a [Vector2](class_vector2.md), [Vector3](class_vector3.md) or 4D vector (represented as a [Quaternion](class_quaternion.md)) from scalars within the visual shader graph. |
| [VisualShaderNodeVectorDecompose](class_visualshadernodevectordecompose.md) | Decomposes a [Vector2](class_vector2.md), [Vector3](class_vector3.md) or 4D vector (represented as a [Quaternion](class_quaternion.md)) into scalars within the visual shader graph. |
| [VisualShaderNodeVectorDistance](class_visualshadernodevectordistance.md) | Returns the distance between two points. To be used within the visual shader graph. |
| [VisualShaderNodeVectorFunc](class_visualshadernodevectorfunc.md) | A vector function to be used within the visual shader graph. |
| [VisualShaderNodeVectorLen](class_visualshadernodevectorlen.md) | Returns the length of a [Vector3](class_vector3.md) within the visual shader graph. |
| [VisualShaderNodeVectorOp](class_visualshadernodevectorop.md) | A vector operator to be used within the visual shader graph. |
| [VisualShaderNodeVectorRefract](class_visualshadernodevectorrefract.md) | Returns the vector that points in the direction of refraction. For use within the visual shader graph. |
| [VisualShaderNodeWorldPositionFromDepth](class_visualshadernodeworldpositionfromdepth.md) | A visual shader node that calculates the position of the pixel in world space using the depth texture. |
| [VoxelGI](class_voxelgi.md) | Real-time global illumination (GI) probe. |
| [VoxelGIData](class_voxelgidata.md) | Contains baked voxel global illumination data for use in a [VoxelGI](class_voxelgi.md) node. |
| [VScrollBar](class_vscrollbar.md) | A vertical scrollbar that goes from top (min) to bottom (max). |
| [VSeparator](class_vseparator.md) | A vertical line used for separating other controls. |
| [VSlider](class_vslider.md) | A vertical slider that goes from bottom (min) to top (max). |
| [VSplitContainer](class_vsplitcontainer.md) | A container that splits two child controls vertically and provides a grabber for adjusting the split ratio. |
| [WeakRef](class_weakref.md) | Holds an [Object](class_object.md). If the object is [RefCounted](class_refcounted.md), it doesn't update the reference count. |
| [WebRTCDataChannel](class_webrtcdatachannel.md) |  |
| [WebRTCDataChannelExtension](class_webrtcdatachannelextension.md) |  |
| [WebRTCMultiplayerPeer](class_webrtcmultiplayerpeer.md) | A simple interface to create a peer-to-peer mesh network composed of [WebRTCPeerConnection](class_webrtcpeerconnection.md) that is compatible with the [MultiplayerAPI](class_multiplayerapi.md). |
| [WebRTCPeerConnection](class_webrtcpeerconnection.md) | Interface to a WebRTC peer connection. |
| [WebRTCPeerConnectionExtension](class_webrtcpeerconnectionextension.md) |  |
| [WebSocketMultiplayerPeer](class_websocketmultiplayerpeer.md) | Base class for WebSocket server and client. |
| [WebSocketPeer](class_websocketpeer.md) | A WebSocket connection. |
| [WebXRInterface](class_webxrinterface.md) | XR interface using WebXR. |
| [Window](class_window.md) | Base class for all windows, dialogs, and popups. |
| [WorkerThreadPool](class_workerthreadpool.md) | A singleton that allocates some [Thread](class_thread.md)s on startup, used to offload tasks to these threads. |
| [World2D](class_world2d.md) | A resource that holds all components of a 2D world, such as a canvas and a physics space. |
| [World3D](class_world3d.md) | A resource that holds all components of a 3D world, such as a visual scenario and a physics space. |
| [WorldBoundaryShape2D](class_worldboundaryshape2d.md) | A 2D world boundary (half-plane) shape used for physics collision. |
| [WorldBoundaryShape3D](class_worldboundaryshape3d.md) | A 3D world boundary (half-space) shape used for physics collision. |
| [WorldEnvironment](class_worldenvironment.md) | Default environment properties for the entire scene (post-processing effects, lighting and background settings). |
| [X509Certificate](class_x509certificate.md) | An X509 certificate (e.g. for TLS). |
| [XMLParser](class_xmlparser.md) | Provides a low-level interface for creating parsers for XML files. |
| [XRAnchor3D](class_xranchor3d.md) | An anchor point in AR space. |
| [XRBodyModifier3D](class_xrbodymodifier3d.md) | A node for driving body meshes from [XRBodyTracker](class_xrbodytracker.md) data. |
| [XRBodyTracker](class_xrbodytracker.md) | A tracked body in XR. |
| [XRCamera3D](class_xrcamera3d.md) | A camera node which automatically positions itself based on XR tracking data. |
| [XRController3D](class_xrcontroller3d.md) | A 3D node representing a spatially-tracked controller. |
| [XRControllerTracker](class_xrcontrollertracker.md) | A tracked controller. |
| [XRFaceModifier3D](class_xrfacemodifier3d.md) | A node for driving standard face meshes from [XRFaceTracker](class_xrfacetracker.md) weights. |
| [XRFaceTracker](class_xrfacetracker.md) | A tracked face. |
| [XRHandModifier3D](class_xrhandmodifier3d.md) | A node for driving hand meshes from [XRHandTracker](class_xrhandtracker.md) data. |
| [XRHandTracker](class_xrhandtracker.md) | A tracked hand in XR. |
| [XRInterface](class_xrinterface.md) | Base class for an XR interface implementation. |
| [XRInterfaceExtension](class_xrinterfaceextension.md) | Base class for XR interface extensions (plugins). |
| [XRNode3D](class_xrnode3d.md) | A 3D node that has its position automatically updated by the [XRServer](class_xrserver.md). |
| [XROrigin3D](class_xrorigin3d.md) | The origin point in AR/VR. |
| [XRPose](class_xrpose.md) | This object contains all data related to a pose on a tracked object. |
| [XRPositionalTracker](class_xrpositionaltracker.md) | A tracked object. |
| [XRServer](class_xrserver.md) | Server for AR and VR features. |
| [XRTracker](class_xrtracker.md) | A tracked object. |
| [XRVRS](class_xrvrs.md) | Helper class for XR interfaces that generates VRS images. |
| [ZIPPacker](class_zippacker.md) | Allows the creation of ZIP files. |
| [ZIPReader](class_zipreader.md) | Allows reading the content of a ZIP file. |
