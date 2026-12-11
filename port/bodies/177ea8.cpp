	if (!isdisplaymsg) {
		return;
	}
	CGameMenuLink *menuLink = (CGameMenuLink *)_7hamster_g_aSingletons[0x51];
	// default: category icon disabled
	EMenuState state = eMenuState_Disabled;
	if (m_piDisplayVehicle.m_pPointer != nullptr) {
		tVSCTEntry *entry = ((CVSCTManager *)_7hamster_g_aSingletons[0xc3])->GetVSCTEntry(m_SelectedVehicle);
		if (entry != nullptr) {
			uint8 group = entry->vehicleGroup;
			switch (atoi(szParameters)) {
			case 0:
				if (group == 0) {
					state = eMenuState_On;
				} else if (group == 1) {
					state = eMenuState_Off;
				}
				break;
			case 1:
				if (group == 5) {
					state = eMenuState_On;
				} else if (group == 4) {
					state = eMenuState_Off;
				}
				break;
			case 2:
				if (group == 3) {
					state = eMenuState_On;
				} else if (group == 6) {
					state = eMenuState_Off;
				}
				break;
			case 3:
				if (group == 7) {
					state = eMenuState_On;
				} else if (group == 2) {
					state = eMenuState_Off;
				}
				break;
			default:
				break;
			}
		}
	}
	menuLink->SetState(state);
