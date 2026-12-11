// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/Character/Crouch/CharacterCrouchNode.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Character/Crouch/CharacterCrouchNode.h
#include "dpl.h"

// 0x3a5238 Life::Node::Character::Crouch::Class::lifeActorCharacterCrouchCallBack
bool Life__Node__Character__Crouch__Class::lifeActorCharacterCrouchCallBack(unsigned int unused0, bool &returnCower) {
	returnCower = false;
	return true;
}
