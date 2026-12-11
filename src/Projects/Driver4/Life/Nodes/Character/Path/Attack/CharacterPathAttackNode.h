// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/Character/Path/Attack/CharacterPathAttackNode.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Character/Path/Attack/CharacterPathAttackNode.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3a52f8 Life::Node::Character::PathAttack::Class::lifeActorCharacterPositionChangePerGameStepCallBack
struct MAv4 Life__Node__Character__PathAttack__Class::lifeActorCharacterPositionChangePerGameStepCallBack(unsigned int unused0) {
  return AP_VEC<MAv4>(*&(this->m_actorCharacterPositionChangePerGameStep).m_Vector);
}

// 0x3a5300 Life::Node::Character::PathAttack::Class::lifeActorCharacterConstrainPositionChangeCallBack
bool Life__Node__Character__PathAttack__Class::lifeActorCharacterConstrainPositionChangeCallBack(unsigned int gameStepIndex) {
  return true;
}

// 0x3a5308 Life::Node::Character::PathAttack::Class::lifeActorCharacterStrafeAndWeaponDrawnCallBack
bool Life__Node__Character__PathAttack__Class::lifeActorCharacterStrafeAndWeaponDrawnCallBack(unsigned int unused0) {
  return true;
}

// 0x3a5310 Life::Node::Character::PathAttack::Class::lifeActorCharacterTargetInaccuracyCallBack
float Life__Node__Character__PathAttack__Class::lifeActorCharacterTargetInaccuracyCallBack(unsigned int unused0) {
  return this->m_inaccuracy;
}

// 0x3a5318 Life::Node::Character::PathAttack::Class::lifeActorCharacterHeadingCallBack
float Life__Node__Character__PathAttack__Class::lifeActorCharacterHeadingCallBack(unsigned int gameStepIndex) {
  return this->m_initialActorCharacterHeading;
}

// 0x3a5320 Life::Node::Character::PathAttack::Class::lifeActorCharacterHeadingChangePerGameStepCallBack
float Life__Node__Character__PathAttack__Class::lifeActorCharacterHeadingChangePerGameStepCallBack(unsigned int unused0) {
  return 0.0f;
}

// 0x3a5330 Life::Node::Character::PathAttack::Class::lifeActorCharacterPhysicsObjectTypesCallBack
EPhysicsObjectTypes Life__Node__Character__PathAttack__Class::lifeActorCharacterPhysicsObjectTypesCallBack(ECollisionType &returnCollisionType) {
  returnCollisionType = this->m_collisionType;
  return this->m_physicsObjectType;
}

