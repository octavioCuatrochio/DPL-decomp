// STATUS: PORTED untested: 0x3545d8(PS2 crashes on the random disabled-bits read); PS2 hashes the PHstaticObject address % 97, the PC hashes its own address (slot choice differs; m_altObjects = scratchpad+0x400 cannot hold 98 PC-sized records) | 0x3545d8 asm-reviewed line by line 2026-12-12
// bucket: physics   PS2 file: Projects/Physics/Dev/Physics/Code/broadphase/BPCache.cpp
// Bodies: python3 -I tools/agent.py body Projects/Physics/Dev/Physics/Code/broadphase/BPCache.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>

static inline bool flag_test(struct flags *f, unsigned int i) {
	return ((f->m_words[i >> 5] >> (i & 31)) & 1) != 0;
}

static inline void flag_set(struct flags *f, unsigned int i) {
	f->m_words[i >> 5] |= 1u << (i & 31);
}

// 0x3545d8 CObjectCache::GetObject
PHbaseObj *CObjectCache::GetObject(struct PHstaticObject *p1, BPRegion *p2, BPBroadphase *p3, unsigned int p4) {
	unsigned int idx = p1->m_graphic_instance_ref;
	InstanceState *st = p2->m_instanceState;
	if ((st->m_disabled.m_bits[idx >> 5] >> (idx & 31)) & 1) return 0;
	// the records of bank 0 (and the overflow record 97) live in the scratchpad copy while m_useAlt is set
	PHbaseObj *base = m_useAlt != 0 ? m_altObjects : m_objects;
	int key = (int)(intptr_t)p1;
	// PS2: the hash is the PHstaticObject address (divu)
	unsigned int h = (unsigned int)(uintptr_t)p1 % 0x61u;
	PHbaseObj *rec;
	if (m_keys[h] == key) {
		flag_set(m_usedA, h);
		return &base[h];
	}
	if (flag_test(m_usedA, h)) {
		// bank 0 slot taken this frame: try bank 1
		h += 0x62;
		if (m_keys[h] == key) {
			flag_set(m_usedA, h);
			return &m_objects[h];
		}
		if (flag_test(m_usedA, h)) {
			rec = &base[0x61];   // both taken: the shared overflow record
			rec->field_0x0 = 1;
		} else {
			m_keys[h] = key;
			rec = &m_objects[h];
			flag_set(m_usedA, h);
		}
	} else {
		m_keys[h] = key;
		rec = &base[h];
		flag_set(m_usedA, h);
		flag_set(m_usedB, h);
	}
	static_inst__Instance *inst = &dpl_ptr32<static_inst__Instance>(p2->m_instanceState->m_instance_data->m_instances)[idx];
	struct PHmodelReference ref = p1->m_collision_model_ref;
	struct MAm4 m;
	if ((int)inst->m_position_x < 0) {
		m = inst->GetRotationOnlyTransform();
	} else {
		memcpy(&m, phInstanceTransform(inst), sizeof(m));
	}
	memcpy(&rec->field_0x10, &m, sizeof(m));   // the record transform, 0x10..0x4f
	PHcollisionModel *model = p3->GetCollisionModel(ref);
	rec->field_0xc = model;
	if (model == 0) {
		m_keys[h] = -1;
		return 0;
	}
	mmBuildTightBounds(model, (struct MAv3 *)rec->m_boundsMin, (struct MAv3 *)rec->m_boundsMax, (struct MAm4 *)&rec->field_0x10);
	PHcollisionModel *cm = rec->field_0xc;
	unsigned int mask = 0x1ff;
	if (phCMGetFlags(cm) & 1) mask = 0x17f;
	if (phCMGetFlags(cm) & 2) mask &= 0x1fd;
	rec->field_0x7c = mask;
	// the static type: animated instance ranges 0, others 6
	InstanceDataHeader *hdr = p2->m_instanceState->m_instance_data;
	unsigned int i16 = idx & 0xffff;
	bool isAnim = i16 < hdr->m_anim_static || (!(i16 < hdr->m_non_physical) && i16 < hdr->m_anim_non_physical);
	rec->field_0x70 = isAnim ? 0 : 6;
	if (p4 != 0) {
		rec->field_0x74 = &dpl_ptr32<static_inst__Instance>(p2->m_instanceState->m_instance_data->m_instances)[idx];
	} else {
		rec->field_0x74 = 0;
	}
	return rec;
}
