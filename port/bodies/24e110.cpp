	this->m_character->InvalidateWeapon();
	this->m_data->m_weaponAnimType = eWeaponAnimType_None;
	this->m_data->m_weaponPropLocator = _13CharacterData_s_idPropNone.m_hashedName;
	this->m_data->m_p_target.m_pPointer->Invalidate();
	this->m_requestedDoor = EVehicleDoor_Undef;
	this->m_eReason = eChangeVehicle_Undef;
	this->m_animEnterExitArrayIndex = -1;
	this->m_groundHeight = -3.40282347e+38f;
	this->m_ignoreDoor = true;
	this->m_bEnterExitIsBike = false;
	this->m_doorPart = PST_NONE;
	this->m_doorPosition = 0.0f;
	this->m_data->m_door = EVehicleDoor_None;
	this->m_character->SetShootPositionOffset(CharacterData::VehicleToShootOffset(None, eCharPositionType_GenericPosition));
	this->m_character->RemoveCharacterFromVehicle();
	this->m_character->ReleaseVehicle(true);
	this->m_character->ReleaseEnteringVehicle(true);
	this->m_data->m_cLineOfSight.Initialise(_21CCharacterLineOfSight_MaxLOSAngle);
	this->m_data->m_eLodHint = (this->m_data->m_eRoleInLife == eCharacterRole_Player) ? ELodHint_AlwaysHigh : ELodHint_Whatever;
	this->m_data->m_willEnter.m_drive = 0;
	this->m_data->m_willEnter.m_sit = 1;
	if (pExitM == nullptr) {
		this->ForceMatrixUpright();
	}
	else {
		this->m_data->m_m4Matrix = *pExitM;
	}
	CharacterData *data = this->m_data;
	data->m_m4PreviousMatrix = data->m_m4Matrix;
	this->SetIdleMode(true);
	this->SetIdleOverlayMode();
