// STATUS: PORTED fails (tester gaps, reviewed vs asm): 0x3aff20 AddResult (m_array is attractor::Base** : PS2 4-byte slot, PC 8-byte slot overwrites the neighbour), 0x3b0070 AddNearestAttractor (garbage pointer read from m_array slot maps to 0 on the port)
// bucket: manual   PS2 file: Projects/Driver4/Sfx/ProjectedMeshInserter.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/ProjectedMeshInserter.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3afef0 ProjectedMeshInserter::~ProjectedMeshInserter
ProjectedMeshInserter::~ProjectedMeshInserter() {

  return;
}

// 0x3aff20 ProjectedMeshInserter::AddResult
void ProjectedMeshInserter::AddResult(struct attractor__Base &attractor, float unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// struct attractor__Base &rhs;
	if (m_attractortype == EAttractorType_StreetLight) {
		// the attractor is really a SAttractorStreetLight (region id at +0xa, instance index at +0xc)
		SAttractorStreetLight *light = (SAttractorStreetLight *)&attractor;
		RegionId region_id = light->m_region_id.GetRegionId();
		if (m_cur_region == nullptr || region_id.xz != m_cur_region->m_config.m_region_id.xz) {
			m_cur_region = ((StaticInstanceManager *)_7hamster_g_aSingletons[0x57])->StaticInstanceManager::GetRegion(region_id);
		}
		uint32_t index = light->m_instance_index.m_instance_index;
		if (((m_cur_region->m_instance_state.m_disabled.m_bits[index >> 5] >> (index & 0x1f)) & 1) != 0) {
			return;
		}
		bool accept = false;
		if (attractor.GetSubType() != EAttractorSubType_StreetLight_NoCosmetics) {
			accept = attractor.GetSubType() != EAttractorSubType_StreetLight_Inside;
		}
		if (!accept) {
			return;
		}
	} else if (m_attractortype != EAttractorType_Tree) {
		return;
	}
	if (IsFull()) {
		AddNearestAttractor(attractor);
		return;
	}
	m_array[m_num_elements] = &attractor;
	m_num_elements = m_num_elements + 1;
}

// 0x3b0058 ProjectedMeshInserter::IsFull
bool ProjectedMeshInserter::IsFull() {
  return this->m_num_elements == this->m_max_elements;
}

// 0x3b0070 ProjectedMeshInserter::AddNearestAttractor
void ProjectedMeshInserter::AddNearestAttractor(struct attractor__Base &attractor) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal fNewDist;
	// int32_t iIndex;
	// MAreal result;
	// uint32_t uiCurElement;
	int32_t iIndex = -1;
	MAv4 pos = attractor.GetPosition();
	float *centre = AP_F4(m_search_centre.m_Vector);
	float *p = AP_F4(pos.m_Vector);
	float d[4];
	for (int i = 0; i < 4; i++) d[i] = centre[i] - p[i];
	float fNewDist = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2] + d[3] * d[3]);
	for (uint32_t i = 0; i < m_num_elements; i++) {
		MAv4 other = m_array[i]->GetPosition();
		float *o = AP_F4(other.m_Vector);
		float e[4];
		for (int k = 0; k < 4; k++) e[k] = centre[k] - o[k];
		float result = sqrtf(e[0] * e[0] + e[1] * e[1] + e[2] * e[2] + e[3] * e[3]);
		if (fNewDist < result) {
			iIndex = (int32_t)i;
		}
	}
	if (iIndex != -1) {
		m_array[iIndex] = &attractor;
	}
}

