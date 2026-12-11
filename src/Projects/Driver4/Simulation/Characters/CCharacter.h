// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Simulation/Characters/CCharacter.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Characters/CCharacter.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>

// 0x3b3cd8 CharacterInterfaces::CharacterInterfaces
CharacterInterfaces::CharacterInterfaces() {

	// empty in original once C++ sets the vtables and runs base/member constructors and destructors itself
}

// 0x3b3d10 CharacterData::CharacterData
CharacterData::CharacterData() {

	// empty in original once C++ sets the vtables and runs base/member constructors and destructors itself
}

// 0x3b3da0 CCharacter::GetWeapon
struct CAutoPtr_const_IWeapon_int_ CCharacter::GetWeapon() {
  bool bVar1;
  CWeapon *pCVar2;
  
  bVar1 = this->ValidWeapon();
  pCVar2 = &(this->m_data).m_realWeapon;
  if (!bVar1) {
    pCVar2 = (CWeapon *)0x0;
  }
  return CAutoPtr_const_IWeapon_int_{(decltype(CAutoPtr_const_IWeapon_int_::m_pPointer))((IWeapon *)pCVar2)};
}

// 0x3b3dd0 CCharacter::GetWeapon
struct CAutoPtr_IWeapon_int_ CCharacter::GetWeapon__c() {
  bool bVar1;
  CWeapon *pCVar2;
  
  bVar1 = this->ValidWeapon();
  pCVar2 = &(this->m_data).m_realWeapon;
  if (!bVar1) {
    pCVar2 = (CWeapon *)0x0;
  }
  return CAutoPtr_IWeapon_int_{(decltype(CAutoPtr_IWeapon_int_::m_pPointer))((IWeapon *)pCVar2)};
}

// 0x3b3e00 CCharacter::IsDriving
bool CCharacter::IsDriving() {
  return (this->m_data).m_embarkationState == EDriverEmbarkationState_Driving;
}

// 0x3b3e10 CCharacter::GetVehicle
struct CAutoPtr_IVehicle_int_ CCharacter::GetVehicle() {
  return CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))((this->m_data).m_vehicle.m_pPointer)};
}

// 0x3b3e18 CCharacter::GetVehicle
struct CAutoPtr_const_IVehicle_int_ CCharacter::GetVehicle__c() {
  return CAutoPtr_const_IVehicle_int_{(decltype(CAutoPtr_const_IVehicle_int_::m_pPointer))((this->m_data).m_vehicle.m_pPointer)};
}

// 0x3b3e20 CCharacter::GetEnteringVehicle
struct CAutoPtr_IVehicle_int_ CCharacter::GetEnteringVehicle() {
  return CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))((this->m_data).m_requestedVehicle.m_pPointer)};
}

// 0x3b3e28 CCharacter::GetEnteringVehicle
struct CAutoPtr_const_IVehicle_int_ CCharacter::GetEnteringVehicle__c() {
  return CAutoPtr_const_IVehicle_int_{(decltype(CAutoPtr_const_IVehicle_int_::m_pPointer))((this->m_data).m_requestedVehicle.m_pPointer)};
}

// 0x3b3e30 CCharacter::AllowShooting
void CCharacter::AllowShooting(bool enable) {
  (this->m_data).m_allowShooting = enable;
  return;
}

// 0x3b3e38 CCharacter::AllowVehicleExit
void CCharacter::AllowVehicleExit(bool enable) {
  (this->m_data).m_allowVehicleExit = enable;
  return;
}

// 0x3b3e40 CCharacter::GetAttached
struct CAutoPtr_const_IGetMatrix_int_ CCharacter::GetAttached() {
  return CAutoPtr_const_IGetMatrix_int_{(decltype(CAutoPtr_const_IGetMatrix_int_::m_pPointer))((this->m_data).m_piAttachMatrix.m_pPointer)};
}

// 0x3b3e48 CCharacter::GetBPStaticOverlaps
struct BPStaticOverlaps *CCharacter::GetBPStaticOverlaps() {
  return &this->m_BPStaticOverlaps;
}

