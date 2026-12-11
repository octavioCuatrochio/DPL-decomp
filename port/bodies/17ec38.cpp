	static const EWeapons weapons[12] = {
		eWeapon70_Magnum, eWeapon70_AR10, eWeapon70_Uzi, eWeapon70_Shotgun,
		eWeapon70_GrenadeLauncher, eWeapon00_DesertEagle, eWeapon00_P90, eWeapon00_MP7,
		eWeapon00_Styer, eWeapon00_Bullpup, eWeapon00_HK69, eWeapon00_MiniGun,
	};
	if ((unsigned)eAmmo < (unsigned)eAmmo_End) {
		return weapons[eAmmo];
	}
	return eWeapon_Invalid;
