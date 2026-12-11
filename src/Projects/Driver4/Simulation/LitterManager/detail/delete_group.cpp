// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Simulation/LitterManager/detail/delete_group.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/LitterManager/detail/delete_group.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>

// 0x289298 litter_manager::delete_group::operator()
void litter_manager__delete_group::operator()(struct litter_group_type &group) {
	// locals in the PS2 build (incl. inlined callees):
	// uint16_t first_static_litter_element;
	// uint16_t num_total_litter_elements;
	// struct static_litter_type *first_static_litter;
	// struct litter_group_type *group_adjust;
	// struct litter_group_type *group_end;
	// struct static_litter_type *begin;
	// struct static_litter_type *end;
	// ptrdiff_t num_remove;
	// size_t size;
	// size_t index;
	// struct litter_group_type *group;
	// struct moving_litter_type *to;
	// struct moving_litter_type *from;
	litter_group_array &groups = this->m_groups;
	uint16_t first = group.first_static_litter_element;
	uint16_t num = group.num_total_litter_elements;
	for (int i = 0; i < 60; i++) {
		if (first < groups.m_groups[i].first_static_litter_element)
			groups.m_groups[i].first_static_litter_element = (uint16_t)(groups.m_groups[i].first_static_litter_element - num);
	}
	// static litter: erase [first, first + num)
	static_litter_container &statics = this->m_static_litter_objects;
	int count = (int)statics.m_size - (int)first - (int)num;
	if (count > 0) {
		for (int i = 0; i < count; i++)
			statics.m_array[first + i] = statics.m_array[first + num + i];
	}
	statics.m_size = statics.m_size - num;
	// moving litter: remove_if(begin, end, is_of_group(group)) then erase(new_end, end)
	moving_litter_container &movers = this->m_moving_litter_objects;
	moving_litter_type *base = &movers.m_array[0];
	moving_litter_type *end = base + movers.m_size;
	moving_litter_type *newEnd = end;
	moving_litter_type *firstMatch = base;
	while (firstMatch != end && firstMatch->group != &group) firstMatch++;   // find_if
	if (firstMatch != end) {
		moving_litter_type *dest = firstMatch;
		for (moving_litter_type *src = firstMatch + 1; src != end; src++) {
			if (src->group != &group) { *dest = *src; dest++; }
		}
		newEnd = dest;
	}
	long numRemove = end - newEnd;
	// erase(newEnd, end): nothing to move above the end
	movers.m_size = movers.m_size - numRemove;
	memset(&group, 0, 0x30);
}

