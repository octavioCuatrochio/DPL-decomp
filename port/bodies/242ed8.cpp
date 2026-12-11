	if (this->m_character->GetEnteringVehicle().m_pPointer != nullptr) {
		return;
	}
	CAutoPtr_IVehicle_int_ piVehicle = this->m_character->GetVehicle();
	IVehicle *vehicle = piVehicle.m_pPointer;
	MAv4 vExitUp;
	AP_SET4(vExitUp.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
	MAv4 characterHeading = this->m_character->GetHeadingVector();
	MAv4 vExitHeading = this->m_character->GetHeadingVector();
	MAv4 vExitPosition = this->m_character->GetPosition();
	eCharacterOrientation exitOrientation = eCharacterOrientation_Undef;
	MAv4 vExitVehicleUp;
	AP_SET4(vExitVehicleUp.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
	if (vehicle != nullptr) {
		MAm4 vehicleMatrix = vehicle->GetMatrix();
		vExitVehicleUp.m_Vector = vehicleMatrix.m_Matrix.col[1];
	}
	bool teleport = false;       // leave the vehicle at once, at the exit position
	uint64_t cancel = 0x3f80000000000000ull;   // 1 = the exit is refused; the compiler's register holds junk until it is set
	bool floorUsed = false;
	float velocitySq = 0.0f;
	if (vehicle != nullptr) {
		MAv4 velocity = vehicle->GetVelocity();
		const float *v = AP_F4(velocity.m_Vector);
		velocitySq = v[0] * v[0] + v[1] * v[1] + v[2] * v[2] + v[3] * v[3];
	}
	auto speedAbove = [&](float speed) { return speed * speed <= velocitySq; };
	EVehicleDoor door = EVehicleDoor_Undef;
	if (vehicle != nullptr) {
		bool isPlayer = this->m_data->m_eRoleInLife == eCharacterRole_Player;
		if (isPlayer) {
			door = ExitVehicleGetDoor(vExitUp, vExitHeading, vExitPosition, exitOrientation, vExitVehicleUp);
			if (door < EVehicleDoor_FrontLeft) {
				if (door != this->m_data->m_door) {
					cancel = 1;
					if (speedAbove(this->m_character->GetMaximumExitVehicleToIdleSpeed())) {
						return;
					}
				}
				if (vehicle->QueryVehicleDeathState() != eVDSAlive) {
					teleport = true;
					cancel = 0;
				} else {
					if (1.0f <= vehicle->QueryVehicleDamage(true)) {
						teleport = true;
						cancel = 0;
					} else if ((uint64_t)vehicle->IsImmobilised() == cancel) {
						teleport = true;
						cancel = 0;
					}
					if (ExitVehicleIsLowSlungVehicle(piVehicle) && ExitVehicleNoWheels(piVehicle, true, true)) {
						teleport = true;
						cancel = 0;
					}
				}
				if (!teleport) {
					switch (exitOrientation) {
					case eCharacterOrientation_Upright:
						if (speedAbove(this->m_character->GetMinimumExitVehicleToBailSpeed())) {
							cancel = 0;
						}
						break;
					case eCharacterOrientation_Inverted:
					case eCharacterOrientation_OnSide:
					case eCharacterOrientation_Tilted:
						teleport = true;
						cancel = 0;
						break;
					default:
						break;
					}
				}
				if (cancel == 1) {
					return;
				}
				if (teleport) {
					MAv4 safePosition = vExitPosition;
					if (FindSafeTeleportPosition(safePosition)) {
						vExitPosition = safePosition;
					}
				}
			}
			if (!teleport && door != this->m_data->m_door) {
				if (speedAbove(this->m_character->GetMinimumExitVehicleToBailSpeed())) {
					return;
				}
				if (vehicle->QueryVehicleDeathState() == eVDSAlive) {
					if (!SeatVacant(door)) {
						if (exitOrientation == eCharacterOrientation_Upright) {
							return;
						}
						if (exitOrientation != eCharacterOrientation_OnSide) {
							return;
						}
						// on its side: try to get out through the floor
						float angle = 0.0f;
						EVehicleDoor seatDoor = this->m_data->m_door;
						if (seatDoor == EVehicleDoor_FrontRight || seatDoor == EVehicleDoor_MiddleRight) {
							angle = 1.0471977f;
						} else if (seatDoor == EVehicleDoor_FrontLeft || seatDoor == EVehicleDoor_MiddleLeft) {
							angle = -1.0471977f;
						}
						MAv4 up;
						AP_SET4(up.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
						CAutoPtr_const_IVehicle_int_ constVehicle;
						constVehicle.m_pPointer = vehicle;
						if (ExitVehicleDoorGetFloor(constVehicle, seatDoor, up, vExitVehicleUp, angle, &vExitUp,
						                            &vExitHeading, &vExitPosition)) {
							floorUsed = true;
							exitOrientation = eCharacterOrientation_Inverted;
						} else {
							teleport = true;
						}
					}
				} else if (!SeatVacant(door)) {
					teleport = exitOrientation != eCharacterOrientation_Upright;
				}
			}
		} else {
			door = ExitVehicleGetDoor(vExitUp, vExitHeading, vExitPosition, exitOrientation, vExitVehicleUp);
			teleport = door < EVehicleDoor_FrontLeft;
			if (!teleport && door != this->m_data->m_door) {
				if (this->m_data->m_animPositionType == eCharPositionType_Driver) {
					if (CharacterData::DoorToVehicleAnimationPosition(door) != eCharPositionType_Driver) {
						teleport = !SeatVacant(door);
					}
				} else if (CharacterData::DoorToVehicleAnimationPosition(door) == eCharPositionType_Driver) {
					teleport = vehicle->GetDriver().m_pPointer != nullptr;
				}
			}
		}
		if (!teleport) {
			if (exitOrientation == eCharacterOrientation_Upright) {
				bool isPlayer2 = this->m_data->m_eRoleInLife == eCharacterRole_Player;
				CAutoPtr_const_IVehicle_int_ constVehicle;
				constVehicle.m_pPointer = (this->m_data->m_vehicle).m_pPointer;
				float limit = vu0_cos(0.52359885f);
				if (ExitVehicleDoorGetUpRelative(constVehicle, door, vExitUp)) {
					// a steep slope under the door: only the AI gives up and teleports out
					if (AP_F4(vExitUp.m_Vector)[1] <= limit) {
						teleport = !isPlayer2;
					}
				} else {
					float idleSpeed = this->m_character->GetMaximumExitVehicleToIdleSpeed();
					if (velocitySq <= idleSpeed * idleSpeed) {
						teleport = !floorUsed || !isPlayer2;
					}
				}
			} else if (exitOrientation == eCharacterOrientation_OnSide) {
				teleport = floorUsed;
			} else if (exitOrientation == eCharacterOrientation_Inverted) {
				// keep going with the floor exit
			} else if (exitOrientation < eCharacterOrientation_Tilted) {
				teleport = true;
			} else {
				teleport = true;
				if (exitOrientation == eCharacterOrientation_Tilted) {
					teleport = door == EVehicleDoor_None;
				}
			}
		}
		// a vehicle that is tipped over must be nearly still before the character climbs out
		if (exitOrientation != eCharacterOrientation_Upright && exitOrientation > eCharacterOrientation_None &&
		    exitOrientation < (eCharacterOrientation)5) {
			IHandlingInternal *handling = (IHandlingInternal *)vehicle->GetHandling().m_pPointer;
			OBobject *physicsObject = (OBobject *)handling->GetPhysicsObject();
			if (physicsObject != nullptr) {
				MAv3 angularVelocity;
				AP_SET4(angularVelocity.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
				float maxIdleSq = this->m_character->GetMaximumExitVehicleToIdleSpeed() *
				                  this->m_character->GetMaximumExitVehicleToIdleSpeed();
				float maxAngularVelocity = g_fInCarStateMachineMaxExitAngularVelocityDegrees;
				float limit;
				if (maxIdleSq < velocitySq) {
					limit = (maxAngularVelocity == -3.4028235e38f) ? 0.17453295f : maxAngularVelocity * 0.017453294f;
				} else {
					limit = (maxAngularVelocity == -3.4028235e38f) ? 0.087266475f : maxAngularVelocity * 0.008726647f;
				}
				phObjectGetAngularVelocity(physicsObject, &angularVelocity);
				const float *w = AP_F4(angularVelocity.m_Vector);
				if (limit * limit < w[0] * w[0] + w[1] * w[1] + w[2] * w[2]) {
					return;
				}
			}
		}
	} else {
		door = this->m_data->m_door;
	}

	if (teleport) {
		// out at once: build the exit frame and hand over to ExitVehicleImmediate
		MAm4 exitM;
		AP_SET4(exitM.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(exitM.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
		AP_SET4(exitM.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
		AP_SET4(exitM.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
		if (exitOrientation != eCharacterOrientation_OnSide) {
			AP_SET4(vExitUp.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
		} else {
			float sign = 0.0f;
			bool setUp = true;
			if (door == EVehicleDoor_FrontLeft || door == EVehicleDoor_MiddleLeft) {
				sign = 1.0f;
			} else if (door == EVehicleDoor_FrontRight || door == EVehicleDoor_MiddleRight) {
				sign = -1.0f;
			} else {
				setUp = false;
			}
			if (setUp) {
				MAm4 vehicleMatrix = vehicle->GetMatrix();
				for (int i = 0; i < 4; i++) {
					float acc = AP_F4(vehicleMatrix.m_Matrix.col[0])[i] * sign;
					acc += AP_F4(vehicleMatrix.m_Matrix.col[1])[i] * 0.0f;
					acc += AP_F4(vehicleMatrix.m_Matrix.col[2])[i] * 0.0f;
					acc += AP_F4(vehicleMatrix.m_Matrix.col[3])[i] * 0.0f;
					AP_F4(vExitUp.m_Vector)[i] = acc;
				}
			}
			MAm4 vehicleMatrix = vehicle->GetMatrix();
			for (int i = 0; i < 4; i++) {
				float acc = AP_F4(vehicleMatrix.m_Matrix.col[0])[i] * 0.0f;
				acc += AP_F4(vehicleMatrix.m_Matrix.col[1])[i] * 0.0f;
				acc += AP_F4(vehicleMatrix.m_Matrix.col[2])[i] * -1.0f;
				acc += AP_F4(vehicleMatrix.m_Matrix.col[3])[i] * 0.0f;
				AP_F4(vExitHeading.m_Vector)[i] = acc;
			}
		}
		exitM.m_Matrix.col[2] = vExitHeading.m_Vector;
		MAm4 upright = this->m_character->GetMatrixByUpWithHeading(exitM, vExitUp);
		exitM.m_Matrix.col[0] = upright.m_Matrix.col[0];
		exitM.m_Matrix.col[1] = upright.m_Matrix.col[1];
		exitM.m_Matrix.col[2] = upright.m_Matrix.col[2];
		AP_SET4(exitM.m_Matrix.col[3], AP_F4(vExitPosition.m_Vector)[0], AP_F4(vExitPosition.m_Vector)[1],
		        AP_F4(vExitPosition.m_Vector)[2], 1.0f);
		ExitVehicleImmediate(door, exitOrientation, &exitM);
		return;
	}

	// out in the normal way: the get-out animation runs
	CharacterData *data;
	if (vehicle != nullptr) {
		SVehicleManipulationPacket packet;
		packet.fThrust = 0.0f;
		packet.fSteerValue = 0.0f;
		packet.fBurnout = 0.0f;
		packet.fHornVolume = 0.0f;
		packet.fLeanFB = 0.0f;
		packet.bHandbrake = true;
		packet.bNitro = false;
		packet.bAction1 = false;
		packet.bBrakeIsPressed = false;
		vehicle->SendManipulationPacket(packet);
		if (this->m_data->m_animPositionType == eCharPositionType_Driver) {
			sSimpleInstruction_eMsgDriverExitVehicle_ msg;
			msg.msgid = eMsgDriverExitVehicle;
			vehicle->SendVehicleMessage(msg);
		}
	}
	this->m_character->NotifyObservers(ENotification_StartedAttemptingToGetOut, this->m_data->m_door, EDetails_None);
	this->m_data->m_door = door;
	this->m_character->SetEnteringVehicle(piVehicle, door);
	this->m_data->m_embarkationState = EDriverEmbarkationState_AttemptingToGetOut;
	data = this->m_data;
	MAm4 vehicleMatrix;
	if (vehicle != nullptr) {
		vehicleMatrix = vehicle->GetMatrix();
		data->m_requestedUp.m_Vector = vehicleMatrix.m_Matrix.col[1];
		data->m_requestedHeading.m_Vector = vehicleMatrix.m_Matrix.col[2];
		data->m_requestedCentre.m_Vector = vehicleMatrix.m_Matrix.col[3];
	} else {
		AP_SET4(data->m_requestedUp.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(data->m_requestedHeading.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(data->m_requestedCentre.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	}
	AP_SET4(data->m_requestedOffset.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	data->m_requestedTargetUp = vExitUp;
	AP_SET4(data->m_requestedTargetHeading.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(data->m_requestedTargetFacing.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	data->m_requestedTargetOrientation = vehicle != nullptr ? exitOrientation : eCharacterOrientation_Undef;
	eCharacterOrientation targetOrientation = data->m_requestedTargetOrientation;
	bool smashFromAbove = !floorUsed;
	auto setTargetHeading = [&](const MAv4 &heading) {
		data->m_requestedTargetHeading = heading;
		data->m_requestedTargetFacing = heading;
	};
	if (targetOrientation == eCharacterOrientation_OnSide) {
		AP_SET4(data->m_requestedUp.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(data->m_requestedHeading.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(data->m_requestedCentre.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		this->m_bSmashWindow = true;
		SmashWindow(smashFromAbove);
		float headingZ;
		if (vehicle == nullptr) {
			data->m_requestedTargetCentre = vExitPosition;
			headingZ = 1.0f;
		} else {
			MAm4 matrix = vehicle->GetMatrix();
			MAm4 inverse;
			inverse.invertRotateTranslate(matrix);
			AP_F4(vExitPosition.m_Vector)[3] = 1.0f;
			for (int i = 0; i < 4; i++) {
				float acc = AP_F4(inverse.m_Matrix.col[0])[i] * AP_F4(vExitPosition.m_Vector)[0];
				acc += AP_F4(inverse.m_Matrix.col[1])[i] * AP_F4(vExitPosition.m_Vector)[1];
				acc += AP_F4(inverse.m_Matrix.col[2])[i] * AP_F4(vExitPosition.m_Vector)[2];
				acc += AP_F4(inverse.m_Matrix.col[3])[i] * AP_F4(vExitPosition.m_Vector)[3];
				AP_F4(data->m_requestedTargetCentre.m_Vector)[i] = acc;
			}
			for (int i = 0; i < 4; i++) {
				float acc = AP_F4(inverse.m_Matrix.col[0])[i] * AP_F4(vExitUp.m_Vector)[0];
				acc += AP_F4(inverse.m_Matrix.col[1])[i] * AP_F4(vExitUp.m_Vector)[1];
				acc += AP_F4(inverse.m_Matrix.col[2])[i] * AP_F4(vExitUp.m_Vector)[2];
				acc += AP_F4(inverse.m_Matrix.col[3])[i] * AP_F4(vExitUp.m_Vector)[3];
				AP_F4(data->m_requestedTargetUp.m_Vector)[i] = acc;
			}
			// the exit frame as a quaternion: always zero here (the PS2 code builds it from vf0), so never used
			float x = 0.0f, y = 1.0f;
			if (door == EVehicleDoor_FrontLeft || door == EVehicleDoor_MiddleLeft) {
				x = 1.0f;
				y = 0.0f;
			} else if (door == EVehicleDoor_FrontRight || door == EVehicleDoor_MiddleRight) {
				x = -1.0f;
				y = 0.0f;
			}
			AP_SET4(data->m_requestedTargetUp.m_Vector, x, y, 0.0f, 0.0f);
			headingZ = -1.0f;
		}
		AP_SET4(data->m_requestedTargetHeading.m_Vector, 0.0f, 0.0f, headingZ, 0.0f);
		data->m_requestedTargetFacing = data->m_requestedTargetHeading;
	} else if (targetOrientation == eCharacterOrientation_Inverted) {
		this->m_bSmashWindow = true;
		SmashWindow(smashFromAbove);
		data->m_requestedTargetCentre = vExitPosition;
		setTargetHeading(vExitHeading);
	} else if (targetOrientation == eCharacterOrientation_Tilted) {
		this->m_bSmashWindow = true;
		SmashWindow(smashFromAbove);
		data->m_requestedTargetCentre = vExitPosition;
		setTargetHeading(characterHeading);
	} else {
		AP_SET4(data->m_requestedUp.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(data->m_requestedHeading.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(data->m_requestedCentre.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		data->m_requestedTargetCentre = vExitPosition;
		AP_SET4(data->m_requestedTargetUp.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
		setTargetHeading(characterHeading);
	}

	this->m_character->InvalidateLookAt(true);
	this->m_data->m_requestedReloadWeapon = false;
	this->m_data->m_requestedHolsterWeapon = false;
	this->m_data->m_requestedShootWeapon = false;
	this->m_data->m_requestedAimWeapon = false;
	this->m_character->InvalidateWeapon();
	this->m_data->m_weaponAnimType = eWeaponAnimType_None;
	this->m_data->m_weaponPropLocator = (uint32)_13CharacterData_s_idPropNone;
	this->m_data->m_enterExitReason = this->m_data->m_requestedEnterExitReason;
	this->m_data->m_requestedEnterExitReason = eChangeVehicle_Undef;
	IVehicle *currentVehicle = (this->m_data->m_vehicle).m_pPointer;
	MAreal speed = currentVehicle->GetSpeed();
	this->m_character->NotifyObservers(ENotification_StartedGettingOut, this->m_data->m_door,
	                                   (EDetails)(_13CharacterData_s_fMinExitVehicleToBailSpeed <= (speed < 0.0f ? -speed : speed)));
	this->m_data->m_embarkationState = EDriverEmbarkationState_GettingOut;
	this->m_bOnBike = false;
	this->m_bSmashWindow = false;
	UnlockDoor();
	this->m_bWeaponTimerOn = false;
	ResetOverlayTimer();
	ResetDoorTimer();
	this->m_bCloseDoorOn = false;
	this->m_bCloseDoorRequested = false;
	(this->m_nextWeapon).m_pPointer = nullptr;
	this->m_bReload = false;
	ResetBreatheAdditiveAnim();
	ResetAdditiveAnim();
	ResetOverlayAnim();
	StopFullBodyAnim();
	(this->m_data->m_piAnimControl).m_pPointer->SetSlotBlend(_17InCarStateMachine_s_fullSlot, 1.0f);
	(this->m_data->m_piAnimControl).m_pPointer->SetSlotBlend(_17InCarStateMachine_s_overlaySlot, 1.0f);
	(this->m_data->m_piAnimControl).m_pPointer->SetSlotBlend(_17InCarStateMachine_s_additiveSlot, 1.0f);
	data = this->m_data;
	this->m_mode = eMode_None;
	this->m_overlayMode = eOverlayMode_None;
	this->m_additiveMode[0] = eAdditiveMode_None;
	this->m_additiveMode[1] = eAdditiveMode_None;
	(data->m_animState).m_condition = eACond_None;
	eAnimState state = eAState_Dead;
	if ((this->m_data->m_animState).m_state != eAState_Dead) {
		state = eAState_None;
	}
	(this->m_data->m_animState).m_state = state;
	this->m_data->m_onFootStateMachine.ReadyToExitVehicle();
