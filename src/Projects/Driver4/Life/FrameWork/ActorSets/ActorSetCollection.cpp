// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Life/FrameWork/ActorSets/ActorSetCollection.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/FrameWork/ActorSets/ActorSetCollection.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1a7438 CActorSetCollection::UpdateState
EStateOfActors CActorSetCollection::UpdateState() {
	unsigned int count = 0;
	CollectionHeader *setList = this->m_pSetList;
	this->m_lastUpdateFrame = ((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame;
	if (setList != nullptr) {
		count = setList->count;
	}
	bool allDead = true;
	for (unsigned int index = 0; index != count; index++) {
		ILifeActor *actor = this->m_pActorFactory.m_pPointer->GetActor(setList[index + 1].count).m_pPointer;
		switch (actor->hamsterFactoryType()) {
		case EFactoryType_LifeActor_Vehicle: {
			actor = this->m_pActorFactory.m_pPointer->GetActor(setList[index + 1].count).m_pPointer;
			IQueryActorInterface *atomInterface = actor->QueryInterface(EActorInterface_Atom).m_pPointer;
			if (atomInterface == nullptr) {
				break;
			}
			ILifeInstance_Vehicle *vehicleInstance = static_cast<ILifeInstance_Vehicle *>(
				static_cast<ILifeAtom_HasCreationData *>(static_cast<ILifeInstance *>(atomInterface)));
			IVehicle *vehicle = vehicleInstance->IVehiclePtr().m_pPointer;
			if (vehicle == nullptr) {
				break;
			}
			bool vehicleDead = false;
			if (allDead) {
				vehicleDead = vehicle->QueryVehicleDeathState() != 0;
			}
			allDead = vehicleDead;
			break;
		}
		case EFactoryType_LifeActor_Character:
			if (allDead) {
				allDead = !IsMemberAlive(index);
			}
			else {
				allDead = false;
			}
			break;
		case EFactoryType_LifeActor_Prop:
		case EFactoryType_LifeActor_WorldProp: {
			actor = this->m_pActorFactory.m_pPointer->GetActor(setList[index + 1].count).m_pPointer;
			bool propSmashed = false;
			if (allDead) {
				propSmashed = static_cast<ILifeActor_Prop *>(actor)->IsSmashed();
			}
			allDead = propSmashed;
			break;
		}
		default:
			break;
		}
	}
	if (allDead) {
		this->m_currentState = EStateOfActors_AllDead;
	}
	else {
		this->m_currentState = EStateOfActors_SomeAlive;
	}
	return this->m_currentState;
}

// 0x1a75f0 CActorSetCollection::GetPositionOfMember
bool CActorSetCollection::GetPositionOfMember(unsigned int index, struct MAv4 &r) {
	CollectionHeader *setList = this->m_pSetList;
	if (setList == nullptr) {
		return false;
	}
	unsigned int gameStepIndex = (unsigned int)((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame;
	ILifeActor *actor = this->m_pActorFactory.m_pPointer->GetActor(setList[index + 1].count).m_pPointer;
	switch (actor->hamsterFactoryType()) {
	case EFactoryType_LifeActor_Vehicle:
		actor = this->m_pActorFactory.m_pPointer->GetActor(setList[index + 1].count).m_pPointer;
		r = static_cast<CLifeActor_Vehicle *>(actor)->position(gameStepIndex);
		break;
	case EFactoryType_LifeActor_Character:
		actor = this->m_pActorFactory.m_pPointer->GetActor(setList[index + 1].count).m_pPointer;
		r = static_cast<CLifeActor_Character *>(actor)->GetTargettablePosition();
		break;
	case EFactoryType_LifeActor_Marker:
		actor = this->m_pActorFactory.m_pPointer->GetActor(setList[index + 1].count).m_pPointer;
		r = static_cast<CLifeActor_Marker *>(actor)->GetPosition();
		break;
	case EFactoryType_LifeActor_Prop:
	case EFactoryType_LifeActor_WorldProp:
		actor = this->m_pActorFactory.m_pPointer->GetActor(setList[index + 1].count).m_pPointer;
		r = static_cast<ILifeActor_Prop *>(actor)->GetPosition();
		break;
	default:
		return false;
	}
	return true;
}

// 0x1a7738 CActorSetCollection::IsMemberAlive
bool CActorSetCollection::IsMemberAlive(unsigned int index) {
	CollectionHeader *setList = this->m_pSetList;
	if (setList == nullptr) {
		return false;
	}
	ILifeActor *actor = this->m_pActorFactory.m_pPointer->GetActor(setList[index + 1].count).m_pPointer;
	switch (actor->hamsterFactoryType()) {
	case EFactoryType_LifeActor_Vehicle: {
		actor = this->m_pActorFactory.m_pPointer->GetActor(setList[index + 1].count).m_pPointer;
		IQueryActorInterface *atomInterface = actor->QueryInterface(EActorInterface_Atom).m_pPointer;
		if (atomInterface == nullptr) {
			return false;
		}
		ILifeInstance_Vehicle *vehicleInstance = static_cast<ILifeInstance_Vehicle *>(
			static_cast<ILifeAtom_HasCreationData *>(static_cast<ILifeInstance *>(atomInterface)));
		IVehicle *vehicle = vehicleInstance->IVehiclePtr().m_pPointer;
		if (vehicle == nullptr) {
			return false;
		}
		return vehicle->QueryVehicleDeathState() == 0;
	}
	case EFactoryType_LifeActor_Character: {
		actor = this->m_pActorFactory.m_pPointer->GetActor(setList[index + 1].count).m_pPointer;
		float health = static_cast<CLifeActor_Character *>(actor)->health();
		return 0.0f < health;
	}
	case EFactoryType_LifeActor_Marker:
		return true;
	case EFactoryType_LifeActor_Prop:
	case EFactoryType_LifeActor_WorldProp: {
		actor = this->m_pActorFactory.m_pPointer->GetActor(setList[index + 1].count).m_pPointer;
		return !static_cast<ILifeActor_Prop *>(actor)->IsSmashed();
	}
	default:
		return false;
	}
}

// 0x1a78b0 CActorSetCollection::CActorSetCollection
CActorSetCollection::CActorSetCollection() {
                    /* end of inlined section */
  this->m_currentState = EStateOfActors_Max;
  this->m_lastUpdateFrame = 0x1e;
  this->m_pSetList = nullptr;
  (this->m_pActorFactory).m_pPointer = nullptr;
}

// 0x1a78d0 CActorSetCollection::CActorSetCollection
CActorSetCollection::CActorSetCollection(struct CollectionHeader *pCollection, struct CAutoPtr_CLifeActorFactory_int_ pFactory) {
  this->m_currentState = EStateOfActors_Max;
  this->m_lastUpdateFrame = 0x1e;
  this->m_pSetList = pCollection;
  (this->m_pActorFactory).m_pPointer = pFactory.m_pPointer;
}

// 0x1a78f0 CActorSetCollection::~CActorSetCollection
CActorSetCollection::~CActorSetCollection() {
  return;
}

// 0x1a7918 CActorSetCollection::Enable
void CActorSetCollection::Enable() {
	// locals in the PS2 build (incl. inlined callees):
	// struct ActorInfo *pActors;
	// uint index;
	// struct CAutoPtr_ILifeActor_int_ pActor;
  CollectionHeader *pSetList;
  CAutoPtr_ILifeActor_int_ actor = {};   // null: GetActor-style out-params leave it unwritten on a miss
  uint32 index;
  CollectionHeader *pCVar3;
  uint uVar4;
  
  pSetList = this->m_pSetList;
  pCVar3 = pSetList + 1;
  if ((pSetList != nullptr) && (uVar4 = 0, pSetList->count != 0)) {
    index = pCVar3->count;
    while( true ) {
      uVar4 = uVar4 + 1;
      pCVar3 = pCVar3 + 1;
      actor = ((CLifeActorFactory *)((this->m_pActorFactory).m_pPointer))->GetActor(index);
      ((actor.m_pPointer))->Create();
      if (this->m_pSetList->count <= uVar4) break;
      index = pCVar3->count;
    }
  }
  return;
}

// 0x1a79a0 CActorSetCollection::Disable
void CActorSetCollection::Disable() {
	CollectionHeader *setList = this->m_pSetList;
	if (setList != nullptr && setList->count != 0) {
		unsigned int i = 0;
		do {
			ILifeActor *actor = this->m_pActorFactory.m_pPointer->GetActor(setList[i + 1].count).m_pPointer;
			i++;
			actor->Delete();
		} while (i < this->m_pSetList->count);
	}
}

// 0x1a7a28 CActorSetCollection::operator[]
struct CAutoPtr_ILifeActor_int_ CActorSetCollection::operator[](unsigned int i) {
	// locals in the PS2 build (incl. inlined callees):
	// struct ActorInfo *pActors;
  CollectionHeader *pCVar1;
  CAutoPtr_ILifeActor_int_ CVar2 = {};   // null: GetActor-style out-params leave it unwritten on a miss
  
  pCVar1 = this->m_pSetList;
  CVar2.m_pPointer = (ILifeActor *)0x0;
  if (pCVar1 != (CollectionHeader *)0x0) {
    if (i < pCVar1->count) {
      CVar2 = ((CLifeActorFactory *)((this->m_pActorFactory).m_pPointer))->CLifeActorFactory::GetActor(pCVar1[i + 1].count);
    }
    else {
      CVar2.m_pPointer = (ILifeActor *)0x0;
    }
  }
  return CAutoPtr_ILifeActor_int_{(decltype(CAutoPtr_ILifeActor_int_::m_pPointer))(CVar2.m_pPointer)};
}

// 0x1a7a78 CActorSetCollection::operator[]
// same signature as 0x1a7a28 (CActorSetCollection::operator[]): GCC emits several copies of ctors/dtors; port it once there.

// 0x1a7ac8 CActorSetCollection::SizeOfSet
int CActorSetCollection::SizeOfSet() {
  if (this->m_pSetList == nullptr) {
    return 0;
  }
  return this->m_pSetList->count;
}

// 0x1a7ae8 CActorSetCollection::GetState
EStateOfActors CActorSetCollection::GetState() {
	if (this->m_pSetList == nullptr) {
		return EStateOfActors_Max;
	}
	CGameTime *gameTime = (CGameTime *)_7hamster_g_aSingletons[0x25];
	unsigned int framesSinceUpdate = (unsigned int)gameTime->m_nGameFrame - this->m_lastUpdateFrame;
	if (framesSinceUpdate < 0x1f && this->m_currentState != EStateOfActors_Max) {
		return this->m_currentState;
	}
	return UpdateState();
}

