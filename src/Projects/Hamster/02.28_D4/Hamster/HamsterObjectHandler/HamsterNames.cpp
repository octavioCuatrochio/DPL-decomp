// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/HamsterNames.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/HamsterNames.cpp
#include "dpl.h"

// 0x2a52e0 hamster::GetFactoryName
char *hamster__GetFactoryName(EFactoryType e) {
	return _7hamster_g_aFactoryNames[e];
}

// 0x2a52f8 hamster::GetCageName
char *hamster__GetCageName(ECageType e) {
	return _7hamster_g_aCageNames[e];
}

