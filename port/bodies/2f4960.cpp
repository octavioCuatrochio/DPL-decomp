	if (pOwner->m_pNetworkWrapper != nullptr && pOwner->m_pNetworkWrapper->m_role == eSlave) {
		return 0.0f;
	}
	bool indestructible = false;
	if (pOwner->m_PhysicsPri == eVehicleControlHighestPlayer) {
		indestructible = ((CProfileSettings *)(_7hamster_g_aSingletons[0xa1]))->CProfileSettings::IsCheatActive(eCheat_IndestructableCars);
	}
	if (indestructible) {
		return 0.0f;
	}
	float impact = impulseL * sft * 0.005f;
	float ratio = CL / (outerR * 0.6666667f);
	float remaining = 1.0f - (impact < 1.0f ? impact : 1.0f);
	if (1.0f < ratio) {
		ratio = 2.0f - ratio;
	} else {
		ratio = 1.0f;
	}
	ratio = (1.0f - remaining * remaining * remaining) * (0.0f < ratio ? ratio : 0.0f);
	if (applytopanel) {
		if (!((CVehicleSpecification *)(pOwner->m_piSpecification.m_pPointer))->CVehicleSpecification::VehicleDoesNotMorphUntilBlownUp()) {
			float oldCdamage = pDS->Cdamage;
			float oldCdamage3 = pDS->Cdamage3;
			pDS->damage[1] = pDS->damage[1] + (ratio + ratio) * lr;
			pDS->damage[0] = pDS->damage[0] + (ratio + ratio) * (1.0f - lr);
			float clamped0 = this->damage[0];
			pDS->damage[0] = clamped0 < 1.0f ? clamped0 : 1.0f;
			float clamped1 = this->damage[1];
			pDS->Cdamage3 = oldCdamage3 + ratio * 0.25f;
			pDS->Cdamage = oldCdamage + impact * 0.25f;
			pDS->damage[1] = clamped1 < 1.0f ? clamped1 : 1.0f;
		}
	}
	if (pOwner->m_pNetworkWrapper != nullptr) {
		sPanelDamage msg;
		msg.data.damage[0] = this->damage[0];
		msg.data.damage[1] = this->damage[1];
		msg.data.state = (eState)(ushort)this->state;
		msg.msgid = eMsgPanelDamage;
		msg.dpid = (int32)(this - &pOwner->m_pDSecs->m_DSecs[0]);
		msg.data.suppressfragmentcreation = false;
		pOwner->m_pNetworkWrapper->cNetworkVehicleTransmitterWrapper::NotifyPanelDamage(msg);
	}
	if (applytocar) {
		float carDamage = IDBar + impact / (float)pOwner->m_NumDS;
		carDamage = carDamage < 1.0f ? carDamage : 1.0f;
		IDBar = 0.0f < carDamage ? carDamage : 0.0f;
		float panelC = this->Cdamage;
		return panelC < impact ? impact : panelC;
	}
	return 0.0f;
