	// Hand-written from the asm (0x2fb940). Orientation is a quaternion about an axis (world up by
	// default; the terrain or physics hit normal when snapping) by fHeading, built with the VU0
	// sine/cosine microprograms (vcallms 0x478 / 0x530).
	CAutoPtr_IVehicle_int_ none = {nullptr};
	float half = fHeading * 0.5f;
	float s = vu0_sin(half);
	float c = vu0_cos(half);
	float pos[4];
	memcpy(pos, AP_F4(position.m_Vector), sizeof(pos));
	MAq q;
	float *qf = AP_F4(q.m_Quaternion);
	qf[0] = 0.0f; qf[1] = s; qf[2] = 0.0f; qf[3] = c;
	auto axisQuat = [&](const float axis[4]) {
		float l2 = axis[0] * axis[0] + axis[1] * axis[1] + axis[2] * axis[2];
		float rs = 1.0f / __builtin_sqrtf(l2);   // vrsqrt
		float n[4] = {axis[0] * rs, axis[1] * rs, axis[2] * rs, axis[3] * rs};
		float ss = vu0_sin(half);
		float cc = vu0_cos(half);
		qf[0] = n[0] * ss; qf[1] = n[1] * ss; qf[2] = n[2] * ss; qf[3] = cc;
	};
	auto stuff = this->CreateUninitialisedVehicle(eType);
	IHandlingInternal *hand = stuff.second.first.m_pPointer;
	IVehicle *veh = stuff.first.m_pPointer;
	CVehicleSpecification *spec = (CVehicleSpecification *)stuff.second.second.m_pPointer;
	// TODO(asm 0x2fbe1c): the PS2 destroys each factory object through vtable slot 1 (in-charge 2,
	// no delete) before giving its buffer back; dpl.h declares no virtual destructor for
	// IHandlingInternal / IVehicle, so only the buffer release is done here.
	auto discard = [&]() {
		if (hand != nullptr && gpVehicleObjectBufferHolder != nullptr) {
			gpVehicleObjectBufferHolder->ReleaseVehicleFactoryObjectFromBuffer(hand);
		}
		if (veh != nullptr && gpVehicleObjectBufferHolder != nullptr) {
			gpVehicleObjectBufferHolder->ReleaseVehicleFactoryObjectFromBuffer(veh);
		}
	};
	if (hand == nullptr || veh == nullptr || spec == nullptr) {
		discard();
		return none;
	}
	float waterY = 0.0f;
	bool onWater = false;
	bool snapPhysics = true;
	if (spec->GetHandlingType() == (EFactoryType)0x13f) {   // boat
		float fWaterHeight = 0.0f;
		float seaLevel = 0.0f;
		MAv2 at;
		at.m_Vector.v[0] = pos[0];
		at.m_Vector.v[1] = pos[2];
		CWaterManager *water = (CWaterManager *)_7hamster_g_aSingletons[0x41];
		if (water->IsWaterPresent(at, fWaterHeight)) {
			seaLevel = ((CWaterManager *)_7hamster_g_aSingletons[0x41])->GetSeaLevel();
		}
		if (__builtin_fabsf(pos[1] - seaLevel) <= 10.0f) {
			waterY = seaLevel;
			onWater = true;
		}
	}
	if (bsnapterrain) {
		STerrainInformation *pResult = nullptr;
		MAv4 where;
		memcpy(AP_F4(where.m_Vector), pos, sizeof(pos));
		((CTerrainSearch *)_7hamster_g_aSingletons[0x5b])->GetTerrainInformation(where, pResult);
		float rh = spec->GetRestHeight(true);
		if (__builtin_fabsf(pos[1] - pResult->fHeight) <= 10.0f) {
			pos[1] = pResult->fHeight;
			const float *nrm = AP_F4(pResult->v4Normal.m_Vector);
			for (int k = 0; k < 4; k++) {
				pos[k] = pos[k] + nrm[k] * rh;
			}
			float axis[4] = {nrm[0], nrm[1], nrm[2], 0.0f};
			axisQuat(axis);
			snapPhysics = false;
		}
	}
	if (bsnapphysics && snapPhysics) {
		PHLineCollisionParameters params;
		memset(&params, 0, sizeof(params));
		params.exclude = nullptr;
		float *pt = AP_F4(params.point.m_Vector);
		pt[0] = pos[0]; pt[1] = pos[1] + 1.0f; pt[2] = pos[2]; pt[3] = 0.0f;
		float *dir = AP_F4(params.direction.m_Vector);
		dir[0] = 0.0f; dir[1] = -1.0f; dir[2] = 0.0f; dir[3] = 0.0f;
		params.length = 6.0f;
		params.lineCheck = 0x20;
		PHLineCollisionResult result;
		memset(&result, 0, sizeof(result));
		phLineCollision(g_physics_engine, &params, &result, 1, 0.0f, nullptr, nullptr, 4);
		if ((int)result.result == 2) {
			pos[1] = (pos[1] + 1.0f) - result.intercept;
			const float *nrm = AP_F4(result.normal.m_Vector);
			float n2[4] = {nrm[0], nrm[1], nrm[2], 0.0f};
			float rh = spec->GetRestHeight(true);
			for (int k = 0; k < 4; k++) {
				pos[k] = pos[k] + n2[k] * rh;
			}
			axisQuat(nrm);
		}
	}
	if (onWater && pos[1] < waterY) {
		pos[1] = waterY;
		float up[4] = {0.0f, 1.0f, 0.0f, 0.0f};
		axisQuat(up);
	}
	MAv4 finalPos;
	memcpy(AP_F4(finalPos.m_Vector), pos, sizeof(pos));
	if (hand->Initialise(finalPos, q, stuff.second.second) != true) {
		discard();
		return none;
	}
	veh->Initialise(CAutoPtr_IHandling_int_{(IHandling *)hand}, stuff.second.second);
	SVehicleData &slot = this->m_vVehicles.m_array[this->m_vVehicles.m_size];
	slot.piVehicle.m_pPointer = veh;
	slot.piHandling.m_pPointer = hand;
	slot.bHasVultures = false;
	this->m_vVehicles.m_size = this->m_vVehicles.m_size + 1;
	hand->SetVehicle(CAutoPtr_IVehicle_int_{veh});
	veh->SetNetworkHandle(0);
	if (bnetworkpublish) {
		// PublishVehicle(veh): empty on the PS2 (Network/D4RemoveNetwork.cpp), not declared for the PC
	}
	return stuff.first;