// 0x3b3e50 CCharacter::DeletionNotification
void CCharacter::DeletionNotification(uint id) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CCharacter *pToCopy;
	// struct CCharacter *from;
	// struct CCharacter *p;
	// struct ICharacter *from;
  void *this_00;
  CAutoPtr_IVehicle_int_ CVar1;
  
  this_00 = _7hamster_g_aSingletons[0x71];
  CVar1 = (this)->GetEnteringVehicle();
  ((CCharacterManager *)(this_00))->CCharacterManager::RemoveEnterExitCharacterFromVehicle(CVar1, CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(this)});
  if ((id == 0) && (CVar1 = (this)->GetVehicle(), CVar1.m_pPointer != (IVehicle *)0x0)) {
    this->ReleaseVehicle(false);
  }
  if ((id == 1) && (CVar1 = (this)->GetEnteringVehicle(), CVar1.m_pPointer != (IVehicle *)0x0)) {
    this->ReleaseEnteringVehicle(false);
  }
  this->ResetNoNotify(false);
  return;
}

// 0x3b3f18 CCharacter::SetNetworkHandle
void CCharacter::SetNetworkHandle(unsigned int handle) {
  (this->m_data).m_NetworkHandle = handle;
  return;
}

// 0x3b3f20 CCharacter::GetNetworkHandle
unsigned int CCharacter::GetNetworkHandle() {
  return (this->m_data).m_NetworkHandle;
}

// 0x3b3f28 CCharacter::GetRole
ECharacterRoles CCharacter::GetRole() {
  return (this->m_data).m_eRoleInLife;
}

// 0x3b3f30 CCharacter::GetCharacterType
ECharacterType CCharacter::GetCharacterType() {
  return (this->m_data).m_characterType;
}

// 0x3b3f38 CCharacter::SetArmour
void CCharacter::SetArmour(MAreal armour) {
  (this->m_data).m_fArmour = armour;
  return;
}

// 0x3b3f40 CCharacter::IsCrouching
bool CCharacter::IsCrouching() {
  bool isCrouching;
  
  isCrouching = ((OnFootStateMachine *)(&(this->m_data).m_onFootStateMachine))->IsCrouching();
  return isCrouching;
}

// 0x3b3f60 CCharacter::IsArrested
bool CCharacter::IsArrested() {
  return (this->m_data).m_isArrested;
}

// 0x3b3f68 CCharacter::SetArrested
void CCharacter::SetArrested() {
  (this->m_data).m_requestedArrested = true;
  return;
}

// 0x3b3f78 CCharacter::IsFullyDecomposed
bool CCharacter::IsFullyDecomposed() {
  float calculateFade;
  
  calculateFade = this->CalculateFade();
  return calculateFade == 0.0f;
}

// 0x3b3fb0 CCharacter::GetFloorObject
PHobject *CCharacter::GetFloorObject() {
  return (this->m_data).m_floorObject;
}

// 0x3b3fb8 CCharacter::GetGroundMaterial
int CCharacter::GetGroundMaterial() {
  return (this->m_data).m_groundMaterial;
}

// 0x3b3fc0 CCharacter::GetAnimationEvents
uint32 CCharacter::GetAnimationEvents() {
  uint32 animationEvents;
  
  animationEvents = ((HAnimControl *)((this->m_data).m_piAnimControl.m_pPointer))->GetAnimationEvents();
  return animationEvents;
}

// 0x3b3fe0 CCharacter::DoNotUseIdleAnims
void CCharacter::DoNotUseIdleAnims(bool bYesNo) {
  return;
}

// 0x3b3fe8 CCharacter::SetDrawShadowFlag
void CCharacter::SetDrawShadowFlag(bool &bDrawShadow) {
  (this->m_data).m_bDrawShadow = bDrawShadow;
  return;
}

// 0x3b3ff8 CCharacter::GetDrawShadowFlag
bool CCharacter::GetDrawShadowFlag() {
  return (this->m_data).m_bDrawShadow;
}

// 0x3b4000 CCharacter::StartDecomposing
void CCharacter::StartDecomposing() {
  (this->m_data).m_startDecomposeTime =
       (float)((CGameTime *)(_7hamster_g_aSingletons[ESingletonType_Time]))->m_nGameFrame * 0.008333334f;
  return;
}

// 0x3b4028 CCharacter::GetPosition
struct MAv4 CCharacter::GetPosition() {
  return AP_VEC<MAv4>((this->m_data).m_m4Matrix.m_Matrix.col[3]);
}

