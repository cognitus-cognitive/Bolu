#include "axim_runtime.h"
#include "bolu_axim_gate.h"

#include "core/object/class_db.h"
#include "core/os/os.h"

#if defined(_WIN32)
#include <windows.h>
#define AXIM_DLOPEN(p) ((void *)LoadLibraryA(p))
#define AXIM_DLSYM(h, s) ((void *)GetProcAddress((HMODULE)(h), (s)))
#define AXIM_DLCLOSE(h) FreeLibrary((HMODULE)(h))
#else
#include <dlfcn.h>
#define AXIM_DLOPEN(p) dlopen((p), RTLD_NOW | RTLD_LOCAL)
#define AXIM_DLSYM(h, s) dlsym((h), (s))
#define AXIM_DLCLOSE(h) dlclose(h)
#endif

AximRuntime *AximRuntime::singleton = nullptr;

AximRuntime::AximRuntime() {
	singleton = this;
	if (axim_gate_is_verified()) {
		status_banner = "AXIM-OS Verified (CUDA-Free Compute + Graphics)";
		_load_verified_libraries();
	} else {
		status_banner = "UNVERIFIED (AXIM-OS gate not passed)";
	}
}

AximRuntime::~AximRuntime() {
	if (gfx_initialized && p_gfx_shutdown) {
		p_gfx_shutdown();
	}
	if (gpu_initialized && p_gpu_shutdown) {
		p_gpu_shutdown();
	}
	if (gfx_dl) {
		AXIM_DLCLOSE(gfx_dl);
		gfx_dl = nullptr;
	}
	if (gpu_dl) {
		AXIM_DLCLOSE(gpu_dl);
		gpu_dl = nullptr;
	}
	if (singleton == this) {
		singleton = nullptr;
	}
}

void AximRuntime::_load_verified_libraries() {
	char path_buf[1024] = { 0 };

	if (axim_gate_get_gfx_lib_path(path_buf, sizeof(path_buf)) == 0 && path_buf[0] != '\0') {
		gfx_dl = AXIM_DLOPEN(path_buf);
		if (gfx_dl) {
			p_gfx_backend_name = (fn_cstr_void)AXIM_DLSYM(gfx_dl, "axim_gfx_backend_name");
			p_gfx_device_name = (fn_cstr_void)AXIM_DLSYM(gfx_dl, "axim_gfx_device_name");
			p_gfx_init = (fn_gfx_init)AXIM_DLSYM(gfx_dl, "axim_gfx_init");
			p_gfx_render_frame = (fn_gfx_render_frame)AXIM_DLSYM(gfx_dl, "axim_gfx_render_frame");
			p_gfx_shutdown = (fn_void_void)AXIM_DLSYM(gfx_dl, "axim_gfx_shutdown");
			p_shared_alloc = (fn_shared_alloc)AXIM_DLSYM(gfx_dl, "axim_gfx_shared_alloc");
			p_shared_upload = (fn_shared_upload)AXIM_DLSYM(gfx_dl, "axim_gfx_shared_upload");
			p_shared_download = (fn_shared_download)AXIM_DLSYM(gfx_dl, "axim_gfx_shared_download");
			p_compute_into = (fn_compute_into)AXIM_DLSYM(gfx_dl, "axim_gfx_compute_into");
			p_shared_free = (fn_shared_free)AXIM_DLSYM(gfx_dl, "axim_gfx_shared_free");
		}
	}

	path_buf[0] = '\0';
	if (axim_gate_get_gpu_lib_path(path_buf, sizeof(path_buf)) == 0 && path_buf[0] != '\0') {
		gpu_dl = AXIM_DLOPEN(path_buf);
		if (gpu_dl) {
			p_gpu_backend_name = (fn_cstr_void)AXIM_DLSYM(gpu_dl, "axim_gpu_backend_name");
			p_gpu_init = (fn_int_void)AXIM_DLSYM(gpu_dl, "axim_gpu_init");
			p_gpu_shutdown = (fn_void_void)AXIM_DLSYM(gpu_dl, "axim_gpu_shutdown");
			p_gpu_add = (fn_gpu_vec2)AXIM_DLSYM(gpu_dl, "axim_gpu_add");
			p_gpu_mul = (fn_gpu_vec2)AXIM_DLSYM(gpu_dl, "axim_gpu_mul");
			if (p_gpu_init && p_gpu_init() == 0) {
				gpu_initialized = true;
			}
		}
	}
}

bool AximRuntime::is_verified() const {
	return axim_gate_is_verified() == 1;
}

String AximRuntime::get_status_banner() const {
	return status_banner;
}

String AximRuntime::get_gfx_backend_name() const {
	ERR_FAIL_COND_V(!is_verified(), String("UNVERIFIED"));
	if (p_gfx_backend_name) {
		const char *s = p_gfx_backend_name();
		if (s) {
			return String::utf8(s);
		}
	}
	return String("none");
}

String AximRuntime::get_gfx_device_name() const {
	ERR_FAIL_COND_V(!is_verified(), String("UNVERIFIED"));
	if (p_gfx_device_name) {
		const char *s = p_gfx_device_name();
		if (s) {
			return String::utf8(s);
		}
	}
	return String("unknown");
}

String AximRuntime::get_gpu_backend_name() const {
	ERR_FAIL_COND_V(!is_verified(), String("UNVERIFIED"));
	if (p_gpu_backend_name) {
		const char *s = p_gpu_backend_name();
		if (s) {
			return String::utf8(s);
		}
	}
	return String("none");
}

