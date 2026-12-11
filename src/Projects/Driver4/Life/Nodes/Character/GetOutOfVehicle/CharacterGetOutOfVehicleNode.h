// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/Character/GetOutOfVehicle/CharacterGetOutOfVehicleNode.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Character/GetOutOfVehicle/CharacterGetOutOfVehicleNode.h
#include "dpl.h"

// 0x3a5140 Life::Node::Character::GetOutOfVehicle::Class::lifeActorCharacterConstrainPositionChangeCallBack
bool Life__Node__Character__GetOutOfVehicle__Class::lifeActorCharacterConstrainPositionChangeCallBack(unsigned int gameStepIndex) {
	return true;
}

// 0x3a5148 Life::Node::Character::GetOutOfVehicle::Class::lifeActorCharacterVehiclePtrCallBack
struct CAutoPtr_CLifeActor_Vehicle_int_ Life__Node__Character__GetOutOfVehicle__Class::lifeActorCharacterVehiclePtrCallBack(unsigned int gameStepIndex) {
	struct CAutoPtr_CLifeActor_Vehicle_int_ result;
	result.m_pPointer = nullptr;
	return result;
}

// 0x3a5150 Life::Node::Character::GetOutOfVehicle::Class::lifeActorCharacterVehicleDoorCallBack
EVehicleDoor Life__Node__Character__GetOutOfVehicle__Class::lifeActorCharacterVehicleDoorCallBack(unsigned int gameStepIndex) {
	return EVehicleDoor_FrontLeft;
}
