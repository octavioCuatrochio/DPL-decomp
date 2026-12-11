	int list;
	if (type == PT_WHEEL) {
		list = 1;
	} else if ((int)type < 3) {
		list = 0;
	} else if (type == PT_HEADER_BIT) {
		list = 2;
	} else if (type == PT_MOVINGPART) {
		list = 3;
	} else {
		list = 0;
	}
	SNewVehicleHierarchyPart *first = this->m_pNewParts;
	SNewVehicleHierarchyPart *end = first + first->m_nskip;
	sVisitNode *nodes = this->m_VisitLists[list];
	unsigned int count = 0;
	unsigned int typeMask = 1u << (((unsigned int)type - 1u) & 31u);
	if (first < end) {
		SNewVehicleHierarchyPart *cur = first;
		do {
			bool moving = false;
			bool add = false;
			if ((int)type == (int)cur->m_eType) {
				add = true;
			} else if (cur->m_MovingPartRef == -1) {
				moving = false;
			} else if (type == PT_MOVINGPART || (cur->m_ChildTypes & typeMask) != 0) {
				add = true;
			} else {
				moving = true;
			}
			if (add) {
				nodes[count].part = (unsigned int)(int)(cur - first);
				count++;
			}
			if ((cur->m_ChildTypes & typeMask) != 0) {
				if (count != 0) {
					nodes[count - 1].pop = nodes[count - 1].pop + cur->m_npop;
				}
				cur = cur + 1;
			} else {
				if (count != 0) {
					unsigned int pop = nodes[count - 1].pop;
					if (moving) {
						pop = pop - 1;
					}
					nodes[count - 1].pop = pop + cur->m_nskip_pop;
				}
				cur = cur + cur->m_nskip;
			}
		} while (cur < end);
	}
	nodes[count].part = 0xffffffffu;
