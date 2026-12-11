// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Ai/Manager/Character/AIManagerCharacter.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/Manager/Character/AIManagerCharacter.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x113bb0 AIManagerCharacterClass::AIManagerCharacterInitialise
bool AIManagerCharacterClass::AIManagerCharacterInitialise(AIVehicleAutoPtrClass AIVehicleAutoPtr, struct CAutoPtr_const_IVehicleSpecification_int_ vehicleSpecificationAutoPtr, bool goingToGetOut, float timeToGetOut, ECharacterType characterType) {
	this->m_AIVehicleAutoPtr.m_pPointer = AIVehicleAutoPtr;
	this->m_goingToGetOut = goingToGetOut;
	this->m_timeToGetOut = timeToGetOut;
	CAutoPtr_IVehicle_int_ vehicle = AIVehicleAutoPtr->vehicleAutoPtr();
	CCharacterManager *characterManager = (CCharacterManager *)_7hamster_g_aSingletons[0x71];
	if (vehicle.m_pPointer == nullptr) {
		this->m_VirtualCharacter.m_eCharacterType = characterType;
		return true;
	}
	MAv4 offset;
	AP_SET4(offset.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	AIVehicleAutoPtr->vehicleSpecificationGetMarkerPosition(offset, PT_COSMETIC, PST_BRAKELIGHT);
	vehicle = AIVehicleAutoPtr->vehicleAutoPtr();
	CAutoPtr_ICharacter_int_ driver = vehicle.m_pPointer->GetDriver();
	if (driver.m_pPointer == nullptr) {
		return false;
	}
	vehicle = AIVehicleAutoPtr->vehicleAutoPtr();
	CAutoPtr_IWeapon_int_ noWeapon;
	noWeapon.m_pPointer = nullptr;
	CAutoPtr_ICharacter_int_ character = characterManager->CreateCharacter(characterType, vehicle, offset, eCharacterRole_Civilian, EVehicleDoor_FrontLeft, eACond_Default, eAState_Default, noWeapon, eWeaponAnimType_1Handed, 1.0f);
	this->m_characterAutoPtr.m_pPointer = character.m_pPointer;
	if (character.m_pPointer == nullptr) {
		return false;
	}
	CAutoPtr_CCharacter_int_ pCCharacter;
	pCCharacter.m_pPointer = (CCharacter *)character.m_pPointer;
	((AIPedestrianManager *)_7hamster_g_aSingletons[0x26])->registerCharacter(pCCharacter);
	return true;
}

// 0x113cf0 AIManagerCharacterClass::release
void AIManagerCharacterClass::release() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_ICharacter_int_ piToDelete1;
	// struct ICharacter *p;
	// struct ICharacter *from;
  int iVar1;
  void *pvVar2;
  CAutoPtr_const_ICharacter_int_ piToDelete1;
  
  pvVar2 = _7hamster_g_aSingletons[0x71];
  piToDelete1.m_pPointer = (this->m_characterAutoPtr).m_pPointer;
  (this->m_characterAutoPtr).m_pPointer = (ICharacter *)0x0;
  iVar1 = *(int *)pvVar2;
  ((CCharacterManager *)(pvVar2))->DeleteObject(piToDelete1);
  (this->m_characterAutoPtr).m_pPointer = (ICharacter *)0x0;
  return;
}

