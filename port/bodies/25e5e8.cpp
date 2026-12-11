	// Rewritten from the asm (0x25e5e8). The PS2 code reads the post-collision
	// callback data as an IPostCollisionCallbackHandle (slot 0x20 =
	// postCollisionCallbackHandleVehicleAutoPtr), see StandingOnVehicle.
	CharacterData *data = this->m_data;
	if (car == nullptr) {
		return false;
	}
	if (data->m_health == 0.0f && !explosion) {
		return false;
	}
	auto dot4 = [](float *a, float *b) -> float {
		return ((a[0] * b[0] + a[1] * b[1]) + a[2] * b[2]) + a[3] * b[3];
	};
	auto hitVehicle = [car]() -> IVehicle * {
		IPostCollisionCallbackHandle *handle = (IPostCollisionCallbackHandle *)(intptr_t)phObjectPostCollisionCallBackData((PHbaseObj *)car);
		if (handle == nullptr) {
			return nullptr;
		}
		return handle->postCollisionCallbackHandleVehicleAutoPtr().m_pPointer;
	};
	const float k30 = 0.033333335f;
	float *rv = AP_F4(relativeVel.m_Vector);
	MAv4 relScaled;
	float *rs = AP_F4(relScaled.m_Vector);
	for (int i = 0; i < 4; i++) {
		rs[i] = rv[i] * k30;
	}
	float relSpeed = sqrtf(dot4(rs, rs));
	if (relSpeed < 0.2f) {
		return false;
	}
	if (data->m_onMissionTruck) {
		return false;
	}
	MAv4 charVel;
	float *cv = AP_F4(charVel.m_Vector);
	for (int i = 0; i < 4; i++) {
		cv[i] = AP_F4(data->m_animLinearVelocity.m_Vector)[i] + AP_F4(data->m_additionalVelocity.m_Vector)[i] * k30;
	}
	float charSpeed = sqrtf(dot4(cv, cv));
	float perpSq;
	if (0.0f < charSpeed && 1e-05f < relSpeed) {
		float invRel = 1.0f / relSpeed;
		float invChar = 1.0f / charSpeed;
		float relN[4], neg[4], charN[4], perp[4];
		for (int i = 0; i < 4; i++) {
			relN[i] = rs[i] * invRel;
			neg[i] = 0.0f - relN[i];
			charN[i] = cv[i] * invChar;
		}
		neg[3] = (1.0f - relN[3]) - 1.0f;
		float d = dot4(charN, neg);
		for (int i = 0; i < 4; i++) {
			perp[i] = rs[i] - (relN[i] * d) * charSpeed;
		}
		perp[1] = 0.0f;
		perp[3] = 0.0f;
		perpSq = dot4(perp, perp);
	}
	else {
		float tmp[4] = {rs[0], 0.0f, rs[2], rs[3]};
		perpSq = dot4(tmp, tmp);
	}
	float perpSpeed = sqrtf(perpSq);

	// Player running into a car pushes the car.
	if (data->m_eRoleInLife == eCharacterRole_Player && 0.0f < perpSpeed && relativePos != nullptr &&
			this->m_fullBodyMode == eOnFootFullBodyMode_WalkMode &&
			this->m_dashSpeed * 0.95f <= sqrtf(dot4(AP_F4(data->m_requestedWalkVelocity.m_Vector), AP_F4(data->m_requestedWalkVelocity.m_Vector))) &&
			!data->m_standingOnVehicle) {
		float *rp = AP_F4(relativePos->m_Vector);
		MAv4 dirV;
		float *dir = AP_F4(dirV.m_Vector);
		for (int i = 0; i < 3; i++) {
			dir[i] = 0.0f - (rp[i] + 0.0f);
		}
		dir[3] = 0.0f;
		float inv = 1.0f / sqrtf((dir[0] * dir[0] + dir[1] * dir[1]) + dir[2] * dir[2]);
		for (int i = 0; i < 4; i++) {
			dir[i] = dir[i] * inv;
		}
		phObjectWakeUp((PHbaseObj *)car);
		IVehicle *vehicle = hitVehicle();
		if (vehicle != nullptr) {
			MAm4 m = vehicle->GetMatrix();
			float n[4] = {dir[0], dir[1], dir[2], 0.0f};
			float len = sqrtf(dot4(n, n));
			if (1e-05f < len) {
				float il = 1.0f / len;
				for (int i = 0; i < 4; i++) {
					n[i] = n[i] * il;
				}
			}
			if (0.75f < fabsf(dot4(n, AP_F4(m.m_Matrix.col[0])))) {
				for (int i = 0; i < 3; i++) {
					dir[i] = dir[i] * 3.0f;
				}
			}
			float upY = AP_F4(m.m_Matrix.col[1])[1];
			float scale = 1.0f;
			bool doScale = false;
			if ((int)vehicle->GetHandling().m_pPointer->BikeGetState() != 8) {
				for (int i = 0; i < 3; i++) {
					dir[i] = dir[i] * 10.0f;
				}
				if (upY < 0.3f) {
					scale = 0.3f;
					doScale = true;
				}
			}
			else if (upY < 0.3f) {
				scale = 5.5f;
				doScale = true;
			}
			else if (vehicle->IsImmobilised() || vehicle->IsDead()) {
				scale = 3.5f;
				doScale = true;
			}
			if (doScale) {
				for (int i = 0; i < 3; i++) {
					dir[i] = dir[i] * scale;
				}
			}
			if (8u < (uint)vehicle->GetPhysicsPriority()) {
				vehicle->SetPhysicsPriority((eVehiclePriority)8);
			}
		}
		float mass = phObjectMass(car);
		float s;
		if (mass < 100.0f) {
			s = mass + mass;
		}
		else if (mass == 800.0f) {
			s = mass * 0.5f;
		}
		else {
			s = mass * 0.05f;
		}
		for (int i = 0; i < 3; i++) {
			dir[i] = dir[i] * s;
		}
		dir[1] = 0.0f;
		MAv4 where;
		for (int i = 0; i < 4; i++) {
			AP_F4(where.m_Vector)[i] = 0.0f;
		}
		phObjectApplyImpulse(car, (MAv3 *)&dirV, (MAv3 *)&where);
	}
	if (phObjectMass(car) <= 100.0f) {
		return false;
	}
	if (!(0.2f < perpSpeed)) {
		return false;
	}
	eOnFootFullBodyMode mode = this->m_fullBodyMode;
	if (mode == eOnFootFullBodyMode_HitByCarMode || mode == eOnFootFullBodyMode_HitByCar2Mode ||
			mode == eOnFootFullBodyMode_HitByCarGetUpMode || mode == eOnFootFullBodyMode_BailWaitLandMode) {
		return false;
	}
	MAv4 outVel = relativeVel;
	float *ov = AP_F4(outVel.m_Vector);
	if (relativePos != nullptr) {
		float *rp = AP_F4(relativePos->m_Vector);
		float mass = phObjectMass(car);
		if (1000.0f < mass) {
			mass = 1000.0f;
		}
		IVehicle *vehicle = hitVehicle();
		if (vehicle != nullptr) {
			MAv4 v = vehicle->GetVelocity();
			if (1e-05f < sqrtf(dot4(AP_F4(v.m_Vector), AP_F4(v.m_Vector)))) {
				MAv4 v2 = vehicle->GetVelocity();
				float *pv = AP_F4(v2.m_Vector);
				float k = mass * 0.26666668f;
				float imp[4];
				for (int i = 0; i < 3; i++) {
					imp[i] = (0.0f - pv[i]) * k;
				}
				imp[3] = ((1.0f - pv[3]) - 1.0f) * k;
				MAv4 impulse;
				MAv4 where;
				float *ip = AP_F4(impulse.m_Vector);
				ip[0] = imp[0];
				ip[1] = 0.0f;
				ip[2] = imp[2];
				ip[3] = 0.0f;
				for (int i = 0; i < 4; i++) {
					AP_F4(where.m_Vector)[i] = 0.0f;
				}
				phObjectApplyImpulse(car, (MAv3 *)&impulse, (MAv3 *)&where);
			}
		}
		else {
			MAv4 impulse;
			float *ip = AP_F4(impulse.m_Vector);
			for (int i = 0; i < 3; i++) {
				ip[i] = 0.0f - (rp[i] + 0.0f);
			}
			ip[3] = 0.0f;
			float inv = 1.0f / sqrtf((ip[0] * ip[0] + ip[1] * ip[1]) + ip[2] * ip[2]);
			for (int i = 0; i < 4; i++) {
				ip[i] = ip[i] * inv;
			}
			float k = perpSpeed * (mass * 10.0f);
			for (int i = 0; i < 3; i++) {
				ip[i] = ip[i] * k;
			}
			ip[1] = 0.0f;
			MAv4 where;
			for (int i = 0; i < 4; i++) {
				AP_F4(where.m_Vector)[i] = 0.0f;
			}
			phObjectApplyImpulse(car, (MAv3 *)&impulse, (MAv3 *)&where);
		}
		IPlayer *player = ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->CLifeSystem::GetPlayer(EPlayer1);
		IVehicle *playerVehicle = player->GetDriverBehaviour().m_pPointer->GetCharacter().m_pPointer->GetVehicle().m_pPointer;
		if (playerVehicle != nullptr) {
			PHbaseObj *list[1];
			playerVehicle->GetPhysicsObjects(list, 1);
			if ((void *)list[0] == (void *)car) {
				((CRumble *)(_7hamster_g_aSingletons[0x70]))->CRumble::SetImpact(EPlayer1, 7000.0f);
			}
		}
		MAv4 hitV = *relativePos;
		float *hv = AP_F4(hitV.m_Vector);
		hv[1] = (0.0f < hv[1]) ? hv[1] * 1.0125f : 0.0f;
		if (1e-05f < dot4(hv, hv)) {
			float inv = 1.0f / sqrtf((hv[0] * hv[0] + hv[1] * hv[1]) + hv[2] * hv[2]);
			for (int i = 0; i < 4; i++) {
				hv[i] = hv[i] * inv;
			}
			float s = 1.0f;
			if (1.0f < perpSpeed) {
				s = ((10.0f / (mass * 3.0f)) * perpSpeed) * 26.0f;
			}
			for (int i = 0; i < 4; i++) {
				hv[i] = hv[i] * s;
			}
		}
		else {
			for (int i = 0; i < 4; i++) {
				hv[i] = 0.0f;
			}
		}
		for (int i = 0; i < 4; i++) {
			ov[i] = rv[i] + hv[i] * k30;
		}
		float lenSq = dot4(ov, ov);
		if (0.48888895f <= lenSq) {
			float inv = 1.0f / sqrtf(lenSq);
			for (int i = 0; i < 4; i++) {
				ov[i] = (ov[i] * inv) * 0.73333335f;
			}
		}
	}
	mode = this->m_fullBodyMode;
	if (mode == eOnFootFullBodyMode_BikeCrashWaitLandMode || mode == eOnFootFullBodyMode_BailWaitLandMode ||
			mode == eOnFootFullBodyMode_BailWaitTumbleMode) {
		for (int i = 0; i < 4; i++) {
			AP_F4(data->m_additionalVelocity.m_Vector)[i] = AP_F4(data->m_additionalVelocity.m_Vector)[i] + ov[i];
		}
		return true;
	}
	float damage = 0.0f;
	if (data->m_eRoleInLife == eCharacterRole_Player) {
		if (0.16666667f < perpSpeed) {
			damage = 1.0f;
			if (perpSpeed < 0.6666667f) {
				damage = (perpSpeed - 0.16666667f) + (perpSpeed - 0.16666667f);
			}
		}
	}
	else if (0.06666667f < perpSpeed) {
		damage = 1.0f;
		if (perpSpeed < 0.40000004f) {
			damage = (perpSpeed - 0.06666667f) * 2.9999998f;
		}
	}
	damage = damage * 1.0f;
	if (1.0f < damage) {
		damage = 1.0f;
	}
	else if (damage < -1.0f) {
		damage = -1.0f;
	}
	if (mode != eOnFootFullBodyMode_HitByCarMode && mode != eOnFootFullBodyMode_HitByCar2Mode) {
		if (relativePos != nullptr) {
			IVehicle *vehicle = hitVehicle();
			if (vehicle != nullptr) {
				MAv4 pos = this->m_character->GetPosition();
				((CCharacterSoundManager *)(_7hamster_g_aSingletons[0x60]))->CCharacterSoundManager::Thwack(pos);
				((AIFelonySystemFelonyManagerClass *)(_7hamster_g_aSingletons[0x2b]))->VehiclePedestrianCollisionCallback(CAutoPtr_IVehicle_int_{vehicle}, CAutoPtr_ICharacter_int_{(ICharacter *)this->m_character});
			}
		}
		if (!explosion) {
			this->m_character->CCharacter::SubtractDamage(damage, true);
		}
		this->SetHitByCarMode(outVel, relativePos, car);
	}
	if (relativePos == nullptr) {
		return true;
	}
	IVehicle *vehicle = hitVehicle();
	if (vehicle != nullptr) {
		((AIPedestrianManager *)(_7hamster_g_aSingletons[0x26]))->AIPedestrianManager::RegisterHitByCar((ICharacter *)this->m_character, relativePos, CAutoPtr_IVehicle_int_{vehicle});
	}
	return true;
