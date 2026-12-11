// STATUS: PORTED untested: 0x3a9048(PS2 crashes on every random input: null list node pointer); reviewed twice
// bucket: auto   PS2 file: Projects/Driver4/Life/Collectables/CollectableManager.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Collectables/CollectableManager.h
#include "dpl.h"

// 0x3a9048 CCollectableManager::~CCollectableManager
CCollectableManager::~CCollectableManager() {
	// empty in original: only member destructors (m_CollectedTokenString, then the list
	// walk with trivial element destruction), which C++ runs itself.
}
