// STATUS: PORTED untested: 0x1ca930(PS2 crashed on every random input; reviewed twice against asm)
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/Environment/DestroyCivilianTraffic/LifeNode_DestroyCivilianTraffic.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Environment/DestroyCivilianTraffic/LifeNode_DestroyCivilianTraffic.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1ca930 CLifeNode_DestroyCivilianTraffic::OnEnable
void CLifeNode_DestroyCivilianTraffic::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	IFelonyManager *felony = (IFelonyManager *)_7hamster_g_aSingletons[ESingletonType_FelonyManager];
	CLifeSystem *lifeSystem = (CLifeSystem *)_7hamster_g_aSingletons[0xa8];
	if (this->m_pVolume.m_pPointer == nullptr) {
		if (this->m_activity != 3) {
			AIManagerAIVehicleAIManagerCharacterAndDriverDeleteAll(false, true);
			getLifeInstanceManager().RemoveAllUnwanted(false);
			IVehicle *pPlayerVehicle = lifeSystem->GetPlayerCharacter()->GetVehicle().m_pPointer;
			IVehicle *pPlayerEnteringVehicle = lifeSystem->GetPlayerCharacter()->GetEnteringVehicle().m_pPointer;
			bool doDelete = false;
			if (getLifeInstanceManager().GetSoftSaveVehicle().m_pPointer != nullptr) {
				if (getLifeInstanceManager().GetSoftSaveVehicle().m_pPointer != pPlayerVehicle) {
					doDelete = getLifeInstanceManager().GetSoftSaveVehicle().m_pPointer != pPlayerEnteringVehicle;
				}
			}
			if (doDelete) {
				getLifeInstanceManager().DeleteSoftSaveVehicle();
			}
		}
		if (this->m_activity != 2) {
			felony->DeleteAllChaseEntities(E_PATROLCARTYPE_COP);
		}
	} else {
		CAutoPtr_IQueryActorInterface_int_ qMoving = this->m_pVolume.m_pPointer->QueryInterface(EActorInterface_MovingObject);
		// PS2: query result is 4 bytes into the object (the IQueryActorInterface subobject); null stays null.
		QueryGameInterface_IMovingObject_ *testVolume = (qMoving.m_pPointer == nullptr) ? nullptr : static_cast<QueryGameInterface_IMovingObject_ *>(qMoving.m_pPointer);
		MAm4 matrix = static_cast<IMovingObject *>(testVolume)->GetMatrix();
		float radius = static_cast<IMovingObject *>(testVolume)->GetBoundingRadius();
		float height = static_cast<IMovingObject *>(testVolume)->movingObjectHeight();
		float heightTol = height + height;
		if (this->m_activity != 3) {
			float radiusSquared = radius * radius;
			IVehicle *pPlayerVehicle = lifeSystem->GetPlayerCharacter()->GetVehicle().m_pPointer;
			IVehicle *pPlayerEnteringVehicle = lifeSystem->GetPlayerCharacter()->GetEnteringVehicle().m_pPointer;
			AIVector3FloatClass pos;
			pos.m_x = AP_F4(matrix.m_Matrix.col[3])[0];
			pos.m_y = AP_F4(matrix.m_Matrix.col[3])[1];
			pos.m_z = AP_F4(matrix.m_Matrix.col[3])[2];
			AIVehicleAutoPtrClass pVehicles[128];
			unsigned int number = AIManagerAIVehiclesInCylinder(pos, radiusSquared, heightTol, pVehicles, 0x80);
			for (unsigned int i = 0; i < number; i++) {
				bool doDelete = true;
				if (pVehicles[i]->vehicleAutoPtr().m_pPointer != nullptr) {
					doDelete = pVehicles[i]->vehicleAutoPtr().m_pPointer != pPlayerVehicle;
					if (pVehicles[i]->vehicleAutoPtr().m_pPointer == pPlayerEnteringVehicle) {
						doDelete = false;
					}
				}
				if (doDelete) {
					AI__Manager__vehicleDelete(pVehicles[i]);
				}
			}
			MAv4 position;
			memcpy(&position.m_Vector, AP_F4(matrix.m_Matrix.col[3]), 16);
			getLifeInstanceManager().RemoveUnwantedInCylinder(position, radiusSquared, heightTol);
		}
		if (this->m_activity != 2) {
			CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ PatrolVehicleList[5];
			for (int i = 0; i < 5; i++) {
				PatrolVehicleList[i].m_pPointer = nullptr;
			}
			MAv4 position;
			memcpy(&position.m_Vector, AP_F4(matrix.m_Matrix.col[3]), 16);
			uint32 numPatrolVehiclesInVolume = felony->GetNumPatrolVehiclesInVolume(position, radius, PatrolVehicleList, 5, E_PATROLCARTYPE_COP);
			for (uint32 i = 0; i < numPatrolVehiclesInVolume; i++) {
				if (PatrolVehicleList[i].m_pPointer->m_bIsBorrowed == false) {
					felony->DeletePatrolVehicle(PatrolVehicleList[i], E_PATROLCARTYPE_COP);
				}
			}
		}
	}
	enabled = false;
	wireToFire = eWire_Success;
}

// 0x1cae98 CLifeNode_DestroyCivilianTraffic::OnInitialise
void CLifeNode_DestroyCivilianTraffic::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
  this->m_pVolume.m_pPointer = 0;
  ((CLifePropertyStream *)(((propStream)).m_pPointer))->CLifePropertyStream::GetActor((char *)"Volume", *(((CAutoPtr_ILifeActor_int_ *)&this->m_pVolume)))
  ;
  ((CLifePropertyStream *)(((propStream)).m_pPointer))->CLifePropertyStream::GetEnum((char *)"Activity", *(((int *)&this->m_activity)));
  return;
}

// 0x1caef0 CLifeNode_DestroyCivilianTraffic::OnDisable
void CLifeNode_DestroyCivilianTraffic::OnDisable() {
  return;
}

// 0x1caef8 CLifeNode_DestroyCivilianTraffic::OnUpdate
int CLifeNode_DestroyCivilianTraffic::OnUpdate(bool &unused0, eNodeFireWire &unused1) {
	auto *param_2 = &unused0;
	auto *param_3 = &unused1;
  return 0x400;
}

