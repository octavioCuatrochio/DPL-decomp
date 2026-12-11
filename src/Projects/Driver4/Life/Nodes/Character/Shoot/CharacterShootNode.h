// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/Character/Shoot/CharacterShootNode.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Character/Shoot/CharacterShootNode.h
#include "dpl.h"

// 0x3a5018 Life::Node::Character::Shoot::Class::lifeActorCharacterShootIfWeaponDrawnCallBack
bool Life__Node__Character__Shoot__Class::lifeActorCharacterShootIfWeaponDrawnCallBack(unsigned int unused0) {
	bool shoot = false;
	if (!m_usingActorset) {
		shoot = m_actorCharacterShoot;
	} else {
		int index = m_charactersWhoHaveCheckedCallback;
		m_charactersWhoHaveCheckedCallback = index + 1;
		if (m_characterToFireSuccessFor == index) {
			shoot = m_actorCharacterShoot;
		}
		int size = m_actorSet.SizeOfSet();
		if (m_charactersWhoHaveCheckedCallback == size) {
			m_charactersWhoHaveCheckedCallback = 0;
		}
	}
	return shoot;
}
