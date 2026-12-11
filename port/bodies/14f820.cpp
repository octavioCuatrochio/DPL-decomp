	ResidentAreaAutoPtrClass residentArea = residentAreaGetSingleton();
	residentArea->residentAreaRemoveResidentAreaChangedEvent(static_cast<ResidentAreaChangedEventAutoPtrClass>(this));
	for (size_t index = 0; index < m_tPedestrian.m_size; index++) {
		PedestrianClass *pedestrian = m_tPedestrian.m_array[index].m_pPointer;
		if (pedestrian != nullptr) {
			residentArea->residentAreaRemoveResidentAreaDependant(static_cast<ResidentAreaDependantAutoPtrClass>(pedestrian), static_cast<ResidentAreaDependantEventAutoPtrClass>(this));
			pedestrian->release();
			void_hamster__SHamsterDelete d;
			d(pedestrian);
		}
	}
	hamster__DeleteCageObject(ECageType_CurveSegment);
	hamster__DeleteCageObject(ECageType_StraightSegment);
	hamster__DeleteCageObject(ECageType_GenericPavement);
	hamster__DeleteCageObject(ECageType_AIPedestrianCage);
	void_hamster__DeleteSingletonObjectVar_PersonalityClass_(ESingletonType_AIPersonalityManager);
	for (uint index = 0; index < 32; index++) {
		m_pCCharacterLODPedestrians[index].m_pPointer = nullptr;
	}
	for (uint index = 0; index < 3; index++) {
		m_pPedestriansPlayingAudioArray[index].m_pPointer = nullptr;
	}
