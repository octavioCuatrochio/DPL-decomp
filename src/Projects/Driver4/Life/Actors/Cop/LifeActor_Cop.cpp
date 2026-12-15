// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Actors/Cop/LifeActor_Cop.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/Cop/LifeActor_Cop.cpp
#include "dpl.h"

// 0x19b840 CLifeActor_Cop::Create
bool CLifeActor_Cop::Create() {
	IFelonyManager *felony = (IFelonyManager *)_7hamster_g_aSingletons[ESingletonType_FelonyManager];
	float row2[4];
	memcpy(row2, &this->m_matrix.m_Matrix.col[2], sizeof(row2));
	MAreal heading = maATan2(row2[0], row2[2]);
	MAv4 *pos = (MAv4 *)&this->m_matrix.m_Matrix.col[3];
	int copType = this->m_copType;
	if (copType == 2 || copType == 3) {
		felony->CreatePatrolVehicleUnit(*pos, heading, true, false, (AIFelonySystemPatrolCarTypeEnum)0);
	} else if (copType == 1) {
		felony->CreatePatrolCharacterOnFoot(*pos, heading, (AIFelonySystemPatrolCarTypeEnum)0);
	}
	this->m_pOwner.m_pPointer->m_debug.AddActorLogMessage(this->m_uid, (char *)"City Cop", (char *)"Enable");
	return true;
}

// 0x19b970 CLifeActor_Cop::Initialise
struct CAutoPtr_ILifeActor_int_ CLifeActor_Cop::Initialise(struct CAutoPtr_CLifePropertyStream_int_ propertyStream, unsigned int unused1, uint64 uid, struct SLifeDataObjects *pDataObjects) {
	this->m_uid = uid;
	this->m_pOwner.m_pPointer = pDataObjects->m_lifeEventData.m_pPointer;
	propertyStream.m_pPointer->GetMatrix((char *)"Matrix", this->m_matrix);
	propertyStream.m_pPointer->GetEnum((char *)"Cop Type", this->m_copType);
	int flags = 0;
	propertyStream.m_pPointer->GetFlags((char *)"Flags", flags);
	if ((flags & 1) != 0) {
		this->Create();
	}
	struct CAutoPtr_ILifeActor_int_ result = {};   // null: GetActor-style out-params leave it unwritten on a miss
	result.m_pPointer = (struct ILifeActor *)this;
	return result;
}

// 0x19ba10 CLifeActor_Cop::Delete
void CLifeActor_Cop::Delete() {
	this->m_pOwner.m_pPointer->m_debug.AddActorLogMessage(this->m_uid, (char *)"City Cop", (char *)"Disable");
}

// 0x19ba48 CLifeActor_Cop::QueryInterface
struct CAutoPtr_IQueryActorInterface_int_ CLifeActor_Cop::QueryInterface(EActorInterface unused0) {
	struct CAutoPtr_IQueryActorInterface_int_ result;
	result.m_pPointer = (struct IQueryActorInterface *)0;
	return result;
}

// 0x19ba50 CLifeActor_Cop::QueryInterface
struct CAutoPtr_const_IQueryActorInterface_int_ CLifeActor_Cop::QueryInterface__c(EActorInterface unused0) {
	struct CAutoPtr_const_IQueryActorInterface_int_ result;
	result.m_pPointer = (struct IQueryActorInterface *)0;
	return result;
}
