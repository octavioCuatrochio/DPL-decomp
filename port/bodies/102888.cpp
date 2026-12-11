	this->m_rJPUpdateTimer = this->m_rJPUpdateTimer - 1;
	bool updateNow = false;
	if (this->m_AIVehicleAutoPtr != nullptr) {
		float updateFraction = this->m_AIVehicleAutoPtr->vehicleHandlingGetUpdateFraction();
		float updateRate = this->m_AIVehicleAutoPtr->vehicleHandlingGetUpdateRate();
		if (!(updateRate <= 1.0f - updateFraction)) {
			updateNow = true;
		}
	}
	if (!updateNow) {
		bool timerExpired = false;
		if (this->m_AIVehicleAutoPtr->vehicleAutoPtr().m_pPointer == nullptr) {
			timerExpired = this->m_rJPUpdateTimer < 1;
		}
		if (!timerExpired) {
			return;
		}
	}
	unsigned int filter = this->m_closestJourneyParameterFilter;
	this->m_rJPUpdateTimer = 5;
	this->m_closestJourneyParameterFilter = filter + 1;
	if (1 < filter + 1) {
		bool headingOk = true;
		MAv4 vehiclePosition = this->m_AIVehicleAutoPtr->position();
		this->m_closestJourneyParameter = this->m_journey.closestParameter(
			vehiclePosition, this->m_closestJourneyDistanceSquared, this->m_closestJourneyPosition);
		this->m_journey.coordinateFrame(this->m_closestJourneyParameter,
			this->m_closestJourneyTangentDirectionUnit, this->m_closestJourneyNormalDirectionUnit,
			this->m_closestJourneyBinormalDirectionUnit);
		this->m_AIVehicleAutoPtr->clearAwayFromJourney();
		if (16.0f < this->m_closestJourneyDistanceSquared) {
			headingOk = false;
			if (this->m_changeLaneAwayFromJourneyTestHiatus == false) {
				this->m_AIVehicleAutoPtr->setAwayFromJourney();
			}
		}
		else {
			float heading = this->m_AIVehicleAutoPtr->heading();
			float sinHeading = vu0_sin(heading);
			float cosHeading = vu0_cos(heading);
			float tangentX = AP_F4(this->m_closestJourneyTangentDirectionUnit.m_Vector)[0];
			float tangentZ = AP_F4(this->m_closestJourneyTangentDirectionUnit.m_Vector)[2];
			float tangentLengthSquared = tangentX * tangentX + 0.0f + tangentZ * tangentZ;
			if (1e-05f < fabsf(tangentLengthSquared)) {
				float invLength = 1.0f / sqrtf(tangentLengthSquared);
				float alignment = sinHeading * tangentX * invLength + invLength * 0.0f * 0.0f
					+ cosHeading * tangentZ * invLength + invLength * 0.0f * 0.0f;
				if (alignment < 0.75f) {
					headingOk = false;
					if (this->m_changeLaneAwayFromJourneyTestHiatus == false) {
						this->m_AIVehicleAutoPtr->setAwayFromJourney();
					}
				}
			}
		}
		if (headingOk) {
			this->m_changeLaneAwayFromJourneyTestHiatus = false;
		}
		this->m_closestJourneyParameterFilter = 0;
	}

	float *closestBinormal = AP_F4(this->m_closestJourneyBinormalDirectionUnit.m_Vector);
	float *moderatedBinormal = AP_F4(this->m_moderatedBinormalDirectionUnit.m_Vector);
	float oldClosestW = closestBinormal[3];
	float oldModeratedW = moderatedBinormal[3];
	float deltaX = moderatedBinormal[0] - closestBinormal[0];
	float deltaY = moderatedBinormal[1] - closestBinormal[1];
	float deltaZ = moderatedBinormal[2] - closestBinormal[2];
	float deltaLengthSquared = deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ;
	bool moderated = false;
	if (this->m_AIVehicleAutoPtr->vehicleAutoPtr().m_pPointer != nullptr && 6.25e-06f < deltaLengthSquared) {
		float invDeltaLength = 1.0f / sqrtf(deltaLengthSquared);
		float newX = moderatedBinormal[0] - deltaX * invDeltaLength * 0.0025f;
		float newY = moderatedBinormal[1] - deltaY * invDeltaLength * 0.0025f;
		float newZ = moderatedBinormal[2] - deltaZ * invDeltaLength * 0.0025f;
		float newLengthSquared = newX * newX + newY * newY + newZ * newZ;
		if (newLengthSquared > 1e-05f) {
			float invNewLength = 1.0f / sqrtf(newLengthSquared);
			float newW = oldModeratedW - (oldModeratedW - oldClosestW) * invDeltaLength * 0.0025f;
			moderatedBinormal[0] = newX * invNewLength;
			moderatedBinormal[1] = newY * invNewLength;
			moderatedBinormal[2] = newZ * invNewLength;
			moderatedBinormal[3] = newW * invNewLength;
			moderated = true;
		}
	}
	if (!moderated) {
		float x = closestBinormal[0];
		float y = closestBinormal[1];
		float z = closestBinormal[2];
		float w = closestBinormal[3];
		moderatedBinormal[0] = x;
		moderatedBinormal[1] = y;
		moderatedBinormal[2] = z;
		moderatedBinormal[3] = w;
	}

	bool computeWheels = false;
	if (this->m_AIVehicleAutoPtr->vehicleAutoPtr().m_pPointer != nullptr) {
		if (this->m_approximateWheelGroundHeight != false && approximateWheelGroundHeight) {
			computeWheels = !this->m_AIVehicleAutoPtr->AIVehicleDriverIsDead();
		}
		if (!computeWheels) {
			MAv4 position = this->m_AIVehicleAutoPtr->position();
			MAv2 areaPosition;
			areaPosition.m_Vector.v[0] = AP_F4(position.m_Vector)[0];
			areaPosition.m_Vector.v[1] = AP_F4(position.m_Vector)[2];
			ResidentAreaAutoPtrClass residentArea = residentAreaGetSingleton();
			float radius = this->m_AIVehicleAutoPtr->radius();
			computeWheels = !residentArea->residentAreaResident(areaPosition, radius, 210.0f);
		}
	}
	if (!computeWheels) {
		return;
	}

	float planeY = moderatedBinormal[1];
	float planeX = moderatedBinormal[0];
	float invPlaneY = 1.0f;
	if (planeY != 0.0f) {
		invPlaneY = 1.0f / planeY;
	}
	float planeZ = moderatedBinormal[2];
	float planeD = (-(planeX * AP_F4(this->m_closestJourneyPosition.m_Vector)[0])
		- planeY * AP_F4(this->m_closestJourneyPosition.m_Vector)[1])
		- planeZ * AP_F4(this->m_closestJourneyPosition.m_Vector)[2];
	MAm4 matrix = this->m_AIVehicleAutoPtr->matrix();
	float alms[8] = {};
	MAv4 norms[8] = {};
	int surfs[8] = {};
	for (int wheel = 0; wheel < eMaxWheels; wheel++) {
		eWheelIndex wheelIndex = (eWheelIndex)wheel;
		if (!this->m_AIVehicleAutoPtr->vehicleIsWheelPresent(wheelIndex)) {
			continue;
		}
		MAv4 contact = this->m_AIVehicleAutoPtr->vehicleGetWheelContactPosition(wheelIndex);
		float cx = AP_F4(contact.m_Vector)[0];
		float cy = AP_F4(contact.m_Vector)[1];
		float cz = AP_F4(contact.m_Vector)[2];
		float cw = AP_F4(contact.m_Vector)[3];
		float *c0 = AP_F4(matrix.m_Matrix.col[0]);
		float *c1 = AP_F4(matrix.m_Matrix.col[1]);
		float *c2 = AP_F4(matrix.m_Matrix.col[2]);
		float *c3 = AP_F4(matrix.m_Matrix.col[3]);
		alms[wheel] = -((planeX * (c0[0] * cx + c1[0] * cy + c2[0] * cz + c3[0] * cw)
			+ planeZ * (c0[2] * cx + c1[2] * cy + c2[2] * cz + c3[2] * cw) + planeD) * invPlaneY)
			- (c0[1] * cx + c1[1] * cy + c2[1] * cz + c3[1] * cw);
		AP_F4(norms[wheel].m_Vector)[0] = planeX;
		AP_F4(norms[wheel].m_Vector)[1] = planeY;
		AP_F4(norms[wheel].m_Vector)[2] = planeZ;
		AP_F4(norms[wheel].m_Vector)[3] = 1.0f;
		surfs[wheel] = 5;
	}
	this->m_AIVehicleAutoPtr->vehicleHandlingDonateWheelSuspensionCompressions(alms, norms, surfs);