bool AximRuntime::init_gfx(int p_width, int p_height) {
	ERR_FAIL_COND_V(!is_verified() || !p_gfx_init || p_width <= 0 || p_height <= 0, false);
	if (gfx_initialized && p_gfx_shutdown) {
		p_gfx_shutdown();
		gfx_initialized = false;
	}
	if (p_gfx_init(p_width, p_height) == 0) {
		gfx_initialized = true;
		gfx_width = p_width;
		gfx_height = p_height;
		return true;
	}
	return false;
}

PackedByteArray AximRuntime::render_frame_rgba8(const PackedFloat32Array &p_vertices, float p_r, float p_g, float p_b, float p_a) {
	PackedByteArray pixels;
	ERR_FAIL_COND_V(!is_verified() || !gfx_initialized || !p_gfx_render_frame, pixels);
	ERR_FAIL_COND_V(p_vertices.size() < 15 || (p_vertices.size() % 5) != 0, pixels);
	int vertex_count = p_vertices.size() / 5;
	pixels.resize((int64_t)gfx_width * (int64_t)gfx_height * 4);
	if (p_gfx_render_frame(p_vertices.ptr(), vertex_count, p_r, p_g, p_b, p_a, pixels.ptrw()) != 0) {
		pixels.clear();
	}
	return pixels;
}

int64_t AximRuntime::shared_alloc(int64_t p_bytes) {
	ERR_FAIL_COND_V(!is_verified() || !p_shared_alloc || p_bytes <= 0, 0);
	return (int64_t)p_shared_alloc((size_t)p_bytes);
}

int AximRuntime::shared_upload(int64_t p_handle, const PackedByteArray &p_data) {
	ERR_FAIL_COND_V(!is_verified() || !p_shared_upload || p_handle == 0, -1);
	return p_shared_upload((uint64_t)p_handle, p_data.ptr(), (size_t)p_data.size());
}

PackedByteArray AximRuntime::shared_download(int64_t p_handle, int64_t p_bytes) {
	PackedByteArray out;
	ERR_FAIL_COND_V(!is_verified() || !p_shared_download || p_handle == 0 || p_bytes <= 0, out);
	out.resize(p_bytes);
	if (p_shared_download((uint64_t)p_handle, out.ptrw(), (size_t)p_bytes) != 0) {
		out.clear();
	}
	return out;
}

int AximRuntime::compute_into(int64_t p_handle, const String &p_shader_path, int p_groups) {
	ERR_FAIL_COND_V(!is_verified() || !p_compute_into || p_handle == 0 || p_groups <= 0, -1);
	CharString utf8 = p_shader_path.utf8();
	return p_compute_into((uint64_t)p_handle, utf8.get_data(), (uint32_t)p_groups);
}

void AximRuntime::shared_free(int64_t p_handle) {
	ERR_FAIL_COND(!is_verified() || !p_shared_free || p_handle == 0);
	p_shared_free((uint64_t)p_handle);
}

PackedFloat32Array AximRuntime::gpu_add(const PackedFloat32Array &p_a, const PackedFloat32Array &p_b) {
	PackedFloat32Array out;
	ERR_FAIL_COND_V(!is_verified() || !p_gpu_add, out);
	ERR_FAIL_COND_V(p_a.size() != p_b.size() || p_a.is_empty(), out);
	out.resize(p_a.size());
	if (p_gpu_add(p_a.ptr(), p_b.ptr(), out.ptrw(), (size_t)p_a.size()) != 0) {
		out.clear();
	}
	return out;
}

PackedFloat32Array AximRuntime::gpu_mul(const PackedFloat32Array &p_a, const PackedFloat32Array &p_b) {
	PackedFloat32Array out;
	ERR_FAIL_COND_V(!is_verified() || !p_gpu_mul, out);
	ERR_FAIL_COND_V(p_a.size() != p_b.size() || p_a.is_empty(), out);
	out.resize(p_a.size());
	if (p_gpu_mul(p_a.ptr(), p_b.ptr(), out.ptrw(), (size_t)p_a.size()) != 0) {
		out.clear();
	}
	return out;
}

void AximRuntime::_bind_methods() {
	ClassDB::bind_method(D_METHOD("is_verified"), &AximRuntime::is_verified);
	ClassDB::bind_method(D_METHOD("get_status_banner"), &AximRuntime::get_status_banner);
	ClassDB::bind_method(D_METHOD("get_gfx_backend_name"), &AximRuntime::get_gfx_backend_name);
	ClassDB::bind_method(D_METHOD("get_gfx_device_name"), &AximRuntime::get_gfx_device_name);
	ClassDB::bind_method(D_METHOD("get_gpu_backend_name"), &AximRuntime::get_gpu_backend_name);

	ClassDB::bind_method(D_METHOD("init_gfx", "width", "height"), &AximRuntime::init_gfx);
	ClassDB::bind_method(D_METHOD("render_frame_rgba8", "vertices", "r", "g", "b", "a"), &AximRuntime::render_frame_rgba8);

	ClassDB::bind_method(D_METHOD("shared_alloc", "bytes"), &AximRuntime::shared_alloc);
	ClassDB::bind_method(D_METHOD("shared_upload", "handle", "data"), &AximRuntime::shared_upload);
	ClassDB::bind_method(D_METHOD("shared_download", "handle", "bytes"), &AximRuntime::shared_download);
	ClassDB::bind_method(D_METHOD("compute_into", "handle", "shader_path", "groups"), &AximRuntime::compute_into);
	ClassDB::bind_method(D_METHOD("shared_free", "handle"), &AximRuntime::shared_free);

	ClassDB::bind_method(D_METHOD("gpu_add", "a", "b"), &AximRuntime::gpu_add);
	ClassDB::bind_method(D_METHOD("gpu_mul", "a", "b"), &AximRuntime::gpu_mul);
}
