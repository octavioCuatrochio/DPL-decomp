	MAv4 v4Root;
	AP_SET4(v4Root.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	if (data == nullptr || anim < eAnimType_None || eAnimType_Idle < anim) {
		return v4Root;
	}
	eCharPositionType positionType = eCharPositionType_GenericPosition;
	switch (rootDoor) {
	case EVehicleDoor_FrontLeft:
		positionType = eCharPositionType_Driver;
		break;
	case EVehicleDoor_FrontRight:
		positionType = eCharPositionType_FrontRight;
		break;
	case EVehicleDoor_MiddleLeft:
		positionType = eCharPositionType_RearLeft;
		break;
	case EVehicleDoor_MiddleRight:
		positionType = eCharPositionType_RearRight;
		break;
	case EVehicleDoor_BackLeft:
		positionType = eCharPositionType_BackLeft;
		break;
	case EVehicleDoor_BackRight:
		positionType = eCharPositionType_BackRight;
		break;
	default:
		break;
	}
	AnimLib__Id animID(GetBestHashCode(data->m_characterAnimationType, data->m_skinGenericAnimType,
	                                   data->m_animDriveType, data->m_weaponAnimType, positionType, anim, false));
	if ((uint32)animID != 0) {
		HAnimClip animClip = ((HAnimSystem *)(_7hamster_g_aSingletons[0x1a]))->GetClip(animID);
		if (animClip.__ne__9HAnimClipPOQ29HAnimClip8NullType_i()) {
			v4Root = animClip.GetRootTranslation();
		}
	}
	return v4Root;
