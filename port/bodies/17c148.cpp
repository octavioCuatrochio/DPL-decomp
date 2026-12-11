	CGameMenuLink *menuLink = (CGameMenuLink *)_7hamster_g_aSingletons[0x51];
	char *command = szCommand + 5;
	auto matches = [](const char *text, const char *prefix) {
		size_t length = strlen(prefix);
		return strncasecmp(text, prefix, length > 0x20 ? 0x20 : length) == 0;
	};

	if (matches(command, "enter")) {
		if (!isdisplaymsg) {
			((CMenuManager *)_7hamster_g_aSingletons[0x4f])->AddScreen((EMenu)6, (char *)"BuyAmmo", true);
			return;
		}
		if (!IsAnyWeaponCarriedAtAll()) {
			menuLink->SetState(eMenuState_Disabled);
		}
		return;
	}

	static const struct {
		const char *valueCommand;
		const char *buyCommand;
		EAmmo ammo;
		EPriceTag priceTag;
	} ammoTypes[] = {
		{"val_magnum", "magnum", eAmmo_Magnum, ePriceTag_Magnum},
		{"val_ar10", "ar10", eAmmo_AR10, ePriceTag_AR10},
		{"val_service9", "service9", eAmmo_Service9, ePriceTag_Service9},
		{"val_shotgun", "shotgun", eAmmo_Shotgun, ePriceTag_Shotgun},
		{"val_grenade", "grenade", eAmmo_Grenade, ePriceTag_Grenade},
		{"val_deserteagle", "deserteagle", eAmmo_DesertEagle, ePriceTag_DesertEagle},
		{"val_p90", "p90", eAmmo_P90, ePriceTag_P90},
		{"val_mp7", "mp7", eAmmo_MP7, ePriceTag_MP7},
		{"val_styeraug", "styeraug", eAmmo_StyerAug, ePriceTag_StyerAug},
		{"val_nowshotgun", "nowshotgun", eAmmo_NowShotgun, ePriceTag_NowShotgun},
		{"val_rpgs", "rpgs", eAmmo_RPGs, ePriceTag_RPGs},
		{"val_minigunmagazine", "minigunmagazine", eAmmo_MiniGunMagazine, ePriceTag_MiniGunMagazine},
	};
	// magazine size shown in the menu
	for (const auto &entry : ammoTypes) {
		if (matches(command, entry.valueCommand)) {
			menuLink->SetValue(GetAmmoShotsPerMagazine(entry.ammo));
			return;
		}
	}
	// buying ammo, or greying the entry out when the weapon is not carried
	for (const auto &entry : ammoTypes) {
		if (matches(command, entry.buyCommand)) {
			if (!isdisplaymsg) {
				AddScreenAccordingAmmoAvailability(entry.ammo, entry.priceTag);
				return;
			}
			if (!IsWeaponCarried(entry.ammo)) {
				menuLink->SetState(eMenuState_Disabled);
			}
			return;
		}
	}
