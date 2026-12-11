	CFlareManager *object = new CFlareManager();
	object->m_pI = object;
	return static_cast<IFlareManager *>(object);
