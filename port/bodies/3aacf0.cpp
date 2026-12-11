	CState_MULoadSaveProfile *object = new CState_MULoadSaveProfile();
	_7hamster_g_aSingletons[0xbc] = hamster__CreateObject(ESingletonType_MULoadSaveProfileFlow);
	object->m_piFlow.m_pPointer = (IMemoryUnitFlow *)_7hamster_g_aSingletons[0xbc];
	return static_cast<IState *>(object);
