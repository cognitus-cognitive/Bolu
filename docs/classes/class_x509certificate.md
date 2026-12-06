# X509Certificate

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**An X509 certificate (e.g. for TLS).**

## Description

The X509Certificate class represents an X509 certificate. Certificates can be loaded and saved like any other [Resource](class_resource.md).
		They can be used as the server certificate in `StreamPeerTLS.accept_stream` (along with the proper [CryptoKey](class_cryptokey.md)), and to specify the only certificate that should be accepted when connecting to a TLS server via `StreamPeerTLS.connect_to_stream`.

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `load(path: String)` |
| [int](class_int.md) | `load_from_string(string: String)` |
| [int](class_int.md) | `save(path: String)` |
| [String](class_string.md) | `save_to_string()` |

## Method Descriptions

### `load(path: String)`

Loads a certificate from `path` ("*.crt" file).

### `load_from_string(string: String)`

Loads a certificate from the given `string`.

### `save(path: String)`

Saves a certificate to the given `path` (should be a "*.crt" file).

### `save_to_string()`

Returns a string representation of the certificate, or an empty string if the certificate is invalid.
