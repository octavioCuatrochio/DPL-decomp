	uint32 hash_code = GetBestHashCode(this->m_data->m_characterAnimationType,
	                                   this->m_data->m_skinGenericAnimType, None, eWeaponAnimType_1Handed,
	                                   eCharPositionType_GenericPosition, anim, false);
	AnimLib__Id id(hash_code);
	HAnimClip clip = ((HAnimSystem *)(_7hamster_g_aSingletons[0x1a]))->GetClip(id);
	MAv4 rootTranslation = clip.GetRootTranslation();
	float invDuration = 1.0f / clip.GetDuration();
	float x = AP_F4(rootTranslation.m_Vector)[0] * invDuration;
	float y = AP_F4(rootTranslation.m_Vector)[1] * invDuration;
	float z = AP_F4(rootTranslation.m_Vector)[2] * invDuration;
	float w = AP_F4(rootTranslation.m_Vector)[3] * invDuration;
	return SQRT(x * x + y * y + z * z + w * w);
