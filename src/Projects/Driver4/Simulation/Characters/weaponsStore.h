// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Simulation/Characters/weaponsStore.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Characters/weaponsStore.h
#include "dpl.h"

// 0x3b5778 CWeapon::~CWeapon
CWeapon::~CWeapon() {
	// empty in original: only the vtable reset to IInterface and the deleting-destructor
	// `__in_chrg & 1 -> delete`, both done by C++.
}

// 0x3b57b0 CWeapon::totalAmmo
uint32 CWeapon::totalAmmo() {
	return this->m_totalAmmo;
}

// 0x3b57b8 CWeapon::fireCounter
int32 CWeapon::fireCounter() {
	return this->m_fireCounter;
}
