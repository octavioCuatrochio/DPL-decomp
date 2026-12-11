// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Ai/AIPedestrian/AIPedestrian.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/AIPedestrian/AIPedestrian.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x396b38 PedestrianClass::~PedestrianClass
PedestrianClass::~PedestrianClass() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_PedestrianAction_8_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_GenericPavementWrapper_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// int __in_chrg;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  
  pfVar2 = &(this->m_sPedestrianAction).m_end;
  pfVar1 = (this->m_sPedestrianAction).m_end.next;
  if (pfVar1 == pfVar2) {
    pfVar1 = (this->m_CPedestrianRoute).m_PavementPiecesList.m_end.next;
  }
  else {
    for (pfVar1 = pfVar1->next; pfVar1 != pfVar2; pfVar1 = pfVar1->next) {
    }
    pfVar1 = (this->m_CPedestrianRoute).m_PavementPiecesList.m_end.next;
  }
  pfVar2 = &(this->m_CPedestrianRoute).m_PavementPiecesList.m_end;
  if (pfVar1 != pfVar2) {
    for (pfVar1 = pfVar1->next; pfVar1 != pfVar2; pfVar1 = pfVar1->next) {
    }
  }

  return;
}

// 0x396bc8 PedestrianClass::PedestrianClass
PedestrianClass::PedestrianClass() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  MAreal rHeading;
  fixed_list_node_pointers *pfVar2;

  this->m_rHeading = 0.0f;
  pfVar2 = &(this->m_sPedestrianAction).m_end;
  rHeading = this->m_rHeading;
  (this->m_sPedestrianAction).m_allocator.m_next_free =
       (fixed_list_node_pointers *)&this->m_sPedestrianAction;
  (this->m_sPedestrianAction).m_end.prev = pfVar2;
  this->m_eWalkLOD = WalkLOD_NumberOf;
  this->shootIfWeaponDrawn = true;
  AP_SET4((this->m_v4PreviousCollisionNormal).m_Vector, 1.0f, rHeading, rHeading, rHeading);
  (this->m_sPedestrianAction).m_allocator.m_num_freed = 0;
  (this->m_sPedestrianAction).m_allocator.m_size = 0;
  (this->m_sPedestrianAction).m_end.next = pfVar2;
  (this->m_pCCharacter).m_pPointer = nullptr;
  this->m_rLaneParameter = 0.0f;
  this->m_rTrackOffset = 0.0f;
  this->m_rActionExitTime = 0.0f;
  this->m_eEndOfPavement = EndOfPavementNone;
  this->m_eWalkRate = none;
  this->m_eCurrentAction = ePEDESTRIAN_ACTION_NONE;
  this->m_ePersonality = ePEDESTRIAN_PERSONALITY_UNINITIALISED;
  this->m_ui16StateOfMind = 0;
  this->m_bIsDead = false;
  this->m_bActionCrouch = false;
  this->weaponDrawn = false;
  this->m_ui8CollisionCounter = '\0';
  this->m_rGossipTime = 0.0f;
  this->m_rHeadingChange = 0.0f;
  this->m_rHeightChange = 0.0f;
  this->m_bPreviousCollision = false;
  this->m_ui8CarScareCount = '\0';
  (this->m_pRoadCrossingTrafficLight).m_pPointer = nullptr;
}

// 0x396ca8 PedestrianClass::GetCCharacter
struct CAutoPtr_CCharacter_int_ PedestrianClass::GetCCharacter() {
  return CAutoPtr_CCharacter_int_{(decltype(CAutoPtr_CCharacter_int_::m_pPointer))((this->m_pCCharacter).m_pPointer)};
}

