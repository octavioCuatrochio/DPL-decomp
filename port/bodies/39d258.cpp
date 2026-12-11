	CState_Release *object = new CState_Release();
	void_fuz_detail__event__register_receiver_SReleaseStateEvent_(object->m_fuz_event_list_entry);
	object->m_fuz_event_list_entry.pmf.__delta = 0;
	object->m_fuz_event_list_entry.pmf.__index = -1;
	object->m_nextState = (ESingletonType)0x89;
	return static_cast<IState *>(object);
