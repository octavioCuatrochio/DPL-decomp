	// Rewritten from the asm (0x2f1428).
	if (this->m_bExploded) {
		return;
	}
	bool disintegrate = !((CVehicleSpecification *)this->m_piSpecification.m_pPointer)->VehicleCannotDisintegrate();
	if (this->m_ESoft == 0.0f) {
		return;
	}
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
	if (this->m_PhysicsPri == eVehicleControlHighestPlayer && profile->IsCheatActive(eCheat_Invincibility)) {
		return;
	}
	if (this->m_PhysicsPri == eVehicleControlHighestPlayer && profile->IsCheatActive(eCheat_IndestructableCars)) {
		return;
	}
	ePhysicsState ps = this->m_piHandling.m_pPointer->GetPhysicsState();
	if (2 < (int)ps || ps == eMobileInfiniteMass) {
		disintegrate = false;
	}
	if (!this->GetDamageSectionHolderIfNecessary()) {
		return;
	}
	bool chassisBreaks = !((CVehicleSpecification *)this->m_piSpecification.m_pPointer)->VehicleChassisDoesNotBreak();
	SNewVehicleHierarchyPart *parts = this->m_pParts;
	AP_F4(this->m_Tint.m_Vector)[0] = 0.0f;
	AP_F4(this->m_Tint.m_Vector)[1] = 0.0f;
	AP_F4(this->m_Tint.m_Vector)[2] = 0.0f;
	AP_F4(this->m_Tint.m_Vector)[3] = 1.0f;
	sVisitNode *node = this->m_pLampsVL;
	sLampState *lamp = this->m_Lamps;
	sLampState *lampEnd = this->m_Lamps + 20;
	if (node->part != 0xffffffffu && lamp < lampEnd) {
		while (true) {
			SNewVehicleHierarchyPart *p = parts + node->part;
			if (p->m_eType == 8) {
				if (!lamp->bBroke) {
					lamp->SmashIt(this, (ePartSubType)p->m_eSubType);
				}
				lamp->bBroke = true;
			}
			sVisitNode *prev = node;
			node = node + 1;
			if (parts[prev->part].m_eType == 8) {
				lamp = lamp + 1;
			}
			if (node->part == 0xffffffffu || !(lamp < lampEnd)) {
				break;
			}
		}
	}
	if (!disintegrate) {
		for (int i = 0; i < this->m_NumDS; i++) {
			cDamageSection *ds = &this->m_pDSecs->m_DSecs[i];
			ds->SetWindowState(eSmashed, this, true);
			ds->damage[1] = 1.0f;
			ds->damage[0] = 1.0f;
		}
		return;
	}
	if (this->Hooked()) {
		this->m_piPartner.m_pPointer->TruckUnHook();
	}
	PHcollisionModel *pChassisCol = nullptr;
	MAm4 m4VehicleMatrix = this->GetMatrix();
	this->StepFlattenHierarchy();
	parts = (SNewVehicleHierarchyPart *)(this->m_pHierarchy + 1);
	MAm4 *stack[8];
	MAm4 **top = stack + 1;
	stack[0] = nullptr;
	auto detachable = [](SNewVehicleHierarchyPart *p) -> bool {
		uint type = p->m_eType;
		uint sub = p->m_eSubType;
		if (type == 2) {
			return false;
		}
		if (type == 1) {
			if (sub - 0x3d < 5) {
				return false;
			}
			if (sub == 0x3a || sub == 0x3b || sub == 0x3c || sub == 0x57 || sub == 0x59 || sub == 0x58) {
				return false;
			}
		}
		if ((p->m_PartFlags & 2) != 0) {
			return true;
		}
		if (type != 1) {
			return false;
		}
		switch (sub) {
		case 1: case 2: case 4: case 5: case 6: case 7: case 0x1f: case 0x20: case 0x21: case 0x22: case 0x23:
		case 0x24: case 0x28: case 0x29: case 0x34: case 0x35: case 0x36: case 0x37: case 0x38: case 0x39:
			return true;
		default:
			return false;
		}
	};
	node = this->m_pPanelsVL;
	if (node->part != 0xffffffffu) {
		do {
			SNewVehicleHierarchyPart *p = parts + node->part;
			if (p->m_MovingPartRef != -1) {
				if (this->m_pMParts != nullptr && this->m_bStepHierarchyFlattened) {
					*top = &this->m_pMParts->m_FlatHierarchy[p->m_MovingPartRef];
				}
				else {
					*top = nullptr;
				}
				top = top + 1;
			}
			int dsi = p->m_DamagePartRef;
			if (dsi != -1 && dsi < this->m_NumDS) {
				uint type = p->m_eType;
				uint sub = p->m_eSubType;
				bool window = (type == 1 && 0x42 <= sub && sub < 0x46) || (type == 8 && 0x48 <= sub && sub < 0x4e);
				if (!window) {
					cDamageSection *ds = &this->m_pDSecs->m_DSecs[dsi];
					ds->SetWindowState(eSmashed, this, true);
					ds->damage[1] = 1.0f;
					ds->damage[0] = 1.0f;
					MAm4 matt;
					if (top[-1] != nullptr) {
						matt = *top[-1];
					}
					else {
						for (int c = 0; c < 4; c++) {
							for (int r = 0; r < 4; r++) {
								AP_F4(matt.m_Matrix.col[c])[r] = (c == r) ? 1.0f : 0.0f;
							}
						}
					}
					if (chassisBreaks || (sub != 0x25 && sub != 0x27)) {
						if (detachable(p)) {
							ds->DSstatechange(eDetached, this, matt, true, nullptr, false);
						}
						if (p->m_eSubType == 0x26) {
							pChassisCol = (PHcollisionModel *)(intptr_t)phGetModel((MMmodelList *)this->m_pModels, (int)p->m_PhysicsModelRef);
							ds->damage[1] = 1.0f;
							ds->damage[0] = 1.0f;
						}
					}
				}
			}
			top = top - node->pop;
			node = node + 1;
		} while (node->part != 0xffffffffu);
		parts = (SNewVehicleHierarchyPart *)(this->m_pHierarchy + 1);
	}
	node = this->m_pWheelsVL;
	if (node->part != 0xffffffffu) {
		do {
			SNewVehicleHierarchyPart *p = parts + node->part;
			if (p->m_eType == 2) {
				int idx;
				switch (p->m_eSubType) {
				case 0x1e: idx = 1; break;
				case 0x1b: idx = 2; break;
				case 0x1d: idx = 3; break;
				case 0x2b: idx = 4; break;
				case 0x2a: idx = 5; break;
				case 0x89: idx = 6; break;
				case 0x8a: idx = 7; break;
				default: idx = 0; break;
				}
				if (!this->m_damagewheels.damagewheel[idx].bOff) {
					this->m_damagewheels.damagewheel[idx].bShot = true;
					this->m_damagewheels.bTouched = true;
					this->DetachWheel(*p, m4VehicleMatrix);
				}
			}
			node = node + 1;
		} while (node->part != 0xffffffffu);
	}
	this->m_bExploded = true;
	PHobject *phys = this->m_piHandling.m_pPointer->GetPhysicsObject();
	if (pChassisCol != nullptr && chassisBreaks && phys != nullptr) {
		this->ReleaseCollisionShape();
		this->m_bChassisBroken = true;
		phObjectModelSet(phys, pChassisCol);
	}
	if (((CVehicleSpecification *)this->m_piSpecification.m_pPointer)->GetHandlingType() != EFactoryType_Bike_Handling) {
		CIVehicleManager *mgr = (CIVehicleManager *)this->m_piManager.m_pPointer;
		float tx = mgr->GetRandom();
		tx = tx * (480400.0f / phObjectMassTensor(phys)[0]);
		float ty = mgr->GetRandom();
		ty = ty * (480400.0f / phObjectMassTensor(phys)[1]);
		float tz = mgr->GetRandom();
		tz = tz * (480400.0f / phObjectMassTensor(phys)[2]);
		MAv3 torquemada;
		AP_F4(torquemada.m_Vector)[0] = tx;
		AP_F4(torquemada.m_Vector)[1] = ty;
		AP_F4(torquemada.m_Vector)[2] = tz;
		AP_F4(torquemada.m_Vector)[3] = 0.0f;
		phObjectApplyTorqueAtCOG(phys, &torquemada);
	}
	this->m_Passengers.BlowOut(this);
	ICharacter *driver = this->m_piDriver.m_pPointer;
	if (driver != nullptr && this->m_bCanDetachDriver) {
		driver->TakeImpactDamageWhileInVehicle(1000.0f, CAutoPtr_IVehicle_int_{(IVehicle *)this});
	}
