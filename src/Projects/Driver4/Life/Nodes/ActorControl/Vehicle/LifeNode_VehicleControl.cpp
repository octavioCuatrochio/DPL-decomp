// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/ActorControl/Vehicle/LifeNode_VehicleControl.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ActorControl/Vehicle/LifeNode_VehicleControl.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c5e48 CLifeNode_VehicleControl::OnInitialise
void CLifeNode_VehicleControl::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ actor;
	// int flags;
	// struct ILifeActor *p;
		CAutoPtr_ILifeActor_int_ actor = {nullptr};
	int flags = 0;
	CLifePropertyStream *ps = propertiesStream.m_pPointer;
	if (ps->GetActor((char *)"Vehicle", actor)) {
		this->m_pVehicleActor.m_pPointer = static_cast<CLifeActor_Vehicle *>(actor.m_pPointer);
	} else {
		this->m_pVehicleActor.m_pPointer = nullptr;
	}
	ps->GetEnum((char *)"Activity", this->m_activity);
	ps->GetEnum((char *)"Door", this->m_door);
	ps->GetFlags((char *)"Flags", flags);
	this->m_bPlayerVehicle = (flags >> 4) & 1;
}

// 0x1c5ee8 CLifeNode_VehicleControl::OnEnable
void CLifeNode_VehicleControl::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IVehicle_int_ pVehicle;
	// struct CAutoPtr_CLifeInstance_Vehicle_int_ pVehicleInstance;
		if (!this->IsEnabled()) {
		CLifeSystem *lifeSystem = (CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem];
		CAutoPtr_IVehicle_int_ pVehicle = {nullptr};
		CAutoPtr_ILifeInstance_Vehicle_int_ pInstance = {nullptr};
		if (this->m_bPlayerVehicle == false) {
			CLifeActor_Vehicle *vehicleActor = this->m_pVehicleActor.m_pPointer;
			pInstance = CAutoPtr_ILifeInstance_Vehicle_int_{vehicleActor->m_piVehicleInstance.m_pPointer};
			if (pInstance.m_pPointer == nullptr) {
				pVehicle = vehicleActor->IVehiclePtr();
			}
		} else {
			CAutoPtr_ILifeActor_int_ playerActor = lifeSystem->GetPlayerActor();
			pInstance = static_cast<CLifeActor_Character *>(playerActor.m_pPointer)->instanceVehiclePtr();
			if (pInstance.m_pPointer == nullptr) {
				ICharacter *playerCharacter = lifeSystem->GetPlayerCharacter();
				pVehicle = playerCharacter->GetVehicle();
			}
		}
		if (pInstance.m_pPointer == nullptr) {
			if (pVehicle.m_pPointer != nullptr) {
				this->ApplyToVehicle(pVehicle);
			}
			enabled = false;
		} else {
			CAutoPtr_CLifeInstance_Vehicle_int_ inst = {static_cast<CLifeInstance_Vehicle *>(pInstance.m_pPointer)};
			this->ApplyToInstance(inst);
			enabled = false;
		}
		wireToFire = eWire_Success;
	}
}

