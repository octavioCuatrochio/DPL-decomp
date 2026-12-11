	CRuntimeModelModule *object = new CRuntimeModelModule();
	object->m_modelContainer.m_pPointer = nullptr;
	object->m_piDrawToModule.m_pPointer = nullptr;
	object->m_containerID = -1;
	object->m_numModels = -1;
	object->m_numVertsPerModel = -1;
	object->m_numUsedVertices = nullptr;
	return static_cast<IRuntimeModelModule *>(object);