// 0x113d40 AIManagerCharacterClass::Devirtualise
bool AIManagerCharacterClass::Devirtualise() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 offset;
	// tVSCTEntry *pVSCT;
	// uint32 uiCharacterCategory;
	// uint128_t t1;
	// uint128_t t2;
  void *this_00;
  void *this_01;
  bool bVar1;
  CAutoPtr_IVehicle_int_ CVar2;
  CAutoPtr_const_IVehicleSpecification_int_ this_02;
  tVehicleModelUID tvuidin;
  tVSCTEntry *pVSCT;
  ECharacterType EVar4;
  CAutoPtr_ICharacter_int_ CVar5;
  AIVehicleClass *this_03;
  CAutoPtr_CCharacter_int_ pCCharacter;
  uint32 uiIncludeCategories;
  MAv4 offset;
  
  this_00 = _7hamster_g_aSingletons[0x71];
  uiIncludeCategories = 0x800;
  AP_F4(offset.m_Vector)[0] = 0.0f;
  AP_F4(offset.m_Vector)[1] = 0.0f;
  AP_F4(offset.m_Vector)[2] = 0.0f;
  AP_F4(offset.m_Vector)[3] = 1.0f;
  ((AIVehicleClass *)((this->m_AIVehicleAutoPtr).m_pPointer))->AIVehicleClass::vehicleSpecificationGetMarkerPosition(offset, PT_COSMETIC, PST_BRAKELIGHT);
  this_01 = _7hamster_g_aSingletons[0xc3];
  CVar2 = ((AIVehicleClass *)((this->m_AIVehicleAutoPtr).m_pPointer))->AIVehicleClass::vehicleAutoPtr();
  this_02 = ((CVar2.m_pPointer))->GetSpecification();
  tvuidin = ((CVehicleSpecification *)((CVehicleSpecification *)this_02.m_pPointer))->CVehicleSpecification::GetVehicleType();
  pVSCT = ((CVSCTManager *)(this_01))->CVSCTManager::GetVSCTEntry(tvuidin);
  if (pVSCT != (tVSCTEntry *)0x0) {
    switch(pVSCT->vehicleGroup) {
    case '\0':
    case '\x01':
      uiIncludeCategories = 0x850;
      break;
    case '\x02':
    case '\x05':
    case '\a':
      uiIncludeCategories = 0x830;
      break;
    default:
      uiIncludeCategories = 0x810;
      break;
    case '\x06':
      uiIncludeCategories = 0x890;
    }
  }
  bVar1 = ((CCharacterCategoryManager *)(_7hamster_g_aSingletons[0x72]))->CCharacterCategoryManager::IsCharacterValidForCreation((this->m_VirtualCharacter).m_eCharacterType);
  if (bVar1) {
    this_03 = (this->m_AIVehicleAutoPtr).m_pPointer;
  }
  else {
    EVar4 = ((CCharacterManager *)(this_00))->CCharacterManager::GetCharacterTypeFromCategory(1, uiIncludeCategories, 0, false, false);
    (this->m_VirtualCharacter).m_eCharacterType = EVar4;
    this_03 = (this->m_AIVehicleAutoPtr).m_pPointer;
  }
  EVar4 = (this->m_VirtualCharacter).m_eCharacterType;
  CVar2 = ((AIVehicleClass *)(this_03))->AIVehicleClass::vehicleAutoPtr();
  do {
    CVar5 = ((CCharacterManager *)(this_00))->CCharacterManager::CreateCharacter(EVar4, CVar2, offset, eCharacterRole_Civilian, EVehicleDoor_FrontLeft, eACond_Default, eAState_Default, CAutoPtr_IWeapon_int_{(decltype(CAutoPtr_IWeapon_int_::m_pPointer))(0x0)}, eWeaponAnimType_Bad, 1.0f);
    (this->m_characterAutoPtr).m_pPointer = CVar5.m_pPointer;
    if ((this->m_characterAutoPtr).m_pPointer != (ICharacter *)0x0) {
      pCCharacter.m_pPointer = (CCharacter *)(this->m_characterAutoPtr).m_pPointer;
LAB_00113f00:
                    /* end of inlined section */
      if (pCCharacter.m_pPointer != (CCharacter *)0x0) {
        ((AIPedestrianManager *)(_7hamster_g_aSingletons[0x26]))->AIPedestrianManager::registerCharacter(pCCharacter);
      }
      return pCCharacter.m_pPointer != (CCharacter *)0x0;
    }
    bVar1 = ((AIPedestrianManager *)(_7hamster_g_aSingletons[0x26]))->AIPedestrianManager::deleteLeastSignificantPedestrian();
    if (!bVar1) {
      pCCharacter.m_pPointer = (CCharacter *)(this->m_characterAutoPtr).m_pPointer;
      goto LAB_00113f00;
    }
    EVar4 = (this->m_VirtualCharacter).m_eCharacterType;
    CVar2 = ((AIVehicleClass *)((this->m_AIVehicleAutoPtr).m_pPointer))->AIVehicleClass::vehicleAutoPtr();
  } while( true );
}

