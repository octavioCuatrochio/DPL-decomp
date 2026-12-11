	CState_LoadMission *object = new CState_LoadMission();
	object->m_eMission = (EMS_MissionID)-1;
	object->m_bMissionLoaded = false;
	return static_cast<IState *>(object);
