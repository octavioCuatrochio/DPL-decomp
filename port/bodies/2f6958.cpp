	if (pVehicle->m_pDSecs != nullptr) {
		for (int i = 0; i < pVehicle->m_NumDS; i++) {
			cDamageSection &dsec = pVehicle->m_pDSecs->m_DSecs[i];
			digest.panelmorph[i][1] = dsec.damage[1];
			digest.panelmorph[i][0] = dsec.damage[0];
			digest.panelstate[i] = (eState)(uint)(ushort)dsec.state;
			digest.panelwindow[i] = (eWindowState)(uint)(unsigned char)dsec.window.state;
		}
	}
	for (uint wheel = 0; wheel < 8; wheel++) {
		digest.wheeloff[wheel] = pVehicle->m_damagewheels.CVehicle__sDamageWheelHolder::WheelDetached(wheel);
		digest.wheelshot[wheel] = pVehicle->m_damagewheels.CVehicle__sDamageWheelHolder::TyreShot(wheel);
	}
	for (int lamp = 0; lamp < 20; lamp++) {
		digest.lampsmashed[lamp] = pVehicle->m_Lamps[lamp].bBroke;
	}
	sBulletHolder *bulletHoles = pVehicle->m_pBulletHoleMgr;
	if (bulletHoles != nullptr) {
		for (int panel = 0; panel < 20; panel++) {
			digest.bulletholes[panel] = 0;
			for (int bucket = 0; bucket < 8; bucket++) {
				for (int material = 0; material < 2; material++) {
					digest.bulletholes[panel] = digest.bulletholes[panel] + bulletHoles->m_PanelData[panel].m_nActive[material][bucket];
				}
			}
		}
	}
