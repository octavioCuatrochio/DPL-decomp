	// Hand-written from the asm (0x2fd630): pick a loaded vehicle model to unload so that
	// pendingLoadEntryID can be spooled in, and queue the swap request. Inlined helpers below keep the
	// PS2 call order (IsVehicleLoaded, FindOutgoing High/Low, FindIncoming / IsNominated /
	// IsRequiredEntity).
	const tVehicleModelUID kInvalid = tVehicleModelUID_Invalid;   // 0xc9
	IVehicleSpecificationManager *specs = (IVehicleSpecificationManager *)_7hamster_g_aSingletons[0xc1];
	CVehicleManager__tRequestList &avail = this->m_Available;
	auto requested = [this](tVehicleModelUID t) -> bool {
		if (this->m_HighRequests.FindOutgoing(t) != 0xffffffffu) {
			return true;
		}
		return this->m_LowRequests.FindOutgoing(t) != 0xffffffffu;
	};
	// true = this model must stay: not offered (neither available nor nominated) or still required
	auto locked = [this, &avail](tVehicleModelUID t) -> bool {
		if (avail.FindIncoming(t) != 0xffffffffu || this->IsNominated(t)) {
			return ((SpoolableResourceManager *)_7hamster_g_aSingletons[0x4c])->IsRequiredEntity(SpooledPackageType_Vehicles, (SpooledEntryID)t) != 0;
		}
		return true;
	};
	auto availCount = [&avail]() -> uint { return (uint)(avail.list.m_pNext - avail.list.m_Stack); };
	if (pendingLoadPriority == ESpoolPriority_Preferred && immediate_release &&
	    this->m_pref.m_state != eWaitingForPreferredRegistration) {
		return 0xffff;
	}
	// drop offers that can no longer be taken (walk from the back; holes are filled by the last entry)
	if (availCount() != 0) {
		sChunkRequest *begin = avail.list.m_Stack;
		sChunkRequest *cur = begin + availCount();
		do {
			cur--;
			tVehicleModelUID t = cur->incoming;
			bool drop;
			if (!specs->IsVehicleLoaded(t)) {
				drop = true;
			} else if (requested(t)) {
				drop = true;
			} else {
				drop = locked(cur->incoming);
			}
			if (drop) {
				*cur = avail.list.m_pNext[-1];
				avail.list.m_pNext = avail.list.m_pNext - 1;
			}
		} while (cur != begin);
	}
	tVehicleModelUID t = kInvalid;
	bool pushee = false;
	if (this->m_pref.m_state == eWaitingForPreferredRegistration && this->m_pref.m_pushee != kInvalid) {
		pushee = nVehicleGameSpoolingStubs__GameHasNoInstancesRemaining(this->m_pref.m_pushee);
	}
	if (pushee) {
		t = this->m_pref.m_pushee;
		if (t != kInvalid) {
			bool reject;
			if (!specs->IsVehicleLoaded(t)) {
				reject = true;
			} else if (locked(t)) {
				reject = true;
			} else {
				reject = requested(t);
			}
			if (reject) {
				this->m_pref.Edge(eWaiting);
				return 0xffff;
			}
		}
	}
	if (t == kInvalid) {
		t = nVehicleGameSpoolingStubs__Game_NominateReleaseEntryID_Vehicle(pendingLoadEntryID, pendingLoadPriority, immediate_release);
		if (t != kInvalid) {
			bool reject;
			if (!specs->IsVehicleLoaded(t)) {
				reject = true;
			} else if (locked(t)) {
				reject = true;
			} else {
				reject = requested(t);
			}
			if (reject) {
				t = kInvalid;
			}
		}
		if (t == kInvalid && pendingLoadPriority != ESpoolPriority_Preferred) {
			// the offer that has waited least (smallest age, the last one on ties)
			int32 idx = -1;
			if ((int32)availCount() > 0) {
				float best = 3.4028235e38f;   // .rodata 0x44d06c = FLT_MAX
				idx = 0;
				for (uint i = 0; i < availCount(); i++) {
					if (avail.list.m_Stack[i].age <= best) {
						best = avail.list.m_Stack[i].age;
						idx = (int32)i;
					}
				}
			}
			if (idx != -1) {
				t = avail.list.m_Stack[idx].incoming;
			}
		}
	}
	if (t != kInvalid && (requested(t) || locked(t))) {
		t = kInvalid;
	}
	if (t != kInvalid && specs->IsVehicleLoaded(t)) {
		CVehicleManager__tRequestList &rl = pendingLoadPriority == ESpoolPriority_Required ? this->m_HighRequests : this->m_LowRequests;
		if ((int32)(rl.list.m_pNext - rl.list.m_Stack) < 0xc) {
			sChunkRequest *r = rl.list.m_pNext;
			r->outgoing = t;
			r->incoming = (tVehicleModelUID)(uint32)pendingLoadEntryID;
			r->age = 0.0f;
			rl.list.m_pNext = r + 1;
			for (uint i = 0; i < availCount(); i++) {
				if (t == avail.list.m_Stack[i].incoming) {
					avail.list.m_Stack[i] = avail.list.m_pNext[-1];
					avail.list.m_pNext = avail.list.m_pNext - 1;
					break;
				}
			}
		}
	}
	if (t == kInvalid) {
		return 0xffff;
	}
	return (uint16_t)t;
