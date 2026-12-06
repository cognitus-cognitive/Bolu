# EditorExportPlatformWindows

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [EditorExportPlatformPC](class_editorexportplatformpc.md)

**Exporter for Windows.**

## Description

The Windows exporter customizes how a Windows build is handled. In the editor's "Export" window, it is created when adding a new "Windows" preset.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [String](class_string.md) | `application/company_name` | `—` |
| [String](class_string.md) | `application/console_wrapper_icon` | `—` |
| [String](class_string.md) | `application/copyright` | `—` |
| [bool](class_bool.md) | `application/d3d12_agility_sdk_multiarch` | `—` |
| [int](class_int.md) | `application/export_angle` | `—` |
| [int](class_int.md) | `application/export_d3d12` | `—` |
| [String](class_string.md) | `application/file_description` | `—` |
| [String](class_string.md) | `application/file_version` | `—` |
| [String](class_string.md) | `application/icon` | `—` |
| [int](class_int.md) | `application/icon_interpolation` | `—` |
| [bool](class_bool.md) | `application/modify_resources` | `—` |
| [String](class_string.md) | `application/product_name` | `—` |
| [String](class_string.md) | `application/product_version` | `—` |
| [String](class_string.md) | `application/trademarks` | `—` |
| [String](class_string.md) | `binary_format/architecture` | `—` |
| [bool](class_bool.md) | `binary_format/embed_pck` | `—` |
| [PackedStringArray](class_packedstringarray.md) | `codesign/custom_options` | `—` |
| [String](class_string.md) | `codesign/description` | `—` |
| [int](class_int.md) | `codesign/digest_algorithm` | `—` |
| [bool](class_bool.md) | `codesign/enable` | `—` |
| [String](class_string.md) | `codesign/identity` | `—` |
| [int](class_int.md) | `codesign/identity_type` | `—` |
| [String](class_string.md) | `codesign/password` | `—` |
| [bool](class_bool.md) | `codesign/timestamp` | `—` |
| [String](class_string.md) | `codesign/timestamp_server_url` | `—` |
| [String](class_string.md) | `custom_template/debug` | `—` |
| [String](class_string.md) | `custom_template/release` | `—` |
| [int](class_int.md) | `debug/export_console_wrapper` | `—` |
| [bool](class_bool.md) | `shader_baker/enabled` | `—` |
| [String](class_string.md) | `ssh_remote_deploy/cleanup_script` | `—` |
| [bool](class_bool.md) | `ssh_remote_deploy/enabled` | `—` |
| [String](class_string.md) | `ssh_remote_deploy/extra_args_scp` | `—` |
| [String](class_string.md) | `ssh_remote_deploy/extra_args_ssh` | `—` |
| [String](class_string.md) | `ssh_remote_deploy/host` | `—` |
| [String](class_string.md) | `ssh_remote_deploy/port` | `—` |
| [String](class_string.md) | `ssh_remote_deploy/run_script` | `—` |
| [bool](class_bool.md) | `texture_format/etc2_astc` | `—` |
| [bool](class_bool.md) | `texture_format/s3tc_bptc` | `—` |

## Property Descriptions

### `application/company_name` (`String`)

