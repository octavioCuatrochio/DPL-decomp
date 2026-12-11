// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/Character/Path/Move/CharacterPathMoveNode.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Character/Path/Move/CharacterPathMoveNode.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3a5298 Life::Node::Character::PathMove::Class::lifeActorCharacterPositionChangePerGameStepCallBack
struct MAv4 Life__Node__Character__PathMove__Class::lifeActorCharacterPositionChangePerGameStepCallBack(unsigned int unused0) {
  return AP_VEC<MAv4>(*&(this->m_actorCharacterPositionChangePerGameStep).m_Vector);
}

// 0x3a52a0 Life::Node::Character::PathMove::Class::lifeActorCharacterConstrainPositionChangeCallBack
bool Life__Node__Character__PathMove__Class::lifeActorCharacterConstrainPositionChangeCallBack(unsigned int gameStepIndex) {
  return true;
}

// 0x3a52a8 Life::Node::Character::PathMove::Class::lifeActorCharacterHeadingChangePerGameStepCallBack
float Life__Node__Character__PathMove__Class::lifeActorCharacterHeadingChangePerGameStepCallBack(unsigned int unused0) {
  return this->m_actorCharacterHeadingChangePerGameStep;
}

// 0x3a52b0 Life::Node::Character::PathMove::Class::lifeActorCharacterStrafeAndWeaponDrawnCallBack
bool Life__Node__Character__PathMove__Class::lifeActorCharacterStrafeAndWeaponDrawnCallBack(unsigned int unused0) {
  return (this->m_targetStrafeAndDrawWeaponActorCharacterPtr).m_pPointer !=
         (CLifeActor_Character *)0x0;
}

// 0x3a52c0 Life::Node::Character::PathMove::Class::lifeActorCharacterPhysicsObjectTypesCallBack
EPhysicsObjectTypes Life__Node__Character__PathMove__Class::lifeActorCharacterPhysicsObjectTypesCallBack(ECollisionType &returnCollisionType) {
  returnCollisionType = this->m_collisionType;
  return this->m_physicsObjectType;
}

