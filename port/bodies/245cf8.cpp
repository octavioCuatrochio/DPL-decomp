	eAnimType bindPose = eAnimType_Bind;
	uint32 hash = GetBestHashCode(eCharAnimType_GenericCharacter, this->m_data->m_skinGenericAnimType,
	                              None, eWeaponAnimType_None, eCharPositionType_GenericPosition,
	                              bindPose, false);
	if (this->m_data->m_fullBodyAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
		this->m_data->m_fullBodyAnim.EnableTimerUpdates();
		(this->m_data->m_piAnimControl).m_pPointer->StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
	}
	CharacterData *data = this->m_data;
	HAnimControl *animControl = (data->m_piAnimControl).m_pPointer;
	AnimLib__Id id(hash);
	HAnimInstance played = animControl->PlayAnimation(id, _17InCarStateMachine_s_fullSlot, -1.0f);
	data->m_fullBodyAnim = played;
	if (this->m_data->m_fullBodyAnim.IsUnstarted()) {
		this->m_data->m_fullBodyAnimType = eAnimType_Undef;
	} else {
		this->m_data->m_fullBodyAnimType = bindPose;
	}
