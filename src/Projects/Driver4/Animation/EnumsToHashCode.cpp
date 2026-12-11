// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Animation/EnumsToHashCode.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Animation/EnumsToHashCode.cpp
#include <cstring>
#include "dpl.h"

// the era tag searched in the animations file name (PS2 0x42d430, asm 0x15b13c)
static const char *const kNowEraTag = "now";

// Hash of animType in folder; 0 if there is no folder or no such animation.
static uint32 FindHashInFolder(struct sPerFolder *folder, eAnimType animType) {
	if (folder != nullptr) {
		for (int i = 0; i < folder->m_numAnims; i++) {
			if (folder->m_anims[i].m_animtype == animType) {
				return folder->m_anims[i].m_hashCode;
			}
		}
	}
	return 0;
}

// One attempt for a vehicle: vehicles 1..13 use the vehicle table, others the character table.
static uint32 FindHashForVehicle(EType__10_7258 era, eCharAnimType charAnimType, Type__6_7852 vehicleType,
                                 int charWeapon, int vehicleWeapon, int position, eAnimType animType) {
	int selector = charAnimType;
	if ((int)vehicleType > 0 && (int)vehicleType < 14) {
		selector = (int)vehicleType + 0xaf;
	}
	if (vehicleType == NumberOfClasses) {
		return 0;
	}
	if (selector < eCharAnimType_End) {
		return FindHashInFolder(TheCharacterEnumToHashTable[era][charAnimType][charWeapon], animType);
	}
	return FindHashInFolder(TheVehicleEnumToHashTable[era][vehicleType][vehicleWeapon][position], animType);
}

// 0x15a710 GetBestHashCodeInternal
uint32 GetBestHashCodeInternal(EType__10_7258 era, eCharAnimType charAnimType, Type__6_7852 vehicleType, eWeaponAnimType weaponAnimType, eCharPositionType positionType, eAnimType animType) {
	uint32 hash = 0;
	int weapon = weaponAnimType;
	int position = positionType;

	if (vehicleType != None) {
		if (weapon > 0) {
			hash = FindHashForVehicle(era, charAnimType, vehicleType, weapon, weapon, position, animType);
			if (hash != 0) return hash;
			hash = FindHashForVehicle(era, charAnimType, vehicleType, weapon, weapon, 0, animType);
			if (hash != 0) return hash;
			hash = FindHashForVehicle(era, charAnimType, vehicleType, 0, 0, position, animType);
			if (hash != 0) return hash;
			hash = FindHashForVehicle(era, charAnimType, vehicleType, 0, 0, 0, animType);
			if (hash != 0) return hash;
			hash = FindHashInFolder(TheVehicleEnumToHashTable[era][10][weapon][position], animType);
			if (hash != 0) return hash;
			hash = FindHashInFolder(TheVehicleEnumToHashTable[era][10][weapon][0], animType);
			if (hash != 0) return hash;
		} else {
			hash = FindHashForVehicle(era, charAnimType, vehicleType, 0, 0, position, animType);
			if (hash != 0) return hash;
			hash = FindHashForVehicle(era, charAnimType, vehicleType, 0, 0, 0, animType);
			if (hash != 0) return hash;
		}
		hash = FindHashInFolder(TheVehicleEnumToHashTable[era][10][0][position], animType);
		if (hash != 0) return hash;
		hash = FindHashInFolder(TheVehicleEnumToHashTable[era][10][0][0], animType);
		if (hash != 0) return hash;
	}

	if (weapon > 0) {
		if (charAnimType < eCharAnimType_End) {
			hash = FindHashInFolder(TheCharacterEnumToHashTable[era][charAnimType][weapon], animType);
		} else {
			hash = FindHashInFolder(TheVehicleEnumToHashTable[era][0][weapon][0], animType);
		}
		if (hash != 0) return hash;
	}

	if (charAnimType < eCharAnimType_End) {
		return FindHashInFolder(TheCharacterEnumToHashTable[era][charAnimType][0], animType);
	}
	return FindHashInFolder(TheVehicleEnumToHashTable[era][0][0][0], animType);
}

// 0x15b0e0 GetBestHashCode
uint32 GetBestHashCode(eCharAnimType charAnimType, eCharAnimType skinGenericAnimType, Type__6_7852 vehicleType, eWeaponAnimType weaponAnimType, eCharPositionType positionType, eAnimType animType, bool overlay) {
	EType__10_7258 era = Then;
	if (strstr(gs_LevelList.GetAnimationsFilename(), kNowEraTag) != nullptr) {
		if (charAnimType == eCharAnimType_TheKid) {
			charAnimType = eCharAnimType_TheDriver;
		}
		era = Now;
	}
	uint32 hash = GetBestHashCodeInternal(era, skinGenericAnimType, vehicleType, weaponAnimType, positionType, animType);
	if (hash != 0) return hash;
	hash = GetBestHashCodeInternal(era, charAnimType, vehicleType, weaponAnimType, positionType, animType);
	if (hash != 0) return hash;
	hash = GetBestHashCodeInternal(era, eCharAnimType_GenericCharacter, vehicleType, weaponAnimType, positionType, animType);
	if (hash != 0) return hash;
	return FindHashInFolder(TheCharacterEnumToHashTable[era][eCharAnimType_GenericCharacter][0],
	                        overlay ? eAnimType_BindOverlay : eAnimType_Bind);
}

// 0x15b2c8 GetSpecificHashCode
uint32 GetSpecificHashCode(eCharAnimType skinGenericAnimType, eAnimType animType) {
	EType__10_7258 era = Then;
	if (strstr(gs_LevelList.GetAnimationsFilename(), kNowEraTag) != nullptr) {
		if (skinGenericAnimType == eCharAnimType_TheKid) {
			skinGenericAnimType = eCharAnimType_TheDriver;
		}
		era = Now;
	}
	if (skinGenericAnimType < eCharAnimType_End) {
		return FindHashInFolder(TheCharacterEnumToHashTable[era][skinGenericAnimType][0], animType);
	}
	return FindHashInFolder(TheVehicleEnumToHashTable[era][0][0][0], animType);
}
