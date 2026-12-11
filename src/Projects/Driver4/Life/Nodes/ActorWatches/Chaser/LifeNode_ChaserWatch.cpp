// STATUS: PORTED; tester gap: StatusCheck/OnEnable fail ~1% trials when mocked QueryInterface returns an arbitrary pointer (PS2 -4 vs PC static_cast offset)
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/ActorWatches/Chaser/LifeNode_ChaserWatch.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ActorWatches/Chaser/LifeNode_ChaserWatch.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c3cb8 CLifeNode_ChaserWatch::StatusCheck
bool CLifeNode_ChaserWatch::StatusCheck() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_QueryGameInterface_IMovingObject__int_ pVolume;
	// struct QueryGameInterface_IMovingObject_ *result;
	if (this->m_iChaserType != 1) {
		return false;
	}
	CAutoPtr_IQueryActorInterface_int_ iface = this->m_pVolumeActor.m_pPointer->QueryInterface(EActorInterface_MovingObject);
	QueryGameInterface_IMovingObject_ *result = static_cast<QueryGameInterface_IMovingObject_ *>(iface.m_pPointer);
	AIFelonySystemFelonyManagerClass *felonyManager = (AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b];
	MAv4 position = result->GetPosition();
	MAreal radius = result->GetBoundingRadius();
	uint32 n = felonyManager->GetNumPatrolCharactersInVolume(position, radius, NULL, 0, (AIFelonySystemPatrolCarTypeEnum)0);
	return n != 0;
}

// 0x1c3dc8 CLifeNode_ChaserWatch::OnInitialise
void CLifeNode_ChaserWatch::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// int iFlags;
  int iFlags = 0;
  
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetEnum((char *)"Chaser Type", this->m_iChaserType);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetActor((char *)"Volume", this->m_pVolumeActor)
  ;
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetFlags((char *)"Flags", iFlags);
  this->m_bIncludeInitialFailure = (bool)((byte)(iFlags >> 3) & 1);
  this->m_bSingleShot = (bool)((byte)iFlags & 1);
  this->m_bIncludeInitialSuccess = (bool)((byte)(iFlags >> 2) & 1);
  return;
}

// 0x1c3e58 CLifeNode_ChaserWatch::OnEnable
void CLifeNode_ChaserWatch::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bInitialStatus;
	// bool on;
  bool bIncludeInitialSuccess;
  char cVar2;
  bool statusCheck;
  
  enabled = true;
  statusCheck = this->StatusCheck();
  (this->m_stateChanger).m_bInitialised = true;
  bIncludeInitialSuccess = this->m_bIncludeInitialSuccess;
  (this->m_stateChanger).m_state = statusCheck;
  if (bIncludeInitialSuccess != false) {
    if (!statusCheck) {
      cVar2 = this->m_bIncludeInitialFailure;
      goto LAB_001c3eb8;
    }
    wireToFire = eWire_Success;
    if (this->m_bSingleShot != false) {
      enabled = false;
    }
  }
  cVar2 = this->m_bIncludeInitialFailure;
LAB_001c3eb8:
  if (((cVar2 != '\0') && (!statusCheck)) && (wireToFire = eWire_Fail, this->m_bSingleShot != false)) {
    enabled = false;
  }
  return;
}

// 0x1c3ef8 CLifeNode_ChaserWatch::OnDisable
void CLifeNode_ChaserWatch::OnDisable() {
  return;
}

// 0x1c3f00 CLifeNode_ChaserWatch::OnUpdate
int CLifeNode_ChaserWatch::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  bool bVar1;
  bool statusCheck;
  
  statusCheck = this->StatusCheck();
  bVar1 = (this->m_stateChanger).m_state;
  (this->m_stateChanger).m_state = statusCheck;
  if (statusCheck != bVar1) {
    if (statusCheck) {
      wireToFire = eWire_Success;
    }
    else {
      wireToFire = eWire_Fail;
    }
    if (this->m_bSingleShot != false) {
      enabled = false;
    }
  }
  return 1;
}

