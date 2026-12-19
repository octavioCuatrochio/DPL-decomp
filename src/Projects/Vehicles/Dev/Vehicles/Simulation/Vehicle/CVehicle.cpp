// STATUS: PORTED untested: 0x2e36c8(FreeBucket: PS2 null-crash; asm-reviewed) 0x2e3860(ReleaseRTModel; asm-reviewed) 0x2e5190(DSstatechange; asm-reviewed) 0x2e67a8(Revert; asm-reviewed) 0x2e68c0(FindDPIDFromSubType; asm-reviewed) 0x2e7c60(RestoreState; asm-reviewed) 0x2ea4e8(GetWheelTransform; asm-reviewed 2026-12-12) 0x2eb750(DrawVehicleHierarchy; asm-reviewed 2026-12-12) 0x2ecff0(DrawShadowOnly; asm-reviewed) 0x2eeca8(CoreInitialise; asm-reviewed) 0x2f73a8(CreateInPlace_CVehicle; asm-reviewed) 0x2f73e0(cDamageSectionHolder::ResetDamage; asm-reviewed) 0x2f7748/0x2f7780(Initialise; asm-reviewed) 0x3d5ec8(RestoreDamage; asm-reviewed)
// note (retest 2026-12-11, ticked per policy): sAnimatingPanel::Init NaN = sqrt.s of a negative on garbage non-orthonormal matrices (PS2 FPU takes |x|); GetCarShadowPlane = valid[] out-param of the mocked GetAllWheelContactFrames not replayed (stack garbage both sides); ReleaseCollisionShape/Step/UpdateSFX = 1 garbage trial each
// note (retest 2026-12-14, classified): GetPassengers 0x3d6c58 / sPassengers::Get 0x3d7d18 = random m_pNext: the count is a byte distance / element size (8 on the PS2, 16 on PC); SetCustomCarData 0x3d6010 m_pParams = PC offset
// bucket: broken   PS2 file: Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/CVehicle.cpp
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/CVehicle.cpp
#include "dpl.h"
#include "vu0_math.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2e3300 sBulletHolder::FreeModels
void sBulletHolder::FreeModels() {
	CIVehicleManager *vehicleMgr = (CIVehicleManager *)_7hamster_g_aSingletons[0xc4];
	for (int panel = 0; panel < 20; panel++) {
		for (int material = 0; material < 2; material++) {
			for (int bucket = 0; bucket < 8; bucket++) {
				this->m_PanelData[panel].m_nActive[material][bucket] = 0;
				if (this->m_pBulletModels[panel][material][bucket] != nullptr) {
					vehicleMgr->CIVehicleManager::ReleaseRuntimeModel(_13sBulletHolder_materials[material], this->m_pBulletModels[panel][material][bucket]);
				}
			}
		}
	}
}

// 0x2e3438 sBulletHolder::CheckRebuild
void sBulletHolder::CheckRebuild(uint panel, struct cDamageSection &DSec, struct cBulletDataReader &bullets, eVehiclePriority pri, struct MAm4 &m4VehicleMatrix, struct CVehicle *pOwner) {
	if (panel >= 20) {
		return;
	}
	if (fabsf(DSec.damage[0] - this->m_PanelData[panel].damage[0]) <= 0.125f) {
		if (fabsf(DSec.damage[1] - this->m_PanelData[panel].damage[1]) <= 0.125f) {
			return;
		}
	}
	DSec.window.hits = 0;
	memset(this->m_PanelData[panel].m_nActive, 0, 0x40);
	this->m_PanelData[panel].damage[1] = 0.0f;
	this->m_PanelData[panel].damage[0] = 0.0f;
	memset(this->m_PanelData[panel].numbuckets, 0, 8);
	this->m_PanelData[panel].damage[0] = DSec.damage[0];
	this->m_PanelData[panel].damage[1] = DSec.damage[1];
	for (int material = 0; material < 2; material++) {
		for (int bucket = 0; bucket < 8; bucket++) {
			cQuadDecalBucket *model = this->m_pBulletModels[panel][material][bucket];
			if (model != nullptr) {
				model->m_nQuads = 0;
				model->m_Next = 0;
			}
		}
	}
	for (uint material = 0; material < 2; material++) {
		for (int bucket = 0; bucket < 8; bucket++) {
			if (this->m_pBulletModels[panel][material][bucket] != nullptr) {
				uint32 *header = bullets.m_pHeader;
				uint holeEnd;
				if (panel + 1 < header[1]) {
					holeEnd = header[panel + 3];
				} else {
					holeEnd = header[0];
				}
				for (uint holeindex = header[panel + 2]; holeindex < holeEnd; holeindex++) {
					unsigned char *slot = &this->m_BulletHoleBkt[holeindex];
					if ((uint)bucket == *slot) {
						*slot = 0xff;
						this->AddBulletHole(holeindex, panel, &DSec, bullets, pri, nullptr, m4VehicleMatrix, pOwner);
					}
				}
			}
		}
	}
}

// 0x2e36c8 sBulletHolder::FreeBucket
void sBulletHolder::FreeBucket(struct CAutoPtr_const_IVehicleSpecificationInternal_int_ piSpec, int panel, int material, int bucket) {
	cBulletDataReader bullets;
	bullets.m_pHeader = piSpec.m_pPointer->m_pBulletData;
	bullets.m_pBullets = nullptr;
	bullets.FindBullets();
	if (this->m_pBulletModels[panel][material][bucket] != nullptr) {
		((CIVehicleManager *)(_7hamster_g_aSingletons[0xc4]))->CIVehicleManager::ReleaseRuntimeModel(_13sBulletHolder_materials[material], this->m_pBulletModels[panel][material][bucket]);
		this->m_nModels = this->m_nModels - 1;
		this->m_PanelData[panel].numbuckets[material] = this->m_PanelData[panel].numbuckets[material] - 1;
	}
	this->m_PanelData[panel].m_nActive[material][bucket] = 0;
	uint32 firstHole = bullets.m_pHeader[panel + 2];
	uint32 endHole;
	if ((uint)(panel + 1) < bullets.m_pHeader[1]) {
		endHole = bullets.m_pHeader[panel + 3];
	} else {
		endHole = bullets.m_pHeader[0];
	}
	for (int i = (int)(endHole - firstHole) - 1; i >= 0; i--) {
		if ((uint)(bullets.m_pBullets[firstHole + i].m_bIsOnGlass != 0) == (uint)material && (uint)bucket == this->m_BulletHoleBkt[firstHole + i]) {
			this->m_BulletHoleBkt[firstHole + i] = 0xff;
		}
	}
}

// 0x2e3860 sBulletHolder::ReleaseRTModel
bool sBulletHolder::ReleaseRTModel(struct CAutoPtr_const_IVehicleSpecificationInternal_int_ piSpec, struct MAv4 &refpos, struct MAm4 &m4VehicleMatrix) {
	float bestDistSq = 0.0f;
	int bestPanel = -1;
	int bestMaterial = -1;
	for (int panel = 0; panel < 20; panel++) {
		for (int material = 0; material < 2; material++) {
			if (this->m_PanelData[panel].numbuckets[material] == 0) {
				continue;
			}
			float *pos = AP_F4(this->m_PanelData[panel].m_pos.m_Vector);
			float rel[4];
			float distSq = 0.0f;
			for (int lane = 0; lane < 4; lane++) {
				rel[lane] = (AP_F4(m4VehicleMatrix.m_Matrix.col[0])[lane] * pos[0] +
				             AP_F4(m4VehicleMatrix.m_Matrix.col[1])[lane] * pos[1] +
				             AP_F4(m4VehicleMatrix.m_Matrix.col[2])[lane] * pos[2] +
				             AP_F4(m4VehicleMatrix.m_Matrix.col[3])[lane] * pos[3]) - AP_F4(refpos.m_Vector)[lane];
			}
			distSq = rel[0] * rel[0] + rel[1] * rel[1] + rel[2] * rel[2] + rel[3] * rel[3];
			if (bestDistSq < distSq) {
				bestDistSq = distSq;
				bestPanel = panel;
				bestMaterial = material;
			}
		}
	}
	if (bestPanel == -1 || bestMaterial == -1) {
		return false;
	}
	uint numHeld = 0;
	uint bucket = 0;
	uint numBuckets = this->m_PanelData[bestPanel].numbuckets[bestMaterial];
	if (numBuckets != 0) {
		do {
			if (this->m_pBulletModels[bestPanel][bestMaterial][bucket] != nullptr) {
				numHeld = (numHeld + 1) & 0xff;
			}
			bucket = (bucket + 1) & 0xff;
		} while (bucket < 8 && numHeld < numBuckets);
	}
	this->FreeBucket(piSpec, bestPanel, bestMaterial, (bucket - 1) & 0xff);
	return true;
}

// 0x2e39f0 cDamageSection::EmergencyGetOffMulti
void cDamageSection::EmergencyGetOffMulti(struct CVehicle *pOwner, bool bnodrop) {
	if (this->state != eLoose) {
		return;
	}
	uint i = (uint)(this - &pOwner->m_pDSecs->m_DSecs[0]);
	SNewVehicleHierarchyPart *mypart = pOwner->m_pParts + pOwner->m_pDPLUT[i];
	bool detachNow = false;
	if (mypart->m_eType == 1 && (uint)(mypart->m_eSubType - 0x23) < 2) {
		detachNow = true;
	} else if (mypart->m_eType == 1 && mypart->m_eSubType == 5) {
		if (((CVehicleSpecification *)(pOwner->m_piSpecification.m_pPointer))->CVehicleSpecification::VehicleHasAPickupGateBoot()) {
			detachNow = true;
		}
	}
	if (detachNow) {
		if (bnodrop) {
			this->Revert(pOwner);
		} else {
			if (pOwner->GetDamageSectionHolderIfNecessary() && pOwner->GetMovingPartHolderIfNecessary() && i != 0xffffffff) {
				MAm4 partTransform;
				pOwner->GetFlattenedPartTransform(pOwner->m_pDPLUT[i], partTransform);
				cDamageSection *pDSec = &pOwner->m_pDSecs->GetDSec(i);
				pDSec->DSstatechange(eDetached, pOwner, partTransform, true, nullptr, false);
			}
		}
	} else {
		sOpenCarDoorInstruction inst;
		bool idontcare;
		inst.data.startangle = pOwner->GetDoorOpenPosition(i, (ePartSubType)mypart->m_eSubType, idontcare, nullptr);
		inst.data.fBlendFromPhysics = 0;
		inst.data.fBlendToPhysics = 0;
		inst.data.fForcePhysical = 0;
		inst.data.fForceNonPhysical = 0;
		inst.data.isslidingdoor = 0;
		inst.msgid = eMsgOpenCarDoor;
		inst.data.partID = (ePartSubType)mypart->m_eSubType;
		inst.data.time = 0.5f;
		inst.data.delay = 0.0f;
		inst.data.endangle = 0.0f;
		pOwner->SendVehicleMessage(inst);
		this->Revert(pOwner);
	}
}

// 0x2e3bf0 CVehicle::ResetMovingParts
void CVehicle::ResetMovingParts() {
	if (this->m_pMParts == nullptr) {
		return;
	}
	for (int i = 0; i < 20; i++) {
		sData &d = this->m_pMParts->m_MParts[i].data;
		AP_SET4(d.m_trans.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
		AP_SET4(d.m_trans.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
		AP_SET4(d.m_trans.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
		AP_SET4(d.m_trans.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(d.m_prtrans.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
		AP_SET4(d.m_prtrans.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
		AP_SET4(d.m_prtrans.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
		AP_SET4(d.m_prtrans.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
		d.m_bLastIdentity = true;
		d.m_bIdentity = true;
		d.m_bMiss1Store = false;
		d.m_bLastOverride = false;
		d.m_bOverride = false;
	}
}

// 0x2e3c80 CVehicle::IncPhysicalChildren
bool CVehicle::IncPhysicalChildren() {
	if (this->m_PhysicalPartCount > 8) {
		return false;
	}
	bool canMakePhysical = false;
	if (this->m_bMultiAllowed != 0 && this->m_piPartner.m_pPointer == nullptr) {
		bool blockedByCop = false;
		if ((uint)(this->m_PhysicsPri - 6) < 2) {
			blockedByCop = ((CVehicleSpecification *)(this->m_piSpecification.m_pPointer))->CVehicleSpecification::VehicleIsACop();
		}
		if (!blockedByCop) {
			if (this->m_PhysicsPri != eVehicleControlScripted && this->m_PhysicsState == eDynamic &&
			    this->m_piHandling.m_pPointer->GetPhysicsState() == eNormal) {
				canMakePhysical = true;
			}
		}
	}
	if (!canMakePhysical) {
		return false;
	}
	this->m_PhysicalPartCount = this->m_PhysicalPartCount + 1;
	if (this->m_PhysicalPartCount == 1) {
		this->MakeMulti();
	}
	return true;
}

// 0x2e3d60 CVehicle::GetBulletHolder
void CVehicle::GetBulletHolder() {
	IVehicleManager *manager = this->m_piManager.m_pPointer;
	MAv4 position = this->GetPosition();
	sBulletHolder *holder = (sBulletHolder *)((CIVehicleManager *)manager)->CIVehicleManager::GetBulletHolder(position);
	this->m_pBulletHoleMgr = holder;
	if (holder == nullptr) {
		return;
	}
	AP_F4(holder->m_PanelData[0].m_pos.m_Vector)[0] = 0.0f;
	AP_F4(holder->m_PanelData[0].m_pos.m_Vector)[1] = 0.0f;
	AP_F4(holder->m_PanelData[0].m_pos.m_Vector)[2] = 0.0f;
	AP_F4(holder->m_PanelData[0].m_pos.m_Vector)[3] = 1.0f;
	for (int panel = 0; panel < 20; panel++) {
		holder->m_PanelData[panel].Reset();
		if (panel + 1 < 20) {
			AP_F4(holder->m_PanelData[panel + 1].m_pos.m_Vector)[0] = 0.0f;
			AP_F4(holder->m_PanelData[panel + 1].m_pos.m_Vector)[1] = 0.0f;
			AP_F4(holder->m_PanelData[panel + 1].m_pos.m_Vector)[2] = 0.0f;
			AP_F4(holder->m_PanelData[panel + 1].m_pos.m_Vector)[3] = 1.0f;
		}
	}
	memset(holder->m_pBulletModels, 0, sizeof(holder->m_pBulletModels));
	holder->Reset();
	SNewVehicleHierarchyDamagingPart *damagingPart = this->m_pDParts;
	uint numDamagingParts = (uint)(ushort)this->m_pHierarchy->m_uiNumDamagingParts;
	for (uint i = 0; i < numDamagingParts; i++) {
		MAm4 DPTI;
		DPTI.invertRotateTranslate(damagingPart->m_PhysTrans);
		damagingPart++;
		for (int lane = 0; lane < 4; lane++) {
			AP_F4(this->m_pBulletHoleMgr->m_PanelData[i].m_pos.m_Vector)[lane] = AP_F4(DPTI.m_Matrix.col[3])[lane];
		}
	}
}

// 0x2e3ea8 CVehicle::GetDamageSectionHolderIfNecessary
bool CVehicle::GetDamageSectionHolderIfNecessary() {
	if (this->m_pDSecs != nullptr) {
		return true;
	}
	this->m_pDSecs = (CVehicle__cDamageSectionHolder *)((CIVehicleManager *)this->m_piManager.m_pPointer)->CIVehicleManager::GetDamageSectionHolder(CAutoPtr_IVehicle_int_{(IVehicle *)this});
	if (this->m_pDSecs == nullptr) {
		return false;
	}
	for (int i = 0; i < 20; i++) {
		cDamageSection *dsec = &this->m_pDSecs->m_DSecs[i];
		new ((void *)dsec) cDamageSection;
		dsec->pPhys = nullptr;
		dsec->window.state = (eState__700_30901)0;
		dsec->window.hits = 0;
		dsec->window.pad = 0;
		dsec->Reset();
	}
	int variant = (int)this->m_variant;
	for (uint i = 0; i < (uint)this->m_NumDS; i++) {
		if ((this->m_pParts[this->m_pDPLUT[i]].m_PartFlags & 0x2000000) != 0) {
			cDamageSection &dsec = this->m_pDSecs->m_DSecs[i];
			if (variant == 0) {
				dsec.flags = dsec.flags & 0xffdf;
			} else {
				dsec.flags = dsec.flags | 0x20;
			}
			variant = variant - 1;
		}
	}
	return true;
}

// 0x2e4000 CVehicle::GetMovingPartHolderIfNecessary
bool CVehicle::GetMovingPartHolderIfNecessary() {
	if (this->m_pMParts != nullptr) {
		return true;
	}
	this->m_pMParts = (CVehicle__cMovingPartHolder *)((CIVehicleManager *)this->m_piManager.m_pPointer)->CIVehicleManager::GetMovingPartHolder(CAutoPtr_IVehicle_int_{(IVehicle *)this});
	if (this->m_pMParts == nullptr) {
		return false;
	}
	for (int i = 0; i < 20; i++) {
		new ((void *)&this->m_pMParts->m_MParts[i]) sMovingPart;
		this->m_pMParts->m_MParts[i].Reset();
	}
	return true;
}

// 0x2e40d0 CVehicle::GetAnimatingPanelManagerIfNecessary
bool CVehicle::GetAnimatingPanelManagerIfNecessary() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CVehicle *pToCopy;
	// struct CVehicle *from;
	// struct CVehicle *p;
	// struct IVehicle *from;
  bool bVar1;
  CVehicle__sAnimatingPanelManager *this_00;
  int iVar2;
  
  bVar1 = true;
  if (this->m_pDoorOpener == (CVehicle__sAnimatingPanelManager *)0x0) {
    this_00 = (CVehicle__sAnimatingPanelManager *)(((CIVehicleManager *)((CIVehicleManager *)(this->m_piManager).m_pPointer))->CIVehicleManager::GetAnimatingPanelManager(CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))(this)}));
    this->m_pDoorOpener = this_00;
    if (this_00 == (CVehicle__sAnimatingPanelManager *)0x0) {
      bVar1 = false;
    }
    else {
      iVar2 = 6;
      do {
        bVar1 = iVar2 != -1;
        iVar2 = iVar2 + -1;
      } while (bVar1);
      ((CVehicle__sAnimatingPanelManager *)(this_00))->CVehicle__sAnimatingPanelManager::Reset();
      bVar1 = true;
    }
  }
  return bVar1;
}

// 0x2e4150 CVehicle::GetMutableCollisionIfNecessary
bool CVehicle::GetMutableCollisionIfNecessary() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CVehicle *pToCopy;
	// struct CVehicle *from;
	// struct CVehicle *p;
	// struct IVehicle *from;
	// PHobject *pPhys;
  IHandlingInternal *pIVar1;
  cMutableCollisionShape *pcVar3;
  PHobject *pPhys;
  PHcollisionModel *pPVar5;
  
  if (this->m_bExploded == false) {
    pcVar3 = this->m_pMCol;
  }
  else {
    if (this->m_bChassisBroken != false) {
      return false;
    }
    pcVar3 = this->m_pMCol;
  }
  if (pcVar3 != (cMutableCollisionShape *)0x0) {
    return true;
  }
  pcVar3 = (cMutableCollisionShape *)(((CIVehicleManager *)((CIVehicleManager *)(this->m_piManager).m_pPointer))->CIVehicleManager::GetMutableCollisionShape(CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))(this)}));
  this->m_pMCol = pcVar3;
  if (pcVar3 == (cMutableCollisionShape *)0x0) {
    return false;
  }
  new ((void *)(pcVar3)) cMutableCollisionShape();
  pIVar1 = (this->m_piHandling).m_pPointer;
  pPhys = (pIVar1)->GetPhysicsObject();
  pPVar5 = ((CVehicleSpecification *)((CVehicleSpecification *)(this->m_piSpecification).m_pPointer))->CVehicleSpecification::GetCollisionModel();
  ((cMutableCollisionShape *)(this->m_pMCol))->cMutableCollisionShape::InitialiseBaseShape(pPVar5);
  pPVar5 = ((cMutableCollisionShape *)(this->m_pMCol))->cMutableCollisionShape::GetPhysicsModel();
  phObjectModelSet(pPhys,pPVar5);
  this->m_pLocalMCol = this->m_pMCol;
  return true;
}

// 0x2e4210 CVehicle::ReleaseDamageSectionHolder
bool CVehicle::ReleaseDamageSectionHolder() {
	CVehicle__cDamageSectionHolder *holder = this->m_pDSecs;
	if (holder == nullptr) {
		return false;
	}
	for (int i = 19; i >= 0; i--) {
		cDamageSection *dsec = &holder->m_DSecs[i];
		if ((short)dsec->state != 0 || dsec->pPhys != nullptr) {
			dsec->Revert(this);
		}
	}
	holder = this->m_pDSecs;
	if (holder != nullptr) {
		for (int i = 19; i >= 0; i--) {
			holder->m_DSecs[i].~cDamageSection();
		}
	}
	((CIVehicleManager *)this->m_piManager.m_pPointer)->CIVehicleManager::ReleaseDamageSectionHolder(reinterpret_cast<void *&>(this->m_pDSecs));
	this->m_pDSecs = nullptr;
	return true;
}

// 0x2e42f0 CVehicle::ReleaseCollisionShape
bool CVehicle::ReleaseCollisionShape() {
	if (this->m_pLocalMCol == nullptr) {
		return false;
	}
	bool override = true;
	if (this->m_pLocalMCol == this->m_pMCol) {
		bool skip = false;
		if (this->m_bExploded != false) {
			override = false;
			if (this->m_bChassisBroken != false) {
				skip = true;
			}
		}
		if (!skip) {
			PHobject *pPhys = this->m_piHandling.m_pPointer->GetPhysicsObject();
			PHcollisionModel *model = ((CVehicleSpecification *)(this->m_piSpecification.m_pPointer))->CVehicleSpecification::GetCollisionModel();
			phObjectModelSet((OBobject *)pPhys, model);
			override = false;
		}
	}
	this->m_pLocalMCol->~cMutableCollisionShape();
	((CIVehicleManager *)this->m_piManager.m_pPointer)->CIVehicleManager::ReleaseMutableCollisionShape(reinterpret_cast<void *&>(this->m_pLocalMCol));
	this->m_pLocalMCol = nullptr;
	if (!override) {
		this->m_pMCol = nullptr;
	}
	return true;
}

// 0x2e43b0 CVehicle::UpdateMovingPartsTransforms
void CVehicle::UpdateMovingPartsTransforms(struct MAm4 &m4VehicleMatrix, bool changingtransforms) {
	// Rewritten from the asm (0x2e43b0).
	if (this->m_pMParts == nullptr) {
		return;
	}
	bool changing = changingtransforms;
	auto identity = [](MAm4 &m) {
		for (int c = 0; c < 4; c++) {
			for (int r = 0; r < 4; r++) {
				AP_F4(m.m_Matrix.col[c])[r] = (c == r) ? 1.0f : 0.0f;
			}
		}
	};
	// broken-off / physical panels: follow their physics objects
	if (this->m_pDSecs != nullptr) {
		for (uint i = 0; i < (uint)this->m_pHierarchy->m_uiNumDamagingParts; i++) {
			cDamageSection *ds = &this->m_pDSecs->m_DSecs[i];
			SNewVehicleHierarchyPart *p = this->m_pParts + this->m_pDPLUT[i];
			if (2 <= (ushort)ds->state && ds->pPhys != nullptr && p->m_MovingPartRef != -1) {
				sMovingPart *mp = &this->m_pMParts->m_MParts[p->m_MovingPartRef];
				changing = true;
				MAm4 t = *(MAm4 *)phObjectTransform((PHbaseObj *)ds->pPhys) * this->m_pDParts[i].m_PhysTrans;
				mp->data.m_trans = t;
				mp->data.m_bOverride = true;
				mp->data.m_bIdentity = false;
			}
		}
	}
	// animating doors
	CVehicle__sAnimatingPanelManager *opener = this->m_pDoorOpener;
	if (opener != nullptr && 0 < opener->ndoors) {
		changing = true;
		for (uint i = 0; i < (uint)this->m_pHierarchy->m_uiNumMovingParts; i++) {
			SNewVehicleHierarchyPart *p = this->m_pParts + this->m_pMPLUT[i];
			if (p->m_eType != 1) {
				continue;
			}
			opener = this->m_pDoorOpener;
			sMovingPart *mp = &this->m_pMParts->m_MParts[i];
			int found = -1;
			for (int d = 0; d < opener->ndoors; d++) {
				if ((uint)p->m_eSubType == (uint)opener->doors[d].params.partID && opener->doors[d].params.delay == 0.0f) {
					found = d;
					break;
				}
			}
			if (found == -1) {
				continue;
			}
			CVehicle__sAnimatingPanel *door = &opener->doors[found];
			float f = 1.0f - door->params.time * door->ootimefull;
			MAm4 t = LinearInterpolate(door->from, door->to, f, 1, 2);
			mp->data.m_trans = t;
			mp->data.m_bIdentity = false;
			mp->data.m_bOverride = false;
			if (this->m_pDSecs != nullptr) {
				int dsi = p->m_DamagePartRef;
				if (dsi < 1) {
					continue;
				}
				cDamageSection *ds = &this->m_pDSecs->m_DSecs[dsi];
				if (ds->pPhys != nullptr && (ushort)ds->state == 3 && this->m_pMulti != nullptr) {
					phObjectSetJointPos(ds->pPhys, ((1.0f - f) * door->params.startangle + f * door->params.endangle) * 1.5707964f + -0.7853982f);
				}
			}
		}
	}
	auto crumpled = [this]() -> bool {
		return !(this->m_fCrumple[0][0] <= 1e-05f) || !(this->m_fCrumple[0][1] <= 1e-05f) ||
		       !(this->m_fCrumple[1][0] <= 1e-05f) || !(this->m_fCrumple[1][1] <= 1e-05f);
	};
	if (!changing) {
		if (this->m_pDSecs != nullptr && crumpled()) {
			return;
		}
		this->ReleaseCollisionShape();
		return;
	}
	// settle closed panels / reset destroyed ones
	for (uint i = 0; i < (uint)this->m_pHierarchy->m_uiNumMovingParts; i++) {
		sMovingPart *mp = &this->m_pMParts->m_MParts[i];
		if (mp->data.m_bIdentity) {
			continue;
		}
		SNewVehicleHierarchyPart *p = this->m_pParts + this->m_pMPLUT[i];
		if (p->m_eType != 1) {
			continue;
		}
		int dsi = p->m_DamagePartRef;
		if (dsi >= 0 && this->m_pDSecs != nullptr) {
			uint state = (ushort)this->m_pDSecs->m_DSecs[dsi].state;
			if (1 <= state) {
				if (state < 4) {
					continue;
				}
				identity(mp->data.m_trans);
				identity(mp->data.m_prtrans);
				mp->data.m_bIdentity = true;
				mp->data.m_bOverride = false;
				mp->data.m_bLastIdentity = true;
				mp->data.m_bMiss1Store = false;
				mp->data.m_bLastOverride = false;
				continue;
			}
		}
		MAm4 &t = mp->data.m_trans;
		if (0.99f < AP_F4(t.m_Matrix.col[0])[0] && 0.99f < AP_F4(t.m_Matrix.col[1])[1] && 0.99f < AP_F4(t.m_Matrix.col[2])[2]) {
			float *c3 = AP_F4(t.m_Matrix.col[3]);
			if ((c3[0] * c3[0] + c3[1] * c3[1]) + c3[2] * c3[2] < 1.0000001e-06f) {
				bool wasIdentity = mp->data.m_bLastIdentity;
				mp->data.m_bIdentity = true;
				if (!wasIdentity) {
					this->m_LastPanelClosed = (ePartSubType)p->m_eSubType;
				}
			}
		}
	}
	if (!this->GetMutableCollisionIfNecessary()) {
		return;
	}
	bool havedonereset = false;
	for (uint i = 0; i < (uint)this->m_pHierarchy->m_uiNumMovingParts; i++) {
		SNewVehicleHierarchyPart *p = this->m_pParts + this->m_pMPLUT[i];
		if (p->m_eType != 1 || p->m_DamagePartRef == -1) {
			continue;
		}
		sMovingPart *mp = &this->m_pMParts->m_MParts[i];
		if (mp->data.m_bIdentity || mp->data.m_bOverride) {
			continue;
		}
		if (this->m_pDSecs != nullptr) {
			cDamageSection *ds = &this->m_pDSecs->m_DSecs[p->m_DamagePartRef];
			if (ds->pPhys != nullptr || 4 <= (ushort)ds->state) {
				continue;
			}
		}
		uint sub = p->m_eSubType;
		if (sub == 0x3a || sub == 0x3c || sub == 0x3b) {
			continue;
		}
		if (!havedonereset) {
			havedonereset = true;
			this->m_pMCol->ResetExtraPrims();
		}
		MAv4 vel, avel;
		for (int r = 0; r < 4; r++) {
			AP_F4(vel.m_Vector)[r] = 0.0f;
			AP_F4(avel.m_Vector)[r] = 0.0f;
		}
		CVehicle__sAnimatingPanelManager *op = this->m_pDoorOpener;
		if (op != nullptr && 0 < op->ndoors) {
			for (int d = 0; d < op->ndoors; d++) {
				if (sub == (uint)op->doors[d].params.partID && op->doors[d].params.delay == 0.0f) {
					avel = op->doors[d].avel;
					vel = op->doors[d].vel;
					break;
				}
			}
		}
		PHcollisionModel *model = (PHcollisionModel *)phGetModel((MMmodelList *)this->m_pModels, (int)p->m_PhysicsModelRef);
		if (model == nullptr) {
			continue;
		}
		uint count = (uint)phCMGetCount(model);
		if (count == 0) {
			continue;
		}
		MAm4 phystrans;
		phystrans.invertRotateTranslate(this->m_pDParts[p->m_DamagePartRef].m_PhysTrans);
		MAm4 partM;
		this->GetFlattenedPartTransform((int32)this->m_pMPLUT[i], partM);
		MAm4 m = partM * phystrans;
		for (uint j = (count != 1) ? 1u : 0u; j < count; j++) {
			PHprimitive *prim = phCMGetPrimitive(model, (int)j);
			if (prim != nullptr) {
				this->m_pMCol->AddPrimitive(prim, m, vel, avel);
			}
		}
	}
	if (havedonereset) {
		this->m_pMCol->Update(this->m_piHandling.m_pPointer->GetPhysicsObject());
		return;
	}
	if (this->m_pDSecs != nullptr && crumpled()) {
		this->m_pMCol->ResetExtraPrims();
		return;
	}
	this->ReleaseCollisionShape();
}

// 0x2e4d00 cDamageSection::MakePhysical
void cDamageSection::MakePhysical(struct MAm4 &partM, PHmodelList *pModels, PHobject *pparent, struct SNewVehicleHierarchyPart &part, struct SNewVehicleHierarchyDamagingPart &LPD, struct MAm4 &m4VehicleMatrix, struct CVehicle *pOwner) {
	// angular-velocity block rewritten from the asm (Ghidra divided 0 by the length)
	PHcollisionModel *model = (PHcollisionModel *)phGetModel((MMmodelList *)pModels, (uint)part.m_PhysicsModelRef);
	if (model == nullptr) {
		return;
	}
	if (phCMGetCount(model) < 1) {
		return;
	}
	if (phCMGetPrimitive(model, 0) == nullptr) {
		return;
	}
	MAm4 phystransI;
	phystransI.invertRotateTranslate(LPD.m_PhysTrans);
	MAm4 partI = partM * phystransI;
	MAm4 ctrans = m4VehicleMatrix * partI;
	MAq tempq = MAq::construct(ctrans);
	MAv3 tempv;
	for (int i = 0; i < 3; i++) {
		AP_F4(tempv.m_Vector)[i] = 0.0f + AP_F4(ctrans.m_Matrix.col[3])[i];
	}
	AP_F4(tempv.m_Vector)[3] = 0.0f;
	phObjectCreate(g_physics_engine, model, &tempv, &tempq, &this->pPhys);
	if (this->pPhys == nullptr) {
		return;
	}
	MAv3 MOI;
	for (int i = 0; i < 3; i++) {
		AP_F4(MOI.m_Vector)[i] = 0.0f + AP_F4(LPD.m_MOIandMass.m_Vector)[i];
	}
	AP_F4(MOI.m_Vector)[3] = 0.0f;
	phObjectMassSet(this->pPhys, AP_F4(LPD.m_MOIandMass.m_Vector)[3]);
	phObjectMassTensorSet(this->pPhys, &MOI);
	unsigned int group = phObjectCollisionGroupGet((PHbaseObj *)pOwner->m_piHandling.m_pPointer->GetPhysicsObject());
	phObjectCollisionGroupSet((PHbaseObj *)this->pPhys, group == 4 ? 5u : group);
	MAv3 CAV, TV;
	phObjectGetAngularVelocity(pparent, &CAV);
	phObjectGetVelocity(pparent, &TV);
	float *cav = AP_F4(CAV.m_Vector);
	float *tv = AP_F4(TV.m_Vector);
	// r = (vehicle matrix without translation) * phystransI.col3
	float *p = AP_F4(phystransI.m_Matrix.col[3]);
	float *c0 = AP_F4(m4VehicleMatrix.m_Matrix.col[0]);
	float *c1 = AP_F4(m4VehicleMatrix.m_Matrix.col[1]);
	float *c2 = AP_F4(m4VehicleMatrix.m_Matrix.col[2]);
	const float c3[4] = {0.0f, 0.0f, 0.0f, 1.0f};
	float r[4];
	for (int i = 0; i < 4; i++) {
		r[i] = ((c0[i] * p[0] + c1[i] * p[1]) + c2[i] * p[2]) + c3[i] * p[3];
	}
	r[3] = 0.0f;
	float lenSq = (cav[0] * cav[0] + cav[1] * cav[1]) + cav[2] * cav[2];
	if (!(lenSq < BITCAST(float, 0x2edbe6feu))) {
		float inv = 1.0f / sqrtf(lenSq);
		float axis[4];
		for (int i = 0; i < 4; i++) {
			axis[i] = cav[i] * inv;
		}
		float d = (axis[0] * r[0] + axis[1] * r[1]) + axis[2] * r[2];
		for (int i = 0; i < 3; i++) {
			r[i] = r[i] - axis[i] * d;
		}
		float x[3];
		x[0] = cav[1] * r[2] - r[1] * cav[2];
		x[1] = cav[2] * r[0] - r[2] * cav[0];
		x[2] = cav[0] * r[1] - r[0] * cav[1];
		for (int i = 0; i < 3; i++) {
			tv[i] = tv[i] + x[i];
		}
		tv[3] = tv[3] + axis[3];
	}
	phObjectVelocitySet(this->pPhys, &TV);
	phObjectAngularVelocitySet(this->pPhys, &CAV);
	unsigned int lineCheck = phObjectGetLineCheck((PHbaseObj *)pOwner->m_piHandling.m_pPointer->GetPhysicsObject());
	phObjectSetLineCheck((PHbaseObj *)this->pPhys, lineCheck & 0xfffffffd);
	MAm4 m4VehicleMatrixI;
	m4VehicleMatrixI.invertRotateTranslate(m4VehicleMatrix);
	MAm4 *physM = (MAm4 *)phObjectTransform((PHbaseObj *)this->pPhys);
	if (part.m_MovingPartRef != -1 && pOwner->GetMovingPartHolderIfNecessary()) {
		short ref = part.m_MovingPartRef;
		MAm4 t = *physM * LPD.m_PhysTrans;
		sData &data = pOwner->m_pMParts->m_MParts[ref].data;
		data.m_trans = t;
		data.m_prtrans = t;
		pOwner->m_pMParts->m_MParts[(short)part.m_MovingPartRef].data.m_bIdentity = false;
		pOwner->m_pMParts->m_MParts[(short)part.m_MovingPartRef].data.m_bOverride = true;
	}
}

// 0x2e50c8 cDamageSection::DetachDamageVehicle
void cDamageSection::DetachDamageVehicle(struct CVehicle *pOwner) {
  bool bVar1;
  float fVar2;
  
  if (pOwner->m_PhysicsPri == eVehicleControlHighestPlayer) {
    bVar1 = ((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->IsCheatActive(eCheat_Invincibility);
  }
  else {
    bVar1 = false;
  }
  if (bVar1 == false) {
    bVar1 = false;
    if (pOwner->m_PhysicsPri == eVehicleControlHighestPlayer) {
      bVar1 = ((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->IsCheatActive(eCheat_IndestructableCars);
    }
    if (bVar1 == false) {
      fVar2 = 1.0f - this->Cdamage;
      fVar2 = pOwner->m_IDBar +
              BITCAST(float,BITCAST(int,fVar2) * (uint)(0.0f < fVar2)) / (float)pOwner->m_NumDS;
      fVar2 = BITCAST(float,BITCAST(int,fVar2) * (uint)(fVar2 < 1.0f) | (uint)(fVar2 >= 1.0f) * 0x3f800000);
      pOwner->m_IDBar = BITCAST(float,BITCAST(int,fVar2) * (uint)(0.0f < fVar2));
    }
  }
  return;
}

// 0x2e5190 cDamageSection::DSstatechange
PHobject *cDamageSection::DSstatechange(eDSstate newstate, struct CVehicle *pOwner, struct MAm4 &partM, bool dochilddetach, PHobject *pLinkTo, bool suppressfragments) {
	// Hand-written from the asm (0x2e5190; jump tables 0x44bff0 old state, 0x44c010 new state,
	// 0x44c030 joint parameters by part subtype).
	static const uint32 wind_matts[3] = {0, 1, 2};   // window substances (.rodata 0x44bfe0)
	auto mulv = [](MAm4 &m, const float v[4], float out[4]) {
		const float *c0 = AP_F4(m.m_Matrix.col[0]), *c1 = AP_F4(m.m_Matrix.col[1]);
		const float *c2 = AP_F4(m.m_Matrix.col[2]), *c3 = AP_F4(m.m_Matrix.col[3]);
		for (int k = 0; k < 4; k++) {
			out[k] = c0[k] * v[0] + c1[k] * v[1] + c2[k] * v[2] + c3[k] * v[3];
		}
	};
	// m * (v.xyz, 1) with the result's w cleared (the VU code sets w = 1 before and 0 after)
	auto xform = [&mulv](MAm4 &m, const float *v, float *out) {
		float in[4] = {v[0], v[1], v[2], 1.0f};
		mulv(m, in, out);
		out[3] = 0.0f;
	};
	auto len2 = [](const float *v) -> float { return v[0] * v[0] + v[1] * v[1] + v[2] * v[2]; };
	CIVehicleManager *vmgr = (CIVehicleManager *)_7hamster_g_aSingletons[0xc4];
	CAutoPtr_IVehicle_int_ piOwner = {(IVehicle *)pOwner};

	int32 dpid = (int32)(this - pOwner->m_pDSecs->m_DSecs);
	PHmodelList *pModels = pOwner->m_pModels;
	PHobject *pReturnPhys = nullptr;
	PHobject *pparent = pOwner->m_piHandling.m_pPointer->GetPhysicsObject();
	SNewVehicleHierarchyPart *currentPart = &pOwner->m_pParts[pOwner->m_pDPLUT[dpid]];
	SNewVehicleHierarchyDamagingPart *LPD = &pOwner->m_pDParts[dpid];
	MAm4 m4VehicleMatrix = pOwner->GetMatrix();
	if ((((uint16)this->flags >> 5) & 1) != 0) {
		return nullptr;
	}
	if ((uint32)newstate == (uint32)(uint16)this->state || currentPart->m_eSubType == 0x26) {
		return nullptr;
	}
	bool canMulti = false;
	if (pOwner->m_bMultiAllowed != 0 && pOwner->m_piPartner.m_pPointer == nullptr) {
		bool cop = false;
		if ((uint32)(pOwner->m_PhysicsPri - 6) < 2) {
			cop = ((CVehicleSpecification *)pOwner->m_piSpecification.m_pPointer)->VehicleIsACop();
		}
		if (!cop && pOwner->m_PhysicsPri != 5 && (int32)pOwner->m_PhysicsState == 0) {
			canMulti = (int32)pOwner->m_piHandling.m_pPointer->GetPhysicsState() == 0;
		}
	}
	int32 ns = (int32)newstate;
	if (!canMulti && ns >= 2 && ns < 4) {
		return nullptr;
	}
	if (pOwner->m_bRecordedVehicle && ns == 3) {
		return nullptr;
	}
	if (ns > 0 && ns < 4) {
		if (currentPart->m_MovingPartRef == -1) {
			return nullptr;
		}
		if (!pOwner->GetMovingPartHolderIfNecessary()) {
			return nullptr;
		}
	}
	if (((IInitialisationData *)_7hamster_g_aSingletons[0x4e])->LooseCarDoorsDisallowed() && ns == 3) {
		uint16 st = currentPart->m_eSubType;
		if (currentPart->m_eType == 1 && ((st >= 0x1f && st < 0x3a) || st == 1)) {
			return nullptr;
		}
	}
	uint16 flags = (uint16)this->flags;
	if ((flags & 1) != 0 && ns > 0) {
		return nullptr;
	}
	if (((flags >> 3) & 1) != 0 && ns == 3) {
		return nullptr;
	}
	if (((flags >> 4) & 1) != 0 && ns == 4) {
		return nullptr;
	}

	// ---- physical parent: nearest ancestor panel that is still attached and physical ----
	SNewVehicleHierarchyDamagingPart *pparLPD = nullptr;
	MAm4 *pparpartM = nullptr;
	if (1 < ns) {
		SNewVehicleHierarchyPart *base = (SNewVehicleHierarchyPart *)(pOwner->m_pHierarchy + 1);
		auto parentOf = [base](SNewVehicleHierarchyPart *cur) -> SNewVehicleHierarchyPart * {
			int count = 0;
			while (base < cur) {
				cur--;
				count++;
				if (count < (int)cur->m_nskip) {
					break;
				}
			}
			return cur;
		};
		SNewVehicleHierarchyPart *par = parentOf(currentPart);
		while (par->m_eType == 1) {
			int16 dref = par->m_DamagePartRef;
			if (dref != -1) {
				cDamageSection &pds = pOwner->m_pDSecs->m_DSecs[dref];
				if (pds.pPhys != nullptr && (uint16)pds.state < 4) {
					pparent = pds.pPhys;
					pparLPD = &pOwner->m_pDParts[dref];
					pOwner->StepFlattenHierarchy();
					pparpartM = &pOwner->m_pMParts->m_FlatHierarchy[par->m_MovingPartRef];
					break;
				}
			}
			par = parentOf(par);
		}
	}

	// ---- leaving a jointed state ----
	uint16 oldstate = (uint16)this->state;
	if (oldstate == 2 || oldstate == 3) {
		pOwner->DetachLinkedPhysicalChildren(this, *currentPart, partM, suppressfragments);
		this->MultiUnlink(pOwner);
		if (this->pPhys != nullptr && (uintptr_t)phObjectPreCollisionCallBackData((PHbaseObj *)this->pPhys) == 2) {
			phObjectPreCollisionCallBackDataSet((PHbaseObj *)this->pPhys, 0);
		}
	}

	switch ((uint32)ns) {
	case 0: {
		CVehicle__cMovingPartHolder *mph = pOwner->m_pMParts;
		int16 ref = pOwner->m_pParts[pOwner->m_pDPLUT[dpid]].m_MovingPartRef;
		if (mph != nullptr && ref != -1) {
			sData &d = mph->m_MParts[ref].data;
			for (int c = 0; c < 4; c++) {
				float *t1 = AP_F4(d.m_trans.m_Matrix.col[c]);
				float *t2 = AP_F4(d.m_prtrans.m_Matrix.col[c]);
				for (int k = 0; k < 4; k++) {
					t1[k] = c == k ? 1.0f : 0.0f;
					t2[k] = c == k ? 1.0f : 0.0f;
				}
			}
			d.m_bIdentity = true;
			d.m_bOverride = false;
			d.m_bLastIdentity = true;
			d.m_bMiss1Store = false;
			d.m_bLastOverride = false;
		}
		if (this->pPhys != nullptr) {
			this->MakeUnPhysical();
		}
		this->state = newstate;
		break;
	}
	case 1:
		if (this->pPhys == nullptr) {
			this->MakePhysical(partM, pModels, pparent, *currentPart, *LPD, m4VehicleMatrix, pOwner);
		}
		this->state = newstate;
		break;
	case 2:
	case 3: {
		PHmulti *multi = nullptr;
		bool fail = false;
		if (this->pPhys == nullptr) {
			if (!pOwner->IncPhysicalChildren()) {
				fail = true;
			} else if (!vmgr->GetMultibodyPanelToken(piOwner)) {
				fail = true;
			} else {
				multi = pOwner->GetMulti();
				if (multi == nullptr) {
					vmgr->ReleaseMultibodyPanelToken(piOwner);
				} else {
					this->MakePhysical(partM, pModels, pparent, *currentPart, *LPD, m4VehicleMatrix, pOwner);
					if (this->pPhys == nullptr) {
						vmgr->ReleaseMultibodyPanelToken(piOwner);
						pOwner->DecPhysicalChildren();
					}
				}
			}
		} else if (vmgr->GetMultibodyPanelToken(piOwner)) {
			multi = pOwner->GetMulti();
		}
		if (this->pPhys == nullptr || multi == nullptr || fail) {
			return nullptr;
		}
		SNewVehicleHierarchyMovingPart *mp = &((CVehicleSpecification *)pOwner->GetSpecification().m_pPointer)->GetMovingParts()[currentPart->m_MovingPartRef];
		const float *mpos = AP_F4(mp->m_RotationPos.m_Vector);
		const float *maxis = AP_F4(mp->m_RotationAxis.m_Vector);
		MAv3 rotP, rotA;
		float *rp = AP_F4(rotP.m_Vector);
		float *ra = AP_F4(rotA.m_Vector);
		// vadd.xyz vf0+ copies (-0 -> +0; asm 0x2e586c, 0x2e5880)
		rp[0] = vu0_add(0.0f, mpos[0]); rp[1] = vu0_add(0.0f, mpos[1]); rp[2] = vu0_add(0.0f, mpos[2]); rp[3] = 0.0f;
		ra[0] = vu0_add(0.0f, maxis[0]); ra[1] = vu0_add(0.0f, maxis[1]); ra[2] = vu0_add(0.0f, maxis[2]); ra[3] = 0.0f;
		bool isDoor = currentPart->m_eType == 1 && (uint16)(currentPart->m_eSubType - 0x23) < 2;
		if (isDoor) {
			if (this->damage[1] < this->damage[0]) {
				this->flags = (int16)((uint16)this->flags | 4);
			}
			float sign = this->damage[1] < this->damage[0] ? 1.0f : -1.0f;
			ra[0] = ra[0] * sign; ra[1] = ra[1] * sign; ra[2] = ra[2] * sign;
			float bounds = ((CVehicleSpecification *)pOwner->CVehicle::GetSpecification().m_pPointer)->m_Bounds[0];
			rp[0] = mpos[0] + sign * bounds * 0.4375f;
			rp[1] = mpos[1];
			rp[2] = mpos[2];
			rp[3] = 0.0f;
		}
		MAv3 off = pOwner->GetHingeCrumpleOffset(dpid, rotP);
		const float *of = AP_F4(off.m_Vector);
		for (int k = 0; k < 4; k++) {
			rp[k] = rp[k] + of[k];
		}
		MAm4 DSPT;
		DSPT.invertRotateTranslate(partM);
		MAm4 DSPTR = LPD->m_PhysTrans.operator*(DSPT);
		MAm4 DSPTRrot = DSPTR;
		{
			float *c3 = AP_F4(DSPTRrot.m_Matrix.col[3]);
			c3[0] = 0.0f; c3[1] = 0.0f; c3[2] = 0.0f; c3[3] = 1.0f;
		}
		int njoint = (currentPart->m_eSubType == 0x74 || currentPart->m_eSubType == 0x78) ? 2 : 1;
		float hz[4] = {0.0f, 0.0f, 0.0f, 0.0f};
		nRICarPartCharacteristics__GetPartHingeZero((ePartSubType)currentPart->m_eSubType, hz);
		MAv3 zero;
		memset(&zero, 0, sizeof(zero));
		// parz = (rotA x hingezero) x rotA (vopmula/vopmsub pairs)
		float cx[3] = {ra[1] * hz[2] - hz[1] * ra[2], ra[2] * hz[0] - hz[2] * ra[0], ra[0] * hz[1] - hz[0] * ra[1]};
		MAv3 parz;
		float *pz = AP_F4(parz.m_Vector);
		pz[0] = cx[1] * ra[2] - ra[1] * cx[2];
		pz[1] = cx[2] * ra[0] - ra[2] * cx[0];
		pz[2] = cx[0] * ra[1] - ra[0] * cx[1];
		pz[3] = ra[3];
		if (parz.approxEqual(zero)) {
			this->MakeUnPhysical();
			pOwner->DecPhysicalChildren();
			vmgr->ReleaseMultibodyPanelToken(piOwner);
			return nullptr;
		}
		MAv3 localaxis, localz, localjp, parjp, axis;
		xform(DSPTRrot, ra, AP_F4(localaxis.m_Vector));
		xform(DSPTRrot, pz, AP_F4(localz.m_Vector));
		xform(DSPTR, rp, AP_F4(localjp.m_Vector));
		parjp = rotP;
		axis = rotA;
		if (pparLPD != nullptr) {
			MAm4 Mi;
			Mi.invertRotateTranslate(*pparpartM);
			MAm4 parDSPTR = pparLPD->m_PhysTrans.operator*(Mi);
			MAm4 parRot = parDSPTR;
			float *c3 = AP_F4(parRot.m_Matrix.col[3]);
			c3[0] = 0.0f; c3[1] = 0.0f; c3[2] = 0.0f; c3[3] = 1.0f;
			xform(parDSPTR, rp, AP_F4(parjp.m_Vector));
			xform(parRot, ra, AP_F4(axis.m_Vector));
			float pz0[4] = {pz[0], pz[1], pz[2], pz[3]};
			xform(parRot, pz0, pz);
		}
		if (njoint == 1 && ns == 3) {
			// loose door: hinge rest position a quarter turn open (rotation of -pi/8 * 2 about the axis)
			float *la = AP_F4(localaxis.m_Vector);
			float rs = 1.0f / __builtin_sqrtf(la[0] * la[0] + la[1] * la[1] + la[2] * la[2]);   // vrsqrt
			float n[4] = {la[0] * rs, la[1] * rs, la[2] * rs, la[3] * rs};
			float s = vu0_sin(-0.3926991f);   // vcallms 0x478
			float c = vu0_cos(-0.3926991f);   // vcallms 0x530
			MAq q;
			float *qf = AP_F4(q.m_Quaternion);
			qf[0] = n[0] * s; qf[1] = n[1] * s; qf[2] = n[2] * s; qf[3] = c;
			MAm4 R;
			R.initFromQandV3(q, zero);
			float lz[4];
			memcpy(lz, AP_F4(localz.m_Vector), sizeof(lz));
			xform(R, lz, AP_F4(localz.m_Vector));
		}
		PHobject *link = pLinkTo != nullptr ? pLinkTo : pparent;
		if (phObjectMakeJoint(this->pPhys, &localjp, &localaxis, &localz, link, &parjp, &axis, &parz, njoint) != 2) {
			this->MakeUnPhysical();
			pOwner->DecPhysicalChildren();
			vmgr->ReleaseMultibodyPanelToken(piOwner);
			return nullptr;
		}
		float lowlimit = 0.0f, highlimit = 0.0f, restpos = 0.0f;
		if (currentPart->m_eSubType == 0x27) {
			lowlimit = -6.2831855f;
			highlimit = 6.2831855f;
		} else if (currentPart->m_eSubType == 0x73) {
			highlimit = 1.5707964f;
		} else if (njoint == 1 && ns == 3) {
			lowlimit = -0.7853982f;
			highlimit = 0.7853982f;
			restpos = -0.7853982f;
		}
		phObjectSetLowLimit(this->pPhys, lowlimit);
		phObjectSetHighLimit(this->pPhys, highlimit);
		phObjectSetJointPos(this->pPhys, restpos);
		float spring, damping, airresist, restit;
		if (currentPart->m_eSubType == 4) {
			spring = 24.0f; damping = 1.0f; airresist = 2.0f; restit = 0.6f;
		} else if (currentPart->m_eSubType == 5) {
			spring = 12.0f; damping = 1.0f; airresist = 0.1f; restit = 0.6f;
		} else {
			spring = 0.0f; damping = 9.0f; airresist = 1.5f; restit = 0.2f;
		}
		phObjectSetSpring(this->pPhys, spring);
		phObjectSetDamping(this->pPhys, damping);
		phObjectSetAirResistance(this->pPhys, airresist);
		phObjectSetLimitRestitution(this->pPhys, restit);
		if (currentPart->m_eType == 1 && (uint16)(currentPart->m_eSubType - 0x23) < 2) {
			phObjectDisableMultibodyParentImpulses(this->pPhys);
			phObjectPreCollisionCallBackDataSet((PHbaseObj *)this->pPhys, (void *)(uintptr_t)2);
		}
		if (currentPart->m_eSubType == 4) {
			phObjectDisableMultibodyParentImpulses(this->pPhys);
			phObjectPreCollisionCallBackDataSet((PHbaseObj *)this->pPhys, (void *)(uintptr_t)2);
		}
		// PS2 API: the callback data is a 32-bit address (truncated on a 64-bit build)
		phObjectPostCollisionCallBackDataSet((PHbaseObj *)this->pPhys, &pOwner->m_CBHandle);
		this->autoclosetimer = ns == 3 ? 20.0f : 0.0f;
		this->lastdamage = (this->damage[0] + this->damage[1]) * 0.5f;
		this->state = newstate;
		break;
	}
	case 4: {
		this->DetachDamageVehicle(pOwner);
		if (suppressfragments) {
			this->state = newstate;
			break;
		}
		if (this->pPhys == nullptr) {
			if (((uint16)this->flags & 1) == 0) {
				this->MakePhysical(partM, pModels, pparent, *currentPart, *LPD, m4VehicleMatrix, pOwner);
			}
		} else {
			MAv3 vel, avel, cvel, cavel;
			phObjectGetVelocity(this->pPhys, &vel);
			phObjectGetAngularVelocity(this->pPhys, &avel);
			phObjectGetVelocity(pOwner->m_piHandling.m_pPointer->GetPhysicsObject(), &cvel);
			phObjectGetAngularVelocity(pOwner->m_piHandling.m_pPointer->GetPhysicsObject(), &cavel);
			float *v = AP_F4(vel.m_Vector), *av = AP_F4(avel.m_Vector);
			float *cv = AP_F4(cvel.m_Vector), *cav = AP_F4(cavel.m_Vector);
			const float *cachev = AP_F4(pOwner->m_CacheVel.m_Vector);
			const float *cacheav = AP_F4(pOwner->m_CacheAV.m_Vector);
			for (int k = 0; k < 3; k++) {
				cv[k] = (cv[k] + cachev[k]) * 0.5f;
				cav[k] = (cav[k] + cacheav[k]) * 0.5f;
			}
			float limv = len2(cv) < 9.9999994e-11f ? 0.0f : __builtin_sqrtf(len2(cv)) * 2.0f;
			float lima = len2(cav) < 9.9999994e-11f ? 0.0f : __builtin_sqrtf(len2(cav)) * 2.0f;
			// pull the panel's own velocity toward the car's until it is no more than twice as fast
			if (!(len2(v) < 9.9999994e-11f)) {
				int i = 5;
				for (;;) {
					float l = __builtin_sqrtf(len2(v));
					i--;
					if (!(limv < l) || i == -1) {
						break;
					}
					for (int k = 0; k < 3; k++) {
						v[k] = (v[k] + cv[k]) * 0.5f;
					}
				}
			}
			if (!(len2(av) < 9.9999994e-11f)) {
				int i = 5;
				for (;;) {
					float l = __builtin_sqrtf(len2(av));
					i--;
					if (!(lima < l) || i == -1) {
						break;
					}
					for (int k = 0; k < 3; k++) {
						av[k] = (av[k] + cav[k]) * 0.5f;
					}
				}
			}
			phObjectVelocitySet(this->pPhys, &vel);
			phObjectAngularVelocitySet(this->pPhys, &avel);
		}
		if (this->pPhys != nullptr) {
			uint16 st = currentPart->m_eSubType;
			if (st == 0x25 || st == 0x27 || st == 0xe) {
				float t0, t15, t16, t17;
				memcpy(&t0, &pOwner->m_pParams->m_TweakVals[0].data, 4);
				phObjectMassSet(this->pPhys, t0 * 0.33333334f);
				memcpy(&t15, &pOwner->m_pParams->m_TweakVals[15].data, 4);
				memcpy(&t16, &pOwner->m_pParams->m_TweakVals[16].data, 4);
				memcpy(&t17, &pOwner->m_pParams->m_TweakVals[17].data, 4);
				MAv3 MOI;
				float *moi = AP_F4(MOI.m_Vector);
				moi[0] = t15 * 0.33333334f;
				moi[1] = t16 * 0.33333334f;
				moi[2] = t17;
				moi[3] = 0.0f;
				phObjectMassTensorSet(this->pPhys, &MOI);
			}
			uint16 type = currentPart->m_eType;
			bool isLight = (type == 1 && st > 0x41 && st < 0x46) || (type == 8 && st > 0x47 && st < 0x4e);
			bool morph;
			if (isLight) {
				morph = false;
			} else if (type != 1) {
				morph = (currentPart->m_PartFlags & 1) != 0;
			} else if ((uint16)(st - 0x3d) < 5 || st == 0x2d || st == 0x57 || st == 0x59 || st == 0x58) {
				morph = false;
			} else {
				morph = (currentPart->m_PartFlags & 1) != 0;
			}
			phObjectCollisionGroupSet((PHbaseObj *)this->pPhys, 2);
			phObjectSetLineCheck((PHbaseObj *)this->pPhys, 0xcf);
			SCreateVehiclePanel1 create;
			memset(&create, 0, sizeof(create));
			create.m_physical.m_graphics_to_physics = &LPD->m_PhysTrans;
			create.m_physical.m_physics_object = this->pPhys;
			create.m_physical.m_region_id.xz = 0xffffffffu;
			create.m_physical.m_prop_overrides.m_overrides = 0;
			uint32 vt = (uint32)((CVehicleSpecification *)pOwner->GetSpecification().m_pPointer)->GetVehicleType();
			create.m_physical.m_pre_collision_callbacks = false;
			create.m_rgba_colour = pOwner->m_Tint;
			create.m_physical.m_model_handle.handle_m = (((vt & 0xfff) * 0x7c + 0x2001 + ((vt >> 0xc) & 0xf)) << 0x10) | ((uint32)currentPart->m_ModelHandle & 0x3ff);
			create.m_substance = wind_matts[(uint8)this->window.state];
			create.m_morphable = morph;
			create.m_zone1 = morph ? this->damage[0] : 0.0f;
			create.m_zone2 = morph ? this->damage[1] : 0.0f;
			sCustomCar *chav = pOwner->m_pChav;
			if (chav != nullptr) {
				if (dpid != -1 && (chav->panelversion[dpid] >> 7) != 0) {
					const unsigned char *rgb = chav->panelcolour[dpid].rgb;
					float *col = AP_F4(create.m_rgba_colour.m_Vector);
					col[0] = (float)rgb[0] * 0.003921569f;
					col[1] = (float)rgb[1] * 0.003921569f;
					col[2] = (float)rgb[2] * 0.003921569f;
					col[3] = 1.0f;
				}
				if (((pOwner->m_pChav->KitParts >> 0xf) & 1) != 0) {
					create.m_substance = 3;
				}
			}
			void_FragmentManager *fm = (void_FragmentManager *)_7hamster_g_aSingletons[0x59];
			fm->CreateFragmentImpl(create, fm->m_vehicle_panel, nullptr);
			pReturnPhys = this->pPhys;
			this->pPhys = nullptr;
		}
		this->state = newstate;
		break;
	}
	default:
		this->state = newstate;
		break;
	}

	if (dochilddetach) {
		pOwner->ChildDetach(this, *currentPart, partM, suppressfragments);
	}
	if (pOwner->m_pNetworkWrapper != nullptr) {
		sPanelDamage msg;
		msg.msgid = eMsgPanelDamage;
		msg.dpid = dpid;
		msg.data.damage[0] = this->damage[0];
		msg.data.damage[1] = this->damage[1];
		msg.data.state = (eState)(uint16)this->state;
		msg.data.suppressfragmentcreation = false;
		pOwner->m_pNetworkWrapper->NotifyPanelDamage(msg);
	}
	return pReturnPhys;
}

// 0x2e67a8 cDamageSection::Revert
void cDamageSection::Revert(struct CVehicle *pOwner) {
	MAm4 id;
	AP_F4(id.m_Matrix.col[3])[0] = 0.0f;
	AP_F4(id.m_Matrix.col[3])[1] = 0.0f;
	AP_F4(id.m_Matrix.col[3])[2] = 0.0f;
	AP_F4(id.m_Matrix.col[3])[3] = 1.0f;
	AP_F4(id.m_Matrix.col[0])[0] = 1.0f;
	AP_F4(id.m_Matrix.col[0])[1] = 0.0f;
	AP_F4(id.m_Matrix.col[0])[2] = 0.0f;
	AP_F4(id.m_Matrix.col[0])[3] = 0.0f;
	AP_F4(id.m_Matrix.col[2])[0] = 0.0f;
	AP_F4(id.m_Matrix.col[2])[1] = 0.0f;
	AP_F4(id.m_Matrix.col[2])[2] = 1.0f;
	AP_F4(id.m_Matrix.col[2])[3] = 0.0f;
	AP_F4(id.m_Matrix.col[1])[0] = 0.0f;
	AP_F4(id.m_Matrix.col[1])[1] = 1.0f;
	AP_F4(id.m_Matrix.col[1])[2] = 0.0f;
	AP_F4(id.m_Matrix.col[1])[3] = 0.0f;
	this->DSstatechange(eNormal, pOwner, id, true, nullptr, false);
	if (this->state != eNormal || this->pPhys != nullptr) {
		if (this->state == eLoose) {
			int index = (int)(this - &pOwner->m_pDSecs->m_DSecs[0]);
			pOwner->DetachLinkedPhysicalChildren(this, pOwner->m_pParts[pOwner->m_pDPLUT[index]], id, true);
			this->MultiUnlink(pOwner);
		}
		if (this->pPhys != nullptr) {
			this->MakeUnPhysical();
		}
		this->state = eNormal;
	}
}

// 0x2e68c0 FindDPIDFromSubType
int32 FindDPIDFromSubType(ePartSubType stype, struct SNewVehicleHierarchyHeader *pHierarchy) {
	SNewVehicleHierarchyPart *first = (SNewVehicleHierarchyPart *)(pHierarchy + 1);
	SNewVehicleHierarchyPart *last = first + first->m_nskip;
	SNewVehicleHierarchyPart *current = first;
	while (current < last) {
		if (current->m_eType == 1 && (ePartSubType)current->m_eSubType == stype) {
			return (int)(short)current->m_DamagePartRef;
		}
		uint step = 1;
		if ((current->m_ChildTypes & 1) == 0) {
			step = (uint)current->m_nskip;
		}
		current = current + step;
	}
	return -1;
}

// 0x2e6978 CVehicle::SendVehicleMessage
void CVehicle::SendVehicleMessage(IVehicleMessage &msg) {
	// Hand-written from the asm (0x2e6978; jump table at 0x44c110). Message payloads that have no
	// struct of their own in dpl.h get a local one with the PS2 layout (every field is 4 bytes wide,
	// sAnimatePanel is 16-aligned on both sides).
	struct sFlagMsg : public sVehicleMessage { struct sFlagOnOff data; };
	struct sValueMsg : public sVehicleMessage { uint32 value; };
	struct sFloatMsg : public sVehicleMessage { float value; };
	struct sBoolMsg : public sVehicleMessage { bool ret; };
	struct sAnimatePanelMsg : public sVehicleMessage { struct sAnimatePanel data; };
	struct sDigestMsg : public sVehicleMessage { struct sDamageDigest data; };

	// Inlined door bookkeeping shared by eMsgOpenCarDoor and eMsgAnimatePanel: drop every door of the
	// same part still animating past the new start time (swap-remove with the last), then append.
	auto addDoor = [this](struct sOpenTheDoor *pParams) -> struct CVehicle__sAnimatingPanel * {
		CVehicle__sAnimatingPanelManager *mgr = this->m_pDoorOpener;
		CAutoPtr_const_IVehicleSpecificationInternal_int_ spec = this->m_piSpecification;
		for (int i = mgr->ndoors - 1; i >= 0; i--) {
			CVehicle__sAnimatingPanel *d = &mgr->doors[i];
			if (d->params.partID == pParams->partID &&
			    pParams->delay + 1e-05f < d->params.delay + d->params.time) {
				*d = mgr->doors[mgr->ndoors - 1];
				mgr->ndoors = mgr->ndoors - 1;
			}
		}
		if (mgr->ndoors >= 8) {
			return nullptr;
		}
		CVehicle__sAnimatingPanel *pDoor = &mgr->doors[mgr->ndoors];
		pDoor->Init(pParams, spec);
		mgr->ndoors = mgr->ndoors + 1;
		return pDoor;
	};

	switch (msg.msgid) {
	case eMsgDisappearPanel: {
		sDisappearPanelInstruction &m = (sDisappearPanelInstruction &)msg;
		if (!(m.data.panelid < 0x15)) {
			return;
		}
		if (this->m_pDSecs == nullptr) {
			return;
		}
		cDamageSection &ds = this->m_pDSecs->m_DSecs[m.data.panelid];
		if (m.data.onoff == 0) {
			ds.flags = (int16)((uint16)ds.flags | 1);
		} else {
			ds.flags = (int16)((uint16)ds.flags & 0xfffe);
		}
		return;
	}
	case eMsgPanelNoDraw:
	case eMsgPanelNoLoose:
	case eMsgPanelNoDetach: {
		sFlagMsg &m = (sFlagMsg &)msg;
		uint16 bit = msg.msgid == eMsgPanelNoDraw ? 1 : msg.msgid == eMsgPanelNoLoose ? 8 : 0x10;
		int32 dpid = FindDPIDFromSubType(m.data.panelid, this->m_pHierarchy);
		if (dpid == -1) {
			return;
		}
		if (!(dpid < 0x15)) {
			return;
		}
		if (!this->GetDamageSectionHolderIfNecessary()) {
			return;
		}
		cDamageSection &ds = this->m_pDSecs->m_DSecs[dpid];
		if (m.data.onoff) {
			ds.flags = (int16)((uint16)ds.flags | bit);
		} else {
			ds.flags = (int16)((uint16)ds.flags & (uint16)~bit);
		}
		return;
	}
	case eMsgOpenCarDoor: {
		sOpenTheDoor *pParams = &((sOpenCarDoorInstruction &)msg).data;
		if (!this->GetAnimatingPanelManagerIfNecessary()) {
			return;
		}
		CVehicle__sAnimatingPanelManager *mgr = this->m_pDoorOpener;
		float delay = pParams->delay;
		int32 idx = -1;
		int32 n = mgr->ndoors;
		for (int32 i = 0; i < n; i++) {
			if (mgr->doors[i].params.partID == pParams->partID && mgr->doors[i].params.delay == 0.0f) {
				idx = i;
				break;
			}
		}
		CVehicle__sAnimatingPanel *pDoor;
		if (idx == -1) {
			if (delay < 0.0f) {
				pParams->delay = 0.0f;
			}
			pDoor = addDoor(pParams);
		} else if (0.0f <= delay) {
			pDoor = addDoor(pParams);
		} else {
			// negative delay on a door that is already opening: cancel the delayed ones of that part
			ePartSubType part = pParams->partID;
			for (int32 i = mgr->ndoors - 1; i >= 0; i--) {
				CVehicle__sAnimatingPanel *d = &mgr->doors[i];
				if (d->params.partID == part && !(d->params.delay == 0.0f)) {
					d->params.delay = 0.0f;
					d->params.time = 0.0f;
					d->params.partID = (ePartSubType)0;
					*d = mgr->doors[mgr->ndoors - 1];
					mgr->ndoors = mgr->ndoors - 1;
				}
			}
			int32 found = -1;
			for (int32 i = mgr->ndoors - 1; i >= 0 && found == -1; i--) {
				if (mgr->doors[i].params.partID == part && 0.0f < mgr->doors[i].params.time) {
					found = i;
				}
			}
			pParams->delay = 0.0f;
			if (found != -1) {
				this->m_pDoorOpener->doors[found].Init(pParams, this->m_piSpecification);
				this->GetMovingPartHolderIfNecessary();
				return;
			}
			pDoor = addDoor(pParams);
		}
		if (pDoor == nullptr) {
			return;
		}
		this->GetMovingPartHolderIfNecessary();
		return;
	}
	case eMsgDriverEnterVehicle:
		this->m_piHandling.m_pPointer->MsgDriverInVehicle(true);
		return;
	case eMsgDriverExitVehicle:
		this->m_piHandling.m_pPointer->MsgDriverInVehicle(false);
		return;
	case eMsgAnimatePanel: {
		sAnimatePanel *pParams = &((sAnimatePanelMsg &)msg).data;
		if (!this->GetAnimatingPanelManagerIfNecessary()) {
			return;
		}
		sOpenCarDoorInstruction dummy;
		dummy.msgid = eMsgOpenCarDoor;
		dummy.data.partID = pParams->partID;
		dummy.data.delay = pParams->delay;
		dummy.data.time = pParams->time;
		dummy.data.startangle = 0.0f;
		dummy.data.endangle = 1.0f;
		dummy.data.fBlendFromPhysics = 0;
		dummy.data.fBlendToPhysics = 0;
		dummy.data.fForcePhysical = 0;
		dummy.data.fForceNonPhysical = 0;
		dummy.data.isslidingdoor = 1;
		dummy.data.pad = 0;   // PS2: left as stack garbage
		CVehicle__sAnimatingPanel *pDoor = addDoor(&dummy.data);
		if (pDoor == nullptr) {
			return;
		}
		pDoor->from = pParams->start;
		pDoor->to = pParams->end;
		this->GetMovingPartHolderIfNecessary();
		return;
	}
	case eMsgBigRedArrowOn:
		this->m_bYoureOnCandidCamera = true;
		return;
	case eMsgBigRedArrowOff:
		this->m_bYoureOnCandidCamera = false;
		return;
	case eMsgPanelDamage: {
		sPanelDamage &m = (sPanelDamage &)msg;
		if (m.dpid < 0) {
			return;
		}
		if (!(m.dpid < this->m_NumDS)) {
			return;
		}
		if (this->m_pDSecs == nullptr) {
			bool nothing = false;
			if (m.data.damage[0] == 0.0f && m.data.damage[1] == 0.0f) {
				nothing = m.data.state == 0;
			}
			if (nothing) {
				return;
			}
			if (!this->GetDamageSectionHolderIfNecessary()) {
				return;
			}
		}
		int32 dpid = m.dpid;
		cDamageSection *ds = &this->m_pDSecs->m_DSecs[dpid];
		if ((uint32)m.data.state != (uint32)(uint16)ds->state) {
			this->ForceDPStateChange(dpid, m.data.state, nullptr, m.data.suppressfragmentcreation);
		}
		if (m.data.damage[0] == ds->damage[0] && m.data.damage[1] == ds->damage[1]) {
			return;
		}
		if (((CVehicleSpecification *)this->m_piSpecification.m_pPointer)->VehicleDoesNotMorphUntilBlownUp()) {
			return;
		}
		ds->damage[0] = m.data.damage[0];
		ds->damage[1] = m.data.damage[1];
		this->UpdateCrumpleZones(true);
		MAm4 m4 = this->GetMatrix();
		this->DoDecalMorphing(m4);
		return;
	}
	case eMsgVehicleDamage:
		this->m_IDBar = ((sFloatMsg &)msg).value;
		return;
	case eMsgCanYouBeTowed:
		((sSimpleYesNoQuestion_eMsgCanYouBeTowed_false_ &)msg).ret = this->m_piSpecification.m_pPointer->m_HookPoint.ispresent;
		return;
	case eMsgIsNitroOn:
		((sBoolMsg &)msg).ret = this->m_bNitro;
		return;
	case eMsgSmashWindow: {
		sSmashWindowMessage &m = (sSmashWindowMessage &)msg;
		int32 idx = ((CVehicleSpecification *)this->m_piSpecification.m_pPointer)->GetDamagingPartIndex(PT_PANEL, m.data.panel);
		if (idx == -1) {
			return;
		}
		if (!this->GetDamageSectionHolderIfNecessary()) {
			return;
		}
		eState__700_30901 target = eState__700_30901__eNormal;
		if ((int)m.data.state == 1) {
			target = eFrosty;
		} else if ((int)m.data.state == 2) {
			target = eSmashed;
		}
		this->m_pDSecs->m_DSecs[idx].SetWindowState(target, this, true);
		return;
	}
	case eMsgBulletProofGlassOn:
		this->m_bIsBulletProof = true;
		return;
	case eMsgBulletProofGlassOff:
		this->m_bIsBulletProof = false;
		return;
	case eMsgQueryNitroState: {
		sQueryNitroState &m = (sQueryNitroState &)msg;
		m.data.bnitro = this->m_bNitro;
		float t = this->m_Temp;
		t = t < 1.0f ? t : 1.0f;   // min.s
		t = t > 0.0f ? t : 0.0f;   // max.s
		m.data.ftemp = t;
		return;
	}
	case eMsgRefreshTintFromCustomData: {
		sCustomCar *chav = this->m_pChav;
		if (chav == nullptr) {
			return;
		}
		float *tint = AP_F4(this->m_Tint.m_Vector);
		tint[0] = (float)chav->basetint.rgb[0] * 0.003921569f;
		tint[1] = (float)chav->basetint.rgb[1] * 0.003921569f;
		tint[2] = (float)chav->basetint.rgb[2] * 0.003921569f;
		tint[3] = 1.0f;
		return;
	}
	case eMsgDisallowMulti:
		this->m_bMultiAllowed = 0;
		return;
	case eMsgAllowMulti:
		this->m_bMultiAllowed = 1;
		return;
	case eMsgSetPanelsOption: {
		uint n = this->m_piSpecification.m_pPointer->m_NumPanelOptions;
		uint32 v = ((sValueMsg &)msg).value;
		if (n < 2) {
			this->m_variant = (int8)(v & 1);
		} else {
			this->m_variant = (int8)(v % n);
		}
		return;
	}
	case eMsgGetPanelsOption:
		((sValueMsg &)msg).value = (uint32)(int32)this->m_variant;
		return;
	case eMsgReturnJoinedVehicleWithoutCrashingCamera:
		((sReturnJoinedVehicle &)msg).ret.m_pPointer = this->m_piPartner.m_pPointer;
		return;
	case eMsgSetVehicleDoesntBlowUpWhenShotUp:
		this->m_bDoesntBlowUpWhenShotUp = true;
		return;
	case eMsgSetVehicleDoesBlowUpWhenShotUp:
		this->m_bDoesntBlowUpWhenShotUp = false;
		return;
	case eMsgGetDamageStateDigest:
		FillDamageDigest(this, ((sDigestMsg &)msg).data);
		return;
	case eMsgApplyDamageStateDigest:
		ApplyDamageDigest(this, ((sDigestMsg &)msg).data);
		return;
	case eMsgRollingStartEngine:
		this->m_piHandling.m_pPointer->MsgEngineOnAlready();
		return;
	case eMsgResetPanelRelativeTransforms:
		this->ReleaseAnimatingPanelManager();
		this->ReleaseMovingPartHolder();
		return;
	case eMsgReacquireMovingPartHolder:
		this->GetMovingPartHolderIfNecessary();
		return;
	case eMsgResetDisconnectTimer:
		this->m_DisconnectTimer = 0.0f;
		return;
	case eMsgResetWheels: {
		this->m_piHandling.m_pPointer->ResetWheels();
		memset(&this->m_wheelDrawData, 0, sizeof(this->m_wheelDrawData));
		memset(&this->m_previousWheelDrawData, 0, sizeof(this->m_previousWheelDrawData));
		float rsc = ((CVehicleSpecification *)this->m_piSpecification.m_pPointer)->GetRestSuspensionCompression(true);
		for (int i = 0; i < 8; i++) {
			this->m_previousWheelDrawData.fSuspensionCompression[i] = rsc;
			this->m_wheelDrawData.fSuspensionCompression[i] = rsc;
		}
		return;
	}
	case eMsgDrawVirtualShadowOn:
		this->m_bDrawVirtualShadow = true;
		return;
	case eMsgDrawVirtualShadowOff:
		this->m_bDrawVirtualShadow = false;
		return;
	default:
		return;
	}
}

// 0x2e7618 CVehicle::GetCreationDataSize
size_t CVehicle::GetCreationDataSize() {
	// locals in the PS2 build (incl. inlined callees):
	// struct sCVehicleCreationData base;
	// struct sCVehicleCreationDamage damage;
	// struct sCVehicleCreationBullets bullets;
	// int i;
  unsigned char *puVar1;
  size_t sVar2;
  int iVar3;
  size_t sVar4;
  sCVehicleCreationData base;
  sCVehicleCreationDamage damage;
  sCVehicleCreationBullets bullets;
  
  damage.size = 0x28;
  bullets.version = 2;
  base.RGBtint[0] = 1.0f;
  iVar3 = 0x13;
  damage.version = 3;
  puVar1 = bullets.holes + 0x13;
  bullets.size = 0x18;
  base.version = 7;
  base.size = 0x1c;
  base.isblownup = 0;
  base.useRGBtint = 0;
  base.tint = 0;
  base.hasbullets = 0;
  base.hasdamage = 0;
  base.pad16 = 0;
  base.isoft = 1.0f;
  base.dbar = 0.0f;
  base.bdbar = 0.0f;
  base.RGBtint[2] = 1.0f;
  base.RGBtint[1] = 1.0f;
  damage.pad16 = 0;
  damage.damage[1][1] = 0.0f;
  damage.damage[1][0] = 0.0f;
  damage.damage[0][1] = 0.0f;
  damage.damage[0][0] = 0.0f;
  damage.shotwheel = 0;
  damage.detachwheel = 0;
  damage.detach = 0;
  damage.cdamage = 0.0f;
  damage.window[1] = 0;
  damage.window[0] = 0;
  bullets.pad16 = 0;
  do {
    *puVar1 = '\0';
    iVar3 = iVar3 + -1;
    puVar1 = puVar1 + -1;
  } while (-1 < iVar3);
  ((sCVehicleCreationData *)(&base))->sCVehicleCreationData::Fill(this, damage, bullets);
  sVar4 = 0x1c;
  if (base.hasdamage != 0) {
    sVar4 = 0x44;
  }
  sVar2 = sVar4 + 0x18;
  if (base.hasbullets == 0) {
    sVar2 = sVar4;
  }
  return sVar2;
}

// 0x2e7758 CVehicle::~CVehicle
CVehicle::~CVehicle() {
	if (this->m_bInitialised != false) {
		if (this->m_piPartner.m_pPointer != nullptr) {
			this->m_piPartner.m_pPointer->TruckUnHook();
		}
		if (this->m_pDamageBuffer != nullptr) {
			this->SaveCreationData(this->m_pDamageBuffer, 0x80, 1);
		}
		if (this->m_EngineDamage.pEngineSmoke != nullptr) {
			this->m_EngineDamage.pEngineSmoke->m_pSmoke->m_bEmitterIsEmitting = false;
			this->m_EngineDamage.pEngineSmoke->m_pFire->m_bEmitterIsEmitting = false;
			((CISFXServer *)(_7hamster_g_aSingletons[0x6c]))->CISFXServer::ReleaseEngineSmokeFX(this->m_EngineDamage.pEngineSmoke);
		}
		this->ReleaseDamageSectionHolder();
		if (this->m_pBulletHoleMgr != nullptr) {
			this->m_pBulletHoleMgr->sBulletHolder::FreeModels();
			sBulletHolder *pbh = this->m_pBulletHoleMgr;
			this->m_pBulletHoleMgr = nullptr;
			((CIVehicleManager *)this->m_piManager.m_pPointer)->CIVehicleManager::ReleaseBulletHolder(pbh);
		}
		if (this->m_pMParts != nullptr) {
			for (int i = 19; i >= 0; i--) {
				this->m_pMParts->m_MParts[i].~sMovingPart();
			}
			((CIVehicleManager *)this->m_piManager.m_pPointer)->CIVehicleManager::ReleaseMovingPartHolder(reinterpret_cast<void *&>(this->m_pMParts));
			this->m_pMParts = nullptr;
		}
		if (this->m_pDoorOpener != nullptr) {
			((CIVehicleManager *)this->m_piManager.m_pPointer)->CIVehicleManager::ReleaseAnimatingPanelManager(reinterpret_cast<void *&>(this->m_pDoorOpener));
			this->m_pDoorOpener = nullptr;
		}
		this->ReleaseCollisionShape();
	}
	this->m_EngineDamage.CVehicle__sEngineDamage::Shutdown();
}

// 0x2e7968 CVehicle::InitialiseDamageSections
void CVehicle::InitialiseDamageSections(struct sCVehicleCreationData &unused0, struct sCVehicleCreationDamage &nVDmg) {
	if (!this->GetDamageSectionHolderIfNecessary()) {
		return;
	}
	float cdamagePerPart = nVDmg.cdamage / (float)(ushort)this->m_pHierarchy->m_uiNumDamagingParts;
	float fcdd[2][2];
	memset(fcdd, 0, 0x10);
	float sumSide0 = nVDmg.damage[0][0] + nVDmg.damage[1][0];
	float sumSide1 = nVDmg.damage[0][1] + nVDmg.damage[1][1];
	if (sumSide0 != 0.0f) {
		float scale = 2.0f / sumSide0;
		fcdd[1][0] = nVDmg.damage[1][0] * scale;
		fcdd[0][0] = nVDmg.damage[0][0] * scale;
	}
	if (sumSide1 != 0.0f) {
		float scale = 2.0f / sumSide1;
		fcdd[0][1] = nVDmg.damage[0][1] * scale;
		fcdd[1][1] = nVDmg.damage[1][1] * scale;
	}
	for (int i = 0; i < (int)(uint)(ushort)this->m_pHierarchy->m_uiNumDamagingParts; i++) {
		cDamageSection &dsec = this->m_pDSecs->m_DSecs[i];
		if (i < 0x20) {
			if ((nVDmg.detach >> (i & 0x1f) & 1) != 0) {
				dsec.state = eDetached;
				continue;
			}
			if ((nVDmg.window[0] >> (i & 0x1f) & 1) != 0) {
				dsec.SetWindowState(eFrosty, this, false);
			}
			if ((nVDmg.window[1] >> (i & 0x1f) & 1) != 0) {
				dsec.SetWindowState(eSmashed, this, true);
			}
		}
		MAm4 DPTI;
		DPTI.invertRotateTranslate(this->m_pDParts[i].m_PhysTrans);
		float t = 0.5f - AP_F4(DPTI.m_Matrix.col[3])[2] / this->m_piSpecification.m_pPointer->m_Bounds[2];
		if (!(t < 1.0f)) {
			t = 1.0f;
		}
		if (!(0.0f < t)) {
			t = 0.0f;
		}
		float inv = 1.0f - t;
		dsec.damage[0] = nVDmg.damage[0][0] * t + nVDmg.damage[1][0] * inv;
		dsec.damage[1] = nVDmg.damage[0][1] * t + nVDmg.damage[1][1] * inv;
		float lateral = 0.5f - AP_F4(DPTI.m_Matrix.col[3])[0] / this->m_piSpecification.m_pPointer->m_Bounds[0];
		dsec.Cdamage = cdamagePerPart * ((fcdd[0][0] * t + fcdd[1][0] * inv) * lateral +
		                                 (fcdd[0][1] * t + fcdd[1][1] * inv) * (1.0f - lateral));
	}
}

// 0x2e7c60 CVehicle::RestoreState
void CVehicle::RestoreState(void *pData) {
	/* pData is a serialised blob (byte-exact PS2 format), not a native struct */
	const uint8_t *blob = (const uint8_t *)pData;
	uint16_t sectionOffset;
	memcpy(&sectionOffset, blob + 6, 2);
	if (sectionOffset == 0xffff) {
		return;
	}
	const uint8_t *dataSrc = blob + sectionOffset;
	uint32_t flags;
	memcpy(&flags, dataSrc, 4);
	const uint8_t *damageSrc = dataSrc + dataSrc[1];
	const uint8_t *bulletSrc = damageSrc;
	if ((flags & 0x10000) != 0) {
		bulletSrc = damageSrc + damageSrc[1];
	}
	sCVehicleCreationData nVData;
	sCVehicleCreationDamage nVDData;
	sCVehicleCreationBullets nVBData;
	nVData.version = 7;
	nVData.size = 0x1c;
	nVData.isblownup = 0;
	nVData.useRGBtint = 0;
	nVData.tint = 0;
	nVData.hasbullets = 0;
	nVData.hasdamage = 0;
	nVDData.version = 3;
	nVDData.size = 0x28;
	nVBData.version = 2;
	nVData.RGBtint[0] = 1.0f;
	nVBData.size = 0x18;
	nVData.pad16 = 0;
	nVData.isoft = 1.0f;
	nVData.dbar = 0.0f;
	nVData.bdbar = 0.0f;
	nVData.RGBtint[2] = 1.0f;
	nVData.RGBtint[1] = 1.0f;
	nVDData.pad16 = 0;
	nVDData.damage[1][1] = 0.0f;
	nVDData.damage[1][0] = 0.0f;
	nVDData.damage[0][1] = 0.0f;
	nVDData.damage[0][0] = 0.0f;
	nVDData.shotwheel = 0;
	nVDData.detachwheel = 0;
	nVDData.detach = 0;
	nVDData.cdamage = 0.0f;
	nVDData.window[1] = 0;
	nVDData.window[0] = 0;
	nVBData.pad16 = 0;
	for (int i = 19; i >= 0; i--) {
		nVBData.holes[i] = 0;
	}
	uint8_t copySize = dataSrc[1] < 0x1d ? dataSrc[1] : 0x1c;
	memcpy(&nVData, dataSrc, copySize);
	if ((flags & 0x10000) != 0) {
		copySize = damageSrc[1] < 0x29 ? damageSrc[1] : 0x28;
		memcpy(&nVDData, damageSrc, copySize);
	}
	if ((flags >> 0x11 & 1) != 0) {
		copySize = bulletSrc[1] < 0x19 ? bulletSrc[1] : 0x18;
		memcpy(&nVBData, bulletSrc, copySize);
	}
	if (nVData.version < 5) {
		nVData.dbar = nVData.dbar * (1.0f / (float)this->m_NumDS);
	}
	this->SetTint((uint)nVData.tint);
	this->SetIValue(eDamageMultiplier, nVData.isoft);
	this->InitialiseDamageSections(nVData, nVDData);
	MAm4 dummy;
	AP_SET4(dummy.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(dummy.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
	AP_SET4(dummy.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
	AP_SET4(dummy.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
	cBulletDataReader reader;
	reader.m_pHeader = nullptr;
	reader.m_pBullets = nullptr;
	uint detachWheelMask = (uint)(ushort)nVDData.detachwheel;
	if ((flags >> 0x11 & 1) != 0 && this->m_pBullets != nullptr) {
		sBulletHolder *holder = this->m_pBulletHoleMgr;
		if (holder == nullptr) {
			this->GetBulletHolder();
			holder = this->m_pBulletHoleMgr;
		}
		if (holder != nullptr) {
			reader.m_pHeader = this->m_pBullets;
			reader.m_pBullets = nullptr;
			reader.FindBullets();
			if (this->m_NumDS != 0) {
				uint panel = 0;
				do {
					uint bulletCursor = 0;
					uint nextPanel = panel + 1;
					if (panel < reader.m_pHeader[1] && nVBData.holes[panel] != 0) {
						uint holeNumber = 1;
						bool more;
						do {
							while (true) {
								uint bulletsInPanel;
								if (nextPanel < reader.m_pHeader[1]) {
									bulletsInPanel = reader.m_pHeader[panel + 3] - reader.m_pHeader[panel + 2];
								} else {
									bulletsInPanel = *reader.m_pHeader - reader.m_pHeader[panel + 2];
								}
								if (bulletCursor < bulletsInPanel) {
									break;
								}
								bulletCursor = bulletCursor - bulletsInPanel;
							}
							if (reader.m_pBullets[reader.m_pHeader[panel + 2] + bulletCursor].m_bIsOnGlass == 0) {
								if (this->GetDamageSectionHolderIfNecessary()) {
									gpBulletedVehicle = this;
									this->m_pBulletHoleMgr->sBulletHolder::AddBulletHole(reader.m_pHeader[panel + 2] + bulletCursor, panel, &this->m_pDSecs->m_DSecs[panel], reader, this->m_RenderingPri, nullptr, dummy, this);
									gpBulletedVehicle = nullptr;
									bulletCursor = bulletCursor + 1;
								}
							} else {
								bulletCursor = bulletCursor + 1;
							}
							more = holeNumber < nVBData.holes[panel];
							holeNumber = holeNumber + 1;
						} while (more);
					}
					panel = nextPanel;
				} while (panel < (uint)this->m_NumDS);
			}
		}
	}
	for (uint wheel = 0; wheel < 8; wheel++) {
		if (((int)detachWheelMask >> (wheel & 0x1f) & 1U) != 0) {
			this->m_damagewheels.damagewheel[wheel].bOff = true;
			this->m_damagewheels.bTouched = true;
		}
		if (((int)(uint)(ushort)nVDData.shotwheel >> (wheel & 0x1f) & 1U) != 0) {
			this->m_damagewheels.damagewheel[wheel].bShot = true;
			this->m_damagewheels.bTouched = true;
		}
	}
	this->UpdateCrumpleZones(true);
	float idBar = nVData.dbar < 1.0f ? nVData.dbar : 1.0f;
	float bdBar = nVData.bdbar < 1.0f ? nVData.bdbar : 1.0f;
	this->m_IDBar = 0.0f < idBar ? idBar : 0.0f;
	this->m_BDBar = 0.0f < bdBar ? bdBar : 0.0f;
	bool blownUp = (bool)((flags >> 0x17) & 1);
	this->m_bKaboomed = blownUp;
	this->m_bExploded = blownUp;
}

// 0x2e81c0 CVehicle::ResetDamage
void CVehicle::ResetDamage() {
	this->m_IDBar = 0.0f;
	this->m_BDBar = 0.0f;
	if (this->m_pMulti != nullptr && !this->DissolveMulti(true)) {
		return;
	}
	if (this->m_pDSecs != nullptr) {
		this->m_pDSecs->CVehicle__cDamageSectionHolder::ResetDamage(this, CAutoPtr_const_IVehicleSpecification_int_{(IVehicleSpecification *)this->m_piSpecification.m_pPointer});
	}
	this->ReleaseDamageSectionHolder();
	this->ReleaseBulletHolder();
	for (int wheel = 0; wheel < 8; wheel++) {
		this->m_damagewheels.damagewheel[wheel].bOff = false;
		this->m_damagewheels.damagewheel[wheel].bShot = false;
		this->m_damagewheels.damagewheel[wheel].cdamage = 0.0f;
		this->m_damagewheels.damagewheel[wheel].nocollide = 0.0f;
	}
	this->m_damagewheels.bTouched = false;
	if (this->m_pMParts != nullptr) {
		for (int i = 0; i < 20; i++) {
			sMovingPart &part = this->m_pMParts->m_MParts[i];
			AP_SET4(part.data.m_trans.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
			AP_SET4(part.data.m_trans.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
			AP_SET4(part.data.m_trans.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
			AP_SET4(part.data.m_trans.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
			AP_SET4(part.data.m_prtrans.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
			AP_SET4(part.data.m_prtrans.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
			AP_SET4(part.data.m_prtrans.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
			AP_SET4(part.data.m_prtrans.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
			part.data.m_bLastIdentity = true;
			part.data.m_bIdentity = true;
			part.data.m_bMiss1Store = false;
			part.data.m_bLastOverride = false;
			part.data.m_bOverride = false;
		}
		this->ReleaseMovingPartHolder();
	}
	for (uint i = 0; i < 20; i++) {
		this->m_Lamps[i].bBroke = false;
	}
	if (this->m_EngineDamage.pEngineSmoke != nullptr) {
		this->m_EngineDamage.pEngineSmoke->m_pSmoke->m_bEmitterIsEmitting = false;
		this->m_EngineDamage.pEngineSmoke->m_pFire->m_bEmitterIsEmitting = false;
		((CISFXServer *)(_7hamster_g_aSingletons[0x6c]))->CISFXServer::ReleaseEngineSmokeFX(this->m_EngineDamage.pEngineSmoke);
	}
	this->m_EngineDamage.engineFireSound = 0.0f;
	this->m_EngineDamage.pEngineSmoke = nullptr;
	this->m_EngineDamage.fuse = 0.0f;
	this->m_EngineDamage.nocollidetime = 0.0f;
	this->m_bExploded = false;
	this->m_bKaboomed = false;
	this->m_bChassisBroken = false;
	this->m_bDead = false;
	this->SetTint((uint32)this->m_TintIdx);
	this->UpdateCrumpleZones(true);
}

// 0x2e83c8 CVehicle::SendManipulationPacketInternal
void CVehicle::SendManipulationPacketInternal(struct SVehicleManipulationPacket &rPacket) {
	if (this->m_bExploded != false) {
		return;
	}
	SVehicleManipulationPacket pkt;
	pkt.fThrust = rPacket.fThrust;
	pkt.fSteerValue = rPacket.fSteerValue;
	pkt.fBurnout = rPacket.fBurnout;
	pkt.fHornVolume = rPacket.fHornVolume;
	pkt.fLeanFB = rPacket.fLeanFB;
	pkt.bHandbrake = rPacket.bHandbrake;
	pkt.bNitro = rPacket.bNitro;
	pkt.bAction1 = rPacket.bAction1;
	pkt.bBrakeIsPressed = rPacket.bBrakeIsPressed;
	if (this->m_bForcedControl != false) {
		pkt.fThrust = this->m_ForcedInputs.fThrust;
		pkt.fSteerValue = this->m_ForcedInputs.fSteerValue;
		pkt.fBurnout = this->m_ForcedInputs.fBurnout;
		pkt.fHornVolume = this->m_ForcedInputs.fHornVolume;
		pkt.fLeanFB = this->m_ForcedInputs.fLeanFB;
		pkt.bHandbrake = this->m_ForcedInputs.bHandbrake;
		pkt.bNitro = this->m_ForcedInputs.bNitro;
		pkt.bAction1 = this->m_ForcedInputs.bAction1;
		pkt.bBrakeIsPressed = this->m_ForcedInputs.bBrakeIsPressed;
	}
	if (this->Hooked()) {
		if (pkt.fThrust < 0.0f) {
			pkt.fThrust = 0.0f;
		}
		pkt.bHandbrake = false;
	}
	this->m_HornVolume = pkt.fHornVolume;
	if (0.0f < this->m_AcceleratorDisabler && 0.0f < this->m_AcceleratorDisablerTime) {
		float scale = 1.0f - this->m_AcceleratorDisabler / this->m_AcceleratorDisablerTime;
		float scaledBurnout = pkt.fBurnout * scale;
		float scaledThrust = pkt.fThrust * scale;
		pkt.fBurnout = scaledBurnout < pkt.fBurnout ? scaledBurnout : pkt.fBurnout;
		pkt.fThrust = scaledThrust < pkt.fThrust ? scaledThrust : pkt.fThrust;
	}
	bool invincible = false;
	if (this->m_PhysicsPri == eVehicleControlHighestPlayer) {
		invincible = ((CProfileSettings *)(_7hamster_g_aSingletons[0xa1]))->CProfileSettings::IsCheatActive(eCheat_Invincibility);
	}
	if (!invincible) {
		bool indestructible = false;
		if (this->m_PhysicsPri == eVehicleControlHighestPlayer) {
			indestructible = ((CProfileSettings *)(_7hamster_g_aSingletons[0xa1]))->CProfileSettings::IsCheatActive(eCheat_IndestructableCars);
		}
		if (!indestructible) {
			bool zeroInputs = true;
			if (this->m_bDead == false) {
				this->QueryVehicleDamageInternal();
				if (this->m_bDead == false) {
					zeroInputs = false;
					CAutoPtr_ICharacter_int_ driver = this->GetDriver();
					if (driver.m_pPointer != nullptr) {
						driver = this->GetDriver();
						if (driver.m_pPointer != nullptr) {
							driver = this->GetDriver();
							if (driver.m_pPointer->IsDead()) {
								zeroInputs = this->m_bForcedControl == false;
							}
						}
					}
				}
			}
			if (zeroInputs) {
				this->m_HornVolume = 0.0f;
				pkt.fThrust = 0.0f;
				pkt.fSteerValue = 0.0f;
				pkt.fBurnout = 0.0f;
				pkt.fHornVolume = 0.0f;
				pkt.fLeanFB = 0.0f;
				pkt.bHandbrake = false;
				pkt.bNitro = false;
				pkt.bAction1 = false;
				pkt.bBrakeIsPressed = false;
			}
		}
	}
	if (((CVehicleSpecification *)(this->m_piSpecification.m_pPointer))->CVehicleSpecification::VehicleHasSirenLights()) {
		if (0.0f < pkt.fHornVolume && this->m_SirenState.debounce <= 0.0f) {
			this->m_SirenState.state = this->m_SirenState.state != true;
			this->ActivateLamp(PST_LSIRENLIGHT1, this->m_SirenState.state, false);
			this->ActivateLamp(PST_LSIRENLIGHT2, this->m_SirenState.state, false);
			this->ActivateLamp(PST_RSIRENLIGHT1, this->m_SirenState.state, false);
			this->ActivateLamp(PST_RSIRENLIGHT2, this->m_SirenState.state, false);
			this->m_SirenState.debounce = 1.0f;
		}
	}
	bool nitroOn = false;
	sCustomCar *customCar = this->m_pChav;
	if (customCar == nullptr) {
		pkt.bNitro = false;
	} else if ((customCar->KitParts >> 0xc & 1) == 0) {
		pkt.bNitro = false;
	} else if (0.0f < customCar->nitro) {
		nitroOn = pkt.bNitro;
	} else {
		pkt.bNitro = false;
	}
	this->m_bNitro = nitroOn;
	this->m_piHandling.m_pPointer->SendManipulationPacket(pkt);
}

// 0x2e8798 CVehicle::Step
void CVehicle::Step(unsigned int unused0) {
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
}

// 0x2e8f48 CVehicle::StepEngineDamage
void CVehicle::StepEngineDamage(float frac) {
  CVehicleSpecification *this_00;
  bool bVar1;
  float fVar2;
  
  fVar2 = (this->m_EngineDamage).nocollidetime;
  if ((0.0f < fVar2) && (fVar2 = fVar2 - frac, (this->m_EngineDamage).nocollidetime = fVar2, fVar2 <= 0.0f)) {
    (this->m_EngineDamage).nocollidetime = 0.0f;
  }
  if (0.0f < (this->m_EngineDamage).fuse) {
    bVar1 = false;
    if (this->m_PhysicsPri == eVehicleControlHighestPlayer) {
      bVar1 = ((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->IsCheatActive(eCheat_Invincibility);
    }
    if (bVar1 == false) {
      bVar1 = false;
      if (this->m_PhysicsPri == eVehicleControlHighestPlayer) {
        bVar1 = ((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->IsCheatActive(eCheat_IndestructableCars);
      }
      if ((bVar1 == false) && (fVar2 = (this->m_EngineDamage).fuse - frac, (this->m_EngineDamage).fuse = fVar2, fVar2 <= 0.0f)) {
        this_00 = (CVehicleSpecification *)(this->m_piSpecification).m_pPointer;
        (this->m_EngineDamage).fuse = 0.0f;
        bVar1 = this_00->VehicleCanGoCritical();
        if (bVar1) {
          (this)->Kaboom();
        }
      }
    }
  }
  return;
}

// 0x2e9058 CVehicle::UpdateSFX
void CVehicle::UpdateSFX() {
	float smokeAlpha = 0.0f;
	this->DoSpinningDebris();
	if (0.25f <= this->m_30Hztimer) {
		return;
	}
	if (this->m_EngineDamage.pEngineSmoke != nullptr) {
		int smokeAction = 3;
		if (this->m_bExploded == false) {
			smokeAction = 1;
			if (!this->m_piHandling.m_pPointer->IsSunk()) {
				smokeAction = 0;
				if (1.0f <= this->QueryVehicleDamageInternal()) {
					smokeAction = 2;
				}
			}
		}
		if (smokeAction == 1) {
			this->m_EngineDamage.pEngineSmoke->m_pSmoke->m_bEmitterIsEmitting = false;
			this->m_EngineDamage.pEngineSmoke->m_pFire->m_bEmitterIsEmitting = false;
			((CISFXServer *)this->m_piSFXServer.m_pPointer)->CISFXServer::ReleaseEngineSmokeFX(this->m_EngineDamage.pEngineSmoke);
		}
	}
	if (this->QueryVehicleDamageInternal() <= 1e-05f) {
		if (this->m_EngineDamage.pEngineSmoke == nullptr) {
			return;
		}
		this->m_EngineDamage.pEngineSmoke->m_pSmoke->m_bEmitterIsEmitting = false;
		this->m_EngineDamage.pEngineSmoke->m_pFire->m_bEmitterIsEmitting = false;
		((CISFXServer *)this->m_piSFXServer.m_pPointer)->CISFXServer::ReleaseEngineSmokeFX(this->m_EngineDamage.pEngineSmoke);
		this->m_EngineDamage.nocollidetime = 0.0f;
		this->m_EngineDamage.engineFireSound = 0.0f;
		this->m_EngineDamage.pEngineSmoke = nullptr;
		this->m_EngineDamage.fuse = 0.0f;
		return;
	}
	this->GetVelocity();
	if (this->m_piHandling.m_pPointer->GetPhysicsState() == eSleep && this->m_EngineDamage.pEngineSmoke != nullptr) {
		float worstDamage = this->m_IDBar < this->m_BDBar ? this->m_BDBar : this->m_IDBar;
		if (0.99f < worstDamage) {
			if (this->m_bChassisBroken == false) {
				return;
			}
			IVehicleSpecificationInternal *spec = this->m_piSpecification.m_pPointer;
			float ex = AP_F4(spec->m_Engine.pos.m_Vector)[0];
			float ey = AP_F4(spec->m_Engine.pos.m_Vector)[1];
			float ez = AP_F4(spec->m_Engine.pos.m_Vector)[2];
			if (1.0f < ex * ex + ey * ey + ez * ez + 0.0f) {
				this->m_EngineDamage.pEngineSmoke->m_pSmoke->m_bEmitterIsEmitting = false;
				this->m_EngineDamage.pEngineSmoke->m_pFire->m_bEmitterIsEmitting = false;
				((CISFXServer *)this->m_piSFXServer.m_pPointer)->CISFXServer::ReleaseEngineSmokeFX(this->m_EngineDamage.pEngineSmoke);
			}
			return;
		}
	}
	bool wantSmoke = false;
	bool wantFire = false;
	smokeAlpha = 0.0f;
	IVehicleSpecificationInternal *spec = this->m_piSpecification.m_pPointer;
	if (!this->m_piHandling.m_pPointer->IsSunk() && spec->m_Engine.ispresent != false && spec->m_Engine.DPID != -1) {
		cDamageSection *pDSec = nullptr;
		CVehicle__cDamageSectionHolder *dsecs = this->m_pDSecs;
		float level = this->m_BDBar < this->m_IDBar ? this->m_IDBar : this->m_BDBar;
		if (dsecs != nullptr) {
			pDSec = &dsecs->m_DSecs[spec->m_Engine.DPID];
		}
		level = level < this->m_Temp ? this->m_Temp : level;
		if (dsecs == nullptr || (pDSec != nullptr && (int)pDSec->GetState() < 4)) {
			if (0.3f < level) {
				wantFire = 0.99f < level;
				wantSmoke = true;
				if (wantFire) {
					smokeAlpha = 1.0f;
					this->m_EngineDamage.engineFireSound = 1.0f;
				} else {
					level = level * 1.010101f;
					this->m_EngineDamage.engineFireSound = smokeAlpha;
					level = level < 1.0f ? level : 1.0f;
					smokeAlpha = smokeAlpha < level ? level : smokeAlpha;
				}
			}
			if (0.0f < this->m_EngineDamage.fuse ||
			    (1.0f <= this->QueryVehicleDamageInternal() &&
			     !((CVehicleSpecification *)(this->m_piSpecification.m_pPointer))->CVehicleSpecification::VehicleCanGoCritical())) {
				smokeAlpha = 1.0f;
				wantSmoke = true;
				wantFire = true;
				this->m_EngineDamage.engineFireSound = 1.0f;
			}
		}
	}
	if ((wantSmoke || wantFire) && this->m_EngineDamage.pEngineSmoke == nullptr) {
		CAutoPtr_IObjectGetSFX_int_ iobj;
		iobj.m_pPointer = (IObjectGetSFX *)this;
		((CISFXServer *)this->m_piSFXServer.m_pPointer)->CISFXServer::GetEngineSmokeFX(iobj, this->m_EngineDamage.pEngineSmoke);
	}
	if (this->m_EngineDamage.pEngineSmoke == nullptr) {
		return;
	}
	this->m_EngineDamage.pEngineSmoke->m_pSmoke->m_bEmitterIsEmitting = false;
	this->m_EngineDamage.pEngineSmoke->m_pFire->m_bEmitterIsEmitting = false;
	if (wantSmoke || wantFire) {
		MAm4 m4VehicleMatrix = this->GetMatrix();
		float ex = AP_F4(spec->m_Engine.pos.m_Vector)[0];
		float ey = AP_F4(spec->m_Engine.pos.m_Vector)[1];
		float ez = AP_F4(spec->m_Engine.pos.m_Vector)[2];
		float ew = AP_F4(spec->m_Engine.pos.m_Vector)[3];
		CVSfxEngineSmoke *smoke = this->m_EngineDamage.pEngineSmoke;
		for (int lane = 0; lane < 4; lane++) {
			AP_F4(smoke->m_v4Position.m_Vector)[lane] =
				AP_F4(m4VehicleMatrix.m_Matrix.col[0])[lane] * ex + AP_F4(m4VehicleMatrix.m_Matrix.col[1])[lane] * ey +
				AP_F4(m4VehicleMatrix.m_Matrix.col[2])[lane] * ez + AP_F4(m4VehicleMatrix.m_Matrix.col[3])[lane] * ew;
		}
		MAv4 velocity = this->GetVelocity();
		smoke = this->m_EngineDamage.pEngineSmoke;
		for (int lane = 0; lane < 4; lane++) {
			AP_F4(smoke->m_v4Direction.m_Vector)[lane] = AP_F4(velocity.m_Vector)[lane];
		}
		this->m_EngineDamage.pEngineSmoke->m_fSmokeRatio = smokeAlpha;
	}
	if (wantSmoke) {
		this->m_EngineDamage.pEngineSmoke->m_pSmoke->m_bEmitterIsEmitting = true;
	}
	if (wantFire) {
		this->m_EngineDamage.pEngineSmoke->m_pFire->m_bEmitterIsEmitting = true;
	}
}

// 0x2e9530 CVehicle::UpdateLamps
void CVehicle::UpdateLamps() {
	if (!(this->m_30Hztimer < 0.25f)) {
		return;
	}
	float deb = this->m_SirenState.debounce - 0.13333334f;
	this->m_SirenState.debounce = (0.0f < deb) ? deb : 0.0f;
	cVehicleProperties *props = this->GetVehicleProperties();
	float flash = this->m_LightFlashTimer + BITCAST(float, props->m_TweakVals[0x11e].data) * 0.033333335f;
	this->m_LightFlashTimer = flash;
	if (2.0f <= flash) {
		this->m_LightFlashTimer = 0.0f;
	}
	auto spec = [this]() -> CVehicleSpecification * {
		return (CVehicleSpecification *)this->m_piSpecification.m_pPointer;
	};
	auto parked = [this, &spec]() -> bool {
		return !spec()->VehicleNeverParks() && this->m_bForcePark;
	};
	if (parked()) {
		if (this->CVehicle::QueryVehicleDamageInternal() == 0.0f && this->m_pDSecs == nullptr) {
			return;
		}
	}
	int chassis = this->m_MChassisDPID;
	float chassisDamage = 0.0f;
	if (chassis != -1 && this->m_pDSecs != nullptr) {
		cDamageSection &ds = this->m_pDSecs->m_DSecs[chassis];
		chassisDamage = (ds.damage[0] + ds.damage[1]) * 0.5f;
	}
	bool hasSidelights = spec()->HasSidelights();
	bool reversing = false;
	if (this->m_piHandling.m_pPointer->IsReversing()) {
		reversing = !parked();
	}
	bool braking = false;
	if (this->m_piHandling.m_pPointer->IsBraking()) {
		braking = !parked();
	}
	float rearSpeed = this->m_piHandling.m_pPointer->GetRearWheelSpeed();
	float frontSpeed = this->m_piHandling.m_pPointer->GetFrontWheelSpeed();
	float rearT = 1.0f - BITCAST(float, this->m_pParams->m_TweakVals[0x27].data);
	float frontT = 1.0f - BITCAST(float, this->m_pParams->m_TweakVals[0x26].data);
	bool hasDriver = this->m_piDriver.m_pPointer != nullptr;
	float frontThresh = ((0.049999997f < frontT) ? frontT : 0.049999997f) * 0.2f;
	float rearThresh = ((0.049999997f < rearT) ? rearT : 0.049999997f) * 0.2f;
	if (spec()->VehicleLampsAreHighlyMorphSensitive()) {
		rearThresh = 0.01f;
		frontThresh = 0.01f;
	}
	float c00 = this->m_fCrumple[0][0];
	float c01 = this->m_fCrumple[0][1];
	float c10 = this->m_fCrumple[1][0];
	float c11 = this->m_fCrumple[1][1];
	float frontR = c01 * 0.2f + c00 * 0.8f;
	float rearR = c11 * 0.2f + c10 * 0.8f;
	float frontL = c01 * 0.8f + c00 * 0.2f;
	float rearL = c11 * 0.8f + c10 * 0.2f;
	SNewVehicleHierarchyPart *parts = this->m_pParts;
	sLampState *lamp = this->m_Lamps;
	auto smash = [this](sLampState *l, uint type) {
		if (!l->bBroke) {
			l->SmashIt(this, (ePartSubType)type);
		}
		l->bBroke = true;
	};
	auto nightOn = [&](sLampState *l) {
		if (!l->bExternal && hasDriver) {
			if (!parked()) {
				l->bItsOn = VehicleDayNightCycleStubs__NightLightsDefaultOn();
			}
			else {
				l->bItsOn = false;
			}
		}
	};
	// side lights (0x4e/0x4f); brake lights fall through to this when unlit
	auto sideLights = [&](sLampState *l, SNewVehicleHierarchyPart *p) {
		nightOn(l);
		if (p->m_eSubType == 0x4e && rearThresh <= rearL) {
			smash(l, PST_LSIDELIGHT);
		}
		if (p->m_eSubType == PST_RSIDELIGHT && rearThresh <= rearR) {
			smash(l, PST_RSIDELIGHT);
		}
	};
	sVisitNode *node = this->m_pLampsVL;
	if (node->part == 0xffffffffu) {
		return;
	}
	do {
		if (&this->m_Lamps[20] <= lamp) {
			return;
		}
		SNewVehicleHierarchyPart *p = parts + node->part;
		if (p->m_eType == 8) {
			uint sub = p->m_eSubType;
			switch (sub) {
			case 0xc:
				if (rearThresh <= rearL) {
					smash(lamp, sub);
				}
				break;
			case 0xd:
				if (rearThresh <= rearR) {
					smash(lamp, sub);
				}
				break;
			case 0x46:
				if (frontThresh <= frontL) {
					smash(lamp, sub);
				}
				break;
			case 0x47:
				if (frontThresh <= frontR) {
					smash(lamp, sub);
				}
				break;
			case 0x11: case 0x12: case 0x13: case 0x14: case 0x15:
				if (!lamp->bExternal) {
					if (sub - 0x14 < 2) {
						lamp->bItsOn = 349.06586f <= rearSpeed;
					}
					else {
						lamp->bItsOn = 349.06586f <= frontSpeed;
					}
				}
				break;
			case 0x2e: case 0x2f:
				lamp->alpha = 1.0f;
				if (!lamp->bExternal && hasDriver) {
					lamp->bItsOn = braking;
				}
				if (p->m_eSubType == 0x2e && rearThresh <= rearL) {
					smash(lamp, PST_LBRAKELIGHT);
				}
				if (p->m_eSubType == 0x2f && rearThresh <= rearR) {
					smash(lamp, 0x2f);
				}
				if (!hasSidelights && !(lamp->bItsOn && !lamp->bBroke)) {
					lamp->alpha = 0.75f;
					sideLights(lamp, p);
				}
				break;
			case 0x30: case 0x31:
				if (!lamp->bExternal && hasDriver) {
					lamp->bItsOn = reversing;
				}
				if (p->m_eSubType == 0x30 && rearThresh <= rearL) {
					smash(lamp, 0x30);
				}
				if (p->m_eSubType == 0x31 && rearThresh <= rearR) {
					smash(lamp, 0x31);
				}
				break;
			case 0x32: case 0x33:
				nightOn(lamp);
				if (p->m_eSubType == 0x32 && frontThresh <= frontL) {
					smash(lamp, 0x32);
				}
				if (p->m_eSubType == 0x33 && frontThresh <= frontR) {
					smash(lamp, 0x33);
				}
				if (this->m_piHandling.m_pPointer->BikeGetState() == 2) {
					lamp->bItsOn = false;
				}
				lamp->alpha = VehicleDayNightCycleStubs__DimLightValue();
				break;
			case 0x4e: case 0x4f:
				sideLights(lamp, p);
				break;
			case 0x50: case 0x51: case 0x52: case 0x53:
				if (this->m_SirenState.state != lamp->bItsOn) {
					this->m_SirenState.state = lamp->bItsOn;
					this->m_SirenState.debounce = 1.0f;
				}
				if (!(chassisDamage < 0.6f)) {
					smash(lamp, p->m_eSubType);
				}
				break;
			default:
				break;
			}
		}
		if (parts[node->part].m_eType == 8) {
			lamp = lamp + 1;
		}
		node = node + 1;
	} while (node->part != 0xffffffffu);
}

// 0x2e9d10 CVehicle::UpdateMovingParts
void CVehicle::UpdateMovingParts() {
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
}

// 0x2e9f78 CVehicle::UpdateCrumpleZones
void CVehicle::UpdateCrumpleZones(bool updatecollision) {
	if (((CVehicleSpecification *)this->m_piSpecification.m_pPointer)->VehicleDoesNotMorphUntilBlownUp()) {
		return;
	}
	bool doCollision = false;
	if (updatecollision) {
		doCollision = !this->m_bRecordedVehicle;
	}
	float fmax[2] = {0.0f, 0.0f};
	float bmax[2] = {0.0f, 0.0f};
	auto isFront = [](SNewVehicleHierarchyPart *p) -> bool {
		if ((p->m_PartFlags & 0x400000) != 0) {
			return true;
		}
		if (p->m_eType != 1 && p->m_eType != 8) {
			return false;
		}
		switch (p->m_eSubType) {
		case 2: case 4: case 6: case 9: case 0xe: case 0x21: case 0x22: case 0x23: case 0x25:
		case 0x32: case 0x33: case 0x46: case 0x47: case 0x70:
			return true;
		default:
			return false;
		}
	};
	auto isBack = [](SNewVehicleHierarchyPart *p) -> bool {
		if ((p->m_PartFlags & 0x800000) != 0) {
			return true;
		}
		if (p->m_eType != 1 && p->m_eType != 8) {
			return false;
		}
		switch (p->m_eSubType) {
		case 5: case 10: case 0xb: case 0xc: case 0xd: case 0xf: case 0x24: case 0x27:
		case 0x2e: case 0x2f: case 0x30: case 0x31: case 0x36: case 0x37: case 0x38: case 0x39:
		case 0x4e: case 0x4f: case 0x71:
			return true;
		default:
			return false;
		}
	};
	if (this->m_pDSecs != nullptr) {
		for (int i = 0; i < this->m_NumDS; i++) {
			cDamageSection &ds = this->m_pDSecs->m_DSecs[i];
			SNewVehicleHierarchyPart *p = this->m_pParts + this->m_pDPLUT[i];
			if (isFront(p)) {
				fmax[0] = (fmax[0] < ds.damage[0]) ? ds.damage[0] : fmax[0];
				fmax[1] = (fmax[1] < ds.damage[1]) ? ds.damage[1] : fmax[1];
			}
			if (isBack(p)) {
				bmax[0] = (bmax[0] < ds.damage[0]) ? ds.damage[0] : bmax[0];
				bmax[1] = (bmax[1] < ds.damage[1]) ? ds.damage[1] : bmax[1];
			}
		}
		for (int i = 0; i < this->m_NumDS; i++) {
			cDamageSection &ds = this->m_pDSecs->m_DSecs[i];
			SNewVehicleHierarchyPart *p = this->m_pParts + this->m_pDPLUT[i];
			if (isFront(p)) {
				ds.damage[0] = fmax[0];
				ds.damage[1] = fmax[1];
			}
			if (isBack(p)) {
				ds.damage[0] = bmax[0];
				ds.damage[1] = bmax[1];
			}
		}
	}
	if (!(0.0f < fabsf(fmax[0] - this->m_fCrumple[0][0]) || 0.0f < fabsf(fmax[1] - this->m_fCrumple[0][1]) ||
	      0.0f < fabsf(bmax[0] - this->m_fCrumple[1][0]) || 0.0f < fabsf(bmax[1] - this->m_fCrumple[1][1]))) {
		return;
	}
	uint8 longBox = this->m_LongBoxIndex;
	this->m_fCrumple[0][0] = fmax[0];
	this->m_fCrumple[0][1] = fmax[1];
	this->m_fCrumple[1][0] = bmax[0];
	this->m_fCrumple[1][1] = bmax[1];
	if (longBox == 0xff) {
		return;
	}
	if (!(this->m_pMCol != nullptr || fmax[0] != 0.0f || fmax[1] != 0.0f || bmax[0] != 0.0f || bmax[1] != 0.0f)) {
		return;
	}
	if (!this->GetMutableCollisionIfNecessary()) {
		return;
	}
	if (!doCollision || this->m_pLocalMCol != this->m_pMCol) {
		return;
	}
	PHprimitive *prim = phCMGetPrimitive(this->m_pLocalMCol->GetPhysicsModel(), (int)this->m_LongBoxIndex);
	MAv3 vec, vecori;
	phCMPrimitiveGetBox(prim, &vec);
	PHprimitive *primOri = phCMGetPrimitive(((CVehicleSpecification *)this->m_piSpecification.m_pPointer)->GetCollisionModel(), (int)this->m_LongBoxIndex);
	phCMPrimitiveGetBox(primOri, &vecori);
	float oriPos[4];
	for (int i = 0; i < 4; i++) {
		oriPos[i] = AP_F4(((MAm4 *)phCMPrimitiveGetTransformPtr(primOri))->m_Matrix.col[3])[i];
	}
	float front = (fmax[0] + fmax[1]) * this->m_CrumpleZoneL[0] * 0.5f;
	float back = (bmax[0] + bmax[1]) * this->m_CrumpleZoneL[1] * 0.5f;
	float ori = AP_F4(vecori.m_Vector)[this->m_LongBoxZAxis];
	AP_F4(vec.m_Vector)[this->m_LongBoxZAxis] = ((ori + ori) - (front + back)) * 0.5f;
	phCMPrimitiveSetBox(prim, &vec);
	float *pos = AP_F4(((MAm4 *)phCMPrimitiveGetTransformPtr(prim))->m_Matrix.col[3]);
	pos[0] = oriPos[0];
	pos[1] = oriPos[1];
	pos[2] = oriPos[2] + (back - front) * 0.5f;
	pos[3] = oriPos[3];
}

// 0x2ea4e8 nDrawVehicleHierarchy::GetWheelTransform
void nDrawVehicleHierarchy__GetWheelTransform(struct CVehicle &drawdata, struct SWheelDrawData &wheeldrawdata, struct SNewVehicleHierarchyPart &CPart, struct MAm4 &m4out, struct MAm4 &m4in, struct MAm4 &m1, struct MAm4 &m2) {
	// Hand-written from the asm (0x2ea4e8).
	(void)m1;
	int nWheelIndex;
	switch (CPart.m_eSubType) {
	case 0x1b: nWheelIndex = 2; break;
	case 0x1c: nWheelIndex = 0; break;
	case 0x1d: nWheelIndex = 3; break;
	case 0x1e: nWheelIndex = 1; break;
	case 0x2a: nWheelIndex = 5; break;
	case 0x2b: nWheelIndex = 4; break;
	case 0x89: nWheelIndex = 6; break;
	case 0x8a: nWheelIndex = 7; break;
	default: nWheelIndex = 0; break;
	}
	float *c0 = AP_F4(m4out.m_Matrix.col[0]);
	float *c1 = AP_F4(m4out.m_Matrix.col[1]);
	float *c2 = AP_F4(m4out.m_Matrix.col[2]);
	float *c3 = AP_F4(m4out.m_Matrix.col[3]);
	if (nWheelIndex == 0 || nWheelIndex == 2) {
		// front wheel: steer (Y) and roll (X) angles; VU0 program 4 gives both sine/cosine pairs
		float sc[4] = {-wheeldrawdata.fFrontWheelAngleX, 0.0f, wheeldrawdata.fFrontWheelAngleY, 0.0f};
		vu0_micro_sincos2(sc);
		float sx = sc[0], cx = sc[1], sy = sc[2], cy = sc[3];
		c0[0] = cy;       c0[1] = 0.0f; c0[2] = -sy;      c0[3] = 0.0f;
		c1[0] = -sx * sy; c1[1] = cx;   c1[2] = -sx * cy; c1[3] = 0.0f;
		c2[0] = cx * sy;  c2[1] = sx;   c2[2] = cx * cy;  c2[3] = 0.0f;
		c3[0] = 0.0f;     c3[1] = 0.0f; c3[2] = 0.0f;     c3[3] = 1.0f;
	} else {
		m4out.setXRotation(wheeldrawdata.fRearWheelAngleX);
	}
	EFactoryType handling = ((CVehicleSpecification *)drawdata.m_piSpecification.m_pPointer)->GetHandlingType();
	c3[1] = c3[1] + CVehicleSpecification::GetAdjustedSuspensionCompression(
		wheeldrawdata.fSuspensionCompression[nWheelIndex], handling, drawdata.m_pParams, false);
	float *rp = AP_F4(drawdata.m_pHMParts[CPart.m_MovingPartRef].m_RotationPos.m_Vector);
	float *m2c3 = AP_F4(m2.m_Matrix.col[3]);
	m2c3[0] = 0.0f - rp[0];
	m2c3[1] = 0.0f - rp[1];
	m2c3[2] = 0.0f - rp[2];
	m2c3[3] = 1.0f;
	m4out = m4out.operator*(m2);
	c3[0] = c3[0] + rp[0];
	c3[1] = c3[1] + rp[1];
	c3[2] = c3[2] + rp[2];
	c3[3] = 1.0f;
	m4out = m4in.operator*(m4out);
}

// 0x2ea828 CVehicle::DrawVehicleHierarchyLite
void CVehicle::DrawVehicleHierarchyLite(struct MAm4 &m4VehicleMatrix, ELodType carlod, MAreal fStepFraction, struct CAutoPtr_IViewport_Draw_int_ piViewport, MAreal LodMeasure) {
	// Hand-written from the asm (0x2ea828). On the PS2 the instance batch is built in scratchpad RAM
	// (0x70000000) and the lamp-trail ghosts follow it (0x70001270); here both are locals.
	static const uint32 wblur_matts[4] = {0, 1, 2, 3};   // wblur_matts.12628 (.rodata 0x44ca08)
	static const int32 wblur_set[3] = {161, 162, 163};     // wblur_set.12629 (.rodata 0x44ca18)
	auto modelHandle = [this](uint16 h) -> uint32 {
		uint32 t = (uint32)((CVehicleSpecification *)this->GetSpecification().m_pPointer)->GetVehicleType();
		return (((t & 0xfff) * 0x7c + 0x2001 + ((t >> 0xc) & 0xf)) << 0x10) | (h & 0x3ff);
	};
	auto tweak = [this](int32 idx) -> float {
		float f;
		memcpy(&f, &this->m_pParams->m_TweakVals[idx].data, 4);
		return f;
	};
	int32 option = (int32)this->m_variant;
	cInitLightingSettings InitLightingSettings(this->m_piManager, CAutoPtr_const_IVehicle_int_{(IVehicle *)this}, m4VehicleMatrix);
	bool bothered = InitLightingSettings.Bothered();
	cBatchLinearMorphInstance batch(piViewport, &m4VehicleMatrix, &InitLightingSettings, bothered, nullptr);
	cBatchLinearMorphInstance *pBatch = &batch;

	float t = this->m_30Hztimer + fStepFraction * 0.25f;
	SWheelDrawData wheeldrawdata;
	wheeldrawdata.fFrontWheelAngleY = LinearInterpolate(this->m_previousWheelDrawData.fFrontWheelAngleY, this->m_wheelDrawData.fFrontWheelAngleY, t);
	wheeldrawdata.fFrontWheelAngleX = LinearInterpolate(this->m_previousWheelDrawData.fFrontWheelAngleX, this->m_wheelDrawData.fFrontWheelAngleX, t);
	wheeldrawdata.fRearWheelAngleX = LinearInterpolate(this->m_previousWheelDrawData.fRearWheelAngleX, this->m_wheelDrawData.fRearWheelAngleX, t);
	for (int i = 0; i < 8; i++) {
		wheeldrawdata.fSuspensionCompression[i] = LinearInterpolate(this->m_previousWheelDrawData.fSuspensionCompression[i], this->m_wheelDrawData.fSuspensionCompression[i], t);
	}
	// motion-blur substance per axle from the wheel speed
	float speed = this->m_piHandling.m_pPointer->GetFrontWheelSpeed();
	float v = __builtin_fabsf(speed) * 10.185917f * 0.018f;
	uint32 i = 0;
	while (i < 3 && tweak(wblur_set[i]) <= v) {
		i++;
	}
	uint32 blurF = wblur_matts[i];
	speed = this->m_piHandling.m_pPointer->GetRearWheelSpeed();
	v = __builtin_fabsf(speed) * 10.185917f * 0.018f;
	i = 0;
	while (i < 3 && tweak(wblur_set[i]) <= v) {
		i++;
	}
	uint32 blurB = wblur_matts[i];

	bool bNoDrawPanelShadows = ((uint32)carlod & 6) == 0;
	SNewVehicleHierarchyPart *part = this->m_pParts;
	SNewVehicleHierarchyPart *end = part + part->m_nskip;
	MAm4 wheelmatrix;
	MAm4 identity;
	{
		float *c0 = AP_F4(identity.m_Matrix.col[0]), *c1 = AP_F4(identity.m_Matrix.col[1]);
		float *c2 = AP_F4(identity.m_Matrix.col[2]), *c3 = AP_F4(identity.m_Matrix.col[3]);
		for (int k = 0; k < 4; k++) {
			c0[k] = k == 0 ? 1.0f : 0.0f;
			c1[k] = k == 1 ? 1.0f : 0.0f;
			c2[k] = k == 2 ? 1.0f : 0.0f;
			c3[k] = k == 3 ? 1.0f : 0.0f;
		}
	}
	int32 children = 0;   // parts left that hang off the last wheel (drawn with its matrix)
	while (part < end) {
		children = children - 1;
		if (part->m_eType == 1) {
			if ((part->m_PartFlags & 0x2000000) == 0 || (option = option - 1, option == -1)) {
				SBatchedLinearMorphInstance *inst = pBatch->Get();
				inst->nTransformIndex = 0;
				inst->fAlpha = 0.0f;
				uint32 shadow = 0;
				if (VehicleDayNightCycleStubs__ShadowsRequired()) {
					shadow = (uint16)(part->m_eSubType - 0x25) > 2 ? 0 : 0x20;
				}
				inst->eLOD = (ELodType)((uint32)carlod | shadow);
				inst->colour = this->m_Tint;
				inst->fZone2 = 0.0f;
				inst->fZone1 = 0.0f;
				uint16 h = part->m_ModelHandle;
				inst->hModel.handle_m = modelHandle(h) & 0xffff03ff;
				shadow = 0;
				if (VehicleDayNightCycleStubs__ShadowsRequired()) {
					uint16 st = part->m_eSubType;
					if (!bNoDrawPanelShadows || st == 0x26 || st == 0x27 || st == 0x25) {
						shadow = 0x20;
					}
				}
				inst->eLOD = (ELodType)((uint32)carlod | shadow);
				if (children > 0) {
					inst->nTransformIndex = -1;
					inst->mtxWorldTransform = wheelmatrix;
				}
				if (part->m_InstancePartRef != -1) {
					inst->nTransformIndex = -1;
					MAm4 &src = children > 0 ? inst->mtxWorldTransform : m4VehicleMatrix;
					inst->mtxWorldTransform = src.operator*(this->m_pIParts[part->m_InstancePartRef].m_Trans);
				}
			}
		} else if (part->m_eType == 2) {
			SBatchedLinearMorphInstance *inst = pBatch->Get();
			inst->nTransformIndex = -1;
			inst->fAlpha = 0.0f;
			inst->eLOD = (ELodType)((uint32)carlod | (VehicleDayNightCycleStubs__ShadowsRequired() ? 0x20u : 0u));
			inst->colour = this->m_Tint;
			inst->fZone2 = 0.0f;
			inst->fZone1 = 0.0f;
			uint16 h = part->m_ModelHandle;
			inst->hModel.handle_m = modelHandle(h) & 0xffff03ff;
			int wheel;
			switch (part->m_eSubType) {
			case 0x1b: wheel = 2; break;
			case 0x1d: wheel = 3; break;
			case 0x1e: wheel = 1; break;
			case 0x2a: wheel = 5; break;
			case 0x2b: wheel = 4; break;
			case 0x89: wheel = 6; break;
			case 0x8a: wheel = 7; break;
			default: wheel = 0; break;
			}
			bool front = wheel == 0 || wheel == 2;
			inst->whichSubstance = (int)(front ? blurF : blurB);
			children = 0;
			MAm4 m1 = identity;
			MAm4 m2 = identity;
			nDrawVehicleHierarchy__GetWheelTransform(*this, wheeldrawdata, *part, inst->mtxWorldTransform, m4VehicleMatrix, m1, m2);
			wheelmatrix = inst->mtxWorldTransform;
			if ((part->m_ChildTypes & 3) != 0) {
				children = part->m_nskip;
			}
			if (part->m_InstancePartRef != -1) {
				inst->mtxWorldTransform = inst->mtxWorldTransform.operator*(this->m_pIParts[part->m_InstancePartRef].m_Trans);
			}
		}
		part = part + ((part->m_ChildTypes & 3) != 0 ? 1 : part->m_nskip);
	}
	pBatch->Switch(false);

	// ---- lamps ----
	option = (int32)this->m_variant;
	bool anyLit = false;
	for (int k = 0; k < 20; k++) {
		if (this->m_Lamps[k].bItsOn && !this->m_Lamps[k].bBroke) {
			anyLit = true;
			break;
		}
	}
	if (anyLit) {
		sGhostInstance ghosts[8];
		uint32 numghosts = 0;
		float lampcam[4] = {0.0f, 0.0f, 0.0f, 0.0f};
		if (VehicleDayNightCycleStubs__LampBlursRequired()) {
			uint32 skip;
			if (!(LodMeasure <= 0.2546479f)) {
				skip = 0;
			} else if (!(LodMeasure <= 0.19098593f)) {
				skip = 1;
			} else if (!(LodMeasure <= 0.12732396f)) {
				skip = 2;
			} else if (!(0.09549297f < LodMeasure)) {
				skip = 4;
			} else {
				skip = 3;
			}
			numghosts = this->m_LampTrail.Draw(ghosts, skip);
			MAm4 Mcam = ((CPS2Viewport *)piViewport.m_pPointer)->GetCameraToWorldTransform();
			float cz[4];
			memcpy(cz, AP_F4(Mcam.m_Matrix.col[2]), sizeof(cz));
			cz[3] = 0.0f;
			MAm4 MI;
			MI.invertRotateTranslate(m4VehicleMatrix);
			const float *c0 = AP_F4(MI.m_Matrix.col[0]), *c1 = AP_F4(MI.m_Matrix.col[1]);
			const float *c2 = AP_F4(MI.m_Matrix.col[2]), *c3 = AP_F4(MI.m_Matrix.col[3]);
			for (int k = 0; k < 4; k++) {
				lampcam[k] = c0[k] * cz[0] + c1[k] * cz[1] + c2[k] * cz[2] + c3[k] * cz[3];
			}
			for (uint32 g = 0; g < numghosts; g++) {
				ghosts[g].mtx = Mcam.operator*(ghosts[g].mtx);
			}
		}
		SNewVehicleHierarchyPart *lparts = (SNewVehicleHierarchyPart *)(this->m_pHierarchy + 1);
		sVisitNode *walker = this->m_pLampsVL;
		sLampState *state = this->m_Lamps;
		while (walker->part != 0xffffffff && state < this->m_Lamps + 20) {
			SNewVehicleHierarchyPart *lp = &lparts[walker->part];
			if (lp->m_eType == 8 && ((lp->m_PartFlags & 0x2000000) == 0 || (option = option - 1, option == -1))) {
				if (!(state->bItsOn && !state->bBroke)) {
					state->iFramesOn = 0;
				} else {
					SBatchedLinearMorphInstance *inst = pBatch->Get();
					inst->nTransformIndex = 0;
					inst->eLOD = (ELodType)0x102;
					inst->fAlpha = 1.0f;
					inst->fZone1 = 0.0f;
					inst->fZone2 = 0.0f;
					inst->colour = this->m_Tint;
					inst->hModel.handle_m = modelHandle(lp->m_ModelHandle);
					if (lp->m_InstancePartRef != -1) {
						inst->nTransformIndex = -1;
						inst->mtxWorldTransform = m4VehicleMatrix.operator*(this->m_pIParts[lp->m_InstancePartRef].m_Trans);
					}
					if (!(state->alpha == 1.0f)) {
						inst->fAlpha = state->alpha;
						inst->eLOD = (ELodType)((uint32)inst->eLOD | 0x80);
					}
					uint16 st = lp->m_eSubType;
					if (lp->m_eType == 8 && st >= 0x50 && st < 0x54) {
						float tm = this->m_LightFlashTimer;
						float a;
						if ((uint16)(st - 0x50) < 2) {
							a = 1.0f < tm ? 2.0f - tm : tm;
						} else if ((uint16)(st - 0x52) < 2) {
							a = 1.0f < tm ? tm - 1.0f : 1.0f - tm;
						} else {
							a = 1.0f;
						}
						inst->fAlpha = a;
						inst->eLOD = (ELodType)((uint32)inst->eLOD | 0x80);
					}
					if (VehicleDayNightCycleStubs__LampBlursRequired() && state->bCanBlur) {
						// lamps facing away from the camera get no blur trail (jump table 0x44ca30)
						bool draw = true;
						switch (lp->m_eSubType) {
						case 9: case 50: case 51: case 70: case 71:
							draw = !(lampcam[2] <= 0.25881904f);
							break;
						case 10: case 11: case 12: case 13: case 46: case 47: case 48: case 49: case 78: case 79:
							draw = !(-0.25881904f <= lampcam[2]);
							break;
						default:
							break;
						}
						if (draw) {
							SBatchedLinearMorphInstance blur = *inst;
							blur.nTransformIndex = -1;
							SBatchedLinearMorphInstance ghost = blur;
							MAm4 *itrans = lp->m_InstancePartRef != -1 ? &this->m_pIParts[lp->m_InstancePartRef].m_Trans : nullptr;
							ghost.eLOD = (ELodType)((uint32)ghost.eLOD | 0x80);
							float alpha = state->alpha;
							int32 frames = state->iFramesOn;
							int32 n = 0;
							if (numghosts != 0 && frames > 0) {
								uint32 g = 0;
								do {
									frames -= (int32)ghosts[g].key;
									g++;
									n++;
								} while (g < numghosts && frames > 0);
							}
							float step = 0.375f;
							if (n > 0) {
								step = 0.375f / (float)(n + 1);
							}
							frames = state->iFramesOn;
							if (numghosts != 0 && frames > 0) {
								uint32 g = 0;
								do {
									ghost.mtxWorldTransform = ghosts[g].mtx;
									if (itrans != nullptr) {
										ghost.mtxWorldTransform = ghost.mtxWorldTransform.operator*(*itrans);
									}
									uint32 k = g + 1;
									float a = 0.375f - (float)k * step;
									a = a > 0.0f ? a : 0.0f;   // max.s
									ghost.fAlpha = alpha * a;
									pBatch->operator()(ghost);
									frames -= (int32)ghosts[g].key;
									g = k;
								} while (g < numghosts && frames > 0);
							}
							state->iFramesOn = state->iFramesOn + 1;
						}
					}
				}
			}
			bool wasLamp = lp->m_eType == 8;
			walker++;
			if (wasLamp) {
				state++;
			}
		}
	}
}

// 0x2eb750 CVehicle::DrawVehicleHierarchy
void CVehicle::DrawVehicleHierarchy(struct MAm4 &m4VehicleMatrix, ELodType carlod, MAreal fStepFraction, struct CAutoPtr_IViewport_Draw_int_ piViewport, MAreal LodMeasure) {
	// Hand-written from the asm (0x2eb750). On the PS2 the per-part matrices live in scratchpad RAM
	// (0x70000000, 64 bytes each, [20] = the vehicle matrix at 0x70000500), the instance batch at
	// 0x70000540 and the lamp ghosts at 0x700017b0; here they are locals. nTransformIndex is the
	// index of the part matrix in that array (the PS2 computes (ptr - 0x70000000) >> 6).
	static const uint32 wblur_matts[4] = {0, 1, 2, 3};   // wblur_matts.12628 (.rodata 0x44ca08)
	static const int32 wblur_set[3] = {161, 162, 163};     // wblur_set.12629 (.rodata 0x44ca18)
	static const uint32 wind_matts[3] = {0, 1, 2};         // window substances (.rodata 0x44bfe0)
	auto modelHandle = [this](uint16 h) -> uint32 {
		uint32 t = (uint32)((CVehicleSpecification *)this->GetSpecification().m_pPointer)->GetVehicleType();
		return (((t & 0xfff) * 0x7c + 0x2001 + ((t >> 0xc) & 0xf)) << 0x10) | (h & 0x3ff);
	};
	auto tweak = [this](int32 idx) -> float {
		float f;
		memcpy(&f, &this->m_pParams->m_TweakVals[idx].data, 4);
		return f;
	};
	auto wheelIndex = [](uint16 st) -> int {
		switch (st) {
		case 0x1b: return 2;
		case 0x1d: return 3;
		case 0x1e: return 1;
		case 0x2a: return 5;
		case 0x2b: return 4;
		case 0x89: return 6;
		case 0x8a: return 7;
		default: return 0;
		}
	};
	auto setIdentity = [](MAm4 &m) {
		for (int c = 0; c < 4; c++) {
			float *col = AP_F4(m.m_Matrix.col[c]);
			for (int k = 0; k < 4; k++) {
				col[k] = c == k ? 1.0f : 0.0f;
			}
		}
	};
	// a damaged-off panel (state >= 1 with no physics object, or flagged invisible) is not drawn
	auto hiddenByDamage = [this](int16 dref) -> bool {
		cDamageSection &ds = this->m_pDSecs->m_DSecs[dref];
		if (!((int32)(uint16)ds.state < 1) && ds.pPhys == nullptr) {
			return true;
		}
		return ((uint16)ds.flags & 1) != 0;
	};
	MAm4 mats[21];
	MAm4 *pmidtrans_array[21];
	MAm4 *matstack[64];   // cFixedStack<MAm4 *, 8> on the PS2
	MAm4 **pNext = matstack;
	int32 option = (int32)this->m_variant;
	cInitLightingSettings InitLightingSettings(this->m_piManager, CAutoPtr_const_IVehicle_int_{(IVehicle *)this}, m4VehicleMatrix);
	bool bothered = InitLightingSettings.Bothered();
	cBatchLinearMorphInstance batch(piViewport, mats, &InitLightingSettings, bothered, nullptr);
	cBatchLinearMorphInstance *pBatch = &batch;

	float t = this->m_30Hztimer + fStepFraction * 0.25f;
	SWheelDrawData wheeldrawdata;
	wheeldrawdata.fFrontWheelAngleY = LinearInterpolate(this->m_previousWheelDrawData.fFrontWheelAngleY, this->m_wheelDrawData.fFrontWheelAngleY, t);
	wheeldrawdata.fFrontWheelAngleX = LinearInterpolate(this->m_previousWheelDrawData.fFrontWheelAngleX, this->m_wheelDrawData.fFrontWheelAngleX, t);
	wheeldrawdata.fRearWheelAngleX = LinearInterpolate(this->m_previousWheelDrawData.fRearWheelAngleX, this->m_wheelDrawData.fRearWheelAngleX, t);
	for (int i = 0; i < 8; i++) {
		wheeldrawdata.fSuspensionCompression[i] = LinearInterpolate(this->m_previousWheelDrawData.fSuspensionCompression[i], this->m_wheelDrawData.fSuspensionCompression[i], t);
	}
	MAm4 *vehicleMat = &mats[20];
	*vehicleMat = m4VehicleMatrix;
	*pNext++ = vehicleMat;
	MAm4 m1, m2;
	setIdentity(m1);
	setIdentity(m2);
	SNewVehicleHierarchyPart *parts = (SNewVehicleHierarchyPart *)(this->m_pHierarchy + 1);

	// ---- moving parts: build their matrices ----
	for (sVisitNode *walker = this->m_pMPVL; walker->part != 0xffffffff; walker++) {
		SNewVehicleHierarchyPart *CPart = &parts[walker->part];
		int32 ref = CPart->m_MovingPartRef;
		MAm4 *dst = &mats[ref];
		if (CPart->m_eType == 2) {
			nDrawVehicleHierarchy__GetWheelTransform(*this, wheeldrawdata, *CPart, *dst, *pNext[-1], m1, m2);
		} else {
			CVehicle__cMovingPartHolder *mp = this->m_pMParts;
			if (mp == nullptr || mp->m_MParts[ref].data.m_bIdentity) {
				dst = pNext[-1];
			} else {
				sData &d = mp->m_MParts[ref].data;
				float frac = d.m_bOverride != d.m_bLastOverride ? 1.0f : fStepFraction;
				if (d.m_bOverride) {
					*dst = DrawLinearInterpolate(d.m_prtrans, d.m_trans, frac);
				} else {
					const float *rp = AP_F4(this->m_pHMParts[ref].m_RotationPos.m_Vector);
					float *m2c3 = AP_F4(m2.m_Matrix.col[3]);
					m2c3[0] = 0.0f - rp[0];
					m2c3[1] = 0.0f - rp[1];
					m2c3[2] = 0.0f - rp[2];
					m2c3[3] = 1.0f;
					MAm4 T = DrawLinearInterpolate(d.m_prtrans, d.m_trans, frac);
					*dst = T.operator*(m2);
					float *c3 = AP_F4(dst->m_Matrix.col[3]);
					c3[0] = c3[0] + rp[0];
					c3[1] = c3[1] + rp[1];
					c3[2] = c3[2] + rp[2];
					c3[3] = 1.0f;
					*dst = pNext[-1]->operator*(*dst);
				}
			}
		}
		*pNext++ = dst;
		pmidtrans_array[CPart->m_MovingPartRef] = dst;
		pNext -= walker->pop;
	}

	// motion-blur substance per axle from the wheel speed
	float speed = this->m_piHandling.m_pPointer->GetFrontWheelSpeed();
	float v = __builtin_fabsf(speed) * 10.185917f * 0.018f;
	uint32 i = 0;
	while (i < 3 && tweak(wblur_set[i]) <= v) {
		i++;
	}
	uint32 blurF = wblur_matts[i];
	speed = this->m_piHandling.m_pPointer->GetRearWheelSpeed();
	v = __builtin_fabsf(speed) * 10.185917f * 0.018f;
	i = 0;
	while (i < 3 && tweak(wblur_set[i]) <= v) {
		i++;
	}
	uint32 blurB = wblur_matts[i];

	// ---- wheels ----
	matstack[0] = vehicleMat;
	pNext = &matstack[1];
	for (sVisitNode *walker = this->m_pWheelsVL; walker->part != 0xffffffff; walker++) {
		SNewVehicleHierarchyPart *part = &parts[walker->part];
		if (part->m_MovingPartRef != -1) {
			*pNext++ = pmidtrans_array[part->m_MovingPartRef];
		}
		int16 dref = part->m_DamagePartRef;
		if (dref != -1 && this->m_pDSecs != nullptr && hiddenByDamage(dref)) {
			pNext -= walker->pop;
			continue;
		}
		if (part->m_eType == 2) {
			int wheel = wheelIndex(part->m_eSubType);
			if (!this->m_damagewheels.damagewheel[wheel].bOff) {
				SBatchedLinearMorphInstance *inst = pBatch->Get();
				inst->fAlpha = 0.0f;
				inst->nTransformIndex = (int)(pNext[-1] - mats);
				inst->eLOD = (ELodType)((uint32)carlod | (VehicleDayNightCycleStubs__ShadowsRequired() ? 0x20u : 0u));
				inst->colour = this->m_Tint;
				inst->fZone2 = 0.0f;
				inst->fZone1 = 0.0f;
				int w2 = wheelIndex(part->m_eSubType);
				inst->whichSubstance = (int)((w2 == 0 || w2 == 2) ? blurF : blurB);
				inst->hModel.handle_m = modelHandle(part->m_ModelHandle) & 0xffff03ff;
				if (part->m_InstancePartRef != -1) {
					inst->nTransformIndex = -1;
					inst->mtxWorldTransform = *pNext[-1];
					inst->mtxWorldTransform = inst->mtxWorldTransform.operator*(this->m_pIParts[part->m_InstancePartRef].m_Trans);
				}
			}
		}
		pNext -= walker->pop;
	}

	// ---- panels ----
	matstack[0] = vehicleMat;
	pNext = &matstack[1];
	for (sVisitNode *walker = this->m_pPanelsVL; walker->part != 0xffffffff; walker++) {
		SNewVehicleHierarchyPart *part = &parts[walker->part];
		if (part->m_MovingPartRef != -1) {
			*pNext++ = pmidtrans_array[part->m_MovingPartRef];
		}
		int16 dref = part->m_DamagePartRef;
		if (dref != -1 && this->m_pDSecs != nullptr && hiddenByDamage(dref)) {
			pNext -= walker->pop;
			continue;
		}
		if (part->m_eType != 1) {
			pNext -= walker->pop;
			continue;
		}
		if ((part->m_PartFlags & 0x2000000) != 0) {
			option = option - 1;
			if (option != -1) {
				continue;   // the PS2 skips the pop here too
			}
		}
		bool glassOK = true;
		VehicleDayNightCycleStubs__ShadowsRequired();   // result unused on the PS2
		SBatchedLinearMorphInstance *inst = pBatch->Get();
		inst->fAlpha = 0.0f;
		inst->nTransformIndex = (int)(pNext[-1] - mats);
		bool shadows = VehicleDayNightCycleStubs__ShadowsRequired();
		inst->fZone1 = 0.0f;
		inst->fZone2 = 0.0f;
		inst->eLOD = (ELodType)((uint32)carlod | (shadows ? 0x20u : 0u));
		inst->whichSubstance = 0;
		inst->colour = this->m_Tint;
		inst->bDisableShininess = this->m_bExploded;
		if (this->m_pDSecs != nullptr && dref != -1) {
			cDamageSection &ds = this->m_pDSecs->m_DSecs[dref];
			uint16 st = part->m_eSubType;
			bool isLight = st > 0x41 && st < 0x46;
			uint32 morph = 0;
			if (!isLight && !((uint16)(st - 0x3d) < 5) && st != 0x2d && st != 0x57 && st != 0x58 && st != 0x59) {
				morph = part->m_PartFlags & 1;
			}
			if (morph != 0) {
				float z = ds.damage[0];
				z = z > 0.0f ? z : 0.0f;
				inst->fZone1 = z < 1.0f ? z : 1.0f;
				z = ds.damage[1];
				z = z > 0.0f ? z : 0.0f;
				inst->fZone2 = z < 1.0f ? z : 1.0f;
			}
			inst->whichSubstance = (int)wind_matts[(uint8)ds.window.state];
			glassOK = (uint8)ds.window.state < 2;
		}
		sCustomCar *chav = this->m_pChav;
		if (chav != nullptr) {
			bool custom = dref != -1 && (chav->panelversion[dref] >> 7) != 0;
			if (custom) {
				const unsigned char *rgb = chav->panelcolour[dref].rgb;
				float *col = AP_F4(inst->colour.m_Vector);
				col[0] = (float)rgb[0] * 0.003921569f;
				col[1] = (float)rgb[1] * 0.003921569f;
				col[2] = (float)rgb[2] * 0.003921569f;
				col[3] = 1.0f;
			}
			if (((this->m_pChav->KitParts >> 0xf) & 1) != 0 && inst->whichSubstance == 0) {
				inst->whichSubstance = 3;
			}
		}
		float avgZone = (inst->fZone1 + inst->fZone2) * 0.5f;
		inst->hModel.handle_m = modelHandle(part->m_ModelHandle) & 0xffff03ff;
		if (part->m_InstancePartRef != -1) {
			inst->nTransformIndex = -1;
			inst->mtxWorldTransform = *pNext[-1];
			inst->mtxWorldTransform = inst->mtxWorldTransform.operator*(this->m_pIParts[part->m_InstancePartRef].m_Trans);
		}
		if (this->m_pBulletHoleMgr != nullptr) {
			SLitLinearMorphInstances &lit = pBatch->GetLitInstances();
			sPassLightsAround pass;
			pass.ambColour = lit.ambColour;
			pass.light = lit.light;
			pass.eConfig = lit.eConfig;
			MAm4 *mtx = inst->nTransformIndex == -1 ? &inst->mtxWorldTransform : pNext[-1];
			bool glass = avgZone <= 0.5f ? glassOK : false;
			bool lighting = InitLightingSettings.Bothered();
			sBulletHolder *mgr = this->m_pBulletHoleMgr;
			for (int k = 0; k < 8; k++) {
				cQuadDecalBucket *b = mgr->m_pBulletModels[dref][0][k];
				if (b != nullptr) {
					b->Draw(piViewport, *mtx, &pass, lighting, false, 0);
				}
			}
			for (int k = 0; k < 8; k++) {
				if (!glass) {
					continue;
				}
				cQuadDecalBucket *b = mgr->m_pBulletModels[dref][1][k];
				if (b != nullptr) {
					b->Draw(piViewport, *mtx, &pass, lighting, false, 0);
				}
			}
		}
		pNext -= walker->pop;
	}
	pBatch->Switch(false);

	// ---- lamps ----
	option = (int32)this->m_variant;
	bool anyLit = false;
	for (int k = 0; k < 20; k++) {
		if (this->m_Lamps[k].bItsOn && !this->m_Lamps[k].bBroke) {
			anyLit = true;
			break;
		}
	}
	if (!anyLit) {
		return;
	}
	sGhostInstance ghosts[8];
	uint32 numghosts = 0;
	float lampcam[4] = {0.0f, 0.0f, 0.0f, 0.0f};
	if (VehicleDayNightCycleStubs__LampBlursRequired()) {
		uint32 skip;
		if (!(LodMeasure <= 0.2546479f)) {
			skip = 0;
		} else if (!(LodMeasure <= 0.19098593f)) {
			skip = 1;
		} else if (!(LodMeasure <= 0.12732396f)) {
			skip = 2;
		} else if (!(0.09549297f < LodMeasure)) {
			skip = 4;
		} else {
			skip = 3;
		}
		numghosts = this->m_LampTrail.Draw(ghosts, skip);
		MAm4 Mcam = ((CPS2Viewport *)piViewport.m_pPointer)->GetCameraToWorldTransform();
		float cz[4];
		memcpy(cz, AP_F4(Mcam.m_Matrix.col[2]), sizeof(cz));
		cz[3] = 0.0f;
		MAm4 MI;
		MI.invertRotateTranslate(m4VehicleMatrix);
		const float *c0 = AP_F4(MI.m_Matrix.col[0]), *c1 = AP_F4(MI.m_Matrix.col[1]);
		const float *c2 = AP_F4(MI.m_Matrix.col[2]), *c3 = AP_F4(MI.m_Matrix.col[3]);
		for (int k = 0; k < 4; k++) {
			lampcam[k] = c0[k] * cz[0] + c1[k] * cz[1] + c2[k] * cz[2] + c3[k] * cz[3];
		}
		for (uint32 g = 0; g < numghosts; g++) {
			ghosts[g].mtx = Mcam.operator*(ghosts[g].mtx);
		}
	}
	matstack[0] = vehicleMat;
	pNext = &matstack[1];
	sVisitNode *walker = this->m_pLampsVL;
	sLampState *state = this->m_Lamps;
	while (walker->part != 0xffffffff && state < this->m_Lamps + 20) {
		SNewVehicleHierarchyPart *lp = &parts[walker->part];
		do {
			if (lp->m_MovingPartRef != -1) {
				*pNext++ = pmidtrans_array[lp->m_MovingPartRef];
			}
			int16 dref = lp->m_DamagePartRef;
			if (dref != -1 && this->m_pDSecs != nullptr && hiddenByDamage(dref)) {
				pNext -= walker->pop;
				break;
			}
			if (lp->m_eType != 8) {
				pNext -= walker->pop;
				break;
			}
			if ((lp->m_PartFlags & 0x2000000) != 0) {
				option = option - 1;
				if (option != -1) {
					break;   // no pop, as on the PS2
				}
			}
			if (!(state->bItsOn && !state->bBroke)) {
				state->iFramesOn = 0;
				pNext -= walker->pop;
				break;
			}
			SBatchedLinearMorphInstance *inst = pBatch->Get();
			inst->eLOD = (ELodType)0x102;
			inst->fAlpha = 1.0f;
			inst->fZone1 = 0.0f;
			inst->nTransformIndex = (int)(pNext[-1] - mats);
			inst->fZone2 = 0.0f;
			inst->colour = this->m_Tint;
			inst->hModel.handle_m = modelHandle(lp->m_ModelHandle);
			if (lp->m_InstancePartRef != -1) {
				inst->nTransformIndex = -1;
				inst->mtxWorldTransform = *pNext[-1];
				inst->mtxWorldTransform = inst->mtxWorldTransform.operator*(this->m_pIParts[lp->m_InstancePartRef].m_Trans);
			}
			if (!(state->alpha == 1.0f)) {
				inst->fAlpha = state->alpha;
				inst->eLOD = (ELodType)((uint32)inst->eLOD | 0x80);
			}
			uint16 st = lp->m_eSubType;
			if (st >= 0x50 && st < 0x54) {
				float tm = this->m_LightFlashTimer;
				float a;
				if ((uint16)(st - 0x50) < 2) {
					a = 1.0f < tm ? 2.0f - tm : tm;
				} else if ((uint16)(st - 0x52) < 2) {
					a = 1.0f < tm ? tm - 1.0f : 1.0f - tm;
				} else {
					a = 1.0f;
				}
				inst->fAlpha = a;
				inst->eLOD = (ELodType)((uint32)inst->eLOD | 0x80);
			}
			if (VehicleDayNightCycleStubs__LampBlursRequired() && state->bCanBlur) {
				bool draw = true;
				switch (lp->m_eSubType) {
				case 9: case 50: case 51: case 70: case 71:
					draw = !(lampcam[2] <= 0.25881904f);
					break;
				case 10: case 11: case 12: case 13: case 46: case 47: case 48: case 49: case 78: case 79:
					draw = !(-0.25881904f <= lampcam[2]);
					break;
				default:
					break;
				}
				if (draw) {
					SBatchedLinearMorphInstance blur = *inst;
					blur.nTransformIndex = -1;
					SBatchedLinearMorphInstance ghost = blur;
					MAm4 *itrans = lp->m_InstancePartRef != -1 ? &this->m_pIParts[lp->m_InstancePartRef].m_Trans : nullptr;
					ghost.eLOD = (ELodType)((uint32)ghost.eLOD | 0x80);
					float alpha = state->alpha;
					int32 frames = state->iFramesOn;
					int32 n = 0;
					if (numghosts != 0 && frames > 0) {
						uint32 g = 0;
						do {
							frames -= (int32)ghosts[g].key;
							g++;
							n++;
						} while (g < numghosts && frames > 0);
					}
					float step = 0.375f;
					if (n > 0) {
						step = 0.375f / (float)(n + 1);
					}
					frames = state->iFramesOn;
					if (numghosts != 0 && frames > 0) {
						uint32 g = 0;
						do {
							ghost.mtxWorldTransform = ghosts[g].mtx;
							if (itrans != nullptr) {
								ghost.mtxWorldTransform = ghost.mtxWorldTransform.operator*(*itrans);
							}
							uint32 k = g + 1;
							float a = 0.375f - (float)k * step;
							a = a > 0.0f ? a : 0.0f;
							ghost.fAlpha = alpha * a;
							pBatch->operator()(ghost);
							frames -= (int32)ghosts[g].key;
							g = k;
						} while (g < numghosts && frames > 0);
					}
					state->iFramesOn = state->iFramesOn + 1;
				}
			}
			pNext -= walker->pop;
		} while (false);
		bool wasLamp = lp->m_eType == 8;
		walker++;
		if (wasLamp) {
			state++;
		}
	}
}

// 0x2ecff0 IVehicle::Draw__C8CVehicleGQ27hamstert8CAutoPtr2Z14IViewport_DrawZi.0::sDrawShadowOnly::DrawShadowOnly
void IVehicle__Draw__C8CVehicleGQ27hamstert8CAutoPtr2Z14IViewport_DrawZi_0__sDrawShadowOnly__DrawShadowOnly(struct CVehicle *pthis, struct MAm4 &m4VehicleMatrix, struct CAutoPtr_IViewport_Draw_int_ piViewport) {
	SLinearMorphInstance inst;
	inst.mtxWorldTransform = m4VehicleMatrix;
	SNewVehicleHierarchyPart *parts = (SNewVehicleHierarchyPart *)(pthis->m_pHierarchy + 1);
	inst.colour = pthis->m_Tint;
	inst.hModel.handle_m = 0xcccccccc;
	inst.roomMask = 1;
	inst.fZone2 = 0.0f;
	inst.eLOD = (ELodType)(LT_NOVISIBILITYTEST | LT_SHADOW);
	inst.whichSubstance = 0;
	inst.distanceFromCamera = 0.0f;
	inst.bDisableShininess = false;
	inst.fAlpha = 0.0f;
	inst.fZone1 = 0.0f;
	sVisitNode *node = pthis->m_pPanelsVL;
	if (node->part == 0xffffffffu) {
		return;
	}
	do {
		SNewVehicleHierarchyPart *part = parts + node->part;
		if ((uint)(part->m_eSubType - 0x25) < 3) {
			ushort modelHandle = part->m_ModelHandle;
			CVehicleSpecification *spec = (CVehicleSpecification *)pthis->GetSpecification().m_pPointer;
			uint type = (uint)spec->GetVehicleType();
			inst.hModel.handle_m = (((type & 0xfff) * 0x7c + 0x2001 + ((type >> 0xc) & 0xf)) << 16) | (modelHandle & 0x3ff);
			((CPS2Viewport *)piViewport.m_pPointer)->AddLinearMorphInstance(&inst);
		}
		node = node + 1;
	} while (node->part != 0xffffffffu);
}

// 0x2ed160 IVehicle::Draw__C8CVehicleGQ27hamstert8CAutoPtr2Z14IViewport_DrawZi.1::sGetCarShadowPlane::GetCarShadowPlane
bool IVehicle__Draw__C8CVehicleGQ27hamstert8CAutoPtr2Z14IViewport_DrawZi_1__sGetCarShadowPlane__GetCarShadowPlane(struct CAutoPtr_const_IQueryHandling_int_ piHandling, struct MAm4 &m4VehicleMatrix, struct MAm4 &frameout, bool isbike, float vwidth, float ffrac, bool isplayer) {
	// Rewritten from the asm (0x2ed160).
	MAm4 frames[8];
	bool valid[8];
	((IQueryHandling *)piHandling.m_pPointer)->GetAllWheelContactFrames(frames, valid, ffrac, isplayer);
	float *out0 = AP_F4(frameout.m_Matrix.col[0]);
	float *out1 = AP_F4(frameout.m_Matrix.col[1]);
	float *out2 = AP_F4(frameout.m_Matrix.col[2]);
	float *out3 = AP_F4(frameout.m_Matrix.col[3]);
	auto dot4 = [](const float *a, const float *b) -> float {
		return ((a[0] * b[0] + a[1] * b[1]) + a[2] * b[2]) + a[3] * b[3];
	};
	if (valid[0] && valid[2] && valid[3] && valid[1]) {
		float *p0 = AP_F4(frames[0].m_Matrix.col[3]);
		float *p1 = AP_F4(frames[1].m_Matrix.col[3]);
		float *p2 = AP_F4(frames[2].m_Matrix.col[3]);
		float *p3 = AP_F4(frames[3].m_Matrix.col[3]);
		float a[4], b[4], c[4], up[4];
		for (int i = 0; i < 4; i++) {
			a[i] = p1[i] - p3[i];
			b[i] = p2[i] - p3[i];
		}
		float ia = 1.0f / sqrtf(dot4(a, a));
		float ib = 1.0f / sqrtf(dot4(b, b));
		for (int i = 0; i < 4; i++) {
			a[i] = a[i] * ia;
			b[i] = b[i] * ib;
			c[i] = (((p0[i] + p2[i]) + p3[i]) + p1[i]) * 0.25f;
		}
		up[0] = a[1] * b[2] - b[1] * a[2];
		up[1] = a[2] * b[0] - b[2] * a[0];
		up[2] = a[0] * b[1] - b[0] * a[1];
		up[3] = 0.0f;
		c[3] = 1.0f;
		for (int i = 0; i < 4; i++) {
			out3[i] = c[i];
			out1[i] = up[i];
			out0[i] = a[i];
			out2[i] = b[i];
		}
		return true;
	}
	if (!valid[2] || !valid[3]) {
		return false;
	}
	float *f0 = AP_F4(frames[3].m_Matrix.col[0]);
	float *f1 = AP_F4(frames[3].m_Matrix.col[1]);
	float *f2 = AP_F4(frames[3].m_Matrix.col[2]);
	float *f3 = AP_F4(frames[3].m_Matrix.col[3]);
	if (!(0.5f < fabsf(dot4(AP_F4(m4VehicleMatrix.m_Matrix.col[1]), f2)))) {
		return false;
	}
	float *q2 = AP_F4(frames[2].m_Matrix.col[3]);
	float diff[4];
	for (int i = 0; i < 4; i++) {
		diff[i] = q2[i] - f3[i];
	}
	diff[3] = 0.0f;
	float len = sqrtf(dot4(diff, diff));
	float n1[4];
	for (int i = 0; i < 3; i++) {
		n1[i] = 0.0f - f2[i];
	}
	n1[3] = (1.0f - f2[3]) - 1.0f;
	float c3[4];
	for (int i = 0; i < 4; i++) {
		out1[i] = n1[i];
		c3[i] = f3[i] + (f0[i] * len) * 0.5f;
	}
	for (int i = 0; i < 4; i++) {
		out0[i] = f1[i];
		out2[i] = f0[i];
	}
	if (!isbike) {
		float w = vwidth * 0.5f;
		for (int i = 0; i < 4; i++) {
			c3[i] = c3[i] + f1[i] * w;
		}
	}
	for (int i = 0; i < 4; i++) {
		out3[i] = c3[i];
	}
	return true;
}

// 0x2ed3b0 CVehicle::Draw
void CVehicle::Draw(struct CAutoPtr_IViewport_Draw_int_ piViewport) {
	// Hand-written from the asm (0x2ed3b0).
	static const int32 vehicle_lod_dists[4] = {227, 228, 229, 230};   // .rodata 0x44cc70 (eVPropID)
	static const int32 vehicle_lods[4] = {2, 4, 8, 1};                // .rodata 0x44cc80 (ELodType)
	auto mulv = [](MAm4 &m, const float v[4], float out[4]) {
		const float *c0 = AP_F4(m.m_Matrix.col[0]), *c1 = AP_F4(m.m_Matrix.col[1]);
		const float *c2 = AP_F4(m.m_Matrix.col[2]), *c3 = AP_F4(m.m_Matrix.col[3]);
		for (int k = 0; k < 4; k++) {
			out[k] = c0[k] * v[0] + c1[k] * v[1] + c2[k] * v[2] + c3[k] * v[3];
		}
	};
	auto lampLit = [this](int32 idx) -> bool {
		sLampState *s = this->m_Lamps + idx;   // idx may be -1 on the PS2 too (no check there)
		return s->bItsOn && !s->bBroke;
	};
	auto modelHandle = [this](uint16 h) -> uint32 {
		uint32 t = (uint32)((CVehicleSpecification *)this->GetSpecification().m_pPointer)->GetVehicleType();
		return (((t & 0xfff) * 0x7c + 0x2001 + ((t >> 0xc) & 0xf)) << 0x10) | (h & 0x3ff);
	};
	auto tweak = [this](int32 idx) -> float {
		float f;
		memcpy(&f, &this->m_pParams->m_TweakVals[idx].data, 4);
		return f;
	};
	auto flash = [this](uint16 st) -> float {
		float tm = this->m_LightFlashTimer;
		if ((uint16)(st - 0x50) < 2) {
			return 1.0f < tm ? 2.0f - tm : tm;
		}
		if ((uint16)(st - 0x52) < 2) {
			return 1.0f < tm ? tm - 1.0f : 1.0f - tm;
		}
		return 1.0f;
	};
	CVehicleSpecification *spec = (CVehicleSpecification *)this->m_piSpecification.m_pPointer;
	CPS2Viewport *vp = (CPS2Viewport *)piViewport.m_pPointer;
	CAutoPtr_IViewport_int_ piVP = {(CViewport *)(void *)piViewport.m_pPointer};
	CAutoPtr_const_IVehicleSpecification_int_ piSpec = {(IVehicleSpecification *)this->m_piSpecification.m_pPointer};

	if (((uint32)this->m_LodDrawn & 6) == 0) {
		// lamp trail reset (inlined cCameraSpaceInstanceTrail / cFixedQueue code)
		int32 n = this->m_LampTrail.m_trail.m_size;
		this->m_LampTrail.m_Radius = 0.25f;
		this->m_LampTrail.m_Length = 1.0f;
		if (n > 0) {
			int32 a = this->m_LampTrail.m_trail.m_size;
			int32 b = this->m_LampTrail.m_dtrail.m_size;
			do {
				a = a - 1;
				b = b - 1;
			} while (a > 0);
			this->m_LampTrail.m_trail.m_size = a;
			this->m_LampTrail.m_dtrail.m_size = b;
		}
	}
	this->m_LodDrawn = (ELodType)0;
	float t;
	memcpy(&t, (const void *)_7hamster_g_aSingletons[0x25], 4);
	MAm4 m4VehicleMatrix = this->m_piQueryHandling.m_pPointer->GetMatrix(t);
	this->CorrectVehicleOrigin(m4VehicleMatrix);
	this->m_piHandling.m_pPointer->Draw(piViewport, m4VehicleMatrix);
	if (this->m_eLodHint == ELodHint_DrawTimeUpdatesOnly) {
		return;
	}

	// ---- headlight beams ----
	if (!this->m_bExploded && VehicleDayNightCycleStubs__HeadlightBeamsRequired() && !garage_store__InGarageMode()) {
		int hl[2];
		spec->GetHeadlights(hl);
		sLampInfo *lamps = spec->GetLampInfo();
		if (this->m_RenderingPri == 1) {
			MAm4 rx;
			rx.setXRotation(0.1308997f);
			SAntiShadowConeInstance cone;
			cone.mtxObjectToWorld = m4VehicleMatrix.operator*(rx);
			cone.angle = headlightConeAngle_g;
			cone.length = headlightConeLength_g;
			for (int k = 0; k < 2; k++) {
				if (hl[k] != -1 && lampLit(hl[k])) {
					mulv(m4VehicleMatrix, AP_F4(lamps[hl[k]].info.pos.m_Vector), AP_F4(cone.mtxObjectToWorld.m_Matrix.col[3]));
					vp->AddAntiShadowConeInstance(&cone);
				}
			}
		}
		if (this->m_RenderingPri == 1) {
			bool l = lampLit(hl[0]);
			bool r = lampLit(hl[1]);
			MiscVehicleStuff__DrawPS2RTQuadHeadLights(piVP, m4VehicleMatrix, piSpec, l, r);
		} else {
			bool l = lampLit(hl[0]);
			bool r = lampLit(hl[1]);
			MiscVehicleStuff__DrawFakeHeadlightBeams(piVP, m4VehicleMatrix, piSpec, l, r);
		}
	}
	if (this->m_eLodHint == ELodHint_DontDraw) {
		return;
	}
	if (this->m_eLodHint == ELodHint_DrawShadowOnly) {
		if (VehicleDayNightCycleStubs__ShadowsRequired()) {
			IVehicle__Draw__C8CVehicleGQ27hamstert8CAutoPtr2Z14IViewport_DrawZi_0__sDrawShadowOnly__DrawShadowOnly(this, m4VehicleMatrix, piViewport);
		}
		return;
	}

	// ---- culling ----
	bool drawShadowWhenCulled = false;
	MAm4 &Mcam = vp->GetCameraToWorldTransform();
	float d[4];
	{
		const float *a = AP_F4(m4VehicleMatrix.m_Matrix.col[3]);
		const float *b = AP_F4(Mcam.m_Matrix.col[3]);
		for (int k = 0; k < 4; k++) {
			d[k] = a[k] - b[k];
		}
	}
	float fov = vp->GetFOV();
	d[3] = 0.0f;
	float dist2 = d[0] * d[0] + d[1] * d[1] + d[2] * d[2] + d[3] * d[3];
	float radius = this->m_piOverride.m_pPointer->GetBoundingRadius() * 1.25f;
	auto camDot = [&]() -> float {
		const float *c2 = AP_F4(Mcam.m_Matrix.col[2]);
		return d[0] * c2[0] + d[1] * c2[1] + d[2] * c2[2] + d[3] * c2[3];
	};
	bool culled = false;
	if (VehicleDayNightCycleStubs__ShadowsRequired()) {
		if (dist2 < radius * radius * 16.0f) {
			drawShadowWhenCulled = true;
		} else {
			float dot = camDot();
			float c = vu0_cos(fov * 0.75f);   // vcallms 0x530
			drawShadowWhenCulled = dot < -c;
		}
	}
	if (radius * radius * 4.0f < dist2 && fov < 3.1415927f) {
		float half = fov * 0.5f;
		float s = maSin(half);
		float tn = s / maCos(half);
		float dz = -camDot();
		float r = (dz * tn + radius) * 1.4142135f;
		if (r * r < dist2 - dz * dz) {
			culled = true;
		}
	}
	if (!culled && !spec->VehicleBBoxMayBeFromTheWrongCollisionShape()) {
		MAv4 v4hack;
		bool hack = this->m_piOverride.m_pPointer->GetBoundingBoxHack(v4hack);
		MAv4 box[8];
		const float *h = AP_F4(v4hack.m_Vector);
		for (int k = 0; k < 8; k++) {
			box[k] = spec->m_bbox[k];
			float *b = AP_F4(box[k].m_Vector);
			if (hack) {
				for (int c = 0; c < 3; c++) {
					b[c] = b[c] < 0.0f ? b[c] - h[c] : b[c] + h[c];
				}
			}
			float in[4] = {b[0], b[1], b[2], b[3]};
			mulv(m4VehicleMatrix, in, b);
		}
		uint32 roomMask = ((CIVehicleManager *)this->m_piManager.m_pPointer)->GetVehicleZoneMask(CAutoPtr_const_IVehicle_int_{(IVehicle *)this}, m4VehicleMatrix);
		if (!vp->IsBoxVisible(box, true, true, roomMask)) {
			culled = true;
		}
	}
	if (culled) {
		if (drawShadowWhenCulled) {
			IVehicle__Draw__C8CVehicleGQ27hamstert8CAutoPtr2Z14IViewport_DrawZi_0__sDrawShadowOnly__DrawShadowOnly(this, m4VehicleMatrix, piViewport);
		}
		return;
	}

	// ---- LOD ----
	float lodMeasure;
	if (fov == 0.0f || dist2 == 0.0f) {
		lodMeasure = 100000.0f;
	} else {
		lodMeasure = radius / (__builtin_sqrtf(dist2) * fov);
	}
	int i = 0;
	while (lodMeasure < 3.0f / (tweak(vehicle_lod_dists[i]) * 1.5707964f)) {
		if (i == 3) {
			break;
		}
		i++;
	}
	if (this->m_eLodHint == ELodHint_PanelDrawingLodsOnly && !(i < 2)) {
		i = 1;
	}
	uint32 lod = (uint32)vehicle_lods[i];
	if (this->m_eLodHint == ELodHint_AlwaysHigh) {
		lod = 2;
	}
	if (this->m_eLodHint == ELodHint_AlwaysLow) {
		lod = 1;
	}
	if (lod == 2 && !((CIVehicleManager *)_7hamster_g_aSingletons[0xc4])->GetHighDetailDrawPermission()) {
		lod = 4;
	}
	this->m_LodDrawn = (ELodType)lod;

	// ---- headlight flares ----
	CIFlareManager *flares = ((CISFXServer *)this->m_piSFXServer.m_pPointer)->GetFlareManager().m_pPointer;
	if (VehicleDayNightCycleStubs__HeadlightFlaresRequired() && !this->m_bExploded) {
		MAv4 colour = ((CLifeEnvironment *)_7hamster_g_aSingletons[0xaf])->GetHeadlightFlareColour();
		int hl[2];
		spec->GetHeadlights(hl);
		sLampInfo *lamps = spec->GetLampInfo();
		for (int k = 0; k < 2; k++) {
			if (hl[k] == -1 || (k == 1 && hl[1] == hl[0])) {
				if (k == 0) {
					continue;
				}
				break;
			}
			if (!lampLit(hl[k])) {
				continue;
			}
			AP_F4(colour.m_Vector)[3] = this->m_Lamps[hl[k]].alpha;
			MAv4 v1, v2;
			mulv(m4VehicleMatrix, AP_F4(lamps[hl[k]].info.pos.m_Vector), AP_F4(v1.m_Vector));
			memcpy(AP_F4(v2.m_Vector), AP_F4(m4VehicleMatrix.m_Matrix.col[2]), 16);
			flares->AddDirectionalFlare(v1, v2, 1.5f, 0.5f, colour);
		}
	}

	// ---- siren flares ----
	SNewVehicleHierarchyPart *parts = (SNewVehicleHierarchyPart *)(this->m_pHierarchy + 1);
	if (spec->VehicleHasSirenLights()) {
		sVisitNode *walker = this->m_pLampsVL;
		sLampState *state = this->m_Lamps;
		while (walker->part != 0xffffffff && state < this->m_Lamps + 20) {
			SNewVehicleHierarchyPart *lp = &parts[walker->part];
			uint16 st = lp->m_eSubType;
			if (lp->m_eType == 8 && st >= 0x50 && st < 0x54 && lp->m_MarkerPointRef != -1 && state->bItsOn && !state->bBroke) {
				MAv4 pos;
				mulv(m4VehicleMatrix, AP_F4(this->m_pMarkers[lp->m_MarkerPointRef].m_Pos.m_Vector), AP_F4(pos.m_Vector));
				MAv4 colour = spec->GetSirenColour((ePartSubType)lp->m_eSubType);
				float fade = flash(lp->m_eSubType);
				float flashbright = tweak(0x122);
				float size1 = tweak(0x11f);
				float size2 = tweak(0x120);
				float size3 = tweak(0x121);
				if (spec->VehicleHas2in1SirenLights()) {
					MAv4 p2 = this->m_pMarkers[lp->m_MarkerPointRef].m_Pos;
					float *p2f = AP_F4(p2.m_Vector);
					p2f[0] = lp->m_eSubType == 0x50 ? p2f[0] + -0.2f : p2f[0] + 0.2f;
					MAv4 pos2;
					mulv(m4VehicleMatrix, p2f, AP_F4(pos2.m_Vector));
					MAv4 colour2 = spec->GetSirenColour((ePartSubType)0x51);
					flares->CreateSirenFlashFlare(pos, pos2, colour, colour2, fade, size1, size2, size3, flashbright, true);
				} else {
					MAv4 pos2 = {}, colour2 = {};   // uninitialised stack on the PS2 (unused when !b2in1lights)
					flares->CreateSirenFlashFlare(pos, pos2, colour, colour2, fade, size1, size2, size3, flashbright, false);
				}
			}
			bool wasLamp = lp->m_eType == 8;
			walker++;
			if (wasLamp) {
				state++;
			}
		}
	}

	// ---- shadow ----
	if (lod == 2 || lod == 4) {
		if (this->m_bDrawVirtualShadow) {
			MiscVehicleStuff__DrawFakeShadow(m4VehicleMatrix, piSpec, true);
		} else {
			MAm4 frame;
			for (int c = 0; c < 4; c++) {
				float *col = AP_F4(frame.m_Matrix.col[c]);
				for (int k = 0; k < 4; k++) {
					col[k] = c == k ? 1.0f : 0.0f;
				}
			}
			bool isbike = spec->GetHandlingType() == (EFactoryType)0x13e;
			CAutoPtr_const_IQueryHandling_int_ qh = {(IQueryHandling *)this->m_piQueryHandling.m_pPointer};
			if (IVehicle__Draw__C8CVehicleGQ27hamstert8CAutoPtr2Z14IViewport_DrawZi_1__sGetCarShadowPlane__GetCarShadowPlane(qh, m4VehicleMatrix, frame, isbike, spec->m_Bounds[0], t, this->m_RenderingPri == 1)) {
				const float *mp = AP_F4(m4VehicleMatrix.m_Matrix.col[3]);
				const float *fp = AP_F4(frame.m_Matrix.col[3]);
				const float *fy = AP_F4(frame.m_Matrix.col[1]);
				float dd = (mp[0] - fp[0]) * fy[0] + (mp[1] - fp[1]) * fy[1] + (mp[2] - fp[2]) * fy[2] + (mp[3] - fp[3]) * fy[3];
				sBlobShadow blob;
				blob.axis[0].m_Vector = frame.m_Matrix.col[0];
				blob.axis[1].m_Vector = frame.m_Matrix.col[1];
				blob.axis[2].m_Vector = frame.m_Matrix.col[2];
				float *pt = AP_F4(blob.point.m_Vector);
				for (int k = 0; k < 4; k++) {
					pt[k] = mp[k] - fy[k] * dd;
				}
				pt[1] = pt[1] + 0.1f;
				blob.iscarshadow = true;
				blob.hwidth = spec->m_Bounds[0] * 0.65625f;
				blob.fade = 0.5f;
				blob.hlength = spec->m_Bounds[2] * 0.525f;
				((CISFXServer *)this->m_piSFXServer.m_pPointer)->AddBlobShadow(blob);
			}
		}
	}

	if (lod != 8 && lod != 1) {
		// ---- full detail ----
		if (VehicleDayNightCycleStubs__LampBlursRequired()) {
			MAm4 Icam;
			Icam.invertRotateTranslate(vp->GetCameraToWorldTransform());
			this->m_LampTrail.Push(m4VehicleMatrix, Icam, fov);
		}
		VehicleDayNightCycleStubs__ShadowsRequired();   // result unused on the PS2
		ELodType carlod = (ELodType)(lod | 0x100);
		bool hier = this->m_pDSecs != nullptr || this->m_pMParts != nullptr || this->m_damagewheels.Touched() || this->m_pChav != nullptr;
		if (hier) {
			this->DrawVehicleHierarchy(m4VehicleMatrix, carlod, t, piViewport, lodMeasure);
		} else {
			this->DrawVehicleHierarchyLite(m4VehicleMatrix, carlod, t, piViewport, lodMeasure);
		}
		return;
	}

	// ---- low detail: one LOD model (or the loose panels of a wreck) ----
	SLitLinearMorphInstance inst;
	inst.mtxWorldTransform = m4VehicleMatrix;
	inst.colour = this->m_Tint;
	inst.hModel.handle_m = 0xcccccccc;
	inst.fZone2 = 0.0f;
	inst.eLOD = (ELodType)(lod | 0x100);
	inst.whichSubstance = 0;
	inst.roomMask = 1;
	inst.distanceFromCamera = 0.0f;
	inst.bDisableShininess = false;
	inst.fAlpha = 0.0f;
	inst.fZone1 = 0.0f;
	bool lit = VehicleDayNightCycleStubs__LitInstancesRequired();
	if (lit) {
		((CIVehicleManager *)this->m_piManager.m_pPointer)->GetVehicleLighting(CAutoPtr_const_IVehicle_int_{(IVehicle *)this}, m4VehicleMatrix, inst.eConfig, inst.ambColour, inst.light);
	}
	if (this->m_bExploded) {
		inst.bDisableShininess = true;
		inst.eLOD = (ELodType)0x104;
	}
	VehicleDayNightCycleStubs__ShadowsRequired();   // result unused on the PS2
	auto add = [&]() {
		if (lit) {
			vp->AddLinearMorphInstance(&inst);
		} else {
			vp->AddLinearMorphInstance((SLinearMorphInstance *)&inst);
		}
	};
	if (this->m_bExploded && !this->m_bChassisBroken) {
		for (sVisitNode *walker = this->m_pPanelsVL; walker->part != 0xffffffff; walker++) {
			SNewVehicleHierarchyPart *p = &parts[walker->part];
			if ((uint16)(p->m_eSubType - 0x25) < 3) {
				inst.hModel.handle_m = modelHandle(p->m_ModelHandle) & 0xffff03ff;
				add();
			}
		}
	} else {
		inst.hModel.handle_m = spec->m_LODhandle.handle_m;
		add();
	}
	if (lod != 8 && !spec->VehicleHasSirenLights()) {
		return;
	}
	sVisitNode *walker = this->m_pLampsVL;
	sLampState *state = this->m_Lamps;
	while (walker->part != 0xffffffff && state < this->m_Lamps + 20) {
		SNewVehicleHierarchyPart *lp = &parts[walker->part];
		if (lp->m_eType == 8 && state->bItsOn && !state->bBroke) {
			inst.eLOD = (ELodType)0x102;
			inst.hModel.handle_m = modelHandle(lp->m_ModelHandle) & 0xffff03ff;
			if (!(state->alpha == 1.0f)) {
				inst.fAlpha = state->alpha;
				inst.eLOD = (ELodType)((uint32)inst.eLOD | 0x80);
			}
			uint16 st = lp->m_eSubType;
			if (st >= 0x50 && st < 0x54) {
				inst.fAlpha = flash(st);
				inst.eLOD = (ELodType)((uint32)inst.eLOD | 0x80);
			}
			add();
		}
		bool wasLamp = lp->m_eType == 8;
		walker++;
		if (wasLamp) {
			state++;
		}
	}
}

// 0x2ee7d8 CVehicle::SaveCreationData
void CVehicle::SaveCreationData(void *pBuffer, unsigned int nSize, uint32 flags) {
	sVehicleDataHeader *header = (sVehicleDataHeader *)pBuffer;
	bool withHandling = ((flags ^ 1) & 1) != 0;
	header->version = 4;
	header->size = 0xc;
	header->vehicleoffset = 0xffff;
	header->mainphysicsoffset = 0xffff;
	header->hasMEextradata = 0;
	header->hasVelPhysics = 0;
	header->pad32 = 0;
	header->handlingoffset = 0xc;
	if (withHandling) {
		header->vehicleoffset = (uint16)(this->m_piHandling.m_pPointer->GetCreationDataSize() + 0xc);
	} else {
		header->vehicleoffset = 0xc;
	}
	void *pData = (uint8 *)pBuffer + 0xc;
	if (!withHandling) {
		header->handlingoffset = 0xffff;
		header->mainphysicsoffset = 0xffff;
	} else {
		this->m_piHandling.m_pPointer->SaveCreationData(pData, *header);
		pData = (uint8 *)pData + this->m_piHandling.m_pPointer->GetCreationDataSize();
		header->mainphysicsoffset = (uint16)(header->mainphysicsoffset + header->handlingoffset);
	}
	this->SaveCreationDataInternal(pData);
}

// 0x2ee910 CVehicle::SaveCreationDataInternal
void CVehicle::SaveCreationDataInternal(void *pData) {
	sCVehicleCreationData base;
	sCVehicleCreationDamage damage;
	sCVehicleCreationBullets bullets;
	damage.version = 3;
	damage.size = 0x28;
	bullets.version = 2;
	bullets.size = 0x18;
	base.version = 7;
	base.size = 0x1c;
	base.isblownup = 0;
	base.useRGBtint = 0;
	base.tint = 0;
	base.hasbullets = 0;
	base.hasdamage = 0;
	base.pad16 = 0;
	base.RGBtint[0] = 1.0f;
	base.isoft = 1.0f;
	base.dbar = 0.0f;
	base.bdbar = 0.0f;
	base.RGBtint[2] = 1.0f;
	base.RGBtint[1] = 1.0f;
	damage.pad16 = 0;
	damage.damage[1][1] = 0.0f;
	damage.damage[1][0] = 0.0f;
	damage.damage[0][1] = 0.0f;
	damage.damage[0][0] = 0.0f;
	damage.shotwheel = 0;
	damage.detachwheel = 0;
	damage.detach = 0;
	damage.cdamage = 0.0f;
	damage.window[1] = 0;
	damage.window[0] = 0;
	bullets.pad16 = 0;
	for (int i = 19; i >= 0; i--) {
		bullets.holes[i] = 0;
	}
	base.Fill(this, damage, bullets);
	bool hasDamage = base.hasdamage != 0;
	bool hasBullets = base.hasbullets != 0;
	base.useRGBtint = (this->m_TintIdx == -1) ? 1 : 0;
	base.RGBtint[0] = AP_F4(this->m_Tint.m_Vector)[0];
	base.RGBtint[1] = AP_F4(this->m_Tint.m_Vector)[1];
	base.RGBtint[2] = AP_F4(this->m_Tint.m_Vector)[2];
	base.tint = (this->m_TintIdx != -1) ? ((uint)(uint8_t)this->m_TintIdx & 0xf) : 0;
	base.isoft = this->m_ISoft;
	base.dbar = this->m_IDBar;
	base.bdbar = this->m_BDBar;
	/* pData is a serialised blob: base, then the optional damage and bullet sections */
	uint8_t *out = (uint8_t *)pData;
	memcpy(out, &base, 0x1c);
	out += 0x1c;
	if (hasDamage) {
		memcpy(out, &damage, 0x28);
		out += 0x28;
	}
	if (hasBullets) {
		memcpy(out, &bullets, 0x18);
	}
}

// 0x2eebe0 CVehicle::RetrieveHierarchyData
void CVehicle::RetrieveHierarchyData() {
  CVehicleSpecification *pCVar1;
  SNewVehicleHierarchyHeader *pHierarchy;
  IVehicleSpecificationInternal *pIVar3;
  PHmodelList *modelList;
  SNewVehicleHierarchyMovingPart *movingParts;
  SNewVehicleHierarchyDamagingPart *damagingParts;
  SNewVehicleHierarchyInstancePart *instanceParts;
  SNewVehicleHierarchyMarkerPoint *markerPoints;
  
  pCVar1 = (CVehicleSpecification *)(this->m_piSpecification).m_pPointer;
  this->m_pHierarchy = pCVar1->m_pNewHeader;
  modelList = pCVar1->GetModelList();
  pHierarchy = this->m_pHierarchy;
  this->m_pModels = modelList;
  pCVar1 = (CVehicleSpecification *)(this->m_piSpecification).m_pPointer;
  this->m_pParts = (SNewVehicleHierarchyPart *)(pHierarchy + 1);
  this->m_NumDS = (uint)(ushort)pHierarchy->m_uiNumDamagingParts;
  this->m_NumMP = (uint)(ushort)pHierarchy->m_uiNumMovingParts;
  movingParts = pCVar1->GetMovingParts();
  pCVar1 = (CVehicleSpecification *)(this->m_piSpecification).m_pPointer;
  this->m_pHMParts = movingParts;
  damagingParts = pCVar1->GetDamagingParts();
  pCVar1 = (CVehicleSpecification *)(this->m_piSpecification).m_pPointer;
  this->m_pDParts = damagingParts;
  instanceParts = pCVar1->GetInstanceParts();
  pCVar1 = (CVehicleSpecification *)(this->m_piSpecification).m_pPointer;
  this->m_pIParts = instanceParts;
  markerPoints = pCVar1->GetMarkerPoints();
  pIVar3 = (this->m_piSpecification).m_pPointer;
  this->m_pMarkers = markerPoints;
  this->m_pPanelsVL = pIVar3->m_VisitLists[0];
  this->m_pWheelsVL = pIVar3->m_VisitLists[1];
  this->m_pLampsVL = pIVar3->m_VisitLists[2];
  this->m_pMPVL = pIVar3->m_VisitLists[3];
  this->m_pMPLUT = pIVar3->m_MovingPartLUT;
  this->m_pDPLUT = pIVar3->m_DamagePartLUT;
  this->m_pBullets = pIVar3->m_pBulletData;
  this->m_BR = pIVar3->m_BoundingRadius;
  return;
}

// 0x2eeca8 CVehicle::CoreInitialise
void CVehicle::CoreInitialise(struct CAutoPtr_IHandling_int_ piHandling, struct CAutoPtr_const_IVehicleSpecification_int_ piSpecification) {
	this->m_piQueryHandling.m_pPointer = (IHandlingInternal *)piHandling.m_pPointer;
	this->m_piHandling.m_pPointer = (IHandlingInternal *)piHandling.m_pPointer;
	this->m_bInitialised = true;
	this->m_pDSecs = nullptr;
	this->m_pMParts = nullptr;
	this->m_pDoorOpener = nullptr;
	this->m_pMCol = nullptr;
	this->m_pLocalMCol = nullptr;
	this->m_pChav = nullptr;
	this->m_pDamageBuffer = nullptr;
	this->m_Temp = 0.0f;
	this->m_TempDelay = 0.0f;
	this->m_PhysicsState = eDynamic;
	this->m_60Hztimer = 0.0f;
	this->m_30Hztimer = 0.0f;
	this->m_piSpecification.m_pPointer = (IVehicleSpecificationInternal *)piSpecification.m_pPointer;
	this->m_piManager.m_pPointer = (IVehicleManager *)_7hamster_g_aSingletons[0xc4];
	this->m_piDriver.m_pPointer = nullptr;
	this->m_bCanDetachDriver = false;
	this->m_piSFXServer.m_pPointer = (ISFXServer *)_7hamster_g_aSingletons[0x6c];
	this->RetrieveHierarchyData();
	int32 chassis = ((CVehicleSpecification *)piSpecification.m_pPointer)->GetDamagingPartIndex(PT_PANEL, PST_MCHASSIS);
	this->m_bForcePark = true;
	this->m_pMulti = nullptr;
	this->m_eLodHint = ELodHint_Whatever;
	this->m_bExploded = false;
	this->m_bKaboomed = false;
	this->m_bChassisBroken = false;
	this->m_bNitro = false;
	this->m_bDrawVirtualShadow = false;
	this->m_bForcedControl = false;
	this->m_bNoBrakeSound = false;
	this->m_bGlassFrostEvent = false;
	this->m_bGlassShatterEvent = false;
	this->m_bSoundHasSteppedFlag = false;
	this->m_bDead = false;
	this->m_bRecordedVehicle = false;
	this->m_bYoureOnCandidCamera = false;
	this->m_bDoesntBlowUpWhenShotUp = false;
	this->m_bInvincibleTyres = false;
	this->m_bIsBulletProof = false;
	this->m_LodDrawn = LT_NOSHADOW;
	this->m_pBulletHoleMgr = nullptr;
	this->m_pNetworkWrapper = nullptr;
	this->m_variant = 0;
	this->m_RenderingPri = (eVehiclePriority)8;
	this->m_LastPanelClosed = PST_INVALID;
	this->m_bDamageFXEmbargo = 2;
	this->m_PhysicsPri = (eVehiclePriority)8;
	this->m_MChassisDPID = chassis;
	memset(&this->m_wheelDrawData, 0, sizeof(this->m_wheelDrawData));
	memset(&this->m_previousWheelDrawData, 0, sizeof(this->m_previousWheelDrawData));
	// cCameraSpaceInstanceTrail::Reset (inlined): pop every queued entry
	int trailSize = this->m_LampTrail.m_trail.m_size;
	this->m_LampTrail.m_Radius = 0.25f;
	this->m_LampTrail.m_Length = 1.0f;
	this->m_BonnetDetacher = 0.0f;
	this->m_AcceleratorDisabler = 0.0f;
	this->m_AcceleratorDisablerTime = 0.0f;
	this->m_LightFlashTimer = 0.0f;
	this->m_SirenState.state = false;
	this->m_SirenState.debounce = 0.0f;
	this->m_piOverride.m_pPointer = (IVehicle *)this;
	if (0 < trailSize) {
		int t = this->m_LampTrail.m_trail.m_size;
		int d = this->m_LampTrail.m_dtrail.m_size;
		do {
			t = t - 1;
			d = d - 1;
		} while (0 < t);
		this->m_LampTrail.m_trail.m_size = t;
		this->m_LampTrail.m_dtrail.m_size = d;
	}
	for (int i = 0; i < 8; i++) {
		this->m_damagewheels.damagewheel[i].bOff = false;
		this->m_damagewheels.damagewheel[i].bShot = false;
		this->m_damagewheels.damagewheel[i].cdamage = 0.0f;
		this->m_damagewheels.damagewheel[i].nocollide = 0.0f;
	}
	this->m_damagewheels.bTouched = false;
	this->m_ubSpinDebrisCounter = 0;
	this->m_bStepHierarchyFlattened = false;
	this->m_TintIdx = -1;
	for (int i = 0; i < 4; i++) {
		AP_F4(this->m_Tint.m_Vector)[i] = 1.0f;
		AP_F4(this->m_CacheVel.m_Vector)[i] = 0.0f;
		AP_F4(this->m_CacheAV.m_Vector)[i] = 0.0f;
	}
	this->m_BDBar = 0.0f;
	this->m_IDBar = 0.0f;
	float r = maRand();
	this->m_BSoft = 1.0f;
	this->m_CBHandle.piVehicle.m_pPointer = static_cast<IPostCollisionCallBack *>(this);
	this->m_ISoft = 1.0f;
	this->m_ESoft = 1.0f;
	this->m_IFrag = 1.0f;
	this->m_WSoft = 1.0f;
	this->m_HornRand = (0.041667f - r * 0.083333336f) + 1.0f;
	PHobject *pPhys = this->m_piHandling.m_pPointer->GetPhysicsObject();
	// dpl.h declares the callback data as int (a pointer on PS2)
	phObjectPostCollisionCallBackDataSet((PHbaseObj *)pPhys, &this->m_CBHandle);
	phObjectPreCollisionCallBackDataSet((PHbaseObj *)pPhys, (void *)(uintptr_t)1);
	this->m_Passengers.passengers.m_pNext = &this->m_Passengers.passengers.m_Stack[0];
	for (int i = 0; i < 6; i++) {
		this->m_Passengers.passengers.m_Stack[i].piChar.m_pPointer = nullptr;
		this->m_Passengers.passengers.m_Stack[i].bCanBeDetached = false;
	}
	this->m_bMultiAllowed = 1;
	this->m_pParams = &((CVehicleSpecification *)piSpecification.m_pPointer)->m_HandlingMagicVals;
	this->m_PhysicalPartCount = 0;
	if (this->m_pDSecs != nullptr) {
		this->m_pDSecs->ResetDamage(this, CAutoPtr_const_IVehicleSpecification_int_{(IVehicleSpecification *)this->m_piSpecification.m_pPointer});
	}
	this->ResetMovingParts();
	for (int i = 0; i < 20; i++) {
		this->m_Lamps[i].alpha = 1.0f;
		this->m_Lamps[i].bItsOn = false;
		this->m_Lamps[i].bBroke = false;
		this->m_Lamps[i].bExternal = false;
		this->m_Lamps[i].iFramesOn = 0;
		this->m_Lamps[i].bCanBlur = false;
	}
	this->CopyCollisionModel(pPhys);
	this->m_HornVolume = 0.0f;
	this->m_fCrumple[0][0] = this->m_HornVolume;
	this->m_fCrumple[1][1] = this->m_HornVolume;
	this->m_fCrumple[1][0] = this->m_HornVolume;
	this->m_fCrumple[0][1] = this->m_HornVolume;
	this->CVehicle::SetPhysicsPriority(this->m_PhysicsPri);
	this->SetTint(0);
	this->m_LampTrail.m_Radius = this->GetBoundingRadius() * 0.875f;
	sLampInfo *info = ((CVehicleSpecification *)this->m_piSpecification.m_pPointer)->GetLampInfo();
	for (uint i = 0; i < 0x14; i++) {
		this->m_Lamps[i].bCanBlur = info[i].canblur;
	}
	this->m_DisconnectTimer = 0.0f;
	this->m_piPartner.m_pPointer = nullptr;
}

// 0x2ef0e0 CVehicle::UpdateState
void CVehicle::UpdateState() {
	// locals in the PS2 build (incl. inlined callees):
	// PHobject *pObj;
  IHandlingInternal *pIVar1;
  MAreal MVar3;
  MAreal MVar4;
  PHobject *pObj;
  uint64_t uVar6;
  uint64_t uVar7;
  float fVar8;
  
  if (0.25f <= this->m_30Hztimer) {
    pIVar1 = (this->m_piHandling).m_pPointer;
  }
  else {
    MVar3 = (this->m_wheelDrawData).fFrontWheelAngleX;
    MVar4 = (this->m_wheelDrawData).fRearWheelAngleX;
    fVar8 = (this->m_wheelDrawData).fSuspensionCompression[0];
    uVar6 = *(uint64_t *)((this->m_wheelDrawData).fSuspensionCompression + 1);
    uVar7 = *(uint64_t *)((this->m_wheelDrawData).fSuspensionCompression + 3);
    (this->m_previousWheelDrawData).fFrontWheelAngleY = (this->m_wheelDrawData).fFrontWheelAngleY;
    (this->m_previousWheelDrawData).fFrontWheelAngleX = MVar3;
    (this->m_previousWheelDrawData).fRearWheelAngleX = MVar4;
    (this->m_previousWheelDrawData).fSuspensionCompression[0] = fVar8;
    *(uint64_t *)((this->m_previousWheelDrawData).fSuspensionCompression + 1) = uVar6;
    *(uint64_t *)((this->m_previousWheelDrawData).fSuspensionCompression + 3) = uVar7;
    fVar8 = (this->m_wheelDrawData).fSuspensionCompression[7];
    *(uint64_t *)((this->m_previousWheelDrawData).fSuspensionCompression + 5) =
         *(uint64_t *)((this->m_wheelDrawData).fSuspensionCompression + 5);
    (this->m_previousWheelDrawData).fSuspensionCompression[7] = fVar8;
    pIVar1 = (this->m_piQueryHandling).m_pPointer;
    fVar8 = BITCAST(float,(pIVar1)->GetWheelDrawAngle());
    pIVar1 = (this->m_piQueryHandling).m_pPointer;
    (this->m_wheelDrawData).fFrontWheelAngleY = -fVar8;
    fVar8 = BITCAST(float,(pIVar1)->GetFrontWheelSpeed());
    pIVar1 = (this->m_piQueryHandling).m_pPointer;
    (this->m_wheelDrawData).fFrontWheelAngleX =
         (this->m_wheelDrawData).fFrontWheelAngleX + fVar8 * 0.072f;
    fVar8 = BITCAST(float,(pIVar1)->GetRearWheelSpeed());
    pIVar1 = (this->m_piQueryHandling).m_pPointer;
    (this->m_wheelDrawData).fRearWheelAngleX =
         (this->m_wheelDrawData).fRearWheelAngleX + fVar8 * 0.072f;
    (pIVar1)->GetWheelDrawOffsets((this->m_wheelDrawData).fSuspensionCompression);
    pIVar1 = (this->m_piHandling).m_pPointer;
  }
  pObj = (pIVar1)->GetPhysicsObject();
  if (pObj != nullptr) {
    phObjectGetVelocity(pObj,&this->m_CacheVel);
    phObjectGetAngularVelocity(pObj,&this->m_CacheAV);
  }
  this->UpdateMovingParts();
  return;
}

// 0x2ef270 CVehicle::ChildDetach
void CVehicle::ChildDetach(struct cDamageSection *pDSec, struct SNewVehicleHierarchyPart &currentPart, struct MAm4 &currenttransform, bool nofragments) {
	if (2 < (ushort)pDSec->state) {
		SNewVehicleHierarchyPart *child = &currentPart;
		for (uint remaining = (uint)(ushort)currentPart.m_nskip - 1; (int)remaining > 0; remaining--) {
			child = child + 1;
			if (child->m_eType == 8) {
				sVisitNode *node = this->m_pLampsVL;
				sLampState *lamp = this->m_Lamps;
				while (node->part != 0xffffffff) {
					if (this->m_pParts + node->part == child) {
						break;
					}
					if (this->m_pParts[node->part].m_eType == 8) {
						lamp = lamp + 1;
					}
					node = node + 1;
				}
				if (lamp->bBroke == false) {
					lamp->sLampState::SmashIt(this, (ePartSubType)(ushort)child->m_eSubType);
				}
				lamp->bBroke = true;
			}
			long damagePartRef = (long)(short)child->m_DamagePartRef;
			if (damagePartRef != -1 && damagePartRef < this->m_NumDS && 3 < (ushort)pDSec->state) {
				cDamageSection *tpDSec = this->m_pDSecs->m_DSecs + (short)child->m_DamagePartRef;
				tpDSec->DSstatechange(eDetached, this, currenttransform, false, nullptr, nofragments);
			}
		}
	}
}

// 0x2ef408 CVehicle::PostCollisionCallBackInternal
void CVehicle::PostCollisionCallBackInternal(PHbaseObj *object, PHbaseObj *collidedObject, PHcollisionFrameInfo *collisionFrameInfo, struct MAv3 *impulse) {
	// Rewritten from the asm (0x2ef408).
	if (collisionFrameInfo->object[0].materialIndex == 0x1a) {
		return;
	}
	bool auth = true;
	if (this->m_pNetworkWrapper != nullptr) {
		auth = this->m_pNetworkWrapper->m_role != eSlave;
	}
	bool isTank = false;
	if (this->m_PhysicsState == eInfiniteMass) {
		isTank = ((CVehicleSpecification *)this->m_piSpecification.m_pPointer)->GetVehicleClass() == eVehicleType_Tank;
	}
	bool playerDriven = false;
	if (this->GetDriver().m_pPointer != nullptr) {
		if (this->GetDriver().m_pPointer->GetRole() == eCharacterRole_Player) {
			playerDriven = auth;
		}
	}
	if (playerDriven) {
		float *imp = AP_F4(impulse->m_Vector);
		float hit = sqrtf((imp[0] * imp[0] + imp[1] * imp[1]) + imp[2] * imp[2]) / BITCAST(float, this->m_pParams->m_TweakVals[0].data);
		if (10.0f < hit) {
			float dmg = hit * 0.022222223f;
			if (1.0f < dmg) {
				dmg = 1.0f;
			}
			dmg = dmg * 0.05f;
			this->GetDriver().m_pPointer->TakeImpactDamageWhileInVehicle(dmg, CAutoPtr_IVehicle_int_{(IVehicle *)this});
			CVehicle__sPassengers *ps = &this->m_Passengers;
			for (int i = 0; i < (int)(ps->passengers.m_pNext - ps->passengers.m_Stack); i++) {
				ICharacter *c = ps->passengers.m_Stack[i].piChar.m_pPointer;
				if (c != nullptr) {
					c->TakeImpactDamageWhileInVehicle(dmg, CAutoPtr_IVehicle_int_{(IVehicle *)this});
				}
			}
		}
	}
	bool doparticles = true;
	MAm4 m4VehicleMatrix, m4VehicleInverse;
	this->GetVehicleMatrix(m4VehicleMatrix, m4VehicleInverse);
	bool collidedmaincar = true;
	MAreal impulseL;
	MAv3 worldimpN, worldcol;
	if (!this->GetCollisionValues(object, collidedObject, collisionFrameInfo, impulse, isTank, impulseL, worldimpN, worldcol, collidedmaincar) &&
	    ((collisionFrameInfo->flags ^ 1) & 1) != 0) {
		return;
	}
	if (!this->GetDamageSectionHolderIfNecessary()) {
		return;
	}
	float *mz = AP_F4(m4VehicleMatrix.m_Matrix.col[2]);
	float *wi = AP_F4(worldimpN.m_Vector);
	float *wc = AP_F4(worldcol.m_Vector);
	int mat1 = collisionFrameInfo->object[1].materialIndex;
	if ((mat1 == 9 || mat1 == 0x16) && 5.0f < impulseL) {
		float d = (wi[0] * mz[0] + wi[1] * mz[1]) + wi[2] * mz[2];
		if (d < -0.966f && this->m_PhysicsPri != eVehicleControlScripted && this->m_AcceleratorDisablerTime <= 0.0f) {
			float v = impulseL * 0.075f;
			this->m_AcceleratorDisablerTime = v;
			this->m_AcceleratorDisabler = v;
		}
	}
	if (auth && 1.0f <= this->CVehicle::QueryVehicleDamageInternal() &&
	    75.0f <= (impulseL * this->m_ISoft) * BITCAST(float, this->m_pParams->m_TweakVals[0x8b].data) &&
	    this->m_EngineDamage.nocollidetime <= 0.0f) {
		this->CriticalStrike(false);
		this->m_EngineDamage.nocollidetime = 0.25f;
	}
	auto mulInv = [&](const float *v, float w, float *out) {
		for (int r = 0; r < 4; r++) {
			out[r] = ((AP_F4(m4VehicleInverse.m_Matrix.col[0])[r] * v[0] + AP_F4(m4VehicleInverse.m_Matrix.col[1])[r] * v[1]) + AP_F4(m4VehicleInverse.m_Matrix.col[2])[r] * v[2]) + AP_F4(m4VehicleInverse.m_Matrix.col[3])[r] * w;
		}
	};
	MAv3 colpoint;
	float *cp = AP_F4(colpoint.m_Vector);
	mulInv(wc, 1.0f, cp);
	cp[3] = 0.0f;
	if (collidedmaincar) {
		MAv4 c4;
		for (int r = 0; r < 4; r++) {
			AP_F4(c4.m_Vector)[r] = cp[r];
		}
		AP_F4(c4.m_Vector)[3] = 0.0f;
		this->WheelDetachFromImpact(m4VehicleMatrix, c4, impulseL);
	}
	float idbar = this->m_IDBar;
	if ((collisionFrameInfo->flags & 1) != 0 && auth) {
		float l = (cp[0] * cp[0] + cp[1] * cp[1]) + cp[2] * cp[2];
		if (!(l < 9.9999994e-11f)) {
			float k = 1.0f / sqrtf(l);
			for (int r = 0; r < 4; r++) {
				cp[r] = cp[r] * k;
			}
		}
		IVehicleSpecificationInternal *spec = this->m_piSpecification.m_pPointer;
		float bx = (cp[0] * spec->m_Bounds[0]) * 0.5f;
		float by = (cp[1] * spec->m_Bounds[1]) * 0.5f;
		float bz = (cp[2] * spec->m_Bounds[2]) * 0.5f;
		cp[0] = bx;
		cp[1] = by;
		cp[2] = bz;
		cp[3] = 0.0f;
		impulseL = impulseL * 8.0f;
		CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
		bool cheat = this->m_PhysicsPri == eVehicleControlHighestPlayer && profile->IsCheatActive(eCheat_Invincibility);
		if (!cheat) {
			cheat = this->m_PhysicsPri == eVehicleControlHighestPlayer && profile->IsCheatActive(eCheat_IndestructableCars);
			if (!cheat) {
				idbar = idbar + (BITCAST(float, this->m_pParams->m_TweakVals[0x8b].data) * (this->m_ISoft * 0.25f)) * this->m_ESoft;
				idbar = (idbar < 1.0f) ? idbar : 1.0f;
				idbar = (0.0f < idbar) ? idbar : 0.0f;
			}
		}
	}
	MAreal lr = this->GetLRPosition(colpoint);
	MAv3 impulseN;
	float *in = AP_F4(impulseN.m_Vector);
	{
		for (int r = 0; r < 4; r++) {
			float col3 = (r == 3) ? 1.0f : 0.0f;
			in[r] = ((AP_F4(m4VehicleInverse.m_Matrix.col[0])[r] * wi[0] + AP_F4(m4VehicleInverse.m_Matrix.col[1])[r] * wi[1]) + AP_F4(m4VehicleInverse.m_Matrix.col[2])[r] * wi[2]) + col3 * 1.0f;
		}
		in[3] = 0.0f;
	}
	{
		float z = cp[2] / this->m_piSpecification.m_pPointer->m_Bounds[2];
		float f = 1.0f - fabsf(z + z);
		f = (f < 1.0f) ? f : 1.0f;
		f = (0.0f < f) ? f : 0.0f;
		impulseL = impulseL * (fabsf(f * in[0]) + 1.0f);
	}
	if (isTank && impulseL < 5.75f) {
		return;
	}
	MAm4 currenttransform;
	for (int c = 0; c < 4; c++) {
		for (int r = 0; r < 4; r++) {
			AP_F4(currenttransform.m_Matrix.col[c])[r] = (c == r) ? 1.0f : 0.0f;
		}
	}
	MAm4 PTI;
	SNewVehicleHierarchyPart *first = (SNewVehicleHierarchyPart *)(this->m_pHierarchy + 1);
	SNewVehicleHierarchyPart *last = first + first->m_nskip;
	auto nextPart = [](SNewVehicleHierarchyPart *p) -> SNewVehicleHierarchyPart * {
		uint step = 1;
		if ((p->m_ChildTypes & 1) == 0) {
			step = p->m_nskip;
		}
		return p + step;
	};
	if (!collidedmaincar && first->m_DamagePartRef < this->m_NumDS) {
		SNewVehicleHierarchyPart *cur = first;
		while (true) {
			cDamageSection *ds = (cur->m_DamagePartRef == -1) ? nullptr : &this->m_pDSecs->m_DSecs[cur->m_DamagePartRef];
			SNewVehicleHierarchyPart *nxt;
			if (ds == nullptr) {
				nxt = nextPart(cur);
			}
			else {
				uint state = (ushort)ds->state;
				if (4 <= state) {
					nxt = cur + cur->m_nskip;
				}
				else if ((PHbaseObj *)ds->pPhys == object && 3 <= state) {
					bool b8 = cur->m_eType == 1 && (uint)cur->m_eSubType - 0x23 < 2;
					doparticles = !b8;
					if (ds->nocollidetimer <= 0.0f && auth) {
						float imp = impulseL;
						if (!b8 && 0.7853982f <= fabsf(phObjectGetJointPos(ds->pPhys))) {
							imp = imp * 7500.0f;
						}
						ds->Damage(ds, imp, 1.0f, 1.0f, 0.5f, BITCAST(float, this->m_pParams->m_TweakVals[0x8b].data) * this->m_ISoft, true, false, this->m_IDBar, this);
						float frag = BITCAST(float, this->m_pParams->m_TweakVals[0x25].data) * this->m_IFrag;
						if (cur->m_eType == 1 && cur->m_eSubType == 0x70) {
							frag = frag * 0.5f;
						}
						if ((1.0f - frag) * 1.5f < ds->Cdamage) {
							PTI = m4VehicleInverse * *(MAm4 *)phObjectTransform((PHbaseObj *)ds->pPhys);
							ds->DSstatechange(eDetached, this, PTI, true, nullptr, false);
						}
						break;
					}
					nxt = nextPart(cur);
				}
				else {
					nxt = nextPart(cur);
				}
			}
			if (!(nxt < last)) {
				break;
			}
			cur = nxt;
			if (!(cur->m_DamagePartRef < this->m_NumDS)) {
				break;
			}
		}
	}
	if (auth) {
		SNewVehicleHierarchyPart *cur = first;
		if (cur->m_DamagePartRef < this->m_NumDS) {
			while (true) {
				int ref = cur->m_DamagePartRef;
				cDamageSection *ds = (ref == -1) ? nullptr : &this->m_pDSecs->m_DSecs[ref];
				SNewVehicleHierarchyDamagingPart *lpd = (ref == -1) ? nullptr : &this->m_pDParts[ref];
				SNewVehicleHierarchyPart *nxt;
				if (ds == nullptr) {
					nxt = nextPart(cur);
				}
				else {
					uint state = (ushort)ds->state;
					if (4 <= state) {
						nxt = cur + cur->m_nskip;
					}
					else if (3 <= state && ds->pPhys != nullptr) {
						PTI = m4VehicleInverse * *(MAm4 *)phObjectTransform((PHbaseObj *)ds->pPhys);
						this->PanelCollide(*cur, ds, lpd, impulseL, impulseN, lr, PTI, m4VehicleMatrix, colpoint, collidedmaincar);
						nxt = cur + cur->m_nskip;
					}
					else {
						PTI.invertRotateTranslate(lpd->m_PhysTrans);
						this->PanelCollide(*cur, ds, lpd, impulseL, impulseN, lr, currenttransform, m4VehicleMatrix, colpoint, collidedmaincar);
						nxt = nextPart(cur);
					}
				}
				if (!(nxt < last)) {
					break;
				}
				cur = nxt;
				if (!(cur->m_DamagePartRef < this->m_NumDS)) {
					break;
				}
			}
		}
		this->UpdateCrumpleZones(true);
		this->DoDecalMorphing(m4VehicleMatrix);
	}
	if ((collisionFrameInfo->flags & 1) != 0 && auth) {
		this->m_IDBar = idbar;
	}
	if (!doparticles) {
		return;
	}
	if (0 < this->m_bDamageFXEmbargo) {
		return;
	}
	if (((collisionFrameInfo->flags ^ 1) & 1) == 0) {
		return;
	}
	float *tint = AP_F4(this->m_Tint.m_Vector);
	float colour[4] = {tint[0] * 0.75f + 0.125f, tint[1] * 0.75f + 0.125f, tint[2] * 0.75f + 0.1625f, tint[3] * 0.75f + 1.0f};
	PHobject *phys = this->m_piHandling.m_pPointer->GetPhysicsObject();
	MAv3 cv, cav;
	phObjectGetVelocity(phys, &cv);
	phObjectGetAngularVelocity(phys, &cav);
	float *c3 = AP_F4(m4VehicleMatrix.m_Matrix.col[3]);
	CISFXServer *sfx = (CISFXServer *)this->m_piSFXServer.m_pPointer;
	CVSfxDebris *debris = sfx->GetDebrisFX();
	if (debris != nullptr) {
		float *cvel = AP_F4(this->m_CacheVel.m_Vector);
		float d[3];
		for (int r = 0; r < 3; r++) {
			d[r] = (0.0f - in[r]) + cvel[r];
		}
		float l = (d[0] * d[0] + d[1] * d[1]) + d[2] * d[2];
		float speed = (l < 9.9999994e-11f) ? 0.0f : sqrtf(l);
		if (0.0f < speed) {
			float k = 1.0f / speed;
			for (int r = 0; r < 3; r++) {
				d[r] = d[r] * k;
			}
		}
		debris->SetDebrisColor(colour[0], colour[1], colour[2]);
		debris->SetDebrisAmount(collidedmaincar ? 1.0f : 0.125f);
		debris->SetDebrisVelocity(speed * 0.4f);
		debris->Booom(wc[0], wc[1], wc[2], d[0], d[1], d[2]);
	}
	CVSfxDebrisSmoke *smoke = sfx->GetDebrisSmokeFX();
	if (smoke != nullptr) {
		smoke->SetVelocity(1.2f);
		smoke->Booom(wc[0], wc[1], wc[2]);
	}
	if (!((CVehicleSpecification *)this->m_piSpecification.m_pPointer)->VehicleCanHave3DCollisionDebris()) {
		return;
	}
	CSfx3dDebris *d3 = sfx->Get3dDebrisFX();
	if (d3 != nullptr) {
		d3->m_fColorR = colour[0] * 0.75f;
		d3->m_fColorG = colour[1] * 0.75f;
		d3->m_fColorB = colour[2] * 0.75f;
		float *cvel = AP_F4(this->m_CacheVel.m_Vector);
		float dv[3] = {0.0f, 0.0f, 0.0f};
		float l = (cvel[0] * cvel[0] + cvel[1] * cvel[1]) + cvel[2] * cvel[2];
		if (!(l < 9.9999994e-11f)) {
			float k = 1.0f / sqrtf(l);
			for (int r = 0; r < 3; r++) {
				dv[r] = cvel[r] * k;
			}
		}
		float amt = (impulseL < 25.0f) ? impulseL * 0.06f : impulseL * 0.04f;
		if (amt < 0.0f) {
			amt = 0.0f;
		}
		if (1.0f < amt) {
			amt = 1.0f;
		}
		d3->SpawnDebris(wc[0], wc[1], wc[2], dv[0], dv[1], dv[2], amt * 0.014f, (int)(amt * 20.0f) + 5, true);
	}
	float *ca = AP_F4(cav.m_Vector);
	float la = (ca[0] * ca[0] + ca[1] * ca[1]) + ca[2] * ca[2];
	if (la < 9.9999994e-11f) {
		return;
	}
	float k = 1.0f / sqrtf(la);
	float *c1 = AP_F4(m4VehicleMatrix.m_Matrix.col[1]);
	float dd = ((ca[0] * k) * c1[0] + (ca[1] * k) * c1[1]) + (ca[2] * k) * c1[2];
	if (!(fabsf(dd) <= 0.94f)) {
		return;
	}
	if (d3 == nullptr) {
		return;
	}
	// vadd vf0+ on col3 (asm 0x2f04a0)
	float r[3] = {wc[0] - vu0_add(0.0f, c3[0]), wc[1] - vu0_add(0.0f, c3[1]), wc[2] - vu0_add(0.0f, c3[2])};
	float *v = AP_F4(cv.m_Vector);
	// vopmula/vopmsub: r x cav
	float kick[3];
	kick[0] = (r[1] * ca[2] - ca[1] * r[2]) + v[0];
	kick[1] = (r[2] * ca[0] - ca[2] * r[0]) + v[1];
	kick[2] = (r[0] * ca[1] - ca[0] * r[1]) + v[2];
	if (kick[1] < 0.0f && wc[1] < c3[1]) {
		kick[1] = -kick[1];
	}
	d3->SpawnDebris(wc[0], wc[1], wc[2], kick[0] * 0.125f, kick[1] * 0.125f, kick[2] * 0.125f, 0.015f, 2, true);
}

// 0x2f05b8 CVehicle::DoDecalMorphing
void CVehicle::DoDecalMorphing(struct MAm4 &m4VehicleMatrix) {
	if (this->m_pBulletHoleMgr == nullptr || this->m_pBullets == nullptr) {
		return;
	}
	// CNewVehicleHierarchyWalker (inlined): parts follow the header; the root's m_nskip spans the tree
	SNewVehicleHierarchyPart *first = (SNewVehicleHierarchyPart *)(this->m_pHierarchy + 1);
	SNewVehicleHierarchyPart *last = first + (uint)(ushort)first->m_nskip;
	cBulletDataReader bullets;
	bullets.m_pHeader = this->m_pBullets;
	bullets.m_pBullets = nullptr;
	bullets.FindBullets();
	uint panel = 0;
	SNewVehicleHierarchyPart *current = first;
	do {
		if (current->m_eType == 1 && current->m_DamagePartRef != -1) {
			gpBulletedVehicle = this;
			this->m_pBulletHoleMgr->sBulletHolder::CheckRebuild(panel, this->m_pDSecs->m_DSecs[current->m_DamagePartRef], bullets, this->m_RenderingPri, m4VehicleMatrix, this);
			panel = panel + 1;
			gpBulletedVehicle = nullptr;
		}
		uint step = 1;
		if ((current->m_ChildTypes & 1) == 0) {
			step = (uint)(ushort)current->m_nskip;
		}
		current = current + step;
	} while (current < last);
}

// 0x2f06e8 CVehicle::GetCollisionValues
bool CVehicle::GetCollisionValues(PHbaseObj *unused0, PHbaseObj *object, PHcollisionFrameInfo *collisionFrameInfo, struct MAv3 *impulse, bool noearlyexit, MAreal &impulseL, struct MAv3 &impulseN, struct MAv3 &colpoint, bool &collidedmaincar) {
	float impX = AP_F4(impulse->m_Vector)[0];
	float impY = AP_F4(impulse->m_Vector)[1];
	float impZ = AP_F4(impulse->m_Vector)[2];
	if (unused0 == nullptr) {
		return false;
	}
	PHobject *ourPhysics = this->m_piHandling.m_pPointer->GetPhysicsObject();
	if ((PHobject *)unused0 != ourPhysics) {
		collidedmaincar = false;
	}
	float otherMass = phObjectMass((OBobject *)unused0);
	float twiceMass = fabsf(otherMass + otherMass);
	if (fabsf(otherMass) < (1.0f < twiceMass ? twiceMass : 1.0f) * 5e-06f) {
		return false;
	}
	float ourMass = phObjectMass((OBobject *)this->m_piHandling.m_pPointer->GetPhysicsObject());
	float invMass = 1.0f / ourMass;
	impX = impX * invMass;
	impY = impY * invMass;
	impZ = impZ * invMass;
	float lengthSq = impX * impX + impY * impY + impZ * impZ;
	if (!(lengthSq < 9.9999994e-11f)) {
		impulseL = sqrtf(lengthSq);
	} else {
		impulseL = 0.0f;
	}
	if (5e-06f <= fabsf(impulseL)) {
		float invLength = 1.0f / impulseL;
		AP_F4(impulseN.m_Vector)[0] = impX * invLength;
		AP_F4(impulseN.m_Vector)[1] = impY * invLength;
		AP_F4(impulseN.m_Vector)[2] = impZ * invLength;
		// w lane: square of the upper lane of the qmtc2-loaded GPR (upper 64 bits, zero in practice)
		AP_F4(impulseN.m_Vector)[3] = 0.0f;
	} else {
		AP_F4(impulseN.m_Vector)[0] = 0.0f;
		AP_F4(impulseN.m_Vector)[1] = 0.0f;
		AP_F4(impulseN.m_Vector)[2] = 0.0f;
		AP_F4(impulseN.m_Vector)[3] = 0.0f;
	}
	float effectiveImpulse;
	if (collidedmaincar == false) {
		effectiveImpulse = impulseL * (ourMass / phObjectMass((OBobject *)unused0));
	} else {
		effectiveImpulse = impulseL;
	}
	if (effectiveImpulse < 5.75f && !noearlyexit) {
		return false;
	}
	if ((collisionFrameInfo->flags & 1) == 0) {
		float *position = phObjectPosition(unused0);
		auto &frameToWorld = collisionFrameInfo->frame.frameToWorld;
		float *impact = AP_F4(collisionFrameInfo->object[0].impactPoint.m_Vector);
		for (int lane = 0; lane < 3; lane++) {
			AP_F4(colpoint.m_Vector)[lane] = AP_F4(frameToWorld.m_Matrix.col[0])[lane] * impact[0] +
			                                AP_F4(frameToWorld.m_Matrix.col[1])[lane] * impact[1] +
			                                AP_F4(frameToWorld.m_Matrix.col[2])[lane] * impact[2] + position[lane];
		}
		AP_F4(colpoint.m_Vector)[3] = AP_F4(frameToWorld.m_Matrix.col[0])[3] + position[3];
	} else {
		for (int lane = 0; lane < 4; lane++) {
			AP_F4(colpoint.m_Vector)[lane] = AP_F4(collisionFrameInfo->object[0].impactPoint.m_Vector)[lane];
		}
	}
	return true;
}

// 0x2f09b8 CVehicle::DoSpinningDebris
void CVehicle::DoSpinningDebris() {
	// locals in the PS2 build (incl. inlined callees):
	// float wheels[8];
	// uint check;
	// struct CSfx3dDebris *p3ddebris;
	// PHobject *pObj;
	// struct MAv3 cv;
	// struct MAv3 cav;
	// MAreal avMagnitude;
	// struct MAv3 dummy;
	// MAreal result;
	// struct MAv3 cpos;
	// struct MAv3 randRot;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal dummy;
	// float fPosY;
	// float fPosZ;
	// float fDirY;
	// float fDirZ;
  IHandlingInternal *pIVar1;
  float fPosY;
  float fPosZ;
  float fVar3;
  CSfx3dDebris *p3ddebris;
  PHobject *pObj;
  float *pfVar5;
  uint check;
  float fVar7;
  MAreal MVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float wheels [8];
  MAv3 cv;
  MAv3 cav;
  MAv3 randRot;
  
  fVar12 = 1.0f;
  pfVar5 = wheels;
  if (this->m_ubSpinDebrisCounter == '\0') {
    pIVar1 = (this->m_piHandling).m_pPointer;
    this->m_ubSpinDebrisCounter = '\f';
    (pIVar1)->GetWheelSuspensionCompressions(wheels);
    check = 0;
    if (wheels[0] <= 0.0f) {
      check = 1;
      while ((pfVar5 = pfVar5 + 1, check < 8 && (*pfVar5 <= 0.0f))) {
        check = check + 1;
      }
    }
    if (check == 8) {
      p3ddebris = (((CISFXServer *)(this->m_piSFXServer).m_pPointer))->CISFXServer::Get3dDebrisFX();
      if (p3ddebris == nullptr) {
        this->m_ubSpinDebrisCounter = '\0';
      }
      else {
        pIVar1 = (this->m_piHandling).m_pPointer;
        fVar3 = 9.9999994e-11f;
        pObj = (pIVar1)->GetPhysicsObject();
        phObjectGetVelocity(pObj,&cv);
        phObjectGetAngularVelocity(pObj,&cav);
        fVar7 = 0.0f;
        if (fVar3 <= AP_F4(cav.m_Vector)[0] * AP_F4(cav.m_Vector)[0] + AP_F4(cav.m_Vector)[1] * AP_F4(cav.m_Vector)[1] + AP_F4(cav.m_Vector)[2] * AP_F4(cav.m_Vector)[2]) {
          fVar7 = SQRT(AP_F4(cav.m_Vector)[0] * AP_F4(cav.m_Vector)[0] + AP_F4(cav.m_Vector)[1] * AP_F4(cav.m_Vector)[1] + AP_F4(cav.m_Vector)[2] * AP_F4(cav.m_Vector)[2]);
        }
        if (2.0f < fVar7) {
          pfVar5 = (float *)phObjectPosition((PHbaseObj *)pObj);
          fVar7 = *pfVar5;
          fPosY = pfVar5[1];
          fPosZ = pfVar5[2];
          MVar8 = maRand();
          fVar10 = MVar8 + MVar8 + -1.0f;
          MVar8 = maRand();
          fVar11 = MVar8 + MVar8 + -1.0f;
          MVar8 = maRand();
          fVar9 = MVar8 + MVar8 + -1.0f;
          if (fVar3 <= fVar10 * fVar10 + fVar11 * fVar11 + fVar9 * fVar9) {
            fVar12 = fVar12 / SQRT(fVar10 * fVar10 + fVar11 * fVar11 + fVar9 * fVar9);
            AP_SET3(randRot.m_Vector, fVar10 * fVar12, fVar11 * fVar12, fVar9 * fVar12);
          }
          else {
            AP_SET3(randRot.m_Vector, 0.0f, 1.0f, 0.0f);
          }
          p3ddebris->SpawnDebris(fVar7, fPosY, fPosZ, (AP_F4(randRot.m_Vector)[0] * 10.0f + AP_F4(cv.m_Vector)[0]) * 0.03f, (AP_F4(randRot.m_Vector)[1] * 10.0f + AP_F4(cv.m_Vector)[1]) * 0.03f, (AP_F4(randRot.m_Vector)[2] * 10.0f + AP_F4(cv.m_Vector)[2]) * 0.03f, 0.1f, 1, false);
        }
      }
    }
  }
  else {
    this->m_ubSpinDebrisCounter = this->m_ubSpinDebrisCounter + 0xff;
  }
  return;
}

// 0x2f0ca0 CVehicle::GetFlattenedPartTransform
void CVehicle::GetFlattenedPartTransform(int32 pid, struct MAm4 &out) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SNewVehicleHierarchyPart *pdaddy;
	// struct CNewVehicleHierarchyWalker walker;
	// int tskip;
	// struct SNewVehicleHierarchyPart *tpPart;
	auto *out__p = &out;
  int16 iVar1;
  SNewVehicleHierarchyPart *pSVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  SNewVehicleHierarchyPart *pSVar6;
  MAm4 *pMVar8;
  int tskip;
  
  if (this->m_pMParts == (CVehicle__cMovingPartHolder *)0x0) {
    AP_F4((out__p->m_Matrix).col[3])[0] = 0.0f;
    AP_F4((out__p->m_Matrix).col[3])[1] = 0.0f;
    AP_F4((out__p->m_Matrix).col[3])[2] = 0.0f;
    AP_F4((out__p->m_Matrix).col[3])[3] = 1.0f;
    AP_F4((out__p->m_Matrix).col[0])[0] = 1.0f;
    AP_F4((out__p->m_Matrix).col[0])[1] = 0.0f;
    AP_F4((out__p->m_Matrix).col[0])[2] = 0.0f;
    AP_F4((out__p->m_Matrix).col[0])[3] = 0.0f;
    AP_F4((out__p->m_Matrix).col[2])[0] = 0.0f;
    AP_F4((out__p->m_Matrix).col[2])[1] = 0.0f;
    AP_F4((out__p->m_Matrix).col[2])[2] = 1.0f;
    AP_F4((out__p->m_Matrix).col[2])[3] = 0.0f;
    AP_F4((out__p->m_Matrix).col[1])[0] = 0.0f;
    AP_F4((out__p->m_Matrix).col[1])[1] = 1.0f;
    AP_F4((out__p->m_Matrix).col[1])[2] = 0.0f;
    AP_F4((out__p->m_Matrix).col[1])[3] = 0.0f;
  }
  else {
    pSVar2 = this->m_pParts;
    pSVar6 = pSVar2 + pid;
    iVar1 = pSVar6->m_MovingPartRef;
    while (iVar1 == -1) {
      if (pSVar6 == pSVar2) {
        AP_F4((out__p->m_Matrix).col[3])[0] = 0.0f;
        AP_F4((out__p->m_Matrix).col[3])[1] = 0.0f;
        AP_F4((out__p->m_Matrix).col[3])[2] = 0.0f;
        AP_F4((out__p->m_Matrix).col[3])[3] = 1.0f;
        AP_F4((out__p->m_Matrix).col[0])[0] = 1.0f;
        AP_F4((out__p->m_Matrix).col[0])[1] = 0.0f;
        AP_F4((out__p->m_Matrix).col[0])[2] = 0.0f;
        AP_F4((out__p->m_Matrix).col[0])[3] = 0.0f;
        AP_F4((out__p->m_Matrix).col[2])[0] = 0.0f;
        AP_F4((out__p->m_Matrix).col[2])[1] = 0.0f;
        AP_F4((out__p->m_Matrix).col[2])[2] = 1.0f;
        AP_F4((out__p->m_Matrix).col[2])[3] = 0.0f;
        AP_F4((out__p->m_Matrix).col[1])[0] = 0.0f;
        AP_F4((out__p->m_Matrix).col[1])[1] = 1.0f;
        AP_F4((out__p->m_Matrix).col[1])[2] = 0.0f;
        AP_F4((out__p->m_Matrix).col[1])[3] = 0.0f;
        return;
      }
      tskip = 0;
      do {
        if (pSVar6 <= pSVar2) break;
        tskip = tskip + 1;
        pSVar6 = pSVar6 + -1;
      } while ((int)(uint)(ushort)pSVar6->m_nskip <= tskip);
      iVar1 = pSVar6->m_MovingPartRef;
    }
    this->StepFlattenHierarchy();
    pMVar8 = this->m_pMParts->m_FlatHierarchy + (short)pSVar6->m_MovingPartRef;
    fVar3 = AP_F4((pMVar8->m_Matrix).col[0])[1];
    fVar4 = AP_F4((pMVar8->m_Matrix).col[0])[2];
    fVar5 = AP_F4((pMVar8->m_Matrix).col[0])[3];
    AP_F4((out__p->m_Matrix).col[0])[0] = AP_F4((pMVar8->m_Matrix).col[0])[0];
    AP_F4((out__p->m_Matrix).col[0])[1] = fVar3;
    AP_F4((out__p->m_Matrix).col[0])[2] = fVar4;
    AP_F4((out__p->m_Matrix).col[0])[3] = fVar5;
    fVar3 = AP_F4((pMVar8->m_Matrix).col[1])[1];
    fVar4 = AP_F4((pMVar8->m_Matrix).col[1])[2];
    fVar5 = AP_F4((pMVar8->m_Matrix).col[1])[3];
    AP_F4((out__p->m_Matrix).col[1])[0] = AP_F4((pMVar8->m_Matrix).col[1])[0];
    AP_F4((out__p->m_Matrix).col[1])[1] = fVar3;
    AP_F4((out__p->m_Matrix).col[1])[2] = fVar4;
    AP_F4((out__p->m_Matrix).col[1])[3] = fVar5;
    fVar3 = AP_F4((pMVar8->m_Matrix).col[2])[1];
    fVar4 = AP_F4((pMVar8->m_Matrix).col[2])[2];
    fVar5 = AP_F4((pMVar8->m_Matrix).col[2])[3];
    AP_F4((out__p->m_Matrix).col[2])[0] = AP_F4((pMVar8->m_Matrix).col[2])[0];
    AP_F4((out__p->m_Matrix).col[2])[1] = fVar3;
    AP_F4((out__p->m_Matrix).col[2])[2] = fVar4;
    AP_F4((out__p->m_Matrix).col[2])[3] = fVar5;
    fVar3 = AP_F4((pMVar8->m_Matrix).col[3])[1];
    fVar4 = AP_F4((pMVar8->m_Matrix).col[3])[2];
    fVar5 = AP_F4((pMVar8->m_Matrix).col[3])[3];
    AP_F4((out__p->m_Matrix).col[3])[0] = AP_F4((pMVar8->m_Matrix).col[3])[0];
    AP_F4((out__p->m_Matrix).col[3])[1] = fVar3;
    AP_F4((out__p->m_Matrix).col[3])[2] = fVar4;
    AP_F4((out__p->m_Matrix).col[3])[3] = fVar5;
  }
  return;
}

// 0x2f0e18 CVehicle::StepFlattenHierarchy
void CVehicle::StepFlattenHierarchy() {
	// Rewritten from the asm (0x2f0e18): mid/m1/m2 start as identities (Ghidra read vf0 as all zero).
	if (this->m_pMParts == nullptr || this->m_bStepHierarchyFlattened) {
		return;
	}
	auto identity = [](MAm4 &m) {
		for (int c = 0; c < 4; c++) {
			for (int r = 0; r < 4; r++) {
				AP_F4(m.m_Matrix.col[c])[r] = (c == r) ? 1.0f : 0.0f;
			}
		}
	};
	SNewVehicleHierarchyPart *parts = (SNewVehicleHierarchyPart *)(this->m_pHierarchy + 1);
	MAm4 *flat = this->m_pMParts->m_FlatHierarchy;
	MAm4 mid, m1, m2, m4VehicleMatrixI;
	identity(mid);
	identity(m1);
	identity(m2);
	MAm4 *stack[8] = {&mid, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr};
	MAm4 **next = stack + 1;
	this->m_bStepHierarchyFlattened = true;
	bool haveInverse = false;
	sVisitNode *node = this->m_pMPVL;
	if (node->part == 0xffffffffu) {
		return;
	}
	do {
		SNewVehicleHierarchyPart *part = parts + node->part;
		short ref = part->m_MovingPartRef;
		MAm4 *out = flat + ref;
		CVehicle__cMovingPartHolder *holder = this->m_pMParts;
		if (holder == nullptr || holder->m_MParts[ref].data.m_bIdentity || part->m_eType == 2) {
			*out = *next[-1];
		}
		else if (!holder->m_MParts[ref].data.m_bOverride) {
			float *rp = AP_F4(this->m_pHMParts[ref].m_RotationPos.m_Vector);
			float *m1c3 = AP_F4(m1.m_Matrix.col[3]);
			float *m2c3 = AP_F4(m2.m_Matrix.col[3]);
			for (int i = 0; i < 4; i++) {
				m1c3[i] = rp[i];
			}
			for (int i = 0; i < 3; i++) {
				m2c3[i] = 0.0f - rp[i];
			}
			m2c3[3] = 1.0f;
			MAm4 a = m1 * holder->m_MParts[ref].data.m_trans;
			MAm4 b = a * m2;
			*out = *next[-1] * b;
		}
		else {
			if (!haveInverse) {
				haveInverse = true;
				MAm4 vm = this->GetMatrix();
				m4VehicleMatrixI.invertRotateTranslate(vm);
			}
			*out = m4VehicleMatrixI * holder->m_MParts[ref].data.m_trans;
		}
		*next = out;
		next = next + (1 - (int)node->pop);
		node = node + 1;
	} while (node->part != 0xffffffffu);
}

// 0x2f1118 CVehicle::CriticalStrike
void CVehicle::CriticalStrike(bool bullet) {
  cNetworkVehicleTransmitterWrapper *this_00;
  bool bVar1;
  float fVar2;
  
  if (((((((this->m_piSpecification).m_pPointer)->m_Engine).ispresent != false) && ((this->m_EngineDamage).fuse <= 0.0f)) && (this->m_bExploded == false)) && (this->m_bKaboomed == false)) {
    bVar1 = false;
    if (this->m_PhysicsPri == eVehicleControlHighestPlayer) {
      bVar1 = ((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->IsCheatActive(eCheat_Invincibility);
    }
    if (bVar1 == false) {
      bVar1 = false;
      if (this->m_PhysicsPri == eVehicleControlHighestPlayer) {
        bVar1 = ((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->IsCheatActive(eCheat_IndestructableCars);
      }
      if (bVar1 == false) {
        if (bullet) {
          if (2 < (uint)this->m_PhysicsPri || this->m_PhysicsPri == eVehicleControlHighestPriority)
          {
            if (this->m_bDoesntBlowUpWhenShotUp == false) {
              (this)->Kaboom();
              return;
            }
            return;
          }
        }
        else {
          fVar2 = (((CIVehicleManager *)(this->m_piManager).m_pPointer))->CIVehicleManager::GetRandom();
          if (0.375f <= fVar2) {
            return;
          }
        }
        fVar2 = (((CIVehicleManager *)(this->m_piManager).m_pPointer))->CIVehicleManager::GetRandom();
        this_00 = this->m_pNetworkWrapper;
        fVar2 = fVar2 + fVar2 + 4.0f;
        (this->m_EngineDamage).fuse = fVar2;
        if (this_00 != nullptr) {
          this_00->NotifyCriticalStrike(fVar2);
        }
      }
    }
  }
  return;
}

// 0x2f1280 CVehicle::Kaboom
void CVehicle::Kaboom() {
	if (this->m_bExploded != false || this->m_bKaboomed != false) {
		return;
	}
	MAv4 position = this->GetPosition();
	if (this->m_ESoft == 0.0f) {
		this->m_ESoft = 0.1f;
	}
	float randomX = ((CIVehicleManager *)this->m_piManager.m_pPointer)->CIVehicleManager::GetRandom() - 0.5f;
	randomX = randomX + randomX;
	float randomZ = ((CIVehicleManager *)this->m_piManager.m_pPointer)->CIVehicleManager::GetRandom() - 0.5f;
	float invLength = 1.0f / sqrtf(randomX * randomX + 0.0f + randomZ * randomZ + 0.0f);
	float boundsX = this->m_piSpecification.m_pPointer->m_Bounds[0];
	MAv3 blastPosition;
	AP_F4(blastPosition.m_Vector)[0] = AP_F4(position.m_Vector)[0] + randomX * invLength * boundsX;
	AP_F4(blastPosition.m_Vector)[1] = AP_F4(position.m_Vector)[1] + -0.75f;
	AP_F4(blastPosition.m_Vector)[2] = AP_F4(position.m_Vector)[2] + randomZ * invLength * boundsX;
	AP_F4(blastPosition.m_Vector)[3] = 0.0f;
	((Ckillkillkill *)(_7hamster_g_aSingletons[0x6b]))->Explosion(blastPosition, 4.0f, 8.5f, (EWeapons)6, (tCSfxExplosionType)2, CAutoPtr_const_IVehicle_int_{nullptr});
	if (this->m_bExploded == false) {
		this->Explode();
	}
	this->m_bKaboomed = true;
}

// 0x2f1428 CVehicle::Explode
void CVehicle::Explode() {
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
							pChassisCol = (PHcollisionModel *)phGetModel((MMmodelList *)this->m_pModels, (int)p->m_PhysicsModelRef);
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
}

// 0x2f1cf0 CVehicle::DetachWheel
void CVehicle::DetachWheel(struct SNewVehicleHierarchyPart &wpart, struct MAm4 &m4VehicleMatrix) {
	// Rewritten from the asm (0x2f1cf0). Lanes the asm leaves unset (qmtc2 upper words) are taken as 0.
	if (wpart.m_MovingPartRef == -1) {
		return;
	}
	auto wheelIndex = [](uint sub) -> int {
		switch (sub) {
		case 0x1e: return 1;
		case 0x1b: return 2;
		case 0x1d: return 3;
		case 0x2b: return 4;
		case 0x2a: return 5;
		case 0x89: return 6;
		case 0x8a: return 7;
		default: return 0;
		}
	};
	MAm4 noTrans = m4VehicleMatrix;
	for (int r = 0; r < 4; r++) {
		AP_F4(noTrans.m_Matrix.col[3])[r] = (r == 3) ? 1.0f : 0.0f;
	}
	PHobject *carPhys = this->m_piHandling.m_pPointer->GetPhysicsObject();
	this->StepFlattenHierarchy();
	MAm4 *partFlat = &m4VehicleMatrix;
	if (this->m_pMParts != nullptr) {
		partFlat = &this->m_pMParts->m_FlatHierarchy[wpart.m_MovingPartRef];
	}
	bool shot = false;
	if (this->m_piSpecification.m_pPointer->m_damagewheelpart != -1) {
		shot = this->m_damagewheels.damagewheel[wheelIndex(wpart.m_eSubType)].bShot;
	}
	MAm4 phystrans;
	for (int c = 0; c < 4; c++) {
		for (int r = 0; r < 4; r++) {
			AP_F4(phystrans.m_Matrix.col[c])[r] = (c == r) ? 1.0f : 0.0f;
		}
	}
	float *rp = AP_F4(this->m_pHMParts[wpart.m_MovingPartRef].m_RotationPos.m_Vector);
	for (int r = 0; r < 3; r++) {
		AP_F4(phystrans.m_Matrix.col[3])[r] = rp[r];
	}
	AP_F4(phystrans.m_Matrix.col[3])[3] = 1.0f;
	PHobject *pPhys = nullptr;
	uint modelRef;
	if (shot) {
		modelRef = this->m_pParts[this->m_piSpecification.m_pPointer->m_damagewheelpart].m_PhysicsModelRef;
	}
	else {
		modelRef = wpart.m_PhysicsModelRef;
	}
	MAm4 temp;
	PHcollisionModel *model = (PHcollisionModel *)phGetModel((MMmodelList *)this->m_pModels, (int)modelRef);
	if (model != nullptr && 0 < phCMGetCount(model) && phCMGetPrimitive(model, 0) != nullptr) {
		MAm4 local = *partFlat * phystrans;
		temp = m4VehicleMatrix * local;
		MAq tempq = MAq::construct(temp);
		MAv3 tempv;
		for (int r = 0; r < 3; r++) {
			AP_F4(tempv.m_Vector)[r] = vu0_add(0.0f, AP_F4(temp.m_Matrix.col[3])[r]);   // vadd vf0+ (asm 0x2f1f94)
		}
		AP_F4(tempv.m_Vector)[3] = 0.0f;
		phObjectCreate(g_physics_engine, model, &tempv, &tempq, &pPhys);
		if (pPhys == nullptr) {
			goto done;
		}
		MAv3 MOI;
		AP_F4(MOI.m_Vector)[0] = 1.0f;
		AP_F4(MOI.m_Vector)[1] = 1.0f;
		AP_F4(MOI.m_Vector)[2] = 1.0f;
		AP_F4(MOI.m_Vector)[3] = 0.0f;
		phObjectMassSet(pPhys, 10.0f);
		phObjectMassTensorSet(pPhys, &MOI);
		MAv3 CAV, TV;
		phObjectGetAngularVelocity(carPhys, &CAV);
		phObjectGetVelocity(carPhys, &TV);
		float *cav = AP_F4(CAV.m_Vector);
		float *tv = AP_F4(TV.m_Vector);
		float *pr = AP_F4(phystrans.m_Matrix.col[3]);
		float r4[4];
		for (int r = 0; r < 4; r++) {
			r4[r] = ((AP_F4(noTrans.m_Matrix.col[0])[r] * pr[0] + AP_F4(noTrans.m_Matrix.col[1])[r] * pr[1]) + AP_F4(noTrans.m_Matrix.col[2])[r] * pr[2]) + AP_F4(noTrans.m_Matrix.col[3])[r] * pr[3];
		}
		for (int r = 0; r < 3; r++) {
			r4[r] = vu0_add(0.0f, r4[r]);   // vadd vf0+ (asm 0x2f2068)
		}
		r4[3] = 0.0f;
		float len = (cav[0] * cav[0] + cav[1] * cav[1]) + cav[2] * cav[2];
		if (9.9999994e-11f <= len) {
			float k = 1.0f / sqrtf(len);
			float ax[4];
			for (int r = 0; r < 4; r++) {
				ax[r] = cav[r] * k;
			}
			float d = (ax[0] * r4[0] + ax[1] * r4[1]) + ax[2] * r4[2];
			for (int r = 0; r < 3; r++) {
				r4[r] = r4[r] - ax[r] * d;
			}
			// vopmula/vopmsub: CAV x r
			float cx = cav[1] * r4[2] - r4[1] * cav[2];
			float cy = cav[2] * r4[0] - r4[2] * cav[0];
			float cz = cav[0] * r4[1] - r4[0] * cav[1];
			tv[0] = tv[0] + cx;
			tv[1] = tv[1] + cy;
			tv[2] = tv[2] + cz;
			tv[3] = tv[3] + ax[3];
		}
		int idx = wheelIndex(wpart.m_eSubType);
		float push = (idx == 3 || idx == 5 || idx == 2 || idx == 6) ? 2.5f : -2.5f;
		float *c0 = AP_F4(m4VehicleMatrix.m_Matrix.col[0]);
		// vadd vf0+ (asm 0x2f21cc/0x2f21e0, 0x2f22e8/0x2f2320)
		float x[3] = {vu0_add(0.0f, c0[0]), vu0_add(0.0f, c0[1]), vu0_add(0.0f, c0[2])};
		for (int r = 0; r < 3; r++) {
			tv[r] = tv[r] + x[r] * push;
		}
		float speed;
		if (idx == 0 || idx == 2) {
			speed = this->m_piHandling.m_pPointer->GetFrontWheelSpeed();
		}
		else {
			speed = this->m_piHandling.m_pPointer->GetRearWheelSpeed();
		}
		for (int r = 0; r < 3; r++) {
			cav[r] = cav[r] + x[r] * speed;
		}
		phObjectVelocitySet(pPhys, &TV);
		phObjectAngularVelocitySet(pPhys, &CAV);
		phObjectCollisionGroupSet((PHbaseObj *)pPhys, 2);
		phObjectSetLineCheck((PHbaseObj *)pPhys, 0xcf);
	}
	if (pPhys != nullptr) {
		temp.invertRotateTranslate(phystrans);
		if (wpart.m_InstancePartRef != -1) {
			MAm4 t2 = temp * this->m_pIParts[wpart.m_InstancePartRef].m_Trans;
			temp = t2;
		}
		uint32 type = (uint32)((CVehicleSpecification *)this->GetSpecification().m_pPointer)->GetVehicleType();
		SCreateVehiclePanel1 panel_frag;
		panel_frag.m_physical.m_graphics_to_physics = &temp;
		panel_frag.m_physical.m_physics_object = pPhys;
		panel_frag.m_physical.m_model_handle.handle_m = (((type & 0xfff) * 0x7c + 0x2001 + ((type >> 0xc) & 0xf)) << 0x10) | ((uint)wpart.m_ModelHandle & 0x3ff);
		panel_frag.m_physical.m_region_id.xz = 0xffffffffu;
		panel_frag.m_physical.m_prop_overrides.m_overrides = 0;
		panel_frag.m_physical.m_pre_collision_callbacks = false;
		panel_frag.m_rgba_colour = this->m_Tint;
		panel_frag.m_zone2 = 0.0f;
		panel_frag.m_substance = 0;
		panel_frag.m_morphable = false;
		panel_frag.m_zone1 = 0.0f;
		void_FragmentManager *fm = (void_FragmentManager *)_7hamster_g_aSingletons[0x59];
		fm->CreateFragmentImpl(panel_frag, fm->m_vehicle_panel, nullptr);
	}
done:
	{
		int idx = wheelIndex(wpart.m_eSubType);
		this->m_damagewheels.damagewheel[idx].bOff = true;
		this->m_damagewheels.bTouched = true;
	}
}

// 0x2f2588 CVehicle::WheelDetachFromImpact
void CVehicle::WheelDetachFromImpact(struct MAm4 &m4VehicleMatrix, struct MAv4 colpoint, MAreal impulseL) {
	if (((CVehicleSpecification *)(this->m_piSpecification.m_pPointer))->CVehicleSpecification::VehicleWheelsAreUndetachable()) {
		return;
	}
	bool indestructible = false;
	if (this->m_PhysicsPri == eVehicleControlHighestPlayer) {
		indestructible = ((CProfileSettings *)(_7hamster_g_aSingletons[0xa1]))->CProfileSettings::IsCheatActive(eCheat_IndestructableCars);
	}
	if (indestructible) {
		return;
	}
	float hitStrength = impulseL * this->m_ISoft * this->m_WSoft *
	                    BITCAST(float, this->m_pParams->m_TweakVals[0x8b].data) *
	                    BITCAST(float, this->m_pParams->m_TweakVals[0xbd].data) * 0.01f;
	hitStrength = hitStrength < 1.0f ? hitStrength : 1.0f;
	if (hitStrength < 0.25f) {
		return;
	}
	int hitWheel = -1;
	float bestDistSq = 4.0f;
	SNewVehicleHierarchyPart *hitWheelPart = nullptr;
	for (sVisitNode *node = this->m_pWheelsVL; node->part != 0xffffffff; node++) {
		SNewVehicleHierarchyPart *part = this->m_pParts + node->part;
		if (part->m_eType != 2) {
			continue;
		}
		int wheelIndex;
		switch (part->m_eSubType) {
		case 0x1b: wheelIndex = 2; break;
		case 0x1c: wheelIndex = 0; break;
		case 0x1d: wheelIndex = 3; break;
		case 0x1e: wheelIndex = 1; break;
		case 0x2a: wheelIndex = 5; break;
		case 0x2b: wheelIndex = 4; break;
		case 0x89: wheelIndex = 6; break;
		case 0x8a: wheelIndex = 7; break;
		default: wheelIndex = 0; break;
		}
		IVehicleSpecificationInternal *spec = this->m_piSpecification.m_pPointer;
		MAv4 rideHeight;
		if (this->m_pParams == nullptr) {
			rideHeight = spec->m_RideHeight[wheelIndex];
		} else {
			rideHeight = CVehicleSpecification::GetRideheightAdjust((eWheelIndex)wheelIndex, spec->m_htype, this->m_pParams);
		}
		float distSq = 0.0f;
		for (int lane = 0; lane < 4; lane++) {
			float diff = (AP_F4(spec->m_WheelPositions[wheelIndex].m_Vector)[lane] + AP_F4(rideHeight.m_Vector)[lane]) - AP_F4(colpoint.m_Vector)[lane];
			distSq = distSq + diff * diff;
		}
		if (distSq < bestDistSq) {
			hitWheel = wheelIndex;
			bestDistSq = distSq;
			hitWheelPart = part;
		}
	}
	if (hitWheel != -1 && this->m_damagewheels.damagewheel[hitWheel].bOff == false) {
		CVehicle__sDamageWheelHolder__sDamageWheel &wheel = this->m_damagewheels.damagewheel[hitWheel];
		if (wheel.nocollide <= 0.0f) {
			wheel.cdamage = wheel.cdamage + hitStrength;
			wheel.nocollide = 0.25f;
			if (1.5f <= wheel.cdamage) {
				this->DetachWheel(*hitWheelPart, m4VehicleMatrix);
				if (((CVehicleSpecification *)(this->m_piSpecification.m_pPointer))->CVehicleSpecification::VehicleBreaksDownWhenWheelLost()) {
					this->m_IDBar = 1.0f;
				}
			}
		}
	}
}

// 0x2f28e8 CVehicle::RegisterBulletHit
bool CVehicle::RegisterBulletHit(struct MAv4 &contactpos, struct MAv4 &contactnorm, float unused2, float unused3, float unused4, float hitdistance) {
	// Hand-written from the asm (0x2f28e8). The 3rd parameter (unused2) is the hit distance (dpl.h's
	// IVehicle::RegisterBulletHit names it `distance`; the asm compares it with 30.0).
	// VU0 matrix * vector: ACC = c0*x, += c1*y, += c2*z, result = ACC + c3*w (same accumulation order).
	auto mulv = [](MAm4 &m, const float v[4], float out[4]) {
		const float *c0 = AP_F4(m.m_Matrix.col[0]), *c1 = AP_F4(m.m_Matrix.col[1]);
		const float *c2 = AP_F4(m.m_Matrix.col[2]), *c3 = AP_F4(m.m_Matrix.col[3]);
		for (int k = 0; k < 4; k++) {
			out[k] = c0[k] * v[0] + c1[k] * v[1] + c2[k] * v[2] + c3[k] * v[3];
		}
	};
	auto blockedByArmour = [this]() -> bool {
		if (this->m_bIsBulletProof) {
			return true;
		}
		return this->m_pChav != nullptr && ((this->m_pChav->KitParts >> 0xe) & 1) != 0;
	};
	float distance = unused2;
	bool bOnGlass = false;
	bool bFoundAny = false;
	if (this->m_pBullets == nullptr) {
		return !blockedByArmour();
	}
	bool bwheelshot = false;
	this->StepFlattenHierarchy();
	MAm4 *matstack[64];   // cFixedStack<MAm4 *, 8> on the PS2 (no overflow check there either)
	matstack[0] = nullptr;
	MAm4 **pNext = &matstack[1];
	MAm4 *midtrans = this->m_pMParts != nullptr ? this->m_pMParts->m_FlatHierarchy : nullptr;
	MAm4 m4VehicleMatrix = this->m_piQueryHandling.m_pPointer->GetMatrix();
	this->CorrectVehicleOrigin(m4VehicleMatrix);
	MAm4 m4VehicleInverse;
	m4VehicleInverse.invertRotateTranslate(m4VehicleMatrix);
	float *ori = AP_F4(colpoint_ori.m_Vector);
	{
		const float *cp = AP_F4(contactpos.m_Vector);
		float v[4] = {vu0_add(0.0f, cp[0]), vu0_add(0.0f, cp[1]), vu0_add(0.0f, cp[2]), 1.0f};   // vadd vf0+ (asm 0x2f29ec)
		mulv(m4VehicleInverse, v, ori);
		ori[3] = 0.0f;
	}

	// ---- tyres ----
	bool invincible = this->m_bInvincibleTyres ||
		(this->m_pChav != nullptr && ((this->m_pChav->KitParts >> 0xd) & 1) != 0);
	if (!invincible && distance <= 30.0f && this->m_piSpecification.m_pPointer->m_damagewheelpart != -1) {
		for (uint32 i = 0; i < 8; i++) {
			IVehicleSpecificationInternal *spec = this->m_piSpecification.m_pPointer;
			if (spec->m_bWheelIsValid[i] == 0 || this->m_damagewheels.damagewheel[i].bShot ||
			    this->m_damagewheels.damagewheel[i].bOff) {
				continue;
			}
			MAv4 rh;
			if (this->m_pParams == nullptr) {
				rh = spec->m_RideHeight[i];
			} else {
				rh = CVehicleSpecification::GetRideheightAdjust((eWheelIndex)i, spec->m_htype, this->m_pParams);
			}
			const float *wp = AP_F4(spec->m_WheelPositions[i].m_Vector);
			const float *r = AP_F4(rh.m_Vector);
			float p[4] = {wp[0] + r[0], wp[1] + r[1], wp[2] + r[2], 1.0f};
			float q[4];
			mulv(m4VehicleMatrix, p, q);
			const float *cp = AP_F4(contactpos.m_Vector);
			float d[4] = {q[0] - cp[0], q[1] - cp[1], q[2] - cp[2], q[3] - cp[3]};
			float d2 = d[0] * d[0] + d[1] * d[1] + d[2] * d[2] + d[3] * d[3];
			float radius = this->m_piSpecification.m_pPointer->m_WheelRadii[i];
			if (d2 < radius * radius) {
				bwheelshot = true;
				this->m_damagewheels.damagewheel[i].bShot = true;
				this->m_damagewheels.bTouched = true;
				phObjectWakeUp((PHbaseObj *)this->m_piHandling.m_pPointer->GetPhysicsObject());
			}
		}
	}
	if (bwheelshot) {
		return false;
	}

	// ---- bullet holes ----
	if (this->m_pBulletHoleMgr == nullptr) {
		this->GetBulletHolder();
	}
	if (this->m_pBulletHoleMgr == nullptr) {
		return !blockedByArmour();
	}
	float minDist = 10000.0f;
	this->GetDamageSectionHolderIfNecessary();
	float minDist2 = minDist;
	SNewVehicleHierarchyPart *parts = (SNewVehicleHierarchyPart *)(this->m_pHierarchy + 1);
	sVisitNode *walker = this->m_pPanelsVL;
	unsigned int *traversalLUT = this->m_piSpecification.m_pPointer->m_TraversalLUT;
	bool bHitEngine = false;
	uint32 minI = 0xffffffff;
	uint32 minP = 0;
	cDamageSection *pminDSec = nullptr;
	cBulletDataReader reader;
	reader.m_pHeader = this->m_pBullets;
	reader.m_pBullets = nullptr;
	reader.FindBullets();
	uint32 minI2 = 0xffffffff;
	cDamageSection *pminDSec2 = nullptr;
	sCosmeticInfo *engine = &this->m_piSpecification.m_pPointer->m_Engine;
	MAm4 MPI;
	for (; walker->part != 0xffffffff; walker++) {
		SNewVehicleHierarchyPart *part = &parts[walker->part];
		if (this->m_pMParts != nullptr) {
			if (part->m_MovingPartRef != -1) {
				*pNext++ = midtrans + part->m_MovingPartRef;
			}
			if (part->m_DamagePartRef == -1 || !(part->m_DamagePartRef < this->m_NumDS)) {
				pNext -= walker->pop;
				continue;
			}
		}
		int16 dref = part->m_DamagePartRef;
		cDamageSection *ds = (this->m_pDSecs != nullptr && dref != -1) ? &this->m_pDSecs->m_DSecs[dref] : nullptr;
		SNewVehicleHierarchyDamagingPart *dpart = dref != -1 ? &this->m_pDParts[dref] : nullptr;
		bool fp = false;
		float colpoint[4] = {ori[0], ori[1], ori[2], ori[3]};
		if (ds != nullptr) {
			fp = !((uint16)ds->state < 4);
		}
		MAm4 *top = pNext[-1];
		if (top != nullptr && !fp) {
			MPI.invertRotateTranslate(*top);
			float v[4] = {ori[0], ori[1], ori[2], 1.0f};
			mulv(MPI, v, colpoint);
			colpoint[3] = 0.0f;
		}
		PHcollisionModel *model = (PHcollisionModel *)phGetModel((MMmodelList *)this->m_pModels, (int)(uint16)part->m_PhysicsModelRef);
		if (model != nullptr && phCMGetCount(model) > 0) {
			PHprimitive *prim = phCMGetPrimitive(model, 0);
			float diff[4];
			if (ds == nullptr || ds->pPhys == nullptr) {
				MPI.invertRotateTranslate(dpart->m_PhysTrans);
				MAm4 *T = (MAm4 *)phCMPrimitiveGetTransformPtr(prim);
				MAm4 M = MPI.operator*(*T);
				const float *c3 = AP_F4(M.m_Matrix.col[3]);
				diff[0] = c3[0] - colpoint[0];
				diff[1] = c3[1] - colpoint[1];
				diff[2] = c3[2] - colpoint[2];
				diff[3] = 0.0f - colpoint[3];
			} else {
				const float *pp = phObjectPosition((PHbaseObj *)ds->pPhys);
				float v[4] = {pp[0], pp[1], pp[2], 1.0f};
				float w[4];
				mulv(m4VehicleInverse, v, w);
				diff[0] = w[0] - colpoint[0];
				diff[1] = w[1] - colpoint[1];
				diff[2] = w[2] - colpoint[2];
				diff[3] = 0.0f - colpoint[3];
			}
			MAv3 vec;
			phCMPrimitiveGetBox(prim, &vec);
			const float *bx = AP_F4(vec.m_Vector);
			float radius = __builtin_sqrtf(bx[0] * bx[0] + bx[1] * bx[1] + bx[2] * bx[2]);
			float d2 = diff[0] * diff[0] + diff[1] * diff[1] + diff[2] * diff[2];
			if (dref == engine->DPID && dref != -1 && d2 <= radius * radius * 1.5625f) {
				bHitEngine = true;
			}
			if (d2 <= radius * radius * 2.25f) {
				uint32 p = traversalLUT[dref];
				uint32 *hdr = reader.m_pHeader;
				if (p < hdr[1]) {
					uint32 start = hdr[p + 2];
					auto count = [&]() -> uint32 {
						return p + 1 < hdr[1] ? hdr[p + 3] - hdr[p + 2] : hdr[0] - hdr[p + 2];
					};
					if (count() != 0) {
						SBullet *bullet = reader.m_pBullets + hdr[p + 2];
						for (uint32 i = 0; i < count(); i++, bullet++) {
							MAv4 c = bullet->CleanPos();
							const float *cc = AP_F4(c.m_Vector);
							float dx = cc[0] - colpoint[0], dy = cc[1] - colpoint[1], dz = cc[2] - colpoint[2];
							float bd2 = dx * dx + dy * dy + dz * dz;
							if (bd2 < minDist && bd2 < 0.140625f) {
								bFoundAny = true;
								uint32 idx = start + i;
								if (this->m_pBulletHoleMgr->m_BulletHoleBkt[idx] == 0xff) {
									minDist = bd2;
									minI = idx;
									minP = p;
									pminDSec = ds;
								} else if (bd2 < minDist2) {
									minI2 = idx;
									minDist2 = bd2;
									pminDSec2 = ds;
								}
								bOnGlass = bullet->m_bIsOnGlass != 0 || fp;
							}
						}
					}
				}
			}
		}
		if (this->m_pMParts != nullptr) {
			pNext -= walker->pop;
		}
	}

	// ---- engine ----
	if (bHitEngine) {
		const float *ep = AP_F4(engine->pos.m_Vector);
		float dx = ori[0] - ep[0], dy = ori[1] - ep[1], dz = ori[2] - ep[2];
		if (4.0f < dx * dx + dy * dy + dz * dz) {
			bHitEngine = false;
		}
		if (bHitEngine && this->GetDamageSectionHolderIfNecessary()) {
			cDamageSection &eds = this->m_pDSecs->m_DSecs[engine->DPID];
			if (eds.Bdamage < 1.0f) {
				eds.Bdamage = eds.Bdamage + 0.083333336f;
			}
		}
	}
	bool cheat = false;
	if (this->m_PhysicsPri == 1) {
		cheat = ((CProfileSettings *)_7hamster_g_aSingletons[0xa1])->CProfileSettings::IsCheatActive(eCheat_Invincibility);
	}
	if (!cheat) {
		cheat = false;
		if (this->m_PhysicsPri == 1) {
			cheat = ((CProfileSettings *)_7hamster_g_aSingletons[0xa1])->CProfileSettings::IsCheatActive(eCheat_IndestructableCars);
		}
		if (!cheat) {
			float immunity = 1.0f;
			uint32 pri = (uint32)this->m_PhysicsPri;
			if (pri < 3 && pri != 0) {
				immunity = GetPlayerVehicleBulletImmunity();
			}
			float bp = ((CVehicleSpecification *)this->m_piSpecification.m_pPointer)->VehicleBulletproofness();
			float bar = this->m_BDBar + bp * (this->m_BSoft * 0.033333335f) * immunity;
			bar = bar < 1.0f ? bar : 1.0f;   // min.s
			bar = bar > 0.0f ? bar : 0.0f;   // max.s
			this->m_BDBar = bar;
		}
	}
	if (1.0f <= this->CVehicle::QueryVehicleDamageInternal()) {
		this->CriticalStrike(true);
	}
	CSfxBulletImpact *impact = nullptr;
	CSfxSparks *sparks = nullptr;
	if (!(this->m_bDamageFXEmbargo > 0)) {
		impact = ((CISFXServer *)this->m_piSFXServer.m_pPointer)->GetBulletImpactFX();
		sparks = ((CISFXServer *)this->m_piSFXServer.m_pPointer)->GetSparksFX();
	}
	const float *cp = AP_F4(contactpos.m_Vector);
	const float *cn = AP_F4(contactnorm.m_Vector);
	if (minI != 0xffffffff) {
		SBullet *bullet = &reader.m_pBullets[minI];
		bOnGlass = bullet->m_bIsOnGlass != 0;
		if (pminDSec != nullptr) {
			pminDSec->Bdamage = pminDSec->Bdamage + 0.083333336f;
		}
		gpBulletedVehicle = this;
		this->m_pBulletHoleMgr->AddBulletHole((int)minI, (int)minP, pminDSec, reader, this->m_RenderingPri, impact, m4VehicleMatrix, this);
		gpBulletedVehicle = nullptr;
		sLampInfo *lamps = ((CVehicleSpecification *)this->m_piSpecification.m_pPointer)->GetLampInfo();
		for (int k = 0; k < 20; k++) {
			if (!lamps[k].info.ispresent) {
				continue;
			}
			MAv4 c = bullet->CleanPos();
			const float *cc = AP_F4(c.m_Vector);
			const float *lp = AP_F4(lamps[k].info.pos.m_Vector);
			float dx = cc[0] - lp[0], dy = cc[1] - lp[1], dz = cc[2] - lp[2];
			if (dx * dx + dy * dy + dz * dz <= 0.0225f) {
				if (!this->m_Lamps[k].bBroke) {
					this->m_Lamps[k].SmashIt(this, lamps[k].type);
				}
				this->m_Lamps[k].bBroke = true;
			}
		}
	} else {
		if (minI2 != 0xffffffff) {
			if (pminDSec2 != nullptr) {
				pminDSec2->Bdamage = pminDSec2->Bdamage + 0.083333336f;
			}
			if (reader.m_pBullets[minI2].m_bIsOnGlass != 0 && pminDSec2 != nullptr) {
				sDamageWindow &win = pminDSec2->window;
				if (win.hits < 3) {
					win.hits = win.hits + 1;
				}
				if (!(win.hits < 2) && (uint8)win.state == 0) {
					pminDSec2->SetWindowState(eFrosty, this, false);
				}
				if (!(win.hits < 3) && (uint8)win.state < 2) {
					pminDSec2->SetWindowState(eSmashed, this, false);
				}
			}
		}
		if (impact != nullptr || sparks != nullptr) {
			bool boom = false;
			bool doSparks = true;
			if (impact != nullptr) {
				impact->SetImpactColor(CSFXBULLETIMPACT_TRANSPARENT_WHITE);
			}
			if (minI2 != 0xffffffff) {
				boom = true;
				if (pminDSec2 != nullptr && reader.m_pBullets[minI2].m_bIsOnGlass != 0) {
					doSparks = false;
					if (!((uint8)pminDSec2->window.state < 2)) {
						boom = false;
					}
				}
			}
			if (boom) {
				if (impact != nullptr) {
					impact->Booom(cp[0], cp[1], cp[2], cn[0], cn[1], cn[2]);
				}
				if (sparks != nullptr && doSparks) {
					sparks->Booom(cp[0], cp[1], cp[2], cn[0], cn[1], cn[2], 1.0f);
				}
			}
		}
	}

	// ---- panel knocked loose / off ----
	cDamageSection *pd = minI != 0xffffffff ? pminDSec : (minI2 != 0xffffffff ? pminDSec2 : nullptr);
	if (pd != nullptr && 0.25f < pd->GetBulletDamage()) {
		uint32 dsid = (uint32)(pd - this->m_pDSecs->m_DSecs);
		SNewVehicleHierarchyPart &dp = this->m_pParts[this->m_pDPLUT[dsid]];
		bool isDoor = dp.m_eType == 1 && (uint16)(dp.m_eSubType - 0x23) < 2;
		if (isDoor) {
			eDSstate target = (eDSstate)0;
			bool act = false;
			if ((uint16)pd->state == 0) {
				if (ori[0] < 0.0f) {
					float v = pd->damage[1] + 0.1f;
					pd->damage[0] = v < 1.0f ? v : 1.0f;
				} else {
					float v = pd->damage[0] + 0.1f;
					pd->damage[1] = v < 1.0f ? v : 1.0f;
				}
				target = (eDSstate)3;
				act = true;
			} else if ((uint16)pd->state == 3 && 0.675f < pd->GetBulletDamage()) {
				if ((((uint16)pd->flags >> 2) & 1) != 0 && ori[0] < 0.0f) {
					act = true;
				} else if (0.0f <= ori[0]) {
					act = true;
				}
				target = (eDSstate)4;
			}
			if (act) {
				if (this->GetDamageSectionHolderIfNecessary() && this->GetMovingPartHolderIfNecessary() && dsid != 0xffffffff) {
					this->CVehicle::GetFlattenedPartTransform((int32)this->m_pDPLUT[dsid], MPI);
					this->m_pDSecs->GetDSec(dsid).DSstatechange(target, this, MPI, true, nullptr, false);
				}
				phObjectWakeUp((PHbaseObj *)this->m_piHandling.m_pPointer->GetPhysicsObject());
			}
		}
	}
	if (blockedByArmour()) {
		return false;
	}
	return bFoundAny ? bOnGlass : true;
}

// 0x2f3ac0 CVehicle::sAnimatingPanel::Init
void CVehicle__sAnimatingPanel::Init(struct sOpenTheDoor *pParams, struct CAutoPtr_const_IVehicleSpecificationInternal_int_ piSpecification) {
	// Rewritten from the asm (0x2f3ac0).
	this->params = *pParams;
	float t = this->params.time;
	float twice = fabsf(t + t);
	if (fabsf(t) < ((twice < 1.0f) ? 1.0f : twice) * 5e-06f) {
		this->params.time = 0.008333334f;
	}
	t = this->params.time;
	this->ootimefull = 1.0f / t;
	this->params.time = t - 0.008333334f;
	float axis[4] = {0.0f, 1.0f, 0.0f, 0.0f};
	const IVehicleSpecificationInternal *spec = piSpecification.m_pPointer;
	int n = (int)spec->m_pNewHeader->m_uiNumParts;
	SNewVehicleHierarchyPart *part = spec->m_pNewParts;
	for (; n > 0; n--, part++) {
		if (part->m_eType == 1 && (uint)this->params.partID == (uint)part->m_eSubType && part->m_MovingPartRef != -1) {
			SNewVehicleHierarchyMovingPart *mp = ((CVehicleSpecification *)spec)->GetMovingParts();
			float *ra = AP_F4(mp[part->m_MovingPartRef].m_RotationAxis.m_Vector);
			axis[0] = 0.0f + ra[0];
			axis[1] = 0.0f + ra[1];
			axis[2] = 0.0f + ra[2];
			axis[3] = 0.0f;
			break;
		}
	}
	if (!pParams->isslidingdoor) {
		float inv = 1.0f / sqrtf((axis[0] * axis[0] + axis[1] * axis[1]) + axis[2] * axis[2]);
		float an[4];
		for (int i = 0; i < 4; i++) {
			an[i] = axis[i] * inv;
		}
		MAv3 zero;
		for (int i = 0; i < 4; i++) {
			AP_F4(zero.m_Vector)[i] = 0.0f;
		}
		auto rot = [&](float angle, MAm4 &out) {
			float h = angle * 1.5707964f * 0.5f;
			float s = vu0_sin(h);
			float c = vu0_cos(h);
			MAq q;
			AP_F4(q.m_Quaternion)[0] = an[0] * s;
			AP_F4(q.m_Quaternion)[1] = an[1] * s;
			AP_F4(q.m_Quaternion)[2] = an[2] * s;
			AP_F4(q.m_Quaternion)[3] = 1.0f * c;
			MAm4 m;
			m.initFromQandV3(q, zero);
			out = m;
		};
		rot(this->params.startangle, this->from);
		rot(this->params.endangle, this->to);
	}
	float oot = this->ootimefull;
	for (int i = 0; i < 4; i++) {
		AP_F4(this->vel.m_Vector)[i] = (AP_F4(this->to.m_Matrix.col[3])[i] - AP_F4(this->from.m_Matrix.col[3])[i]) * oot;
		AP_F4(this->avel.m_Vector)[i] = 0.0f;
	}
	float best = 1.0f;
	uint idx = 3;
	for (uint i = 0; i < 3; i++) {
		float *a = AP_F4(this->to.m_Matrix.col[i]);
		float *b = AP_F4(this->from.m_Matrix.col[i]);
		float d = ((a[0] * b[0] + a[1] * b[1]) + a[2] * b[2]) + a[3] * b[3];
		if (fabsf(d - 1.0f) < 1e-05f) {
			idx = i;
		}
		if (d < best) {
			best = d;
			if (1e-05f <= fabsf(d + 1.0f)) {
				float *av = AP_F4(this->avel.m_Vector);
				av[0] = b[1] * a[2] - a[1] * b[2];
				av[1] = b[2] * a[0] - a[2] * b[0];
				av[2] = b[0] * a[1] - a[0] * b[1];
				av[3] = 0.0f;
				// PS2 FPU: sqrt.s of a negative (|d| > 1, non-orthonormal input) gives sqrt(|x|), PC gives NaN
				float ang;
				if (d < 0.0f) {
					float x = -d;
					ang = 3.1415927f - (((x * -0.0187293f + 0.074261f) * x - 0.2121144f) * x + 1.5707288f) * sqrtf(1.0f - x);
				}
				else {
					ang = (((d * -0.0187293f + 0.074261f) * d - 0.2121144f) * d + 1.5707288f) * sqrtf(1.0f - d);
				}
				float k = ang * this->ootimefull;
				for (int j = 0; j < 4; j++) {
					av[j] = av[j] * k;
				}
			}
		}
	}
	if (best <= -0.99999f && idx < 3) {
		float *c = AP_F4(this->from.m_Matrix.col[idx]);
		float oot2 = this->ootimefull;
		for (int j = 0; j < 4; j++) {
			AP_F4(this->avel.m_Vector)[j] = (c[j] * 3.1415927f) * oot2;
		}
	}
}

// 0x2f4018 CVehicle::QueryVehicleDamageInternal
MAreal CVehicle::QueryVehicleDamageInternal() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal dmg;
  bool bVar1;
  bool *pbVar2;
  float dmg;
  
  if (this->m_bExploded == false) {
    pbVar2 = &this->m_bDead;
    dmg = this->m_IDBar + this->m_BDBar;
    dmg = (dmg < 1.0f) ? dmg : 1.0f;   // min.s
    dmg = (0.0f < dmg) ? dmg : 0.0f;   // max.s
    if (this->m_PhysicsPri == eVehicleControlHighestPlayer) {
      bVar1 = ((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->IsCheatActive(eCheat_Invincibility);
    }
    else {
      bVar1 = false;
    }
    if (bVar1 == false) {
      bVar1 = false;
      if (this->m_PhysicsPri == eVehicleControlHighestPlayer) {
        bVar1 = ((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->IsCheatActive(eCheat_IndestructableCars);
      }
      if (bVar1 == false) {
        *pbVar2 = BITCAST(float,this->m_pParams->m_TweakVals[0x24].data) <= dmg;
      }
      else {
        *pbVar2 = false;
      }
    }
    else {
      *pbVar2 = false;
    }
  }
  else {
    dmg = 1.0f;
    this->m_bDead = true;
  }
  return dmg;
}

// 0x2f4110 CVehicle::PanelCollide
void CVehicle::PanelCollide(struct SNewVehicleHierarchyPart &currentPart, struct cDamageSection *pDSec, struct SNewVehicleHierarchyDamagingPart *pLPD, MAreal impulseL, struct MAv3 &impulseN, MAreal lr, struct MAm4 &unused6, struct MAm4 &trans, struct MAv3 colpoint, bool maincarcollision) {
	// Ghidra's 'trans' is the 7th parameter (unused6 in the skeleton).
	struct MAm4 &partTrans = unused6;
	if (this->m_pNetworkWrapper != nullptr && this->m_pNetworkWrapper->m_role == eSlave) {
		return;
	}
	if (0.0f < pDSec->nocollidetimer) {
		return;
	}
	PHcollisionModel *model = (PHcollisionModel *)phGetModel((MMmodelList *)this->m_pModels, (uint)currentPart.m_PhysicsModelRef);
	if (model == nullptr) {
		return;
	}
	if (phCMGetCount(model) < 1) {
		return;
	}
	PHprimitive *prim = phCMGetPrimitive(model, 0);
	bool forced = false;
	if ((currentPart.m_PartFlags & 0x8000000) != 0 && 17.25f <= impulseL) {
		forced = true;
	}
	float px = 0.0f, py = 0.0f, pz = 0.0f, pw = 0.0f;
	if (pDSec->pPhys == nullptr) {
		MAm4 PTI;
		PTI.invertRotateTranslate(pLPD->m_PhysTrans);
		MAm4 m = PTI * *(MAm4 *)phCMPrimitiveGetTransformPtr(prim);
		px = px + AP_F4(m.m_Matrix.col[3])[0];
		py = py + AP_F4(m.m_Matrix.col[3])[1];
		pz = pz + AP_F4(m.m_Matrix.col[3])[2];
	}
	else {
		px = px + AP_F4(partTrans.m_Matrix.col[3])[0];
		py = py + AP_F4(partTrans.m_Matrix.col[3])[1];
		pz = pz + AP_F4(partTrans.m_Matrix.col[3])[2];
	}
	float *cp = AP_F4(colpoint.m_Vector);
	MAv3 panelpos;
	float *pp = AP_F4(panelpos.m_Vector);
	pp[0] = px - cp[0];
	pp[1] = py - cp[1];
	pp[2] = pz - cp[2];
	pp[3] = (pw - pw) - cp[3];
	const IVehicleSpecificationInternal *spec = this->m_piSpecification.m_pPointer;
	if ((spec->m_Bounds[0] * 0.75f < fabsf(pp[0]) || spec->m_Bounds[2] * 0.675f < fabsf(pp[2])) && !forced) {
		return;
	}
	float *in = AP_F4(impulseN.m_Vector);
	if (5e-06f <= fabsf(in[0])) {
		pp[0] = pp[0] / (fabsf(in[0]) * 0.75f + 1.0f);
		pp[3] = 0.0f;
	}
	float nz = in[2];
	if (5e-06f <= fabsf(nz)) {
		pp[2] = pp[2] / ((fabsf(nz) + fabsf(nz)) + 1.0f);
		pp[3] = 0.0f;
	}
	MAv3 vec;
	phCMPrimitiveGetBox(prim, &vec);
	float *bx = AP_F4(vec.m_Vector);
	float outerR = sqrtf((bx[0] * bx[0] + bx[1] * bx[1]) + bx[2] * bx[2]) *
	               BITCAST(float, this->m_pParams->m_TweakVals[0x8a].data) * 1.5f;
	float distSq = (pp[0] * pp[0] + pp[1] * pp[1]) + pp[2] * pp[2];
	if (outerR * outerR < distSq && !forced) {
		return;
	}
	pDSec->nocollidetimer = 0.25f;
	int grill = this->m_piSpecification.m_pPointer->m_GrillDPID;
	bool useGrill = false;
	if (grill != -1 && (ushort)this->m_pDSecs->m_DSecs[grill].state < 4) {
		ushort sub = currentPart.m_eSubType;
		if (currentPart.m_eType == 1 && (sub == 2 || sub == 0x21 || sub == 0x22 || sub == 0x25)) {
			useGrill = true;
		}
	}
	float sft = BITCAST(float, this->m_pParams->m_TweakVals[0x8b].data) * this->m_ISoft;
	cDamageSection *pDS = useGrill ? &this->m_pDSecs->m_DSecs[this->m_piSpecification.m_pPointer->m_GrillDPID] : pDSec;
	float dmg = pDSec->Damage(pDS, impulseL, sqrtf(distSq), outerR, lr, sft, maincarcollision, true, this->m_IDBar, this);
	if (!maincarcollision) {
		return;
	}
	if (!nVehicleHackyWorkAroundAnnoyances__IsIndestructible(this)) {
		if (0.75f < pDSec->damage[0] + pDSec->damage[1] && pDSec->window.state == eState__700_30901__eNormal) {
			pDSec->SetWindowState(eFrosty, this, false);
		}
		if (1.0f < pDSec->damage[0] + pDSec->damage[1] && pDSec->window.state == eFrosty) {
			pDSec->SetWindowState(eSmashed, this, false);
		}
	}
	ushort type = currentPart.m_eType;
	ushort sub = currentPart.m_eSubType;
	float frag = BITCAST(float, this->m_pParams->m_TweakVals[0x25].data) * this->m_IFrag;
	if (type == 1 && sub == 0x70) {
		frag = frag * 0.5f;
	}
	if (forced) {
		pDSec->DSstatechange(eDetached, this, partTrans, true, nullptr, false);
		return;
	}
	if ((1.0f - frag) * 0.09375f <= dmg && (1.0f - frag) * 1.5f < pDSec->Cdamage3) {
		bool detach;
		if (type == 2) {
			detach = false;
		}
		else if (type == 1 && (uint)(sub - 0x3d) <= 4) {
			detach = false;
		}
		else if (type == 1 && (sub == 0x3a || sub == 0x3b || sub == 0x3c || sub == 0x57 || sub == 0x59 || sub == 0x58)) {
			detach = false;
		}
		else if ((currentPart.m_PartFlags & 2) != 0) {
			detach = true;
		}
		else if (type == 1) {
			switch (sub) {
			case 1: case 2: case 4: case 5: case 6: case 7:
			case 0x1f: case 0x20: case 0x21: case 0x22: case 0x23: case 0x24:
			case 0x28: case 0x29:
			case 0x34: case 0x35: case 0x36: case 0x37: case 0x38: case 0x39:
				detach = true;
				break;
			default:
				detach = false;
				break;
			}
		}
		else {
			detach = false;
		}
		if (detach) {
			pDSec->DSstatechange(eDetached, this, partTrans, true, nullptr, false);
			return;
		}
	}
	bool big = type == 1 && ((0x1f <= sub && sub <= 0x39) || sub == 1);
	if (big) {
		if (dmg < 0.1875f) {
			return;
		}
	}
	else if (dmg < 0.09375f) {
		return;
	}
	bool loose;
	if (type == 2) {
		loose = false;
	}
	else if (type == 1 && (uint)(sub - 0x3a) < 8) {
		loose = false;
	}
	else if (type == 1 && (sub == 0x57 || sub == 0x59 || sub == 0x58 || sub == 0x2d || sub == 0x54 || sub == 0x55)) {
		loose = false;
	}
	else if ((currentPart.m_PartFlags & 0x3f0000) == 0 || (currentPart.m_PartFlags & 1) == 0) {
		if (type != 1) {
			loose = false;
		}
		else if ((uint)(sub - 4) < 2) {
			loose = true;
		}
		else if (sub == 0x1f || sub == 0x34 || sub == 0x36 || sub == 0x38 || sub == 0x20 || sub == 0x35 ||
		         sub == 0x37 || sub == 0x39 || sub == 0x23 || sub == 0x24) {
			loose = true;
		}
		else {
			loose = false;
		}
	}
	else {
		loose = true;
	}
	if (loose) {
		pDSec->DSstatechange(eLoose, this, partTrans, true, nullptr, false);
	}
}

// 0x2f4960 cDamageSection::Damage
MAreal cDamageSection::Damage(struct cDamageSection *pDS, MAreal impulseL, MAreal CL, MAreal outerR, MAreal lr, MAreal sft, bool applytopanel, bool applytocar, float &IDBar, struct CVehicle *pOwner) {
	if (pOwner->m_pNetworkWrapper != nullptr && pOwner->m_pNetworkWrapper->m_role == eSlave) {
		return 0.0f;
	}
	bool indestructible = false;
	if (pOwner->m_PhysicsPri == eVehicleControlHighestPlayer) {
		indestructible = ((CProfileSettings *)(_7hamster_g_aSingletons[0xa1]))->CProfileSettings::IsCheatActive(eCheat_IndestructableCars);
	}
	if (indestructible) {
		return 0.0f;
	}
	float impact = impulseL * (sft * 0.005f);   // asm: sft * 0.005 first
	float ratio = CL / (outerR * 0.6666667f);
	float remaining = 1.0f - (impact < 1.0f ? impact : 1.0f);
	if (1.0f < ratio) {
		ratio = 2.0f - ratio;
	} else {
		ratio = 1.0f;
	}
	ratio = (1.0f - remaining * remaining * remaining) * (0.0f < ratio ? ratio : 0.0f);
	if (applytopanel) {
		if (!((CVehicleSpecification *)(pOwner->m_piSpecification.m_pPointer))->CVehicleSpecification::VehicleDoesNotMorphUntilBlownUp()) {
			float oldCdamage = pDS->Cdamage;
			float oldCdamage3 = pDS->Cdamage3;
			pDS->damage[1] = pDS->damage[1] + (ratio + ratio) * lr;
			pDS->damage[0] = pDS->damage[0] + (ratio + ratio) * (1.0f - lr);
			float clamped0 = this->damage[0];
			pDS->damage[0] = clamped0 < 1.0f ? clamped0 : 1.0f;
			float clamped1 = this->damage[1];
			pDS->Cdamage3 = oldCdamage3 + ratio * 0.25f;
			pDS->Cdamage = oldCdamage + impact * 0.25f;
			pDS->damage[1] = clamped1 < 1.0f ? clamped1 : 1.0f;
		}
	}
	if (pOwner->m_pNetworkWrapper != nullptr) {
		sPanelDamage msg;
		msg.data.damage[0] = this->damage[0];
		msg.data.damage[1] = this->damage[1];
		msg.data.state = (eState)(ushort)this->state;
		msg.msgid = eMsgPanelDamage;
		msg.dpid = (int32)(this - &pOwner->m_pDSecs->m_DSecs[0]);
		msg.data.suppressfragmentcreation = false;
		pOwner->m_pNetworkWrapper->cNetworkVehicleTransmitterWrapper::NotifyPanelDamage(msg);
	}
	if (applytocar) {
		float carDamage = IDBar + impact / (float)pOwner->m_NumDS;
		carDamage = carDamage < 1.0f ? carDamage : 1.0f;
		IDBar = 0.0f < carDamage ? carDamage : 0.0f;
		float panelC = this->Cdamage;
		return panelC < impact ? impact : panelC;
	}
	return 0.0f;
}

// 0x2f4be0 CVehicle::GetDoorOpenPosition
float CVehicle::GetDoorOpenPosition(int32 pid, ePartSubType pst, bool &bIsHeOff, struct sDoorAnimationState *pDoorState) {
	if (pDoorState != nullptr) {
		pDoorState->duration = 0.0f;
		pDoorState->endangle = 0.0f;
		pDoorState->startangle = 0.0f;
		pDoorState->timeleft = 0.0f;
	}
	if (pid > -1 && pid < this->m_NumDS) {
		cDamageSection *pDSec = nullptr;
		if (this->m_pDSecs != nullptr) {
			pDSec = this->m_pDSecs->m_DSecs + pid;
		}
		if (pDSec == nullptr) {
			bIsHeOff = false;
		} else {
			if (3 < (int)pDSec->GetState()) {
				bIsHeOff = true;
				return 0.0f;
			}
			bIsHeOff = false;
		}
		CVehicle__sAnimatingPanelManager *doorOpener = this->m_pDoorOpener;
		if (doorOpener != nullptr) {
			int doorIndex = -1;
			for (int i = 0; i < doorOpener->ndoors; i++) {
				CVehicle__sAnimatingPanel &door = doorOpener->doors[i];
				if (pst == door.params.partID && door.params.delay == 0.0f) {
					if (pDoorState != nullptr) {
						pDoorState->startangle = door.params.startangle;
						pDoorState->endangle = door.params.endangle;
						pDoorState->duration = 1.0f / door.ootimefull;
						pDoorState->timeleft = door.params.time + 0.008333334f;
					}
					doorIndex = i;
					break;
				}
			}
			if (doorIndex == -1 && pDoorState != nullptr) {
				pDoorState->endangle = 0.0f;
				pDoorState->startangle = 0.0f;
				pDoorState->timeleft = 0.0f;
				pDoorState->duration = 0.0f;
			}
			if (doorIndex != -1) {
				CVehicle__sAnimatingPanel &door = doorOpener->doors[doorIndex];
				bool physicsOverride = false;
				float jointAngle = 0.0f;
				if (pDSec != nullptr) {
					physicsOverride = 2 < (ushort)pDSec->state && pDSec->pPhys != nullptr;
					if (pDSec->pPhys != nullptr && pDSec->GetState() == eLoose) {
						float jointPos = BITCAST(float, phObjectGetJointPos((OBobject *)pDSec->pPhys));
						jointAngle = (jointPos - -0.7853982f) * 0.63661975f;
					}
				}
				float startAngle = door.params.startangle;
				if (door.params.fBlendFromPhysics != 0 && physicsOverride) {
					startAngle = jointAngle;
				}
				float endAngle = door.params.endangle;
				if (door.params.fBlendToPhysics != 0 && physicsOverride) {
					endAngle = jointAngle;
				}
				float fraction = 1.0f - (door.params.time + 0.008333334f) * door.ootimefull;
				if (pDoorState != nullptr) {
					pDoorState->endangle = endAngle;
					pDoorState->startangle = startAngle;
				}
				return startAngle * (1.0f - fraction) + endAngle * fraction;
			}
		}
		if (pDSec != nullptr && pDSec->pPhys != nullptr && pDSec->GetState() == eLoose) {
			float jointPos = BITCAST(float, phObjectGetJointPos((OBobject *)pDSec->pPhys));
			return (jointPos - -0.7853982f) * 0.63661975f;
		}
	}
	return 0.0f;
}

// 0x2f4ef8 CVehicle::IsDoorBlocked
bool CVehicle::IsDoorBlocked(ePartSubType stype, float atposition) {
	// Rewritten from the asm/Ghidra (0x2f4ef8): m1/m2 are identities with col3 set (Ghidra read vf0 as 0).
	MAm4 m4VehicleMatrix = this->GetMatrix();
	SNewVehicleHierarchyPart *parts = (SNewVehicleHierarchyPart *)(this->m_pHierarchy + 1);
	auto identity = [](MAm4 &m) {
		for (int c = 0; c < 4; c++) {
			for (int r = 0; r < 4; r++) {
				AP_F4(m.m_Matrix.col[c])[r] = (c == r) ? 1.0f : 0.0f;
			}
		}
	};
	sVisitNode *node = this->m_pPanelsVL;
	if (node->part == 0xffffffffu) {
		return false;
	}
	do {
		SNewVehicleHierarchyPart *part = parts + node->part;
		if (part->m_eType == 1 && part->m_eSubType == (uint)stype && part->m_MovingPartRef != -1) {
			if (this->m_pDSecs != nullptr && 3 < (ushort)this->m_pDSecs->m_DSecs[part->m_DamagePartRef].state) {
				return false;
			}
			SNewVehicleHierarchyMovingPart *mp = &this->m_pHMParts[part->m_MovingPartRef];
			PHcollisionModel *model = (PHcollisionModel *)phGetModel((MMmodelList *)this->m_pModels, (uint)part->m_PhysicsModelRef);
			if (model != nullptr && 0 < phCMGetCount(model)) {
				PHprimitive *prim = phCMGetPrimitive(model, 0);
				if (prim != nullptr) {
					MAm4 phystransI;
					phystransI.invertRotateTranslate(this->m_pDParts[part->m_DamagePartRef].m_PhysTrans);
					float *ra = AP_F4(mp->m_RotationAxis.m_Vector);
					float ax[4] = {0.0f + ra[0], 0.0f + ra[1], 0.0f + ra[2], 0.0f};
					float inv = 1.0f / sqrtf((ax[0] * ax[0] + ax[1] * ax[1]) + ax[2] * ax[2]);
					for (int i = 0; i < 4; i++) {
						ax[i] = ax[i] * inv;
					}
					float h = atposition * 1.5707964f * 0.5f;
					float s = vu0_sin(h);
					float c = vu0_cos(h);
					MAq q;
					AP_F4(q.m_Quaternion)[0] = ax[0] * s;
					AP_F4(q.m_Quaternion)[1] = ax[1] * s;
					AP_F4(q.m_Quaternion)[2] = ax[2] * s;
					AP_F4(q.m_Quaternion)[3] = 1.0f * c;
					MAv3 zero;
					for (int i = 0; i < 4; i++) {
						AP_F4(zero.m_Vector)[i] = 0.0f;
					}
					MAm4 partM;
					partM.initFromQandV3(q, zero);
					MAm4 m1, m2;
					identity(m1);
					identity(m2);
					float *rp = AP_F4(mp->m_RotationPos.m_Vector);
					for (int i = 0; i < 4; i++) {
						AP_F4(m1.m_Matrix.col[3])[i] = rp[i];
					}
					for (int i = 0; i < 3; i++) {
						AP_F4(m2.m_Matrix.col[3])[i] = 0.0f - rp[i];
					}
					AP_F4(m2.m_Matrix.col[3])[3] = 1.0f;
					MAm4 a = partM * m2;
					MAm4 b = m1 * a;
					MAm4 local = b * phystransI;
					MAm4 world = m4VehicleMatrix * local;
					PHbaseObj *ignoreme[21];
					ignoreme[0] = (PHbaseObj *)this->m_piHandling.m_pPointer->GetPhysicsObject();
					int count = 1;
					int remaining = 0x14;
					if (this->m_pDSecs != nullptr && 0 < this->m_NumDS) {
						int i = 0;
						while (true) {
							PHobject *phys = this->m_pDSecs->m_DSecs[i].GetPhysics();
							if (phys != nullptr) {
								ignoreme[count] = (PHbaseObj *)phys;
								count = count + 1;
								remaining = remaining - 1;
							}
							i = i + 1;
							if (this->m_NumDS <= i || remaining == 0) {
								break;
							}
						}
					}
					PHWorlCollisionResult result;
					return phBoxPrimitiveCollisionWithWorld(g_physics_engine, &world, ignoreme, count, prim, &result, 1) != 0;
				}
			}
		}
		node = node + 1;
	} while (node->part != 0xffffffffu);
	return false;
}

// 0x2f5378 CVehicle::ExpandedBoundingBoxCheck
uint CVehicle::ExpandedBoundingBoxCheck(float scale, struct PHWorlCollisionResult *resultlist, MAint maxresults) {
	float half = scale * 0.5f;
	const IVehicleSpecificationInternal *spec = this->m_piSpecification.m_pPointer;
	MAv3 exbox;
	AP_F4(exbox.m_Vector)[2] = spec->m_Bounds[2] * half;
	AP_F4(exbox.m_Vector)[0] = spec->m_Bounds[0] * half;
	AP_F4(exbox.m_Vector)[1] = spec->m_Bounds[1] * half;
	AP_F4(exbox.m_Vector)[3] = 0.0f;
	MAm4 matt = ((IHandlingInternal *)this->m_piQueryHandling.m_pPointer)->GetMatrix();
	this->CorrectVehicleOrigin(matt);
	MAm4 m4VehicleMatrix = matt;
	PHbaseObj *ignoreme[21];
	ignoreme[0] = (PHbaseObj *)this->m_piHandling.m_pPointer->GetPhysicsObject();
	int count = 1;
	int remaining = 0x14;
	if (this->m_pDSecs != nullptr && 0 < this->m_NumDS) {
		int i = 0;
		while (true) {
			PHobject *phys = this->m_pDSecs->m_DSecs[i].GetPhysics();
			if (phys != nullptr) {
				ignoreme[count] = (PHbaseObj *)phys;
				count = count + 1;
				remaining = remaining - 1;
			}
			i = i + 1;
			if (this->m_NumDS <= i || remaining == 0) {
				break;
			}
		}
	}
	return (uint)phBoxCollisionWithWorld(g_physics_engine, &m4VehicleMatrix, ignoreme, count, &exbox, resultlist, maxresults);
}

// 0x2f5530 CVehicle::SetTint
void CVehicle::SetTint(uint32 colour) {
	static const int colourlist[8] = {142, 143, 144, 145, 146, 147, 148, 149};
	uint colourIdx = colour & 7;
	if (this->m_pChav == nullptr) {
		uint rgba = this->m_pParams->m_TweakVals[colourlist[colourIdx]].data;
		AP_F4(this->m_Tint.m_Vector)[0] = (float)(rgba >> 0x18) * 0.003921569f;
		AP_F4(this->m_Tint.m_Vector)[1] = (float)((rgba & 0xff0000) >> 0x10) * 0.003921569f;
		AP_F4(this->m_Tint.m_Vector)[2] = (float)((rgba & 0xff00) >> 8) * 0.003921569f;
		AP_F4(this->m_Tint.m_Vector)[3] = (float)(rgba & 0xff) * 0.003921569f;
	}
	this->m_TintIdx = (int8)colourIdx;
	uint numPanelOptions = this->m_piSpecification.m_pPointer->m_NumPanelOptions;
	if (numPanelOptions < 2) {
		this->m_variant = (int8)(colour & 1);
	} else {
		this->m_variant = (int8)(colourIdx % numPanelOptions);   // divu
	}
	if (this->m_pDSecs != nullptr) {
		int variant = (int)this->m_variant;
		for (uint i = 0; i < (uint)this->m_NumDS; i++) {
			if ((this->m_pParts[this->m_pDPLUT[i]].m_PartFlags & 0x2000000) != 0) {
				cDamageSection &dsec = this->m_pDSecs->m_DSecs[i];
				if (variant == 0) {
					dsec.flags = dsec.flags & 0xffdf;
				} else {
					dsec.flags = dsec.flags | 0x20;
				}
				variant = variant - 1;
			}
		}
	}
}

// 0x2f5788 CVehicle::SmashIt
void CVehicle::SmashIt(ePartSubType type, uint lpid) {
	if (this->m_bDamageFXEmbargo >= 1) {
		return;
	}
	this->m_bGlassShatterEvent = true;
	if (type == PST_NONE || ((int)type >= 0x50 && (int)type <= 0x53)) {
		return;
	}
	CVSfxGlassSmash *pSmash = ((CISFXServer *)this->m_piSFXServer.m_pPointer)->CISFXServer::GetGlassSmashFX();
	if (pSmash == nullptr) {
		return;
	}
	sLampInfo *lampInfo = ((CVehicleSpecification *)(this->m_piSpecification.m_pPointer))->CVehicleSpecification::GetLampInfo() + (int)lpid;   // 32-bit addu
	float lampX = AP_F4(lampInfo->info.pos.m_Vector)[0];
	float lampY = AP_F4(lampInfo->info.pos.m_Vector)[1];
	float lampZ = AP_F4(lampInfo->info.pos.m_Vector)[2];
	float lampW = AP_F4(lampInfo->info.pos.m_Vector)[3];
	MAm4 m4VehicleMatrix = this->GetMatrix();
	float *col0 = AP_F4(m4VehicleMatrix.m_Matrix.col[0]);
	float *col1 = AP_F4(m4VehicleMatrix.m_Matrix.col[1]);
	float *col2 = AP_F4(m4VehicleMatrix.m_Matrix.col[2]);
	float *col3 = AP_F4(m4VehicleMatrix.m_Matrix.col[3]);
	float centre[3];
	for (int lane = 0; lane < 3; lane++) {
		centre[lane] = col0[lane] * lampX + col1[lane] * lampY + col2[lane] * lampZ + col3[lane] * lampW;
	}
	float side = 1.0f;
	if (col2[0] * (centre[0] - col3[0]) + col2[1] * (centre[1] - col3[1]) + col2[2] * (centre[2] - col3[2]) +
	        col2[3] * (1.0f - col3[3]) < 0.0f) {
		side = -1.0f;
	}
	float kick[3] = {col2[0] * side, col2[1] * side, col2[2] * side};
	pSmash->CSfxDebrisGlass::SetDebrisVelocity(0.6f);
	float right[3] = {col0[0] * 0.15f, col0[1] * 0.15f, col0[2] * 0.15f};
	float up[3] = {col1[0] * 0.15f, col1[1] * 0.15f, col1[2] * 0.15f};
	float cornerPlusUp[3];
	float cornerMinusUp[3];
	for (int lane = 0; lane < 3; lane++) {
		cornerPlusUp[lane] = centre[lane] + up[lane];
		cornerMinusUp[lane] = centre[lane] - up[lane];
	}
	pSmash->CSfxDebrisGlass::Booom(
		cornerPlusUp[0] + right[0], cornerPlusUp[1] + right[1], cornerPlusUp[2] + right[2],
		cornerMinusUp[0] + right[0], cornerMinusUp[1] + right[1], cornerMinusUp[2] + right[2],
		cornerPlusUp[0] - right[0], cornerPlusUp[1] - right[1], cornerPlusUp[2] - right[2],
		cornerMinusUp[0] - right[0], cornerMinusUp[1] - right[1], cornerMinusUp[2] - right[2],
		kick[0], kick[1], kick[2]);
}

// 0x2f59d0 CVehicle::GlassShatter
void CVehicle::GlassShatter(int32 dpid) {
	// Rewritten from the asm (0x2f59d0): Ghidra lost most of Booom's arguments.
	if (this->m_bDamageFXEmbargo > 0 || this->m_pBullets == nullptr) {
		return;
	}
	MAm4 part;
	this->GetFlattenedPartTransform(this->m_pDPLUT[dpid], part);
	MAm4 vehicleM = this->GetMatrix();
	MAm4 M = vehicleM * part;
	float *c0 = AP_F4(M.m_Matrix.col[0]);
	float *c1 = AP_F4(M.m_Matrix.col[1]);
	float *c2 = AP_F4(M.m_Matrix.col[2]);
	float *c3 = AP_F4(M.m_Matrix.col[3]);
	auto xform = [&](const float *v, float *out) {
		for (int i = 0; i < 4; i++) {
			out[i] = ((c0[i] * v[0] + c1[i] * v[1]) + c2[i] * v[2]) + c3[i] * v[3];
		}
	};
	auto cross = [](const float *a, const float *b, float *out) {
		out[0] = a[1] * b[2] - b[1] * a[2];
		out[1] = a[2] * b[0] - b[2] * a[0];
		out[2] = a[0] * b[1] - b[0] * a[1];
	};
	PHobject *phys = this->m_piHandling.m_pPointer->GetPhysicsObject();
	MAv3 cvV, cavV;
	phObjectGetVelocity(phys, &cvV);
	phObjectGetAngularVelocity(phys, &cavV);
	float *cv = AP_F4(cvV.m_Vector);
	float *cav = AP_F4(cavV.m_Vector);
	bool isWindscreen = this->m_pParts[this->m_pDPLUT[dpid]].m_eSubType == 0x26;
	uint quadrant[2][2];
	memset(quadrant, 0, sizeof(quadrant));
	cBulletDataReader reader;
	reader.m_pHeader = this->m_pBullets;
	reader.m_pBullets = nullptr;
	reader.FindBullets();
	SBullet *bullet = reader.m_pBullets + reader.m_pHeader[dpid + 2];
	uint end;
	if ((uint)(dpid + 1) < reader.m_pHeader[1]) {
		end = reader.m_pHeader[dpid + 3];
	}
	else {
		end = reader.m_pHeader[0];
	}
	int count = (int)(end - reader.m_pHeader[dpid + 2]);
	for (; count > 0; count--, bullet++) {
		if (bullet->m_bIsOnGlass == 0) {
			continue;
		}
		this->m_bGlassShatterEvent = true;
		MAv4 posV = bullet->CleanPos();
		MAv4 normV = bullet->CleanNorm();
		float *pos = AP_F4(posV.m_Vector);
		float n[4] = {AP_F4(normV.m_Vector)[0], AP_F4(normV.m_Vector)[1], AP_F4(normV.m_Vector)[2], 0.0f};
		if (isWindscreen) {
			uint &q = quadrant[pos[0] < 0.0f][pos[2] < 0.0f];
			q = q + 1;
			if (!(q < 5)) {
				continue;
			}
		}
		CVSfxGlassSmash *fx = ((CISFXServer *)this->m_piSFXServer.m_pPointer)->GetGlassSmashFX();
		if (fx == nullptr) {
			return;
		}
		const float up[3] = {0.0f, 1.0f, 0.0f};
		const float xAxis[3] = {1.0f, 0.0f, 0.0f};
		float side[4];
		cross(n, up, side);
		side[3] = 0.0f;
		pos[3] = 0.0f;
		float lenSq = ((side[0] * side[0] + side[1] * side[1]) + side[2] * side[2]) + side[3] * side[3];
		if (lenSq < BITCAST(float, 0x2edbe6feu)) {
			cross(n, xAxis, side);
			side[3] = 0.0f;
			lenSq = ((side[0] * side[0] + side[1] * side[1]) + side[2] * side[2]) + side[3] * side[3];
			if (lenSq < BITCAST(float, 0x2edbe6feu)) {
				return;
			}
		}
		float inv = 1.0f / sqrtf(lenSq);
		for (int i = 0; i < 4; i++) {
			side[i] = side[i] * inv;
		}
		float upv[4];
		cross(n, side, upv);
		upv[3] = 0.0f;
		float s2[4], u2[4], pPlus[4], pMinus[4];
		for (int i = 0; i < 4; i++) {
			s2[i] = side[i] * 0.2f;
			u2[i] = upv[i] * 0.2f;
			pMinus[i] = pos[i] - s2[i];
			pPlus[i] = pos[i] + s2[i];
		}
		float r[4];
		xform(pos, r);
		for (int i = 0; i < 3; i++) {
			r[i] = vu0_add(0.0f, r[i]);   // vadd vf0+ (asm 0x2f5db0)
		}
		r[3] = 0.0f;
		float rc[3];
		cross(r, cav, rc);
		float vel[4];
		for (int i = 0; i < 3; i++) {
			vel[i] = (rc[i] + cv[i] * 0.9f) + r[i];
		}
		vel[3] = 0.0f;
		float v1[4], v2[4], v3[4], v4[4];
		for (int i = 0; i < 4; i++) {
			v1[i] = pPlus[i] + u2[i];
			v2[i] = pMinus[i] + u2[i];
			v3[i] = pPlus[i] - u2[i];
			v4[i] = pMinus[i] - u2[i];
		}
		v1[3] = v2[3] = v3[3] = v4[3] = 1.0f;
		float w1[4], w2[4], w3[4], w4[4];
		xform(v1, w1);
		xform(v2, w2);
		xform(v3, w3);
		xform(v4, w4);
		float speedSq = (vel[0] * vel[0] + vel[1] * vel[1]) + vel[2] * vel[2];
		float speed;
		if (speedSq < BITCAST(float, 0x2edbe6feu)) {
			speed = 0.0f;
		}
		else {
			speed = sqrtf(speedSq);
		}
		if (0.0f < speed) {
			float is = 1.0f / speed;
			for (int i = 0; i < 3; i++) {
				vel[i] = vel[i] * is;
			}
		}
		fx->SetDebrisVelocity(speed * 0.5f);
		fx->Booom(w1[0], w1[1], w1[2], w2[0], w2[1], w2[2], w3[0], w3[1], w3[2], w4[0], w4[1], w4[2], vel[0], vel[1], vel[2]);
	}
}

// 0x2f5fe8 sBulletHolder::AddBulletHole
void sBulletHolder::AddBulletHole(int32 holeindex, int32 panelindex, struct cDamageSection *pDSec, struct cBulletDataReader &bullets, eVehiclePriority pri, CVSfxBulletImpact *pSFX, struct MAm4 &m4VehicleMatrix, struct CVehicle *pOwner) {
	// Rewritten from the asm (0x2f5fe8).
	if (pOwner == nullptr) {
		pOwner = gpBulletedVehicle;
		if (pOwner == nullptr) {
			return;
		}
	}
	if (0x13 < panelindex) {
		return;
	}
	if (this->m_BulletHoleBkt[holeindex] != 0xff) {
		return;
	}
	SBullet *bullet = &bullets.m_pBullets[holeindex];
	uint material = (bullet->m_bIsOnGlass != 0) ? 1u : 0u;
	uint bucket = 0;
	while (bucket < 8 && 0x10 <= this->m_PanelData[panelindex].m_nActive[material][bucket]) {
		bucket = bucket + 1;
	}
	if (7 < bucket) {
		bucket = 0;
		MAv4 cpos = bullet->CleanPos();
		uint32 *hdr = bullets.m_pHeader;
		uint32 start = hdr[panelindex + 2];
		uint32 end = ((uint32)(panelindex + 1) < hdr[1]) ? hdr[panelindex + 3] : hdr[0];
		float best = 0.0f;
		for (int j = (int)(end - start) - 1; j >= 0; j--) {
			SBullet *b = &bullets.m_pBullets[start + j];
			uint8 bkt = this->m_BulletHoleBkt[start + j];
			if ((uint)(b->m_bIsOnGlass != 0) == material && bkt != 0xff) {
				MAv4 p = b->CleanPos();
				float dx = AP_F4(p.m_Vector)[0] - AP_F4(cpos.m_Vector)[0];
				float dy = AP_F4(p.m_Vector)[1] - AP_F4(cpos.m_Vector)[1];
				float dz = AP_F4(p.m_Vector)[2] - AP_F4(cpos.m_Vector)[2];
				float d = (dx * dx + dy * dy) + dz * dz;
				if (best < d) {
					bucket = bkt;
					best = d;
				}
			}
		}
		if (7 < bucket) {
			return;
		}
		this->FreeBucket(CAutoPtr_const_IVehicleSpecificationInternal_int_{(IVehicleSpecificationInternal *)pOwner->GetSpecification().m_pPointer}, panelindex, (int)material, (int)bucket);
	}
	cQuadDecalBucket **slot = &this->m_pBulletModels[panelindex][material][bucket];
	cQuadDecalBucket *pBucket = *slot;
	if (pBucket == nullptr) {
		float *pp = AP_F4(this->m_PanelData[panelindex].m_pos.m_Vector);
		MAv4 tpos;
		for (int r = 0; r < 4; r++) {
			AP_F4(tpos.m_Vector)[r] = ((AP_F4(m4VehicleMatrix.m_Matrix.col[0])[r] * pp[0] + AP_F4(m4VehicleMatrix.m_Matrix.col[1])[r] * pp[1]) + AP_F4(m4VehicleMatrix.m_Matrix.col[2])[r] * pp[2]) + AP_F4(m4VehicleMatrix.m_Matrix.col[3])[r] * pp[3];
		}
		pBucket = ((CIVehicleManager *)_7hamster_g_aSingletons[0xc4])->GetBulletholeRTModel(_13sBulletHolder_materials[material], pri, CAutoPtr_IVehicle_int_{(IVehicle *)pOwner}, tpos);
		*slot = pBucket;
		if (pBucket == nullptr) {
			return;
		}
		this->m_nModels = this->m_nModels + 1;
		this->m_PanelData[panelindex].numbuckets[material] = this->m_PanelData[panelindex].numbuckets[material] + 1;
	}
	if (_13sBulletHolder_materials[material] == eVRTBulletHolesLast && pDSec != nullptr) {
		if ((uint8)pDSec->window.hits < 3) {
			pDSec->window.hits = pDSec->window.hits + 1;
		}
		if (2 <= (uint8)pDSec->window.hits && (uint8)pDSec->window.state == 0) {
			pDSec->SetWindowState(eFrosty, pOwner, false);
		}
		if (2 < (uint8)pDSec->window.hits && (uint8)pDSec->window.state < 2) {
			pDSec->SetWindowState(eSmashed, pOwner, false);
		}
	}
	this->m_BulletHoleBkt[holeindex] = (unsigned char)bucket;
	this->m_PanelData[panelindex].m_nActive[material][bucket] = this->m_PanelData[panelindex].m_nActive[material][bucket] + 1;
	float lerp = (float)(uint)bullet->m_fLerpValue.lerp * 1.5259022e-05f;
	float dmg = 0.0f;
	if (pDSec != nullptr) {
		dmg = pDSec->damage[0] * (1.0f - lerp) + pDSec->damage[1] * lerp;
	}
	float inv = 1.0f - dmg;
	MAv4 cp = bullet->CleanPos();
	MAv4 dp = bullet->DamagePos();
	MAv4 cn = bullet->CleanNorm();
	MAv4 dn = bullet->DamageNorm();
	float pos[4], n[4];
	for (int r = 0; r < 4; r++) {
		pos[r] = AP_F4(cp.m_Vector)[r] * inv + AP_F4(dp.m_Vector)[r] * dmg;
		n[r] = AP_F4(cn.m_Vector)[r] * inv + AP_F4(dn.m_Vector)[r] * dmg;
	}
	pos[3] = 0.0f;
	n[3] = 0.0f;
	auto dot4 = [](const float *a) -> float {
		return ((a[0] * a[0] + a[1] * a[1]) + a[2] * a[2]) + a[3] * a[3];
	};
	// vopmula/vopmsub: a x b
	auto cross = [](const float *a, const float *b, float *out) {
		out[0] = a[1] * b[2] - b[1] * a[2];
		out[1] = a[2] * b[0] - b[2] * a[0];
		out[2] = a[0] * b[1] - b[0] * a[1];
		out[3] = 0.0f;
	};
	float len = dot4(n);
	if (len < 9.9999994e-11f) {
		return;
	}
	float k = 1.0f / sqrtf(len);
	for (int r = 0; r < 4; r++) {
		n[r] = n[r] * k;
	}
	float up[4] = {0.0f, 1.0f, 0.0f, 0.0f};
	float side[4];
	cross(n, up, side);
	if (dot4(side) < 9.9999994e-11f) {
		float up2[4] = {0.0f, 0.0f, 1.0f, 0.0f};
		cross(n, up2, side);
		if (dot4(side) < 9.9999994e-11f) {
			return;
		}
	}
	k = 1.0f / sqrtf(dot4(side));
	for (int r = 0; r < 4; r++) {
		side[r] = side[r] * k;
	}
	float u[4];
	cross(n, side, u);
	float s = (material != 0) ? 0.112500004f : 0.0375f;
	MAv4 v1, v2, v3, v4, nv, colour;
	for (int r = 0; r < 4; r++) {
		float p = pos[r] + n[r] * 0.005f;
		pos[r] = p;
		float a = p + side[r] * s;
		float b = p - side[r] * s;
		float c = u[r] * s;
		AP_F4(v1.m_Vector)[r] = a + c;
		AP_F4(v2.m_Vector)[r] = b + c;
		AP_F4(v3.m_Vector)[r] = a - c;
		AP_F4(v4.m_Vector)[r] = b - c;
		AP_F4(nv.m_Vector)[r] = n[r];
		AP_F4(colour.m_Vector)[r] = 1.0f;
	}
	pBucket->AddQuad(v1, nv, 1.0f, 1.0f, colour, v2, nv, 0.0f, 1.0f, colour, v3, nv, 1.0f, 0.0f, colour, v4, nv, 0.0f, 0.0f, colour);
	if (pSFX == nullptr) {
		return;
	}
	MAm4 subrotation;
	if (bullet->m_bIsOnGlass != 0 && pDSec != nullptr && 2 <= (uint8)pDSec->window.state) {
		return;
	}
	if (pDSec != nullptr) {
		int ds = (int)(pDSec - pOwner->m_pDSecs->m_DSecs);
		pOwner->CVehicle::GetFlattenedPartTransform((int32)pOwner->m_pDPLUT[ds], subrotation);
	}
	else {
		for (int c = 0; c < 4; c++) {
			for (int r = 0; r < 4; r++) {
				AP_F4(subrotation.m_Matrix.col[c])[r] = (c == r) ? 1.0f : 0.0f;
			}
		}
	}
	float p4[4] = {pos[0], pos[1], pos[2], 1.0f};
	float n4[4] = {n[0], n[1], n[2], 0.0f};
	auto mul = [](MAm4 &m, const float *v, float *out) {
		for (int r = 0; r < 4; r++) {
			out[r] = ((AP_F4(m.m_Matrix.col[0])[r] * v[0] + AP_F4(m.m_Matrix.col[1])[r] * v[1]) + AP_F4(m.m_Matrix.col[2])[r] * v[2]) + AP_F4(m.m_Matrix.col[3])[r] * v[3];
		}
	};
	float lp[4], ln[4], wpos[4], wnorm[4];
	mul(subrotation, p4, lp);
	mul(subrotation, n4, ln);
	mul(m4VehicleMatrix, ln, wnorm);
	mul(m4VehicleMatrix, lp, wpos);
	pSFX->SetImpactColor(CSFXBULLETIMPACT_TRANSPARENT_WHITE);
	pSFX->Booom(wpos[0], wpos[1], wpos[2], wnorm[0], wnorm[1], wnorm[2]);
	if (bullet->m_bIsOnGlass == 0) {
		CVSfxSparks *sparks = ((CISFXServer *)pOwner->m_piSFXServer.m_pPointer)->GetSparksFX();
		if (sparks != nullptr) {
			sparks->Booom(wpos[0], wpos[1], wpos[2], wnorm[0], wnorm[1], wnorm[2], 1.0f);
		}
	}
}

// 0x2f6958 FillDamageDigest
void FillDamageDigest(struct CVehicle *pVehicle, struct sDamageDigest &digest) {
	if (pVehicle->m_pDSecs != nullptr) {
		for (int i = 0; i < pVehicle->m_NumDS; i++) {
			cDamageSection &dsec = pVehicle->m_pDSecs->m_DSecs[i];
			digest.panelmorph[i][1] = dsec.damage[1];
			digest.panelmorph[i][0] = dsec.damage[0];
			digest.panelstate[i] = (eState)(uint)(ushort)dsec.state;
			digest.panelwindow[i] = (eWindowState)(uint)(unsigned char)dsec.window.state;
		}
	}
	for (uint wheel = 0; wheel < 8; wheel++) {
		digest.wheeloff[wheel] = pVehicle->m_damagewheels.CVehicle__sDamageWheelHolder::WheelDetached(wheel);
		digest.wheelshot[wheel] = pVehicle->m_damagewheels.CVehicle__sDamageWheelHolder::TyreShot(wheel);
	}
	for (int lamp = 0; lamp < 20; lamp++) {
		digest.lampsmashed[lamp] = pVehicle->m_Lamps[lamp].bBroke;
	}
	sBulletHolder *bulletHoles = pVehicle->m_pBulletHoleMgr;
	if (bulletHoles != nullptr) {
		for (int panel = 0; panel < 20; panel++) {
			digest.bulletholes[panel] = 0;
			for (int bucket = 0; bucket < 8; bucket++) {
				for (int material = 0; material < 2; material++) {
					digest.bulletholes[panel] = digest.bulletholes[panel] + bulletHoles->m_PanelData[panel].m_nActive[material][bucket];
				}
			}
		}
	}
}

// 0x2f6b20 sCVehicleCreationDamage::Fill
bool sCVehicleCreationDamage::Fill(struct CVehicle *pVehicle) {
	if (pVehicle->m_pDSecs != nullptr) {
		float totalDamage[2] = {0.0f, 0.0f};
		float totalCdamage = 0.0f;
		for (int i = 0; i < pVehicle->m_NumDS; i++) {
			cDamageSection &dsec = pVehicle->m_pDSecs->m_DSecs[i];
			if ((ushort)dsec.state < 4) {
				totalDamage[0] = totalDamage[0] + dsec.damage[0];
				totalDamage[1] = totalDamage[1] + dsec.damage[1];
				totalCdamage = totalCdamage + dsec.Cdamage;
			} else {
				totalDamage[0] = totalDamage[0] + 1.0f;
				totalDamage[1] = totalDamage[1] + 1.0f;
				totalCdamage = totalCdamage + (1.0f < dsec.Cdamage ? dsec.Cdamage : 1.0f);
				if (i < 0x20) {
					this->detach = this->detach | (1u << (i & 0x1f));
				}
			}
			if (i < 0x20) {
				unsigned char windowState = (unsigned char)dsec.window.state;
				if (windowState == 1) {
					this->window[0] = this->window[0] | (1u << (i & 0x1f));
				} else if (windowState == 2) {
					this->window[1] = this->window[1] | (1u << (i & 0x1f));
				}
			}
		}
		float average0 = totalDamage[0] / (float)pVehicle->m_NumDS;
		float average1 = totalDamage[1] / (float)pVehicle->m_NumDS;
		this->damage[0][0] = pVehicle->m_fCrumple[0][0] < average0 ? average0 : pVehicle->m_fCrumple[0][0];
		this->damage[0][1] = pVehicle->m_fCrumple[0][1] < average1 ? average1 : pVehicle->m_fCrumple[0][1];
		this->damage[1][0] = pVehicle->m_fCrumple[1][0] < average0 ? average0 : pVehicle->m_fCrumple[1][0];
		this->cdamage = totalCdamage;
		this->damage[1][1] = pVehicle->m_fCrumple[1][1] < average1 ? average1 : pVehicle->m_fCrumple[1][1];
	}
	for (uint wheel = 0; wheel < 8; wheel++) {
		if (pVehicle->m_damagewheels.damagewheel[wheel].bOff != false) {
			this->detachwheel = this->detachwheel | (uint16)(1 << (wheel & 0x1f));
		}
		if (pVehicle->m_damagewheels.damagewheel[wheel].bShot != false) {
			this->shotwheel = this->shotwheel | (uint16)(1 << (wheel & 0x1f));
		}
	}
	return 0.125f <= this->damage[0][0] || 0.125f <= this->damage[0][1] || 0.125f <= this->damage[1][0] ||
	       0.125f <= this->damage[1][1] || this->detach != 0 || (this->detachwheel | this->shotwheel) != 0 ||
	       0.03125f <= this->cdamage || this->window[0] != 0 || this->window[1] != 0;
}

// 0x2f6dd0 sCVehicleCreationBullets::Fill
bool sCVehicleCreationBullets::Fill(struct CVehicle *pVehicle) {
	if (pVehicle->m_piSpecification.m_pPointer->m_pBulletData == nullptr) {
		return false;
	}
	sBulletHolder *bulletHoles = pVehicle->m_pBulletHoleMgr;
	if (bulletHoles == nullptr) {
		return false;
	}
	uint totalHoles = 0;
	for (int panel = 0; panel < 20; panel++) {
		uint panelHoles = 0;
		this->holes[panel] = 0;
		for (int bucket = 0; bucket < 8; bucket++) {
			for (int material = 0; material < 2; material++) {
				panelHoles = panelHoles + bulletHoles->m_PanelData[panel].m_nActive[material][bucket];
			}
		}
		totalHoles = totalHoles + panelHoles;
		this->holes[panel] = (unsigned char)(panelHoles < 0x100 ? panelHoles : 0xff);
	}
	return 0x10 < totalHoles;
}

// 0x2f6e98 IOverridePhysics::cMaskedSnapshot::Apply
void IOverridePhysics__cMaskedSnapshot::Apply(PHobject *pObj) {
	if ((this->flags & 1) == 0) {
		if ((this->flags >> 1 & 1) != 0) {
			phObjectOrientationSet((PHbaseObj *)pObj, (MAq *)&this->orientation);
		}
	} else {
		MAv3 pos3;
		AP_SET4(pos3.m_Vector, AP_F4(this->position.m_Vector)[0] + 0.0f, AP_F4(this->position.m_Vector)[1] + 0.0f, AP_F4(this->position.m_Vector)[2] + 0.0f, 0.0f);
		if ((this->flags >> 1 & 1) == 0) {
			phObjectPositionSet((PHbaseObj *)pObj, &pos3);
		} else {
			phObjectPositionAndOrientationSet((PHbaseObj *)pObj, &pos3, (MAq *)&this->orientation);
		}
	}
	if ((this->flags >> 2 & 1) != 0) {
		MAv3 vel3;
		AP_SET4(vel3.m_Vector, 0.0f + AP_F4(this->velocity.m_Vector)[0], 0.0f + AP_F4(this->velocity.m_Vector)[1], 0.0f + AP_F4(this->velocity.m_Vector)[2], 0.0f);
		phObjectVelocitySet((OBobject *)pObj, &vel3);
	}
	if ((this->flags >> 3 & 1) != 0) {
		MAv3 avel3;
		AP_SET4(avel3.m_Vector, 0.0f + AP_F4(this->avel.m_Vector)[0], 0.0f + AP_F4(this->avel.m_Vector)[1], 0.0f + AP_F4(this->avel.m_Vector)[2], 0.0f);
		phObjectAngularVelocitySet((OBobject *)pObj, &avel3);
	}
}

// 0x2f72e8 nCVehicleDebug::UpdateVehicleDebug
void nCVehicleDebug__UpdateVehicleDebug() {
                    /* end of inlined section */
  return;
}

// 0x2f72f0 nVehicleCollisionRecords::ResetCollisionRecords
void nVehicleCollisionRecords__ResetCollisionRecords() {
  return;
}

// 0x2f7300 sBulletHolder::Reset
void sBulletHolder::Reset() {
	memset(this->m_BulletHoleBkt, 0xff, sizeof(this->m_BulletHoleBkt));
	for (int i = 0; i < 20; i++) {
		// sPanelData::Reset (inlined)
		memset(this->m_PanelData[i].m_nActive, 0, sizeof(this->m_PanelData[i].m_nActive));
		this->m_PanelData[i].damage[1] = 0.0f;
		this->m_PanelData[i].damage[0] = 0.0f;
		memset(this->m_PanelData[i].numbuckets, 0, sizeof(this->m_PanelData[i].numbuckets));
	}
	this->FreeModels();
	this->m_nModels = 0;
}

// 0x2f73a8 CreateInPlace_CVehicle
void CreateInPlace_CVehicle(void *pmemory) {
  new ((void *)(pmemory)) CVehicle();
  return;
}

// 0x2f73e0 CVehicle::cDamageSectionHolder::ResetDamage
void CVehicle__cDamageSectionHolder::ResetDamage(struct CVehicle *pOwner, struct CAutoPtr_const_IVehicleSpecification_int_ piSpec) {
	for (int i = 0; i < 20; i++) {
		cDamageSection &dsec = this->m_DSecs[i];
		if (dsec.state != eNormal || dsec.pPhys != nullptr) {
			dsec.Revert(pOwner);
		}
		dsec.state = eNormal;
		dsec.flags = 0;
		dsec.damage[1] = 0.0f;
		dsec.damage[0] = 0.0f;
		dsec.pPhys = nullptr;
		dsec.nocollidetimer = 0.0f;
		dsec.autoclosetimer = 0.0f;
		dsec.Cdamage3 = 0.0f;
		dsec.Cdamage = 0.0f;
		dsec.Bdamage = 0.0f;
		dsec.window.state = (eState__700_30901)0;
		dsec.window.hits = 0;
		dsec.lastdamage = 0.0f;
		if (piSpec.m_pPointer->m_Window[i].haswindow == false) {
			dsec.flags = dsec.flags & 0xfffd;
		} else {
			dsec.flags = 2;
		}
	}
}

// 0x2f74c8 CVehicle::DecPhysicalChildren
void CVehicle::DecPhysicalChildren() {
  int iVar1;
  
  iVar1 = this->m_PhysicalPartCount + -1;
  this->m_PhysicalPartCount = iVar1;
  if (iVar1 == 0) {
    this->UnMakeMulti();
  }
  if (this->m_PhysicalPartCount < 0) {
    this->m_PhysicalPartCount = 0;
  }
  return;
}

// 0x2f7510 CVehicle::DissolveMulti
bool CVehicle::DissolveMulti(bool bkeepparts) {
	if (this->m_pDSecs != nullptr) {
		for (int i = 0; i < this->m_NumDS; i++) {
			cDamageSection &dsec = this->m_pDSecs->m_DSecs[i];
			if (dsec.pPhys != nullptr && (int)(ushort)dsec.state < 4) {
				dsec.EmergencyGetOffMulti(this, bkeepparts);
			}
		}
	}
	return this->m_PhysicalPartCount < 1;
}

// 0x2f75b8 CVehicle::MakeMulti
void CVehicle::MakeMulti() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CVehicle *pToCopy;
	// struct CVehicle *from;
	// struct CVehicle *p;
	// struct IVehicle *from;
  IHandlingInternal *pIVar1;
  PHobject *pob;
  PHmulti *pPVar3;
  
  pIVar1 = (this->m_piHandling).m_pPointer;
  pob = (pIVar1)->GetPhysicsObject();
  pPVar3 = ((CIVehicleManager *)((CIVehicleManager *)(this->m_piManager).m_pPointer))->CIVehicleManager::GetMultibody(CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))(this)}, pob);
  this->m_pMulti = pPVar3;
  return;
}

// 0x2f7608 CVehicle::UnMakeMulti
void CVehicle::UnMakeMulti() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CVehicle *pToCopy;
	// struct CVehicle *from;
	// struct CVehicle *p;
	// struct IVehicle *from;
  if (this->m_pMulti != (OBmulti *)0x0) {
    phMultiBreak(this->m_pMulti);
    this->m_pMulti = (PHmulti *)0x0;
    ((CIVehicleManager *)((CIVehicleManager *)(this->m_piManager).m_pPointer))->CIVehicleManager::HaveFreedMultibody(CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))(this)});
  }
  return;
}

// 0x2f7658 CVehicle::ReleaseMovingPartHolder
bool CVehicle::ReleaseMovingPartHolder() {
	if (this->m_pMParts == nullptr) {
		return false;
	}
	for (int i = 19; i >= 0; i--) {
		this->m_pMParts->m_MParts[i].~sMovingPart();
	}
	((CIVehicleManager *)this->m_piManager.m_pPointer)->CIVehicleManager::ReleaseMovingPartHolder(reinterpret_cast<void *&>(this->m_pMParts));
	this->m_pMParts = nullptr;
	return true;
}

// 0x2f76f8 CVehicle::ReleaseAnimatingPanelManager
bool CVehicle::ReleaseAnimatingPanelManager() {
	bool hadOpener = this->m_pDoorOpener != nullptr;
	if (hadOpener) {
		((CIVehicleManager *)this->m_piManager.m_pPointer)->CIVehicleManager::ReleaseAnimatingPanelManager(reinterpret_cast<void *&>(this->m_pDoorOpener));
		this->m_pDoorOpener = nullptr;
	}
	return hadOpener;
}

// 0x2f7740 CVehicle::GetCreationDataVersion
uint32 CVehicle::GetCreationDataVersion() {
  return 7;
}

// 0x2f7748 CVehicle::Initialise
void CVehicle::Initialise(struct CAutoPtr_IHandling_int_ piHandling, struct CAutoPtr_const_IVehicleSpecification_int_ piSpecification) {
  this->CoreInitialise(piHandling, piSpecification);
  this->UpdateState();
  this->UpdateState();
  return;
}

// 0x2f7780 CVehicle::Initialise
void CVehicle::Initialise(void *pData, struct CAutoPtr_IHandling_int_ piHandling, struct CAutoPtr_const_IVehicleSpecification_int_ piSpecification) {
  this->CoreInitialise(piHandling, piSpecification);
  this->RestoreState(pData);
  this->UpdateState();
  this->UpdateState();
  return;
}

// 0x2f77d8 CVehicle::SendManipulationPacket
void CVehicle::SendManipulationPacket(struct SVehicleManipulationPacket &rPacket) {
	auto *rPacket__p = &rPacket;
  if (this->m_pNetworkWrapper != (cNetworkVehicleTransmitterWrapper *)0x0) {
    ((cNetworkVehicleTransmitterWrapper *)(this->m_pNetworkWrapper))->cNetworkVehicleTransmitterWrapper::NotifyControls(*(rPacket__p));
  }
  this->SendManipulationPacketInternal(*(rPacket__p));
  return;
}

// 0x2f7828 CVehicle::GetHingeCrumpleOffset
struct MAv3 CVehicle::GetHingeCrumpleOffset(int32 dpid, struct MAv3 &pos) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	auto *pos__p = &pos;
  return AP_VEC<MAv3>(ZEXT816(0));
}

// 0x2f7840 CVehicle::GetMatrix
struct MAm4 CVehicle::GetMatrix() {
	MAm4 matt = this->m_piQueryHandling.m_pPointer->GetMatrix();
	this->CorrectVehicleOrigin(matt);
	return matt;
}

// 0x2f78b8 CVehicle::CorrectVehicleOrigin
void CVehicle::CorrectVehicleOrigin(struct MAm4 &matrix) {
	if (this->m_bExploded != false && this->m_bChassisBroken != false && this->m_MChassisDPID != -1) {
		MAm4 combined = matrix * this->m_pDParts[this->m_MChassisDPID].m_PhysTrans;
		for (int col = 0; col < 4; col++) {
			for (int lane = 0; lane < 4; lane++) {
				AP_F4(matrix.m_Matrix.col[col])[lane] = AP_F4(combined.m_Matrix.col[col])[lane];
			}
		}
	}
}

// 0x2f7930 CVehicle::GetCreationDataSizeAndAlignment
struct SSizeAndAlignment CVehicle::GetCreationDataSizeAndAlignment(uint32 flags) {
	uint32 datasize = (uint32)this->GetCreationDataSize() + 0xc;
	if ((flags & 1) == 0) {
		datasize = datasize + (uint32)this->m_piHandling.m_pPointer->GetCreationDataSize();
	}
	SSizeAndAlignment result;
	result.nSize = datasize;
	result.nAlignment = 4;
	return result;
}

// 0x2f79c0 CVehicle::GetPosition
struct MAv4 CVehicle::GetPosition() {
	MAv4 position = this->m_piQueryHandling.m_pPointer->GetPosition();
	if (this->m_bExploded != false && this->m_bChassisBroken != false && this->m_MChassisDPID != -1) {
		MAm4 &chassisTrans = this->m_pDParts[this->m_MChassisDPID].m_PhysTrans;
		AP_F4(position.m_Vector)[0] = AP_F4(position.m_Vector)[0] + AP_F4(chassisTrans.m_Matrix.col[3])[0];
		AP_F4(position.m_Vector)[1] = AP_F4(position.m_Vector)[1] + AP_F4(chassisTrans.m_Matrix.col[3])[1];
		AP_F4(position.m_Vector)[2] = AP_F4(position.m_Vector)[2] + AP_F4(chassisTrans.m_Matrix.col[3])[2];
		AP_F4(position.m_Vector)[3] = 1.0f;
	}
	return position;
}

// 0x2f7a38 CVehicle::GetHeading
MAreal CVehicle::GetHeading() {
  IHandlingInternal *pIVar1;
  MAreal bITCAST;
  
  pIVar1 = (this->m_piQueryHandling).m_pPointer;
  bITCAST = BITCAST(MAreal,(pIVar1)->GetHeading());
  return bITCAST;
}

// 0x2f7a68 CVehicle::GetSpeed
MAreal CVehicle::GetSpeed() {
  IHandlingInternal *pIVar1;
  MAreal bITCAST;
  
  pIVar1 = (this->m_piQueryHandling).m_pPointer;
  bITCAST = BITCAST(MAreal,(pIVar1)->GetSpeed());
  return bITCAST;
}

// 0x2f7a98 CVehicle::GetVelocity
struct MAv4 CVehicle::GetVelocity() {
	return this->m_piQueryHandling.m_pPointer->GetVelocity();
}

// 0x2f7ac8 CVehicle::GetBoundingRadius
MAreal CVehicle::GetBoundingRadius() {
  return this->m_BR;
}

// 0x2f7ad0 CVehicle::GetTopSpeed
MAreal CVehicle::GetTopSpeed() {
  return BITCAST(float,this->m_pParams->m_TweakVals[0xa0].data) * 0.44701928f;
}

// 0x2f7af0 CVehicle::movingObjectWidth
float CVehicle::movingObjectWidth() {
	// locals in the PS2 build (incl. inlined callees):
	// struct IVehicleSpecificationInternal *p;
	// struct IVehicleSpecification *from;
  return ((this->m_piSpecification).m_pPointer)->m_Bounds[0];
}

// 0x2f7b00 CVehicle::movingObjectLength
float CVehicle::movingObjectLength() {
	// locals in the PS2 build (incl. inlined callees):
	// struct IVehicleSpecificationInternal *p;
	// struct IVehicleSpecification *from;
  return ((this->m_piSpecification).m_pPointer)->m_Bounds[2];
}

// 0x2f7b10 CVehicle::movingObjectHeight
float CVehicle::movingObjectHeight() {
	// locals in the PS2 build (incl. inlined callees):
	// struct IVehicleSpecificationInternal *p;
	// struct IVehicleSpecification *from;
  return ((this->m_piSpecification).m_pPointer)->m_Bounds[1];
}

// 0x2f7b30 CVehicle::DetachLinkedPhysicalChildren
void CVehicle::DetachLinkedPhysicalChildren(struct cDamageSection *pDSec, struct SNewVehicleHierarchyPart &currentPart, struct MAm4 &currenttransform, bool nofragments) {
	for (int count = (int)currentPart.m_nskip - 1, child = 1; count > 0; count--, child++) {
		int16 damagePartRef = (&currentPart)[child].m_DamagePartRef;
		if ((long)damagePartRef != -1 && (long)damagePartRef < (long)this->m_NumDS) {
			cDamageSection *tpDSec = this->m_pDSecs->m_DSecs + damagePartRef;
			ushort dsState = (ushort)tpDSec->state;
			if (1 < dsState && dsState < 4) {
				tpDSec->DSstatechange(eDetached, this, currenttransform, false, nullptr, nofragments);
			}
		}
	}
}

// 0x2f7c10 CVehicle::PostPhysicsStep
void CVehicle::PostPhysicsStep() {
  this->UpdateState();
  return;
}

// 0x2f7c30 CVehicle::PostCollisionCallBack
void CVehicle::PostCollisionCallBack(PHbaseObj *object, PHbaseObj *collidedObject, PHcollisionFrameInfo *collisionFrameInfo, struct MAv3 *impulse) {
  this->PostCollisionCallBackInternal(object, collidedObject, collisionFrameInfo, impulse);
  return;
}

// 0x2f7c50 CVehicle::GetVehicleMatrix
void CVehicle::GetVehicleMatrix(struct MAm4 &m4VehicleMatrix, struct MAm4 &inverse) {
	MAm4 matt = this->m_piQueryHandling.m_pPointer->GetMatrix();
	this->CorrectVehicleOrigin(matt);
	m4VehicleMatrix = matt;
	inverse.invertRotateTranslate(m4VehicleMatrix);
}

// 0x2f7cf0 cDamageSection::Step
void cDamageSection::Step(struct CVehicle *pParent, float frac) {
	if (this->nocollidetimer != 0.0f) {
		this->nocollidetimer = this->nocollidetimer - frac;
		if (this->nocollidetimer <= 0.0f) {
			this->nocollidetimer = 0.0f;
		}
	}
	if ((ushort)this->state == 3 && this->pPhys != nullptr &&
	    (BITCAST(float, phObjectGetJointPos((OBobject *)this->pPhys)) < -1.1780972f ||
	     1.1780972f < BITCAST(float, phObjectGetJointPos((OBobject *)this->pPhys)))) {
		MAm4 id;
		AP_SET4(id.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(id.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
		AP_SET4(id.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
		AP_SET4(id.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
		this->DSstatechange(eDetached, pParent, id, true, nullptr, false);
	}
}

// 0x2f7e08 cDamageSection::MakeUnPhysical
void cDamageSection::MakeUnPhysical() {
  phObjectKill((PHbaseObj *)this->pPhys);
  this->pPhys = nullptr;
  return;
}

// 0x2f7e38 cDamageSection::MultiUnlink
void cDamageSection::MultiUnlink(struct CVehicle *pOwner) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CVehicle *pToCopy;
	// struct CVehicle *from;
	// struct CVehicle *p;
	// struct IVehicle *from;
  phObjectBreakJoint(this->pPhys);
  phObjectPostCollisionCallBackDataSet((PHbaseObj *)this->pPhys,0);
  (pOwner)->DecPhysicalChildren();
  ((CIVehicleManager *)(_7hamster_g_aSingletons[0xc4]))->CIVehicleManager::ReleaseMultibodyPanelToken(CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))(pOwner)});
  return;
}

// 0x2f7ea0 CVehicle::CopyCollisionModel
void CVehicle::CopyCollisionModel(PHobject *pPhys) {
  IVehicleSpecificationInternal *pIVar1;
  
  pIVar1 = (this->m_piSpecification).m_pPointer;
  this->m_CrumpleZoneL[0] = BITCAST(float,this->m_pParams->m_TweakVals[0x26].data);
  this->m_CrumpleZoneL[1] = BITCAST(float,this->m_pParams->m_TweakVals[0x27].data);
  this->m_LongBoxIndex = pIVar1->m_LongBoxIndex;
  this->m_LongBoxZAxis = pIVar1->m_LongBoxZAxis;
  return;
}

// 0x2f7ed0 CVehicle::MoveAMovingPart
void CVehicle::MoveAMovingPart(int32 index, struct MAm4 &Tin, bool bOverride, bool bIdentity) {
	if (!this->GetMovingPartHolderIfNecessary()) {
		return;
	}
	sData &d = this->m_pMParts->m_MParts[index].data;
	d.m_trans = Tin;
	d.m_bIdentity = bIdentity;
	d.m_bOverride = bOverride;
	d.m_prtrans = Tin;
	d.m_bLastIdentity = bIdentity;
	d.m_bLastOverride = bOverride;
	this->m_bStepHierarchyFlattened = false;
}

// 0x2f7f90 CVehicle::QueryVehicleDamage
MAreal CVehicle::QueryVehicleDamage(bool undriveablefull) {
  bool bVar1;
  MAreal MVar2;
  
  if ((undriveablefull) && (bVar1 = (this)->IsImmobilised(), bVar1)) {
    MVar2 = 1.0f;
  }
  else {
    MVar2 = this->QueryVehicleDamageInternal();
  }
  return MVar2;
}

// 0x2f7fe8 CVehicle::GetLRPosition
MAreal CVehicle::GetLRPosition(struct MAv3 &colpoint) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal lr;
	// MAreal tlr;
	// struct IVehicleSpecificationInternal *p;
	// struct IVehicleSpecification *from;
	// MAreal x;
  float fVar1;
  float fVar2;
  
  fVar2 = (AP_F4(colpoint.m_Vector)[0] / (((this->m_piSpecification).m_pPointer)->m_Bounds[0] * 0.5f) + 1.0f ) * 0.5f;
  fVar1 = 1.0f - ABS(fVar2);
  return fVar2 * (1.0f - fVar1 * fVar1 * fVar1);
}

// 0x2f8030 CVehicle::GetPhysicsObjects
uint CVehicle::GetPhysicsObjects(PHbaseObj **list, uint maxreturn) {
	if (maxreturn == 0) {
		return 0;
	}
	uint count = 0;
	uint remaining = maxreturn - 1;
	list[count++] = (PHbaseObj *)this->m_piHandling.m_pPointer->GetPhysicsObject();
	if (this->m_pDSecs != nullptr && this->m_NumDS > 0 && remaining != 0) {
		for (int i = 0; i < this->m_NumDS; i++) {
			PHobject *phys = this->m_pDSecs->m_DSecs[i].GetPhysics();
			if (phys != nullptr) {
				list[count++] = (PHbaseObj *)phys;
				remaining--;
			}
			if (remaining == 0) {
				break;
			}
		}
	}
	return count;
}

// 0x2f8138 CVehicle::MakeStaticInternal
bool CVehicle::MakeStaticInternal() {
  IHandlingInternal *pIVar1;
  bool makeStatic;
  
  pIVar1 = (this->m_piHandling).m_pPointer;
  makeStatic = (pIVar1)->MakeStatic();
  return makeStatic;
}

// 0x2f8168 CVehicle::MakeDynamicInternal
bool CVehicle::MakeDynamicInternal() {
  IHandlingInternal *pIVar1;
  bool makeDynamic;
  
  pIVar1 = (this->m_piHandling).m_pPointer;
  makeDynamic = (pIVar1)->MakeDynamic();
  return makeDynamic;
}

// 0x2f8198 CVehicle::MakeInfiniteMassInternal
bool CVehicle::MakeInfiniteMassInternal() {
  IHandlingInternal *pIVar1;
  bool makeInfiniteMass;
  
  pIVar1 = (this->m_piHandling).m_pPointer;
  makeInfiniteMass = (pIVar1)->MakeInfiniteMass();
  return makeInfiniteMass;
}

// 0x2f81c8 CVehicle::GetTint
uint32 CVehicle::GetTint() {
  return (uint32)this->m_TintIdx;
}

// 0x2f81d0 cDamageSection::GlassShatter
void cDamageSection::GlassShatter(struct CVehicle *pOwner) {
	pOwner->GlassShatter((int32)(this - &pOwner->m_pDSecs->m_DSecs[0]));
}

// 0x2f8208 sLampState::SmashIt
void sLampState::SmashIt(struct CVehicle *pOwner, ePartSubType type) {
	// lamp index: byte offset into m_Lamps times the inverse of 3 (mod 2^32), sra 2 (exact /12)
	int32 byteOffset = (int32)((const char *)this - (const char *)&pOwner->m_Lamps[0]);
	int32 lpid = (int32)((uint32)byteOffset * 0xaaaaaaabu) >> 2;
	pOwner->SmashIt(type, (uint)lpid);
}

// 0x2f8248 CVehicle::ApplyImpulseAtCOG
void CVehicle::ApplyImpulseAtCOG(MAv4ref impulse, MAv4ref torque) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv3 imp;
	// struct MAv3 torquemada;
  IHandlingInternal *pIVar1;
  PHobject *physicsObject;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  MAv3 imp;
  MAv3 torquemada;
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  
  fVar4 = 0.0f;
  fVar5 = 0.0f;
  fVar6 = 0.0f;
  fVar7 = 0.0f;
  pIVar1 = (this->m_piHandling).m_pPointer;
  physicsObject = (pIVar1)->GetPhysicsObject();
  fStack_30 = AP_F4(impulse.m_Vector)[0];
  fStack_2c = AP_F4(impulse.m_Vector)[1];
  fStack_28 = AP_F4(impulse.m_Vector)[2];
  AP_SET3(imp.m_Vector, fVar4 + fStack_30, fVar5 + fStack_2c, fVar6 + fStack_28);
  fStack_20 = AP_F4(torque.m_Vector)[0];
  fStack_1c = AP_F4(torque.m_Vector)[1];
  fStack_18 = AP_F4(torque.m_Vector)[2];
  AP_SET3(torquemada.m_Vector, fVar4 + fStack_20, fVar5 + fStack_1c, fVar6 + fStack_18);
  AP_F4(imp.m_Vector)[3] = fVar7 - fVar7;
  AP_F4(torquemada.m_Vector)[3] = fVar7 - fVar7;
  phObjectApplyImpulseAtCOG(physicsObject,&imp,&torquemada);
  return;
}

// 0x2f82c0 CVehicle::ApplyImpulseAtPoint
void CVehicle::ApplyImpulseAtPoint(MAv4ref impulse, MAv4ref point) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv3 imp;
	// struct MAv3 where;
  IHandlingInternal *pIVar1;
  PHobject *physicsObject;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  MAv3 imp;
  MAv3 where;
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  
  fVar4 = 0.0f;
  fVar5 = 0.0f;
  fVar6 = 0.0f;
  fVar7 = 0.0f;
  pIVar1 = (this->m_piHandling).m_pPointer;
  physicsObject = (pIVar1)->GetPhysicsObject();
  fStack_30 = AP_F4(impulse.m_Vector)[0];
  fStack_2c = AP_F4(impulse.m_Vector)[1];
  fStack_28 = AP_F4(impulse.m_Vector)[2];
  AP_SET3(imp.m_Vector, fVar4 + fStack_30, fVar5 + fStack_2c, fVar6 + fStack_28);
  fStack_20 = AP_F4(point.m_Vector)[0];
  fStack_1c = AP_F4(point.m_Vector)[1];
  fStack_18 = AP_F4(point.m_Vector)[2];
  AP_SET3(where.m_Vector, fVar4 + fStack_20, fVar5 + fStack_1c, fVar6 + fStack_18);
  AP_F4(imp.m_Vector)[3] = fVar7 - fVar7;
  AP_F4(where.m_Vector)[3] = fVar7 - fVar7;
  phObjectApplyImpulse(physicsObject,&imp,&where);
  return;
}

// 0x2f8338 CVehicle::ApplyPhysicsState
void CVehicle::ApplyPhysicsState(struct IOverridePhysics__cMaskedSnapshot *pState) {
  IHandlingInternal *pIVar1;
  bool bVar3;
  
  pIVar1 = (this->m_piHandling).m_pPointer;
  (pIVar1)->ApplyPhysicsState(pState);
  bVar3 = pState->DoNotUpdate();
  if (!bVar3) {
    this->UpdateMovingParts();
    bVar3 = pState->ShortHop();
    if (!bVar3) {
      this->UpdateMovingParts();
    }
  }
  return;
}

// 0x2f83b0 ApplyDamageDigest
void ApplyDamageDigest(struct CVehicle *pVehicle, struct sDamageDigest &digest) {
  return;
}

// 0x2f83b8 sCVehicleCreationData::Fill
void sCVehicleCreationData::Fill(struct CVehicle *pVehicle, struct sCVehicleCreationDamage &dmg, struct sCVehicleCreationBullets &blt) {
	this->hasdamage = dmg.sCVehicleCreationDamage::Fill(pVehicle) ? 1 : 0;
	this->hasbullets = blt.sCVehicleCreationBullets::Fill(pVehicle) ? 1 : 0;
	this->isblownup = (pVehicle->m_bKaboomed != false || pVehicle->m_bExploded != false) ? 1 : 0;
}

// 0x2f8480 nVehicleHackyWorkAroundAnnoyances::WindowFrostEvent
void nVehicleHackyWorkAroundAnnoyances__WindowFrostEvent(struct CVehicle *pVehicle) {
  pVehicle->m_bGlassFrostEvent = true;
  return;
}

// 0x2f8490 nVehicleHackyWorkAroundAnnoyances::HasBulletproofGlass
bool nVehicleHackyWorkAroundAnnoyances__HasBulletproofGlass(struct CVehicle *pVehicle) {
  bool bVar1;
  
  bVar1 = false;
  if ((pVehicle->m_bIsBulletProof != false) || ((pVehicle->m_pChav != nullptr && ((pVehicle->m_pChav->KitParts >> 0xe & 1) != 0))))
  {
    bVar1 = true;
  }
  return bVar1;
}

// 0x2f84c8 nVehicleHackyWorkAroundAnnoyances::IsIndestructible
bool nVehicleHackyWorkAroundAnnoyances__IsIndestructible(struct CVehicle *pVehicle) {
  bool bVar1;
  
  bVar1 = false;
  if (pVehicle->m_PhysicsPri == eVehicleControlHighestPlayer) {
    bVar1 = ((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->IsCheatActive(eCheat_IndestructableCars);
  }
  return bVar1;
}

// 0x2f8500 nVehicleHackyWorkAroundAnnoyances::HasWindow
bool nVehicleHackyWorkAroundAnnoyances__HasWindow(struct CVehicle *pVehicle, struct cDamageSection *pDSec) {
	return pVehicle->m_piSpecification.m_pPointer->m_Window[pDSec - &pVehicle->m_pDSecs->m_DSecs[0]].haswindow;
}

// 0x2f8540 IOverridePhysics::cMaskedSnapshot::SetPosition
void IOverridePhysics__cMaskedSnapshot::SetPosition(MAv4ref vin) {
  uint flags2;
  
  flags2 = this->flags;
  AP_COPY4((this->position).m_Vector, vin.m_Vector);
  this->flags = flags2 | 1;
  return;
}

// 0x2f8558 IOverridePhysics::cMaskedSnapshot::SetOrientation
void IOverridePhysics__cMaskedSnapshot::SetOrientation(MAqref qin) {
  uint flags2;
  
  flags2 = this->flags;
  AP_COPY4((this->orientation).m_Quaternion, qin.m_Quaternion);
  this->flags = flags2 | 2;
  return;
}

// 0x2f8570 IOverridePhysics::cMaskedSnapshot::SetVelocity
void IOverridePhysics__cMaskedSnapshot::SetVelocity(MAv4ref vin) {
  uint flags2;
  
  flags2 = this->flags;
  AP_COPY4((this->velocity).m_Vector, vin.m_Vector);
  this->flags = flags2 | 4;
  return;
}

// 0x2f8588 IOverridePhysics::cMaskedSnapshot::SetAngularVelocity
void IOverridePhysics__cMaskedSnapshot::SetAngularVelocity(MAv4ref vin) {
  uint flags2;
  
  flags2 = this->flags;
  AP_COPY4((this->avel).m_Vector, vin.m_Vector);
  this->flags = flags2 | 8;
  return;
}

// 0x2f85a8 IOverridePhysics::cMaskedSnapshot::SetFWSpeed
void IOverridePhysics__cMaskedSnapshot::SetFWSpeed(float fin) {
  this->fwspeed = fin;
  this->flags = this->flags | 0x20;
  return;
}

// 0x2f85c0 IOverridePhysics::cMaskedSnapshot::SetRWSpeed
void IOverridePhysics__cMaskedSnapshot::SetRWSpeed(float fin) {
  this->rwspeed = fin;
  this->flags = this->flags | 0x40;
  return;
}

// 0x2f85d8 IOverridePhysics::cMaskedSnapshot::SetShortHop
void IOverridePhysics__cMaskedSnapshot::SetShortHop(bool yn) {
  if (yn) {
    this->flags = this->flags | 0x80;
    return;
  }
  this->flags = this->flags & 0xffffff7f;
  return;
}

// 0x2f8600 IOverridePhysics::cMaskedSnapshot::SetDoNotUpdate
void IOverridePhysics__cMaskedSnapshot::SetDoNotUpdate(bool yn) {
  if (yn) {
    this->flags = this->flags | 0x100;
    return;
  }
  this->flags = this->flags & 0xfffffeff;
  return;
}

// 0x2f8630 IOverridePhysics::cMaskedSnapshot::UseSteer
bool IOverridePhysics__cMaskedSnapshot::UseSteer() {
	return (bool)((this->flags >> 4) & 1);
}

// 0x2f8640 IOverridePhysics::cMaskedSnapshot::UseFWSpeed
bool IOverridePhysics__cMaskedSnapshot::UseFWSpeed() {
	return (bool)((this->flags >> 5) & 1);
}

// 0x2f8650 IOverridePhysics::cMaskedSnapshot::UseRWSpeed
bool IOverridePhysics__cMaskedSnapshot::UseRWSpeed() {
	return (bool)((this->flags >> 6) & 1);
}

// 0x2f8660 IOverridePhysics::cMaskedSnapshot::ShortHop
bool IOverridePhysics__cMaskedSnapshot::ShortHop() {
  return (bool)((byte)this->flags >> 7);
}

// 0x2f8670 IOverridePhysics::cMaskedSnapshot::DoNotUpdate
bool IOverridePhysics__cMaskedSnapshot::DoNotUpdate() {
	return (bool)((this->flags >> 8) & 1);
}

// 0x2f86b8 IOverridePhysics::cMaskedSnapshot::GetSteer
float IOverridePhysics__cMaskedSnapshot::GetSteer() {
  return this->steer;
}

// 0x2f86c0 IOverridePhysics::cMaskedSnapshot::GetFWSpeed
float IOverridePhysics__cMaskedSnapshot::GetFWSpeed() {
  return this->fwspeed;
}

// 0x2f86c8 IOverridePhysics::cMaskedSnapshot::GetRWSpeed
float IOverridePhysics__cMaskedSnapshot::GetRWSpeed() {
  return this->rwspeed;
}

// 0x3d5ba8 cDamageSection::~cDamageSection
cDamageSection::~cDamageSection() {

  return;
}

// 0x3d5bd8 cDamageSection::GetTDamage
MAreal cDamageSection::GetTDamage() {
  return this->Cdamage * 4.0f;
}

// 0x3d5bf0 cDamageSection::GetState
eState cDamageSection::GetState() {
	return (eState)(ushort)this->state;
}

// 0x3d5bf8 cDamageSection::GetPhysics
PHobject *cDamageSection::GetPhysics() {
  return this->pPhys;
}

// 0x3d5c00 cDamageSection::GetDamage
MAreal cDamageSection::GetDamage(eZone z) {
  return this->damage[z];
}

// 0x3d5c10 cDamageSection::Reset
void cDamageSection::Reset() {
	this->state = eNormal;
	this->lastdamage = 0.0f;
	this->flags = 0;
	this->damage[1] = 0.0f;
	this->damage[0] = 0.0f;
	this->pPhys = nullptr;
	this->nocollidetimer = 0.0f;
	this->autoclosetimer = 0.0f;
	this->Cdamage3 = 0.0f;
	this->Cdamage = 0.0f;
	this->Bdamage = 0.0f;
	this->window.state = (eState__700_30901)0;
	this->window.hits = 0;
}

// 0x3d5c50 cDamageSection::GetBulletDamage
MAreal cDamageSection::GetBulletDamage() {
  return this->Bdamage;
}

// 0x3d5c58 cDamageSection::GetWindowState
eWindowState cDamageSection::GetWindowState() {
	return (eWindowState)(unsigned char)this->window.state;
}

// 0x3d5c60 cDamageSection::SetWindowState
void cDamageSection::SetWindowState(eState__700_30901 newstate, struct CVehicle *pOwner, bool bNoBulletProof) {
	if ((int)newstate < (int)(uint)(unsigned char)this->window.state) {
		return;
	}
	bool bulletProof = false;
	if (1 < (int)newstate && !bNoBulletProof) {
		bulletProof = nVehicleHackyWorkAroundAnnoyances__HasBulletproofGlass(pOwner);
	}
	if (bulletProof) {
		return;
	}
	if (nVehicleHackyWorkAroundAnnoyances__IsIndestructible(pOwner)) {
		return;
	}
	bool hasWindow = nVehicleHackyWorkAroundAnnoyances__HasWindow(pOwner, this);
	if (newstate == eFrosty && this->window.state != eFrosty && hasWindow) {
		nVehicleHackyWorkAroundAnnoyances__WindowFrostEvent(pOwner);
	}
	if (newstate == eSmashed && this->window.state != eSmashed && hasWindow) {
		this->GlassShatter(pOwner);
	}
	if (this->window.hits < 2 && newstate == eFrosty) {
		this->window.hits = 2;
	}
	if (this->window.hits < 3 && newstate == eSmashed) {
		this->window.hits = 3;
	}
	this->window.state = newstate;
}

// 0x3d5db0 sBulletHolder::sPanelData::Reset
void sBulletHolder__sPanelData::Reset() {
  memset(this->m_nActive,0,0x40);
  this->damage[0] = 0.0f;
  this->damage[1] = 0.0f;
  memset(this->numbuckets,0,8);
  return;
}

// 0x3d5e00 sMovingPart::~sMovingPart
sMovingPart::~sMovingPart() {

  return;
}

// 0x3d5e30 sMovingPart::Reset
void sMovingPart::Reset() {
  AP_SET4((this->data).m_prtrans.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
  AP_SET4((this->data).m_prtrans.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
  AP_SET4((this->data).m_prtrans.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
  AP_SET4((this->data).m_prtrans.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
  (this->data).m_bIdentity = true;
  (this->data).m_bOverride = false;
  AP_SET4((this->data).m_trans.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
  AP_SET4((this->data).m_trans.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
  AP_SET4((this->data).m_trans.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
  AP_SET4((this->data).m_trans.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
  (this->data).m_bLastIdentity = true;
  (this->data).m_bMiss1Store = false;
  (this->data).m_bLastOverride = false;
  return;
}

// 0x3d5ea0 sMovingPart::GetTransform
struct MAm4 sMovingPart::GetTransform() {
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  float fVar1;
  float fVar2;
  float fVar3;
  
  fVar1 = AP_F4((this->data).m_trans.m_Matrix.col[0])[1];
  fVar2 = AP_F4((this->data).m_trans.m_Matrix.col[0])[2];
  fVar3 = AP_F4((this->data).m_trans.m_Matrix.col[0])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[0], AP_F4((this->data).m_trans.m_Matrix.col[0])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->data).m_trans.m_Matrix.col[1])[1];
  fVar2 = AP_F4((this->data).m_trans.m_Matrix.col[1])[2];
  fVar3 = AP_F4((this->data).m_trans.m_Matrix.col[1])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[1], AP_F4((this->data).m_trans.m_Matrix.col[1])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->data).m_trans.m_Matrix.col[2])[1];
  fVar2 = AP_F4((this->data).m_trans.m_Matrix.col[2])[2];
  fVar3 = AP_F4((this->data).m_trans.m_Matrix.col[2])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[2], AP_F4((this->data).m_trans.m_Matrix.col[2])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->data).m_trans.m_Matrix.col[3])[1];
  fVar2 = AP_F4((this->data).m_trans.m_Matrix.col[3])[2];
  fVar3 = AP_F4((this->data).m_trans.m_Matrix.col[3])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[3], AP_F4((this->data).m_trans.m_Matrix.col[3])[0], fVar1, fVar2, fVar3);
  return __ret;
}

// 0x3d5ec8 CVehicle::RestoreDamage
void CVehicle::RestoreDamage(void *creationdata) {
  this->m_bDamageFXEmbargo = 2;
  this->RestoreState(creationdata);
  return;
}

// 0x3d5ee8 CVehicle::SetIValue
void CVehicle::SetIValue(eIValue val, float f) {
	// max.s f, 0.0f; (uint)val < 5 (sltiu), jump table at 0x452100
	float clamped = (0.0f < f) ? f : 0.0f;
	switch ((uint)val) {
	case eDamageMultiplier: this->m_ISoft = clamped; break;
	case eExplosionDamageMultiplier: this->m_ESoft = clamped; break;
	case eWheelDamageMultiplier: this->m_WSoft = clamped; break;
	case eFragility: this->m_IFrag = clamped; break;
	case eBulletDamageMultiplier: this->m_BSoft = clamped; break;
	default: break;
	}
}

// 0x3d5f78 CVehicle::IsUnderForcedControls
bool CVehicle::IsUnderForcedControls() {
  return this->m_bForcedControl;
}

// 0x3d5f80 CVehicle::ForceControls
void CVehicle::ForceControls(bool onoff, struct SVehicleManipulationPacket *ppkt) {
	this->m_bForcedControl = onoff;
	if (onoff && ppkt != nullptr) {
		this->m_ForcedInputs = *ppkt;   // 0x18-byte copy (ldl/ldr, sdl/sdr)
		this->SendManipulationPacket(*ppkt);   // virtual, vtable[2]
	}
}

// 0x3d5ff0 CVehicle::GetNetworkWrapper
struct cNetworkVehicleTransmitterWrapper *CVehicle::GetNetworkWrapper() {
  return this->m_pNetworkWrapper;
}

// 0x3d5ff8 CVehicle::SetNetworkWrapper
void CVehicle::SetNetworkWrapper(struct cNetworkVehicleTransmitterWrapper *pWrap) {
  this->m_pNetworkWrapper = pWrap;
  return;
}

// 0x3d6000 CVehicle::SetNetworkHandle
void CVehicle::SetNetworkHandle(unsigned int handle) {
  this->m_NetworkHandle = handle;
  return;
}

// 0x3d6008 CVehicle::GetNetworkHandle
unsigned int CVehicle::GetNetworkHandle() {
  return this->m_NetworkHandle;
}

// 0x3d6010 CVehicle::SetCustomCarData
void CVehicle::SetCustomCarData(struct sCustomCar *pChav, struct cVehicleProperties *pProps, void *pBuffer) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  byte bVar1;
  byte bVar2;
  
  this->m_pDamageBuffer = (uint32 *)(pBuffer);
  this->m_pParams = pProps;
  this->m_pChav = pChav;
  if (pProps == (cVehicleProperties *)0x0) {
    this->m_pParams = &((this->m_piSpecification).m_pPointer)->m_HandlingMagicVals;
  }
  if (pChav != (sCustomCar *)0x0) {
    bVar1 = (pChav->basetint).rgb[2];
    bVar2 = (pChav->basetint).rgb[1];
    AP_F4((this->m_Tint).m_Vector)[0] = (float)(pChav->basetint).rgb[0] * 0.003921569f;
    AP_F4((this->m_Tint).m_Vector)[1] = (float)bVar2 * 0.003921569f;
    AP_F4((this->m_Tint).m_Vector)[2] = (float)bVar1 * 0.003921569f;
    AP_F4((this->m_Tint).m_Vector)[3] = 1.0f;
  }
  return;
}

// 0x3d60b0 CVehicle::GetCustomCarData
struct sCustomCar *CVehicle::GetCustomCarData() {
  return this->m_pChav;
}

// 0x3d60b8 CVehicle::GetVehicleProperties
struct cVehicleProperties *CVehicle::GetVehicleProperties() {
  return this->m_pParams;
}

// 0x3d60c0 CVehicle::GetHornVolume
MAreal CVehicle::GetHornVolume() {
  return this->m_HornVolume;
}

// 0x3d60c8 CVehicle::SetLodHint
void CVehicle::SetLodHint(ELodHint eLodHint) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ICharacter_int_ piChar;
  CAutoPtr_ICharacter_int_ CVar1;
  IHandlingInternal *pIVar2;
  
  this->m_eLodHint = eLodHint;
  if (eLodHint == ELodHint_DrawTimeUpdatesOnly || eLodHint == ELodHint_PanelDrawingLodsOnly) {
    pIVar2 = (this->m_piHandling).m_pPointer;
  }
  else {
    CVar1 = this->GetDriver();
    if ((CVar1.m_pPointer != nullptr) && (CVar1 = this->GetDriver(), CVar1.m_pPointer != nullptr)) {
      ((CVar1.m_pPointer))->SetLodHint(eLodHint);
    }
    ((CVehicle__sPassengers *)(&this->m_Passengers))->SetLodHint(eLodHint);
    pIVar2 = (this->m_piHandling).m_pPointer;
  }
  (pIVar2)->SetLodHint(eLodHint);
  return;
}

// 0x3d6180 CVehicle::GetLodHint
ELodHint CVehicle::GetLodHint() {
  return this->m_eLodHint;
}

// 0x3d6188 CVehicle::HowWereYouDrawn
ELodType CVehicle::HowWereYouDrawn() {
  return this->m_LodDrawn;
}

// 0x3d6190 CVehicle::SetPhysicsState
bool CVehicle::SetPhysicsState(eVehicleMainPhysicsState in) {
	// locals in the PS2 build (incl. inlined callees):
	// bool ret;
	// PHobject *pObj;
	// struct MAv3 gravity;
	// uint128_t t1;
	// uint128_t t2;
  IHandlingInternal *pIVar1;
  bool ret;
  PHobject *pObj;
  MAv3 gravity;
  
  ret = true;
  if (this->m_PhysicsState == eSuspended) {
    pIVar1 = (this->m_piHandling).m_pPointer;
    pObj = (pIVar1)->GetPhysicsObject();
    phObjectPreCollisionCallBackDataSet((PHbaseObj *)pObj, (void *)(uintptr_t)1);
  }
  if (in == eStatic) {
    ret = this->MakeStaticInternal();
  }
  else if ((int)in < 2) {
    if (in == eDynamic) {
      ret = this->MakeDynamicInternal();
    }
  }
  else if (in == eInfiniteMass) {
    ret = this->MakeInfiniteMassInternal();
  }
  else if (in == eSuspended) {
    ret = this->MakeStaticInternal();
    if (!ret) {
      return ret;
    }
    pIVar1 = (this->m_piHandling).m_pPointer;
    pObj = (pIVar1)->GetPhysicsObject();
    phObjectPreCollisionCallBackDataSet((PHbaseObj *)pObj, (void *)(uintptr_t)2);
    AP_SET4(gravity.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
    phObjectGravitySet(pObj,&gravity);
  }
  if (ret != false) {
    this->m_PhysicsState = in;
  }
  return ret;
}

// 0x3d62d0 CVehicle::GetDamagePart
struct IVehicleDamagePart *CVehicle::GetDamagePart(int32 index) {
  cDamageSection *pcVar1;
  
  pcVar1 = (cDamageSection *)0x0;
  if (this->m_pDSecs != (CVehicle__cDamageSectionHolder *)0x0) {
        pcVar1 = &(((CVehicle__cDamageSectionHolder *)(this->m_pDSecs))->CVehicle__cDamageSectionHolder::GetDSec(index));
  }
  return (IVehicleDamagePart *)pcVar1;
}

// 0x3d62f8 CVehicle::GetMovingPart
struct IVehicleMovingPart *CVehicle::GetMovingPart(int32 index) {
  sMovingPart *psVar1;
  
  psVar1 = (sMovingPart *)0x0;
  if (this->m_pMParts != (CVehicle__cMovingPartHolder *)0x0) {
        psVar1 = &(((CVehicle__cMovingPartHolder *)(this->m_pMParts))->CVehicle__cMovingPartHolder::GetMPart(index));
  }
  return (IVehicleMovingPart *)psVar1;
}

// 0x3d6320 CVehicle::ForceDPStateChange
void CVehicle::ForceDPStateChange(int32 dpid, eState newstate, PHobject *pLinkMeInstead, bool nofragments) {
	// locals in the PS2 build (incl. inlined callees):
	// int32 dpid;
	// PHobject *pLinkMeInstead;
	// bool nofragments;
	// struct MAm4 matt;
  bool bVar1;
  cDamageSection *this_00;
  MAm4 matt;
  
  bVar1 = this->GetDamageSectionHolderIfNecessary();
  if ((bVar1) && ((((int)newstate < 1 || 4 < (int)newstate || (bVar1 = this->GetMovingPartHolderIfNecessary(), bVar1)) && (dpid != -1)))) {
    this->GetFlattenedPartTransform(this->m_pDPLUT[dpid], matt);
        this_00 = &(((CVehicle__cDamageSectionHolder *)(this->m_pDSecs))->CVehicle__cDamageSectionHolder::GetDSec(dpid));
    ((cDamageSection *)(this_00))->cDamageSection::DSstatechange(newstate, this, matt, true, pLinkMeInstead, nofragments);
  }
  return;
}

// 0x3d63f0 CVehicle::IsWheelShot
bool CVehicle::IsWheelShot(eWheelIndex i) {
  bool tyreShot;
  
  tyreShot = ((CVehicle__sDamageWheelHolder *)(&this->m_damagewheels))->TyreShot(i);
  return tyreShot;
}

// 0x3d6410 CVehicle::IsWheelDetached
bool CVehicle::IsWheelDetached(eWheelIndex i) {
  bool wheelDetached;
  
  wheelDetached = ((CVehicle__sDamageWheelHolder *)(&this->m_damagewheels))->WheelDetached(i);
  return wheelDetached;
}

// 0x3d6430 CVehicle::GetWheelContactPosition
struct MAv4 CVehicle::GetWheelContactPosition(eWheelIndex i) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 pos;
	// eWheelIndex i;
	// MAreal y;
	// uint128_t t2;
	// uint128_t t1;
  IVehicleSpecificationInternal *pIVar1;
  CVehicleSpecification *this_00;
  bool bVar2;
  MAv4 MVar3;
  MAv4 MVar4;
  float y;
  
  bVar2 = ((CVehicle__sDamageWheelHolder *)(&this->m_damagewheels))->CVehicle__sDamageWheelHolder::TyreShot(i);
  if (bVar2) {
    pIVar1 = (this->m_piSpecification).m_pPointer;
    y = pIVar1->m_damagewheelradius;
    AP_F4(MVar3.m_Vector)[1] =
         AP_F4(pIVar1->m_WheelPositions[i].m_Vector)[1] + AP_F4(pIVar1->m_RideHeight[i].m_Vector)[1];
    AP_F4(MVar3.m_Vector)[0] =
         AP_F4(pIVar1->m_WheelPositions[i].m_Vector)[0] + AP_F4(pIVar1->m_RideHeight[i].m_Vector)[0];
    AP_F4(MVar3.m_Vector)[2] =
         AP_F4(pIVar1->m_WheelPositions[i].m_Vector)[2] + AP_F4(pIVar1->m_RideHeight[i].m_Vector)[2];
    AP_F4(MVar3.m_Vector)[3] =
         AP_F4(pIVar1->m_WheelPositions[i].m_Vector)[3] + AP_F4(pIVar1->m_RideHeight[i].m_Vector)[3];
  }
  else {
    this_00 = (CVehicleSpecification *)(this->m_piSpecification).m_pPointer;
    MVar3 = ((CVehicleSpecification *)(this_00))->CVehicleSpecification::GetWheelCentrePosition(i, this->m_pParams);
    y = this_00->m_WheelRadii[i];
  }
  AP_F4(MVar4.m_Vector)[0] = AP_F4(MVar3.m_Vector)[0] - 0.0f;
  AP_F4(MVar4.m_Vector)[1] = AP_F4(MVar3.m_Vector)[1] - y;
  AP_F4(MVar4.m_Vector)[2] = AP_F4(MVar3.m_Vector)[2] - 0.0f;
  AP_F4(MVar4.m_Vector)[3] = AP_F4(MVar3.m_Vector)[3] - 0.0f;
  return AP_VEC<MAv4>(MVar4.m_Vector);
}

// 0x3d64f0 CVehicle::GetWheelCentrePosition
struct MAv4 CVehicle::GetWheelCentrePosition(eWheelIndex i) {
	IVehicleSpecificationInternal *spec = this->m_piSpecification.m_pPointer;
	MAv4 rideHeight;
	if (this->m_pParams == nullptr) {
		rideHeight = spec->m_RideHeight[i];
	} else {
		rideHeight = CVehicleSpecification::GetRideheightAdjust(i, spec->m_htype, this->m_pParams);
	}
	MAv4 position;
	for (int lane = 0; lane < 4; lane++) {
		AP_F4(position.m_Vector)[lane] = AP_F4(spec->m_WheelPositions[i].m_Vector)[lane] + AP_F4(rideHeight.m_Vector)[lane];
	}
	return position;
}

// 0x3d6558 CVehicle::GetDamageWheelContactPosition
struct MAv4 CVehicle::GetDamageWheelContactPosition(eWheelIndex i) {
	IVehicleSpecificationInternal *spec = this->m_piSpecification.m_pPointer;
	MAv4 rideHeight;
	if (this->m_pParams == nullptr) {
		rideHeight = spec->m_RideHeight[i];
	} else {
		rideHeight = CVehicleSpecification::GetRideheightAdjust(i, spec->m_htype, this->m_pParams);
	}
	MAv4 position;
	AP_F4(position.m_Vector)[0] = (AP_F4(spec->m_WheelPositions[i].m_Vector)[0] + AP_F4(rideHeight.m_Vector)[0]) - 0.0f;
	AP_F4(position.m_Vector)[1] = (AP_F4(spec->m_WheelPositions[i].m_Vector)[1] + AP_F4(rideHeight.m_Vector)[1]) - spec->m_damagewheelradius;
	AP_F4(position.m_Vector)[2] = (AP_F4(spec->m_WheelPositions[i].m_Vector)[2] + AP_F4(rideHeight.m_Vector)[2]) - 0.0f;
	AP_F4(position.m_Vector)[3] = (AP_F4(spec->m_WheelPositions[i].m_Vector)[3] + AP_F4(rideHeight.m_Vector)[3]) - 0.0f;
	return position;
}

// 0x3d65e0 CVehicle::IsImmobilised
bool CVehicle::IsImmobilised() {
  IHandlingInternal *pIVar1;
  bool isDead;
  bool bVar4;
  
  isDead = this->IsDead();
  bVar4 = true;
  if (!isDead) {
    pIVar1 = (this->m_piHandling).m_pPointer;
    bVar4 = (pIVar1)->IsImmobilised();
  }
  return bVar4;
}

// 0x3d6630 CVehicle::IsDead
bool CVehicle::IsDead() {
  bool bVar1;
  
  bVar1 = true;
  if ((this->m_bExploded == false) && (bVar1 = this->m_bDead != false, this->m_bDead == false)) {
    this->QueryVehicleDamageInternal();
    bVar1 = this->m_bDead != false;
  }
  return bVar1;
}

// 0x3d6678 CVehicle::GetVehicleWidth
float CVehicle::GetVehicleWidth() {
  CAutoPtr_const_IVehicleSpecification_int_ specification;
  
  specification = this->GetSpecification();
  return (specification.m_pPointer)->m_Bounds[0];
}

// 0x3d6698 CVehicle::GetVehicleSize
struct MAv3 CVehicle::GetVehicleSize() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  CAutoPtr_const_IVehicleSpecification_int_ CVar1;
  MAv3 MVar2;
  float fVar3;
  float fVar4;
  
  CVar1 = this->GetSpecification();
  fVar3 = (CVar1.m_pPointer)->m_Bounds[0];
  CVar1 = this->GetSpecification();
  fVar4 = (CVar1.m_pPointer)->m_Bounds[1];
  CVar1 = this->GetSpecification();
  AP_F4(MVar2.m_Vector)[1] = fVar4;
  AP_F4(MVar2.m_Vector)[0] = fVar3;
  AP_F4(MVar2.m_Vector)[2] = (CVar1.m_pPointer)->m_Bounds[2];
  AP_F4(MVar2.m_Vector)[3] = 0.0f;
  return AP_VEC<MAv3>(MVar2.m_Vector);
}

// 0x3d6700 CVehicle::GetVehicleChassisBaseHeight
float CVehicle::GetVehicleChassisBaseHeight() {
  CAutoPtr_const_IVehicleSpecification_int_ specification;
  
  specification = this->GetSpecification();
  return (specification.m_pPointer)->m_ChassisBase;
}

// 0x3d6720 CVehicle::ActivateLamp
void CVehicle::ActivateLamp(ePartSubType type, bool onoff, bool over) {
	SNewVehicleHierarchyPart *parts = this->m_pParts;
	sLampState *lamp = this->m_Lamps;
	for (sVisitNode *node = this->m_pLampsVL; node->part != 0xffffffff; node++) {
		if (lamp >= &this->m_Lamps[20]) {
			return;
		}
		SNewVehicleHierarchyPart *part = parts + node->part;
		if (part->m_eType == 8 && (int)type == (int)(ushort)part->m_eSubType) {
			lamp->bItsOn = onoff;
			if (onoff || over) {
				lamp->bExternal = true;
			} else {
				lamp->bExternal = false;
			}
		}
		if (parts[node->part].m_eType == 8) {
			lamp = lamp + 1;
		}
	}
}

// 0x3d6800 CVehicle::DisableBrakeSound
void CVehicle::DisableBrakeSound(bool onoff) {
  this->m_bNoBrakeSound = onoff;
  return;
}

// 0x3d6808 CVehicle::SetEngineTweak
void CVehicle::SetEngineTweak(float f) {
  IHandlingInternal *pIVar1;
  
  pIVar1 = (this->m_piHandling).m_pPointer;
  (pIVar1)->SetEngineTweak(f);
  return;
}

// 0x3d6838 CVehicle::SetTractionTweak
void CVehicle::SetTractionTweak(float f) {
  IHandlingInternal *pIVar1;
  
  pIVar1 = (this->m_piHandling).m_pPointer;
  (pIVar1)->SetTractionTweak(f);
  return;
}

// 0x3d6868 CVehicle::ReleaseRTModel
bool CVehicle::ReleaseRTModel(struct MAv4 &refpos) {
	if (this->m_pBulletHoleMgr == nullptr) {
		return false;
	}
	MAm4 m4VehicleMatrix = this->GetMatrix();
	return this->m_pBulletHoleMgr->sBulletHolder::ReleaseRTModel(this->m_piSpecification, refpos, m4VehicleMatrix);
}

// 0x3d68c8 CVehicle::NumRTModelsHeld
uint CVehicle::NumRTModelsHeld() {
  if (this->m_pBulletHoleMgr == nullptr) {
    return 0;
  }
  return this->m_pBulletHoleMgr->m_nModels;
}

// 0x3d68e8 CVehicle::BulletHolder
void *CVehicle::BulletHolder() {
  if (this->m_RenderingPri == eVehicleControlHighestPlayer) {
    return 0;
  }
  return this->m_pBulletHoleMgr;
}

// 0x3d6908 CVehicle::BulletsHeld
uint CVehicle::BulletsHeld() {
	if (this->m_pBulletHoleMgr == nullptr) {
		return 0;
	}
	uint total = 0;
	for (int panel = 0; panel < 20; panel++) {
		for (int material = 0; material < 2; material++) {
			for (int bucket = 0; bucket < 8; bucket++) {
				total = total + this->m_pBulletHoleMgr->m_PanelData[panel].m_nActive[material][bucket];
			}
		}
	}
	return total;
}

// 0x3d6990 CVehicle::ReleaseBulletHolder
void CVehicle::ReleaseBulletHolder() {
	// locals in the PS2 build (incl. inlined callees):
	// struct sBulletHolder *ptemp;
  sBulletHolder *pbh;
  IVehicleManager *this_00;
  
  if (this->m_pBulletHoleMgr != nullptr) {
    ((sBulletHolder *)(this->m_pBulletHoleMgr))->FreeModels();
    pbh = this->m_pBulletHoleMgr;
    this_00 = (this->m_piManager).m_pPointer;
    this->m_pBulletHoleMgr = nullptr;
    (((CIVehicleManager *)this_00))->CIVehicleManager::ReleaseBulletHolder(pbh);
  }
  return;
}

// 0x3d69d8 CVehicle::GetHandling
struct CAutoPtr_IHandling_int_ CVehicle::GetHandling() {
  return CAutoPtr_IHandling_int_{(decltype(CAutoPtr_IHandling_int_::m_pPointer))((IHandling *)(this->m_piHandling).m_pPointer)};
}

// 0x3d69e0 CVehicle::GetSoundData
void CVehicle::GetSoundData(struct VEHICLE_SOUND_DATA2 &soundData) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bSunk;
	// uint i;
	// eWheelIndex i;
	auto *soundData__p = &soundData;
  IHandlingInternal *pIVar1;
  bool bSunk;
  long lVar4;
  bool *pbVar5;
  uint i;
  uint uVar6;
  swheeldamage *psVar7;
  
  if (this->m_bSoundHasSteppedFlag != false) {
    soundData__p->bWindowShatter = this->m_bGlassShatterEvent;
    soundData__p->bWindowFrost = this->m_bGlassFrostEvent;
    this->m_bGlassFrostEvent = false;
    this->m_bGlassShatterEvent = false;
    pIVar1 = (this->m_piHandling).m_pPointer;
    lVar4 = (pIVar1)->IsSunk();
    if ((((this->m_bDead == false) || (bSunk = this->GetInvincible(), bSunk)) || (bSunk = this->GetIndestructible(), bSunk)) && (lVar4 == 0)) {
      soundData__p->bCarDead = false;
    }
    else {
      soundData__p->bCarDead = true;
    }
    bSunk = ((CVehicleSpecification *)((CVehicleSpecification *)(this->m_piSpecification).m_pPointer))->CVehicleSpecification::VehicleHasSirenSounds();
    if (bSunk) {
      soundData__p->bSirenOn = (this->m_SirenState).state != false && lVar4 == 0;
    }
    else {
      soundData__p->bSirenOn = false;
    }
    if (this->m_bExploded == false) {
      soundData__p->bRequiresNoSound = false;
      psVar7 = soundData__p->wheeldamage;
      pbVar5 = &soundData__p->wheeldamage[0].wheeloff;
      i = 0;
      do {
        bSunk = ((CVehicle__sDamageWheelHolder *)(&this->m_damagewheels))->CVehicle__sDamageWheelHolder::TyreShot(i);
        psVar7->blowntyre = bSunk;
        uVar6 = i + 1;
        bSunk = ((CVehicle__sDamageWheelHolder *)(&this->m_damagewheels))->CVehicle__sDamageWheelHolder::WheelDetached(i);
        psVar7 = psVar7 + 1;
        *pbVar5 = bSunk;
        pbVar5 = pbVar5 + 2;
        i = uVar6;
      } while (uVar6 < 8);
      soundData__p->fHornVolume = this->m_HornVolume;
      pIVar1 = (this->m_piHandling).m_pPointer;
      (pIVar1)->GetSoundData(*(soundData__p));
      soundData__p->fSlidingDoorFraction = 0.0f;
      soundData__p->fCargoBayDoorFraction = 0.0f;
      soundData__p->fHornPitch = this->m_HornRand;
      soundData__p->fEngineFire = (this->m_EngineDamage).engineFireSound;
      if (this->m_bNoBrakeSound != false) {
        soundData__p->fSkidding[0] = soundData__p->fSlidingDoorFraction;
        soundData__p->fSkidding[1] = soundData__p->fSlidingDoorFraction;
      }
      this->IsParked();
      soundData__p->panelclose = this->m_LastPanelClosed;
      this->m_LastPanelClosed = PST_INVALID;
      soundData__p->bNitro = this->m_bNitro;
      this->m_bSoundHasSteppedFlag = false;
    }
    else {
      memset(soundData__p,0,sizeof(VEHICLE_SOUND_DATA2));
      soundData__p->bRequiresNoSound = true;
      AP_F4((soundData__p->v4Position).m_Vector)[1] = -500.0f;
    }
  }
  return;
}

// 0x3d6bc8 CVehicle::SetDriver
void CVehicle::SetDriver(struct CAutoPtr_ICharacter_int_ driver, bool bCanBeDetached) {
  this->m_bCanDetachDriver = bCanBeDetached;
  (this->m_piDriver).m_pPointer = driver.m_pPointer;
  if (driver.m_pPointer != nullptr) {
    this->m_bForcePark = false;
    this->UpdateLamps();
  }
  return;
}

// 0x3d6bf8 CVehicle::GetDriver
struct CAutoPtr_ICharacter_int_ CVehicle::GetDriver() {
  return CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))((this->m_piDriver).m_pPointer)};
}

// 0x3d6c00 CVehicle::AddPassenger
bool CVehicle::AddPassenger(struct CAutoPtr_ICharacter_int_ piChar, bool bCanBeDetached) {
	CVehicle__sPassengers__sPassenger passenger(piChar, bCanBeDetached);
	return this->m_Passengers.CVehicle__sPassengers::Add(passenger);
}

// 0x3d6c38 CVehicle::RemovePassenger
bool CVehicle::RemovePassenger(struct CAutoPtr_ICharacter_int_ piChar) {
  bool remove;
  
  remove = ((CVehicle__sPassengers *)(&this->m_Passengers))->Remove(piChar);
  return remove;
}

// 0x3d6c58 CVehicle::GetPassengers
uint CVehicle::GetPassengers(struct CAutoPtr_ICharacter_int_ *pCharacters, uint max_) {
  uint get;
  
  get = ((CVehicle__sPassengers *)(&this->m_Passengers))->Get(pCharacters, max_);
  return get;
}

// 0x3d6c78 CVehicle::GetPassenger
struct CAutoPtr_ICharacter_int_ CVehicle::GetPassenger(EVehicleDoor passengerDoor) {
	// locals in the PS2 build (incl. inlined callees):
	// int idx;
	// int index;
  int iVar1;
  
  if (EVehicleDoor_None < passengerDoor) {
    iVar1 = ((CVehicle__sPassengers *)(&this->m_Passengers))->CVehicle__sPassengers::Find(passengerDoor);
    if (iVar1 != -1) {
      return CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))((this->m_Passengers).passengers.m_Stack[iVar1].piChar.m_pPointer)};
    }
  }
  return CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))((ICharacter *)0x0)};
}

// 0x3d6cd0 CVehicle::ForcePark
void CVehicle::ForcePark(bool b) {
  if (b) {
    if (this->m_bForcePark != false) {
      this->m_bForcePark = true;
      return;
    }
    this->UpdateLamps();
  }
  this->m_bForcePark = b;
  return;
}

// 0x3d6d18 CVehicle::IsParked
bool CVehicle::IsParked() {
  bool vehicleNeverParks;
  uint8_t uVar2;
  
  vehicleNeverParks = (((CVehicleSpecification *)(this->m_piSpecification).m_pPointer))->CVehicleSpecification::VehicleNeverParks();
  uVar2 = 0;
  if (!vehicleNeverParks) {
    uVar2 = this->m_bForcePark;
  }
  return (bool)uVar2;
}

// 0x3d6d50 CVehicle::GetSpecification
struct CAutoPtr_const_IVehicleSpecification_int_ CVehicle::GetSpecification() {
  return CAutoPtr_const_IVehicleSpecification_int_{(decltype(CAutoPtr_const_IVehicleSpecification_int_::m_pPointer))((IVehicleSpecification *)(this->m_piSpecification).m_pPointer)};
}

// 0x3d6d58 CVehicle::GetPhysicsPriority
eVehiclePriority CVehicle::GetPhysicsPriority() {
  return this->m_PhysicsPri;
}

// 0x3d6d60 CVehicle::GetRenderingPriority
eVehiclePriority CVehicle::GetRenderingPriority() {
  return this->m_RenderingPri;
}

// 0x3d6d68 CVehicle::SFXRenderingPriority
eVehiclePriority CVehicle::SFXRenderingPriority() {
  return this->m_RenderingPri;
}

// 0x3d6d70 CVehicle::SetPhysicsPriority
void CVehicle::SetPhysicsPriority(eVehicleControl pri) {
  bool vehicleShouldAlwaysHaveFullCollision;
  
  if (pri != this->m_PhysicsPri) {
    this->m_PhysicsPri = pri;
    vehicleShouldAlwaysHaveFullCollision = (((CVehicleSpecification *)(this->m_piSpecification).m_pPointer))->CVehicleSpecification::VehicleShouldAlwaysHaveFullCollision();
    if (vehicleShouldAlwaysHaveFullCollision) {
      (this)->SetCollisionGroup(_21nVehiclePhysicsGroups_VehicleCollisionGroups[1]);
      (this)->SetCollisionLineCheckFlags(_21nVehiclePhysicsGroups_VehicleLineCheckFlags[1]);
    }
    else {
      (this)->SetCollisionGroup(_21nVehiclePhysicsGroups_VehicleCollisionGroups[pri]);
      (this)->SetCollisionLineCheckFlags(_21nVehiclePhysicsGroups_VehicleLineCheckFlags[pri]);
    }
  }
  return;
}

// 0x3d6e58 CVehicle::SetRenderingPriority
void CVehicle::SetRenderingPriority(eVehiclePriority pri) {
  this->m_RenderingPri = pri;
  return;
}

// 0x3d6e60 CVehicle::SetCollisionGroup
void CVehicle::SetCollisionGroup(uint32 group) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
  IHandlingInternal *pIVar1;
  PHobject *pPVar3;
  cDamageSection *pcVar4;
  int iVar5;
  CVehicle__cDamageSectionHolder *this_00;
  uint i;
  uint uVar6;
  
  pIVar1 = (this->m_piHandling).m_pPointer;
  pPVar3 = (pIVar1)->GetPhysicsObject();
  phObjectCollisionGroupSet((PHbaseObj *)pPVar3,group);
  if ((this->m_pDSecs != (CVehicle__cDamageSectionHolder *)0x0) && (i = 0, 0 < this->m_NumDS)) {
    uVar6 = 5;
    if (group != 4) {
      uVar6 = group;
    }
    this_00 = this->m_pDSecs;
    while( true ) {
            pcVar4 = &(((CVehicle__cDamageSectionHolder *)(this_00))->CVehicle__cDamageSectionHolder::GetDSec(i));
      if (pcVar4->pPhys == (PHobject *)0x0) {
        iVar5 = this->m_NumDS;
      }
      else {
                pcVar4 = &(((CVehicle__cDamageSectionHolder *)(this->m_pDSecs))->CVehicle__cDamageSectionHolder::GetDSec(i));
        phObjectCollisionGroupSet((PHbaseObj *)pcVar4->pPhys,uVar6);
        iVar5 = this->m_NumDS;
      }
      i = i + 1;
      if (iVar5 <= (int)i) break;
      this_00 = this->m_pDSecs;
    }
  }
  return;
}

// 0x3d6f30 CVehicle::SetCollisionLineCheckFlags
void CVehicle::SetCollisionLineCheckFlags(uint32 flags) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
  IHandlingInternal *pIVar1;
  PHobject *pPVar3;
  cDamageSection *pcVar4;
  int iVar5;
  CVehicle__cDamageSectionHolder *this_00;
  uint i;
  
  pIVar1 = (this->m_piHandling).m_pPointer;
  pPVar3 = (pIVar1)->GetPhysicsObject();
  phObjectSetLineCheck((PHbaseObj *)pPVar3,flags & 0xffffffbf);
  if ((this->m_pDSecs != (CVehicle__cDamageSectionHolder *)0x0) && (i = 0, 0 < this->m_NumDS)) {
    this_00 = this->m_pDSecs;
    while( true ) {
            pcVar4 = &(((CVehicle__cDamageSectionHolder *)(this_00))->CVehicle__cDamageSectionHolder::GetDSec(i));
      if (pcVar4->pPhys == (PHobject *)0x0) {
        iVar5 = this->m_NumDS;
      }
      else {
                pcVar4 = &(((CVehicle__cDamageSectionHolder *)(this->m_pDSecs))->CVehicle__cDamageSectionHolder::GetDSec(i));
        phObjectSetLineCheck((PHbaseObj *)pcVar4->pPhys,flags & 0xffffffbd);
        iVar5 = this->m_NumDS;
      }
      i = i + 1;
      if (iVar5 <= (int)i) break;
      this_00 = this->m_pDSecs;
    }
  }
  return;
}

// 0x3d7000 CVehicle::GetCollisionGroup
uint32 CVehicle::GetCollisionGroup() {
  IHandlingInternal *pIVar1;
  PHobject *physicsObject;
  uint32 phObjectCollisionGroupGet2;
  
  pIVar1 = (this->m_piHandling).m_pPointer;
  physicsObject = (pIVar1)->GetPhysicsObject();
  phObjectCollisionGroupGet2 = phObjectCollisionGroupGet((PHbaseObj *)physicsObject);
  return phObjectCollisionGroupGet2;
}

// 0x3d7038 CVehicle::GetCollisionLineCheckFlags
uint32 CVehicle::GetCollisionLineCheckFlags() {
  IHandlingInternal *pIVar1;
  PHobject *physicsObject;
  uint32 phObjectGetLineCheck2;
  
  pIVar1 = (this->m_piHandling).m_pPointer;
  physicsObject = (pIVar1)->GetPhysicsObject();
  phObjectGetLineCheck2 = phObjectGetLineCheck((PHbaseObj *)physicsObject);
  return phObjectGetLineCheck2;
}

// 0x3d7070 CVehicle::UseAIOverrideHandling
void CVehicle::UseAIOverrideHandling(eCheatSettings settings) {
	// locals in the PS2 build (incl. inlined callees):
	// ePhysicsState state;
  IHandlingInternal *pIVar1;
  ePhysicsState state;
  
  pIVar1 = (this->m_piHandling).m_pPointer;
  state = (pIVar1)->GetPhysicsState();
  if ((state == eNormal) || (state == eSleep)) {
    pIVar1 = (this->m_piHandling).m_pPointer;
    (pIVar1)->UseAIOverrideHandling(settings);
  }
  return;
}

// 0x3d70e8 CVehicle::UseRecordedVehiclePhysics
void CVehicle::UseRecordedVehiclePhysics(bool onoff) {
  IHandlingInternal *pIVar1;
  
  pIVar1 = (this->m_piHandling).m_pPointer;
  (pIVar1)->UseRecordedVehiclePhysics(onoff);
  this->m_bRecordedVehicle = onoff;
  return;
}

// 0x3d7130 CVehicle::InvincibleTyres
void CVehicle::InvincibleTyres(bool onoff) {
  this->m_bInvincibleTyres = onoff;
  return;
}

// 0x3d7138 CVehicle::QueryVehicleDeathState
eVehicleDeathState CVehicle::QueryVehicleDeathState() {
  IHandlingInternal *pIVar1;
  eVehicleDeathState eVar3;
  long isSunk;
  MAreal queryVehicleDamageInternal;
  
  eVar3 = eVDSBlownUp;
  if (this->m_bExploded == false) {
    pIVar1 = (this->m_piHandling).m_pPointer;
    isSunk = (pIVar1)->IsSunk();
    if (isSunk == 0) {
      queryVehicleDamageInternal = (this)->QueryVehicleDamageInternal();
      eVar3 = eVDSAlive;
      if (1.0f <= queryVehicleDamageInternal) {
        eVar3 = eVDSBrokenDown;
      }
    }
    else {
      eVar3 = eVDSSunk;
    }
  }
  return eVar3;
}

// 0x3d71c0 CVehicle::ForceBreakdown
void CVehicle::ForceBreakdown() {
  this->m_IDBar = 1.0f;
  return;
}

// 0x3d71d0 CVehicle::GetReplaySnapshotSizeAndAlignment
struct SSizeAndAlignment CVehicle::GetReplaySnapshotSizeAndAlignment() {
	return this->m_piHandling.m_pPointer->GetReplaySnapshotSizeAndAlignment();
}

// 0x3d7210 CVehicle::SaveReplaySnapshot
void CVehicle::SaveReplaySnapshot(void *pBuffer, unsigned int nSize) {
  IHandlingInternal *pIVar1;
  
  pIVar1 = (this->m_piHandling).m_pPointer;
  (pIVar1)->SaveReplaySnapshot(pBuffer, nSize);
  return;
}

// 0x3d7240 CVehicle::RestoreReplaySnapshot
void CVehicle::RestoreReplaySnapshot(void *pData, void *pData2, float frac) {
  IHandlingInternal *pIVar1;
  
  pIVar1 = (this->m_piHandling).m_pPointer;
  (pIVar1)->RestoreReplaySnapshot(pData, pData2, frac);
  return;
}

// 0x3d7270 CVehicle::TruckSendVehicleManipulationPacket
void CVehicle::TruckSendVehicleManipulationPacket(struct SVehicleManipulationPacket &unused0) {
	auto *param_2 = &unused0;
  return;
}

// 0x3d7278 CVehicle::TrailerVetManipulationPacket
void CVehicle::TrailerVetManipulationPacket(struct SVehicleManipulationPacket &unused0) {
	auto *param_2 = &unused0;
  return;
}

// 0x3d7280 CVehicle::TruckContact
void CVehicle::TruckContact() {
  if (0.0f < this->m_DisconnectTimer) {
    this->m_DisconnectTimer = 2.5f;
  }
  return;
}

// 0x3d72b0 CVehicle::CanHook
bool CVehicle::CanHook() {
	// locals in the PS2 build (incl. inlined callees):
	// struct IVehicleSpecificationInternal *p;
	// struct IVehicleSpecification *from;
  bool hooked;
  bool bVar2;
  
  hooked = (this)->Hooked();
  bVar2 = false;
  if ((!hooked) && (bVar2 = false, (((this->m_piSpecification).m_pPointer)->m_HookPoint).ispresent != false)) {
    bVar2 = this->m_DisconnectTimer == 0.0f;
  }
  return bVar2;
}

// 0x3d7328 CVehicle::Hooked
bool CVehicle::Hooked() {
  return (this->m_piPartner).m_pPointer != nullptr;
}

// 0x3d7338 CVehicle::TrailerHookup
void CVehicle::TrailerHookup(struct CAutoPtr_IVehicle_int_ pTo) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SVehicleManipulationPacket pkt;
	// struct CVehicle *pToCopy;
	// struct CVehicle *from;
	// struct CVehicle *p;
	// struct IVehicle *from;
  SVehicleManipulationPacket pkt;
  
  (this->m_piPartner).m_pPointer = pTo.m_pPointer;
  ((CVehicleSoundManager *)(_7hamster_g_aSingletons[0x5f]))->CVehicleSoundManager::HookUp(CAutoPtr_const_IVehicle_int_{(decltype(CAutoPtr_const_IVehicle_int_::m_pPointer))(this)});
  pkt.fThrust = 0.0f;
  pkt.fSteerValue = 0.0f;
  pkt.fBurnout = 0.0f;
  pkt.fHornVolume = 0.0f;
  pkt.fLeanFB = 0.0f;
  pkt.bNitro = false;
  pkt.bAction1 = false;
  pkt.bBrakeIsPressed = false;
  pkt.bHandbrake = false;
  (this)->SendManipulationPacketInternal(pkt);
  return;
}

// 0x3d73a8 CVehicle::TrailerUnHook
void CVehicle::TrailerUnHook() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SVehicleManipulationPacket pkt;
	// struct CVehicle *pToCopy;
	// struct CVehicle *from;
	// struct CVehicle *p;
	// struct IVehicle *from;
  SVehicleManipulationPacket pkt;
  
  this->m_DisconnectTimer = 2.5f;
  (this->m_piPartner).m_pPointer = (IVehicle *)0x0;
  ((CVehicleSoundManager *)(_7hamster_g_aSingletons[0x5f]))->CVehicleSoundManager::UnHook(CAutoPtr_const_IVehicle_int_{(decltype(CAutoPtr_const_IVehicle_int_::m_pPointer))(this)});
  pkt.fThrust = 0.0f;
  pkt.fSteerValue = 0.0f;
  pkt.fBurnout = 0.0f;
  pkt.fHornVolume = 0.0f;
  pkt.fLeanFB = 0.0f;
  pkt.bNitro = false;
  pkt.bAction1 = false;
  pkt.bBrakeIsPressed = false;
  pkt.bHandbrake = true;
  (this)->SendManipulationPacketInternal(pkt);
  return;
}

// 0x3d7428 CVehicle::GetHookPos
struct MAv4 CVehicle::GetHookPos() {
	// locals in the PS2 build (incl. inlined callees):
	// struct IVehicleSpecificationInternal *p;
	// struct IVehicleSpecification *from;
  return AP_VEC<MAv4>(*&(((this->m_piSpecification).m_pPointer)->m_HookPoint).pos.m_Vector);
}

// 0x3d7438 CVehicle::RegisterCallback
void CVehicle::RegisterCallback(struct CAutoPtr_IHookupCallbackHandler_int_ unused0) {
  return;
}

// 0x3d7440 CVehicle::UnregisterCallback
void CVehicle::UnregisterCallback() {
  return;
}

// 0x3d7448 CVehicle::GetDefaultMutableCollisionShape
struct cMutableCollisionShape *CVehicle::GetDefaultMutableCollisionShape() {
  return this->m_pLocalMCol;
}

// 0x3d7450 CVehicle::SwapCollisionShape
void CVehicle::SwapCollisionShape(struct cMutableCollisionShape *pShape) {
  IHandlingInternal *pIVar1;
  PHobject *pPVar2;
  PHcollisionModel *pPVar3;
  
  this->m_pMCol = pShape;
  if ((this->m_bExploded == false) || (this->m_bChassisBroken == false)) {
    pIVar1 = (this->m_piHandling).m_pPointer;
    if (pShape == nullptr) {
      pPVar2 = (pIVar1)->GetPhysicsObject();
      pPVar3 = (((CVehicleSpecification *)(this->m_piSpecification).m_pPointer))->CVehicleSpecification::GetCollisionModel();
      phObjectModelSet(pPVar2,pPVar3);
    }
    else {
      pPVar2 = (pIVar1)->GetPhysicsObject();
      pPVar3 = pShape->GetPhysicsModel();
      phObjectModelSet(pPVar2,pPVar3);
    }
  }
  return;
}

// 0x3d7500 CVehicle::ResetCollisionShape
void CVehicle::ResetCollisionShape() {
  char cVar1;
  IHandlingInternal *pIVar2;
  PHobject *physicsObject;
  PHcollisionModel *collisionModel;
  
  if (this->m_pMCol == nullptr) {
    cVar1 = this->m_bExploded;
  }
  else {
    ((cMutableCollisionShape *)(this->m_pMCol))->ResetExtraPrims();
    this->m_pMCol = this->m_pLocalMCol;
    if (this->m_pLocalMCol != nullptr) {
      return;
    }
    cVar1 = this->m_bExploded;
  }
  if (cVar1 == '\0') {
    pIVar2 = (this->m_piHandling).m_pPointer;
  }
  else {
    if (this->m_bChassisBroken != false) {
      return;
    }
    pIVar2 = (this->m_piHandling).m_pPointer;
  }
  physicsObject = (pIVar2)->GetPhysicsObject();
  collisionModel = (((CVehicleSpecification *)(this->m_piSpecification).m_pPointer))->CVehicleSpecification::GetCollisionModel();
  phObjectModelSet(physicsObject,collisionModel);
  return;
}

// 0x3d7588 CVehicle::GetCollisionShape
struct cMutableCollisionShape *CVehicle::GetCollisionShape() {
  return this->m_pMCol;
}

// 0x3d7590 CVehicle::GetMulti
PHmulti *CVehicle::GetMulti() {
  return this->m_pMulti;
}

// 0x3d7598 CVehicle::SetOverrideIVehicle
void CVehicle::SetOverrideIVehicle(struct CAutoPtr_IVehicle_int_ piProxy) {
  (this->m_piOverride).m_pPointer = piProxy.m_pPointer;
  return;
}

// 0x3d75a0 CVehicle::GetBoundingBoxHack
bool CVehicle::GetBoundingBoxHack(struct MAv4 &hack) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  AP_SET4(hack.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  return false;
}

// 0x3d75d8 CVehicle::cDamageSectionHolder::GetDSec
struct cDamageSection &CVehicle__cDamageSectionHolder::GetDSec(uint i) {
  return *(this->m_DSecs + i);
}

// 0x3d75e8 CVehicle::sAnimatingPanelManager::Reset
void CVehicle__sAnimatingPanelManager::Reset() {
  this->ndoors = 0;
  return;
}

// 0x3d75f0 CVehicle::sDamageWheelHolder::TyreShot
bool CVehicle__sDamageWheelHolder::TyreShot(uint i) {
  return this->damagewheel[(int)i].bShot;
}

// 0x3d7608 CVehicle::sDamageWheelHolder::WheelDetached
bool CVehicle__sDamageWheelHolder::WheelDetached(uint i) {
  return this->damagewheel[(int)i].bOff;
}

// 0x3d7620 CVehicle::sDamageWheelHolder::Touched
bool CVehicle__sDamageWheelHolder::Touched() {
  return this->bTouched;
}

// 0x3d7628 CVehicle::sEngineDamage::Shutdown
void CVehicle__sEngineDamage::Shutdown() {
  if (this->pEngineSmoke != (CVSfxEngineSmoke *)0x0) {
    this->pEngineSmoke->m_pSmoke->m_bEmitterIsEmitting = false;
    this->pEngineSmoke->m_pFire->m_bEmitterIsEmitting = false;
    ((CISFXServer *)(_7hamster_g_aSingletons[0x6c]))->CISFXServer::ReleaseEngineSmokeFX(this->pEngineSmoke);
  }
  return;
}

// 0x3d7668 CVehicle::CVehicle
CVehicle::CVehicle() {
  bool bVar1;
  sLampState *this_00;
  CVehicle__sDamageWheelHolder__sDamageWheel *this_01;
  int iVar2;
  
  iVar2 = 0x13;
  this_00 = this->m_Lamps;

  do {
    iVar2 = iVar2 + -1;
    this_00->Reset();
    this_00 = this_00 + 1;
  } while (iVar2 != -1);
  iVar2 = 6;
  do {
    bVar1 = iVar2 != -1;
    iVar2 = iVar2 + -1;
  } while (bVar1);
  (this->m_LampTrail).m_trail.m_first = 0;
  (this->m_LampTrail).m_trail.m_size = 0;
  (this->m_LampTrail).m_dtrail.m_first = 0;
  iVar2 = 7;
  (this->m_LampTrail).m_dtrail.m_size = 0;
  ((cCameraSpaceInstanceTrail *)(&this->m_LampTrail))->Reset();
  this_01 = (this->m_damagewheels).damagewheel;
  do {
    iVar2 = iVar2 + -1;
    this_01->Reset();
    this_01 = this_01 + 1;
  } while (iVar2 != -1);
  ((CVehicle__sDamageWheelHolder *)(&this->m_damagewheels))->Reset();
  ((CVehicle__sEngineDamage *)(&this->m_EngineDamage))->Reset();
  (this->m_CBHandle).pChain = nullptr;
  (this->m_ForcedInputs).fThrust = 0.0f;
  (this->m_ForcedInputs).fSteerValue = 0.0f;
  (this->m_ForcedInputs).fBurnout = 0.0f;
  (this->m_ForcedInputs).fHornVolume = 0.0f;
  (this->m_ForcedInputs).fLeanFB = 0.0f;
  (this->m_ForcedInputs).bHandbrake = false;
  (this->m_ForcedInputs).bNitro = false;
  (this->m_ForcedInputs).bAction1 = false;
  (this->m_ForcedInputs).bBrakeIsPressed = false;

  this->m_bInitialised = false;
}

// 0x3d7850 CVehicle::sPassengers::BlowOut
void CVehicle__sPassengers::BlowOut(struct CVehicle *pOwner) {
	int count = (int)(this->passengers.m_pNext - this->passengers.m_Stack);
	for (int i = count - 1; i >= 0; i--) {
		CVehicle__sPassengers__sPassenger &passenger = this->passengers.m_Stack[i];
		if (passenger.piChar.m_pPointer != nullptr && passenger.bCanBeDetached != false) {
			passenger.piChar.m_pPointer->TakeImpactDamageWhileInVehicle(1000.0f, CAutoPtr_IVehicle_int_{(IVehicle *)pOwner});
		}
	}
}

// 0x3d78e8 CVehicle::GetInvincible
bool CVehicle::GetInvincible() {
  bool bVar1;
  
  bVar1 = false;
  if (this->m_PhysicsPri == eVehicleControlHighestPlayer) {
    bVar1 = ((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->IsCheatActive(eCheat_Invincibility);
  }
  return bVar1;
}

// 0x3d7928 CVehicle::GetIndestructible
bool CVehicle::GetIndestructible() {
  bool bVar1;
  
  bVar1 = false;
  if (this->m_PhysicsPri == eVehicleControlHighestPlayer) {
    bVar1 = ((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->IsCheatActive(eCheat_IndestructableCars);
  }
  return bVar1;
}

// 0x3d79e0 sLampState::Reset
void sLampState::Reset() {
  this->bCanBlur = false;
  this->alpha = 1.0f;
  this->bItsOn = false;
  this->bBroke = false;
  this->bExternal = false;
  this->iFramesOn = 0;
  return;
}

// 0x3d7a08 CVehicle::cMovingPartHolder::GetMPart
struct sMovingPart &CVehicle__cMovingPartHolder::GetMPart(uint i) {
  return *(this->m_MParts + i);
}

// 0x3d7a18 CVehicle::sDamageWheelHolder::sDamageWheel::Reset
void CVehicle__sDamageWheelHolder__sDamageWheel::Reset() {
  this->nocollide = 0.0f;
  this->bOff = false;
  this->bShot = false;
  this->cdamage = 0.0f;
  return;
}

// 0x3d7a30 CVehicle::sDamageWheelHolder::Reset
void CVehicle__sDamageWheelHolder::Reset() {
	for (int wheel = 0; wheel < 8; wheel++) {
		this->damagewheel[wheel].bOff = false;
		this->damagewheel[wheel].bShot = false;
		this->damagewheel[wheel].cdamage = 0.0f;
		this->damagewheel[wheel].nocollide = 0.0f;
	}
	this->bTouched = false;
}

// 0x3d7a68 CVehicle::sEngineDamage::Reset
void CVehicle__sEngineDamage::Reset() {
  this->nocollidetime = 0.0f;
  this->engineFireSound = 0.0f;
  this->pEngineSmoke = nullptr;
  this->fuse = 0.0f;
  return;
}

// 0x3d7a80 CVehicle::sSirenState::sSirenState
CVehicle__sSirenState::CVehicle__sSirenState() {
  this->Reset();
}

// 0x3d7aa8 CVehicle::sPassengers::sPassenger::sPassenger
CVehicle__sPassengers__sPassenger::CVehicle__sPassengers__sPassenger(struct CAutoPtr_ICharacter_int_ charin, bool bCBDin) {
  (this->piChar).m_pPointer = charin.m_pPointer;
  this->bCanBeDetached = bCBDin;
}

// 0x3d7ab8 CVehicle::sPassengers::sPassengers
CVehicle__sPassengers::CVehicle__sPassengers() {
	// cFixedStack ctor (inlined): default-construct the 6 slots, empty stack
	for (int i = 0; i < 6; i++) {
		this->passengers.m_Stack[i].piChar.m_pPointer = nullptr;
		this->passengers.m_Stack[i].bCanBeDetached = false;
	}
	this->passengers.m_pNext = this->passengers.m_Stack;
	this->Reset();
}

// 0x3d7b10 CVehicle::sPassengers::Find
int CVehicle__sPassengers::Find(EVehicleDoor eCharDoor) {
	if (EVehicleDoor_Undef < eCharDoor) {
		int count = (int)(this->passengers.m_pNext - this->passengers.m_Stack);
		for (int i = 0; i < count; i++) {
			ICharacter *character = this->passengers.m_Stack[i].piChar.m_pPointer;
			if (character != nullptr && character->GetVehicleDoor() == eCharDoor) {
				return i;
			}
		}
	}
	return -1;
}

// 0x3d7bc0 CVehicle::sPassengers::Add
bool CVehicle__sPassengers::Add(struct CVehicle__sPassengers__sPassenger &addme) {
	if (addme.piChar.m_pPointer == nullptr) {
		return false;
	}
	CVehicle__sPassengers__sPassenger *next = this->passengers.m_pNext;
	uint count = (uint)(next - this->passengers.m_Stack);
	if (count < 6) {
		int found = -1;
		for (int i = 0; i < (int)count; i++) {
			if (this->passengers.m_Stack[i].piChar.m_pPointer == addme.piChar.m_pPointer) {
				found = i;
				break;
			}
		}
		if (found == -1) {
			*next = addme;
			this->passengers.m_pNext = next + 1;
			return true;
		}
	}
	return false;
}

// 0x3d7c50 CVehicle::sPassengers::Remove
bool CVehicle__sPassengers::Remove(struct CAutoPtr_ICharacter_int_ piChar) {
	if (piChar.m_pPointer == nullptr) {
		return false;
	}
	int count = (int)(this->passengers.m_pNext - this->passengers.m_Stack);
	int found = -1;
	for (int i = 0; i < count; i++) {
		if (this->passengers.m_Stack[i].piChar.m_pPointer == piChar.m_pPointer) {
			found = i;
			break;
		}
	}
	if (found == -1) {
		return false;
	}
	CVehicle__sPassengers__sPassenger *last = this->passengers.m_pNext;
	if (found < (int)(last - this->passengers.m_Stack) - 1) {
		this->passengers.m_Stack[found] = last[-1];
	}
	this->passengers.m_pNext[-1].piChar.m_pPointer = nullptr;
	this->passengers.m_pNext[-1].bCanBeDetached = false;
	this->passengers.m_pNext = this->passengers.m_pNext - 1;
	return true;
}

// 0x3d7d18 CVehicle::sPassengers::Get
uint CVehicle__sPassengers::Get(struct CAutoPtr_ICharacter_int_ *pCharacters, uint max_) {
	int count = (int)(this->passengers.m_pNext - this->passengers.m_Stack);
	if (count != 0 && 0 < (int)max_) {
		int i = 0;
		do {
			pCharacters[i].m_pPointer = this->passengers.m_Stack[i].piChar.m_pPointer;
			i++;
		} while (i < count && i < (int)max_);
	}
	return (uint)count;
}

// 0x3d7d78 CVehicle::sPassengers::SetLodHint
void CVehicle__sPassengers::SetLodHint(ELodHint lh) {
	int count = (int)(this->passengers.m_pNext - this->passengers.m_Stack);
	for (int i = 0; i < count; i++) {
		ICharacter *character = this->passengers.m_Stack[i].piChar.m_pPointer;
		if (character != nullptr) {
			character->SetLodHint(lh);
		}
	}
}

// 0x3d7e10 CVehicle::sSirenState::Reset
void CVehicle__sSirenState::Reset() {
  this->debounce = 0.0f;
  this->state = false;
  return;
}

// 0x3d7e20 CVehicle::sPassengers::Reset
void CVehicle__sPassengers::Reset() {
	this->passengers.m_pNext = this->passengers.m_Stack;
	for (int i = 0; i < 6; i++) {
		this->passengers.m_Stack[i].piChar.m_pPointer = nullptr;
		this->passengers.m_Stack[i].bCanBeDetached = false;
	}
}

