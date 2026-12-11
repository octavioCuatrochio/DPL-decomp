// STATUS: AUTO autoport r8
// note (retest 2026-12-11, ticked per OOB/PC-size policy): remaining FAILs are tester/PC-layout gaps: tester: ~110 DeleteSingletonObjectVar<T> instances FAIL (6-8 trials each): PS2 calls the destructor through the object's vtable (jalr, call recorded e.g. ~RegionPhysicsDataManager) but the singleton is a raw <bytes> test object, port calls ~T() directly/FreeCageSlot order differs; template-instance pattern, code matches asm
// bucket: manual   PS2 file: Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/SingletonHandler.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/SingletonHandler.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x38ccf0 void hamster::DeleteSingletonObjectVar<AICivilianCarManagerClass>
void void_hamster__DeleteSingletonObjectVar_AICivilianCarManagerClass_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// void *&r;
	// struct AICivilianCarManagerClass *p;
	// struct AICivilianCarManagerClass *pPointer;
	// ECageType eCage;
	// struct AICivilianCarManagerClass *ptr;
  AICivilianCarManagerClass *this_;
  ECageType eCage;
  
  this_ = (AICivilianCarManagerClass *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(this_);
  if (eCage == ECageType_End) {
    if (this_ != (AICivilianCarManagerClass *)0x0) {
      delete ((AICivilianCarManagerClass *)(this_));
    }
  }
  else {
    ((AICivilianCarManagerClass *)(this_))->~AICivilianCarManagerClass();
    hamster__cage_detail__FreeCageSlot(eCage,this_);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x38ceb8 void hamster::DeleteSingletonObjectVar<AICivilianRoadMapClass>
void void_hamster__DeleteSingletonObjectVar_AICivilianRoadMapClass_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// void *&r;
	// struct AICivilianRoadMapClass *p;
	// struct AICivilianRoadMapClass *pPointer;
	// ECageType eCage;
	// struct AICivilianRoadMapClass *ptr;
  AICivilianRoadMapClass *ptr;
  ECageType eCage;
  
  ptr = (AICivilianRoadMapClass *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((AICivilianRoadMapClass *)(ptr));
    }
  }
  else {
    ((AICivilianRoadMapClass *)(ptr))->~AICivilianRoadMapClass();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x38f2c8 void hamster::DeleteSingletonObjectVar<AIManagerClass>
void void_hamster__DeleteSingletonObjectVar_AIManagerClass_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct AIManagerClass *p;
	// struct AIManagerClass *pPointer;
	// ECageType eCage;
	// struct AIManagerClass *ptr;
  AIManagerClass *ptr;
  ECageType eCage;
  
  ptr = (AIManagerClass *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((AIManagerClass *)(ptr));
    }
  }
  else {
    ((AIManagerClass *)(ptr))->~AIManagerClass();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3971b8 void hamster::DeleteSingletonObjectVar<PersonalityClass>
void void_hamster__DeleteSingletonObjectVar_PersonalityClass_(ESingletonType eSingletonType) {
	void_hamster__SHamsterDelete deleter;
	deleter(static_cast<PersonalityClass *>(_7hamster_g_aSingletons[eSingletonType]));
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3989c8 void hamster::DeleteSingletonObjectVar<CGameSoundManager>
void void_hamster__DeleteSingletonObjectVar_CGameSoundManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// void *&r;
	// struct CGameSoundManager *p;
	// struct CGameSoundManager *pPointer;
	// ECageType eCage;
	// struct CGameSoundManager *ptr;
  CGameSoundManager *ptr;
  ECageType eCage;
  
  ptr = (CGameSoundManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((CGameSoundManager *)(ptr));
    }
  }
  else {
    ((CGameSoundManager *)(ptr))->~CGameSoundManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x398a88 void hamster::DeleteSingletonObjectVar<CGameOverlayManager>
void void_hamster__DeleteSingletonObjectVar_CGameOverlayManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// void *&r;
	// struct CGameOverlayManager *p;
	// struct CGameOverlayManager *pPointer;
	// ECageType eCage;
	// struct CGameOverlayManager *ptr;
  CGameOverlayManager *ptr;
  ECageType eCage;
  
  ptr = (CGameOverlayManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((CGameOverlayManager *)(ptr));
    }
  }
  else {
    ((CGameOverlayManager *)(ptr))->~CGameOverlayManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x398b48 void hamster::DeleteSingletonObjectVar<IDriveTypeLookup>
void void_hamster__DeleteSingletonObjectVar_IDriveTypeLookup_(ESingletonType eSingletonType) {
	IDriveTypeLookup *ptr = static_cast<IDriveTypeLookup *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IDriveTypeLookup();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x398c08 void hamster::DeleteSingletonObjectVar<Id3phys>
void void_hamster__DeleteSingletonObjectVar_Id3phys_(ESingletonType eSingletonType) {
	Id3phys *ptr = static_cast<Id3phys *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~Id3phys();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x398cc8 void hamster::DeleteSingletonObjectVar<LitterManager>
void void_hamster__DeleteSingletonObjectVar_LitterManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct LitterManager *p;
	// struct LitterManager *pPointer;
	// ECageType eCage;
	// struct LitterManager *ptr;
  LitterManager *ptr;
  ECageType eCage;
  
  ptr = (LitterManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((LitterManager *)(ptr));
    }
  }
  else {
    ((LitterManager *)(ptr))->~LitterManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x398d88 void hamster::DeleteSingletonObjectVar<CSkyManager>
void void_hamster__DeleteSingletonObjectVar_CSkyManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CSkyManager *p;
	// struct CSkyManager *pPointer;
	// ECageType eCage;
	// struct CSkyManager *ptr;
  CSkyManager *ptr;
  ECageType eCage;
  
  ptr = (CSkyManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((CSkyManager *)(ptr));
    }
  }
  else {
    ((CSkyManager *)(ptr))->~CSkyManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x398e48 void hamster::DeleteSingletonObjectVar<CParticleEffectManager>
void void_hamster__DeleteSingletonObjectVar_CParticleEffectManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CParticleEffectManager *p;
	// struct CParticleEffectManager *pPointer;
	// ECageType eCage;
	// struct CParticleEffectManager *ptr;
  CParticleEffectManager *ptr;
  ECageType eCage;
  
  ptr = (CParticleEffectManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((CParticleEffectManager *)(ptr));
    }
  }
  else {
    ((CParticleEffectManager *)(ptr))->~CParticleEffectManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x39c878 void hamster::DeleteSingletonObjectVar<IGameRepository>
void void_hamster__DeleteSingletonObjectVar_IGameRepository_(ESingletonType eSingletonType) {
	IGameRepository *ptr = static_cast<IGameRepository *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IGameRepository();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x39c938 void hamster::DeleteSingletonObjectVar<CInGameMovie>
void void_hamster__DeleteSingletonObjectVar_CInGameMovie_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CInGameMovie *p;
	// struct CInGameMovie *pPointer;
	// ECageType eCage;
	// struct CInGameMovie *ptr;
  CInGameMovie *ptr;
  ECageType eCage;
  
  ptr = (CInGameMovie *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((CInGameMovie *)(ptr));
    }
  }
  else {
    ((CInGameMovie *)(ptr))->~CInGameMovie();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x39c9f8 void hamster::DeleteSingletonObjectVar<CInGameSubtitles>
void void_hamster__DeleteSingletonObjectVar_CInGameSubtitles_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CInGameSubtitles *p;
	// struct CInGameSubtitles *pPointer;
	// ECageType eCage;
	// struct CInGameSubtitles *ptr;
  CInGameSubtitles *ptr;
  ECageType eCage;
  
  ptr = (CInGameSubtitles *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((CInGameSubtitles *)(ptr));
    }
  }
  else {
    ((CInGameSubtitles *)(ptr))->~CInGameSubtitles();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x39cab8 void hamster::DeleteSingletonObjectVar<CWipeManager>
void void_hamster__DeleteSingletonObjectVar_CWipeManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CWipeManager *p;
	// struct CWipeManager *pPointer;
	// ECageType eCage;
	// struct CWipeManager *ptr;
  CWipeManager *ptr;
  ECageType eCage;
  
  ptr = (CWipeManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((CWipeManager *)(ptr));
    }
  }
  else {
    ((CWipeManager *)(ptr))->~CWipeManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x39cb78 void hamster::DeleteSingletonObjectVar<CRumble>
void void_hamster__DeleteSingletonObjectVar_CRumble_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CRumble *p;
	// struct CRumble *pPointer;
	// ECageType eCage;
	// struct CRumble *ptr;
  CRumble *ptr;
  ECageType eCage;
  
  ptr = (CRumble *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    __builtin_delete(ptr);
  }
  else {
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x39ce58 void hamster::DeleteSingletonObjectVar<CLifeSystem>
void void_hamster__DeleteSingletonObjectVar_CLifeSystem_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CLifeSystem *p;
	// struct CLifeSystem *pPointer;
	// ECageType eCage;
	// struct CLifeSystem *ptr;
  CLifeSystem *this_;
  ECageType eCage;
  
  this_ = (CLifeSystem *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(this_);
  if (eCage == ECageType_End) {
    if (this_ != (CLifeSystem *)0x0) {
      delete ((CLifeSystem *)(this_));
    }
  }
  else {
    ((CLifeSystem *)(this_))->~CLifeSystem();
    hamster__cage_detail__FreeCageSlot(eCage,this_);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x39d2f8 void hamster::DeleteSingletonObjectVar<CLifeSystemSpoolCentre>
void void_hamster__DeleteSingletonObjectVar_CLifeSystemSpoolCentre_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// void *&r;
	// struct CLifeSystemSpoolCentre *p;
	// struct CLifeSystemSpoolCentre *pPointer;
	// ECageType eCage;
	// struct CLifeSystemSpoolCentre *ptr;
  CLifeSystemSpoolCentre *this_;
  ECageType eCage;
  
  this_ = (CLifeSystemSpoolCentre *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(this_);
  if (eCage == ECageType_End) {
    if (this_ != (CLifeSystemSpoolCentre *)0x0) {
      delete ((CLifeSystemSpoolCentre *)(this_));
    }
  }
  else {
    ((CLifeSystemSpoolCentre *)(this_))->~CLifeSystemSpoolCentre();
    hamster__cage_detail__FreeCageSlot(eCage,this_);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x39d4b0 void hamster::DeleteSingletonObjectVar<IFelonyManager>
void void_hamster__DeleteSingletonObjectVar_IFelonyManager_(ESingletonType eSingletonType) {
	IFelonyManager *ptr = static_cast<IFelonyManager *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IFelonyManager();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x39d570 void hamster::DeleteSingletonObjectVar<ICopCarAIManager>
void void_hamster__DeleteSingletonObjectVar_ICopCarAIManager_(ESingletonType eSingletonType) {
	ICopCarAIManager *ptr = static_cast<ICopCarAIManager *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~ICopCarAIManager();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3a0438 void hamster::DeleteSingletonObjectVar<CLifeEntityManager>
void void_hamster__DeleteSingletonObjectVar_CLifeEntityManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CLifeEntityManager *p;
	// struct CLifeEntityManager *pPointer;
	// ECageType eCage;
	// struct CLifeEntityManager *ptr;
  CLifeEntityManager *this_;
  ECageType eCage;
  
  this_ = (CLifeEntityManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(this_);
  if (eCage == ECageType_End) {
    if (this_ != (CLifeEntityManager *)0x0) {
      delete ((CLifeEntityManager *)(this_));
    }
  }
  else {
    ((CLifeEntityManager *)(this_))->~CLifeEntityManager();
    hamster__cage_detail__FreeCageSlot(eCage,this_);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3a0a90 void hamster::DeleteSingletonObjectVar<CLifeSystem_AIChaseCoordinator>
void void_hamster__DeleteSingletonObjectVar_CLifeSystem_AIChaseCoordinator_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CLifeSystem_AIChaseCoordinator *p;
	// struct CLifeSystem_AIChaseCoordinator *pPointer;
	// ECageType eCage;
	// struct CLifeSystem_AIChaseCoordinator *ptr;
  CLifeSystem_AIChaseCoordinator *this_;
  ECageType eCage;
  
  this_ = (CLifeSystem_AIChaseCoordinator *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(this_);
  if (eCage == ECageType_End) {
    if (this_ != (CLifeSystem_AIChaseCoordinator *)0x0) {
      delete ((CLifeSystem_AIChaseCoordinator *)(this_));
    }
  }
  else {
    ((CLifeSystem_AIChaseCoordinator *)(this_))->~CLifeSystem_AIChaseCoordinator();
    hamster__cage_detail__FreeCageSlot(eCage,this_);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3a0b38 void hamster::DeleteSingletonObjectVar<CLifeVisuals>
void void_hamster__DeleteSingletonObjectVar_CLifeVisuals_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CLifeVisuals *p;
	// struct CLifeVisuals *pPointer;
	// ECageType eCage;
	// struct CLifeVisuals *ptr;
  CLifeVisuals *ptr;
  ECageType eCage;
  
  ptr = (CLifeVisuals *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((CLifeVisuals *)(ptr));
    }
  }
  else {
    ((CLifeVisuals *)(ptr))->~CLifeVisuals();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3a0bf8 void hamster::DeleteSingletonObjectVar<CCollectableManager>
void void_hamster__DeleteSingletonObjectVar_CCollectableManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CCollectableManager *p;
	// struct CCollectableManager *pPointer;
	// ECageType eCage;
	// struct CCollectableManager *ptr;
  CCollectableManager *ptr;
  ECageType eCage;
  
  ptr = (CCollectableManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((CCollectableManager *)(ptr));
    }
  }
  else {
    ((CCollectableManager *)(ptr))->~CCollectableManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3a0cb8 void hamster::DeleteSingletonObjectVar<CLifeSystemCommentLog>
void void_hamster__DeleteSingletonObjectVar_CLifeSystemCommentLog_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CLifeSystemCommentLog *p;
	// struct CLifeSystemCommentLog *pPointer;
	// ECageType eCage;
	// struct CLifeSystemCommentLog *ptr;
  CLifeSystemCommentLog *ptr;
  ECageType eCage;
  
  ptr = (CLifeSystemCommentLog *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((CLifeSystemCommentLog *)(ptr));
    }
  }
  else {
    ((CLifeSystemCommentLog *)(ptr))->~CLifeSystemCommentLog();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3a0d78 void hamster::DeleteSingletonObjectVar<CCollisionWatchList>
void void_hamster__DeleteSingletonObjectVar_CCollisionWatchList_(ESingletonType eSingletonType) {
	void_hamster__SHamsterDelete deleter;
	deleter(static_cast<CCollisionWatchList *>(_7hamster_g_aSingletons[eSingletonType]));
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3a0db8 void hamster::DeleteSingletonObjectVar<CCountdownClock>
void void_hamster__DeleteSingletonObjectVar_CCountdownClock_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CCountdownClock *p;
	// struct CCountdownClock *pPointer;
	// ECageType eCage;
	// struct CCountdownClock *ptr;
  CCountdownClock *ptr;
  ECageType eCage;
  
  ptr = (CCountdownClock *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    __builtin_delete(ptr);
  }
  else {
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3a0e40 void hamster::DeleteSingletonObjectVar<CTargetManager>
void void_hamster__DeleteSingletonObjectVar_CTargetManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CTargetManager *p;
	// struct CTargetManager *pPointer;
	// ECageType eCage;
	// struct CTargetManager *ptr;
  CTargetManager *this_;
  ECageType eCage;
  
  this_ = (CTargetManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(this_);
  if (eCage == ECageType_End) {
    if (this_ != (CTargetManager *)0x0) {
      delete ((CTargetManager *)(this_));
    }
  }
  else {
    ((CTargetManager *)(this_))->~CTargetManager();
    hamster__cage_detail__FreeCageSlot(eCage,this_);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3a0ee8 void hamster::DeleteSingletonObjectVar<CLifeSystemRandom>
void void_hamster__DeleteSingletonObjectVar_CLifeSystemRandom_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CLifeSystemRandom *p;
	// struct CLifeSystemRandom *pPointer;
	// ECageType eCage;
	// struct CLifeSystemRandom *ptr;
  CLifeSystemRandom *this_;
  ECageType eCage;
  
  this_ = (CLifeSystemRandom *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(this_);
  if (eCage == ECageType_End) {
    if (this_ != (CLifeSystemRandom *)0x0) {
      delete ((CLifeSystemRandom *)(this_));
    }
  }
  else {
    ((CLifeSystemRandom *)(this_))->~CLifeSystemRandom();
    hamster__cage_detail__FreeCageSlot(eCage,this_);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3a0f90 void hamster::DeleteSingletonObjectVar<ISimulation>
void void_hamster__DeleteSingletonObjectVar_ISimulation_(ESingletonType eSingletonType) {
	ISimulation *ptr = static_cast<ISimulation *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~ISimulation();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3a1050 void hamster::DeleteSingletonObjectVar<ISFXServer>
void void_hamster__DeleteSingletonObjectVar_ISFXServer_(ESingletonType eSingletonType) {
	ISFXServer *ptr = static_cast<ISFXServer *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~ISFXServer();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3a8a88 void hamster::DeleteSingletonObjectVar<LifeAcquirableVehicleManagerClass>
void void_hamster__DeleteSingletonObjectVar_LifeAcquirableVehicleManagerClass_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// void *&r;
	// struct LifeAcquirableVehicleManagerClass *p;
	// struct LifeAcquirableVehicleManagerClass *pPointer;
	// ECageType eCage;
	// struct LifeAcquirableVehicleManagerClass *ptr;
  LifeAcquirableVehicleManagerClass *ptr;
  ECageType eCage;
  
  ptr = (LifeAcquirableVehicleManagerClass *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((LifeAcquirableVehicleManagerClass *)(ptr));
    }
  }
  else {
    ((LifeAcquirableVehicleManagerClass *)(ptr))->~LifeAcquirableVehicleManagerClass();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3a95f8 void hamster::DeleteSingletonObjectVar<CFrontendMusic>
void void_hamster__DeleteSingletonObjectVar_CFrontendMusic_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CFrontendMusic *p;
	// struct CFrontendMusic *pPointer;
	// ECageType eCage;
	// struct CFrontendMusic *ptr;
  CFrontendMusic *ptr;
  ECageType eCage;
  
  ptr = (CFrontendMusic *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((CFrontendMusic *)(ptr));
    }
  }
  else {
    ((CFrontendMusic *)(ptr))->~CFrontendMusic();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3a9920 void hamster::DeleteSingletonObjectVar<IState>
void void_hamster__DeleteSingletonObjectVar_IState_(ESingletonType eSingletonType) {
	IState *ptr = static_cast<IState *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IState();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3a99e0 void hamster::DeleteSingletonObjectVar<IGameMenuLink>
void void_hamster__DeleteSingletonObjectVar_IGameMenuLink_(ESingletonType eSingletonType) {
	IGameMenuLink *ptr = static_cast<IGameMenuLink *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IGameMenuLink();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3a9aa0 void hamster::DeleteSingletonObjectVar<CDebugOptions>
void void_hamster__DeleteSingletonObjectVar_CDebugOptions_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CDebugOptions *p;
	// struct CDebugOptions *pPointer;
	// ECageType eCage;
	// struct CDebugOptions *ptr;
  CDebugOptions *ptr;
  ECageType eCage;
  
  ptr = (CDebugOptions *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((CDebugOptions *)(ptr));
    }
  }
  else {
    ((CDebugOptions *)(ptr))->~CDebugOptions();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3a9b60 void hamster::DeleteSingletonObjectVar<IMenuSound>
void void_hamster__DeleteSingletonObjectVar_IMenuSound_(ESingletonType eSingletonType) {
	IMenuSound *ptr = static_cast<IMenuSound *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IMenuSound();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3a9c20 void hamster::DeleteSingletonObjectVar<IMenuScreenLoader>
void void_hamster__DeleteSingletonObjectVar_IMenuScreenLoader_(ESingletonType eSingletonType) {
	IMenuScreenLoader *ptr = static_cast<IMenuScreenLoader *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IMenuScreenLoader();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3a9ce0 void hamster::DeleteSingletonObjectVar<IMenuManager>
void void_hamster__DeleteSingletonObjectVar_IMenuManager_(ESingletonType eSingletonType) {
	IMenuManager *ptr = static_cast<IMenuManager *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IMenuManager();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3a9da0 void hamster::DeleteSingletonObjectVar<ITask>
void void_hamster__DeleteSingletonObjectVar_ITask_(ESingletonType eSingletonType) {
	ITask *ptr = static_cast<ITask *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~ITask();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3a9e60 void hamster::DeleteSingletonObjectVar<IInitialisationData>
void void_hamster__DeleteSingletonObjectVar_IInitialisationData_(ESingletonType eSingletonType) {
	IInitialisationData *ptr = static_cast<IInitialisationData *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IInitialisationData();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3a9f20 void hamster::DeleteSingletonObjectVar<IInputManager_detail>
void void_hamster__DeleteSingletonObjectVar_IInputManager_detail_(ESingletonType eSingletonType) {
	IInputManager_detail *ptr = static_cast<IInputManager_detail *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IInputManager_detail();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3a9fe0 void hamster::DeleteSingletonObjectVar<CProfileSettings>
void void_hamster__DeleteSingletonObjectVar_CProfileSettings_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CProfileSettings *p;
	// struct CProfileSettings *pPointer;
	// ECageType eCage;
	// struct CProfileSettings *ptr;
  CProfileSettings *ptr;
  ECageType eCage;
  
  ptr = (CProfileSettings *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((CProfileSettings *)(ptr));
    }
  }
  else {
    ((CProfileSettings *)(ptr))->~CProfileSettings();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3aa0a0 void hamster::DeleteSingletonObjectVar<CMusicSystem>
void void_hamster__DeleteSingletonObjectVar_CMusicSystem_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CMusicSystem *p;
	// struct CMusicSystem *pPointer;
	// ECageType eCage;
	// struct CMusicSystem *ptr;
  CMusicSystem *this_;
  ECageType eCage;
  
  this_ = (CMusicSystem *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(this_);
  if (eCage == ECageType_End) {
    if (this_ != (CMusicSystem *)0x0) {
      delete ((CMusicSystem *)(this_));
    }
  }
  else {
    ((CMusicSystem *)(this_))->~CMusicSystem();
    hamster__cage_detail__FreeCageSlot(eCage,this_);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3aa148 void hamster::DeleteSingletonObjectVar<CSoundSystem>
void void_hamster__DeleteSingletonObjectVar_CSoundSystem_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CSoundSystem *p;
	// struct CSoundSystem *pPointer;
	// ECageType eCage;
	// struct CSoundSystem *ptr;
  CSoundSystem *this_;
  ECageType eCage;
  
  this_ = (CSoundSystem *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(this_);
  if (eCage == ECageType_End) {
    if (this_ != (CSoundSystem *)0x0) {
      delete ((CSoundSystem *)(this_));
    }
  }
  else {
    ((CSoundSystem *)(this_))->~CSoundSystem();
    hamster__cage_detail__FreeCageSlot(eCage,this_);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3aa1f0 void hamster::DeleteSingletonObjectVar<CLoadingScreen>
void void_hamster__DeleteSingletonObjectVar_CLoadingScreen_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// void *&r;
	// struct CLoadingScreen *p;
	// struct CLoadingScreen *pPointer;
	// ECageType eCage;
	// struct CLoadingScreen *ptr;
  CLoadingScreen *ptr;
  ECageType eCage;
  
  ptr = (CLoadingScreen *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((CLoadingScreen *)(ptr));
    }
  }
  else {
    ((CLoadingScreen *)(ptr))->~CLoadingScreen();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3aa2b0 void hamster::DeleteSingletonObjectVar<IGenericViewport>
void void_hamster__DeleteSingletonObjectVar_IGenericViewport_(ESingletonType eSingletonType) {
	IGenericViewport *ptr = static_cast<IGenericViewport *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IGenericViewport();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3aa370 void hamster::DeleteSingletonObjectVar<CAutoSaveHandler>
void void_hamster__DeleteSingletonObjectVar_CAutoSaveHandler_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CAutoSaveHandler *p;
	// struct CAutoSaveHandler *pPointer;
	// ECageType eCage;
	// struct CAutoSaveHandler *ptr;
  CAutoSaveHandler *ptr;
  ECageType eCage;
  
  ptr = (CAutoSaveHandler *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((CAutoSaveHandler *)(ptr));
    }
  }
  else {
    ((CAutoSaveHandler *)(ptr))->~CAutoSaveHandler();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3aa430 void hamster::DeleteSingletonObjectVar<IAutoSave>
void void_hamster__DeleteSingletonObjectVar_IAutoSave_(ESingletonType eSingletonType) {
	IAutoSave *ptr = static_cast<IAutoSave *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IAutoSave();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3aa4f0 void hamster::DeleteSingletonObjectVar<IMemoryUnit>
void void_hamster__DeleteSingletonObjectVar_IMemoryUnit_(ESingletonType eSingletonType) {
	IMemoryUnit *ptr = static_cast<IMemoryUnit *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IMemoryUnit();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3aa5b0 void hamster::DeleteSingletonObjectVar<CGamepad>
void void_hamster__DeleteSingletonObjectVar_CGamepad_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CGamepad *p;
	// struct CGamepad *pPointer;
	// ECageType eCage;
	// struct CGamepad *ptr;
  CGamepad *this_;
  ECageType eCage;
  
  this_ = (CGamepad *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(this_);
  if (eCage == ECageType_End) {
    if (this_ != (CGamepad *)0x0) {
      delete ((CGamepad *)(this_));
    }
  }
  else {
    ((CGamepad *)(this_))->~CGamepad();
    hamster__cage_detail__FreeCageSlot(eCage,this_);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3aa658 void hamster::DeleteSingletonObjectVar<CGenericStringManager>
void void_hamster__DeleteSingletonObjectVar_CGenericStringManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// void *&r;
	// struct CGenericStringManager *p;
	// struct CGenericStringManager *pPointer;
	// ECageType eCage;
	// struct CGenericStringManager *ptr;
  CGenericStringManager *this_;
  ECageType eCage;
  
  this_ = (CGenericStringManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(this_);
  if (eCage == ECageType_End) {
    if (this_ != (CGenericStringManager *)0x0) {
      delete ((CGenericStringManager *)(this_));
    }
  }
  else {
    ((CGenericStringManager *)(this_))->~CGenericStringManager();
    hamster__cage_detail__FreeCageSlot(eCage,this_);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3aa700 void hamster::DeleteSingletonObjectVar<ITextManager>
void void_hamster__DeleteSingletonObjectVar_ITextManager_(ESingletonType eSingletonType) {
	ITextManager *ptr = static_cast<ITextManager *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~ITextManager();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3aa7c0 void hamster::DeleteSingletonObjectVar<IFontManager>
void void_hamster__DeleteSingletonObjectVar_IFontManager_(ESingletonType eSingletonType) {
	IFontManager *ptr = static_cast<IFontManager *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IFontManager();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3aad40 void hamster::DeleteSingletonObjectVar<IMemoryUnitFlow>
void void_hamster__DeleteSingletonObjectVar_IMemoryUnitFlow_(ESingletonType eSingletonType) {
	IMemoryUnitFlow *ptr = static_cast<IMemoryUnitFlow *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IMemoryUnitFlow();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3ac540 void hamster::DeleteSingletonObjectVar<IMenuMovie>
void void_hamster__DeleteSingletonObjectVar_IMenuMovie_(ESingletonType eSingletonType) {
	IMenuMovie *ptr = static_cast<IMenuMovie *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IMenuMovie();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3b14c8 void hamster::DeleteSingletonObjectVar<CParticleEffectGFXMemoryManager>
void void_hamster__DeleteSingletonObjectVar_CParticleEffectGFXMemoryManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CParticleEffectGFXMemoryManager *p;
	// struct CParticleEffectGFXMemoryManager *pPointer;
	// ECageType eCage;
	// struct CParticleEffectGFXMemoryManager *ptr;
  CParticleEffectGFXMemoryManager *this_;
  ECageType eCage;
  
  this_ = (CParticleEffectGFXMemoryManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(this_);
  if (eCage == ECageType_End) {
    if (this_ != (CParticleEffectGFXMemoryManager *)0x0) {
      delete ((CParticleEffectGFXMemoryManager *)(this_));
    }
  }
  else {
    ((CParticleEffectGFXMemoryManager *)(this_))->~CParticleEffectGFXMemoryManager();
    hamster__cage_detail__FreeCageSlot(eCage,this_);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3b1850 void hamster::DeleteSingletonObjectVar<AIPedestrianManager>
void void_hamster__DeleteSingletonObjectVar_AIPedestrianManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct AIPedestrianManager *p;
	// struct AIPedestrianManager *pPointer;
	// ECageType eCage;
	// struct AIPedestrianManager *ptr;
  AIPedestrianManager *ptr;
  ECageType eCage;
  
  ptr = (AIPedestrianManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((AIPedestrianManager *)(ptr));
    }
  }
  else {
    ((AIPedestrianManager *)(ptr))->~AIPedestrianManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3b1910 void hamster::DeleteSingletonObjectVar<AITrafficlightSingletonClass>
void void_hamster__DeleteSingletonObjectVar_AITrafficlightSingletonClass_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct AITrafficlightSingletonClass *p;
	// struct AITrafficlightSingletonClass *pPointer;
	// ECageType eCage;
	// struct AITrafficlightSingletonClass *ptr;
  AITrafficlightSingletonClass *ptr;
  ECageType eCage;
  
  ptr = (AITrafficlightSingletonClass *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    __builtin_delete(ptr);
  }
  else {
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3b1998 void hamster::DeleteSingletonObjectVar<CCharacterManager>
void void_hamster__DeleteSingletonObjectVar_CCharacterManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// void *&r;
	// struct CCharacterManager *p;
	// struct CCharacterManager *pPointer;
	// ECageType eCage;
	// struct CCharacterManager *ptr;
  CCharacterManager *ptr;
  ECageType eCage;
  
  ptr = (CCharacterManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((CCharacterManager *)(ptr));
    }
  }
  else {
    ((CCharacterManager *)(ptr))->~CCharacterManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3b1a58 void hamster::DeleteSingletonObjectVar<CCharacterTargetManager>
void void_hamster__DeleteSingletonObjectVar_CCharacterTargetManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CCharacterTargetManager *p;
	// struct CCharacterTargetManager *pPointer;
	// ECageType eCage;
	// struct CCharacterTargetManager *ptr;
  CCharacterTargetManager *this_;
  ECageType eCage;
  
  this_ = (CCharacterTargetManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(this_);
  if (eCage == ECageType_End) {
    if (this_ != (CCharacterTargetManager *)0x0) {
      delete ((CCharacterTargetManager *)(this_));
    }
  }
  else {
    ((CCharacterTargetManager *)(this_))->~CCharacterTargetManager();
    hamster__cage_detail__FreeCageSlot(eCage,this_);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3b1b00 void hamster::DeleteSingletonObjectVar<IWeaponsStore>
void void_hamster__DeleteSingletonObjectVar_IWeaponsStore_(ESingletonType eSingletonType) {
	IWeaponsStore *ptr = static_cast<IWeaponsStore *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IWeaponsStore();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3b1bc0 void hamster::DeleteSingletonObjectVar<CParticleEffectSearchManager>
void void_hamster__DeleteSingletonObjectVar_CParticleEffectSearchManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CParticleEffectSearchManager *p;
	// struct CParticleEffectSearchManager *pPointer;
	// ECageType eCage;
	// struct CParticleEffectSearchManager *ptr;
  CParticleEffectSearchManager *ptr;
  ECageType eCage;
  
  ptr = (CParticleEffectSearchManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((CParticleEffectSearchManager *)(ptr));
    }
  }
  else {
    ((CParticleEffectSearchManager *)(ptr))->~CParticleEffectSearchManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3b1c80 void hamster::DeleteSingletonObjectVar<CTrafficLightManager>
void void_hamster__DeleteSingletonObjectVar_CTrafficLightManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CTrafficLightManager *p;
	// struct CTrafficLightManager *pPointer;
	// ECageType eCage;
	// struct CTrafficLightManager *ptr;
  CTrafficLightManager *ptr;
  ECageType eCage;
  
  ptr = (CTrafficLightManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((CTrafficLightManager *)(ptr));
    }
  }
  else {
    ((CTrafficLightManager *)(ptr))->~CTrafficLightManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3b1d40 void hamster::DeleteSingletonObjectVar<Ikillkillkill>
void void_hamster__DeleteSingletonObjectVar_Ikillkillkill_(ESingletonType eSingletonType) {
	Ikillkillkill *ptr = static_cast<Ikillkillkill *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~Ikillkillkill();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3b1e00 void hamster::DeleteSingletonObjectVar<CTerrainSearch>
void void_hamster__DeleteSingletonObjectVar_CTerrainSearch_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// void *&r;
	// struct CTerrainSearch *p;
	// struct CTerrainSearch *pPointer;
	// ECageType eCage;
	// struct CTerrainSearch *ptr;
  CTerrainSearch *ptr;
  ECageType eCage;
  
  ptr = (CTerrainSearch *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    __builtin_delete(ptr);
  }
  else {
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3b1e88 void hamster::DeleteSingletonObjectVar<StaticInstanceManager>
void void_hamster__DeleteSingletonObjectVar_StaticInstanceManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct StaticInstanceManager *p;
	// struct StaticInstanceManager *pPointer;
	// ECageType eCage;
	// struct StaticInstanceManager *ptr;
  StaticInstanceManager *ptr;
  ECageType eCage;
  
  ptr = (StaticInstanceManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((StaticInstanceManager *)(ptr));
    }
  }
  else {
    ((StaticInstanceManager *)(ptr))->~StaticInstanceManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3b1f48 void hamster::DeleteSingletonObjectVar<AnimatedObjectManager>
void void_hamster__DeleteSingletonObjectVar_AnimatedObjectManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct AnimatedObjectManager *p;
	// struct AnimatedObjectManager *pPointer;
	// ECageType eCage;
	// struct AnimatedObjectManager *ptr;
  AnimatedObjectManager *ptr;
  ECageType eCage;
  
  ptr = (AnimatedObjectManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((AnimatedObjectManager *)(ptr));
    }
  }
  else {
    ((AnimatedObjectManager *)(ptr))->~AnimatedObjectManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3b2008 void hamster::DeleteSingletonObjectVar<FragmentManager>
void void_hamster__DeleteSingletonObjectVar_FragmentManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct void_FragmentManager *p;
	// struct void_FragmentManager *pPointer;
	// ECageType eCage;
	// struct void_FragmentManager *ptr;
  void_FragmentManager *ptr;
  ECageType eCage;
  
  ptr = (void_FragmentManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((void_FragmentManager *)(ptr));
    }
  }
  else {
    ((void_FragmentManager *)(ptr))->~void_FragmentManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3b20c8 void hamster::DeleteSingletonObjectVar<LightingEnvironment>
void void_hamster__DeleteSingletonObjectVar_LightingEnvironment_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct LightingEnvironment *p;
	// struct LightingEnvironment *pPointer;
	// ECageType eCage;
	// struct LightingEnvironment *ptr;
  LightingEnvironment *ptr;
  ECageType eCage;
  
  ptr = (LightingEnvironment *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((LightingEnvironment *)(ptr));
    }
  }
  else {
    ((LightingEnvironment *)(ptr))->~LightingEnvironment();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3b2188 void hamster::DeleteSingletonObjectVar<PropManager>
void void_hamster__DeleteSingletonObjectVar_PropManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct PropManager *p;
	// struct PropManager *pPointer;
	// ECageType eCage;
	// struct PropManager *ptr;
  PropManager *ptr;
  ECageType eCage;
  
  ptr = (PropManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((PropManager *)(ptr));
    }
  }
  else {
    ((PropManager *)(ptr))->~PropManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3b2248 void hamster::DeleteSingletonObjectVar<CWaterManager>
void void_hamster__DeleteSingletonObjectVar_CWaterManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CWaterManager *p;
	// struct CWaterManager *pPointer;
	// ECageType eCage;
	// struct CWaterManager *ptr;
  CWaterManager *ptr;
  ECageType eCage;
  
  ptr = (CWaterManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((CWaterManager *)(ptr));
    }
  }
  else {
    ((CWaterManager *)(ptr))->~CWaterManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3b2308 void hamster::DeleteSingletonObjectVar<CProjectedMeshManager>
void void_hamster__DeleteSingletonObjectVar_CProjectedMeshManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CProjectedMeshManager *p;
	// struct CProjectedMeshManager *pPointer;
	// ECageType eCage;
	// struct CProjectedMeshManager *ptr;
  CProjectedMeshManager *ptr;
  ECageType eCage;
  
  ptr = (CProjectedMeshManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((CProjectedMeshManager *)(ptr));
    }
  }
  else {
    ((CProjectedMeshManager *)(ptr))->~CProjectedMeshManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3b23c8 void hamster::DeleteSingletonObjectVar<MovingObjectManagerClass>
void void_hamster__DeleteSingletonObjectVar_MovingObjectManagerClass_(ESingletonType eSingletonType) {
	void_hamster__SHamsterDelete deleter;
	deleter(static_cast<MovingObjectManagerClass *>(_7hamster_g_aSingletons[eSingletonType]));
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3b2e30 void hamster::DeleteSingletonObjectVar<CObjectSoundManager>
void void_hamster__DeleteSingletonObjectVar_CObjectSoundManager_(ESingletonType eSingletonType) {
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
}

// 0x3b2f48 void hamster::DeleteSingletonObjectVar<CCopSoundManager>
void void_hamster__DeleteSingletonObjectVar_CCopSoundManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CCopSoundManager *p;
	// struct CCopSoundManager *pPointer;
	// ECageType eCage;
	// struct CCopSoundManager *ptr;
  CCopSoundManager *this_;
  ECageType eCage;
  
  this_ = (CCopSoundManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(this_);
  if (eCage == ECageType_End) {
    if (this_ != (CCopSoundManager *)0x0) {
      delete ((CCopSoundManager *)(this_));
    }
  }
  else {
    ((CCopSoundManager *)(this_))->~CCopSoundManager();
    hamster__cage_detail__FreeCageSlot(eCage,this_);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3b2ff0 void hamster::DeleteSingletonObjectVar<CReverbSoundManager>
void void_hamster__DeleteSingletonObjectVar_CReverbSoundManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CReverbSoundManager *p;
	// struct CReverbSoundManager *pPointer;
	// ECageType eCage;
	// struct CReverbSoundManager *ptr;
  CReverbSoundManager *ptr;
  ECageType eCage;
  
  ptr = (CReverbSoundManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    __builtin_delete(ptr);
  }
  else {
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3b3078 void hamster::DeleteSingletonObjectVar<CAmbientSoundManager>
void void_hamster__DeleteSingletonObjectVar_CAmbientSoundManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CAmbientSoundManager *p;
	// struct CAmbientSoundManager *pPointer;
	// ECageType eCage;
	// struct CAmbientSoundManager *ptr;
  CAmbientSoundManager *this_;
  ECageType eCage;
  
  this_ = (CAmbientSoundManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(this_);
  if (eCage == ECageType_End) {
    if (this_ != (CAmbientSoundManager *)0x0) {
      delete ((CAmbientSoundManager *)(this_));
    }
  }
  else {
    ((CAmbientSoundManager *)(this_))->~CAmbientSoundManager();
    hamster__cage_detail__FreeCageSlot(eCage,this_);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3b3120 void hamster::DeleteSingletonObjectVar<CVehicleSoundManager>
void void_hamster__DeleteSingletonObjectVar_CVehicleSoundManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CVehicleSoundManager *p;
	// struct CVehicleSoundManager *pPointer;
	// ECageType eCage;
	// struct CVehicleSoundManager *ptr;
  CVehicleSoundManager *this_;
  ECageType eCage;
  
  this_ = (CVehicleSoundManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(this_);
  if (eCage == ECageType_End) {
    if (this_ != (CVehicleSoundManager *)0x0) {
      delete ((CVehicleSoundManager *)(this_));
    }
  }
  else {
    ((CVehicleSoundManager *)(this_))->~CVehicleSoundManager();
    hamster__cage_detail__FreeCageSlot(eCage,this_);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3b31c8 void hamster::DeleteSingletonObjectVar<CGunSoundManager>
void void_hamster__DeleteSingletonObjectVar_CGunSoundManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CGunSoundManager *p;
	// struct CGunSoundManager *pPointer;
	// ECageType eCage;
	// struct CGunSoundManager *ptr;
  CGunSoundManager *this_;
  ECageType eCage;
  
  this_ = (CGunSoundManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(this_);
  if (eCage == ECageType_End) {
    if (this_ != (CGunSoundManager *)0x0) {
      delete ((CGunSoundManager *)(this_));
    }
  }
  else {
    ((CGunSoundManager *)(this_))->~CGunSoundManager();
    hamster__cage_detail__FreeCageSlot(eCage,this_);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3b3270 void hamster::DeleteSingletonObjectVar<CCharacterSoundManager>
void void_hamster__DeleteSingletonObjectVar_CCharacterSoundManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CCharacterSoundManager *p;
	// struct CCharacterSoundManager *pPointer;
	// ECageType eCage;
	// struct CCharacterSoundManager *ptr;
  CCharacterSoundManager *this_;
  ECageType eCage;
  
  this_ = (CCharacterSoundManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(this_);
  if (eCage == ECageType_End) {
    if (this_ != (CCharacterSoundManager *)0x0) {
      delete ((CCharacterSoundManager *)(this_));
    }
  }
  else {
    ((CCharacterSoundManager *)(this_))->~CCharacterSoundManager();
    hamster__cage_detail__FreeCageSlot(eCage,this_);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3b3318 void hamster::DeleteSingletonObjectVar<CCollisionSoundManager>
void void_hamster__DeleteSingletonObjectVar_CCollisionSoundManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CCollisionSoundManager *p;
	// struct CCollisionSoundManager *pPointer;
	// ECageType eCage;
	// struct CCollisionSoundManager *ptr;
  CCollisionSoundManager *this_;
  ECageType eCage;
  
  this_ = (CCollisionSoundManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(this_);
  if (eCage == ECageType_End) {
    if (this_ != (CCollisionSoundManager *)0x0) {
      delete ((CCollisionSoundManager *)(this_));
    }
  }
  else {
    ((CCollisionSoundManager *)(this_))->~CCollisionSoundManager();
    hamster__cage_detail__FreeCageSlot(eCage,this_);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3b33c0 void hamster::DeleteSingletonObjectVar<CWheelSoundManager>
void void_hamster__DeleteSingletonObjectVar_CWheelSoundManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CWheelSoundManager *p;
	// struct CWheelSoundManager *pPointer;
	// ECageType eCage;
	// struct CWheelSoundManager *ptr;
  CWheelSoundManager *this_;
  ECageType eCage;
  
  this_ = (CWheelSoundManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(this_);
  if (eCage == ECageType_End) {
    if (this_ != (CWheelSoundManager *)0x0) {
      delete ((CWheelSoundManager *)(this_));
    }
  }
  else {
    ((CWheelSoundManager *)(this_))->~CWheelSoundManager();
    hamster__cage_detail__FreeCageSlot(eCage,this_);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3b3468 void hamster::DeleteSingletonObjectVar<IVehicleSoundSpecManager>
void void_hamster__DeleteSingletonObjectVar_IVehicleSoundSpecManager_(ESingletonType eSingletonType) {
	IVehicleSoundSpecManager *ptr = static_cast<IVehicleSoundSpecManager *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IVehicleSoundSpecManager();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3b3528 void hamster::DeleteSingletonObjectVar<CGameMusicManager>
void void_hamster__DeleteSingletonObjectVar_CGameMusicManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CGameMusicManager *p;
	// struct CGameMusicManager *pPointer;
	// ECageType eCage;
	// struct CGameMusicManager *ptr;
  CGameMusicManager *ptr;
  ECageType eCage;
  
  ptr = (CGameMusicManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((CGameMusicManager *)(ptr));
    }
  }
  else {
    ((CGameMusicManager *)(ptr))->~CGameMusicManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3b5c58 void hamster::DeleteSingletonObjectVar<ResidentAreaClass>
void void_hamster__DeleteSingletonObjectVar_ResidentAreaClass_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// void *&r;
	// struct ResidentAreaClass *p;
	// struct ResidentAreaClass *pPointer;
	// ECageType eCage;
	// struct ResidentAreaClass *ptr;
  ResidentAreaClass *this_;
  ECageType eCage;
  
  this_ = (ResidentAreaClass *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(this_);
  if (eCage == ECageType_End) {
    if (this_ != (ResidentAreaClass *)0x0) {
      delete ((ResidentAreaClass *)(this_));
    }
  }
  else {
    ((ResidentAreaClass *)(this_))->~ResidentAreaClass();
    hamster__cage_detail__FreeCageSlot(eCage,this_);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3b6ea0 void hamster::DeleteSingletonObjectVar<VehicleAcquisitionClass>
void void_hamster__DeleteSingletonObjectVar_VehicleAcquisitionClass_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// void *&r;
	// struct VehicleAcquisitionClass *p;
	// struct VehicleAcquisitionClass *pPointer;
	// ECageType eCage;
	// struct VehicleAcquisitionClass *ptr;
  VehicleAcquisitionClass *ptr;
  ECageType eCage;
  
  ptr = (VehicleAcquisitionClass *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((VehicleAcquisitionClass *)(ptr));
    }
  }
  else {
    ((VehicleAcquisitionClass *)(ptr))->~VehicleAcquisitionClass();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3bdfe8 void hamster::DeleteSingletonObjectVar<CLifeEnvironment>
void void_hamster__DeleteSingletonObjectVar_CLifeEnvironment_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CLifeEnvironment *p;
	// struct CLifeEnvironment *pPointer;
	// ECageType eCage;
	// struct CLifeEnvironment *ptr;
  CLifeEnvironment *ptr;
  ECageType eCage;
  
  ptr = (CLifeEnvironment *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((CLifeEnvironment *)(ptr));
    }
  }
  else {
    ((CLifeEnvironment *)(ptr))->~CLifeEnvironment();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3be0a8 void hamster::DeleteSingletonObjectVar<IVehicleManager>
void void_hamster__DeleteSingletonObjectVar_IVehicleManager_(ESingletonType eSingletonType) {
	IVehicleManager *ptr = static_cast<IVehicleManager *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IVehicleManager();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3be168 void hamster::DeleteSingletonObjectVar<IDataManager>
void void_hamster__DeleteSingletonObjectVar_IDataManager_(ESingletonType eSingletonType) {
	IDataManager *ptr = static_cast<IDataManager *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IDataManager();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3be228 void hamster::DeleteSingletonObjectVar<SpoolableResourceManager>
void void_hamster__DeleteSingletonObjectVar_SpoolableResourceManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// void *&r;
	// struct SpoolableResourceManager *p;
	// struct SpoolableResourceManager *pPointer;
	// ECageType eCage;
	// struct SpoolableResourceManager *ptr;
  SpoolableResourceManager *ptr;
  ECageType eCage;
  
  ptr = (SpoolableResourceManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((SpoolableResourceManager *)(ptr));
    }
  }
  else {
    ((SpoolableResourceManager *)(ptr))->~SpoolableResourceManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3be2e8 void hamster::DeleteSingletonObjectVar<CGameTime>
void void_hamster__DeleteSingletonObjectVar_CGameTime_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CGameTime *p;
	// struct CGameTime *pPointer;
	// ECageType eCage;
	// struct CGameTime *ptr;
  CGameTime *ptr;
  ECageType eCage;
  
  ptr = (CGameTime *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    __builtin_delete(ptr);
  }
  else {
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3be370 void hamster::DeleteSingletonObjectVar<IRuntimeModelManager>
void void_hamster__DeleteSingletonObjectVar_IRuntimeModelManager_(ESingletonType eSingletonType) {
	IRuntimeModelManager *ptr = static_cast<IRuntimeModelManager *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IRuntimeModelManager();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3be430 void hamster::DeleteSingletonObjectVar<AttractorManager>
void void_hamster__DeleteSingletonObjectVar_AttractorManager_(ESingletonType eSingletonType) {
	void_hamster__SHamsterDelete deleter;
	deleter(static_cast<AttractorManager *>(_7hamster_g_aSingletons[eSingletonType]));
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3be470 void hamster::DeleteSingletonObjectVar<CLifeEventDataManager>
void void_hamster__DeleteSingletonObjectVar_CLifeEventDataManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CLifeEventDataManager *p;
	// struct CLifeEventDataManager *pPointer;
	// ECageType eCage;
	// struct CLifeEventDataManager *ptr;
  CLifeEventDataManager *ptr;
  ECageType eCage;
  
  ptr = (CLifeEventDataManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((CLifeEventDataManager *)(ptr));
    }
  }
  else {
    ((CLifeEventDataManager *)(ptr))->~CLifeEventDataManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3be530 void hamster::DeleteSingletonObjectVar<IChunkDataCoordinator>
void void_hamster__DeleteSingletonObjectVar_IChunkDataCoordinator_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct IChunkDataCoordinator *p;
	// struct IChunkDataCoordinator *pPointer;
	// ECageType eCage;
	// struct IChunkDataCoordinator *ptr;
  IChunkDataCoordinator *ptr;
  ECageType eCage;
  
  ptr = (IChunkDataCoordinator *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    __builtin_delete(ptr);
  }
  else {
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3be5b8 void hamster::DeleteSingletonObjectVar<CCharacterCategoryManager>
void void_hamster__DeleteSingletonObjectVar_CCharacterCategoryManager_(ESingletonType eSingletonType) {
	CCharacterCategoryManager *ptr = static_cast<CCharacterCategoryManager *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~CCharacterCategoryManager();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3be678 void hamster::DeleteSingletonObjectVar<HAnimSystem>
void void_hamster__DeleteSingletonObjectVar_HAnimSystem_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct HAnimSystem *p;
	// struct HAnimSystem *pPointer;
	// ECageType eCage;
	// struct HAnimSystem *ptr;
  HAnimSystem *this_;
  ECageType eCage;
  
  this_ = (HAnimSystem *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(this_);
  if (eCage == ECageType_End) {
    if (this_ != (HAnimSystem *)0x0) {
      delete ((HAnimSystem *)(this_));
    }
  }
  else {
    ((HAnimSystem *)(this_))->~HAnimSystem();
    hamster__cage_detail__FreeCageSlot(eCage,this_);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3bf8a8 void hamster::DeleteSingletonObjectVar<SpoolManager>
void void_hamster__DeleteSingletonObjectVar_SpoolManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// void *&r;
	// struct SpoolManager *p;
	// struct SpoolManager *pPointer;
	// ECageType eCage;
	// struct SpoolManager *ptr;
  SpoolManager *this_;
  ECageType eCage;
  
  this_ = (SpoolManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(this_);
  if (eCage == ECageType_End) {
    if (this_ != (SpoolManager *)0x0) {
      delete ((SpoolManager *)(this_));
    }
  }
  else {
    ((SpoolManager *)(this_))->~SpoolManager();
    hamster__cage_detail__FreeCageSlot(eCage,this_);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3bf950 void hamster::DeleteSingletonObjectVar<SpoolDataFactory>
void void_hamster__DeleteSingletonObjectVar_SpoolDataFactory_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct SpoolDataFactory *p;
	// struct SpoolDataFactory *pPointer;
	// ECageType eCage;
	// struct SpoolDataFactory *ptr;
  SpoolDataFactory *this_;
  ECageType eCage;
  
  this_ = (SpoolDataFactory *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(this_);
  if (eCage == ECageType_End) {
    if (this_ != (SpoolDataFactory *)0x0) {
      delete ((SpoolDataFactory *)(this_));
    }
  }
  else {
    ((SpoolDataFactory *)(this_))->~SpoolDataFactory();
    hamster__cage_detail__FreeCageSlot(eCage,this_);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3bfd30 void hamster::DeleteSingletonObjectVar<SpooledSoundManager>
void void_hamster__DeleteSingletonObjectVar_SpooledSoundManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct SpooledSoundManager *p;
	// struct SpooledSoundManager *pPointer;
	// ECageType eCage;
	// struct SpooledSoundManager *ptr;
  SpooledSoundManager *ptr;
  ECageType eCage;
  
  ptr = (SpooledSoundManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((SpooledSoundManager *)(ptr));
    }
  }
  else {
    ((SpooledSoundManager *)(ptr))->~SpooledSoundManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3bfdf0 void hamster::DeleteSingletonObjectVar<IChunkDataManager>
void void_hamster__DeleteSingletonObjectVar_IChunkDataManager_(ESingletonType eSingletonType) {
	IChunkDataManager *ptr = static_cast<IChunkDataManager *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IChunkDataManager();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3bfeb0 void hamster::DeleteSingletonObjectVar<CVSCTManager>
void void_hamster__DeleteSingletonObjectVar_CVSCTManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CVSCTManager *p;
	// struct CVSCTManager *pPointer;
	// ECageType eCage;
	// struct CVSCTManager *ptr;
  CVSCTManager *ptr;
  ECageType eCage;
  
  ptr = (CVSCTManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((CVSCTManager *)(ptr));
    }
  }
  else {
    ((CVSCTManager *)(ptr))->~CVSCTManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3bff70 void hamster::DeleteSingletonObjectVar<CVO3Manager>
void void_hamster__DeleteSingletonObjectVar_CVO3Manager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CVO3Manager *p;
	// struct CVO3Manager *pPointer;
	// ECageType eCage;
	// struct CVO3Manager *ptr;
  CVO3Manager *ptr;
  ECageType eCage;
  
  ptr = (CVO3Manager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((CVO3Manager *)(ptr));
    }
  }
  else {
    ((CVO3Manager *)(ptr))->~CVO3Manager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3c0030 void hamster::DeleteSingletonObjectVar<IVehicleSpecificationManager>
void void_hamster__DeleteSingletonObjectVar_IVehicleSpecificationManager_(ESingletonType eSingletonType) {
	IVehicleSpecificationManager *ptr = static_cast<IVehicleSpecificationManager *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IVehicleSpecificationManager();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3c00f0 void hamster::DeleteSingletonObjectVar<InteriorSceneDataReceiver>
void void_hamster__DeleteSingletonObjectVar_InteriorSceneDataReceiver_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct InteriorSceneDataReceiver *p;
	// struct InteriorSceneDataReceiver *pPointer;
	// ECageType eCage;
	// struct InteriorSceneDataReceiver *ptr;
  InteriorSceneDataReceiver *ptr;
  ECageType eCage;
  
  ptr = (InteriorSceneDataReceiver *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((InteriorSceneDataReceiver *)(ptr));
    }
  }
  else {
    ((InteriorSceneDataReceiver *)(ptr))->~InteriorSceneDataReceiver();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3c01b0 void hamster::DeleteSingletonObjectVar<TerrainDataManager>
void void_hamster__DeleteSingletonObjectVar_TerrainDataManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct TerrainDataManager *p;
	// struct TerrainDataManager *pPointer;
	// ECageType eCage;
	// struct TerrainDataManager *ptr;
  TerrainDataManager *ptr;
  ECageType eCage;
  
  ptr = (TerrainDataManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((TerrainDataManager *)(ptr));
    }
  }
  else {
    ((TerrainDataManager *)(ptr))->~TerrainDataManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3c0270 void hamster::DeleteSingletonObjectVar<ICopRoutefindMap>
void void_hamster__DeleteSingletonObjectVar_ICopRoutefindMap_(ESingletonType eSingletonType) {
	ICopRoutefindMap *ptr = static_cast<ICopRoutefindMap *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~ICopRoutefindMap();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3c0330 void hamster::DeleteSingletonObjectVar<IOccluderManager>
void void_hamster__DeleteSingletonObjectVar_IOccluderManager_(ESingletonType eSingletonType) {
	IOccluderManager *ptr = static_cast<IOccluderManager *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IOccluderManager();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3c03f0 void hamster::DeleteSingletonObjectVar<AttractorRegionDataManager>
void void_hamster__DeleteSingletonObjectVar_AttractorRegionDataManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct AttractorRegionDataManager *p;
	// struct AttractorRegionDataManager *pPointer;
	// ECageType eCage;
	// struct AttractorRegionDataManager *ptr;
  AttractorRegionDataManager *ptr;
  ECageType eCage;
  
  ptr = (AttractorRegionDataManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((AttractorRegionDataManager *)(ptr));
    }
  }
  else {
    ((AttractorRegionDataManager *)(ptr))->~AttractorRegionDataManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3c04b0 void hamster::DeleteSingletonObjectVar<ProjectedMeshDataManager>
void void_hamster__DeleteSingletonObjectVar_ProjectedMeshDataManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct ProjectedMeshDataManager *p;
	// struct ProjectedMeshDataManager *pPointer;
	// ECageType eCage;
	// struct ProjectedMeshDataManager *ptr;
  ProjectedMeshDataManager *ptr;
  ECageType eCage;
  
  ptr = (ProjectedMeshDataManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((ProjectedMeshDataManager *)(ptr));
    }
  }
  else {
    ((ProjectedMeshDataManager *)(ptr))->~ProjectedMeshDataManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3c0570 void hamster::DeleteSingletonObjectVar<IRoadData>
void void_hamster__DeleteSingletonObjectVar_IRoadData_(ESingletonType eSingletonType) {
	IRoadData *ptr = static_cast<IRoadData *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IRoadData();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3c0630 void hamster::DeleteSingletonObjectVar<AttractorSuperRegionDataManager>
void void_hamster__DeleteSingletonObjectVar_AttractorSuperRegionDataManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct AttractorSuperRegionDataManager *p;
	// struct AttractorSuperRegionDataManager *pPointer;
	// ECageType eCage;
	// struct AttractorSuperRegionDataManager *ptr;
  AttractorSuperRegionDataManager *ptr;
  ECageType eCage;
  
  ptr = (AttractorSuperRegionDataManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((AttractorSuperRegionDataManager *)(ptr));
    }
  }
  else {
    ((AttractorSuperRegionDataManager *)(ptr))->~AttractorSuperRegionDataManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3c06f0 void hamster::DeleteSingletonObjectVar<SuperRegionPhysicsDataManager>
void void_hamster__DeleteSingletonObjectVar_SuperRegionPhysicsDataManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct SuperRegionPhysicsDataManager *p;
	// struct SuperRegionPhysicsDataManager *pPointer;
	// ECageType eCage;
	// struct SuperRegionPhysicsDataManager *ptr;
  SuperRegionPhysicsDataManager *ptr;
  ECageType eCage;
  
  ptr = (SuperRegionPhysicsDataManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((SuperRegionPhysicsDataManager *)(ptr));
    }
  }
  else {
    ((SuperRegionPhysicsDataManager *)(ptr))->~SuperRegionPhysicsDataManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3c07b0 void hamster::DeleteSingletonObjectVar<RegionPhysicsDataManager>
void void_hamster__DeleteSingletonObjectVar_RegionPhysicsDataManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct RegionPhysicsDataManager *p;
	// struct RegionPhysicsDataManager *pPointer;
	// ECageType eCage;
	// struct RegionPhysicsDataManager *ptr;
  RegionPhysicsDataManager *ptr;
  ECageType eCage;
  
  ptr = (RegionPhysicsDataManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((RegionPhysicsDataManager *)(ptr));
    }
  }
  else {
    ((RegionPhysicsDataManager *)(ptr))->~RegionPhysicsDataManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3c0870 void hamster::DeleteSingletonObjectVar<InstanceDataManager>
void void_hamster__DeleteSingletonObjectVar_InstanceDataManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct InstanceDataManager *p;
	// struct InstanceDataManager *pPointer;
	// ECageType eCage;
	// struct InstanceDataManager *ptr;
  InstanceDataManager *ptr;
  ECageType eCage;
  
  ptr = (InstanceDataManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((InstanceDataManager *)(ptr));
    }
  }
  else {
    ((InstanceDataManager *)(ptr))->~InstanceDataManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3c0930 void hamster::DeleteSingletonObjectVar<PropDataManager>
void void_hamster__DeleteSingletonObjectVar_PropDataManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct PropDataManager *p;
	// struct PropDataManager *pPointer;
	// ECageType eCage;
	// struct PropDataManager *ptr;
  PropDataManager *ptr;
  ECageType eCage;
  
  ptr = (PropDataManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((PropDataManager *)(ptr));
    }
  }
  else {
    ((PropDataManager *)(ptr))->~PropDataManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3c09f0 void hamster::DeleteSingletonObjectVar<AnimatedObjectDataManager>
void void_hamster__DeleteSingletonObjectVar_AnimatedObjectDataManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct AnimatedObjectDataManager *p;
	// struct AnimatedObjectDataManager *pPointer;
	// ECageType eCage;
	// struct AnimatedObjectDataManager *ptr;
  AnimatedObjectDataManager *ptr;
  ECageType eCage;
  
  ptr = (AnimatedObjectDataManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((AnimatedObjectDataManager *)(ptr));
    }
  }
  else {
    ((AnimatedObjectDataManager *)(ptr))->~AnimatedObjectDataManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3c0ab0 void hamster::DeleteSingletonObjectVar<SceneDataReceiver>
void void_hamster__DeleteSingletonObjectVar_SceneDataReceiver_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct SceneDataReceiver *p;
	// struct SceneDataReceiver *pPointer;
	// ECageType eCage;
	// struct SceneDataReceiver *ptr;
  SceneDataReceiver *ptr;
  ECageType eCage;
  
  ptr = (SceneDataReceiver *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((SceneDataReceiver *)(ptr));
    }
  }
  else {
    ((SceneDataReceiver *)(ptr))->~SceneDataReceiver();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3c0b70 void hamster::DeleteSingletonObjectVar<CGadgetHandler>
void void_hamster__DeleteSingletonObjectVar_CGadgetHandler_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CGadgetHandler *p;
	// struct CGadgetHandler *pPointer;
	// ECageType eCage;
	// struct CGadgetHandler *ptr;
  CGadgetHandler *ptr;
  ECageType eCage;
  
  ptr = (CGadgetHandler *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((CGadgetHandler *)(ptr));
    }
  }
  else {
    ((CGadgetHandler *)(ptr))->~CGadgetHandler();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3c0c30 void hamster::DeleteSingletonObjectVar<CWorldObjectReferencing>
void void_hamster__DeleteSingletonObjectVar_CWorldObjectReferencing_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CWorldObjectReferencing *p;
	// struct CWorldObjectReferencing *pPointer;
	// ECageType eCage;
	// struct CWorldObjectReferencing *ptr;
  CWorldObjectReferencing *ptr;
  ECageType eCage;
  
  ptr = (CWorldObjectReferencing *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((CWorldObjectReferencing *)(ptr));
    }
  }
  else {
    ((CWorldObjectReferencing *)(ptr))->~CWorldObjectReferencing();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3c0cf0 void hamster::DeleteSingletonObjectVar<SceneDataManager>
void void_hamster__DeleteSingletonObjectVar_SceneDataManager_(ESingletonType eSingletonType) {
	void_hamster__SHamsterDelete deleter;
	deleter(static_cast<SceneDataManager *>(_7hamster_g_aSingletons[eSingletonType]));
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3c26e8 void hamster::DeleteSingletonObjectVar<CitySpoolLoader>
void void_hamster__DeleteSingletonObjectVar_CitySpoolLoader_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CitySpoolLoader *p;
	// struct CitySpoolLoader *pPointer;
	// ECageType eCage;
	// struct CitySpoolLoader *ptr;
  CitySpoolLoader *this_;
  ECageType eCage;
  
  this_ = (CitySpoolLoader *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(this_);
  if (eCage == ECageType_End) {
    if (this_ != (CitySpoolLoader *)0x0) {
      delete ((CitySpoolLoader *)(this_));
    }
  }
  else {
    ((CitySpoolLoader *)(this_))->~CitySpoolLoader();
    hamster__cage_detail__FreeCageSlot(eCage,this_);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3c6ce0 void hamster::DeleteSingletonObjectVar<CCDPlayer>
void void_hamster__DeleteSingletonObjectVar_CCDPlayer_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CCDPlayer *p;
	// struct CCDPlayer *pPointer;
	// ECageType eCage;
	// struct CCDPlayer *ptr;
  CCDPlayer *ptr;
  ECageType eCage;
  
  ptr = (CCDPlayer *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    __builtin_delete(ptr);
  }
  else {
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3c6d68 void hamster::DeleteSingletonObjectVar<CMusic>
void void_hamster__DeleteSingletonObjectVar_CMusic_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CMusic *p;
	// struct CMusic *pPointer;
	// ECageType eCage;
	// struct CMusic *ptr;
  CMusic *ptr;
  ECageType eCage;
  
  ptr = (CMusic *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((CMusic *)(ptr));
    }
  }
  else {
    ((CMusic *)(ptr))->~CMusic();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3c6e28 void hamster::DeleteSingletonObjectVar<CSound>
void void_hamster__DeleteSingletonObjectVar_CSound_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CSound *p;
	// struct CSound *pPointer;
	// ECageType eCage;
	// struct CSound *ptr;
  CSound *ptr;
  ECageType eCage;
  
  ptr = (CSound *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((CSound *)(ptr));
    }
  }
  else {
    ((CSound *)(ptr))->~CSound();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3c87e0 void hamster::DeleteSingletonObjectVar<CLoop>
void void_hamster__DeleteSingletonObjectVar_CLoop_(ESingletonType eSingletonType) {
	CLoop *ptr = static_cast<CLoop *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	// ~head(): unlink the intrusive time-frame list head from its ring
	link_ITimeFrame_ri__chain__impl__DefaultGroupId_ *head = &ptr->m_timeframes;
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			head->m_prev->m_next = head->m_next;
			head->m_next->m_prev = head->m_prev;
			head->m_next = head;
			head->m_prev = head;
			delete ptr;
		}
	} else {
		head->m_prev->m_next = head->m_next;
		head->m_next->m_prev = head->m_prev;
		head->m_next = head;
		head->m_prev = head;
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3c8d00 void hamster::DeleteSingletonObjectVar<IOSControl>
void void_hamster__DeleteSingletonObjectVar_IOSControl_(ESingletonType eSingletonType) {
	IOSControl *ptr = static_cast<IOSControl *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IOSControl();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3c8dc0 void hamster::DeleteSingletonObjectVar<IStatusText>
void void_hamster__DeleteSingletonObjectVar_IStatusText_(ESingletonType eSingletonType) {
	IStatusText *ptr = static_cast<IStatusText *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IStatusText();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3c8e80 void hamster::DeleteSingletonObjectVar<IUserMenu>
void void_hamster__DeleteSingletonObjectVar_IUserMenu_(ESingletonType eSingletonType) {
	IUserMenu *ptr = static_cast<IUserMenu *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IUserMenu();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3c8f40 void hamster::DeleteSingletonObjectVar<IMouseControl>
void void_hamster__DeleteSingletonObjectVar_IMouseControl_(ESingletonType eSingletonType) {
	IMouseControl *ptr = static_cast<IMouseControl *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IMouseControl();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3c9000 void hamster::DeleteSingletonObjectVar<IInterface>
void void_hamster__DeleteSingletonObjectVar_IInterface_(ESingletonType eSingletonType) {
	IInterface *ptr = static_cast<IInterface *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IInterface();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3c90c0 void hamster::DeleteSingletonObjectVar<IUserCommandProxy>
void void_hamster__DeleteSingletonObjectVar_IUserCommandProxy_(ESingletonType eSingletonType) {
	IUserCommandProxy *ptr = static_cast<IUserCommandProxy *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IUserCommandProxy();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3c9180 void hamster::DeleteSingletonObjectVar<IRendererHandler>
void void_hamster__DeleteSingletonObjectVar_IRendererHandler_(ESingletonType eSingletonType) {
	IRendererHandler *ptr = static_cast<IRendererHandler *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IRendererHandler();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3c9240 void hamster::DeleteSingletonObjectVar<ITaskManager>
void void_hamster__DeleteSingletonObjectVar_ITaskManager_(ESingletonType eSingletonType) {
	ITaskManager *ptr = static_cast<ITaskManager *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~ITaskManager();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3c9300 void hamster::DeleteSingletonObjectVar<IFileSystem>
void void_hamster__DeleteSingletonObjectVar_IFileSystem_(ESingletonType eSingletonType) {
	IFileSystem *ptr = static_cast<IFileSystem *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IFileSystem();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3c93c0 void hamster::DeleteSingletonObjectVar<IGame>
void void_hamster__DeleteSingletonObjectVar_IGame_(ESingletonType eSingletonType) {
	IGame *ptr = static_cast<IGame *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IGame();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3c99f8 void hamster::DeleteSingletonObjectVar<CBinaryKeyFrameAnimationLoader>
void void_hamster__DeleteSingletonObjectVar_CBinaryKeyFrameAnimationLoader_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CBinaryKeyFrameAnimationLoader *p;
	// struct CBinaryKeyFrameAnimationLoader *pPointer;
	// ECageType eCage;
	// struct CBinaryKeyFrameAnimationLoader *ptr;
  CBinaryKeyFrameAnimationLoader *ptr;
  ECageType eCage;
  
  ptr = (CBinaryKeyFrameAnimationLoader *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      __builtin_delete(ptr);
    }
  }
  else {
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3c9a88 void hamster::DeleteSingletonObjectVar<CSkeletonManager>
void void_hamster__DeleteSingletonObjectVar_CSkeletonManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct CSkeletonManager *p;
	// struct CSkeletonManager *pPointer;
	// ECageType eCage;
	// struct CSkeletonManager *ptr;
  CSkeletonManager *ptr;
  ECageType eCage;
  
  ptr = (CSkeletonManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((CSkeletonManager *)(ptr));
    }
  }
  else {
    ((CSkeletonManager *)(ptr))->~CSkeletonManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3c9b48 void hamster::DeleteSingletonObjectVar<CAnimIndexManager>
void void_hamster__DeleteSingletonObjectVar_CAnimIndexManager_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// void *&r;
	// struct CAnimIndexManager *p;
	// struct CAnimIndexManager *pPointer;
	// ECageType eCage;
	// struct CAnimIndexManager *ptr;
  CAnimIndexManager *ptr;
  ECageType eCage;
  
  ptr = (CAnimIndexManager *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((CAnimIndexManager *)(ptr));
    }
  }
  else {
    ((CAnimIndexManager *)(ptr))->~CAnimIndexManager();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3c9c08 void hamster::DeleteSingletonObjectVar<CAnimClipsManager>
void void_hamster__DeleteSingletonObjectVar_CAnimClipsManager_(ESingletonType eSingletonType) {
	CAnimClipsManager *ptr = static_cast<CAnimClipsManager *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~CAnimClipsManager();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3ca8a0 void hamster::DeleteSingletonObjectVar<IFramework>
void void_hamster__DeleteSingletonObjectVar_IFramework_(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type &r;
	// struct IFramework *p;
	// struct IFramework *pPointer;
	// ECageType eCage;
	// struct IFramework *ptr;
  IFramework *ptr;
  ECageType eCage;
  
  ptr = (IFramework *)(_7hamster_g_aSingletons[eSingletonType]);
  eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != 0) {
      delete ((IFramework *)(ptr));
    }
  }
  else {
    ((IFramework *)(ptr))->~IFramework();
    hamster__cage_detail__FreeCageSlot(eCage,ptr);
  }
  _7hamster_g_aSingletons[eSingletonType] = 0;
  return;
}

// 0x3ca960 void hamster::DeleteSingletonObjectVar<ISystemConfig>
void void_hamster__DeleteSingletonObjectVar_ISystemConfig_(ESingletonType eSingletonType) {
	ISystemConfig *ptr = static_cast<ISystemConfig *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~ISystemConfig();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

// 0x3cb808 void hamster::DeleteSingletonObjectVar<IRenderer>
void void_hamster__DeleteSingletonObjectVar_IRenderer_(ESingletonType eSingletonType) {
	IRenderer *ptr = static_cast<IRenderer *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			delete ptr;
		}
	} else {
		ptr->~IRenderer();
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
}

