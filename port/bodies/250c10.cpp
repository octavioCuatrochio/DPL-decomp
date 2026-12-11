	CharacterData *pCVar2;
	bool bVar3;
	CAutoPtr_IVehicle_int_ CVar4;
	ulong uVar5;
	ulong uVar6;
	CVar4 = (this->m_character)->GetVehicle();
	bVar3 = false;
	if (CVar4.m_pPointer == (IVehicle *)nullptr) {
		CVar4 = (this->m_character)->GetEnteringVehicle();
		if (CVar4.m_pPointer == (IVehicle *)nullptr) {
			bVar3 = false;
		}
		else {
			pCVar2 = this->m_data;
			pCVar2->m_willEnter.m_drive = 0;
			pCVar2 = this->m_data;
			pCVar2->m_willEnter.m_sit = 1;
			this->m_data->m_door = EVehicleDoor_None;
			this->m_eReason = eChangeVehicle_Undef;
			this->m_requestedDoor = EVehicleDoor_Undef;
			((CCharacter *)(this->m_character))->CCharacter::SetEnteringVehicle(CAutoPtr_IVehicle_int_{}, EVehicleDoor_Undef);
			bVar3 = true;
		}
	}
	return bVar3;
