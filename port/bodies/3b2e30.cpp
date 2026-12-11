	CObjectSoundManager *ptr = static_cast<CObjectSoundManager *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~CObjectSoundManager();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
