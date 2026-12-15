// STATUS: PORTED untested: 0x1964d8(Initialise: PS2 null-pointer crash on every random input) | asm-reviewed line by line 2026-12-12: fixed GetOptionalActor literal "Attach_To" -> "Attach To" (asm 0x4320a0)
// bucket: auto   PS2 file: Projects/Driver4/Life/Actors/TestVolume/CLifeActor_TestVolume.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/TestVolume/CLifeActor_TestVolume.cpp
#include "dpl.h"

// 0x1964d8 CLifeActor_TestVolume::Initialise
struct CAutoPtr_ILifeActor_int_ CLifeActor_TestVolume::Initialise(struct CAutoPtr_CLifePropertyStream_int_ piProperties, unsigned int unused1, uint64 uid, struct SLifeDataObjects *pDataObjects) {
	this->m_pOwner.m_pPointer = pDataObjects->m_lifeEventData.m_pPointer;
	this->m_pActorRef.m_pPointer = (struct ILifeActor *)0;
	piProperties.m_pPointer->GetOptionalActor((char *)"Attach To", this->m_pActorRef);
	struct SPrimitiveData primData;
	piProperties.m_pPointer->GetPrimitive((char *)"Primitive", primData);
	struct MAm4 matrix;
	piProperties.m_pPointer->GetMatrix((char *)"Matrix", matrix);
	struct CLifeInstance_Volume *p = (struct CLifeInstance_Volume *)hamster__CreateObject(EFactoryType_LifeInstance_Volume);
	hamster__GetFactoryName(EFactoryType_LifeInstance_Volume);
	p->Initialise(matrix, primData._anon4.fWidth, primData.fHeight, primData.fLength, 0.0f, (uint32)primData.eType, this->m_pActorRef);
	this->m_piZone.m_pPointer = (struct IZoneInstance *)p;
	this->m_UID = uid;
	struct CAutoPtr_ILifeActor_int_ result = {};   // null: GetActor-style out-params leave it unwritten on a miss
	result.m_pPointer = (struct ILifeActor *)this;
	return result;
}

// 0x1965b8 CLifeActor_TestVolume::QueryInterface
struct CAutoPtr_IQueryActorInterface_int_ CLifeActor_TestVolume::QueryInterface(EActorInterface eInterface) {
	struct IZoneInstance *zone = this->m_piZone.m_pPointer;
	struct IQueryActorInterface *result = (struct IQueryActorInterface *)0;
	if (eInterface == EActorInterface_Zone) {
		result = static_cast<struct IQueryActorInterface *>((struct IZone *)zone);
	} else if (eInterface == EActorInterface_GetPosition) {
		result = static_cast<struct IQueryActorInterface *>((struct QueryGameInterface_IGetPosition_ *)zone);
	} else if (eInterface == EActorInterface_MovingObject) {
		result = static_cast<struct IQueryActorInterface *>((struct QueryGameInterface_IMovingObject_ *)zone);
	}
	struct CAutoPtr_IQueryActorInterface_int_ autoPtr;
	autoPtr.m_pPointer = result;
	return autoPtr;
}

// 0x196620 CLifeActor_TestVolume::QueryInterface
struct CAutoPtr_const_IQueryActorInterface_int_ CLifeActor_TestVolume::QueryInterface__c(EActorInterface eInterface) {
	struct IZoneInstance *zone = this->m_piZone.m_pPointer;
	struct IQueryActorInterface *result = (struct IQueryActorInterface *)0;
	if (eInterface == EActorInterface_Zone) {
		result = static_cast<struct IQueryActorInterface *>((struct IZone *)zone);
	} else if (eInterface == EActorInterface_GetPosition) {
		result = static_cast<struct IQueryActorInterface *>((struct QueryGameInterface_IGetPosition_ *)zone);
	} else if (eInterface == EActorInterface_MovingObject) {
		result = static_cast<struct IQueryActorInterface *>((struct QueryGameInterface_IMovingObject_ *)zone);
	}
	struct CAutoPtr_const_IQueryActorInterface_int_ autoPtr;
	autoPtr.m_pPointer = result;
	return autoPtr;
}

// 0x1966c8 CLifeActor_TestVolume::~CLifeActor_TestVolume
CLifeActor_TestVolume::~CLifeActor_TestVolume() {
	void_hamster__SHamsterDelete deleter;
	deleter(this->m_piZone.m_pPointer);
}

// 0x196730 CLifeActor_TestVolume::Create
bool CLifeActor_TestVolume::Create() {
	this->m_piZone.m_pPointer->Create();   // vtable[3]
	this->m_pOwner.m_pPointer->m_debug.AddActorLogMessage(this->m_UID, (char *)"Test Volume", (char *)"Enable");
	return true;
}

// 0x196790 CLifeActor_TestVolume::Delete
void CLifeActor_TestVolume::Delete() {
	this->m_piZone.m_pPointer->Delete();   // vtable[4]
	this->m_pOwner.m_pPointer->m_debug.AddActorLogMessage(this->m_UID, (char *)"Test Volume", (char *)"Disable");
}
