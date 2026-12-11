// STATUS: PORTED untested: 0x1a32a0(PS2 crashed on random inputs; reviewed by hand)
// bucket: auto   PS2 file: Projects/Driver4/Life/FrameWork/ActorFactory.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/FrameWork/ActorFactory.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1a32a0 CLifeActorFactory::CreateActors
void CLifeActorFactory::CreateActors() {
	// locals in the PS2 build (incl. inlined callees):
	// struct raw_data_MissionEditor__SActorDefinitionsHeader_CLifeActorFactory__ActorEntry_ri__fuz_container_failure_policy_ collection;
	// creator_function_return_type p;
	// void *buffer;
	// unsigned int num_bytes;
	// struct ActorEntry *iterator;
	// struct SActorDefinitionsHeader &header;
  int *piVar1;
  ILifeActorCollection *pIVar2;
  ActorEntry *entry;
  raw_data_MissionEditor__SActorDefinitionsHeader_CLifeActorFactory__ActorEntry_ri__fuz_container_failure_policy_
  collection;
  
  pIVar2 = (ILifeActorCollection *)(hamster__CreateObject(EFactoryType_LifeActorCollection));
  hamster__GetFactoryName(EFactoryType_LifeActorCollection);
  piVar1 = (int *)(this->m_pData);
  this->m_pCollection = pIVar2;
  entry = (ActorEntry *)(piVar1 + 1);
                    /* inlined from Z:/SDK/fuz/fuz/container/raw_data.hpp */
                    /* end of inlined section */
  if (entry != (ActorEntry *)(piVar1 + *piVar1 * 4 + 1)) {
    do {
      this->CreateActor(*(entry));
      entry = entry + 1;
    } while (entry != (ActorEntry *)(piVar1 + *piVar1 * 4 + 1));
  }
  return;
}

// 0x1a3348 CLifeActorFactory::InitialiseActors
void CLifeActorFactory::InitialiseActors(struct CLifePropertyStream *pPropertyStream, struct SLifeDataObjects *pDataObjects) {
	// locals in the PS2 build (incl. inlined callees):
	// struct raw_data_MissionEditor__SActorDefinitionsHeader_CLifeActorFactory__ActorEntry_ri__fuz_container_failure_policy_ collection;
	// struct LifeActorIterator iterator;
	// void *buffer;
	// unsigned int num_bytes;
	// uint64 uidHigh;
	// uint64 uid;
	// struct CLifePropertyStream *pToCopy;
	// struct CLifePropertyStream *from;
	// struct CLifePropertyStream *p;
	pPropertyStream->Reset();
	uint8 *data = (uint8 *)this->m_pData;
	LifeActorIterator iterator(CAutoPtr_ILifeActorCollection_int_{this->m_pCollection});
	while (!iterator.IsDone()) {
		if (iterator.GetActor() != nullptr) {
			ActorEntry *e = (ActorEntry *)(data + 4) + iterator.m_uCurrent;
			uint64 uid = ((uint64)(int64_t)e->objectKey[0] << 32) | (uint64)(uint32)e->objectKey[1];
			ILifeActor *actor = iterator.operator->();
			actor->Initialise(CAutoPtr_CLifePropertyStream_int_{pPropertyStream}, e->objectIndex, uid, pDataObjects);
		}
		pPropertyStream->NextObject();
		++iterator;
	}
}

