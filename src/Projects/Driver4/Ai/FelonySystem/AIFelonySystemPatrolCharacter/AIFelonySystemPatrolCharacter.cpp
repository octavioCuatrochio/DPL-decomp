// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Ai/FelonySystem/AIFelonySystemPatrolCharacter/AIFelonySystemPatrolCharacter.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/FelonySystem/AIFelonySystemPatrolCharacter/AIFelonySystemPatrolCharacter.cpp
#include "dpl.h"

// 0x13c7a0 AIFelonySystemPatrolCharacterClass::~AIFelonySystemPatrolCharacterClass
AIFelonySystemPatrolCharacterClass::~AIFelonySystemPatrolCharacterClass() {
	// The PS2 code calls Notify_Deletion on the CharacterTargetManager singleton (g_aSingletons[0x73]),
	// then frees `this` when (__in_chrg & 1), which C++ `delete` does.
	struct CCharacterTargetManager *targetManager =
		(struct CCharacterTargetManager *)_7hamster_g_aSingletons[0x73];
	targetManager->Notify_Deletion(this, ETarget_FelonyCharacter);
}
