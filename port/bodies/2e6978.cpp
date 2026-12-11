	// Hand-written from the asm (0x2e6978; jump table at 0x44c110). Message payloads that have no
	// struct of their own in dpl.h get a local one with the PS2 layout (every field is 4 bytes wide,
	// sAnimatePanel is 16-aligned on both sides).
	struct sFlagMsg : public sVehicleMessage { struct sFlagOnOff data; };
	struct sValueMsg : public sVehicleMessage { uint32 value; };
	struct sFloatMsg : public sVehicleMessage { float value; };
	struct sBoolMsg : public sVehicleMessage { bool ret; };
	struct sAnimatePanelMsg : public sVehicleMessage { struct sAnimatePanel data; };
	struct sDigestMsg : public sVehicleMessage { struct sDamageDigest data; };

	// Inlined door bookkeeping shared by eMsgOpenCarDoor and eMsgAnimatePanel: drop every door of the
	// same part still animating past the new start time (swap-remove with the last), then append.
	auto addDoor = [this](struct sOpenTheDoor *pParams) -> struct CVehicle__sAnimatingPanel * {
		CVehicle__sAnimatingPanelManager *mgr = this->m_pDoorOpener;
		CAutoPtr_const_IVehicleSpecificationInternal_int_ spec = this->m_piSpecification;
		for (int i = mgr->ndoors - 1; i >= 0; i--) {
			CVehicle__sAnimatingPanel *d = &mgr->doors[i];
			if (d->params.partID == pParams->partID &&
			    pParams->delay + 1e-05f < d->params.delay + d->params.time) {
				*d = mgr->doors[mgr->ndoors - 1];
				mgr->ndoors = mgr->ndoors - 1;
			}
		}
		if (mgr->ndoors >= 8) {
			return nullptr;
		}
		CVehicle__sAnimatingPanel *pDoor = &mgr->doors[mgr->ndoors];
		pDoor->Init(pParams, spec);
		mgr->ndoors = mgr->ndoors + 1;
		return pDoor;
	};

	switch (msg.msgid) {
	case eMsgDisappearPanel: {
		sDisappearPanelInstruction &m = (sDisappearPanelInstruction &)msg;
		if (!(m.data.panelid < 0x15)) {
			return;
		}
		if (this->m_pDSecs == nullptr) {
			return;
		}
		cDamageSection &ds = this->m_pDSecs->m_DSecs[m.data.panelid];
		if (m.data.onoff == 0) {
			ds.flags = (int16)((uint16)ds.flags | 1);
		} else {
			ds.flags = (int16)((uint16)ds.flags & 0xfffe);
		}
		return;
	}
	case eMsgPanelNoDraw:
	case eMsgPanelNoLoose:
	case eMsgPanelNoDetach: {
		sFlagMsg &m = (sFlagMsg &)msg;
		uint16 bit = msg.msgid == eMsgPanelNoDraw ? 1 : msg.msgid == eMsgPanelNoLoose ? 8 : 0x10;
		int32 dpid = FindDPIDFromSubType(m.data.panelid, this->m_pHierarchy);
		if (dpid == -1) {
			return;
		}
		if (!(dpid < 0x15)) {
			return;
		}
		if (!this->GetDamageSectionHolderIfNecessary()) {
			return;
		}
		cDamageSection &ds = this->m_pDSecs->m_DSecs[dpid];
		if (m.data.onoff) {
			ds.flags = (int16)((uint16)ds.flags | bit);
		} else {
			ds.flags = (int16)((uint16)ds.flags & (uint16)~bit);
		}
		return;
	}
	case eMsgOpenCarDoor: {
		sOpenTheDoor *pParams = &((sOpenCarDoorInstruction &)msg).data;
		if (!this->GetAnimatingPanelManagerIfNecessary()) {
			return;
		}
		CVehicle__sAnimatingPanelManager *mgr = this->m_pDoorOpener;
		float delay = pParams->delay;
		int32 idx = -1;
		int32 n = mgr->ndoors;
		for (int32 i = 0; i < n; i++) {
			if (mgr->doors[i].params.partID == pParams->partID && mgr->doors[i].params.delay == 0.0f) {
				idx = i;
				break;
			}
		}
		CVehicle__sAnimatingPanel *pDoor;
		if (idx == -1) {
			if (delay < 0.0f) {
				pParams->delay = 0.0f;
			}
			pDoor = addDoor(pParams);
		} else if (0.0f <= delay) {
			pDoor = addDoor(pParams);
		} else {
			// negative delay on a door that is already opening: cancel the delayed ones of that part
			ePartSubType part = pParams->partID;
			for (int32 i = mgr->ndoors - 1; i >= 0; i--) {
				CVehicle__sAnimatingPanel *d = &mgr->doors[i];
				if (d->params.partID == part && !(d->params.delay == 0.0f)) {
					d->params.delay = 0.0f;
					d->params.time = 0.0f;
					d->params.partID = (ePartSubType)0;
					*d = mgr->doors[mgr->ndoors - 1];
					mgr->ndoors = mgr->ndoors - 1;
				}
			}
			int32 found = -1;
			for (int32 i = mgr->ndoors - 1; i >= 0 && found == -1; i--) {
				if (mgr->doors[i].params.partID == part && 0.0f < mgr->doors[i].params.time) {
					found = i;
				}
			}
			pParams->delay = 0.0f;
			if (found != -1) {
				this->m_pDoorOpener->doors[found].Init(pParams, this->m_piSpecification);
				this->GetMovingPartHolderIfNecessary();
				return;
			}
			pDoor = addDoor(pParams);
		}
		if (pDoor == nullptr) {
			return;
		}
		this->GetMovingPartHolderIfNecessary();
		return;
	}
	case eMsgDriverEnterVehicle:
		this->m_piHandling.m_pPointer->MsgDriverInVehicle(true);
		return;
	case eMsgDriverExitVehicle:
		this->m_piHandling.m_pPointer->MsgDriverInVehicle(false);
		return;
	case eMsgAnimatePanel: {
		sAnimatePanel *pParams = &((sAnimatePanelMsg &)msg).data;
		if (!this->GetAnimatingPanelManagerIfNecessary()) {
			return;
		}
		sOpenCarDoorInstruction dummy;
		dummy.msgid = eMsgOpenCarDoor;
		dummy.data.partID = pParams->partID;
		dummy.data.delay = pParams->delay;
		dummy.data.time = pParams->time;
		dummy.data.startangle = 0.0f;
		dummy.data.endangle = 1.0f;
		dummy.data.fBlendFromPhysics = 0;
		dummy.data.fBlendToPhysics = 0;
		dummy.data.fForcePhysical = 0;
		dummy.data.fForceNonPhysical = 0;
		dummy.data.isslidingdoor = 1;
		dummy.data.pad = 0;   // PS2: left as stack garbage
		CVehicle__sAnimatingPanel *pDoor = addDoor(&dummy.data);
		if (pDoor == nullptr) {
			return;
		}
		pDoor->from = pParams->start;
		pDoor->to = pParams->end;
		this->GetMovingPartHolderIfNecessary();
		return;
	}
	case eMsgBigRedArrowOn:
		this->m_bYoureOnCandidCamera = true;
		return;
	case eMsgBigRedArrowOff:
		this->m_bYoureOnCandidCamera = false;
		return;
	case eMsgPanelDamage: {
		sPanelDamage &m = (sPanelDamage &)msg;
		if (m.dpid < 0) {
			return;
		}
		if (!(m.dpid < this->m_NumDS)) {
			return;
		}
		if (this->m_pDSecs == nullptr) {
			bool nothing = false;
			if (m.data.damage[0] == 0.0f && m.data.damage[1] == 0.0f) {
				nothing = m.data.state == 0;
			}
			if (nothing) {
				return;
			}
			if (!this->GetDamageSectionHolderIfNecessary()) {
				return;
			}
		}
		int32 dpid = m.dpid;
		cDamageSection *ds = &this->m_pDSecs->m_DSecs[dpid];
		if ((uint32)m.data.state != (uint32)(uint16)ds->state) {
			this->ForceDPStateChange(dpid, m.data.state, nullptr, m.data.suppressfragmentcreation);
		}
		if (m.data.damage[0] == ds->damage[0] && m.data.damage[1] == ds->damage[1]) {
			return;
		}
		if (((CVehicleSpecification *)this->m_piSpecification.m_pPointer)->VehicleDoesNotMorphUntilBlownUp()) {
			return;
		}
		ds->damage[0] = m.data.damage[0];
		ds->damage[1] = m.data.damage[1];
		this->UpdateCrumpleZones(true);
		MAm4 m4 = this->GetMatrix();
		this->DoDecalMorphing(m4);
		return;
	}
	case eMsgVehicleDamage:
		this->m_IDBar = ((sFloatMsg &)msg).value;
		return;
	case eMsgCanYouBeTowed:
		((sSimpleYesNoQuestion_eMsgCanYouBeTowed_false_ &)msg).ret = this->m_piSpecification.m_pPointer->m_HookPoint.ispresent;
		return;
	case eMsgIsNitroOn:
		((sBoolMsg &)msg).ret = this->m_bNitro;
		return;
	case eMsgSmashWindow: {
		sSmashWindowMessage &m = (sSmashWindowMessage &)msg;
		int32 idx = ((CVehicleSpecification *)this->m_piSpecification.m_pPointer)->GetDamagingPartIndex(PT_PANEL, m.data.panel);
		if (idx == -1) {
			return;
		}
		if (!this->GetDamageSectionHolderIfNecessary()) {
			return;
		}
		eState__700_30901 target = eState__700_30901__eNormal;
		if ((int)m.data.state == 1) {
			target = eFrosty;
		} else if ((int)m.data.state == 2) {
			target = eSmashed;
		}
		this->m_pDSecs->m_DSecs[idx].SetWindowState(target, this, true);
		return;
	}
	case eMsgBulletProofGlassOn:
		this->m_bIsBulletProof = true;
		return;
	case eMsgBulletProofGlassOff:
		this->m_bIsBulletProof = false;
		return;
	case eMsgQueryNitroState: {
		sQueryNitroState &m = (sQueryNitroState &)msg;
		m.data.bnitro = this->m_bNitro;
		float t = this->m_Temp;
		t = t < 1.0f ? t : 1.0f;   // min.s
		t = t > 0.0f ? t : 0.0f;   // max.s
		m.data.ftemp = t;
		return;
	}
	case eMsgRefreshTintFromCustomData: {
		sCustomCar *chav = this->m_pChav;
		if (chav == nullptr) {
			return;
		}
		float *tint = AP_F4(this->m_Tint.m_Vector);
		tint[0] = (float)chav->basetint.rgb[0] * 0.003921569f;
		tint[1] = (float)chav->basetint.rgb[1] * 0.003921569f;
		tint[2] = (float)chav->basetint.rgb[2] * 0.003921569f;
		tint[3] = 1.0f;
		return;
	}
	case eMsgDisallowMulti:
		this->m_bMultiAllowed = 0;
		return;
	case eMsgAllowMulti:
		this->m_bMultiAllowed = 1;
		return;
	case eMsgSetPanelsOption: {
		uint n = this->m_piSpecification.m_pPointer->m_NumPanelOptions;
		uint32 v = ((sValueMsg &)msg).value;
		if (n < 2) {
			this->m_variant = (int8)(v & 1);
		} else {
			this->m_variant = (int8)(v % n);
		}
		return;
	}
	case eMsgGetPanelsOption:
		((sValueMsg &)msg).value = (uint32)(int32)this->m_variant;
		return;
	case eMsgReturnJoinedVehicleWithoutCrashingCamera:
		((sReturnJoinedVehicle &)msg).ret.m_pPointer = this->m_piPartner.m_pPointer;
		return;
	case eMsgSetVehicleDoesntBlowUpWhenShotUp:
		this->m_bDoesntBlowUpWhenShotUp = true;
		return;
	case eMsgSetVehicleDoesBlowUpWhenShotUp:
		this->m_bDoesntBlowUpWhenShotUp = false;
		return;
	case eMsgGetDamageStateDigest:
		FillDamageDigest(this, ((sDigestMsg &)msg).data);
		return;
	case eMsgApplyDamageStateDigest:
		ApplyDamageDigest(this, ((sDigestMsg &)msg).data);
		return;
	case eMsgRollingStartEngine:
		this->m_piHandling.m_pPointer->MsgEngineOnAlready();
		return;
	case eMsgResetPanelRelativeTransforms:
		this->ReleaseAnimatingPanelManager();
		this->ReleaseMovingPartHolder();
		return;
	case eMsgReacquireMovingPartHolder:
		this->GetMovingPartHolderIfNecessary();
		return;
	case eMsgResetDisconnectTimer:
		this->m_DisconnectTimer = 0.0f;
		return;
	case eMsgResetWheels: {
		this->m_piHandling.m_pPointer->ResetWheels();
		memset(&this->m_wheelDrawData, 0, sizeof(this->m_wheelDrawData));
		memset(&this->m_previousWheelDrawData, 0, sizeof(this->m_previousWheelDrawData));
		float rsc = ((CVehicleSpecification *)this->m_piSpecification.m_pPointer)->GetRestSuspensionCompression(true);
		for (int i = 0; i < 8; i++) {
			this->m_previousWheelDrawData.fSuspensionCompression[i] = rsc;
			this->m_wheelDrawData.fSuspensionCompression[i] = rsc;
		}
		return;
	}
	case eMsgDrawVirtualShadowOn:
		this->m_bDrawVirtualShadow = true;
		return;
	case eMsgDrawVirtualShadowOff:
		this->m_bDrawVirtualShadow = false;
		return;
	default:
		return;
	}
