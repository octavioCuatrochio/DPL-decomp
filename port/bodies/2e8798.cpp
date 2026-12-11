	if (this->m_PhysicsState != eSuspended) {
		this->m_bSoundHasSteppedFlag = true;
	}
	this->m_bStepHierarchyFlattened = false;
	if (0 < this->m_bDamageFXEmbargo) {
		this->m_bDamageFXEmbargo = this->m_bDamageFXEmbargo - 1;
	}
	float t = this->m_60Hztimer + 0.5f;
	this->m_60Hztimer = t;
	if (1.0f <= t) {
		do {
			t = t - 1.0f;
		} while (1.0f <= t);
		this->m_60Hztimer = t;
	}
	t = this->m_30Hztimer + 0.25f;
	this->m_30Hztimer = t;
	if (1.0f <= t) {
		do {
			t = t - 1.0f;
		} while (1.0f <= t);
		this->m_30Hztimer = t;
	}
	if (0.0f < this->m_DisconnectTimer) {
		float d = this->m_DisconnectTimer - 0.008333334f;
		this->m_DisconnectTimer = d;
		if (d <= 0.0f) {
			this->m_DisconnectTimer = 0.0f;
		}
	}
	if (this->m_30Hztimer < 0.25f) {
		sCustomCar *chav = this->m_pChav;
		if (chav != nullptr && this->m_bNitro) {
			chav->nitro = chav->nitro - 0.033333335f;
			if (this->m_pChav->nitro <= 0.0f) {
				this->m_pChav->nitro = 0.0f;
			}
		}
		if (0.0f < this->m_AcceleratorDisabler) {
			float a = this->m_AcceleratorDisabler - 0.033333335f;
			this->m_AcceleratorDisabler = (0.0f <= a) ? a : 0.0f;
		}
		else if (0.0f < this->m_AcceleratorDisablerTime) {
			float a = this->m_AcceleratorDisablerTime - 0.033333335f;
			this->m_AcceleratorDisablerTime = (0.0f <= a) ? a : 0.0f;
		}
		if (this->m_pDSecs != nullptr) {
			for (int i = 0; i < this->m_NumDS; i++) {
				cDamageSection *ds = &this->m_pDSecs->m_DSecs[i];
				ds->Step(this, 0.033333335f);
				if (this->m_pParts[this->m_pDPLUT[i]].m_eSubType != 4) {
					continue;
				}
				ds = &this->m_pDSecs->m_DSecs[i];
				bool loose = ds->pPhys != nullptr && 2 < (ushort)ds->state && (ushort)ds->state < 4;
				if (!loose) {
					continue;
				}
				if (0.68722343f <= phObjectGetJointPos(ds->pPhys)) {
					float b = this->m_BonnetDetacher + 0.033333335f;
					this->m_BonnetDetacher = b;
					if (2.0f <= b) {
						this->m_BonnetDetacher = 0.0f;
						MAm4 vm = this->GetMatrix();
						MAm4 vmI;
						vmI.invertRotateTranslate(vm);
						PHobject *bonnet = ds->pPhys;
						MAm4 rel = vmI * *(MAm4 *)phObjectTransform((PHbaseObj *)bonnet);
						ds->DSstatechange(eDetached, this, rel, true, nullptr, false);
						MAv3 zero, cv;
						for (int k = 0; k < 4; k++) {
							AP_F4(zero.m_Vector)[k] = 0.0f;
						}
						phObjectGetVelocity(this->m_piHandling.m_pPointer->GetPhysicsObject(), &cv);
						float mass = phObjectMass(bonnet);
						for (int k = 0; k < 3; k++) {
							AP_F4(cv.m_Vector)[k] = (AP_F4(cv.m_Vector)[k] * -0.375f) * mass;
						}
						phObjectApplyImpulseAtCOG(bonnet, &cv, &zero);
					}
				}
				else {
					this->m_BonnetDetacher = 0.0f;
				}
			}
		}
		for (int w = 0; w < 8; w++) {
			float n = this->m_damagewheels.damagewheel[w].nocollide - 0.033333335f;
			this->m_damagewheels.damagewheel[w].nocollide = (0.0f < n) ? n : 0.0f;
		}
		this->StepEngineDamage(0.033333335f);
		if (this->m_pNetworkWrapper != nullptr) {
			this->m_pNetworkWrapper->NotifyVehicleDamage(this->m_IDBar);
		}
		eVehicleType cls = ((CVehicleSpecification *)this->GetSpecification().m_pPointer)->GetVehicleClass();
		bool bike = cls == eVehicleType_Bike || cls == eVehicleType_RoadBike || cls == eVehicleType_Moped;
		if (bike && this->IsDead() && !this->IsWheelDetached(eWheelFL)) {
			SNewVehicleHierarchyPart *first = this->m_pParts;
			SNewVehicleHierarchyPart *last = first + first->m_nskip;
			SNewVehicleHierarchyPart *cur = first;
			bool found = false;
			while (cur < last) {
				if (cur->m_eType == 2 && cur->m_eSubType == 0x1b) {
					found = true;
					break;
				}
				uint step = 1;
				if ((cur->m_ChildTypes & 2) == 0) {
					step = cur->m_nskip;
				}
				cur = cur + step;
			}
			if (found) {
				MAm4 vm = this->GetMatrix();
				this->DetachWheel(*cur, vm);
			}
		}
	}
	CVehicle__sAnimatingPanelManager *opener = this->m_pDoorOpener;
	if (opener != nullptr) {
		for (int i = opener->ndoors - 1; i >= 0; i--) {
			CVehicle__sAnimatingPanel *door = &opener->doors[i];
			if (0.0f < door->params.delay) {
				float d = door->params.delay - 0.008333334f;
				door->params.delay = d;
				if (d <= 0.0f) {
					door->params.delay = 0.0f;
				}
			}
			else if (door->params.time <= 0.0f) {
				door->params.time = 0.0f;
				*door = opener->doors[opener->ndoors - 1];
				opener->ndoors = opener->ndoors - 1;
			}
			else {
				float d = door->params.time - 0.008333334f;
				door->params.time = d;
				if (d <= 0.0f) {
					door->params.time = 0.0f;
				}
			}
		}
		if (this->m_pDoorOpener->ndoors < 1) {
			this->ReleaseAnimatingPanelManager();
		}
		else if (this->m_30Hztimer < 0.25f) {
			this->GetMovingPartHolderIfNecessary();
		}
	}
	this->UpdateLamps();
	this->UpdateSFX();
	this->m_piHandling.m_pPointer->Step();
