	bool useBlat;
	void *pvVar2;
	CharacterData *pCVar3;
	uint32 uVar4;
	eVerticalAimType eVar5;
	bool useBlendInTime_00;
	bool splat;
	MAreal MVar6;
	float value;
	HAnimClip additionalClip;
	HAnimClip additionalClip__s8;
	AnimLib__Id IStack_5c;
	AnimLib__CAnimClipIndex *pCStack_58;
	AnimLib__Id IStack_54;
	HAnimClip aHStack_50 [4];

	splat = false;
	eVar5 = this->m_currentSector;
	value = (this->m_character->m_data).m_cLineOfSight.m_fCurrentLOSPitch /
					_21CCharacterLineOfSight_MaxLOSAngle;
	useBlat = this->m_verticalAimType != eVar5;
	useBlendInTime_00 = true;
	if (!useBlat) {
		useBlendInTime_00 = useBlendInTime;
	}
	if (this->m_verticalAimType == eVerticalAimType_None) {
		useBlendInTime_00 = true;
	}
	if (0.0f < value) {
		if ((useBlat) || (this->m_currentVerticalBlend <= 0.0f)) {
			splat = true;
			this->PlayOverlayAnim(StrafeDownOverlayAnimArray[eVar5 * 2], false, useBlendInTime_00);
			pCVar3 = this->m_data;
			uVar4 = GetBestHashCode(pCVar3->m_characterAnimationType,pCVar3->m_skinGenericAnimType,
															pCVar3->m_animDriveType,pCVar3->m_weaponAnimType,
															eCharPositionType_GenericPosition,
															StrafeDownOverlayAnimArray[this->m_currentSector * 2 + 1],
															true);
			pvVar2 = _7hamster_g_aSingletons[0x1a];
			new ((void *)(&IStack_5c)) AnimLib__Id(uVar4);
			additionalClip = ((HAnimSystem *)(pvVar2))->HAnimSystem::GetClip(IStack_5c);
			((AnimLib__Id *)(&IStack_5c))->~AnimLib__Id();
			pCStack_58 = additionalClip.m_piClipIndex;
			((HAnimInstance *)(&this->m_data->m_overlayAnim))->HAnimInstance::AddClip(additionalClip);
			((HAnimClip *)(&additionalClip__s8))->~HAnimClip();
			MVar6 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetClipTime(0);
			((HAnimInstance *)(&this->m_data->m_overlayAnim))->HAnimInstance::SetClipTime(MVar6);
			((HAnimClip *)(&additionalClip))->~HAnimClip();
			pCVar3 = this->m_data;
		}
		else {
			pCVar3 = this->m_data;
		}
		((HAnimControl *)((pCVar3->m_piAnimControl).m_pPointer))->HAnimControl::SetSlotBlend(1, value);
		eVar5 = this->m_currentSector;
	}
	else {
		if ((useBlat) || (0.0f < this->m_currentVerticalBlend)) {
			splat = true;
			this->PlayOverlayAnim(StrafeUpOverlayAnimArray[eVar5 * 2], false, useBlendInTime_00);
			pCVar3 = this->m_data;
			uVar4 = GetBestHashCode(pCVar3->m_characterAnimationType,pCVar3->m_skinGenericAnimType,
															pCVar3->m_animDriveType,pCVar3->m_weaponAnimType,
															eCharPositionType_GenericPosition,
															StrafeUpOverlayAnimArray[this->m_currentSector * 2 + 1],
															true);
			pvVar2 = _7hamster_g_aSingletons[0x1a];
			new ((void *)(&IStack_54)) AnimLib__Id(uVar4);
			additionalClip = ((HAnimSystem *)(pvVar2))->HAnimSystem::GetClip(IStack_54);
			((AnimLib__Id *)(&IStack_54))->~AnimLib__Id();
			aHStack_50[0].m_piClipIndex = additionalClip.m_piClipIndex;
			((HAnimInstance *)(&this->m_data->m_overlayAnim))->HAnimInstance::AddClip(additionalClip);
			((HAnimClip *)(aHStack_50))->~HAnimClip();
			MVar6 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetClipTime(0);
			((HAnimInstance *)(&this->m_data->m_overlayAnim))->HAnimInstance::SetClipTime(MVar6);
			((HAnimClip *)(&additionalClip))->~HAnimClip();
			pCVar3 = this->m_data;
		}
		else {
			pCVar3 = this->m_data;
		}
		((HAnimControl *)((pCVar3->m_piAnimControl).m_pPointer))->HAnimControl::SetSlotBlend(1, -value);
		eVar5 = this->m_currentSector;
	}
	this->m_currentVerticalBlend = value;
	this->m_verticalAimType = eVar5;
	((HAnimInstance *)(&this->m_data->m_overlayAnim))->HAnimInstance::SetNormalisedClipBlends(g_VerticalBlends, 2, true, splat)
	;
	this->m_autoOverlaySlotBlendToOne = false;
	return;
