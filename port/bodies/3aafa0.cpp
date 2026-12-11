	CMUAutoSave *object = new CMUAutoSave();
	object->SetAutoSaveFile();
	return static_cast<IAutoSave *>(object);