// 0x114050 AIManagerCharacterClass::AIManagerCharacterClass
AIManagerCharacterClass::AIManagerCharacterClass() {
  float fVar1;
  ECharacterType playerAvatar2;
  
                    /* end of inlined section */
  (this->m_characterAutoPtr).m_pPointer = nullptr;

  playerAvatar2 = ((CCharacterCategoryManager *)(_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager]))->GetPlayerAvatar();
  (this->m_VirtualCharacter).m_eCharacterType = playerAvatar2;
  fVar1 = 3.40282347e+38f;
  this->m_goingToGetOut = false;
  this->m_timeToGetOut = fVar1;
}

// 0x1140a8 AIManagerCharacterClass::~AIManagerCharacterClass
AIManagerCharacterClass::~AIManagerCharacterClass() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;

  ((CCharacterTargetManager *)(_7hamster_g_aSingletons[ESingletonType_CharacterTargetManager]))->Notify_Deletion(this, ETarget_AICharacter);

  return;
}

// 0x114110 AIManagerCharacterClass::AIManagerCharacterCharacterAutoPtr
struct CAutoPtr_ICharacter_int_ AIManagerCharacterClass::AIManagerCharacterCharacterAutoPtr() {
  return CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))((this->m_characterAutoPtr).m_pPointer)};
}

// 0x114118 AIManagerCharacterClass::GetAIVehicleAutoPtr
struct CAutoPtr_const_AIVehicleClass_int_ AIManagerCharacterClass::GetAIVehicleAutoPtr() {
  return CAutoPtr_const_AIVehicleClass_int_{(decltype(CAutoPtr_const_AIVehicleClass_int_::m_pPointer))((this->m_AIVehicleAutoPtr).m_pPointer)};
}

// 0x114120 AIManagerCharacterClass::SetAIVehicleAutoPtr
void AIManagerCharacterClass::SetAIVehicleAutoPtr(struct CAutoPtr_AIVehicleClass_int_ inAIVehicleAutoPtr) {
  (this->m_AIVehicleAutoPtr).m_pPointer = inAIVehicleAutoPtr.m_pPointer;
  return;
}

// 0x114128 AIManagerCharacterClass::AIManagerCharacterGoingToGetOut
bool AIManagerCharacterClass::AIManagerCharacterGoingToGetOut() {
  return this->m_goingToGetOut;
}

// 0x114130 AIManagerCharacterClass::AIManagerCharacterTimeToGetOut
float AIManagerCharacterClass::AIManagerCharacterTimeToGetOut() {
  return this->m_timeToGetOut;
}

// 0x114138 AIManagerCharacterClass::AIManagerCharacterDecrementTimeToGetOut
void AIManagerCharacterClass::AIManagerCharacterDecrementTimeToGetOut(float timeSinceLastAIManagerCharacterDecrementTimeToGetOut) {
  this->m_timeToGetOut = this->m_timeToGetOut - timeSinceLastAIManagerCharacterDecrementTimeToGetOut
  ;
  return;
}

// 0x114148 AIManagerCharacterClass::residentAreaDependantPosition
struct MAv2 AIManagerCharacterClass::residentAreaDependantPosition() {
	if (this->m_characterAutoPtr.m_pPointer != nullptr) {
		return static_cast<ResidentAreaDependantInterface *>(this->m_characterAutoPtr.m_pPointer)->residentAreaDependantPosition();
	}
	return static_cast<ResidentAreaDependantInterface *>(this->m_AIVehicleAutoPtr.m_pPointer)->residentAreaDependantPosition();
}

// 0x1141b0 AIManagerCharacterClass::residentAreaDependantRadius
float AIManagerCharacterClass::residentAreaDependantRadius() {
	if (this->m_characterAutoPtr.m_pPointer != nullptr) {
		return static_cast<ResidentAreaDependantInterface *>(this->m_characterAutoPtr.m_pPointer)->residentAreaDependantRadius();
	}
	return static_cast<ResidentAreaDependantInterface *>(this->m_AIVehicleAutoPtr.m_pPointer)->residentAreaDependantRadius();
}
