# CryptoKey

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**A cryptographic key (RSA or elliptic-curve).**

## Description

The CryptoKey class represents a cryptographic key. Keys can be loaded and saved like any other [Resource](class_resource.md).
		They can be used to generate a self-signed [X509Certificate](class_x509certificate.md) via `Crypto.generate_self_signed_certificate` and as private key in `StreamPeerTLS.accept_stream` along with the appropriate certificate.

## Methods

| Return | Signature |
| :--- | :--- |
| [bool](class_bool.md) | `is_public_only() const` |
| [int](class_int.md) | `load(path: String, public_only: bool = false)` |
| [int](class_int.md) | `load_from_string(string_key: String, public_only: bool = false)` |
| [int](class_int.md) | `save(path: String, public_only: bool = false)` |
| [String](class_string.md) | `save_to_string(public_only: bool = false)` |

## Method Descriptions

### `is_public_only() const`

Returns `true` if this CryptoKey only has the public part, and not the private one.

### `load(path: String, public_only: bool = false)`

Loads a key from `path`. If `public_only` is `true`, only the public key will be loaded.
				**Note:** `path` should be a "*.pub" file if `public_only` is `true`, a "*.key" file otherwise.

### `load_from_string(string_key: String, public_only: bool = false)`

Loads a key from the given `string_key`. If `public_only` is `true`, only the public key will be loaded.

### `save(path: String, public_only: bool = false)`

Saves a key to the given `path`. If `public_only` is `true`, only the public key will be saved.
				**Note:** `path` should be a "*.pub" file if `public_only` is `true`, a "*.key" file otherwise.

### `save_to_string(public_only: bool = false)`

Returns a string containing the key in PEM format. If `public_only` is `true`, only the public key will be included.
