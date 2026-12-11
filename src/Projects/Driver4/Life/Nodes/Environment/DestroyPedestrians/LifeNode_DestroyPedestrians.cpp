// STATUS: PORTED; OnEnable 0x1caf20 hand-reviewed vs asm, passes 397/400 trials; the 3 FAILs call a different virtual on garbage m_pVolume objects whose type is a CLifeInstance_Vehicle (vtable slot layout differs PS2 vs PC: tester gap)
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/Environment/DestroyPedestrians/LifeNode_DestroyPedestrians.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Environment/DestroyPedestrians/LifeNode_DestroyPedestrians.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>

// 0x1caf20 CLifeNode_DestroyPedestrians::OnEnable
void CLifeNode_DestroyPedestrians::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_QueryGameInterface_IMovingObject__int_ testVolumeMovingObjectPtr;
	// struct MAm4 matrix;
	// MAreal radius;
	// struct CAutoPtr_PedestrianClass_int_ pedestrians[128];
	// uint8 number;
	// struct QueryGameInterface_IMovingObject_ *result;
	// uint8 i;
	// struct ICharacter *mpiChar;
	AIPedestrianManager *pedestrianManager = (AIPedestrianManager *)_7hamster_g_aSingletons[0x26];
	ILifeActor *volume = this->m_pVolume.m_pPointer;
	if (volume == nullptr) {
		pedestrianManager->RemoveAllPedestrians();
		enabled = false;
	} else {
		CAutoPtr_IQueryActorInterface_int_ query = volume->QueryInterface(EActorInterface_MovingObject);
		QueryGameInterface_IMovingObject_ *moving = (query.m_pPointer == nullptr) ? nullptr : static_cast<QueryGameInterface_IMovingObject_ *>(query.m_pPointer);
		MAm4 matrix = static_cast<IMovingObject *>(moving)->GetMatrix();
		float radius = static_cast<IMovingObject *>(moving)->GetBoundingRadius();
		CAutoPtr_PedestrianClass_int_ pedestrians[128];
		for (int i = 0; i < 128; ++i) pedestrians[i].m_pPointer = nullptr;
		MAv4 position;
		memcpy(&position, &matrix.m_Matrix.col[3], sizeof(position));
		uint8 number = pedestrianManager->GetXNearestPedestrians(position, pedestrians, 0x80, radius * radius);
		if ((long)(char)number == 0) {
			enabled = false;
		} else {
			uint8 i = 0;
			do {
				if (!pedestrianManager->requestDeletion(pedestrians[i])) {
					ICharacter *mpiChar = pedestrians[i].m_pPointer->m_pCCharacter.m_pPointer;
					AIManagerCharacterDelete(mpiChar);
				}
				i = (uint8)(i + 1);
			} while (i < number);
			enabled = false;
		}
	}
	wireToFire = eWire_Success;
}

// 0x1cb1c0 CLifeNode_DestroyPedestrians::OnInitialise
void CLifeNode_DestroyPedestrians::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
  this->m_pVolume.m_pPointer = 0;
  ((CLifePropertyStream *)(((propStream)).m_pPointer))->CLifePropertyStream::GetActor((char *)"Volume", *(((CAutoPtr_ILifeActor_int_ *)&this->m_pVolume)))
  ;
  return;
}

// 0x1cb1f0 CLifeNode_DestroyPedestrians::OnDisable
void CLifeNode_DestroyPedestrians::OnDisable() {
  return;
}

// 0x1cb1f8 CLifeNode_DestroyPedestrians::OnUpdate
int CLifeNode_DestroyPedestrians::OnUpdate(bool &unused0, eNodeFireWire &unused1) {
	auto *param_2 = &unused0;
	auto *param_3 = &unused1;
  return 0x400;
}

