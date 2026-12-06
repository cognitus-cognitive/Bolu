# UPNPDevice

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Universal Plug and Play (UPnP) device.**

## Description

Universal Plug and Play (UPnP) device. See [UPNP](class_upnp.md) for UPnP discovery and utility functions. Provides low-level access to UPNP control commands. Allows to manage port mappings (port forwarding) and to query network information of the device (like local and external IP address and status). Note that methods on this class are synchronous and block the calling thread.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [String](class_string.md) | `description_url` | `""` |
| [String](class_string.md) | `igd_control_url` | `""` |
| [String](class_string.md) | `igd_our_addr` | `""` |
| [String](class_string.md) | `igd_service_type` | `""` |
| [int](class_int.md) | `igd_status` | `9` |
| [String](class_string.md) | `service_type` | `""` |

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `add_port_mapping(port: int, port_internal: int = 0, desc: String = "", proto: String = "UDP", duration: int = 0) const` |
| [int](class_int.md) | `delete_port_mapping(port: int, proto: String = "UDP") const` |
| [bool](class_bool.md) | `is_valid_gateway() const` |
| [String](class_string.md) | `query_external_address() const` |

## Enumerations & Constants

- [IGDStatus] `IGD_STATUS_OK = 0` — OK.
- [IGDStatus] `IGD_STATUS_HTTP_ERROR = 1` — HTTP error.
- [IGDStatus] `IGD_STATUS_HTTP_EMPTY = 2` — Empty HTTP response.
- [IGDStatus] `IGD_STATUS_NO_URLS = 3` — Returned response contained no URLs.
- [IGDStatus] `IGD_STATUS_NO_IGD = 4` — Not a valid IGD.
- [IGDStatus] `IGD_STATUS_DISCONNECTED = 5` — Disconnected.
- [IGDStatus] `IGD_STATUS_UNKNOWN_DEVICE = 6` — Unknown device.
- [IGDStatus] `IGD_STATUS_INVALID_CONTROL = 7` — Invalid control.
- [IGDStatus] `IGD_STATUS_MALLOC_ERROR = 8` — Memory allocation error.
- [IGDStatus] `IGD_STATUS_UNKNOWN_ERROR = 9` — Unknown error.

## Property Descriptions

### `description_url` (`String`)

URL to the device description.

### `igd_control_url` (`String`)

IDG control URL.

### `igd_our_addr` (`String`)

Address of the local machine in the network connecting it to this [UPNPDevice](class_upnpdevice.md).

### `igd_service_type` (`String`)

IGD service type.

### `igd_status` (`int`)

IGD status.

### `service_type` (`String`)

Service type.

## Method Descriptions

### `add_port_mapping(port: int, port_internal: int = 0, desc: String = "", proto: String = "UDP", duration: int = 0) const`

Adds a port mapping to forward the given external port on this [UPNPDevice](class_upnpdevice.md) for the given protocol to the local machine. See `UPNP.add_port_mapping`.

### `delete_port_mapping(port: int, proto: String = "UDP") const`

Deletes the port mapping identified by the given port and protocol combination on this device. See `UPNP.delete_port_mapping`.

### `is_valid_gateway() const`

Returns `true` if this is a valid IGD (InternetGatewayDevice) which potentially supports port forwarding.

### `query_external_address() const`

Returns the external IP address of this [UPNPDevice](class_upnpdevice.md) or an empty string.
