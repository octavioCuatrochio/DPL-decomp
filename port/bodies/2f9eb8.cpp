	CIVehicleManager *manager = (CIVehicleManager *)_7hamster_g_aSingletons[0xc4];
	if (m_state == ePushing) {
		bool done = false;
		if (m_pushee != tVehicleModelUID_Invalid) {
			if (manager->CIVehicleManager::NoInstancesRemaining(m_pushee)) {
				done = nVehicleGameSpoolingStubs__GameHasNoInstancesRemaining(m_pushee);
			}
		}
		if (done) {
			g_DebugDodgyVehicleUse = m_pushee;
			nVehicleGameSpoolingStubs__SignalReadyForPreferredLoad();
			Edge(eWaitingForPreferredRegistration);
			return;
		}
		bool required = false;
		if (m_pushee != tVehicleModelUID_Invalid) {
			required = manager->CIVehicleManager::IsRequired(m_pushee);
		}
		if (!required) {
			if (TimerStep(time)) {
				Edge(ePushing);
			}
			return;
		}
	} else {
		if (m_state != eWaiting) {
			return;
		}
		CVehicleManager *impl = manager->m_pI;
		if ((uint)(impl->m_Available.list.m_pNext - impl->m_Available.list.m_Stack) < 3 &&
		    !nVehicleGameSpoolingStubs__AnyRareVehicleIsLoadedAsPreferred()) {
			return;
		}
		if (!TimerStep(time)) {
			return;
		}
	}
	Edge(ePushing);
