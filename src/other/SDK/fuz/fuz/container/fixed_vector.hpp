// STATUS: PORTED untested: all 11 insert (PS2 loops forever on random sizes; reviewed by hand against asm)
// bucket: vecmath   PS2 file: other/SDK/fuz/fuz/container/fixed_vector.hpp
// Bodies: python3 -I tools/agent.py body other/SDK/fuz/fuz/container/fixed_vector.hpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// Inlined fixed_vector::insert: shift [at, end) up by one, then store val at `at` (at != end), or just append (at == end).
template <class V, class T> static T *fv_insert(V *vec, T *at, T &val) {
	T *end = &vec->m_array[(uint32_t)vec->m_size];
	if (at == end) {
		*at = val;
		vec->m_size = vec->m_size + 1;
	} else {
		*end = end[-1];
		vec->m_size = vec->m_size + 1;
		for (T *p = end - 1; p != at; --p) *p = p[-1];
		*at = val;
	}
	return at;
}

// 0x38ee90 fuz::fixed_vector<VVPointerAndDistanceSquaredStruct, 33, ri::fuz_container_failure_policy>::insert
struct VVPointerAndDistanceSquaredStruct *fuz__fixed_vector_VVPointerAndDistanceSquaredStruct__33__ri__fuz_container_failure_policy_::insert(struct VVPointerAndDistanceSquaredStruct *at, struct VVPointerAndDistanceSquaredStruct &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct VVPointerAndDistanceSquaredStruct &val;
	// struct VVPointerAndDistanceSquaredStruct &from;
	// struct VVPointerAndDistanceSquaredStruct *at_ptr;
	// size_t num_to_move;
	// struct VVPointerAndDistanceSquaredStruct *from;
	// size_t size;
	// struct VVPointerAndDistanceSquaredStruct *to_iterator;
	// struct VVPointerAndDistanceSquaredStruct *from_iterator;
	return fv_insert(this, at, val);
}

// 0x3b62d0 fuz::fixed_vector<static_inst::DrawOrder, 11, ri::fuz_container_failure_policy>::insert
struct DrawOrder *fuz__fixed_vector_static_inst__DrawOrder__11__ri__fuz_container_failure_policy_::insert(struct DrawOrder *at, struct DrawOrder &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct DrawOrder &val;
	// struct DrawOrder &from;
	// struct DrawOrder *at_ptr;
	// size_t num_to_move;
	// struct DrawOrder *from;
	// size_t size;
	// struct DrawOrder *to_iterator;
	// struct DrawOrder *from_iterator;
	return fv_insert(this, at, val);
}

// 0x3bb2c8 fuz::fixed_vector<lighting_env::LightSource, 20, ri::fuz_container_failure_policy>::insert
struct LightSource *fuz__fixed_vector_lighting_env__LightSource__20__ri__fuz_container_failure_policy_::insert(struct LightSource *at, struct LightSource &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct LightSource &val;
	// struct LightSource &from;
	// size_t num_to_move;
	// size_t size;
	// struct LightSource *to_iterator;
	// struct LightSource *from_iterator;
	return fv_insert(this, at, val);
}

// 0x3bb3c8 fuz::fixed_vector<lighting_env::LightVolume, 5, ri::fuz_container_failure_policy>::insert
struct LightVolume *fuz__fixed_vector_lighting_env__LightVolume__5__ri__fuz_container_failure_policy_::insert(struct LightVolume *at, struct LightVolume &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct LightVolume &val;
	// struct LightVolume &from;
	// size_t num_to_move;
	// size_t size;
	// struct LightVolume *to_iterator;
	// struct LightVolume *from_iterator;
	return fv_insert(this, at, val);
}

// 0x3c1cd0 fuz::fixed_vector<SpoolableEntity *, 256, ri::fuz_container_failure_policy>::insert
struct SpoolableEntity **fuz__fixed_vector_SpoolableEntity____256__ri__fuz_container_failure_policy_::insert(struct SpoolableEntity **at, struct SpoolableEntity *&val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SpoolableEntity *&val;
	// struct SpoolableEntity *&from;
	// size_t num_to_move;
	// size_t size;
	// struct SpoolableEntity **to_iterator;
	// struct SpoolableEntity **from_iterator;
	return fv_insert(this, at, val);
}

