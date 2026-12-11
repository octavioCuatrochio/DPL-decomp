	if (this->m_pMulti != nullptr) {
		this->GetMovingPartHolderIfNecessary();
	}
	if (this->m_pMParts == nullptr) {
		return;
	}
	MAm4 m4VehicleMatrix = this->GetMatrix();
	bool anyChanged = false;
	uint numMovingParts = (uint)(ushort)this->m_pHierarchy->m_uiNumMovingParts;
	for (uint i = 0; i < numMovingParts; i++) {
		sData &data = this->m_pMParts->m_MParts[i].data;
		bool changed = true;
		if (data.m_bMiss1Store == false) {
			bool unchanged = false;
			if (data.m_bIdentity != false && data.m_bLastIdentity != false) {
				unchanged = data.m_bOverride == data.m_bLastOverride;
			}
			changed = false;
			if (!unchanged) {
				changed = true;
				data.m_prtrans = data.m_trans;
				data.m_bLastIdentity = data.m_bIdentity;
				data.m_bLastOverride = data.m_bOverride;
			}
		} else {
			data.m_bMiss1Store = false;
		}
		anyChanged = changed | anyChanged;
	}
	this->UpdateMovingPartsTransforms(m4VehicleMatrix, anyChanged);
	bool canRelease = false;
	if (!anyChanged) {
		eVehicleType vehicleClass = ((CVehicleSpecification *)(this->m_piSpecification.m_pPointer))->CVehicleSpecification::GetVehicleClass();
		canRelease = !(vehicleClass == eVehicleType_Bike || vehicleClass == eVehicleType_RoadBike || vehicleClass == eVehicleType_Moped);
	}
	bool release = canRelease;
	if (this->m_pDoorOpener != nullptr) {
		release = false;
		if (canRelease) {
			release = this->m_pDoorOpener->ndoors < 1;
		}
	}
	if (this->m_pDSecs != nullptr) {
		for (int i = 0; i < this->m_NumDS; i++) {
			ushort dsState = (ushort)this->m_pDSecs->m_DSecs[i].state;
			if (dsState != 0 && dsState < 4) {
				release = false;
				break;
			}
		}
	}
	if (release) {
		this->ReleaseMovingPartHolder();
		if (this->m_pDSecs != nullptr) {
			if (1e-05f < this->m_fCrumple[0][0]) {
				return;
			}
			if (1e-05f < this->m_fCrumple[0][1]) {
				return;
			}
			if (1e-05f < this->m_fCrumple[1][0]) {
				return;
			}
			if (1e-05f < this->m_fCrumple[1][1]) {
				return;
			}
		}
		this->ReleaseCollisionShape();
	}
