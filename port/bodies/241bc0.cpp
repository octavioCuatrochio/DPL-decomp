	MAv4 vExitSeat;
	MAv4 vExitTarget;
	AP_SET4(vExitSeat.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(vExitTarget.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	MAv4 vUp;
	AP_SET4(vUp.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
	IVehicle *vehicle = (this->m_data->m_vehicle).m_pPointer;
	CAutoPtr_const_IVehicle_int_ constVehicle;
	constVehicle.m_pPointer = vehicle;
	CAutoPtr_CCharacter_int_ characterPtr;
	characterPtr.m_pPointer = this->m_character;

	EVehicleDoor door = this->m_data->m_door;
	ePartSubType doorPart = DoorToDoorPart(door);
	eAnimType exitAnim = (eAnimType)-2;
	if (this->m_data->m_requestedEnterExitReason == eChangeVehicle_ForcedExit) {
		exitAnim = this->m_character->IsDead() ? (eAnimType)0x98 : (eAnimType)0x9a;
	} else {
		MAreal speed = vehicle->GetSpeed();
		if (_13CharacterData_s_fMinExitVehicleToBailSpeed <= (speed < 0.0f ? -speed : speed)) {
			exitAnim = (eAnimType)0x9f;
		}
	}

	// the door counts as blocked while the vehicle is upright and the door can't open 0.8 / 0.65 of the way
	auto isDoorBlocked = [&](ePartSubType part) {
		MAm4 matrix = (this->m_data->m_vehicle).m_pPointer->GetMatrix();
		if (0.0f < AP_F4(matrix.m_Matrix.col[1])[1]) {
			IVehicle *v = (this->m_data->m_vehicle).m_pPointer;
			if (v->IsDoorBlocked(part, 0.8f)) {
				return true;
			}
			if (v->IsDoorBlocked(part, 0.65f)) {
				return true;
			}
		}
		return false;
	};
	// where the character would end up leaving by 'exitDoor', then ExitVehicleCheck
	auto exitIsBlocked = [&](EVehicleDoor exitDoor) {
		if (exitAnim == (eAnimType)-2) {
			AP_SET4(vExitTarget.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		} else {
			MAv4 root = CharacterData::GetAnimationRootTranslation(this->m_data, exitAnim, exitDoor);
			CAutoPtr_const_IVehicle_int_ seatVehicle;
			seatVehicle.m_pPointer = (this->m_data->m_vehicle).m_pPointer;
			GetSeatedOffset(seatVehicle, exitDoor, vExitSeat);
			float s[4];
			for (int i = 0; i < 3; i++) {
				s[i] = AP_F4(root.m_Vector)[i] + AP_F4(vExitSeat.m_Vector)[i];
			}
			s[3] = 1.0f;
			MAm4 matrix = (this->m_data->m_vehicle).m_pPointer->GetMatrix();
			for (int i = 0; i < 4; i++) {
				float acc = AP_F4(matrix.m_Matrix.col[0])[i] * s[0];
				acc += AP_F4(matrix.m_Matrix.col[1])[i] * s[1];
				acc += AP_F4(matrix.m_Matrix.col[2])[i] * s[2];
				acc += AP_F4(matrix.m_Matrix.col[3])[i] * s[3];
				AP_F4(vExitTarget.m_Vector)[i] = acc;
			}
		}
		constVehicle.m_pPointer = (this->m_data->m_vehicle).m_pPointer;
		bool blocked = !ExitVehicleCheck(constVehicle, characterPtr, exitDoor, vUp, vExitTarget, &vExitUp,
		                                 &vExitHeading, &vExitEnd, &orientType, &vVehicleUp);
		return blocked;
	};

	bool blocked = isDoorBlocked(doorPart);
	if (!blocked) {
		blocked = exitIsBlocked(door);
		if (this->m_data->m_requestedEnterExitReason != eChangeVehicle_ForcedExit && !blocked) {
			CAutoPtr_ICharacter_int_ other = this->m_character->GetCharacterByCollision(vExitEnd, 1e-05f);
			blocked = other.m_pPointer != nullptr;
		}
		if (!blocked) {
			return door;
		}
	}

	// the first choice is no good: try the door on the other side
	switch (door) {
	case EVehicleDoor_FrontLeft: door = EVehicleDoor_FrontRight; break;
	case EVehicleDoor_FrontRight: door = EVehicleDoor_None; break;
	case EVehicleDoor_MiddleLeft: door = EVehicleDoor_MiddleRight; break;
	case EVehicleDoor_MiddleRight: door = EVehicleDoor_MiddleLeft; break;
	case EVehicleDoor_SideBackLeft: door = EVehicleDoor_SideBackRight; break;
	case EVehicleDoor_SideBackRight: door = EVehicleDoor_SideBackLeft; break;
	case EVehicleDoor_BackLeft: door = EVehicleDoor_BackRight; break;
	case EVehicleDoor_BackRight: door = EVehicleDoor_BackLeft; break;
	default: door = EVehicleDoor_Undef; break;
	}
	if (door > EVehicleDoor_None) {
		doorPart = DoorToDoorPart(door);
		if (isDoorBlocked(doorPart)) {
			door = EVehicleDoor_None;
		}
		if (door > EVehicleDoor_None) {
			blocked = exitIsBlocked(door);
			if (this->m_data->m_requestedEnterExitReason != eChangeVehicle_ForcedExit && !blocked) {
				CAutoPtr_ICharacter_int_ other = this->m_character->GetCharacterByCollision(vExitEnd, 1e-05f);
				blocked = other.m_pPointer != nullptr;
			}
			if (blocked) {
				door = EVehicleDoor_None;
			}
		}
	}
	return door;