Company that produced the application. Required. See `StringFileInfo`(https://learn.microsoft.com/en-us/windows/win32/menurc/stringfileinfo-block).

### `application/console_wrapper_icon` (`String`)

Console wrapper icon file. If left empty, it will fallback to `application/icon`, then to `ProjectSettings.application/config/windows_native_icon`, and lastly, `ProjectSettings.application/config/icon`.

### `application/copyright` (`String`)

Copyright notice for the bundle visible to the user. Optional. See `StringFileInfo`(https://learn.microsoft.com/en-us/windows/win32/menurc/stringfileinfo-block).

### `application/d3d12_agility_sdk_multiarch` (`bool`)

If `true`, and `application/export_d3d12` is set, the Agility SDK DLLs will be stored in arch-specific subdirectories.

### `application/export_angle` (`int`)

If set to `1`, ANGLE libraries are exported with the exported application. If set to `0`, ANGLE libraries are exported only if `ProjectSettings.rendering/gl_compatibility/driver` is set to `"opengl3_angle"`.

### `application/export_d3d12` (`int`)

If set to `1`, the Direct3D 12 runtime libraries (Agility SDK, PIX) are exported with the exported application. If set to `0`, Direct3D 12 libraries are exported only if `ProjectSettings.rendering/rendering_device/driver` is set to `"d3d12"`.

### `application/file_description` (`String`)

File description to be presented to users. Required. See `StringFileInfo`(https://learn.microsoft.com/en-us/windows/win32/menurc/stringfileinfo-block).

### `application/file_version` (`String`)

Version number of the file. Falls back to `ProjectSettings.application/config/version` if left empty. See `StringFileInfo`(https://learn.microsoft.com/en-us/windows/win32/menurc/stringfileinfo-block).

### `application/icon` (`String`)

Application icon file. If left empty, it will fallback to `ProjectSettings.application/config/windows_native_icon`, and then to `ProjectSettings.application/config/icon`.

### `application/icon_interpolation` (`int`)

Interpolation method used to resize application icon.

### `application/modify_resources` (`bool`)

If enabled, icon and metadata of the exported executable is set according to the other `application/*` values.

### `application/product_name` (`String`)

Name of the application. Required. See `StringFileInfo`(https://learn.microsoft.com/en-us/windows/win32/menurc/stringfileinfo-block).

### `application/product_version` (`String`)

Application version visible to the user. Falls back to `ProjectSettings.application/config/version` if left empty. See `StringFileInfo`(https://learn.microsoft.com/en-us/windows/win32/menurc/stringfileinfo-block).

### `application/trademarks` (`String`)

Trademarks and registered trademarks that apply to the file. Optional. See `StringFileInfo`(https://learn.microsoft.com/en-us/windows/win32/menurc/stringfileinfo-block).

### `binary_format/architecture` (`String`)

Application executable architecture.
			Supported architectures: `x86_32`, `x86_64`, and `arm64`.

### `binary_format/embed_pck` (`bool`)

If `true`, project resources are embedded into the executable.

### `codesign/custom_options` (`PackedStringArray`)

Array of the additional command line arguments passed to the code signing tool. See [Sign Tool](https://learn.microsoft.com/en-us/dotnet/framework/tools/signtool-exe).

### `codesign/description` (`String`)

Description of the signed content. See [Sign Tool](https://learn.microsoft.com/en-us/dotnet/framework/tools/signtool-exe).

### `codesign/digest_algorithm` (`int`)

Digest algorithm to use for creating signature. See [Sign Tool](https://learn.microsoft.com/en-us/dotnet/framework/tools/signtool-exe).

### `codesign/enable` (`bool`)

If `true`, executable signing is enabled.

### `codesign/identity` (`String`)

PKCS #12 certificate file used to sign executable or certificate SHA-1 hash (if `codesign/identity_type` is set to "Use certificate store"). See [Sign Tool](https://learn.microsoft.com/en-us/dotnet/framework/tools/signtool-exe).
			Can be overridden with the environment variable `GODOT_WINDOWS_CODESIGN_IDENTITY`.

### `codesign/identity_type` (`int`)

Type of identity to use. See [Sign Tool](https://learn.microsoft.com/en-us/dotnet/framework/tools/signtool-exe).
			Can be overridden with the environment variable `GODOT_WINDOWS_CODESIGN_IDENTITY_TYPE`.

### `codesign/password` (`String`)

Password for the certificate file used to sign executable. See [Sign Tool](https://learn.microsoft.com/en-us/dotnet/framework/tools/signtool-exe).
			Can be overridden with the environment variable `GODOT_WINDOWS_CODESIGN_PASSWORD`.

### `codesign/timestamp` (`bool`)

If `true`, time-stamp is added to the signature. See [Sign Tool](https://learn.microsoft.com/en-us/dotnet/framework/tools/signtool-exe).

### `codesign/timestamp_server_url` (`String`)

URL of the time stamp server. If left empty, the default server is used. See [Sign Tool](https://learn.microsoft.com/en-us/dotnet/framework/tools/signtool-exe).

### `custom_template/debug` (`String`)

Path to the custom export template. If left empty, default template is used.

### `custom_template/release` (`String`)

Path to the custom export template. If left empty, default template is used.

### `debug/export_console_wrapper` (`int`)

If `true`, a console wrapper executable is exported alongside the main executable, which allows running the project with enabled console output.

### `shader_baker/enabled` (`bool`)

If `true`, shaders will be compiled and embedded in the application. This option is only supported when using the Forward+ and Mobile renderers.
			**Note:** When exporting as a dedicated server, the shader baker is always disabled since no rendering is performed.

### `ssh_remote_deploy/cleanup_script` (`String`)

Script code to execute on the remote host when app is finished.
			The following variables can be used in the script:
			- `{temp_dir}` - Path of temporary folder on the remote, used to upload app and scripts to.
			- `{archive_name}` - Name of the ZIP containing uploaded application.
			- `{exe_name}` - Name of application executable.
			- `{cmd_args}` - Array of the command line argument for the application.

### `ssh_remote_deploy/enabled` (`bool`)

Enables remote deploy using SSH/SCP.

### `ssh_remote_deploy/extra_args_scp` (`String`)

Array of the additional command line arguments passed to the SCP.

### `ssh_remote_deploy/extra_args_ssh` (`String`)

Array of the additional command line arguments passed to the SSH.

### `ssh_remote_deploy/host` (`String`)

Remote host SSH user name and address, in `user@address` format.

### `ssh_remote_deploy/port` (`String`)

Remote host SSH port number.

### `ssh_remote_deploy/run_script` (`String`)

Script code to execute on the remote host when running the app.
			The following variables can be used in the script:
			- `{temp_dir}` - Path of temporary folder on the remote, used to upload app and scripts to.
			- `{archive_name}` - Name of the ZIP containing uploaded application.
			- `{exe_name}` - Name of application executable.
			- `{cmd_args}` - Array of the command line argument for the application.

### `texture_format/etc2_astc` (`bool`)

If `true`, project textures are exported in the ETC2/ASTC format.

### `texture_format/s3tc_bptc` (`bool`)

If `true`, project textures are exported in the S3TC/BPTC format.
