// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/Character/FaceDrawTargetShoot/CharacterFaceDrawTargetShootNode.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Character/FaceDrawTargetShoot/CharacterFaceDrawTargetShootNode.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3a5368 Life::Node::Character::FaceDrawTargetShoot::Class::lifeActorCharacterTargetPositionCallBack
struct MAv4 Life__Node__Character__FaceDrawTargetShoot__Class::lifeActorCharacterTargetPositionCallBack(unsigned int unused0) {
  return AP_VEC<MAv4>(*&(this->m_actorCharacterTargetPosition).m_Vector);
}

// 0x3a5370 Life::Node::Character::FaceDrawTargetShoot::Class::lifeActorCharacterShootIfWeaponDrawnCallBack
bool Life__Node__Character__FaceDrawTargetShoot__Class::lifeActorCharacterShootIfWeaponDrawnCallBack(unsigned int unused0) {
  return this->m_actorCharacterShoot;
}

// 0x3a5378 Life::Node::Character::FaceDrawTargetShoot::Class::lifeActorCharacterWeaponDrawnCallBack
bool Life__Node__Character__FaceDrawTargetShoot__Class::lifeActorCharacterWeaponDrawnCallBack(unsigned int gameStepIndex) {
  return true;
}

// 0x3a5380 Life::Node::Character::FaceDrawTargetShoot::Class::lifeActorCharacterTargetInaccuracyCallBack
float Life__Node__Character__FaceDrawTargetShoot__Class::lifeActorCharacterTargetInaccuracyCallBack(unsigned int unused0) {
  return this->m_inaccuracy;
}

