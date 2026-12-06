# CameraServer

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Object](class_object.md)

**Server keeping track of different cameras accessible in Bolu.**

## Description

The [CameraServer](class_cameraserver.md) keeps track of different cameras accessible in Bolu. These are external cameras such as webcams or the cameras on your phone.
		It is notably used to provide AR modules with a video feed from the camera.
		**Note:** This class is currently only implemented on Linux, Android, macOS, and iOS. On other platforms no [CameraFeed](class_camerafeed.md)s will be available. To get a [CameraFeed](class_camerafeed.md) on iOS, enable `EditorExportPlatformIOS.modules/camera`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `monitoring_feeds` | `false` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_feed(feed: CameraFeed)` |
| `CameraFeed[]` | `feeds()` |
| [CameraFeed](class_camerafeed.md) | `get_feed(index: int)` |
| [int](class_int.md) | `get_feed_count()` |
| `void` | `remove_feed(feed: CameraFeed)` |

## Signals

- **`camera_feed_added(id: int)`** — Emitted when a [CameraFeed](class_camerafeed.md) is added (e.g. a webcam is plugged in).
- **`camera_feed_removed(id: int)`** — Emitted when a [CameraFeed](class_camerafeed.md) is removed (e.g. a webcam is unplugged).
- **`camera_feeds_updated()`** — Emitted when camera feeds are updated.

## Enumerations & Constants

- [FeedImage] `FEED_RGBA_IMAGE = 0` — The RGBA camera image.
- [FeedImage] `FEED_YCBCR_IMAGE = 0` — The `YCbCr`(https://en.wikipedia.org/wiki/YCbCr) camera image.
- [FeedImage] `FEED_Y_IMAGE = 0` — The Y component camera image.
- [FeedImage] `FEED_CBCR_IMAGE = 1` — The CbCr component camera image.

## Property Descriptions

### `monitoring_feeds` (`bool`)

If `true`, the server is actively monitoring available camera feeds.
			This has a performance cost, so only set it to `true` when you're actively accessing the camera.
			**Note:** After setting it to `true`, you can receive updated camera feeds through the `camera_feeds_updated` signal.
			

```gdscript
func _ready():
				CameraServer.camera_feeds_updated.connect(_on_camera_feeds_updated)
				CameraServer.monitoring_feeds = true

			func _on_camera_feeds_updated():
				var feeds = CameraServer.feeds()
```

			
```csharp
public override void _Ready()
			{
				CameraServer.CameraFeedsUpdated += OnCameraFeedsUpdated;
				CameraServer.MonitoringFeeds = true;
			}

			void OnCameraFeedsUpdated()
			{
				var feeds = CameraServer.Feeds();
			}
```

## Method Descriptions

### `add_feed(feed: CameraFeed)`

Adds the camera `feed` to the camera server.

### `feeds()`

Returns an array of [CameraFeed](class_camerafeed.md)s.

### `get_feed(index: int)`

Returns the [CameraFeed](class_camerafeed.md) corresponding to the camera with the given `index`.

### `get_feed_count()`

Returns the number of [CameraFeed](class_camerafeed.md)s registered.

### `remove_feed(feed: CameraFeed)`

Removes the specified camera `feed`.
