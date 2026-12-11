	/* pData is a serialised blob (byte-exact PS2 format), not a native struct */
	const uint8_t *blob = (const uint8_t *)pData;
	uint16_t sectionOffset;
	memcpy(&sectionOffset, blob + 6, 2);
	if (sectionOffset == 0xffff) {
		return;
	}
	const uint8_t *dataSrc = blob + sectionOffset;
	uint32_t flags;
	memcpy(&flags, dataSrc, 4);
	const uint8_t *damageSrc = dataSrc + dataSrc[1];
	const uint8_t *bulletSrc = damageSrc;
	if ((flags & 0x10000) != 0) {
		bulletSrc = damageSrc + damageSrc[1];
	}
	sCVehicleCreationData nVData;
	sCVehicleCreationDamage nVDData;
	sCVehicleCreationBullets nVBData;
	nVData.version = 7;
	nVData.size = 0x1c;
	nVData.isblownup = 0;
	nVData.useRGBtint = 0;
	nVData.tint = 0;
	nVData.hasbullets = 0;
	nVData.hasdamage = 0;
	nVDData.version = 3;
	nVDData.size = 0x28;
	nVBData.version = 2;
	nVData.RGBtint[0] = 1.0f;
	nVBData.size = 0x18;
	nVData.pad16 = 0;
	nVData.isoft = 1.0f;
	nVData.dbar = 0.0f;
	nVData.bdbar = 0.0f;
	nVData.RGBtint[2] = 1.0f;
	nVData.RGBtint[1] = 1.0f;
	nVDData.pad16 = 0;
	nVDData.damage[1][1] = 0.0f;
	nVDData.damage[1][0] = 0.0f;
	nVDData.damage[0][1] = 0.0f;
	nVDData.damage[0][0] = 0.0f;
	nVDData.shotwheel = 0;
	nVDData.detachwheel = 0;
	nVDData.detach = 0;
	nVDData.cdamage = 0.0f;
	nVDData.window[1] = 0;
	nVDData.window[0] = 0;
	nVBData.pad16 = 0;
	for (int i = 19; i >= 0; i--) {
		nVBData.holes[i] = 0;
	}
	uint8_t copySize = dataSrc[1] < 0x1d ? dataSrc[1] : 0x1c;
	memcpy(&nVData, dataSrc, copySize);
	if ((flags & 0x10000) != 0) {
		copySize = damageSrc[1] < 0x29 ? damageSrc[1] : 0x28;
		memcpy(&nVDData, damageSrc, copySize);
	}
	if ((flags >> 0x11 & 1) != 0) {
		copySize = bulletSrc[1] < 0x19 ? bulletSrc[1] : 0x18;
		memcpy(&nVBData, bulletSrc, copySize);
	}
	if (nVData.version < 5) {
		nVData.dbar = nVData.dbar * (1.0f / (float)this->m_NumDS);
	}
	this->SetTint((uint)nVData.tint);
	this->SetIValue(eDamageMultiplier, nVData.isoft);
	this->InitialiseDamageSections(nVData, nVDData);
	MAm4 dummy;
	AP_SET4(dummy.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(dummy.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
	AP_SET4(dummy.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
	AP_SET4(dummy.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
	cBulletDataReader reader;
	reader.m_pHeader = nullptr;
	reader.m_pBullets = nullptr;
	uint detachWheelMask = (uint)(ushort)nVDData.detachwheel;
	if ((flags >> 0x11 & 1) != 0 && this->m_pBullets != nullptr) {
		sBulletHolder *holder = this->m_pBulletHoleMgr;
		if (holder == nullptr) {
			this->GetBulletHolder();
			holder = this->m_pBulletHoleMgr;
		}
		if (holder != nullptr) {
			reader.m_pHeader = this->m_pBullets;
			reader.m_pBullets = nullptr;
			reader.FindBullets();
			if (this->m_NumDS != 0) {
				uint panel = 0;
				do {
					uint bulletCursor = 0;
					uint nextPanel = panel + 1;
					if (panel < reader.m_pHeader[1] && nVBData.holes[panel] != 0) {
						uint holeNumber = 1;
						bool more;
						do {
							while (true) {
								uint bulletsInPanel;
								if (nextPanel < reader.m_pHeader[1]) {
									bulletsInPanel = reader.m_pHeader[panel + 3] - reader.m_pHeader[panel + 2];
								} else {
									bulletsInPanel = *reader.m_pHeader - reader.m_pHeader[panel + 2];
								}
								if (bulletCursor < bulletsInPanel) {
									break;
								}
								bulletCursor = bulletCursor - bulletsInPanel;
							}
							if (reader.m_pBullets[reader.m_pHeader[panel + 2] + bulletCursor].m_bIsOnGlass == 0) {
								if (this->GetDamageSectionHolderIfNecessary()) {
									gpBulletedVehicle = this;
									this->m_pBulletHoleMgr->sBulletHolder::AddBulletHole(reader.m_pHeader[panel + 2] + bulletCursor, panel, &this->m_pDSecs->m_DSecs[panel], reader, this->m_RenderingPri, nullptr, dummy, this);
									gpBulletedVehicle = nullptr;
									bulletCursor = bulletCursor + 1;
								}
							} else {
								bulletCursor = bulletCursor + 1;
							}
							more = holeNumber < nVBData.holes[panel];
							holeNumber = holeNumber + 1;
						} while (more);
					}
					panel = nextPanel;
				} while (panel < (uint)this->m_NumDS);
			}
		}
	}
	for (uint wheel = 0; wheel < 8; wheel++) {
		if (((int)detachWheelMask >> (wheel & 0x1f) & 1U) != 0) {
			this->m_damagewheels.damagewheel[wheel].bOff = true;
			this->m_damagewheels.bTouched = true;
		}
		if (((int)(uint)(ushort)nVDData.shotwheel >> (wheel & 0x1f) & 1U) != 0) {
			this->m_damagewheels.damagewheel[wheel].bShot = true;
			this->m_damagewheels.bTouched = true;
		}
	}
	this->UpdateCrumpleZones(true);
	float idBar = nVData.dbar < 1.0f ? nVData.dbar : 1.0f;
	float bdBar = nVData.bdbar < 1.0f ? nVData.bdbar : 1.0f;
	this->m_IDBar = 0.0f < idBar ? idBar : 0.0f;
	this->m_BDBar = 0.0f < bdBar ? bdBar : 0.0f;
	bool blownUp = (bool)((flags >> 0x17) & 1);
	this->m_bKaboomed = blownUp;
	this->m_bExploded = blownUp;
