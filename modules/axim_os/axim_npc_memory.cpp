#include "axim_npc_memory.h"
#include "bolu_axim_gate.h"

#include "core/object/class_db.h"

AximNPCMemory::~AximNPCMemory() {
	close();
}

bool AximNPCMemory::open(const String &p_storage_path) {
	close();
	CharString utf8 = p_storage_path.utf8();
	store_handle = axim_mem_open(utf8.get_data());
	return store_handle != 0;
}

int AximNPCMemory::store(const String &p_npc_id, const String &p_text, const PackedFloat32Array &p_embedding) {
	ERR_FAIL_COND_V(store_handle == 0 || p_embedding.is_empty(), -1);
	CharString npc = p_npc_id.utf8();
	CharString txt = p_text.utf8();
	return axim_mem_store(store_handle, npc.get_data(), txt.get_data(), p_embedding.ptr(), (size_t)p_embedding.size());
}

String AximNPCMemory::search_json(const String &p_npc_id, const PackedFloat32Array &p_query_embedding, int p_top_k) {
	ERR_FAIL_COND_V(store_handle == 0 || p_query_embedding.is_empty(), String("[]"));
	CharString npc = p_npc_id.utf8();
	char buf[65536] = { 0 };
	int rc = axim_mem_search(
			store_handle,
			npc.get_data(),
			p_query_embedding.ptr(),
			(size_t)p_query_embedding.size(),
			(uint32_t)(p_top_k > 0 ? p_top_k : 1),
			buf,
			sizeof(buf));
	if (rc != 0) {
		return String("[]");
	}
	return String::utf8(buf);
}

void AximNPCMemory::close() {
	if (store_handle != 0) {
		axim_mem_close(store_handle);
		store_handle = 0;
	}
}

void AximNPCMemory::_bind_methods() {
	ClassDB::bind_method(D_METHOD("open", "storage_path"), &AximNPCMemory::open);
	ClassDB::bind_method(D_METHOD("store", "npc_id", "text", "embedding"), &AximNPCMemory::store);
	ClassDB::bind_method(D_METHOD("search_json", "npc_id", "query_embedding", "top_k"), &AximNPCMemory::search_json, DEFVAL(5));
	ClassDB::bind_method(D_METHOD("close"), &AximNPCMemory::close);
}
