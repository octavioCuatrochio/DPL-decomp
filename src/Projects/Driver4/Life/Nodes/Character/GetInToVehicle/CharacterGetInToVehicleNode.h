// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/Character/GetInToVehicle/CharacterGetInToVehicleNode.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Character/GetInToVehicle/CharacterGetInToVehicleNode.h
#include "dpl.h"

// 0x3a5100 Life::Node::Character::GetInToVehicle::Class::lifeActorCharacterConstrainPositionChangeCallBack
bool Life__Node__Character__GetInToVehicle__Class::lifeActorCharacterConstrainPositionChangeCallBack(unsigned int gameStepIndex) {
	return true;
}

// 0x3a5108 Life::Node::Character::GetInToVehicle::Class::lifeActorCharacterPhysicsObjectTypesCallBack
EPhysicsObjectTypes Life__Node__Character__GetInToVehicle__Class::lifeActorCharacterPhysicsObjectTypesCallBack(ECollisionType &returnCollisionType) {
	returnCollisionType = m_collisionType;
	return m_physicsObjectType;
}
