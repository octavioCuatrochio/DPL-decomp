// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/Vehicle/Ai/Convoy/LifeNode_VehicleAiConvoy.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Vehicle/Ai/Convoy/LifeNode_VehicleAiConvoy.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1b95a8 CLifeNode_VehicleAiConvoy::OnInitialise
void CLifeNode_VehicleAiConvoy::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// int flags;
	// int i;
	for (int i = 0; i < 5; i++) {
		m_pursuer[i].m_pPointer = nullptr;
		m_target[i].m_pPointer = nullptr;
		m_pChaser[i].m_pPointer = nullptr;
	}
	CLifePropertyStream *stream = propertiesStream.m_pPointer;
	int flags;
	stream->GetActor((char *)"Chaser 01", m_pChaser[0]);
	stream->GetActor((char *)"Chaser 02", m_pChaser[1]);
	stream->GetActor((char *)"Chaser 03", m_pChaser[2]);
	stream->GetActor((char *)"Chaser 04", m_pChaser[3]);
	stream->GetActor((char *)"Chaser 05", m_pChaser[4]);
	stream->GetActor((char *)"Target", m_pTargetActor);
	stream->GetScalar((char *)"Speed", m_speed);
	stream->GetScalar((char *)"Trigger Radius", m_triggerRadius);
	stream->GetScalar((char *)"Acceleration", m_acceleration);
	stream->GetScalar((char *)"Traction", m_traction);
	stream->GetScalar((char *)"Hand of Tom", m_handOfTom);
	stream->GetFlags((char *)"Flags", flags);
	m_bUseHandbrakeToStop = (flags >> 0x11) & 1;
	m_bIgnoreMajorRoads = (flags >> 0x14) & 1;
	m_bIgnoreMinorRoads = (flags >> 0x15) & 1;
	m_bIgnoreOneWarWrongWay = (flags >> 0x16) & 1;
	m_bIgnoreFootPaths = (flags >> 0x17) & 1;
	m_bIgnoreLanelessRoads = (flags >> 0x18) & 1;
	m_bStopAtTarget = (flags >> 0x10) & 1;
}

// 0x1b9750 CLifeNode_VehicleAiConvoy::OnEnable
void CLifeNode_VehicleAiConvoy::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
	if (!IsEnabled()) {
		CLifeSystem_AIChaseCoordinator *coordinator = (CLifeSystem_AIChaseCoordinator *)_7hamster_g_aSingletons[ESingletonType_LifeSystem_AIChaseCoordinator];
		m_pursuer[0].m_pPointer = coordinator->GetPursuer(m_pChaser[0]).m_pPointer;
		TTargetPointer__164_30894 target = coordinator->GetTargetCharacter(m_pTargetActor);
		m_target[0].m_pPointer = (CLife_AITarget *)target.m_pPointer;
		SetupPursuer(m_pursuer[0], target, false);
		m_speed = m_speed * 1.5f;
		for (int i = 1; i < 5; i++) {
			if (m_pChaser[i].m_pPointer != nullptr) {
				m_pursuer[i].m_pPointer = coordinator->GetPursuer(m_pChaser[i]).m_pPointer;
				TTargetPointer__164_30894 t = coordinator->GetTargetCharacter(m_pChaser[i - 1]);
				m_target[i].m_pPointer = (CLife_AITarget *)t.m_pPointer;
				SetupPursuer(m_pursuer[i], t, false);
			}
		}
		m_speed = m_speed * 0.666f;
	}
}

