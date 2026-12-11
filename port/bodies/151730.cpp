	for (size_t index = 0; index < m_tPedestrian.m_size; index++) {
		PedestrianClass *pedestrian = m_tPedestrian.m_array[index].m_pPointer;
		if (pedestrian == nullptr) {
			continue;
		}
		// only pedestrians that have something to gossip about share it
		if ((pedestrian->m_ui16StateOfMind & 0x800) == 0 && (pedestrian->m_ui16StateOfMind & 0x400) == 0) {
			continue;
		}
		CAutoPtr_CTarget_int_ gossipTarget = pedestrian->m_pCCharacter.m_pPointer->GetActualTarget();
		float elapsed = (float)((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame * 0.008333334f - pedestrian->m_rGossipTime;
		if (20.0f < elapsed) {
			gossipTarget.m_pPointer->Invalidate();
			continue;
		}
		MAv4 position = pedestrian->m_pCCharacter.m_pPointer->GetPosition();
		uint8 neighbourCount = GetXNearestPedestrians(position, m_pPedestrianPtrArraySizeMAX_PEDESTRIANS, ' ', 4.0f);
		for (uint neighbour = 0; neighbour < (uint)(int)(char)neighbourCount; neighbour++) {
			PedestrianClass *listener = m_pPedestrianPtrArraySizeMAX_PEDESTRIANS[neighbour].m_pPointer;
			if ((listener->m_ui16StateOfMind & 0x800) != 0) {
				continue;
			}
			CAutoPtr_CTarget_int_ listenerTarget = listener->m_pCCharacter.m_pPointer->GetActualTarget();
			if (!gossipTarget.m_pPointer->IsValid()) {
				continue;
			}
			if (elapsed < 5.0f) {
				listenerTarget.m_pPointer->AssignTarget(gossipTarget);
			} else if (elapsed < 10.0f) {
				listenerTarget.m_pPointer->SetAsPosition(gossipTarget.m_pPointer->GetPosition());
			} else {
				listenerTarget.m_pPointer->Invalidate();
			}
			listener->m_ui16StateOfMind = listener->m_ui16StateOfMind | 0x800;
			listener->ActionReaction(eREACT_NONE, 0);
			AdjustPingTime((int16)0xff38, 0);
		}
	}
