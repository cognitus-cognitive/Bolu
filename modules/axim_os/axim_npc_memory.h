#ifndef AXIM_NPC_MEMORY_H
#define AXIM_NPC_MEMORY_H

#include "core/object/ref_counted.h"

class AximNPCMemory : public RefCounted {
	GDCLASS(AximNPCMemory, RefCounted);

	uint64_t store_handle = 0;

protected:
	static void _bind_methods();

public:
	bool open(const String &p_storage_path);
	int store(const String &p_npc_id, const String &p_text, const PackedFloat32Array &p_embedding);
	String search_json(const String &p_npc_id, const PackedFloat32Array &p_query_embedding, int p_top_k = 5);
	void close();

	AximNPCMemory() = default;
	~AximNPCMemory();
};

#endif // AXIM_NPC_MEMORY_H
