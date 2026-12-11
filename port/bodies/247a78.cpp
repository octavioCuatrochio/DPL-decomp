	CharacterData *data = this->m_data;
	AnimLib__Id id((uint32)0);
	if (data->m_animDriveType != None) {
		id.m_hashedName = GetBestHashCode(data->m_characterAnimationType, data->m_skinGenericAnimType,
		                                  data->m_animDriveType, data->m_weaponAnimType,
		                                  data->m_animPositionType, animType, overlay);
	}
	return id;