// 0x3c1d78 fuz::fixed_vector<SpoolableEntity *, 20, ri::fuz_container_failure_policy>::insert
struct SpoolableEntity **fuz__fixed_vector_SpoolableEntity____20__ri__fuz_container_failure_policy_::insert(struct SpoolableEntity **at, struct SpoolableEntity *&val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SpoolableEntity *&val;
	// struct SpoolableEntity *&from;
	// size_t num_to_move;
	// size_t size;
	// struct SpoolableEntity **to_iterator;
	// struct SpoolableEntity **from_iterator;
	return fv_insert(this, at, val);
}

// 0x3c2040 fuz::fixed_vector<SpoolableEntity *, 352, ri::fuz_container_failure_policy>::insert
struct SpoolableEntity **fuz__fixed_vector_SpoolableEntity____352__ri__fuz_container_failure_policy_::insert(struct SpoolableEntity **at, struct SpoolableEntity *&val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SpoolableEntity *&val;
	// struct SpoolableEntity *&from;
	// size_t num_to_move;
	// size_t size;
	// struct SpoolableEntity **to_iterator;
	// struct SpoolableEntity **from_iterator;
	return fv_insert(this, at, val);
}

// 0x3c2540 fuz::fixed_vector<SpoolableEntity *, 96, ri::fuz_container_failure_policy>::insert
struct SpoolableEntity **fuz__fixed_vector_SpoolableEntity____96__ri__fuz_container_failure_policy_::insert(struct SpoolableEntity **at, struct SpoolableEntity *&val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SpoolableEntity *&val;
	// struct SpoolableEntity *&from;
	// size_t num_to_move;
	// size_t size;
	// struct SpoolableEntity **to_iterator;
	// struct SpoolableEntity **from_iterator;
	return fv_insert(this, at, val);
}

// 0x3c57b8 fuz::fixed_vector<hamster::cage_detail::cage_object_registration_refcount, 128, ri::fuz_container_failure_policy>::insert
struct cage_object_registration_refcount *fuz__fixed_vector_hamster__cage_detail__cage_object_registration_refcount__128__ri__fuz_container_failure_policy_::insert(struct cage_object_registration_refcount *at, struct cage_object_registration_refcount &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct cage_object_registration_refcount &val;
	// struct cage_object_registration_refcount &from;
	// struct cage_object_registration_refcount *at_ptr;
	// size_t num_to_move;
	// struct cage_object_registration_refcount *from;
	// size_t size;
	// struct cage_object_registration_refcount *to_iterator;
	// struct cage_object_registration_refcount *from_iterator;
	return fv_insert(this, at, val);
}

// 0x3c7600 fuz::fixed_vector<chunk_buffer::registration, 16, ri::fuz_container_failure_policy>::insert
struct registration *fuz__fixed_vector_chunk_buffer__registration__16__ri__fuz_container_failure_policy_::insert(struct registration *at, struct registration &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct registration &val;
	// struct registration &from;
	// struct registration *at_ptr;
	// size_t num_to_move;
	// struct registration *from;
	// size_t size;
	// struct registration *to_iterator;
	// struct registration *from_iterator;
	return fv_insert(this, at, val);
}

// 0x3d8630 fuz::fixed_vector<{anonymous}::SVehicleAndDistance, 33, ri::fuz_container_failure_policy>::insert
struct SVehicleAndDistance *fuz__fixed_vector__anonymous___SVehicleAndDistance__33__ri__fuz_container_failure_policy_::insert(struct SVehicleAndDistance *at, struct SVehicleAndDistance &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SVehicleAndDistance &val;
	// struct SVehicleAndDistance &from;
	// struct SVehicleAndDistance *at_ptr;
	// size_t num_to_move;
	// struct SVehicleAndDistance *from;
	// size_t size;
	// struct SVehicleAndDistance *to_iterator;
	// struct SVehicleAndDistance *from_iterator;
	return fv_insert(this, at, val);
}

