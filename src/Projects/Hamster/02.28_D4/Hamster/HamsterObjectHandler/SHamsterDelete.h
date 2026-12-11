// STATUS: PORTED intended: PC sizes (operator()<SubAnimation>: garbage m_nAdditionalClips > 4 overruns m_AdditionalClips[4] into the next fields, laid out differently on PC); note: operator()<IChunkBuffer> crashes in the mock of the abstract IChunkDataManager (as CChunkBuffer.cpp)
// bucket: auto   PS2 file: Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/SHamsterDelete.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/SHamsterDelete.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x38fd68 void hamster::SHamsterDelete::operator()<AICopCarCoordinatorClass>
void void_hamster__SHamsterDelete::operator()(struct AICopCarCoordinatorClass *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct AICopCarCoordinatorClass *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete pPointer;
    }
  }
  else {
    pPointer->~AICopCarCoordinatorClass();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x38fdd8 void hamster::SHamsterDelete::operator()<AICopCarAIClass>
void void_hamster__SHamsterDelete::operator()(struct AICopCarAIClass *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct AICopCarAIClass *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete pPointer;
    }
  }
  else {
    pPointer->~AICopCarAIClass();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x395358 void hamster::SHamsterDelete::operator()<AIChaseTargetClass>
void void_hamster__SHamsterDelete::operator()(struct AIChaseTargetClass *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct AIChaseTargetClass *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    __builtin_delete(pPointer);
  }
  else {
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x395a00 void hamster::SHamsterDelete::operator()<IVirtualVehicle>
void void_hamster__SHamsterDelete::operator()(struct IVirtualVehicle *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct IVirtualVehicle *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~IVirtualVehicle();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x395a88 void hamster::SHamsterDelete::operator()<AIHelicopterClass>
void void_hamster__SHamsterDelete::operator()(struct AIHelicopterClass *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct AIHelicopterClass *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~AIHelicopterClass();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x395b10 void hamster::SHamsterDelete::operator()<AIChasePursuerClass>
void void_hamster__SHamsterDelete::operator()(struct AIChasePursuerClass *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct AIChasePursuerClass *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    __builtin_delete(pPointer);
  }
  else {
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x395b60 void hamster::SHamsterDelete::operator()<AIFelonySystemPatrolCharacterClass>
void void_hamster__SHamsterDelete::operator()(struct AIFelonySystemPatrolCharacterClass *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct AIFelonySystemPatrolCharacterClass *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete pPointer;
    }
  }
  else {
    pPointer->~AIFelonySystemPatrolCharacterClass();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x395bd0 void hamster::SHamsterDelete::operator()<AIFelonySystemPatrolVehicleClass>
void void_hamster__SHamsterDelete::operator()(struct AIFelonySystemPatrolVehicleClass *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct AIFelonySystemPatrolVehicleClass *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete pPointer;
    }
  }
  else {
    pPointer->~AIFelonySystemPatrolVehicleClass();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x396e20 void hamster::SHamsterDelete::operator()<PersonalityClass>
void void_hamster__SHamsterDelete::operator()(struct PersonalityClass *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct PersonalityClass *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      __builtin_delete(pPointer);
    }
  }
  else {
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x397130 void hamster::SHamsterDelete::operator()<PedestrianClass>
void void_hamster__SHamsterDelete::operator()(struct PedestrianClass *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct PedestrianClass *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~PedestrianClass();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3971f8 void hamster::SHamsterDelete::operator()<PavementPiece>
void void_hamster__SHamsterDelete::operator()(struct PavementPiece *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct PavementPiece *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    __builtin_delete(pPointer);
  }
  else {
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3972c8 void hamster::SHamsterDelete::operator()<ChamferArc>
void void_hamster__SHamsterDelete::operator()(struct ChamferArc *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct ChamferArc *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    __builtin_delete(pPointer);
  }
  else {
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x397318 void hamster::SHamsterDelete::operator()<StraightSection>
void void_hamster__SHamsterDelete::operator()(struct StraightSection *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct StraightSection *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    __builtin_delete(pPointer);
  }
  else {
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x397368 void hamster::SHamsterDelete::operator()<GenericPavementWrapper>
void void_hamster__SHamsterDelete::operator()(struct GenericPavementWrapper *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct GenericPavementWrapper *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      __builtin_delete(pPointer);
    }
  }
  else {
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3985a8 void hamster::SHamsterDelete::operator()<IChunkDataModule>
void void_hamster__SHamsterDelete::operator()(struct IChunkDataModule *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct IChunkDataModule *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~IChunkDataModule();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x398940 void hamster::SHamsterDelete::operator()<IChunkBuffer>
void void_hamster__SHamsterDelete::operator()(struct IChunkBuffer *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct IChunkBuffer *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~IChunkBuffer();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x39c2d8 void hamster::SHamsterDelete::operator()<IFPSCounter>
void void_hamster__SHamsterDelete::operator()(struct IFPSCounter *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct IFPSCounter *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~IFPSCounter();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x39cde0 void hamster::SHamsterDelete::operator()<CLoop>
void void_hamster__SHamsterDelete::operator()(struct CLoop *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct CLoop *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != (CLoop *)0x0) {
      void_ri__chain__unlink_ITimeFrame__ri__chain__impl__DefaultGroupId_(*((link_ITimeFrame_ri__chain__impl__DefaultGroupId_ *)pPointer));
      __builtin_delete(pPointer);
    }
  }
  else {
    void_ri__chain__unlink_ITimeFrame__ri__chain__impl__DefaultGroupId_(*((link_ITimeFrame_ri__chain__impl__DefaultGroupId_ *)pPointer));
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x39f470 void hamster::SHamsterDelete::operator()<IPlayerDriverBehaviour>
void void_hamster__SHamsterDelete::operator()(struct IPlayerDriverBehaviour *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct IPlayerDriverBehaviour *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~IPlayerDriverBehaviour();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x39f9a8 void hamster::SHamsterDelete::operator()<CActiveNodeCollectionManager>
void void_hamster__SHamsterDelete::operator()(struct CActiveNodeCollectionManager *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct CActiveNodeCollectionManager *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete pPointer;
    }
  }
  else {
    pPointer->~CActiveNodeCollectionManager();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x39fa18 void hamster::SHamsterDelete::operator()<CLifeLogic>
void void_hamster__SHamsterDelete::operator()(struct CLifeLogic *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct CLifeLogic *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete pPointer;
    }
  }
  else {
    pPointer->~CLifeLogic();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x39fa88 void hamster::SHamsterDelete::operator()<CActorSets>
void void_hamster__SHamsterDelete::operator()(struct CActorSets *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct CActorSets *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete pPointer;
    }
  }
  else {
    pPointer->~CActorSets();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x39faf8 void hamster::SHamsterDelete::operator()<CLifePropertyStream>
void void_hamster__SHamsterDelete::operator()(struct CLifePropertyStream *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct CLifePropertyStream *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete pPointer;
    }
  }
  else {
    pPointer->~CLifePropertyStream();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x39fb68 void hamster::SHamsterDelete::operator()<CWireCollectionManager>
void void_hamster__SHamsterDelete::operator()(struct CWireCollectionManager *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct CWireCollectionManager *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete pPointer;
    }
  }
  else {
    pPointer->~CWireCollectionManager();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x39fbd8 void hamster::SHamsterDelete::operator()<CLifeNodeFactory>
void void_hamster__SHamsterDelete::operator()(struct CLifeNodeFactory *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct CLifeNodeFactory *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete pPointer;
    }
  }
  else {
    pPointer->~CLifeNodeFactory();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x39fc48 void hamster::SHamsterDelete::operator()<CLifeActorFactory>
void void_hamster__SHamsterDelete::operator()(struct CLifeActorFactory *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct CLifeActorFactory *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete pPointer;
    }
  }
  else {
    pPointer->~CLifeActorFactory();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x39fcb8 void hamster::SHamsterDelete::operator()<CLifeSpooledSoundBankTable>
void void_hamster__SHamsterDelete::operator()(struct CLifeSpooledSoundBankTable *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct CLifeSpooledSoundBankTable *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete pPointer;
    }
  }
  else {
    pPointer->~CLifeSpooledSoundBankTable();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x39fd28 void hamster::SHamsterDelete::operator()<CLifePermanentSoundBankTable>
void void_hamster__SHamsterDelete::operator()(struct CLifePermanentSoundBankTable *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct CLifePermanentSoundBankTable *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete pPointer;
    }
  }
  else {
    pPointer->~CLifePermanentSoundBankTable();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x39fd98 void hamster::SHamsterDelete::operator()<CStringCollection>
void void_hamster__SHamsterDelete::operator()(struct CStringCollection *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct CStringCollection *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete pPointer;
    }
  }
  else {
    pPointer->~CStringCollection();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x39fe08 void hamster::SHamsterDelete::operator()<CScriptCounterCollection>
void void_hamster__SHamsterDelete::operator()(struct CScriptCounterCollection *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct CScriptCounterCollection *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete pPointer;
    }
  }
  else {
    pPointer->~CScriptCounterCollection();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x39fe78 void hamster::SHamsterDelete::operator()<CNetworkDataCollection>
void void_hamster__SHamsterDelete::operator()(struct CNetworkDataCollection *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct CNetworkDataCollection *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete pPointer;
    }
  }
  else {
    pPointer->~CNetworkDataCollection();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3a04e0 void hamster::SHamsterDelete::operator()<CLifeEventData>
void void_hamster__SHamsterDelete::operator()(struct CLifeEventData *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct CLifeEventData *ptr;
  ECageType eCage;

  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~CLifeEventData();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
}

// 0x3a0668 void hamster::SHamsterDelete::operator()<ISpoolableMissionObject>
void void_hamster__SHamsterDelete::operator()(struct ISpoolableMissionObject *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct ISpoolableMissionObject *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~ISpoolableMissionObject();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3a0810 void hamster::SHamsterDelete::operator()<CLifeEventList>
void void_hamster__SHamsterDelete::operator()(struct CLifeEventList *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct CLifeEventList *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    __builtin_delete(pPointer);
  }
  else {
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3a0970 void hamster::SHamsterDelete::operator()<CCollisionWatchList>
void void_hamster__SHamsterDelete::operator()(struct CCollisionWatchList *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct CCollisionWatchList *ptr;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_const_hamster__CAutoPtr_IWatchPhysicsObject_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
  ECageType eCage;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  
  eCage = hamster__FindCageSlot(pPointer);
  pfVar2 = &(pPointer->m_watchTargets).m_end;
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      pfVar1 = (pPointer->m_watchTargets).m_end.next;
      if (pfVar1 != pfVar2) {
        for (pfVar1 = pfVar1->next; pfVar1 != pfVar2; pfVar1 = pfVar1->next) {
        }
      }
      __builtin_delete(pPointer);
    }
  }
  else {
    pfVar1 = (pPointer->m_watchTargets).m_end.next;
    if (pfVar1 != pfVar2) {
      for (pfVar1 = pfVar1->next; pfVar1 != pfVar2; pfVar1 = pfVar1->next) {
      }
    }
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3a12a0 void hamster::SHamsterDelete::operator()<SpoolCentre>
void void_hamster__SHamsterDelete::operator()(struct SpoolCentre *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct SpoolCentre *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete pPointer;
    }
  }
  else {
    pPointer->~SpoolCentre();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3a1358 void hamster::SHamsterDelete::operator()<CDependencyList>
void void_hamster__SHamsterDelete::operator()(struct CDependencyList *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct CDependencyList *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~CDependencyList();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3a1ea8 void hamster::SHamsterDelete::operator()<IZoneInstance>
void void_hamster__SHamsterDelete::operator()(struct IZoneInstance *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct IZoneInstance *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~IZoneInstance();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3a2050 void hamster::SHamsterDelete::operator()<ICamera>
void void_hamster__SHamsterDelete::operator()(struct ICamera *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct ICamera *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~ICamera();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3a3170 void hamster::SHamsterDelete::operator()<ILifePlayer>
void void_hamster__SHamsterDelete::operator()(struct ILifePlayer *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct ILifePlayer *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~ILifePlayer();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3a41f8 void hamster::SHamsterDelete::operator()<ILifeNodeCollection>
void void_hamster__SHamsterDelete::operator()(struct ILifeNodeCollection *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct ILifeNodeCollection *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~ILifeNodeCollection();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3a4600 void hamster::SHamsterDelete::operator()<ILifeActorCollection>
void void_hamster__SHamsterDelete::operator()(struct ILifeActorCollection *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct ILifeActorCollection *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~ILifeActorCollection()
    ;
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3a8610 void hamster::SHamsterDelete::operator()<IPlayerVehicleBehaviour>
void void_hamster__SHamsterDelete::operator()(struct IPlayerVehicleBehaviour *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct IPlayerVehicleBehaviour *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~IPlayerVehicleBehaviour();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3a8c78 void hamster::SHamsterDelete::operator()<AIChaseAntiTargetClass>
void void_hamster__SHamsterDelete::operator()(struct AIChaseAntiTargetClass *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct AIChaseAntiTargetClass *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    __builtin_delete(pPointer);
  }
  else {
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3a8cc8 void hamster::SHamsterDelete::operator()<CLife_AIPursuer>
void void_hamster__SHamsterDelete::operator()(struct CLife_AIPursuer *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct CLife_AIPursuer *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~CLife_AIPursuer();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3a8d50 void hamster::SHamsterDelete::operator()<CLife_AITarget>
void void_hamster__SHamsterDelete::operator()(struct CLife_AITarget *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct CLife_AITarget *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~CLife_AITarget();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3a91d8 void hamster::SHamsterDelete::operator()<CSubtitles>
void void_hamster__SHamsterDelete::operator()(struct CSubtitles *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct CSubtitles *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~CSubtitles();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3a9260 void hamster::SHamsterDelete::operator()<CMovie>
void void_hamster__SHamsterDelete::operator()(struct CMovie *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct CMovie *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~CMovie();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3aa8c8 void hamster::SHamsterDelete::operator()<IMoviePlayer>
void void_hamster__SHamsterDelete::operator()(struct IMoviePlayer *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct IMoviePlayer *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~IMoviePlayer();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3abfe8 void hamster::SHamsterDelete::operator()<IMenuViewer>
void void_hamster__SHamsterDelete::operator()(struct IMenuViewer *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct IMenuViewer *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~IMenuViewer();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3ac070 void hamster::SHamsterDelete::operator()<IMenuGUI>
void void_hamster__SHamsterDelete::operator()(struct IMenuGUI *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct IMenuGUI *ptr;
  ECageType eCage;

  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~IMenuGUI();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
}

// 0x3acac8 void hamster::SHamsterDelete::operator()<CGameOverlay>
void void_hamster__SHamsterDelete::operator()(struct CGameOverlay *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct CGameOverlay *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete pPointer;
    }
  }
  else {
    pPointer->~CGameOverlay();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3acba8 void hamster::SHamsterDelete::operator()<COverheadMap>
void void_hamster__SHamsterDelete::operator()(struct COverheadMap *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct COverheadMap *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~COverheadMap();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3afdd8 void hamster::SHamsterDelete::operator()<IFlareManager>
void void_hamster__SHamsterDelete::operator()(struct IFlareManager *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct IFlareManager *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~IFlareManager();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3b15b0 void hamster::SHamsterDelete::operator()<MovingObjectManagerClass>
void void_hamster__SHamsterDelete::operator()(struct MovingObjectManagerClass *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct MovingObjectManagerClass *ptr;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_MovingObjectManagerElementClass_256_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
  ECageType eCage;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  
  eCage = hamster__FindCageSlot(pPointer);
  pfVar2 = &(pPointer->m_elementList).m_end;
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      pfVar1 = (pPointer->m_elementList).m_end.next;
      if (pfVar1 != pfVar2) {
        for (pfVar1 = pfVar1->next; pfVar1 != pfVar2; pfVar1 = pfVar1->next) {
        }
      }
      __builtin_delete(pPointer);
    }
  }
  else {
    pfVar1 = (pPointer->m_elementList).m_end.next;
    if (pfVar1 != pfVar2) {
      for (pfVar1 = pfVar1->next; pfVar1 != pfVar2; pfVar1 = pfVar1->next) {
      }
    }
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3b4378 void hamster::SHamsterDelete::operator()<HAnimControl>
void void_hamster__SHamsterDelete::operator()(struct HAnimControl *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct HAnimControl *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete pPointer;
    }
  }
  else {
    pPointer->~HAnimControl();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3b5118 void hamster::SHamsterDelete::operator()<CTarget>
void void_hamster__SHamsterDelete::operator()(struct CTarget *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct CTarget *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete pPointer;
    }
  }
  else {
    pPointer->~CTarget();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3b53d8 void hamster::SHamsterDelete::operator()<IWeapon>
void void_hamster__SHamsterDelete::operator()(struct IWeapon *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct IWeapon *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~IWeapon();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3b66e8 void hamster::SHamsterDelete::operator()<IVehicleBehaviour_InputMap>
void void_hamster__SHamsterDelete::operator()(struct IVehicleBehaviour_InputMap *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct IVehicleBehaviour_InputMap *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~IVehicleBehaviour_InputMap();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3b6770 void hamster::SHamsterDelete::operator()<IInputMap>
void void_hamster__SHamsterDelete::operator()(struct IInputMap *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct IInputMap *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~IInputMap();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3bdf00 void hamster::SHamsterDelete::operator()<AttractorManager>
void void_hamster__SHamsterDelete::operator()(struct AttractorManager *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// size_t size;
  ECageType eCage;

  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      // PS2: inlined ~AttractorManager (DynamicMap dtor, then the region arrays have trivial element dtors)
      pPointer->m_dynamic_map.~attractor__DynamicMap();
      ::operator delete(pPointer); // __builtin_delete: no second ~DynamicMap
    }
  }
  else {
    void_hamster__DeleteCageSlotObject_AttractorManager_(pPointer, eCage);
  }
}

// 0x3bfa60 void hamster::SHamsterDelete::operator()<SceneDataManager>
void void_hamster__SHamsterDelete::operator()(struct SceneDataManager *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct SceneDataManager *ptr;
	// size_t size;
  bool bVar1;
  size_t sVar2;
  size_t sVar3;
  ECageType eCage;
  int iVar4;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      sVar2 = (pPointer->m_scene_data).m_size;
      sVar3 = (pPointer->m_observers).m_size;
      if (sVar2 != 0) {
        iVar4 = sVar2 - 2;
        do {
          bVar1 = iVar4 != -1;
          iVar4 = iVar4 + -1;
        } while (bVar1);
      }
      if (sVar3 != 0) {
        iVar4 = sVar3 - 2;
        do {
          bVar1 = iVar4 != -1;
          iVar4 = iVar4 + -1;
        } while (bVar1);
      }
      __builtin_delete(pPointer);
    }
  }
  else {
    sVar2 = (pPointer->m_scene_data).m_size;
    sVar3 = (pPointer->m_observers).m_size;
    if (sVar2 != 0) {
      iVar4 = sVar2 - 2;
      do {
        bVar1 = iVar4 != -1;
        iVar4 = iVar4 + -1;
      } while (bVar1);
    }
    if (sVar3 != 0) {
      iVar4 = sVar3 - 2;
      do {
        bVar1 = iVar4 != -1;
        iVar4 = iVar4 + -1;
      } while (bVar1);
    }
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3c0d58 void hamster::SHamsterDelete::operator()<IChunkBuffer>
// same signature as 0x398940 (void hamster::SHamsterDelete::operator()<IChunkBuffer>): GCC emits several copies of ctors/dtors; port it once there.

// 0x3c2c30 void hamster::SHamsterDelete::operator()<IRegisterInputMap>
void void_hamster__SHamsterDelete::operator()(struct IRegisterInputMap *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct IRegisterInputMap *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~IRegisterInputMap();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3c62d8 void hamster::SHamsterDelete::operator()<SubAnimation>
void void_hamster__SHamsterDelete::operator()(struct SubAnimation *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct SubAnimation *ptr;
	// uint32 i;
  uint8 uVar1;
  ECageType eCage;
  CAdditionalClip *pCVar2;
  uint i;
  CAdditionalClip *pCVar4;
  CAdditionalClip *pCVar5;
  
  eCage = hamster__FindCageSlot(pPointer);
  i = 0;
  if (eCage == ECageType_End) {
    pCVar5 = pPointer->m_AdditionalClips;
    if (pPointer != nullptr) {
      uVar1 = pPointer->m_nAdditionalClips;
      i = 0;
      (pPointer->m_nextSubAnimation).m_pPointer = nullptr;
      (pPointer->m_underlyingSkeleton).m_pPointer = nullptr;
      if (uVar1 != '\0') {
        pCVar4 = pCVar5;
        do {
          pCVar4->m_timeAlpha = -1.0f;
          i = i + 1;
          pCVar4->m_blendAlpha = 0.0f;
          pCVar4->m_op = 2;
          pCVar4->m_clip = nullptr;
          pCVar4 = pCVar4 + 1;
        } while (i < pPointer->m_nAdditionalClips);
      }
      pPointer->m_Clip = nullptr;
      if ((pCVar5 != nullptr) && (pCVar4 = (CAdditionalClip *)&pPointer->m_underlyingSkeleton, pCVar5 != pCVar4)) {
        pCVar2 = pPointer->m_AdditionalClips + 3;
        do {
          pCVar4 = pCVar4 + -1;
          if (pCVar2->m_clip != nullptr) {
            pCVar2->m_timeAlpha = -1.0f;
            pCVar2->m_blendAlpha = 0.0f;
            pCVar2->m_op = 2;
            pCVar2->m_clip = nullptr;
          }
          pCVar2 = pCVar2 + -1;
        } while (pCVar5 != pCVar4);
      }
      __builtin_delete(pPointer);
    }
  }
  else {
    uVar1 = pPointer->m_nAdditionalClips;
    (pPointer->m_nextSubAnimation).m_pPointer = nullptr;
    pCVar5 = pPointer->m_AdditionalClips;
    (pPointer->m_underlyingSkeleton).m_pPointer = nullptr;
    if (uVar1 != '\0') {
      pCVar4 = pCVar5;
      do {
        pCVar4->m_timeAlpha = -1.0f;
        i = i + 1;
        pCVar4->m_blendAlpha = 0.0f;
        pCVar4->m_op = 2;
        pCVar4->m_clip = nullptr;
        pCVar4 = pCVar4 + 1;
      } while (i < pPointer->m_nAdditionalClips);
    }
    pPointer->m_Clip = nullptr;
    if ((pCVar5 != nullptr) && (pCVar4 = (CAdditionalClip *)&pPointer->m_underlyingSkeleton, pCVar5 != pCVar4)) {
      pCVar2 = pPointer->m_AdditionalClips + 3;
      do {
        pCVar4 = pCVar4 + -1;
        if (pCVar2->m_clip != nullptr) {
          pCVar2->m_timeAlpha = -1.0f;
          pCVar2->m_blendAlpha = 0.0f;
          pCVar2->m_op = 2;
          pCVar2->m_clip = nullptr;
        }
        pCVar2 = pCVar2 + -1;
      } while (pCVar5 != pCVar4);
    }
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3c6848 void hamster::SHamsterDelete::operator()<CPropLocatorManager>
void void_hamster__SHamsterDelete::operator()(struct CPropLocatorManager *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct CPropLocatorManager *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~CPropLocatorManager();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3c6b00 void hamster::SHamsterDelete::operator()<IFilePS2>
void void_hamster__SHamsterDelete::operator()(struct IFilePS2 *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct IFilePS2 *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~IFilePS2();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3c7958 void hamster::SHamsterDelete::operator()<IFile>
void void_hamster__SHamsterDelete::operator()(struct IFile *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct IFile *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~IFile();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3c84d0 void hamster::SHamsterDelete::operator()<ITextStrings>
void void_hamster__SHamsterDelete::operator()(struct ITextStrings *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct ITextStrings *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~ITextStrings();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3c8680 void hamster::SHamsterDelete::operator()<IGameFont>
void void_hamster__SHamsterDelete::operator()(struct IGameFont *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct IGameFont *ptr;
  ECageType eCage;

  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~IGameFont();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
}

// 0x3c8bf0 void hamster::SHamsterDelete::operator()<ITaskParam>
void void_hamster__SHamsterDelete::operator()(struct ITaskParam *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct ITaskParam *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~ITaskParam();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3c8c78 void hamster::SHamsterDelete::operator()<ITask>
void void_hamster__SHamsterDelete::operator()(struct ITask *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct ITask *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~ITask();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3c9908 void hamster::SHamsterDelete::operator()<IUserMenu>
void void_hamster__SHamsterDelete::operator()(struct IUserMenu *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct IUserMenu *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~IUserMenu();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3c9f10 void hamster::SHamsterDelete::operator()<IDefineInputMap>
void void_hamster__SHamsterDelete::operator()(struct IDefineInputMap *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct IDefineInputMap *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~IDefineInputMap();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3cb6f8 void hamster::SHamsterDelete::operator()<IRuntimeModelModule>
void void_hamster__SHamsterDelete::operator()(struct IRuntimeModelModule *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct IRuntimeModelModule *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~IRuntimeModelModule();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

// 0x3cb780 void hamster::SHamsterDelete::operator()<IRenderer>
void void_hamster__SHamsterDelete::operator()(struct IRenderer *pPointer) {
	// locals in the PS2 build (incl. inlined callees):
	// ECageType eCage;
	// struct IRenderer *ptr;
  ECageType eCage;
  
  eCage = hamster__FindCageSlot(pPointer);
  if (eCage == ECageType_End) {
    if (pPointer != nullptr) {
      delete (pPointer);
    }
  }
  else {
    (pPointer)->~IRenderer();
    hamster__cage_detail__FreeCageSlot(eCage,pPointer);
  }
  return;
}