// 0x1b9878 CLifeNode_VehicleAiConvoy::SetupPursuer
void CLifeNode_VehicleAiConvoy::SetupPursuer(TPursuerPointer pursuer, TTargetPointer__164_30894 target, bool driveAsCiv) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal inDesiredChaseSpeed;
	// MAreal inAccelerationMultiplier;
	// MAreal inTractionMultiplier;
	// MAreal inHOGMultiplier;
	// bool inDriveAsCiv;
  AIChasePursuerClass *pAVar1;
  byte bVar2;
  CAutoPtr_AIChaseTargetClass_int_ CVar3;
  
  if ((pursuer.m_pPointer != nullptr) && (target.m_pPointer != nullptr)) {
    (((pursuer.m_pPointer)->m_pPursuer).m_pPointer)->m_rDesiredChaseSpeed = this->m_speed;
    (((pursuer.m_pPointer)->m_pPursuer).m_pPointer)->m_rAccelerationMultiplier =
         this->m_acceleration;
    (((pursuer.m_pPointer)->m_pPursuer).m_pPointer)->m_rTractionMultiplier = this->m_traction;
    (((pursuer.m_pPointer)->m_pPursuer).m_pPointer)->m_rHOGMultiplier = this->m_handOfTom;
    (((pursuer.m_pPointer)->m_pPursuer).m_pPointer)->m_bDriveAsCiv = driveAsCiv;
    pAVar1 = ((pursuer.m_pPointer)->m_pPursuer).m_pPointer;
    if (this->m_bIgnoreMajorRoads == false) {
      bVar2 = pAVar1->m_ui8PermittedRoadTypeFlags & 0xfe;
    }
    else {
      bVar2 = pAVar1->m_ui8PermittedRoadTypeFlags | 1;
    }
    pAVar1->m_ui8PermittedRoadTypeFlags = bVar2;
    pAVar1 = ((pursuer.m_pPointer)->m_pPursuer).m_pPointer;
    if (this->m_bIgnoreMinorRoads == false) {
      bVar2 = pAVar1->m_ui8PermittedRoadTypeFlags & 0xfd;
    }
    else {
      bVar2 = pAVar1->m_ui8PermittedRoadTypeFlags | 2;
    }
    pAVar1->m_ui8PermittedRoadTypeFlags = bVar2;
    pAVar1 = ((pursuer.m_pPointer)->m_pPursuer).m_pPointer;
    if (this->m_bIgnoreOneWarWrongWay == false) {
      bVar2 = pAVar1->m_ui8PermittedRoadTypeFlags & 0xfb;
    }
    else {
      bVar2 = pAVar1->m_ui8PermittedRoadTypeFlags | 4;
    }
    pAVar1->m_ui8PermittedRoadTypeFlags = bVar2;
    pAVar1 = ((pursuer.m_pPointer)->m_pPursuer).m_pPointer;
    if (this->m_bIgnoreFootPaths == false) {
      bVar2 = pAVar1->m_ui8PermittedRoadTypeFlags & 0xf7;
    }
    else {
      bVar2 = pAVar1->m_ui8PermittedRoadTypeFlags | 8;
    }
    pAVar1->m_ui8PermittedRoadTypeFlags = bVar2;
    pAVar1 = ((pursuer.m_pPointer)->m_pPursuer).m_pPointer;
    if (this->m_bIgnoreLanelessRoads == false) {
      bVar2 = pAVar1->m_ui8PermittedRoadTypeFlags & 0xef;
    }
    else {
      bVar2 = pAVar1->m_ui8PermittedRoadTypeFlags | 0x10;
    }
    pAVar1->m_ui8PermittedRoadTypeFlags = bVar2;
    (((pursuer.m_pPointer)->m_pPursuer).m_pPointer)->m_eCheatSettings = eD3Default;
    CVar3 = (((CLife_AITarget *)target.m_pPointer))->CLife_AITarget::GetAIObject();
    if (this->m_bStopAtTarget == false) {
      bVar2 = (CVar3.m_pPointer)->m_ui8BehaviourFlags & 0xfe;
    }
    else {
      bVar2 = (CVar3.m_pPointer)->m_ui8BehaviourFlags | 1;
    }
    (CVar3.m_pPointer)->m_ui8BehaviourFlags = bVar2;
    CVar3 = (((CLife_AITarget *)target.m_pPointer))->CLife_AITarget::GetAIObject();
    if (this->m_bUseHandbrakeToStop == false) {
      bVar2 = (CVar3.m_pPointer)->m_ui8BehaviourFlags & 0xfd;
    }
    else {
      bVar2 = (CVar3.m_pPointer)->m_ui8BehaviourFlags | 2;
    }
    (CVar3.m_pPointer)->m_ui8BehaviourFlags = bVar2;
    ((CLifeSystem_AIChaseCoordinator *)(_7hamster_g_aSingletons[ESingletonType_LifeSystem_AIChaseCoordinator]))->LinkPursuerToTarget(pursuer, target)
    ;
  }
  return;
}

// 0x1b9b60 CLifeNode_VehicleAiConvoy::~CLifeNode_VehicleAiConvoy
CLifeNode_VehicleAiConvoy::~CLifeNode_VehicleAiConvoy() {

  (((BaseLifeNode *)this))->BaseLifeNode::Disable();

  return;
}

// 0x1b9ba8 CLifeNode_VehicleAiConvoy::OnDisable
void CLifeNode_VehicleAiConvoy::OnDisable() {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
	for (int i = 0; i < 5; i++) {
		if (m_pChaser[i].m_pPointer != nullptr) {
			((CLifeSystem_AIChaseCoordinator *)_7hamster_g_aSingletons[ESingletonType_LifeSystem_AIChaseCoordinator])->UnlinkPursuerFromTarget(m_pursuer[i], m_target[i]);
			m_pursuer[i].m_pPointer = nullptr;
			m_target[i].m_pPointer = nullptr;
		}
	}
}

// 0x1b9c38 CLifeNode_VehicleAiConvoy::OnUpdate
int CLifeNode_VehicleAiConvoy::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 position;
	// MAreal dist;
	// MAreal distanceCheck;
	// MAreal result;
  CLife_AIPursuer *this_00;
  MAv4 position2;
  MAv4 targetPosition;
  float fVar3;
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  float fStack_24;
  
  this_00 = this->m_pursuer[0].m_pPointer;
  if (this_00 != nullptr) {
    position2 = this_00->GetPosition();
    targetPosition = ((CLife_AITarget *)(this->m_target[0].m_pPointer))->GetTargetPosition();
    fVar3 = 9.0f;
    fStack_30 = AP_F4(position2.m_Vector)[0];
    fStack_2c = AP_F4(position2.m_Vector)[1];
    fStack_28 = AP_F4(position2.m_Vector)[2];
    fStack_24 = AP_F4(position2.m_Vector)[3];
    fStack_30 = fStack_30 - AP_F4(targetPosition.m_Vector)[0];
    fStack_2c = fStack_2c - AP_F4(targetPosition.m_Vector)[1];
    fStack_28 = fStack_28 - AP_F4(targetPosition.m_Vector)[2];
    fStack_24 = fStack_24 - AP_F4(targetPosition.m_Vector)[3];
    if (this->m_bStopAtTarget == false) {
      fVar3 = this->m_triggerRadius;
    }
    if (SQRT(fStack_30 * fStack_30 + fStack_2c * fStack_2c + fStack_28 * fStack_28 + fStack_24 * fStack_24) <= fVar3) {
      enabled = false;
      wireToFire = eWire_Success;
    }
  }
  return 1;
}

