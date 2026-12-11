// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/Character/Attack/CharacterAttackNode.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Character/Attack/CharacterAttackNode.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3a5438 Life::Node::Character::Attack::Class::lifeActorCharacterPositionChangePerGameStepCallBack
struct MAv4 Life__Node__Character__Attack__Class::lifeActorCharacterPositionChangePerGameStepCallBack(unsigned int unused0) {
  return AP_VEC<MAv4>(*&(this->m_attackerActorCharacterPositionChangePerGameStep).m_Vector);
}

// 0x3a5440 Life::Node::Character::Attack::Class::lifeActorCharacterConstrainPositionChangeCallBack
bool Life__Node__Character__Attack__Class::lifeActorCharacterConstrainPositionChangeCallBack(unsigned int unused0) {
  return false;
}

// 0x3a5448 Life::Node::Character::Attack::Class::lifeActorCharacterPhysicsObjectTypesCallBack
EPhysicsObjectTypes Life__Node__Character__Attack__Class::lifeActorCharacterPhysicsObjectTypesCallBack(ECollisionType &returnCollisionType) {
  returnCollisionType = ccmOBJECT_AND_LINE_COLLISION;
  return ePHOTStaticsAndDynamics;
}

// 0x3a5458 Life::Node::Character::Attack::Class::lifeActorCharacterCrouchCallBack
bool Life__Node__Character__Attack__Class::lifeActorCharacterCrouchCallBack(unsigned int unused0, bool &returnCower) {
  returnCower = this->m_attackerActorCharacterCrouchCower;
  return this->m_attackerActorCharacterCrouch;
}

// 0x3a5468 Life::Node::Character::Attack::Class::lifeActorCharacterStrafeAndWeaponDrawnCallBack
bool Life__Node__Character__Attack__Class::lifeActorCharacterStrafeAndWeaponDrawnCallBack(unsigned int unused0) {
  return this->m_attackerActorCharacterStrafeAndWeaponDrawn;
}

// 0x3a5470 Life::Node::Character::Attack::Class::lifeActorCharacterShootIfWeaponDrawnCallBack
bool Life__Node__Character__Attack__Class::lifeActorCharacterShootIfWeaponDrawnCallBack(unsigned int unused0) {
  return this->m_attackerActorCharacterShootIfWeaponDrawn;
}

// 0x3a5478 Life::Node::Character::Attack::Class::lifeActorCharacterMeleeCallBack
bool Life__Node__Character__Attack__Class::lifeActorCharacterMeleeCallBack(unsigned int unused0) {
  return this->m_attackerActorCharacterMelee;
}

// 0x3a5480 Life::Node::Character::Attack::Class::lifeActorCharacterWeaponDrawnCallBack
bool Life__Node__Character__Attack__Class::lifeActorCharacterWeaponDrawnCallBack(unsigned int unused0) {
  return true;
}

// 0x3a5488 Life::Node::Character::Attack::Class::lifeActorCharacterTargetInaccuracyCallBack
float Life__Node__Character__Attack__Class::lifeActorCharacterTargetInaccuracyCallBack(unsigned int unused0) {
  return this->m_inaccuracy;
}

