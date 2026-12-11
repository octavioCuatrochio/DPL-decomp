	// Hand-written from the asm (0x2fe080). Request lists: Available (incoming = spoolable model not
	// yet requested), Low and High priority (incoming = model to load). Inlined helpers below.
	tVehicleModelUID id = (tVehicleModelUID)(uint32)entryID;
	auto count = [](CVehicleManager__tRequestList &rl) -> uint { return (uint)(rl.list.m_pNext - rl.list.m_Stack); };
	auto findIncoming = [&count, id](CVehicleManager__tRequestList &rl) -> uint {
		for (uint i = 0; i < count(rl); i++) {
			if (id == rl.list.m_Stack[i].incoming) {
				return i;
			}
		}
		return 0xffffffffu;
	};
	auto removeAt = [](CVehicleManager__tRequestList &rl, uint i) {
		rl.list.m_Stack[i] = rl.list.m_pNext[-1];
		rl.list.m_pNext = rl.list.m_pNext - 1;
	};
	// move entry i of `from` to the end of `to` (if `to` has room), then drop it from `from`
	auto moveTo = [&count, &removeAt](CVehicleManager__tRequestList &from, uint i, CVehicleManager__tRequestList &to) {
		if ((int32)count(to) < 0xc) {
			*to.list.m_pNext = from.list.m_Stack[i];
			to.list.m_pNext = to.list.m_pNext + 1;
		}
		removeAt(from, i);
	};
	if (priority == ESpoolPriority_Required) {
		for (uint i = findIncoming(this->m_Available); i != 0xffffffffu; i = findIncoming(this->m_Available)) {
			removeAt(this->m_Available, i);
		}
		uint i = findIncoming(this->m_LowRequests);
		if (i != 0xffffffffu) {
			moveTo(this->m_LowRequests, i, this->m_HighRequests);
		}
		if (id == this->m_pref.m_pushee) {
			this->m_pref.Edge(ePushing);
		}
		return;
	}
	if (((IVehicleSpecificationManager *)_7hamster_g_aSingletons[0xc1])->IsVehicleLoaded(id)) {
		if (findIncoming(this->m_Available) == 0xffffffffu) {
			bool requested = this->m_HighRequests.FindOutgoing(id) != 0xffffffffu;
			if (!requested) {
				requested = this->m_LowRequests.FindOutgoing(id) != 0xffffffffu;
			}
			if (!requested && (int32)count(this->m_Available) < 0xc) {
				sChunkRequest *r = this->m_Available.list.m_pNext;
				r->outgoing = (tVehicleModelUID)0xc9;
				r->incoming = id;
				r->age = 0.0f;
				this->m_Available.list.m_pNext = r + 1;
			}
		}
	}
	uint i = findIncoming(this->m_HighRequests);
	if (i != 0xffffffffu) {
		moveTo(this->m_HighRequests, i, this->m_LowRequests);
	}
