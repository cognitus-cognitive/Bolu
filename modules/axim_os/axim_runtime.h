#ifndef AXIM_RUNTIME_H
#define AXIM_RUNTIME_H

#include "core/object/object.h"
#include "core/variant/variant.h"

class AximRuntime : public Object {
	GDCLASS(AximRuntime, Object);

	static AximRuntime *singleton;

	void *gfx_dl = nullptr;
	void *gpu_dl = nullptr;
	bool gfx_initialized = false;
	bool gpu_initialized = false;
	String status_banner;

	// Function pointers resolved from verified AXIM-OS native libraries
	typedef const char *(*fn_cstr_void)(void);
	typedef int (*fn_int_void)(void);
	typedef void (*fn_void_void)(void);
	typedef int (*fn_gfx_init)(int, int);
	typedef int (*fn_gfx_render_frame)(const float *, int, float, float, float, float, uint8_t *);
	typedef uint64_t (*fn_shared_alloc)(size_t);
	typedef int (*fn_shared_upload)(uint64_t, const void *, size_t);
	typedef int (*fn_shared_download)(uint64_t, void *, size_t);
	typedef int (*fn_compute_into)(uint64_t, const char *, uint32_t);
	typedef void (*fn_shared_free)(uint64_t);
	typedef int (*fn_gpu_vec2)(const float *, const float *, float *, size_t);

	fn_cstr_void p_gfx_backend_name = nullptr;
	fn_cstr_void p_gfx_device_name = nullptr;
	fn_gfx_init p_gfx_init = nullptr;
	fn_gfx_render_frame p_gfx_render_frame = nullptr;
	fn_void_void p_gfx_shutdown = nullptr;
	int gfx_width = 0;
	int gfx_height = 0;
	fn_shared_alloc p_shared_alloc = nullptr;
	fn_shared_upload p_shared_upload = nullptr;
	fn_shared_download p_shared_download = nullptr;
	fn_compute_into p_compute_into = nullptr;
	fn_shared_free p_shared_free = nullptr;

	fn_cstr_void p_gpu_backend_name = nullptr;
	fn_int_void p_gpu_init = nullptr;
	fn_void_void p_gpu_shutdown = nullptr;
	fn_gpu_vec2 p_gpu_add = nullptr;
	fn_gpu_vec2 p_gpu_mul = nullptr;

	void _load_verified_libraries();

protected:
	static void _bind_methods();

public:
	static AximRuntime *get_singleton() { return singleton; }

	bool is_verified() const;
	String get_status_banner() const;
	String get_gfx_backend_name() const;
	String get_gfx_device_name() const;
	String get_gpu_backend_name() const;

	// Offscreen AXIM-OS Vulkan/Metal render target (axim_gfx.h)
	bool init_gfx(int p_width, int p_height);
	PackedByteArray render_frame_rgba8(const PackedFloat32Array &p_vertices, float p_r, float p_g, float p_b, float p_a);

	// Zero-copy shared GPU compute-to-render buffer APIs (axim_gfx.h)
	int64_t shared_alloc(int64_t p_bytes);
	int shared_upload(int64_t p_handle, const PackedByteArray &p_data);
	PackedByteArray shared_download(int64_t p_handle, int64_t p_bytes);
	int compute_into(int64_t p_handle, const String &p_shader_path, int p_groups);
	void shared_free(int64_t p_handle);

	// AXIM-OS CUDA-free GPU compute vector ops (axim_gpu.h)
	PackedFloat32Array gpu_add(const PackedFloat32Array &p_a, const PackedFloat32Array &p_b);
	PackedFloat32Array gpu_mul(const PackedFloat32Array &p_a, const PackedFloat32Array &p_b);

	AximRuntime();
	~AximRuntime();
};

#endif // AXIM_RUNTIME_H
