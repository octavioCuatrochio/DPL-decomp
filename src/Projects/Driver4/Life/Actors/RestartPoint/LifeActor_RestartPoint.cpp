// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Actors/RestartPoint/LifeActor_RestartPoint.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/RestartPoint/LifeActor_RestartPoint.cpp
#include "dpl.h"

// 0x1994e8 CLifeActor_RestartPoint::Initialise
struct CAutoPtr_ILifeActor_int_ CLifeActor_RestartPoint::Initialise(struct CAutoPtr_CLifePropertyStream_int_ propertyStream, unsigned int unused1, uint64 uid, struct SLifeDataObjects *pDataObjects) {
	this->m_uid = uid;
	this->m_pOwner.m_pPointer = pDataObjects->m_lifeEventData.m_pPointer;
	struct MAm4 matrix;
	propertyStream.m_pPointer->GetMatrix((char *)"Matrix", matrix);
	GetLifeProgression().SetLifeEventRestartPoint((EMS_MissionID)pDataObjects->m_fingerprint.m_eventID, matrix);
	struct CAutoPtr_ILifeActor_int_ result = {};   // null: GetActor-style out-params leave it unwritten on a miss
	result.m_pPointer = (struct ILifeActor *)this;
	return result;
}

// 0x199550 CLifeActor_RestartPoint::CreateInstance
struct CAutoPtr_ISpoolableMissionObject_int_ CLifeActor_RestartPoint::CreateInstance() {
	struct CAutoPtr_ISpoolableMissionObject_int_ result;
	result.m_pPointer = (struct ISpoolableMissionObject *)0;
	return result;
}

// 0x199558 CLifeActor_RestartPoint::Create
bool CLifeActor_RestartPoint::Create() {
	this->m_pOwner.m_pPointer->m_debug.AddActorLogMessage(this->m_uid, (char *)"Restart Point", (char *)"Enable");
	return true;
}

// 0x199590 CLifeActor_RestartPoint::Delete
void CLifeActor_RestartPoint::Delete() {
	this->m_pOwner.m_pPointer->m_debug.AddActorLogMessage(this->m_uid, (char *)"Restart Point", (char *)"Disable");
}

// 0x1995c8 CLifeActor_RestartPoint::QueryInterface
struct CAutoPtr_IQueryActorInterface_int_ CLifeActor_RestartPoint::QueryInterface(EActorInterface unused0) {
	struct CAutoPtr_IQueryActorInterface_int_ result;
	result.m_pPointer = (struct IQueryActorInterface *)0;
	return result;
}

// 0x1995d0 CLifeActor_RestartPoint::QueryInterface
struct CAutoPtr_const_IQueryActorInterface_int_ CLifeActor_RestartPoint::QueryInterface__c(EActorInterface unused0) {
	struct CAutoPtr_const_IQueryActorInterface_int_ result;
	result.m_pPointer = (struct IQueryActorInterface *)0;
	return result;
}
