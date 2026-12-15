// STATUS: PORTED
// bucket: broken   PS2 file: Projects/Driver4/Life/Nodes/CharacterWatch/FacedByPlayer/WatchFacedByPlayerNode.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/CharacterWatch/FacedByPlayer/WatchFacedByPlayerNode.cpp
#include "dpl.h"
#include "vu0_vec.h"   // vu0_rsqrt: the PS2 rsqrt rounds the root to a float first
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <string.h>

// VU0 vrsqrt: Q = 1 / sqrt(x); sqrt of a negative takes |x|, division by zero gives the largest float.
static inline float faced_vu_rsqrt(float x) {
	float ax = __builtin_fabsf(x);
	if (ax == 0.0f) return vu0_from_bits(0x7f7fffffu);
	return vu0_rsqrt(1.0f, ax);
}

// 0x1b4cf0 Life::Node::Watch::FacedByPlayer::Class::OnInitialise
void Life__Node__Watch__FacedByPlayer__Class::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ lifePropertyStreamPtr, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ targetedLifeActorPtr;
	// struct CAutoPtr_ILifeActor_int_ targeterLifeActorPtr;
	// float viewAngle;
	// int flags;
	// struct ILifeActor *p;
	CAutoPtr_ILifeActor_int_ targetedLifeActorPtr = {};   // null: GetActor-style out-params leave it unwritten on a miss
	CAutoPtr_ILifeActor_int_ targeterLifeActorPtr = {};   // null: GetActor-style out-params leave it unwritten on a miss
	targetedLifeActorPtr.m_pPointer = nullptr;
	targeterLifeActorPtr.m_pPointer = nullptr;
	if (lifePropertyStreamPtr.m_pPointer->GetWireCollection((char *)"pWireCollection", this->m_wires)
	    && lifePropertyStreamPtr.m_pPointer->GetActor((char *)"Targeted", targetedLifeActorPtr)) {
		this->m_lifeActor_Targeted.m_pPointer = static_cast<CLifeActor_Character *>(targetedLifeActorPtr.m_pPointer);
		if (lifePropertyStreamPtr.m_pPointer->GetActor((char *)"Targeter", targeterLifeActorPtr)) {
			this->m_lifeActor_Targeter.m_pPointer = static_cast<CLifeActor_Character *>(targeterLifeActorPtr.m_pPointer);
			float viewAngle = 90.0f;
			lifePropertyStreamPtr.m_pPointer->GetScalar((char *)"ViewAngle", viewAngle);
			if (vu0_from_bits(0x43b40000u) < viewAngle || viewAngle < vu0_from_bits(0x3c23d70au)) {
				viewAngle = 180.0f;
			}
			this->m_viewAngle = viewAngle;
			int flags = 0;
			lifePropertyStreamPtr.m_pPointer->GetFlags((char *)"Flags", flags);
			this->m_includeInitialFail = (bool)((flags >> 3) & 1);
			this->m_singleShot = (bool)(flags & 1);
			this->m_includeInitialSuccess = (bool)((flags >> 2) & 1);
		}
	}
}

// 0x1b4e28 Life::Node::Watch::FacedByPlayer::Class::StatusCheck
bool Life__Node__Watch__FacedByPlayer__Class::StatusCheck() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 targeterPositionMaV4;
	// struct MAv4 targetedPositionMaV4;
	// struct MAv4 targeterToTargetVectorMaV4;
	// float resultingRadians;
	// float result;
	// int128_t vec1;
	// uint128_t t1;
	// uint128_t t2;
	unsigned int gameStepIndex = (unsigned int)((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame;
	MAv4 targeterPositionMaV4 = this->m_lifeActor_Targeter.m_pPointer->position(gameStepIndex);
	MAv4 targetedPositionMaV4 = this->m_lifeActor_Targeted.m_pPointer->position(gameStepIndex);
	float targeter[4], targeted[4];
	memcpy(targeter, &targeterPositionMaV4, 16);
	memcpy(targeted, &targetedPositionMaV4, 16);
	targeter[1] = 0.0f;
	targeted[1] = 0.0f;
	float heading = this->m_lifeActor_Targeter.m_pPointer->heading(gameStepIndex);
	float sinHeading = vu0_sin(heading);
	float cosHeading = vu0_cos(heading);
	float diff[4];
	for (int i = 0; i < 4; ++i) diff[i] = vu0_sub(targeted[i], targeter[i]);
	float sq[4];
	for (int i = 0; i < 4; ++i) sq[i] = vu0_mul(diff[i], diff[i]);
	float sum = vu0_add(sq[0], sq[1]);
	sum = vu0_add(sum, sq[2]);
	sum = vu0_add(sum, sq[3]);
	float q = faced_vu_rsqrt(sum);
	float toTarget[4];
	for (int i = 0; i < 4; ++i) toTarget[i] = vu0_mul(diff[i], q);
	toTarget[3] = 1.0f;
	float facing[4] = {sinHeading, 0.0f, cosHeading, 1.0f};
	MAv4 first, second;
	memcpy(&first, facing, 16);
	memcpy(&second, toTarget, 16);
	float resultingRadians = angleBetweenTwoVectors(first, second);
	return resultingRadians < this->m_viewAngle * vu0_from_bits(0x3b8ef921u);
}

// 0x1b5070 Life::Node::Watch::FacedByPlayer::Class::~Class
Life__Node__Watch__FacedByPlayer__Class::~Life__Node__Watch__FacedByPlayer__Class() {


  return;
}

// 0x1b50c0 Life::Node::Watch::FacedByPlayer::Class::OnEnable
void Life__Node__Watch__FacedByPlayer__Class::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// bool initialStatus;
	// bool on;
  bool includeInitialSuccess;
  char cVar2;
  bool statusCheck;
  
  statusCheck = this->StatusCheck();
  includeInitialSuccess = this->m_includeInitialSuccess;
  (this->m_stateChanger).m_state = statusCheck;
  (this->m_stateChanger).m_bInitialised = true;
  if (includeInitialSuccess != false) {
    if (!statusCheck) {
      cVar2 = this->m_includeInitialFail;
      goto LAB_001b5118;
    }
    wireToFire = eWire_Success;
    if (this->m_singleShot != false) {
      enabled = false;
    }
  }
  cVar2 = this->m_includeInitialFail;
LAB_001b5118:
  if (((cVar2 != '\0') && (!statusCheck)) && (wireToFire = eWire_Fail, this->m_singleShot != false)) {
    enabled = false;
  }
  return;
}

// 0x1b5158 Life::Node::Watch::FacedByPlayer::Class::OnDisable
void Life__Node__Watch__FacedByPlayer__Class::OnDisable() {
  (this)->IsEnabled();
  return;
}

// 0x1b5180 Life::Node::Watch::FacedByPlayer::Class::OnUpdate
int Life__Node__Watch__FacedByPlayer__Class::OnUpdate() {
  bool bVar1;
  char cVar2;
  bool statusCheck;
  
  statusCheck = this->StatusCheck();
  bVar1 = (this->m_stateChanger).m_state;
  (this->m_stateChanger).m_state = statusCheck;
  if (statusCheck != bVar1) {
    if (statusCheck) {
      ((WireCollection *)(&this->m_wires))->NotifySuccess();
      cVar2 = this->m_singleShot;
    }
    else {
      ((WireCollection *)(&this->m_wires))->NotifyFailure();
      cVar2 = this->m_singleShot;
    }
    if (cVar2 != '\0') {
      (this)->Disable();
    }
  }
  return 1;
}

