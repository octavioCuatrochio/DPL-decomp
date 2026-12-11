// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Simulation/StaticInstances/StaticInstanceManager.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/StaticInstances/StaticInstanceManager.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3b6030 StaticInstanceManager::GetRegion
struct static_inst__Region *StaticInstanceManager::GetRegion(union RegionId region_id) {
	// linear search of the region list by region id
	struct fixed_list_node_pointers *end = &this->m_region.m_end;
	for (struct fixed_list_node_pointers *node = this->m_region.m_end.next; node != end; node = node->next) {
		struct static_inst__Region *region = &((fixed_node_static_inst__Region_fuz__fixed_list_node_pointers_ *)node)->value;
		if (region->m_config.m_region_id.xz == region_id.xz) {
			return region;
		}
	}
	return nullptr;
}

