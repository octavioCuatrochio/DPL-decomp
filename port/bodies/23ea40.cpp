	if (piVehicle.m_pPointer == nullptr || door < EVehicleDoor_FrontLeft || 3 < door) {
		return false;
	}
	IVehicle *vehicle = (IVehicle *)piVehicle.m_pPointer;
	CCharacter *character = pCharacter.m_pPointer;
	bool classify = pOrientType != nullptr && *pOrientType != eCharacterOrientation_Bad;
	const float *upIn = AP_F4(vUp.m_Vector);
	const float *targetIn = AP_F4(vExitEnd.m_Vector);
	MAv4 exitStartPosition;
	AP_SET4(exitStartPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	MAv4 exitEndPosition;
	AP_SET4(exitEndPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	float *exitStart = AP_F4(exitStartPosition.m_Vector);
	float *exitEnd = AP_F4(exitEndPosition.m_Vector);
	MAm4 vehicleM = vehicle->GetMatrix();
	const float *vRow0 = AP_F4(vehicleM.m_Matrix.col[0]);
	const float *vRow1 = AP_F4(vehicleM.m_Matrix.col[1]);
	const float *vRow2 = AP_F4(vehicleM.m_Matrix.col[2]);
	const float *vRow3 = AP_F4(vehicleM.m_Matrix.col[3]);
	MAv3 vehicleSize = vehicle->GetVehicleSize();
	const float *size = AP_F4(vehicleSize.m_Vector);
	float reach = (size[0] < size[1] ? size[1] : size[0]) * 1.7320510f;   // diagonal of the vehicle's footprint
	// the physics object of the vehicle, which the probes ignore
	auto physicsObject = [&]() -> PHobject * {
		return ((IHandlingInternal *)vehicle->GetHandling().m_pPointer)->GetPhysicsObject();
	};
	// v * m for a row vector v
	auto transform = [](const MAm4 &m, const float *v, float *out) {
		for (int i = 0; i < 4; i++) {
			float acc = AP_F4(m.m_Matrix.col[0])[i] * v[0];
			acc += AP_F4(m.m_Matrix.col[1])[i] * v[1];
			acc += AP_F4(m.m_Matrix.col[2])[i] * v[2];
			acc += AP_F4(m.m_Matrix.col[3])[i] * v[3];
			out[i] = acc;
		}
	};
	auto writeVector = [](MAv4 *out, float a, float b, float c, float d) {
		if (out != nullptr) {
			AP_SET4(out->m_Vector, a, b, c, d);
		}
	};

	// where the character starts: the given position, or the door's animation start
	MAv4 animationStart;
	if (targetIn[0] * targetIn[0] + targetIn[1] * targetIn[1] + targetIn[2] * targetIn[2] + targetIn[3] * targetIn[3] < 1e-05f) {
		bool noDoor = false;
		ePartSubType stype = PST_NONE;
		eCharPositionType position = CharacterData::DoorToVehicleAnimationPosition(door);
		if (position == eCharPositionType_FrontRight) {
			stype = PST_FRDOOR;
		} else if (position == eCharPositionType_RearLeft) {
			stype = PST_BLDOOR;
		} else if (position == eCharPositionType_RearRight) {
			stype = PST_BRDOOR;
		} else if (position == eCharPositionType_Driver) {
			stype = PST_FLDOOR;
		}
		CAutoPtr_const_IVehicleSpecification_int_ spec = vehicle->GetSpecification();
		int32 partID = ((CVehicleSpecification *)spec.m_pPointer)->GetDamagingPartIndex(PT_PANEL, stype);
		if (partID == -1) {
			noDoor = true;
		} else {
			vehicle->GetDoorOpenPosition(partID, stype, noDoor, nullptr);
		}
		animationStart = getDoorAnimStartWorldSpacePosition(piVehicle, door, nullptr, !noDoor);
	} else {
		animationStart.m_Vector = vExitEnd.m_Vector;
	}
	MAm4 vehicleInvM;
	vehicleInvM.invertRotateTranslate(vehicleM);
	// the start position in the vehicle's frame
	float startLocal[4];
	transform(vehicleInvM, AP_F4(animationStart.m_Vector), startLocal);

	// the up vector of the ground under the vehicle (up to three probes, 45 degrees apart)
	PHLineCollisionParameters lineParams;
	PHLineCollisionResult checkResult;
	memset(&lineParams, 0, sizeof(lineParams));
	memset(&checkResult, 0, sizeof(checkResult));
	float *pt = AP_F4(lineParams.point.m_Vector);
	float *dir = AP_F4(lineParams.direction.m_Vector);
	float *nrm = AP_F4(checkResult.normal.m_Vector);
	lineParams.exclude = physicsObject();
	MAv4 vehicleTerrainUp;
	vehicleTerrainUp.m_Vector = vUp.m_Vector;
	float *terrainUp = AP_F4(vehicleTerrainUp.m_Vector);
	auto probe = [&]() {
		phLineCollision(g_physics_engine, &lineParams, &checkResult, 1, 0.0f, nullptr, nullptr, 4);
	};
	// the point 0.2 ahead of the vehicle, turned by 'yaw' about its up axis
	auto probeFrom = [&](float yaw) {
		MAm4 turn;
		turn.setYRotation(yaw);
		MAm4 turned = vehicleM * turn;
		for (int i = 0; i < 3; i++) {
			pt[i] = 0.0f + AP_F4(turned.m_Matrix.col[0])[i] * 0.0f + AP_F4(turned.m_Matrix.col[1])[i] * 0.0f +
			        AP_F4(turned.m_Matrix.col[2])[i] * 0.2f + AP_F4(turned.m_Matrix.col[3])[i] * 1.0f;
		}
		pt[3] = 0.0f;
	};
	float cosAngle = vu0_cos(0.0f);
	if (classify) {
		AP_SET4(lineParams.point.m_Vector, vRow3[0], vRow3[1], vRow3[2], 0.0f);
		lineParams.length = reach * 0.5f + 0.3f;
		AP_SET4(lineParams.direction.m_Vector, 0.0f, -1.0f, 0.0f, 0.0f);
		lineParams.lineCheck = 0x20;
		probe();
		if (checkResult.result == 2) {
			float length = sqrtf(nrm[0] * nrm[0] + nrm[1] * nrm[1] + nrm[2] * nrm[2]);
			float scale = 1.0f / length;
			AP_SET4(vehicleTerrainUp.m_Vector, nrm[0] * scale, nrm[1] * scale, nrm[2] * scale, 0.0f);
			probeFrom(0.78539824f);
			probe();
			if (checkResult.result == 2) {
				bool useVehicleUp = true;
				if (vu0_cos(0.087266475f) <= terrainUp[0] * nrm[0] + terrainUp[1] * nrm[1] + terrainUp[2] * nrm[2]) {
					probeFrom(-0.78539824f);
					probe();
					if (checkResult.result == 2) {
						useVehicleUp = terrainUp[0] * nrm[0] + terrainUp[1] * nrm[1] + terrainUp[2] * nrm[2] < vu0_cos(0.087266475f);
					} else {
						useVehicleUp = false;
					}
				}
				if (useVehicleUp) {
					vehicleTerrainUp.m_Vector = vehicleM.m_Matrix.col[1];
				}
			}
		} else {
			terrainUp[1] = 1.0f;
		}
		// the vehicle's frame relative to the terrain frame
		float cross[4];
		cross[0] = terrainUp[1] * vRow2[2] - vRow2[1] * terrainUp[2];
		cross[1] = terrainUp[2] * vRow2[0] - vRow2[2] * terrainUp[0];
		cross[2] = terrainUp[0] * vRow2[1] - vRow2[0] * terrainUp[1];
		cross[3] = 0.0f;
		MAm4 terrainM;
		AP_SET4(terrainM.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
		if (cross[0] * cross[0] + cross[1] * cross[1] + cross[2] * cross[2] + cross[3] * cross[3] < 0.0001f) {
			AP_SET4(terrainM.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
		} else {
			float scale = 1.0f / sqrtf(cross[0] * cross[0] + cross[1] * cross[1] + cross[2] * cross[2] + cross[3] * cross[3]);
			AP_SET4(terrainM.m_Matrix.col[0], cross[0] * scale, cross[1] * scale, cross[2] * scale, cross[3] * scale);
		}
		terrainM.m_Matrix.col[1] = vehicleTerrainUp.m_Vector;
		const float *r = AP_F4(terrainM.m_Matrix.col[0]);
		AP_SET4(terrainM.m_Matrix.col[2], r[1] * terrainUp[2] - terrainUp[1] * r[2], r[2] * terrainUp[0] - terrainUp[2] * r[0],
		        r[0] * terrainUp[1] - terrainUp[0] * r[1], 0.0f);
		MAm4 vehicleRelM;
		vehicleRelM.getTranspose(terrainM);
		AP_SET4(vehicleRelM.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 0.0f);
		MAm4 relative = vehicleM * vehicleRelM;
		const float *relUp = AP_F4(relative.m_Matrix.col[1]);
		cosAngle = relUp[0] * upIn[0] + relUp[1] * upIn[1] + relUp[2] * upIn[2] + relUp[3] * upIn[3];
	}
	if (pvVehicleUp != nullptr) {
		*pvVehicleUp = vehicleTerrainUp;
	}
	if ((g_fInCarExitAngle < 0.0f ? -g_fInCarExitAngle : g_fInCarExitAngle) <= 360.0f) {
		cosAngle = vu0_cos(g_fInCarExitAngle * 0.017453294f);
	}
	CCharacter *charPtr = character;
	const eCharacterOrientation *unusedOrientation = pOrientType;
	(void)unusedOrientation;
	(void)charPtr;
	float *exitUpOut = pvExitUp != nullptr ? AP_F4(pvExitUp->m_Vector) : nullptr;
	(void)exitUpOut;
	auto handlingObject = [&]() -> PHobject * { return physicsObject(); };
	(void)handlingObject;
	float fVar51 = upIn[0], fVar17 = upIn[1], upZ = upIn[2], upW = upIn[3];
	float fVar58 = targetIn[0], fVar53 = targetIn[1], targetZ = targetIn[2], targetW = targetIn[3];
	float fVar59 = startLocal[0], fVar4 = startLocal[1], fVar5 = startLocal[2], fVar6 = startLocal[3];
	float fVar55 = size[0], fVar31 = size[1];
	float fVar57 = reach;
	(void)fVar51; (void)fVar17; (void)upZ; (void)upW; (void)fVar58; (void)fVar53;
	(void)targetZ; (void)targetW; (void)fVar59; (void)fVar4; (void)fVar5; (void)fVar6;
	(void)fVar55; (void)fVar31; (void)fVar57;
	float fVar12, fVar50, fVar52, fVar54, fVar56, fVar68, fVar63, fVar65, fVar66;
	auto setUp = [&](const float *v) { writeVector(pvExitUp, v[0], v[1], v[2], v[3]); };
	MAv4 seatedPosition;
	MAv4 vehicleStartPosition;
	MAv4 exitDirection;
	AP_SET4(exitDirection.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	const float vUpLanes[4] = { upIn[0], upIn[1], upIn[2], upIn[3] };

	if (cosAngle < vu0_cos(0.26179942f) && cosAngle < vu0_cos(0.9599312f)) {
		// more than 55 degrees off upright
		if (!(cosAngle <= vu0_cos(2.7925272f))) {
			if (cosAngle <= vu0_cos(0.9599312f) && vu0_cos(2.1816618f) <= cosAngle) {
				// ---- on its side ----
				setUp(vUpLanes);
				if (pOrientType != nullptr) {
					*pOrientType = eCharacterOrientation_OnSide;
				}
				exitStartPosition = character->GetPosition();
				exitEndPosition = getSideStandVehicleSpacePosition(piVehicle, door);
				fVar51 = 0.0f;
				if (sqrtf(exitEnd[0] * exitEnd[0] + exitEnd[1] * exitEnd[1] + exitEnd[2] * exitEnd[2] + fVar51 * fVar51) < 1e-05f) {
					GetSeatedOffset(piVehicle, door, seatedPosition);
					float *seated = AP_F4(seatedPosition.m_Vector);
					if (door == 0 || door == 2) {
						seated[0] = fVar55 * 0.5f + 0.3f;
					} else if (door == 1 || door == 3) {
						seated[0] = -(fVar31 * 0.5f + 0.3f);
					}
					exitEnd[1] = fVar4 * 0.25f + seated[1] * 0.75f;
					exitEnd[0] = seated[0];
					exitEnd[2] = fVar5 * 0.25f + seated[2] * 0.75f;
					exitEnd[3] = fVar6;
				}
				{
					float world[4];
					transform(vehicleM, exitEnd, world);
					exitEnd[0] = world[0];
					exitEnd[1] = world[1];
					exitEnd[2] = world[2];
					exitEnd[3] = world[3];
				}
				fVar53 = (door == 0 || door == 2) ? 1.0f : -1.0f;
				fVar51 = exitEnd[0] - exitStart[0];
				fVar17 = exitEnd[1] - exitStart[1];
				fVar58 = exitEnd[2] - exitStart[2];
				fVar56 = exitEnd[3] - exitStart[3];
				fVar59 = vRow0[0] * fVar53 + vRow1[0] * 0.0f + vRow2[0] * 0.0f + vRow3[0] * 0.0f;
				fVar50 = vRow0[1] * fVar53 + vRow1[1] * 0.0f + vRow2[1] * 0.0f + vRow3[1] * 0.0f;
				fVar53 = vRow0[2] * fVar53 + vRow1[2] * 0.0f + vRow2[2] * 0.0f + vRow3[2] * 0.0f;
				lineParams.exclude = physicsObject();
				AP_SET4(lineParams.point.m_Vector, 0.0f + exitEnd[0], 0.0f + exitEnd[1], 0.0f + exitEnd[2], 0.0f);
				AP_SET4(lineParams.direction.m_Vector, 0.0f + fVar59, 0.0f + fVar50, 0.0f + fVar53, 0.0f);
				lineParams.length = 1.3f;
				lineParams.lineCheck = 0xcb;
				probe();
				if (checkResult.result == 0) {
					lineParams.lineCheck = 0x1fb;
					AP_SET4(lineParams.point.m_Vector, 0.0f + exitStart[0], 0.0f + exitStart[1], 0.0f + exitStart[2], 0.0f);
					lineParams.length = sqrtf(fVar51 * fVar51 + fVar17 * fVar17 + fVar58 * fVar58 + 0.0f * 0.0f);
					fVar53 = 1.0f / lineParams.length;
					AP_SET4(lineParams.direction.m_Vector, 0.0f + fVar51 * fVar53, 0.0f + fVar17 * fVar53,
					        0.0f + fVar58 * fVar53, 0.0f);
					probe();
					if (checkResult.result == 0) {
						writeVector(pvExitEnd, exitEnd[0], exitEnd[1], exitEnd[2], exitEnd[3]);
						checkResult.result = 2;
					} else {
						writeVector(pvExitEnd, exitStart[0], exitStart[1], exitStart[2], exitStart[3]);
					}
					if (pvExitHeading != nullptr) {
						fVar53 = 1.0f / sqrtf(fVar51 * fVar51 + fVar17 * fVar17 + fVar58 * fVar58 + fVar56 * fVar56);
						writeVector(pvExitHeading, fVar51 * fVar53, fVar17 * fVar53, fVar58 * fVar53, fVar56 * fVar53);
					}
				} else {
					writeVector(pvExitEnd, exitEnd[0], exitEnd[1], exitEnd[2], exitEnd[3]);
					if (checkResult.hitObj != nullptr || checkResult.hitStatic != nullptr) {
						checkResult.result = 0;
					}
					fVar54 = 1.0f / sqrtf(fVar51 * fVar51 + fVar17 * fVar17 + fVar58 * fVar58 + 0.0f * 0.0f);
					if (pvExitHeading != nullptr) {
						writeVector(pvExitHeading, fVar51 * fVar54, fVar17 * fVar54, fVar58 * fVar54, fVar56 * fVar54);
					}
					if (nrm[0] * (0.0f + fVar59) + nrm[1] * (0.0f + fVar50) + nrm[2] * (0.0f + fVar53) < 1e-05f) {
						checkResult.result = 2;
					}
				}
				return checkResult.result != 2;
			}
			// ---- tilted over by 125..160 degrees ----
			setUp(vUpLanes);
			if (pOrientType != nullptr) {
				*pOrientType = eCharacterOrientation_Tilted;
			}
			if (pvExitEnd != nullptr) {
				GetSeatedOffset(piVehicle, door, exitEndPosition);
				fVar51 = 1.0f;
				float tiltedX = vRow0[0] * exitEnd[0] + vRow1[0] * exitEnd[1] + vRow2[0] * exitEnd[2] + vRow3[0] * (fVar51 - fVar51) + vRow3[0];
				float tiltedY = (fVar55 < fVar31 ? fVar31 : fVar55) * 1.4142135f * 0.5f + vRow3[1];
				float tiltedZ = vRow0[2] * exitEnd[0] + vRow1[2] * exitEnd[1] + vRow2[2] * exitEnd[2] + vRow3[2] * (fVar51 - fVar51) + vRow3[2];
				writeVector(pvExitEnd, tiltedX, tiltedY, tiltedZ, fVar51 * fVar51);
			}
			writeVector(pvExitHeading, vRow2[0], vRow2[1], vRow2[2], vRow2[3]);
			return true;
		}
		// ---- upside down (160 degrees or more) ----
		writeVector(pvExitUp, terrainUp[0], terrainUp[1], terrainUp[2], terrainUp[3]);
		if (pOrientType != nullptr) {
			*pOrientType = eCharacterOrientation_Inverted;
		}
		// the ground point the last terrain probe found
		fVar58 = 1.0f;
		exitStart[0] = (pt[0] + dir[0] * checkResult.intercept) * fVar58;
		exitStart[1] = (pt[1] + dir[1] * checkResult.intercept) * fVar58;
		exitStart[2] = (pt[2] + dir[2] * checkResult.intercept) * fVar58;
		exitStart[3] = fVar58 - fVar58;
		{
			MAv4 characterPosition = character->GetPosition();
			AP_SET4(lineParams.point.m_Vector, 0.0f + AP_F4(characterPosition.m_Vector)[0],
			        0.0f + AP_F4(characterPosition.m_Vector)[1], 0.0f + AP_F4(characterPosition.m_Vector)[2], 0.0f);
		}
		fVar58 = fVar57 * 0.5f + 0.3f;
		lineParams.lineCheck = 0x20;
		AP_SET4(lineParams.direction.m_Vector, 0.0f, -1.0f, 0.0f, 0.0f);
		lineParams.length = fVar58;
		probe();
		if (checkResult.result == 2) {
			fVar53 = 1.0f;
			exitStart[0] = (pt[0] + dir[0] * checkResult.intercept) * fVar53;
			exitStart[1] = (pt[1] + dir[1] * checkResult.intercept) * fVar53;
			exitStart[2] = (pt[2] + dir[2] * checkResult.intercept) * fVar53;
			exitStart[3] = fVar53 - fVar53;
		}
		GetSeatedOffset(piVehicle, door, vehicleStartPosition);
		float *vehicleStart = AP_F4(vehicleStartPosition.m_Vector);
		{
			float local[4] = { fVar59, fVar4, vehicleStart[2], fVar6 };
			transform(vehicleM, local, exitEnd);
		}
		lineParams.exclude = physicsObject();
		AP_SET4(lineParams.point.m_Vector, 0.0f + exitEnd[0], 0.0f + exitEnd[1], 0.0f + exitEnd[2], 0.0f);
		AP_SET4(lineParams.direction.m_Vector, 0.0f, -1.0f, 0.0f, 0.0f);
		lineParams.lineCheck = 0x20;
		lineParams.length = fVar58;
		probe();
		fVar53 = 1.0f;
		if (checkResult.result == 2) {
			fVar12 = 0.15f;
			exitStart[1] = exitStart[1] + 0.15f;
			exitEnd[0] = (pt[0] + dir[0] * checkResult.intercept) * fVar53;
			exitEnd[1] = (pt[1] + dir[1] * checkResult.intercept) * fVar53;
			exitEnd[2] = (pt[2] + dir[2] * checkResult.intercept) * fVar53;
			fVar59 = exitEnd[0] - exitStart[0];
			fVar50 = exitEnd[1] - exitStart[1];
			fVar56 = exitEnd[2] - exitStart[2];
			fVar68 = (fVar53 - fVar53) - exitStart[3];
			exitEnd[3] = fVar53 - fVar53;
			writeVector(pvExitUp, nrm[0] * fVar53, nrm[1] * fVar53, nrm[2] * fVar53, fVar53 - fVar53);
			AP_SET4(lineParams.point.m_Vector, 0.0f + exitStart[0], 0.0f + exitStart[1], 0.0f + exitStart[2], fVar53 - fVar53);
			lineParams.lineCheck = 0x1fb;
			fVar54 = sqrtf(fVar59 * fVar59 + fVar50 * fVar50 + fVar56 * fVar56 + (fVar53 - fVar53) * (fVar53 - fVar53));
			fVar52 = 1.0f / fVar54;
			lineParams.length = fVar54 + 0.4f;
			AP_SET4(lineParams.direction.m_Vector, 0.0f + fVar59 * fVar52, 0.0f + fVar50 * fVar52, 0.0f + fVar56 * fVar52,
			        fVar53 - fVar53);
			probe();
			fVar53 = 1.0f;
			bool seatEnd = true;      // 'the exit point is outside the vehicle' until shown otherwise
			if (checkResult.result == 2) {
				bool outside = true;
				fVar50 = (pt[0] + dir[0] * checkResult.intercept) * fVar53;
				fVar12 = (pt[1] + dir[1] * checkResult.intercept) * fVar53;
				fVar52 = (pt[2] + dir[2] * checkResult.intercept) * fVar53;
				{
					MAm4 relative;
					relative.invertRotateTranslate(vehicleM);
					fVar58 = fVar53 * fVar53;
					float hit[4] = { fVar50, fVar12, fVar52, fVar58 };
					float local[4];
					transform(relative, hit, local);
					if (1e-05f < fVar55 * 0.5f - (local[0] < 0.0f ? -local[0] : local[0]) &&
					    1e-05f < fVar31 * 0.5f - (local[1] < 0.0f ? -local[1] : local[1]) &&
					    1e-05f < size[2] * 0.5f - (local[2] < 0.0f ? -local[2] : local[2])) {
						outside = false;
					}
				}
				if (outside) {
					if (checkResult.hitObj == nullptr) {
						if (vu0_cos(0.78539824f) <= nrm[0] * (0.0f + fVar51) + nrm[1] * (0.0f + fVar17) + nrm[2] * (0.0f + upZ)) {
							checkResult.result = 0;
						}
					} else {
						checkResult.result = 2;
					}
					writeVector(pvExitEnd, fVar50, fVar12, fVar52, fVar53 * fVar53);
					seatEnd = false;
				}
			} else {
				AP_SET4(lineParams.point.m_Vector, 0.0f + exitEnd[0], 0.0f + exitEnd[1], 0.0f + exitEnd[2], fVar53 - fVar53);
				lineParams.length = 1.3f;
				lineParams.lineCheck = 0x1fb;
				AP_SET4(lineParams.direction.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
				probe();
				if (checkResult.result == 2) {
					if (checkResult.intercept <= fVar12) {
						checkResult.result = 0;
					}
					if (checkResult.result == 2) {
						float local[4] = { 0.0f, vehicleStart[1], vehicleStart[2], vehicleStart[3] };
						transform(vehicleM, local, exitEnd);
						lineParams.exclude = nullptr;
						AP_SET4(lineParams.point.m_Vector, 0.0f + exitEnd[0], 0.0f + exitEnd[1], 0.0f + exitEnd[2], fVar53 - fVar53);
						AP_SET4(lineParams.direction.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
						lineParams.lineCheck = 0x1ff;
						lineParams.length = fVar58;
						probe();
						if (checkResult.result == 2) {
							fVar51 = fVar53;
							writeVector(pvExitEnd, (pt[0] + dir[0] * checkResult.intercept) * fVar51,
							            (pt[1] + dir[1] * checkResult.intercept) * fVar51 + fVar12,
							            (pt[2] + dir[2] * checkResult.intercept) * fVar51, fVar51 * fVar51);
						} else {
							if (pvExitEnd != nullptr) {
								MAm4 characterMatrix = character->GetMatrix();
								pvExitEnd->m_Vector = characterMatrix.m_Matrix.col[3];
							}
							checkResult.result = 2;
						}
						writeVector(pvExitUp, terrainUp[0], terrainUp[1], terrainUp[2], terrainUp[3]);
						seatEnd = true;
						// fall to the heading computation below
						goto exitHeading;
					}
				}
			}
			if (seatEnd) {
				// the exit point stays where it was
				writeVector(pvExitEnd, exitEnd[0], exitEnd[1], exitEnd[2], fVar53 * fVar53);
			}
		exitHeading:
			if (pvExitHeading != nullptr) {
				fVar51 = fVar53 / sqrtf(fVar59 * fVar59 + 0.0f + fVar56 * fVar56 + fVar68 * fVar68);
				writeVector(pvExitHeading, fVar59 * fVar51, fVar51 * 0.0f, fVar56 * fVar51, fVar68 * fVar51);
			}
			return checkResult.result != 2;
		}
		// the probe below the character found nothing
		fVar51 = exitEnd[0] - exitStart[0];
		fVar17 = exitStart[1] - exitStart[1];
		fVar58 = exitEnd[2] - exitStart[2];
		fVar59 = exitEnd[3] - exitStart[3];
		writeVector(pvExitEnd, exitEnd[0], exitStart[1], exitEnd[2], exitEnd[3]);
		if (pvExitHeading != nullptr) {
			fVar53 = 1.0f / sqrtf(fVar51 * fVar51 + fVar17 * fVar17 + fVar58 * fVar58 + fVar59 * fVar59);
			writeVector(pvExitHeading, fVar51 * fVar53, fVar17 * fVar53, fVar58 * fVar53, fVar59 * fVar53);
		}
		return true;
	}
	// ---- 55 degrees or less off upright ----
	bool tilted = cosAngle < vu0_cos(0.26179942f);     // more than 15 degrees: the character leans out
	exitEnd[0] = fVar59;
	exitEnd[1] = fVar4;
	exitEnd[2] = fVar5;
	exitEnd[3] = fVar6;
	GetSeatedOffset(piVehicle, door, exitStartPosition);
	{
		float local[4] = { exitStart[0], exitStart[1], exitStart[2], exitStart[3] };
		transform(vehicleM, local, exitStart);
		float localEnd[4] = { exitEnd[0], exitEnd[1], exitEnd[2], exitEnd[3] };
		transform(vehicleM, localEnd, exitEnd);
	}
	float *exitDirectionLanes = AP_F4(exitDirection.m_Vector);
	for (int i = 0; i < 4; i++) {
		exitDirectionLanes[i] = exitEnd[i] - exitStart[i];
	}
	lineParams.lineCheck = 0xcb;
	AP_SET4(lineParams.point.m_Vector, 0.0f + exitStart[0], 0.0f + exitStart[1], 0.0f + exitStart[2], 1.0f - 1.0f);
	fVar56 = sqrtf(exitDirectionLanes[0] * exitDirectionLanes[0] + exitDirectionLanes[1] * exitDirectionLanes[1] +
	               exitDirectionLanes[2] * exitDirectionLanes[2] + (1.0f - 1.0f) * (1.0f - 1.0f));
	fVar50 = 1.0f / fVar56;
	AP_SET4(lineParams.direction.m_Vector, 0.0f + exitDirectionLanes[0] * fVar50, 0.0f + exitDirectionLanes[1] * fVar50,
	        0.0f + exitDirectionLanes[2] * fVar50, 1.0f - 1.0f);
	lineParams.length = tilted ? fVar56 * 1.1875f : fVar56 * 1.375f;
	probe();
	fVar12 = nrm[3];
	fVar68 = nrm[2];
	fVar56 = nrm[1];
	fVar50 = nrm[0];
	fVar52 = 1.0f;
	if (pvExitUp != nullptr) {
		if (checkResult.result == 2) {
			if (checkResult.hitObj == nullptr) {
				writeVector(pvExitUp, nrm[0] * fVar52, nrm[1] * fVar52, nrm[2] * fVar52, fVar52 - fVar52);
			} else {
				writeVector(pvExitUp, terrainUp[0], terrainUp[1], terrainUp[2], terrainUp[3]);
			}
		} else {
			writeVector(pvExitUp, fVar51, fVar17, upZ, upW);
		}
	}
	if (pOrientType != nullptr) {
		*pOrientType = tilted ? eCharacterOrientation_Tilted : eCharacterOrientation_Upright;
	}
	MAv4 exitObjectPosition;
	float *exitObject = AP_F4(exitObjectPosition.m_Vector);
	PHstatus PVar32;
	bool bVar3;
	if (checkResult.result == 2) {
		if (checkResult.hitObj != nullptr) {
			// the probe ran into a physics object
			exitObject[0] = (pt[0] + dir[0] * checkResult.intercept) * fVar52;
			exitObject[1] = (pt[1] + dir[1] * checkResult.intercept) * fVar52;
			exitObject[2] = (pt[2] + dir[2] * checkResult.intercept) * fVar52;
			exitObject[3] = fVar52 * fVar52;
			PHobject *vehicleObject = physicsObject();
			checkResult.result = 0;
			if (checkResult.hitObj != vehicleObject) {
				OBobject *multiBase = phObjectGetMultiBase((OBobject *)checkResult.hitObj);
				checkResult.result = 2;
				if ((PHobject *)multiBase == vehicleObject) {
					checkResult.result = 0;
				}
			}
			if (checkResult.result == 0) {
				if (checkResult.hitObj != vehicleObject) {
					checkResult.hitObj = nullptr;
					PVar32 = 0;
					if (vehicleObject != nullptr) {
						goto afterObjectCheck;
					}
				}
				PVar32 = character->InsideVehicle(vehicleObject, &exitObjectPosition, 0.0f, false) ? 2 : 0;
			} else {
				bool inside = character->InsidePhysicsObject(checkResult.hitObj, exitObjectPosition, true);
				checkResult.result = inside ? 2 : 0;
				if (checkResult.result != 0) {
					goto finish;
				}
				fVar51 = exitEnd[1] - exitObject[1];
				if ((exitEnd[0] - exitObject[0]) * (exitEnd[0] - exitObject[0]) + fVar51 * fVar51 +
				        (exitEnd[2] - exitObject[2]) * (exitEnd[2] - exitObject[2]) < 0.36f) {
					if ((fVar51 < 0.0f ? -fVar51 : fVar51) < 0.6f) {
						checkResult.result = 2;
					} else {
						checkResult.result = 0;
					}
				} else {
					checkResult.result = 0;
				}
				PVar32 = checkResult.result;
			}
		afterObjectCheck:
			checkResult.result = PVar32;
			if (checkResult.result == 0) {
				exitEnd[1] = exitObject[1];
				exitEnd[0] = exitObject[0];
				exitEnd[2] = exitObject[2];
				exitEnd[3] = exitObject[3];
			}
			goto finish;
		}
		// the probe ran into static geometry
		float slope = nrm[0] * (0.0f + fVar51) + nrm[1] * (0.0f + fVar17) + nrm[2] * (0.0f + upZ);
		bVar3 = true;
		if (slope < vu0_cos(0.78539824f)) {
			bVar3 = false;
			if (vu0_cos(0.78539824f) <= terrainUp[0] * fVar51 + terrainUp[1] * fVar17 + terrainUp[2] * upZ +
			                                terrainUp[3] * upW) {
				bVar3 = true;
			}
		}
		if (bVar3) {
			float hitX = (pt[0] + dir[0] * checkResult.intercept) * fVar52;
			float hitY = (pt[1] + dir[1] * checkResult.intercept) * fVar52;
			float hitZ = (pt[2] + dir[2] * checkResult.intercept) * fVar52;
			float localY = AP_F4(vehicleInvM.m_Matrix.col[0])[1] * hitX + AP_F4(vehicleInvM.m_Matrix.col[1])[1] * hitY +
			               AP_F4(vehicleInvM.m_Matrix.col[2])[1] * hitZ + AP_F4(vehicleInvM.m_Matrix.col[3])[1] * fVar52 * fVar52;
			float localZ = AP_F4(vehicleInvM.m_Matrix.col[0])[2] * hitX + AP_F4(vehicleInvM.m_Matrix.col[1])[2] * hitY +
			               AP_F4(vehicleInvM.m_Matrix.col[2])[2] * hitZ + AP_F4(vehicleInvM.m_Matrix.col[3])[2] * fVar52 * fVar52;
			if (tilted) {
				exitEnd[1] = hitY;
				exitEnd[0] = hitX;
				exitEnd[2] = hitZ;
				exitEnd[3] = fVar52 * fVar52;
				checkResult.result = nrm[1] <= vu0_cos(0.78539824f) ? 2 : 0;
			} else {
				float side[4] = { 0.0f + fVar51, 0.0f + fVar17, 0.0f + upZ, 1.0f };
				bVar3 = false;
				if (nrm[0] * side[0] + nrm[1] * side[1] + nrm[2] * side[2] < vu0_cos(0.017453294f) &&
				    vu0_cos(0.78539824f) <= nrm[0] * side[0] + nrm[1] * side[1] + nrm[2] * side[2]) {
					bVar3 = true;
				}
				if (bVar3) {
					float zeroW = fVar52 - fVar52;
					fVar17 = AP_F4(vehicleInvM.m_Matrix.col[0])[0] * fVar51 + AP_F4(vehicleInvM.m_Matrix.col[1])[0] * 1.3f +
					         AP_F4(vehicleInvM.m_Matrix.col[2])[0] * upZ + AP_F4(vehicleInvM.m_Matrix.col[3])[0] * zeroW;
					fVar59 = AP_F4(vehicleInvM.m_Matrix.col[0])[1] * fVar51 + AP_F4(vehicleInvM.m_Matrix.col[1])[1] * 1.3f +
					         AP_F4(vehicleInvM.m_Matrix.col[2])[1] * upZ + AP_F4(vehicleInvM.m_Matrix.col[3])[1] * zeroW;
					fVar51 = AP_F4(vehicleInvM.m_Matrix.col[0])[2] * fVar51 + AP_F4(vehicleInvM.m_Matrix.col[1])[2] * 1.3f +
					         AP_F4(vehicleInvM.m_Matrix.col[2])[2] * upZ + AP_F4(vehicleInvM.m_Matrix.col[3])[2] * zeroW;
					fVar63 = fVar59 * 0.0f - fVar51 * 1.0f;
					fVar65 = fVar51 * 0.0f - fVar17 * 0.0f;
					fVar66 = fVar17 * 1.0f - fVar59 * 0.0f;
					if (door == 0 || door == 2) {
						bVar3 = fVar63 * 0.0f + fVar65 * 0.0f + fVar66 * 1.0f + (fVar52 - fVar52) * 0.0f < 0.0f;
					} else {
						bVar3 = 0.0f < fVar63 * 0.0f + fVar65 * 0.0f + fVar66 * 1.0f + (fVar52 - fVar52) * 0.0f;
					}
					float offsetX = fVar55 * 0.5f + 0.4f + g_fInCarExitVehicleCollisionRadiusEpsilon;
					if (!(door == 0 || door == 2)) {
						offsetX = -offsetX;
					}
					if (bVar3) {
						offsetX = offsetX - fVar17;
						localY = (localY + fVar59) - fVar59;
						localZ = (localZ + fVar51) - fVar51;
					}
					float sideLocal[4] = { offsetX, localY, localZ, fVar52 * fVar52 };
					transform(vehicleM, sideLocal, exitEnd);
					lineParams.length = 2.6f;
					AP_SET4(lineParams.point.m_Vector, 0.0f + exitEnd[0], 0.0f + exitEnd[1], 0.0f + exitEnd[2], fVar52 - fVar52);
					if (0.0f < (0.0f + (hitX - exitEnd[0])) * nrm[0] + (0.0f + (hitY - exitEnd[1])) * nrm[1] +
					               (0.0f + (hitZ - exitEnd[2])) * nrm[2]) {
						dir[1] = -1.0f;
					} else {
						dir[1] = 1.0f;
					}
					dir[0] = 0.0f;
					dir[2] = 0.0f;
					dir[3] = 0.0f;
					lineParams.lineCheck = 0xcb;
					probe();
					fVar51 = 1.0f;
					if (checkResult.result == 2) {
						if ((1.0f - (nrm[0] * fVar50 + nrm[1] * fVar56 + nrm[2] * fVar68) < 0.0f
						         ? -(1.0f - (nrm[0] * fVar50 + nrm[1] * fVar56 + nrm[2] * fVar68))
						         : 1.0f - (nrm[0] * fVar50 + nrm[1] * fVar56 + nrm[2] * fVar68)) < 2e-05f) {
							checkResult.result = 0;
							exitEnd[0] = (pt[0] + dir[0] * checkResult.intercept) * fVar51;
							exitEnd[1] = (pt[1] + dir[1] * checkResult.intercept) * fVar51;
							exitEnd[2] = (pt[2] + dir[2] * checkResult.intercept) * fVar51;
							exitEnd[3] = fVar51 * fVar51;
						}
					} else {
						checkResult.result = 0;
						exitEnd[1] = hitY;
						exitEnd[0] = hitX;
						exitEnd[2] = hitZ;
						exitEnd[3] = fVar51 * fVar51;
					}
				} else {
					exitEnd[2] = fVar5;
					exitEnd[0] = fVar59;
					exitEnd[1] = fVar4;
					exitEnd[3] = fVar6;
					GetSeatedOffset(piVehicle, door, exitStartPosition);
					{
						float local[4] = { exitStart[0], exitStart[1], exitStart[2], exitStart[3] };
						transform(vehicleM, local, exitStart);
						float localEnd[4] = { exitEnd[0], exitEnd[1], exitEnd[2], exitEnd[3] };
						transform(vehicleM, localEnd, exitEnd);
					}
					for (int i = 0; i < 4; i++) {
						exitDirectionLanes[i] = exitEnd[i] - exitStart[i];
					}
					lineParams.lineCheck = 0xcb;
					AP_SET4(lineParams.point.m_Vector, 0.0f + exitStart[0], 0.0f + exitStart[1], 0.0f + exitStart[2], 1.0f - 1.0f);
					fVar59 = sqrtf(exitDirectionLanes[0] * exitDirectionLanes[0] + exitDirectionLanes[1] * exitDirectionLanes[1] +
					               exitDirectionLanes[2] * exitDirectionLanes[2] + (1.0f - 1.0f) * (1.0f - 1.0f));
					fVar51 = 1.0f / fVar59;
					lineParams.length = fVar59 * 1.375f;
					AP_SET4(lineParams.direction.m_Vector, 0.0f + exitDirectionLanes[0] * fVar51,
					        0.0f + exitDirectionLanes[1] * fVar51, 0.0f + exitDirectionLanes[2] * fVar51, 1.0f - 1.0f);
					probe();
					fVar53 = nrm[3];
					fVar58 = nrm[2];
					fVar17 = nrm[1];
					fVar51 = nrm[0];
					if (checkResult.result == 2) {
						fVar12 = 1.0f;
						fVar50 = (pt[0] + dir[0] * checkResult.intercept) * fVar12;
						fVar56 = (pt[1] + dir[1] * checkResult.intercept) * fVar12;
						fVar68 = (pt[2] + dir[2] * checkResult.intercept) * fVar12;
						if (checkResult.intercept < fVar59) {
							AP_SET4(lineParams.point.m_Vector, 0.0f + exitEnd[0], 0.0f + exitEnd[1], 0.0f + exitEnd[2],
							        fVar12 - fVar12);
							lineParams.length = 2.6f;
							if (0.0f < (0.0f + (fVar50 - exitEnd[0])) * nrm[0] + (0.0f + (fVar56 - exitEnd[1])) * nrm[1] +
							               (0.0f + (fVar68 - exitEnd[2])) * nrm[2]) {
								AP_SET4(lineParams.direction.m_Vector, 0.0f, -1.0f, 0.0f, 0.0f);
							} else {
								AP_SET4(lineParams.direction.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
							}
							lineParams.lineCheck = 0xcb;
							probe();
							if (checkResult.result != 2) {
								goto wallClear;
							}
							{
								float flat = 1.0f - (nrm[0] * fVar51 + nrm[1] * fVar17 + nrm[2] * fVar58);
								if ((flat < 0.0f ? -flat : flat) < 2e-05f) {
									checkResult.result = 0;
									fVar51 = 1.0f;
									exitEnd[1] = (pt[1] + dir[1] * checkResult.intercept) * fVar51;
									exitEnd[2] = (pt[2] + dir[2] * checkResult.intercept) * fVar51;
									exitEnd[0] = (pt[0] + dir[0] * checkResult.intercept) * fVar51;
									exitEnd[3] = fVar51 * fVar51;
								}
							}
						} else {
						wallClear:
							checkResult.result = 0;
							exitEnd[1] = fVar56;
							exitEnd[0] = fVar50;
							exitEnd[2] = fVar68;
							exitEnd[3] = 1.0f * 1.0f;
						}
						if (checkResult.result == 0 && checkResult.hitObj == nullptr) {
							if (checkResult.hitStatic == nullptr) {
								if (nrm[1] <= vu0_cos(0.78539824f)) {
									writeVector(pvExitUp, terrainUp[0], terrainUp[1], terrainUp[2], terrainUp[3]);
									checkResult.result = 2;
									goto afterFloorTest;
								}
							} else {
								if (nrm[1] <= vu0_cos(0.78539824f)) {
									writeVector(pvExitUp, terrainUp[0], terrainUp[1], terrainUp[2], terrainUp[3]);
									checkResult.result = 2;
									goto afterFloorTest;
								}
							}
							if (pvExitUp != nullptr) {
								fVar59 = 1.0f;
								fVar51 = nrm[0] * fVar59;
								fVar17 = nrm[1] * fVar59;
								fVar58 = nrm[2] * fVar59;
								fVar53 = fVar59 - fVar59;
								fVar59 = fVar59 / sqrtf(fVar51 * fVar51 + fVar17 * fVar17 + fVar58 * fVar58 + fVar53 * fVar53);
								writeVector(pvExitUp, fVar51 * fVar59, fVar17 * fVar59, fVar58 * fVar59, fVar53 * fVar59);
							}
						} else if (pvExitUp != nullptr) {
							writeVector(pvExitUp, terrainUp[0], terrainUp[1], terrainUp[2], terrainUp[3]);
						}
					}
				}
			}
		afterFloorTest:
		if (checkResult.result == 0) {
			if (s_fVehicleEntryCheckUseExpensiveCylinderCollision == true) {
				// a cylinder at the exit point against everything, up to four contacts
				PHWorlCollisionResult cylinderCollisionResult[4];
				PHCylinderCollisionParams cylinderParams;
				PHCylinderCollisionResult cylinderResult;
				memset(cylinderCollisionResult, 0, sizeof(cylinderCollisionResult));
				memset(&cylinderParams, 0, sizeof(cylinderParams));
				memset(&cylinderResult, 0, sizeof(cylinderResult));
				cylinderParams.m_objects_types = ePHOTAll;
				AP_SET4(cylinderParams.m_position.m_Vector, 0.0f + exitEnd[0], exitEnd[1] + 1.05f, 0.0f + exitEnd[2], 1.0f - 1.0f);
				cylinderParams.m_height = 0.65f;
				cylinderParams.m_radius = 0.4f;
				cylinderParams.m_collision = cylinderCollisionResult;
				cylinderParams.m_max_collisions = 4;
				BPStaticOverlaps *overlaps = character->GetBPStaticOverlaps();
				phCylinderCollisionWithWorld(g_physics_engine, &cylinderParams, &cylinderResult, overlaps, nullptr);
				if (cylinderResult.m_result == 2) {
					bool contact = false;
					PHobject *vehicleObject = physicsObject();
					for (uint i = 0; i < cylinderResult.m_num_collisions && !contact; i++) {
						PHWorlCollisionResult &collision = cylinderResult.m_collision[i];
						float normalY = AP_F4(collision.normal.m_Vector)[1];
						if (collision.collisionObject != nullptr) {
							bool ownVehicle = collision.collisionObject == vehicleObject;
							if (!ownVehicle) {
								OBobject *multiBase = phObjectGetMultiBase((OBobject *)collision.collisionObject);
								ownVehicle = (PHobject *)multiBase == vehicleObject;
							}
							if (!ownVehicle) {
								contact = true;
								if (!character->InsidePhysicsObject(collision.collisionObject, exitEndPosition, true)) {
									contact = normalY <= vu0_cos(0.78539824f);
								}
								// a contact found here ends the search for this entry
								goto nextContact;
							}
							if (character->InsideVehicle(vehicleObject, &exitEndPosition, 0.2f, true)) {
								contact = true;
							}
						}
					nextContact:
						if (!contact) {
							if (collision.collisionStatic == nullptr) {
								if (collision.collisionObject != nullptr) {
									continue;
								}
							}
							if (normalY <= vu0_cos(0.78539824f)) {
								contact = true;
							}
						}
					}
					checkResult.result = contact ? 2 : 0;
				}
			} else {
				PHWorlCollisionResult cylinderResult;
				memset(&cylinderResult, 0, sizeof(cylinderResult));
				MAv3 cylinderPosition;
				AP_SET4(cylinderPosition.m_Vector, 0.0f + exitEnd[0], exitEnd[1] + 1.05f, 0.0f + exitEnd[2], 1.0f - 1.0f);
				BPStaticOverlaps *overlaps = character->GetBPStaticOverlaps();
				int contacts = phCylinderCollisionWithWorld(g_physics_engine, &cylinderPosition, 0.65f, 0.4f, &cylinderResult,
				                                            eCheapCollision, ePHOTAll, overlaps, nullptr);
				float cylinderNormalY = AP_F4(cylinderResult.normal.m_Vector)[1];
				if (contacts != 0) {
					if (cylinderResult.collisionObject == nullptr) {
						checkResult.result = cylinderNormalY < vu0_cos(0.78539824f) ? 2 : 0;
					} else {
						PHobject *vehicleObject = physicsObject();
						int state = 0;
						if (cylinderResult.collisionObject != vehicleObject) {
							OBobject *multiBase = phObjectGetMultiBase((OBobject *)cylinderResult.collisionObject);
							state = (PHobject *)multiBase == vehicleObject ? 0 : 2;
						}
						checkResult.result = state;
						bool inside;
						if (checkResult.result == 0) {
							inside = character->InsideVehicle(vehicleObject, &exitEndPosition, 0.2f, true);
						} else {
							inside = character->InsidePhysicsObject(cylinderResult.collisionObject, exitEndPosition, true);
						}
						checkResult.result = inside ? 2 : 0;
					}
					if (checkResult.result == 2) {
						if (cylinderResult.collisionStatic == nullptr && cylinderResult.collisionObject != nullptr) {
							goto cylinderDone;
						}
						checkResult.result = cylinderNormalY < vu0_cos(0.78539824f) ? 2 : 0;
					}
				}
			}
		cylinderDone:
			// (the PS2 code re-tests 'blocked below the seat' here, with no effect)
			;
		}
	}
	} else {
		// the probe along the exit direction found nothing
		auto steerInOrOut = [&]() {};
		(void)steerInOrOut;
		if (tilted) {
			lineParams.exclude = physicsObject();
			AP_SET4(lineParams.point.m_Vector, 0.0f + exitEnd[0], 0.0f + exitEnd[1], 0.0f + exitEnd[2], 0.0f);
			lineParams.length = fVar57 * 0.5f + 0.3f;
			AP_SET4(lineParams.direction.m_Vector, 0.0f, -1.0f, 0.0f, 0.0f);
			lineParams.lineCheck = 0x20;
			probe();
			if (checkResult.result == 2) {
				fVar59 = 1.0f;
				if (checkResult.hitObj == nullptr) {
					writeVector(pvExitUp, nrm[0] * fVar59, nrm[1] * fVar59, nrm[2] * fVar59, fVar59 - fVar59);
					if (vu0_cos(0.78539824f) <= nrm[0] * (0.0f + fVar51) + nrm[1] * (0.0f + fVar17) + nrm[2] * (0.0f + upZ)) {
						fVar51 = (pt[0] + dir[0] * checkResult.intercept) * fVar59;
						fVar17 = (pt[1] + dir[1] * checkResult.intercept) * fVar59;
						fVar50 = (pt[2] + dir[2] * checkResult.intercept) * fVar59;
						CAutoPtr_const_IVehicleSpecification_int_ spec = vehicle->GetSpecification();
						int driveType = (int)((CVehicleSpecification *)spec.m_pPointer)->GetDriveType();
						bool allowed = true;
						if (driveType == 4) {
							if (fVar58 * fVar58 + fVar53 * fVar53 + targetZ * targetZ +
							        targetW * targetW < 1e-05f) {
								allowed = exitEnd[1] - 0.97499996f <= fVar17 + 0.15f;
							}
						} else {
							allowed = fVar17 + 0.15f < exitStart[1] - 0.325f;
						}
						if (!allowed) {
							goto finish;
						}
						checkResult.result = 0;
						exitEnd[1] = fVar17;
						exitEnd[0] = fVar51;
						exitEnd[2] = fVar50;
						exitEnd[3] = fVar59 * fVar59;
					}
				} else {
					exitEnd[1] = (pt[1] + dir[1] * checkResult.intercept) * fVar59;
					exitEnd[0] = (pt[0] + dir[0] * checkResult.intercept) * fVar59;
					exitEnd[2] = (pt[2] + dir[2] * checkResult.intercept) * fVar59;
					exitEnd[3] = fVar59 * fVar59;
					writeVector(pvExitUp, terrainUp[0], terrainUp[1], terrainUp[2], terrainUp[3]);
				}
			} else {
				exitEnd[1] = exitStart[1];
				lineParams.exclude = physicsObject();
				AP_SET4(lineParams.point.m_Vector, 0.0f + exitEnd[0], 0.0f + exitEnd[1], 0.0f + exitEnd[2], 1.0f - 1.0f);
				lineParams.length = 1.5999999f;
				AP_SET4(lineParams.direction.m_Vector, 0.0f, -1.0f, 0.0f, 0.0f);
				lineParams.lineCheck = 0x20;
				probe();
				if (checkResult.result == 2) {
					fVar59 = 1.0f;
					if (checkResult.hitObj == nullptr) {
						writeVector(pvExitUp, nrm[0] * fVar59, nrm[1] * fVar59, nrm[2] * fVar59, fVar59 - fVar59);
						if (vu0_cos(0.78539824f) <= nrm[0] * (0.0f + fVar51) + nrm[1] * (0.0f + fVar17) + nrm[2] * (0.0f + upZ)) {
							fVar51 = (pt[1] + dir[1] * checkResult.intercept) * fVar59;
							if (1e-05f <= fVar58 * fVar58 + fVar53 * fVar53 + targetZ * targetZ +
							                  targetW * targetW ||
							    exitEnd[1] - 0.97499996f <= fVar51 + 0.15f) {
								exitEnd[1] = fVar51;
								exitEnd[0] = (pt[0] + dir[0] * checkResult.intercept) * fVar59;
								exitEnd[2] = (pt[2] + dir[2] * checkResult.intercept) * fVar59;
								exitEnd[3] = fVar59 * fVar59;
								checkResult.result = 0;
							}
						}
					} else {
						exitEnd[1] = (pt[1] + dir[1] * checkResult.intercept) * fVar59;
						exitEnd[0] = (pt[0] + dir[0] * checkResult.intercept) * fVar59;
						exitEnd[2] = (pt[2] + dir[2] * checkResult.intercept) * fVar59;
						exitEnd[3] = fVar59 * fVar59;
						writeVector(pvExitUp, terrainUp[0], terrainUp[1], terrainUp[2], terrainUp[3]);
					}
				}
				writeVector(pvExitEnd, exitEnd[0], exitEnd[1], exitEnd[2], exitEnd[3]);
				writeVector(pvExitHeading, exitDirectionLanes[0], exitDirectionLanes[1], exitDirectionLanes[2], exitDirectionLanes[3]);
			}
		} else {
			lineParams.exclude = physicsObject();
			AP_SET4(lineParams.point.m_Vector, 0.0f + exitEnd[0], 0.0f + exitEnd[1], 0.0f + exitEnd[2], 1.0f - 1.0f);
			lineParams.length = fVar57 * 0.5f + 1.3f + 0.3f;
			lineParams.lineCheck = 0x20;
			AP_SET4(lineParams.direction.m_Vector, 0.0f, -1.0f, 0.0f, 0.0f);
			probe();
			fVar59 = 1.0f;
			if (checkResult.result == 2) {
				if (checkResult.hitObj == nullptr) {
					writeVector(pvExitUp, nrm[0] * fVar59, nrm[1] * fVar59, nrm[2] * fVar59, fVar59 - fVar59);
					if (vu0_cos(0.78539824f) <= nrm[0] * (0.0f + fVar51) + nrm[1] * (0.0f + fVar17) + nrm[2] * (0.0f + upZ)) {
						fVar51 = (pt[1] + dir[1] * checkResult.intercept) * fVar59;
						if (1e-05f <= fVar58 * fVar58 + fVar53 * fVar53 + targetZ * targetZ +
						                  targetW * targetW ||
						    exitEnd[1] - 0.97499996f <= fVar51 + 0.15f) {
							exitEnd[1] = fVar51;
							exitEnd[0] = (pt[0] + dir[0] * checkResult.intercept) * fVar59;
							exitEnd[2] = (pt[2] + dir[2] * checkResult.intercept) * fVar59;
							exitEnd[3] = fVar59 * fVar59;
							checkResult.result = 0;
						}
					}
				} else {
					exitEnd[1] = (pt[1] + dir[1] * checkResult.intercept) * fVar59;
					exitEnd[0] = (pt[0] + dir[0] * checkResult.intercept) * fVar59;
					exitEnd[2] = (pt[2] + dir[2] * checkResult.intercept) * fVar59;
					exitEnd[3] = fVar59 * fVar59;
					writeVector(pvExitUp, terrainUp[0], terrainUp[1], terrainUp[2], terrainUp[3]);
				}
			} else {
				checkResult.result = 2;
			}
			if (checkResult.result == 0) {
				PHWorlCollisionResult cylinderResult;
				memset(&cylinderResult, 0, sizeof(cylinderResult));
				MAv3 cylinderPosition;
				AP_SET4(cylinderPosition.m_Vector, 0.0f + exitEnd[0], exitEnd[1] + 1.05f, 0.0f + exitEnd[2], fVar59 - fVar59);
				BPStaticOverlaps *overlaps = character->GetBPStaticOverlaps();
				int contacts = phCylinderCollisionWithWorld(g_physics_engine, &cylinderPosition, 0.65f, 0.4f, &cylinderResult,
				                                            eCheapCollision, ePHOTAll, overlaps, nullptr);
				float cylinderNormalY = AP_F4(cylinderResult.normal.m_Vector)[1];
				if (contacts != 0) {
					if (cylinderResult.collisionObject == nullptr) {
						checkResult.result = cylinderNormalY < vu0_cos(0.78539824f) ? 2 : 0;
					} else {
						PHobject *vehicleObject = physicsObject();
						int state = 0;
						if (cylinderResult.collisionObject != vehicleObject) {
							OBobject *multiBase = phObjectGetMultiBase((OBobject *)cylinderResult.collisionObject);
							state = (PHobject *)multiBase == vehicleObject ? 0 : 2;
						}
						checkResult.result = state;
						bool inside;
						if (checkResult.result == 0) {
							inside = character->InsideVehicle(vehicleObject, &exitEndPosition, 0.0f, false);
						} else {
							inside = character->InsidePhysicsObject(cylinderResult.collisionObject, exitEndPosition, true);
						}
						checkResult.result = inside ? 2 : 0;
					}
					if (checkResult.result == 2) {
						if (cylinderResult.collisionStatic == nullptr && cylinderResult.collisionObject != nullptr) {
							goto finish;
						}
						checkResult.result = cylinderNormalY < vu0_cos(0.78539824f) ? 2 : 0;
					}
				}
			}
		}
	}
finish:
	writeVector(pvExitEnd, exitEnd[0], exitEnd[1], exitEnd[2], exitEnd[3]);
	writeVector(pvExitHeading, exitDirectionLanes[0], exitDirectionLanes[1], exitDirectionLanes[2], exitDirectionLanes[3]);
	return checkResult.result != 2;