// 0x1c5ff8 CLifeNode_VehicleControl::ApplyToVehicle
void CLifeNode_VehicleControl::ApplyToVehicle(struct CAutoPtr_IVehicle_int_ pVehicle) {
	// locals in the PS2 build (incl. inlined callees):
	sVehicleMessage msg;
		IVehicle *veh = pVehicle.m_pPointer;
	if (veh == nullptr) {
		return;
	}
	switch (this->m_activity) {
	case 1:
		veh->SetPhysicsState(eInfiniteMass);
		break;
	case 2:
		veh->SetPhysicsState(eDynamic);
		break;
	case 3:
		veh->ForceBreakdown();
		break;
	case 6:
		msg.msgid = eMsgBulletProofGlassOff;
		veh->SendVehicleMessage(msg);
		break;
	case 7:
		msg.msgid = eMsgBulletProofGlassOn;
		veh->SendVehicleMessage(msg);
		break;
	case 8:
		veh->ActivateLamp(PST_LSIRENLIGHT1, true, true);
		veh->ActivateLamp(PST_LSIRENLIGHT2, true, true);
		veh->ActivateLamp(PST_RSIRENLIGHT1, true, true);
		veh->ActivateLamp(PST_RSIRENLIGHT2, true, true);
		break;
	case 9:
		veh->ActivateLamp(PST_LSIRENLIGHT1, false, false);
		veh->ActivateLamp(PST_LSIRENLIGHT2, false, false);
		veh->ActivateLamp(PST_RSIRENLIGHT1, false, false);
		veh->ActivateLamp(PST_RSIRENLIGHT2, false, false);
		break;
	case 0xc:
		veh->Kaboom();
		break;
	case 0xd:
		veh->SetPhysicsPriority((eVehiclePriority)eVehicleControlAIPhysicsActor);
		veh->SetRenderingPriority((eVehiclePriority)eVehicleControlAIPhysicsActor);
		break;
	case 0xe:
		veh->SetPhysicsPriority((eVehiclePriority)eVehicleControlCivAIBeached);
		veh->SetRenderingPriority((eVehiclePriority)eVehicleControlCivAIBeached);
		break;
	case 0xf:
		veh->InvincibleTyres(true);
		break;
	case 0x10:
		veh->InvincibleTyres(false);
		break;
	default:
		break;
	}
}

// 0x1c6288 CLifeNode_VehicleControl::ApplyToInstance
void CLifeNode_VehicleControl::ApplyToInstance(struct CAutoPtr_CLifeInstance_Vehicle_int_ pVehicle) {
	// locals in the PS2 build (incl. inlined callees):
	CAutoPtr_IVehicle_int_ pActualVehicle;
	sVehicleMessage msg;
		CLifeInstance_Vehicle *inst = pVehicle.m_pPointer;
	pActualVehicle = inst->IVehiclePtr();
	if (inst == nullptr) {
		return;
	}
	IVehicle *veh = pActualVehicle.m_pPointer;
	switch (this->m_activity) {
	case 1:
		inst->SetPhysicsState(eInfiniteMass);
		break;
	case 2:
		inst->SetPhysicsState(eDynamic);
		break;
	case 3:
		if (veh != nullptr) {
			veh->ForceBreakdown();
		}
		break;
	case 4:
		inst->SetStealable(false);
		break;
	case 5:
		inst->SetStealable(true);
		break;
	case 6:
		msg.msgid = eMsgBulletProofGlassOff;
		inst->SendVehicleMessage(msg);
		break;
	case 7:
		msg.msgid = eMsgBulletProofGlassOn;
		inst->SendVehicleMessage(msg);
		break;
	case 8:
		if (veh != nullptr) {
			veh->ActivateLamp(PST_LSIRENLIGHT1, true, true);
			veh->ActivateLamp(PST_LSIRENLIGHT2, true, true);
			veh->ActivateLamp(PST_RSIRENLIGHT1, true, true);
			veh->ActivateLamp(PST_RSIRENLIGHT2, true, true);
		}
		break;
	case 9:
		if (veh != nullptr) {
			veh->ActivateLamp(PST_LSIRENLIGHT1, false, false);
			veh->ActivateLamp(PST_LSIRENLIGHT2, false, false);
			veh->ActivateLamp(PST_RSIRENLIGHT1, false, false);
			veh->ActivateLamp(PST_RSIRENLIGHT2, false, false);
		}
		break;
	case 0xc:
		if (veh != nullptr) {
			veh->Kaboom();
		}
		break;
	case 0xd:
		inst->SetPhysicsPriority(eVehicleControlAIPhysicsActor);
		break;
	case 0xe:
		inst->SetPhysicsPriority(eVehicleControlCivAIBeached);
		break;
	case 0xf:
		inst->SetInvincibleTyres(true);
		break;
	case 0x10:
		inst->SetInvincibleTyres(false);
		break;
	default:
		break;
	}
}

// 0x1c6590 CLifeNode_VehicleControl::OnDisable
void CLifeNode_VehicleControl::OnDisable() {
  return;
}

