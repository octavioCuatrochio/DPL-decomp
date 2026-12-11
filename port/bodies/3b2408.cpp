	CSimulation *object = new CSimulation();
	object->m_constructionTime.time_ = (int32)__builtin_readcyclecounter();
	return static_cast<ISimulation *>(object);