// 0x1a3460 CLifeActorFactory::GetActorFactoryType
EFactoryType CLifeActorFactory::GetActorFactoryType(uint8 nId) {
  switch(nId) {
  case '\0':
  case '\x01':
  case '\x05':
  case '\a':
  case '\v':
  case 'd':
  case 'e':
  case 'f':
  case 'h':
  case 'k':
  case 'l':
  case 'm':
  case 'w':
  case 0xff:
                    /* inlined from
                       z:/Projects/Shared-D4/Include/PC/Tools/MissionEditor/Core_MissionActorTypes.h
                        */
    return EFactoryType_End;
  case '\x02':
    return EFactoryType_LifeActor_Character;
  case '\x03':
    return EFactoryType_LifeActor_Vehicle;
  case '\x04':
    return EFactoryType_LifeActor_TestVolume;
  default:
                    /* end of inlined section */
    return EFactoryType_End;
  case '\b':
    return EFactoryType_LifeActor_SpecialEffect;
  case '\t':
    return EFactoryType_LifeActor_Camera;
  case '\n':
    return EFactoryType_LifeActor_Path;
  case 'g':
                    /* inlined from
                       z:/Projects/Shared-D4/Include/PC/Tools/MissionEditor/MissionActorTypes.h */
    return EFactoryType_LifeActor_Collectable;
  case 'i':
    return EFactoryType_LifeActor_Marker;
  case 'j':
    return EFactoryType_LifeActor_LifeEventLoad;
  case 'n':
    return EFactoryType_LifeActor_OnlineLobby;
  case 'o':
    return EFactoryType_LifeActor_WorldProp;
  case 'p':
    return EFactoryType_LifeActor_Prop;
  case 'q':
    return EFactoryType_LifeActor_Switch;
  case 'r':
    return EFactoryType_LifeActor_Helicopter;
  case 's':
    return EFactoryType_LifeActor_RestartPoint;
  case 't':
    return EFactoryType_LifeActor_Train;
  case 'u':
    return EFactoryType_LifeActor_AmbientAudio;
  case 'v':
    return EFactoryType_LifeActor_Cop;
  case 'x':
    return EFactoryType_LifeActor_NetworkItem;
  }
}

// 0x1a3560 CLifeActorFactory::~CLifeActorFactory
CLifeActorFactory::~CLifeActorFactory() {
  void_hamster__SHamsterDelete aSStack_30 [16];
  
  if (this->m_pCollection != nullptr) {
    aSStack_30[0] = void_hamster__SHamsterDelete();
    (aSStack_30)->operator()(this->m_pCollection);
  }
  return;
}

// 0x1a35b8 CLifeActorFactory::Initialise
void CLifeActorFactory::Initialise(void *pData, size_t length) {
  this->m_pData = pData;
  this->m_DataLength = length;
  this->m_pCollection = nullptr;
  return;
}

// 0x1a35c8 CLifeActorFactory::Release
void CLifeActorFactory::Release() {
	// locals in the PS2 build (incl. inlined callees):
	// struct ILifeActorCollection *piObject;
  void_hamster__SHamsterDelete aSStack_20 [16];
  
  aSStack_20[0] = void_hamster__SHamsterDelete();
  this->m_pData = 0;
  (aSStack_20)->operator()(this->m_pCollection);
  this->m_pCollection = nullptr;
  return;
}

// 0x1a3600 CLifeActorFactory::DeleteActors
void CLifeActorFactory::DeleteActors() {
	// locals in the PS2 build (incl. inlined callees):
	// struct ILifeActorCollection *piObject;
  void_hamster__SHamsterDelete aSStack_20 [16];
  
  aSStack_20[0] = void_hamster__SHamsterDelete();
  (aSStack_20)->operator()(this->m_pCollection);
  this->m_pCollection = nullptr;
  return;
}

// 0x1a3638 CLifeActorFactory::CreateActor
void CLifeActorFactory::CreateActor(struct ActorEntry &entry) {
	// locals in the PS2 build (incl. inlined callees):
	// EFactoryType type;
	// EFactoryType eFactoryType;
	// creator_function_return_type p;
	EFactoryType eFactoryID = this->GetActorFactoryType(entry.type);
	if (eFactoryID == EFactoryType_End) {
		m_pCollection->AddActor(CAutoPtr_ILifeActor_int_{nullptr});
	} else {
		creator_function_return_type pvVar2 = hamster__CreateObject(eFactoryID);
		hamster__GetFactoryName(eFactoryID);
		m_pCollection->AddActor(CAutoPtr_ILifeActor_int_{(ILifeActor *)pvVar2});
	}
}

// 0x1a36d0 CLifeActorFactory::GetActor
struct CAutoPtr_ILifeActor_int_ CLifeActorFactory::GetActor(uint32 index) {
  ILifeActor *pIVar2;
  pIVar2 = (ILifeActor *)(this->m_pCollection)->GetActor(index);
  return CAutoPtr_ILifeActor_int_{(decltype(CAutoPtr_ILifeActor_int_::m_pPointer))(pIVar2)};
}

