// STATUS: PORTED (SetFelony 1/40 trials FAIL: singleton 0x2b garbage object of another class, vtable slot 28 resolves to different callee on PS2 vs port; asm reviewed, matches)
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/ActorControl/Felony/LifeNode_FelonyControl.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ActorControl/Felony/LifeNode_FelonyControl.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c69e8 CLifeNode_FelonyControl::SetFelony
void CLifeNode_FelonyControl::SetFelony() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_QueryGameInterface_IFelonyRegisteredObject__int_ piActorFelony;
	// struct QueryGameInterface_IFelonyRegisteredObject_ *result;
	// struct CAutoPtr_IVehicle_int_ pVehicle;
	QueryGameInterface_IFelonyRegisteredObject_ *felonyObject = nullptr;
	if (this->m_pActor.m_pPointer != nullptr) {
		felonyObject = static_cast<QueryGameInterface_IFelonyRegisteredObject_ *>(this->m_pActor.m_pPointer->QueryInterface(EActorInterface_FelonyRegisteredObject).m_pPointer);
	}
	if (this->m_bUsingPlayerVehicle != false && felonyObject == nullptr) {
		CAutoPtr_IVehicle_int_ pVehicle = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayerCharacter()->GetVehicle();
		if (pVehicle.m_pPointer == nullptr) {
			return;
		}
		CAutoPtr_const_IVehicle_int_ constVehicle;
		constVehicle.m_pPointer = pVehicle.m_pPointer;
		AIFelonySystemFelonyManagerClass *manager = (AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b];
		switch (this->m_activity) {
		case 1: {
			MAreal level = manager->GetVehicleFelonyLevel(constVehicle, this->m_felonyType);
			manager = (AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b];
			manager->SetVehicleFelonyLevel(constVehicle, level + this->m_value, this->m_felonyType);
			break;
		}
		case 2: {
			MAreal level = manager->GetVehicleFelonyLevel(constVehicle, this->m_felonyType);
			manager = (AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b];
			manager->SetVehicleFelonyLevel(constVehicle, level - this->m_value, this->m_felonyType);
			break;
		}
		case 3:
			manager->SetVehicleFelonyLevel(constVehicle, this->m_value, this->m_felonyType);
			break;
		default:
			break;
		}
		return;
	}
	felonyObject = static_cast<QueryGameInterface_IFelonyRegisteredObject_ *>(this->m_pActor.m_pPointer->QueryInterface(EActorInterface_FelonyRegisteredObject).m_pPointer);
	if (felonyObject == nullptr) {
		return;
	}
	IFelonyRegisteredObject *registered = static_cast<IFelonyRegisteredObject *>(felonyObject);
	switch (this->m_activity) {
	case 1:
		registered->AdjustFelony(this->m_value, this->m_felonyType);
		break;
	case 2:
		registered->AdjustFelony(-this->m_value, this->m_felonyType);
		break;
	case 3:
		registered->SetFelony(this->m_value, this->m_felonyType);
		break;
	case 4:
		registered->SetImmune(true, this->m_felonyType);
		break;
	case 5:
		registered->SetImmune(false, this->m_felonyType);
		break;
	default:
		break;
	}
}

// 0x1c6dc0 CLifeNode_FelonyControl::OnInitialise
void CLifeNode_FelonyControl::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
	// locals in the PS2 build (incl. inlined callees):
	int type = 0;
	int flags = 0;
	CLifePropertyStream *stream = propertiesStream.m_pPointer;
	this->m_pActor.m_pPointer = nullptr;
	stream->GetActor((char *)"Actor", this->m_pActor);
	stream->GetEnum((char *)"Type", type);
	stream->GetEnum((char *)"Activity", this->m_activity);
	stream->GetScalar((char *)"Value", this->m_value);
	stream->GetFlags((char *)"Flags", flags);
	this->m_bUsingPlayerVehicle = (flags >> 4) & 1;
	if (type == 1) {
		this->m_felonyType = (AIFelonySystemPatrolCarTypeEnum)0;
	}
	if (type == 2) {
		this->m_felonyType = (AIFelonySystemPatrolCarTypeEnum)1;
	}
}

// 0x1c6e88 CLifeNode_FelonyControl::OnEnable
void CLifeNode_FelonyControl::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
  this->SetFelony();
  enabled = false;
  wireToFire = eWire_Success;
  return;
}

// 0x1c6ec0 CLifeNode_FelonyControl::OnDisable
void CLifeNode_FelonyControl::OnDisable() {
  return;
}

// 0x1c6ec8 CLifeNode_FelonyControl::OnUpdate
int CLifeNode_FelonyControl::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  return 1;
}