// 0x3b4030 CCharacter::GetHeading
MAreal CCharacter::GetHeading() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 v4;
  IVehicle *pIVar1;
  MAreal MVar2;
  
  pIVar1 = (this->m_data).m_vehicle.m_pPointer;
  if (pIVar1 == nullptr) {
    MVar2 = maATan2(AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[2])[0], AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[2])[2]);
  }
  else {
    MVar2 = (pIVar1)->GetHeading();
  }
  return MVar2;
}

// 0x3b4080 CCharacter::GetHeadingVector
struct MAv4 CCharacter::GetHeadingVector() {
  return AP_VEC<MAv4>((this->m_data).m_m4Matrix.m_Matrix.col[2]);
}

// 0x3b4088 CCharacter::GetSpeed
MAreal CCharacter::GetSpeed() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal result;
  MAv4 velocity;
  
  velocity = (this)->GetVelocity();
  return SQRT(AP_F4(velocity.m_Vector)[0] * AP_F4(velocity.m_Vector)[0] + AP_F4(velocity.m_Vector)[1] * AP_F4(velocity.m_Vector)[1] + AP_F4(velocity.m_Vector)[2] * AP_F4(velocity.m_Vector)[2] + AP_F4(velocity.m_Vector)[3] * AP_F4(velocity.m_Vector)[3]);
}

// 0x3b40d8 CCharacter::GetVelocity
struct MAv4 CCharacter::GetVelocity() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal dummy;
  IVehicle *pIVar1;
  MAv4 MVar2;
  
  pIVar1 = (this->m_data).m_vehicle.m_pPointer;
  if (pIVar1 == (IVehicle *)0x0) {
    AP_F4(MVar2.m_Vector)[1] =
         (AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[1] - AP_F4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[3])[1]) * 30.0f;
    AP_F4(MVar2.m_Vector)[0] =
         (AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[0] - AP_F4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[3])[0]) * 30.0f;
    AP_F4(MVar2.m_Vector)[2] =
         (AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[2] - AP_F4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[3])[2]) * 30.0f;
    AP_F4(MVar2.m_Vector)[3] =
         (AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[3] - AP_F4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[3])[3]) * 30.0f;
  }
  else {
    MVar2 = (pIVar1)->GetVelocity();
  }
  return AP_VEC<MAv4>(MVar2.m_Vector);
}

// 0x3b4138 CCharacter::movingObjectWidth
float CCharacter::movingObjectWidth() {
  return 1.0f;
}

// 0x3b4148 CCharacter::movingObjectLength
float CCharacter::movingObjectLength() {
  return 1.0f;
}

// 0x3b4158 CCharacter::movingObjectHeight
float CCharacter::movingObjectHeight() {
  return 1.0f;
}

// 0x3b4168 CCharacter::GetMatrix
struct MAm4 CCharacter::GetMatrix() {
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  float fVar1;
  float fVar2;
  float fVar3;
  
  fVar1 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[0])[1];
  fVar2 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[0])[2];
  fVar3 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[0])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[0], AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[0])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[1])[1];
  fVar2 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[1])[2];
  fVar3 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[1])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[1], AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[1])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[2])[1];
  fVar2 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[2])[2];
  fVar3 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[2])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[2], AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[2])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[1];
  fVar2 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[2];
  fVar3 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[3], AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[0], fVar1, fVar2, fVar3);
  return __ret;
}

// 0x3b4190 CCharacter::residentAreaDependantPosition
struct MAv2 CCharacter::residentAreaDependantPosition() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 position;
	// MAreal result;
	// struct MAv2 result;
	MAv4 v4Position = this->GetPosition();
	float pos[4];
	memcpy(pos, &v4Position.m_Vector, 16);
	MAv2 result;
	result.m_Vector.v[0] = pos[0];
	result.m_Vector.v[1] = pos[2];
	return result;
}

// 0x3b4200 CCharacter::residentAreaDependantRadius
float CCharacter::residentAreaDependantRadius() {
  return 1.0f;
}

// 0x3b4218 CCharacter::GetRenderingInfo
struct CCharacterRendering &CCharacter::GetRenderingInfo() {
  return (this->m_data).m_CharacterRendering;
}

// 0x3b4518 CharacterInterfaces::~CharacterInterfaces
CharacterInterfaces::~CharacterInterfaces() {


  return;
}

