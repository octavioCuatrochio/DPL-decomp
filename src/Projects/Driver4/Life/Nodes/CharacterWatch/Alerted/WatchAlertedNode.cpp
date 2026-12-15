// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/CharacterWatch/Alerted/WatchAlertedNode.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/CharacterWatch/Alerted/WatchAlertedNode.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <string.h>

// 0x1b6698 Life::Node::Watch::Alerted::Class::OnInitialise
void Life__Node__Watch__Alerted__Class::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ lifePropertyStreamPtr, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ characterLifeActorPtr;
	// int flags;
	// struct ILifeActor *p;
  bool bVar1;
  float fVar2;
  CAutoPtr_ILifeActor_int_ characterLifeActorPtr = {};   // null: GetActor-style out-params leave it unwritten on a miss
  int flags;
  characterLifeActorPtr.m_pPointer = nullptr;  // uninitialised on the PS2 (stack): stays as-is when GetActor fails
  flags = 0;
  
  bVar1 = ((CLifePropertyStream *)(lifePropertyStreamPtr.m_pPointer))->CLifePropertyStream::GetWireCollection((char *)"pWireCollection", this->m_wires);
  if (bVar1) {
    bVar1 = ((CLifePropertyStream *)(lifePropertyStreamPtr.m_pPointer))->CLifePropertyStream::GetActorSet((char *)"Guard Actor Set Index", this->m_actorSet);
    this->m_usingActorset = bVar1;
    if (!bVar1) {
      ((CLifePropertyStream *)(lifePropertyStreamPtr.m_pPointer))->CLifePropertyStream::GetActor((char *)"Guard", characterLifeActorPtr);
      (this->m_lifeActor_CharacterPtrPatroler).m_pPointer =
           (CLifeActor_Character *)characterLifeActorPtr.m_pPointer;
    }
    ((CLifePropertyStream *)(lifePropertyStreamPtr.m_pPointer))->CLifePropertyStream::GetActor((char *)"Target", characterLifeActorPtr);
    (this->m_lifeActor_CharacterPtrTarget).m_pPointer =
         (CLifeActor_Character *)characterLifeActorPtr.m_pPointer;
    ((CLifePropertyStream *)(lifePropertyStreamPtr.m_pPointer))->CLifePropertyStream::GetScalar((char *)"Distance", this->m_distance);
    bVar1 = ((CLifePropertyStream *)(lifePropertyStreamPtr.m_pPointer))->CLifePropertyStream::GetScalar((char *)"TimeUntilReset", this->m_resetTime);
    if (bVar1) {
      fVar2 = this->m_resetTime;
    }
    else {
      this->m_resetTime = 20.0f;
      fVar2 = this->m_resetTime;
    }
    this->m_timeUntillReset = fVar2;
    ((CLifePropertyStream *)(lifePropertyStreamPtr.m_pPointer))->CLifePropertyStream::GetFlags((char *)"Flags", flags);
    this->m_includeInitialFail = (bool)((byte)(flags >> 3) & 1);
    this->m_singleShot = (bool)((byte)flags & 1);
    this->m_includeInitialSuccess = (bool)((byte)(flags >> 2) & 1);
  }
  return;
}

// 0x1b67b8 Life::Node::Watch::Alerted::Class::StatusCheck
bool Life__Node__Watch__Alerted__Class::StatusCheck() {
	// locals in the PS2 build (incl. inlined callees):
	// bool isAlerted;
	// struct MAv4 patrolerPos;
	// struct MAv4 targerPos;
	// float headingPatroler;
	// float newHealth;
	// MAreal result;
  unsigned int gameStepIndex;
  float patroler_y;
  float patroler_z;
  float patroler_w;
  bool isInfeildOfVeiw;
  bool bVar5;
  int iVar6;
  CAutoPtr_ILifeActor_int_ CVar7 = {};   // null: GetActor-style out-params leave it unwritten on a miss
  MAv4 patroler;
  MAv4 target;
  float heading;
  float fVar8;
  
  if (this->m_usingActorset != false) {
    iVar6 = ((CActorSetCollection *)(&this->m_actorSet))->SizeOfSet();
    if (this->m_characterToStatusCheck == iVar6) {
      this->m_characterToStatusCheck = 0;
    }
    CVar7 = (&this->m_actorSet)->CActorSetCollection::operator[](this->m_characterToStatusCheck);
    iVar6 = this->m_characterToStatusCheck;
    (this->m_lifeActor_CharacterPtrPatroler).m_pPointer = (CLifeActor_Character *)CVar7.m_pPointer;
    this->m_characterToStatusCheck = iVar6 + 1;
  }
  bVar5 = false;
  gameStepIndex = (*(unsigned int *)&((CGameTime *)(_7hamster_g_aSingletons[ESingletonType_Time]))->m_nGameFrame);
  patroler = ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtrPatroler).m_pPointer))->position(gameStepIndex);
  target = ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtrTarget).m_pPointer))->position(gameStepIndex);
  heading = ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtrPatroler).m_pPointer))->heading(gameStepIndex);
  fVar8 = AP_F4(target.m_Vector)[0] - AP_F4(patroler.m_Vector)[0];
  patroler_y = AP_F4(target.m_Vector)[1] - AP_F4(patroler.m_Vector)[1];
  patroler_z = AP_F4(target.m_Vector)[2] - AP_F4(patroler.m_Vector)[2];
  patroler_w = AP_F4(target.m_Vector)[3] - AP_F4(patroler.m_Vector)[3];
  if (SQRT(fVar8 * fVar8 + patroler_y * patroler_y + patroler_z * patroler_z + patroler_w * patroler_w) < this->m_distance) {
    isInfeildOfVeiw = this->IsInfeildOfVeiw(3.1415f, patroler, target, heading);
    bVar5 = ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtrTarget).m_pPointer))->crouch();
    if ((!bVar5) || (bVar5 = false, isInfeildOfVeiw)) {
      bVar5 = true;
    }
  }
  fVar8 = ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtrPatroler).m_pPointer))->health();
  if (fVar8 < this->m_guardsHealth) {
    this->m_guardsHealth = fVar8;
    bVar5 = true;
  }
  if (bVar5) {
    this->m_timeUntillReset = this->m_resetTime;
    fVar8 = this->m_timeUntillReset;
  }
  else {
    fVar8 = this->m_timeUntillReset;
  }
  return 0.0f < fVar8;
}

