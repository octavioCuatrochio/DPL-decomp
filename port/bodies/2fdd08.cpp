	// Hand-written from the asm (0x2fdd08): purge a model from the three request lists (inlined
	// FindOutgoing / FindIncoming + RemoveRequest: the last entry is moved into the hole).
	auto purge = [removeme](CVehicleManager__tRequestList &rl, bool byIncoming) {
		for (;;) {
			int32 idx = -1;
			uint n = (uint)(rl.list.m_pNext - rl.list.m_Stack);
			for (uint i = 0; i < n; i++) {
				tVehicleModelUID v = byIncoming ? rl.list.m_Stack[i].incoming : rl.list.m_Stack[i].outgoing;
				if (removeme == v) {
					idx = (int32)i;
					break;
				}
			}
			if (idx == -1) {
				return;
			}
			rl.list.m_Stack[idx] = rl.list.m_pNext[-1];
			rl.list.m_pNext = rl.list.m_pNext - 1;
		}
	};
	purge(this->m_HighRequests, false);
	purge(this->m_LowRequests, false);
	purge(this->m_Available, true);
