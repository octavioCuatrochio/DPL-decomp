// STATUS: PORTED untested: 0x181da0(PS2 loops/crashes on random input; reviewed vs asm) 0x39f2d8 0x39f308 0x39f368 0x39f3a8 0x39f3d8 0x39f408(PS2 crashed; same +0x14 IMovingObject thunk pattern as passing GetVelocity)
// bucket: vecmath   PS2 file: Projects/Driver4/Life/CLifePlayer.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/CLifePlayer.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x181da0 CLifePlayer::Initialise
struct CAutoPtr_ILifePlayer_int_ CLifePlayer::Initialise(struct CAutoPtr_ILifeInstance_Character_int_ piCharacter) {
	// locals in the PS2 build (incl. inlined callees):
	MovingObjectManagerElementClass element;
	this->m_piCharacter.m_pPointer = piCharacter.m_pPointer;
	element.m_type = MovingObjectManagerTypePlayer;
	element.m_ptr.m_pPointer = (IMovingObject *)this;
	((MovingObjectManagerClass *)(_7hamster_g_aSingletons[0x6f]))->addMovingObject(element);
	// inlined hamster::CreateObject<> template: object then the debug name lookup
	CPlayerDriverBehaviour *behaviour = (CPlayerDriverBehaviour *)hamster__CreateObject(EFactoryType_PlayerDriverBehaviour);
	hamster__GetFactoryName(EFactoryType_PlayerDriverBehaviour);
	CCharacter *character = piCharacter.m_pPointer->GetCharacter();
	CAutoPtr_ICharacter_int_ characterPtr;
	characterPtr.m_pPointer = (ICharacter *)character;
	CAutoPtr_IPlayerDriverBehaviour_int_ result = behaviour->Initialise(characterPtr);
	this->m_piDriverBehaviour.m_pPointer = result.m_pPointer;
	((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->RegisterPlayer((IPlayer *)this);
	this->m_bEnabled = true;
	LifePlayerCreationEvent creationEvent;
	creationEvent.position = this->CLifePlayer::GetPosition();
	_Q310fuz_detail5eventt10list_entry1Z23LifePlayerCreationEvent_end.next->fuz_event_receiver_call(creationEvent);
	return CAutoPtr_ILifePlayer_int_{(decltype(CAutoPtr_ILifePlayer_int_::m_pPointer))((ILifePlayer *)this)};
}

// 0x181fb8 CLifePlayer::~CLifePlayer
CLifePlayer::~CLifePlayer() {
	// locals in the PS2 build (incl. inlined callees):
	// struct void_hamster__SHamsterDelete d;
	// struct IMovingObject &movingObject;
	// struct IMovingObject *pToCopy;
	// struct IMovingObject *from;
	// struct IMovingObject *p;
	// int __in_chrg;
  MovingObjectManagerElementClass aMStack_40 [2];
  void_hamster__SHamsterDelete d;

  ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->CLifeSystem::UnregisterPlayer((IPlayer *)this);
  d = void_hamster__SHamsterDelete();
  (&d)->operator()((this->m_piDriverBehaviour).m_pPointer);
  aMStack_40[0].m_type = MovingObjectManagerTypePlayer;
  aMStack_40[0].m_ptr.m_pPointer = (IMovingObject *)this;
  ((MovingObjectManagerClass *)(_7hamster_g_aSingletons[0x6f]))->MovingObjectManagerClass::removeMovingObject((aMStack_40)[0]);

  return;
}

// 0x182050 CLifePlayer::Enable
void CLifePlayer::Enable() {
  this->m_bEnabled = true;
  ((IUserCommandProxy *)_7hamster_g_aSingletons[EObjectType_UserCommandProxy])->IssueCommand((char *)"enablepausecontrol", CAutoPtr_IUserCommand_int_{nullptr});
  ((VisualsInputManager *)(_7hamster_g_aSingletons[0x75]))->VisualsInputManager::EnableAction(EInputAction_Camera_Change);
  return;
}

// 0x1820b0 CLifePlayer::Disable
void CLifePlayer::Disable() {
  this->m_bEnabled = false;
  ((IUserCommandProxy *)_7hamster_g_aSingletons[EObjectType_UserCommandProxy])->IssueCommand((char *)"disablepausecontrol", CAutoPtr_IUserCommand_int_{nullptr});
  ((VisualsInputManager *)(_7hamster_g_aSingletons[0x75]))->VisualsInputManager::DisableAction(EInputAction_Camera_Change);
  return;
}

// 0x182108 CLifePlayer::GetEnabled
bool CLifePlayer::GetEnabled() {
  return this->m_bEnabled;
}

// 0x182110 CLifePlayer::GetMaxHealth
float CLifePlayer::GetMaxHealth() {
  float fVar1;
  bool isCheatActive;
  
  isCheatActive = ((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->IsCheatActive(eCheat_ExtraHealth);
  fVar1 = 1.5f;
  if (!isCheatActive) {
    fVar1 = 1.0f;
  }
  return fVar1;
}

// 0x182148 CLifePlayer::Step
void CLifePlayer::Step() {
  IPlayerDriverBehaviour *pIVar1;
  
  if (this->m_bEnabled != false) {
    pIVar1 = (this->m_piDriverBehaviour).m_pPointer;
    if (pIVar1 != nullptr) {
      (pIVar1)->Step();
    }
  }
  return;
}

// 0x182188 CLifePlayer::OverrideShootingCoordinates
void CLifePlayer::OverrideShootingCoordinates(struct CAutoPtr_const_IGetShootingCoordinates_int_ pi) {
  return;
}

// 0x182190 CLifePlayer::GetCharacter
struct CAutoPtr_CCharacter_int_ CLifePlayer::GetCharacter() {
  ILifeInstance_Character *pIVar1;
  CCharacter *pCVar3;
  
  pIVar1 = (this->m_piCharacter).m_pPointer;
  pCVar3 = (pIVar1)->GetCharacter();
  return CAutoPtr_CCharacter_int_{(decltype(CAutoPtr_CCharacter_int_::m_pPointer))(pCVar3)};
}

// 0x1821c0 CLifePlayer::GetCharacter
struct CAutoPtr_const_CCharacter_int_ CLifePlayer::GetCharacter__c() {
  ILifeInstance_Character *pIVar1;
  CCharacter *pCVar3;
  
  pIVar1 = (this->m_piCharacter).m_pPointer;
  pCVar3 = (pIVar1)->GetCharacter();
  return CAutoPtr_const_CCharacter_int_{(decltype(CAutoPtr_const_CCharacter_int_::m_pPointer))(pCVar3)};
}

// 0x1821f0 CLifePlayer::GetPosition
struct MAv4 CLifePlayer::GetPosition() {
	ILifeInstance_Character *p = this->m_piCharacter.m_pPointer;
	CharacterInstanceActorInterfaces *actor = p;
	IGetPosition *getPosition = (p == nullptr) ? nullptr : static_cast<QueryGameInterface_IGetPosition_ *>(actor);
	return getPosition->GetPosition();
}

// 0x182228 CLifePlayer::SetPlayerPosition
void CLifePlayer::SetPlayerPosition(MAv4ref position) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 matrix;
  ILifeInstance_Character *pIVar1;
  CCharacter *pCVar3;
  CCharacter *this_00;
  MAm4 matrix;
  
  pIVar1 = (this->m_piCharacter).m_pPointer;
  pCVar3 = (pIVar1)->GetCharacter();
  matrix = (pCVar3)->GetMatrix();
  AP_F4(matrix.m_Matrix.col[3])[0] = AP_F4(position.m_Vector)[0];
  AP_F4(matrix.m_Matrix.col[3])[1] = AP_F4(position.m_Vector)[1];
  AP_F4(matrix.m_Matrix.col[3])[2] = AP_F4(position.m_Vector)[2];
  AP_F4(matrix.m_Matrix.col[3])[3] = AP_F4(position.m_Vector)[3];
  (pCVar3)->SetMatrix(matrix);
  return;
}

// 0x1822a0 CLifePlayer::GetPlayerInstance
struct CAutoPtr_ILifeInstance_Character_int_ CLifePlayer::GetPlayerInstance() {
  return CAutoPtr_ILifeInstance_Character_int_{(decltype(CAutoPtr_ILifeInstance_Character_int_::m_pPointer))((this->m_piCharacter).m_pPointer)};
}

// 0x39f2d0 CLifePlayer::GetDriverBehaviour
struct CAutoPtr_IPlayerDriverBehaviour_int_ CLifePlayer::GetDriverBehaviour() {
  return CAutoPtr_IPlayerDriverBehaviour_int_{(decltype(CAutoPtr_IPlayerDriverBehaviour_int_::m_pPointer))((this->m_piDriverBehaviour).m_pPointer)};
}

// 0x39f2d8 CLifePlayer::GetHeading
MAreal CLifePlayer::GetHeading() {
	IMovingObject *mo = static_cast<QueryGameInterface_IMovingObject_ *>(static_cast<CharacterInstanceActorInterfaces *>(this->m_piCharacter.m_pPointer));
	return mo->GetHeading();
}

// 0x39f308 CLifePlayer::GetSpeed
MAreal CLifePlayer::GetSpeed() {
	IMovingObject *mo = static_cast<QueryGameInterface_IMovingObject_ *>(static_cast<CharacterInstanceActorInterfaces *>(this->m_piCharacter.m_pPointer));
	return mo->GetSpeed();
}

// 0x39f338 CLifePlayer::GetVelocity
struct MAv4 CLifePlayer::GetVelocity() {
	IMovingObject *mo = static_cast<QueryGameInterface_IMovingObject_ *>(static_cast<CharacterInstanceActorInterfaces *>(this->m_piCharacter.m_pPointer));
	return mo->GetVelocity();
}

// 0x39f368 CLifePlayer::GetMatrix
struct MAm4 CLifePlayer::GetMatrix() {
	IMovingObject *mo = static_cast<QueryGameInterface_IMovingObject_ *>(static_cast<CharacterInstanceActorInterfaces *>(this->m_piCharacter.m_pPointer));
	return mo->GetMatrix();
}

// 0x39f3a8 CLifePlayer::movingObjectWidth
float CLifePlayer::movingObjectWidth() {
	IMovingObject *mo = static_cast<QueryGameInterface_IMovingObject_ *>(static_cast<CharacterInstanceActorInterfaces *>(this->m_piCharacter.m_pPointer));
	return mo->movingObjectWidth();
}

// 0x39f3d8 CLifePlayer::movingObjectLength
float CLifePlayer::movingObjectLength() {
	IMovingObject *mo = static_cast<QueryGameInterface_IMovingObject_ *>(static_cast<CharacterInstanceActorInterfaces *>(this->m_piCharacter.m_pPointer));
	return mo->movingObjectLength();
}

// 0x39f408 CLifePlayer::movingObjectHeight
float CLifePlayer::movingObjectHeight() {
	IMovingObject *mo = static_cast<QueryGameInterface_IMovingObject_ *>(static_cast<CharacterInstanceActorInterfaces *>(this->m_piCharacter.m_pPointer));
	return mo->movingObjectHeight();
}