// 0x1b6978 Life::Node::Watch::Alerted::Class::~Class
Life__Node__Watch__Alerted__Class::~Life__Node__Watch__Alerted__Class() {


  return;
}

// 0x1b69d8 Life::Node::Watch::Alerted::Class::OnEnable
void Life__Node__Watch__Alerted__Class::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// bool initialStatus;
	// bool on;
  bool includeInitialSuccess;
  char cVar2;
  bool statusCheck;
  float health2;
  
  this->m_timeUntillReset = -0.1f;
  this->m_characterToStatusCheck = 0;
  if (this->m_usingActorset == false) {
    health2 = ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtrPatroler).m_pPointer))->health();
    this->m_guardsHealth = health2;
  }
  else {
    this->m_guardsHealth = 0.7f;
  }
  statusCheck = this->StatusCheck();
  includeInitialSuccess = this->m_includeInitialSuccess;
  (this->m_stateChanger).m_state = statusCheck;
  (this->m_stateChanger).m_bInitialised = true;
  if (includeInitialSuccess != false) {
    if (!statusCheck) {
      cVar2 = this->m_includeInitialFail;
      goto LAB_001b6a74;
    }
    wireToFire = eWire_Success;
    if (this->m_singleShot != false) {
      enabled = false;
    }
  }
  cVar2 = this->m_includeInitialFail;
LAB_001b6a74:
  if (((cVar2 != '\0') && (!statusCheck)) && (wireToFire = eWire_Fail, this->m_singleShot != false)) {
    enabled = false;
  }
  return;
}

// 0x1b6ab0 Life::Node::Watch::Alerted::Class::OnDisable
void Life__Node__Watch__Alerted__Class::OnDisable() {
  (this)->IsEnabled();
  return;
}

// 0x1b6ad8 Life::Node::Watch::Alerted::Class::OnUpdate
int Life__Node__Watch__Alerted__Class::OnUpdate() {
	// locals in the PS2 build (incl. inlined callees):
	// bool status;
	// bool state;
  bool bVar1;
  char cVar2;
  bool statusCheck;
  
  statusCheck = this->StatusCheck();
  if (0.0f < this->m_timeUntillReset) {
    this->m_timeUntillReset = this->m_timeUntillReset - 0.008333334f;
  }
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

// 0x1b6b80 Life::Node::Watch::Alerted::Class::IsInfeildOfVeiw
bool Life__Node__Watch__Alerted__Class::IsInfeildOfVeiw(float radians, struct MAv4 patroler, struct MAv4 target, float heading) {
	// locals in the PS2 build (incl. inlined callees):
	// float resultingRadians;
	// MAreal x;
	// float result;
	// int128_t vec1;
	// uint128_t t1;
	// uint128_t t2;
	float sinHeading = vu0_sin(heading);
	float cosHeading = vu0_cos(heading);
	float facing[4] = {sinHeading, 0.0f, cosHeading, 1.0f};
	float diff[4];
	for (int k = 0; k < 4; ++k) diff[k] = vu0_sub(AP_F4(target)[k], AP_F4(patroler)[k]);
	MAv4 first, second;
	memcpy(&first, facing, 16);
	memcpy(&second, diff, 16);
	float resultingRadians = angleBetweenTwoVectors(first, second);
	return resultingRadians < radians * 0.5f;
}

