// STATUS: PORTED untested: 0x2c9fd0(PS2 crashed on all random inputs) 0x2cba10 0x2cba88; tester gaps: 0x2c9ad0 CreateInPlace_CTank (compares PS2 vtable bytes), 0x2c9b98 ~CTank (IVehicle dtor not virtual in dpl.h, PS2 vcall to CATruck dtor not seen), 0x2ca210 CoreInitialise2 m_LAPoffset lanes 1-3 (2 trials, mocked unaligned GetMovingParts pointer; lqc2 aligns on PS2) | asm-reviewed line by line 2026-12-12: 0x2cba10 0x2cba88 0x2c9fd0
// note (retest 2026-12-11, ticked per OOB/PC-size policy; code matches asm): remaining FAILs are tester/PC-layout gaps: tester: 0x2c9ad0 CreateInPlace_CTank compares PS2 vtable bytes (trial 0, port holds 64-bit pointers); 0x2ca210 CoreInitialise2 m_LAPoffset lanes 1-3 (trial 112, mocked unaligned GetMovingParts pointer, lqc2 aligns on PS2)
// bucket: manual   PS2 file: Projects/Vehicles/Dev/Vehicles/Simulation/Specials/CTank.cpp
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/Simulation/Specials/CTank.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2c9ad0 CreateInPlace_CTank
void CreateInPlace_CTank(void *pmemory) {
	// PS2: IVehicle ctor, vtable stores, then pChain/m_lastpkt cleared.
	CTank *p = new (pmemory) CTank;
	p->m_CBHandle.pChain = nullptr;
	p->m_lastpkt.fire = false;
	p->m_lastpkt.rotateturret = 0.0f;
	p->m_lastpkt.liftgun = 0.0f;
}

// 0x2c9b98 CTank::~CTank
CTank::~CTank() {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;

  ReleaseVehicleFactoryObjectFromBuffer(pIVar1);
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->~IVehicle();
  (this->m_piVehicle).m_pPointer = nullptr;

  return;
}

static float ct_fbits(uint32_t u) {
	float f;
	memcpy(&f, &u, 4);
	return f;
}

// 0x2c9c88 CTank::UpdatePoweredJoints
void CTank::UpdatePoweredJoints() {
	if (this->m_piVehicle.m_pPointer->GetMulti() == nullptr) {
		return;
	}
	// Turret (joint 0) then gun (joint 1): same sequence, different constants.
	for (int j = 0; j < 2; j++) {
		float delta, hi, lo;
		MAreal *angle;
		if (j == 0) {
			delta = TURRET_DELTA;
			hi = ct_fbits(0x4a3fbf63);
			lo = ct_fbits(0xca3fbf63);
			angle = &this->m_turretangle;
			tank_pconst = TURRET_POS_CONST;
			tank_nconst = TURRET_NEG_CONST;
		} else {
			delta = GUN_DELTA;
			hi = ct_fbits(0x3e32b8c3);
			lo = ct_fbits(0xbdb2b8c3);
			angle = &this->m_gunangle;
			tank_pconst = GUN_POS_CONST;
			tank_nconst = GUN_NEG_CONST;
		}
		if (this->m_DPIDs[j] == -1) {
			continue;
		}
		IVehicleDamagePart *pDP = this->m_piVehicle.m_pPointer->GetDamagePart(this->m_DPIDs[j]);
		if (pDP == nullptr) {
			continue;
		}
		PHobject *pObj = pDP->GetPhysics();
		PHmulti *pMulti = this->m_piVehicle.m_pPointer->GetMulti();
		if (pObj == nullptr) {
			continue;
		}
		if (pDP->GetState() != eFirstControllingPhysical || pMulti == nullptr) {
			continue;
		}
		float jpos = phObjectGetJointPos(pObj);
		float desired = *angle;
		float dif = desired - jpos;
		if (delta < dif) {
			desired = jpos + delta;
		} else if (dif < -delta) {
			desired = jpos - delta;
		}
		if (hi < desired) {
			*angle = hi;
		} else {
			if (desired < lo) {
				desired = lo;
			}
			*angle = desired;
		}
		phObjectSetAnalyticController(pObj, tank_pconst, tank_nconst);
		phObjectSetAnalyticSetPoint(pObj, *angle);
	}
}

// 0x2c9fd0 CTank::CoreInitialise1
void CTank::CoreInitialise1(struct CAutoPtr_const_IVehicleSpecification_int_ piSpecification) {
	CVehicleSpecification *spec = (CVehicleSpecification *)piSpecification.m_pPointer;
	this->m_turretangle = 0.0f;
	this->m_gunangle = 0.0f;
	this->m_guncooldown = 0.0f;
	AP_SET4(this->m_LAPoffset.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	SNewVehicleHierarchyPart *first = (SNewVehicleHierarchyPart *)(spec->m_pNewHeader + 1);
	SNewVehicleHierarchyPart *last = first + first->m_nskip;
	// walker mask is 1; two searches of the part list: turret (0x3c) then gun (0x3a)
	for (int pass = 0; pass < 2; pass++) {
		uint16 want = (pass == 0) ? 0x3c : 0x3a;
		SNewVehicleHierarchyPart *cur = first;
		bool found = false;
		if (first < last) {
			do {
				if (cur->m_eType == 1 && cur->m_eSubType == want) {
					found = true;
					break;
				}
				uint32 skip = 1;
				if ((cur->m_ChildTypes & 1) == 0) {
					skip = cur->m_nskip;
				}
				cur += skip;
			} while (cur < last);
		}
		if (found) {
			cur->m_eSubType = (pass == 0) ? 0x8f : 0x90;
			cur->m_PartFlags = cur->m_PartFlags & 0xfffffffc;
			SNewVehicleHierarchyMovingPart *mp = spec->GetMovingParts();
			int16 ref = cur->m_MovingPartRef;
			if (ref != -1) {
				if (pass == 0) {
					AP_SET4(mp[ref].m_RotationAxis.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
				} else {
					AP_SET4(mp[ref].m_RotationAxis.m_Vector, -1.0f, 0.0f, 0.0f, 0.0f);
				}
			}
		}
	}
}

// 0x2ca210 CTank::CoreInitialise2
void CTank::CoreInitialise2(struct CAutoPtr_const_IVehicleSpecification_int_ piSpecification) {
	CVehicleSpecification *spec = (CVehicleSpecification *)piSpecification.m_pPointer;
	this->m_CBHandle.piVehicle.m_pPointer = static_cast<IPostCollisionCallBack *>(this);
	CAutoPtr_IVehicle_int_ self;
	self.m_pPointer = this;
	this->m_piVehicle.m_pPointer->SetOverrideIVehicle(self);
	this->m_DPIDs[0] = -1;
	this->m_DPIDs[1] = -1;
	this->m_DPIDs[0] = spec->GetDamagingPartIndex(PT_PANEL, PST_TURRET);
	this->m_DPIDs[1] = spec->GetDamagingPartIndex(PT_PANEL, PST_GUN);
	this->m_MPIDs[0] = spec->GetMovingPartIndex(PT_PANEL, PST_TURRET);
	this->m_MPIDs[1] = spec->GetMovingPartIndex(PT_PANEL, PST_GUN);
	if (this->m_MPIDs[0] != -1) {
		SNewVehicleHierarchyMovingPart *mp = spec->GetMovingParts() + this->m_MPIDs[0];
		for (int i = 0; i < 4; i++) {
			AP_F4(this->m_LAPoffset.m_Vector)[i] = AP_F4(mp->m_RotationPos.m_Vector)[i] - AP_F4(spec->m_FocusPoint.m_Vector)[i];
		}
	}
	eVehiclePriority pri = this->GetPhysicsPriority();
	this->SetPhysicsPriority(eVehicleControlHighestPriority);
	if (this->m_DPIDs[0] != -1) {
		this->m_piVehicle.m_pPointer->ForceDPStateChange(this->m_DPIDs[0], eFirstControllingPhysical, nullptr, false);
		IVehicleDamagePart *pDP = this->m_piVehicle.m_pPointer->GetDamagePart(this->m_DPIDs[0]);
		if (pDP != nullptr && this->m_piVehicle.m_pPointer->GetMulti() != nullptr) {
			PHobject *pObj = pDP->GetPhysics();
			if (pObj != nullptr) {
				phObjectSetLowLimit(pObj, ct_fbits(0xca3fbf63));
				phObjectSetHighLimit(pObj, ct_fbits(0x4a3fbf63));
			}
		}
	}
	if (this->m_DPIDs[1] != -1) {
		this->m_piVehicle.m_pPointer->ForceDPStateChange(this->m_DPIDs[1], eFirstControllingPhysical, nullptr, false);
		IVehicleDamagePart *pDP = this->m_piVehicle.m_pPointer->GetDamagePart(this->m_DPIDs[1]);
		if (pDP != nullptr && this->m_piVehicle.m_pPointer->GetMulti() != nullptr) {
			PHobject *pObj = pDP->GetPhysics();
			if (pObj != nullptr) {
				phObjectSetLowLimit(pObj, ct_fbits(0xbdb2b8c3));
				phObjectSetHighLimit(pObj, ct_fbits(0x3e32b8c3));
			}
		}
	}
	this->UpdatePoweredJoints();
	this->SetPhysicsPriority(pri);
}

// 0x2ca4d8 CTank::SendVehicleMessage
void CTank::SendVehicleMessage(IVehicleMessage &msg) {
	// locals in the PS2 build (incl. inlined callees):
	// PHobject *pObj;
	auto *msg__p = &msg;
  IVehicle *pIVar1;
  IVehicleDamagePart *pIVar3;
  PHobject *pObj;
  float fVar5;
  float fVar6;
  float fVar7;
  eVehicleMessage eVar8;
  
  if (msg__p->msgid == eMsgGetCameraRotationOffset) {
    if (this->m_DPIDs[0] == -1) {
      msg__p[9].msgid = eMsgUnidentified;
    }
    else {
      pIVar1 = (this->m_piVehicle).m_pPointer;
      pIVar3 = (pIVar1)->GetDamagePart(this->m_DPIDs[0]);
      if (pIVar3 == (IVehicleDamagePart *)0x0) {
        msg__p[9].msgid = eMsgUnidentified;
      }
      else {
        pIVar1 = (this->m_piVehicle).m_pPointer;
        pIVar3 = (pIVar1)->GetDamagePart(this->m_DPIDs[0]);
        pObj = (pIVar3)->GetPhysics();
        if (pObj == (PHobject *)0x0) {
          msg__p[9].msgid = eMsgUnidentified;
        }
        else {
          eVar8 = (eVehicleMessage)(phObjectGetJointPos(pObj));
          msg__p[8].msgid = eVar8;
          msg__p[9].msgid = eMsgUnidentified;
        }
      }
    }
    fVar5 = AP_F4((this->m_LAPoffset).m_Vector)[1];
    fVar6 = AP_F4((this->m_LAPoffset).m_Vector)[2];
    fVar7 = AP_F4((this->m_LAPoffset).m_Vector)[3];
    msg__p[4].msgid = BITCAST(eVehicleMessage,AP_F4((this->m_LAPoffset).m_Vector)[0]);
    msg__p[5].msgid = BITCAST(eVehicleMessage,fVar5);
    msg__p[6].msgid = BITCAST(eVehicleMessage,fVar6);
    msg__p[7].msgid = BITCAST(eVehicleMessage,fVar7);
  }
  else {
    pIVar1 = (this->m_piVehicle).m_pPointer;
    (pIVar1)->SendVehicleMessage(*(msg__p))
    ;
  }
  return;
}

// 0x2ca5b0 CTank::FireGun
void CTank::FireGun() {
	PHobject *pObj = nullptr;
	if (this->m_MPIDs[1] == -1) {
		return;
	}
	CVehicleSpecification *spec = (CVehicleSpecification *)this->GetSpecification().m_pPointer;
	MAm4 guntrans;
	this->m_piVehicle.m_pPointer->GetFlattenedPartTransform((int32)spec->m_MovingPartLUT[this->m_MPIDs[1]], guntrans);
	MAm4 vehmat = this->GetMatrix();
	MAm4 prod = vehmat * guntrans;
	guntrans = prod;
	SNewVehicleHierarchyMovingPart *mp = spec->GetMovingParts() + this->m_MPIDs[1];
	const float *rp = AP_F4(mp->m_RotationPos.m_Vector);
	float in2[4] = {rp[0] + 0.0f, rp[1] + 0.0f, rp[2] + 3.0f, rp[3] + 0.0f};
	float in1[4] = {rp[0], rp[1], rp[2], rp[3]};
	// VU0 vmulax/vmadday/vmaddaz/vmaddw: column-major transform, summed in order x,y,z,w
	auto xform = [&](const float *v, float *out) {
		for (int j = 0; j < 4; j++) {
			float acc = AP_F4(guntrans.m_Matrix.col[0])[j] * v[0];
			acc = acc + AP_F4(guntrans.m_Matrix.col[1])[j] * v[1];
			acc = acc + AP_F4(guntrans.m_Matrix.col[2])[j] * v[2];
			acc = acc + AP_F4(guntrans.m_Matrix.col[3])[j] * v[3];
			out[j] = acc;
		}
	};
	MAv4 point, direction;
	float *pt = AP_F4(point.m_Vector);
	float *dr = AP_F4(direction.m_Vector);
	float b[4];
	xform(in2, pt);
	xform(in1, b);
	float d[4];
	for (int j = 0; j < 4; j++) {
		d[j] = pt[j] - b[j];
	}
	float sumsq = d[0] * d[0];
	sumsq = sumsq + d[1] * d[1];
	sumsq = sumsq + d[2] * d[2];
	sumsq = sumsq + d[3] * d[3];
	// PS2 FPU: vrsqrt of 0 clamps to max; sqrt of |x|
	float q;
	if (sumsq == 0.0f) {
		q = 3.4028235e38f;
	} else {
		q = 1.0f / sqrtf(fabsf(sumsq));
	}
	for (int j = 0; j < 4; j++) {
		dr[j] = d[j] * q;
	}
	if (this->m_MPIDs[1] != -1) {
		IVehicleDamagePart *pDP = this->m_piVehicle.m_pPointer->GetDamagePart(this->m_DPIDs[1]);
		if (pDP != nullptr) {
			pDP = this->m_piVehicle.m_pPointer->GetDamagePart(this->m_DPIDs[1]);
			pObj = pDP->GetPhysics();
		}
	}
	nVehicleWeaponStubs__FireTankGun(point, direction, pObj);
	if (this->m_MPIDs[1] == -1) {
		return;
	}
	PHobject *pBody = pObj;
	if (pBody == nullptr) {
		pBody = static_cast<IHandlingInternal *>(this->GetHandling().m_pPointer)->GetPhysicsObject();
		if (pBody == nullptr) {
			return;
		}
	}
	MAv3 recoilpos;
	MAv3 recoil;
	float *rpos = AP_F4(recoilpos.m_Vector);
	float *rec = AP_F4(recoil.m_Vector);
	rpos[0] = 0.0f + pt[0];
	rpos[1] = 0.0f + pt[1];
	rpos[2] = 0.0f + pt[2];
	rpos[3] = 0.0f;
	const float *bodypos = phObjectPosition((PHbaseObj *)pBody);
	rec[0] = 0.0f + dr[0];
	rec[1] = 0.0f + dr[1];
	rec[2] = 0.0f + dr[2];
	rec[3] = 0.0f;
	for (int j = 0; j < 4; j++) {
		rpos[j] = rpos[j] - bodypos[j];
	}
	PHobject *pMassObj = static_cast<IHandlingInternal *>(this->GetHandling().m_pPointer)->GetPhysicsObject();
	float scale = phObjectMass(pMassObj) * -6.0f;
	rec[0] = rec[0] * scale;
	rec[1] = rec[1] * scale;
	rec[2] = rec[2] * scale;
	phObjectApplyImpulse(pBody, &recoil, &recoilpos);
}

// 0x2cba10 CTank::Initialise
void CTank::Initialise(struct CAutoPtr_IHandling_int_ piHandling, struct CAutoPtr_const_IVehicleSpecification_int_ piSpecification) {
  IVehicle *pIVar1;
  
  this->CoreInitialise1(piSpecification);
  pIVar1 = (IVehicle *)(MakeVehicleFactoryObjectFromBuffer(EFactoryType_Vehicle));
  (this->m_piVehicle).m_pPointer = pIVar1;
  (pIVar1)->Initialise(CAutoPtr_IHandling_int_{(decltype(CAutoPtr_IHandling_int_::m_pPointer))(piHandling.m_pPointer)}, CAutoPtr_const_IVehicleSpecification_int_{(decltype(CAutoPtr_const_IVehicleSpecification_int_::m_pPointer))(piSpecification.m_pPointer)});
  this->CoreInitialise2(piSpecification);
  return;
}

// 0x2cba88 CTank::Initialise
void CTank::Initialise(void *pData, struct CAutoPtr_IHandling_int_ piHandling, struct CAutoPtr_const_IVehicleSpecification_int_ piSpecification) {
  IVehicle *pIVar1;
  
  this->CoreInitialise1(piSpecification);
  pIVar1 = (IVehicle *)(MakeVehicleFactoryObjectFromBuffer(EFactoryType_Vehicle));
  (this->m_piVehicle).m_pPointer = pIVar1;
  (pIVar1)->Initialise(pData, CAutoPtr_IHandling_int_{(decltype(CAutoPtr_IHandling_int_::m_pPointer))(piHandling.m_pPointer)}, CAutoPtr_const_IVehicleSpecification_int_{(decltype(CAutoPtr_const_IVehicleSpecification_int_::m_pPointer))(piSpecification.m_pPointer)});
  this->CoreInitialise2(piSpecification);
  return;
}

// 0x2cbb10 CTank::SendTankManipulationPacket
void CTank::SendTankManipulationPacket(struct STankManipulationPacket &pkt) {
	const float k = 0.013089971f;
	this->m_lastpkt = pkt;
	float sens = g_tank_control_sensitivity;
	this->m_turretangle = this->m_turretangle - sens * (pkt.rotateturret * k);
	this->m_gunangle = this->m_gunangle + sens * (pkt.liftgun * k);
	if (pkt.fire != false && !(this->m_guncooldown > 0.0f)) {
		this->FireGun();
		this->m_guncooldown = 1.5f;
	}
}

// 0x2cbbe0 CTank::Step
void CTank::Step(uint i) {
  IVehicle *pIVar1;
  float fVar2;
  
  this->UpdatePoweredJoints();
  if (0.0f < this->m_guncooldown) {
    fVar2 = this->m_guncooldown - 0.008333334f;
    this->m_guncooldown = fVar2;
    if (fVar2 <= 0.0f) {
      this->m_guncooldown = 0.0f;
    }
    pIVar1 = (this->m_piVehicle).m_pPointer;
  }
  else {
    pIVar1 = (this->m_piVehicle).m_pPointer;
  }
  (pIVar1)->Step(i);
  return;
}

// 0x2cbc70 CTank::SaveCreationDataInternal
void CTank::SaveCreationDataInternal(void *ptr) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SaveCreationDataInternal(ptr);
  return;
}

// 0x2cbca0 CTank::Explode
void CTank::Explode() {
  return;
}

// 0x2cbca8 CTank::GetPhysicsObjects
uint CTank::GetPhysicsObjects(PHbaseObj **list, uint maxreturn) {
  IVehicle *pIVar1;
  uint physicsObjects;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  physicsObjects = (pIVar1)->GetPhysicsObjects(list, maxreturn);
  return physicsObjects;
}

// 0x2cbcd8 CTank::PostCollisionCallBack
void CTank::PostCollisionCallBack(PHbaseObj *object, PHbaseObj *collidedObject, PHcollisionFrameInfo *collisionFrameInfo, struct MAv3 *impulse) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->PostCollisionCallBack(object, collidedObject, collisionFrameInfo, impulse);
  return;
}

// 0x3cdb40 CTank::GetReplaySnapshotSizeAndAlignment
struct SSizeAndAlignment CTank::GetReplaySnapshotSizeAndAlignment() {
	return m_piVehicle.m_pPointer->GetReplaySnapshotSizeAndAlignment();
}

// 0x3cdb80 CTank::SaveReplaySnapshot
void CTank::SaveReplaySnapshot(void *pBuffer, unsigned int nSize) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SaveReplaySnapshot(pBuffer, nSize);
  return;
}

// 0x3cdbb0 CTank::RestoreReplaySnapshot
void CTank::RestoreReplaySnapshot(void *pData, void *pData2, float frac) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->RestoreReplaySnapshot(pData, pData2, frac);
  return;
}

// 0x3cdbe0 CTank::SetNetworkWrapper
void CTank::SetNetworkWrapper(struct cNetworkVehicleTransmitterWrapper *pWrap) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetNetworkWrapper(pWrap);
  return;
}

// 0x3cdc10 CTank::SetNetworkHandle
void CTank::SetNetworkHandle(unsigned int handle) {
  return;
}

// 0x3cdc18 CTank::GetNetworkHandle
unsigned int CTank::GetNetworkHandle() {
  return 0;
}

// 0x3cdc20 CTank::SetCustomCarData
void CTank::SetCustomCarData(struct sCustomCar *pChav, struct cVehicleProperties *pProps, void *pBuffer) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetCustomCarData(pChav, pProps, pBuffer);
  return;
}

// 0x3cdc50 CTank::GetCustomCarData
struct sCustomCar *CTank::GetCustomCarData() {
  IVehicle *pIVar1;
  sCustomCar *customCarData;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  customCarData = (pIVar1)->GetCustomCarData();
  return customCarData;
}

// 0x3cdc80 CTank::GetVehicleProperties
struct cVehicleProperties *CTank::GetVehicleProperties() {
  IVehicle *pIVar1;
  cVehicleProperties *vehicleProperties;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  vehicleProperties = (pIVar1)->GetVehicleProperties();
  return vehicleProperties;
}

// 0x3cdcb0 CTank::RestoreDamage
void CTank::RestoreDamage(void *creationdata) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->RestoreDamage(creationdata);
  return;
}

// 0x3cdce0 CTank::ResetDamage
void CTank::ResetDamage() {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ResetDamage();
  return;
}

// 0x3cdd10 CTank::SetTint
void CTank::SetTint(uint32 colour) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetTint(colour);
  return;
}

// 0x3cdd40 CTank::GetTint
uint32 CTank::GetTint() {
  IVehicle *pIVar1;
  uint32 tint;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  tint = (pIVar1)->GetTint();
  return tint;
}

// 0x3cdd70 CTank::SetIValue
void CTank::SetIValue(eIValue val, float f) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetIValue(val, f);
  return;
}

// 0x3cdda0 CTank::ApplyImpulseAtCOG
void CTank::ApplyImpulseAtCOG(MAv4ref impulse, MAv4ref torque) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ApplyImpulseAtCOG(impulse, torque);
  return;
}

// 0x3cddd0 CTank::ApplyImpulseAtPoint
void CTank::ApplyImpulseAtPoint(MAv4ref impulse, MAv4ref point) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ApplyImpulseAtPoint(impulse, point);
  return;
}

// 0x3cde00 CTank::ApplyPhysicsState
void CTank::ApplyPhysicsState(struct IOverridePhysics__cMaskedSnapshot *pState) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ApplyPhysicsState(pState);
  return;
}

// 0x3cde30 CTank::SendManipulationPacket
void CTank::SendManipulationPacket(struct SVehicleManipulationPacket &pkt) {
	m_piVehicle.m_pPointer->SendManipulationPacket(pkt);
}

// 0x3cde60 CTank::IsUnderForcedControls
bool CTank::IsUnderForcedControls() {
	return m_piVehicle.m_pPointer->IsUnderForcedControls();
}

// 0x3cde90 CTank::ForceControls
void CTank::ForceControls(bool onoff, struct SVehicleManipulationPacket *ppkt) {
	m_piVehicle.m_pPointer->ForceControls(onoff, ppkt);
}

// 0x3cdec0 CTank::GetHornVolume
MAreal CTank::GetHornVolume() {
	return m_piVehicle.m_pPointer->GetHornVolume();
}

// 0x3cdef0 CTank::PostPhysicsStep
void CTank::PostPhysicsStep() {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->PostPhysicsStep();
  return;
}

// 0x3cdf20 CTank::Draw
void CTank::Draw(struct CAutoPtr_IViewport_Draw_int_ piVP) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->Draw(CAutoPtr_IViewport_Draw_int_{(decltype(CAutoPtr_IViewport_Draw_int_::m_pPointer))(piVP.m_pPointer)});
  return;
}

// 0x3cdf50 CTank::SetLodHint
void CTank::SetLodHint(ELodHint eLodHint) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetLodHint(eLodHint);
  return;
}

// 0x3cdf80 CTank::GetLodHint
ELodHint CTank::GetLodHint() {
  IVehicle *pIVar1;
  ELodHint lodHint;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  lodHint = (pIVar1)->GetLodHint();
  return lodHint;
}

// 0x3cdfb0 CTank::HowWereYouDrawn
ELodType CTank::HowWereYouDrawn() {
  IVehicle *pIVar1;
  ELodType howWereYouDrawn;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  howWereYouDrawn = (pIVar1)->HowWereYouDrawn();
  return howWereYouDrawn;
}

// 0x3cdfe0 CTank::SetPhysicsState
bool CTank::SetPhysicsState(eVehicleMainPhysicsState in) {
  IVehicle *pIVar1;
  bool setPhysicsState;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  setPhysicsState = (pIVar1)->SetPhysicsState(in);
  return setPhysicsState;
}

// 0x3ce010 CTank::MakeStatic
bool CTank::MakeStatic() {
  IVehicle *pIVar1;
  bool makeStatic;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  makeStatic = (pIVar1)->MakeStatic();
  return makeStatic;
}

// 0x3ce040 CTank::MakeDynamic
bool CTank::MakeDynamic() {
  IVehicle *pIVar1;
  bool makeDynamic;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  makeDynamic = (pIVar1)->MakeDynamic();
  return makeDynamic;
}

// 0x3ce070 CTank::MakeInfiniteMass
bool CTank::MakeInfiniteMass() {
  IVehicle *pIVar1;
  bool bVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  bVar3 = (pIVar1)->MakeInfiniteMass()
  ;
  return bVar3;
}

// 0x3ce0a0 CTank::GetCreationDataSizeAndAlignment
struct SSizeAndAlignment CTank::GetCreationDataSizeAndAlignment(uint32 flags) {
	// asm 0x3ce0a4: the flags argument is not forwarded, 0 is passed
	return m_piVehicle.m_pPointer->GetCreationDataSizeAndAlignment(0);
}

// 0x3ce0e8 CTank::SaveCreationData
void CTank::SaveCreationData(void *pBuffer, unsigned int nSize, uint32 flags) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SaveCreationData(pBuffer, nSize, flags);
  return;
}

// 0x3ce118 CTank::GetCreationDataSize
size_t CTank::GetCreationDataSize() {
  IVehicle *pIVar1;
  size_t creationDataSize;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  creationDataSize = (pIVar1)->GetCreationDataSize();
  return creationDataSize;
}

// 0x3ce148 CTank::GetCreationDataVersion
uint32 CTank::GetCreationDataVersion() {
  IVehicle *pIVar1;
  uint32 creationDataVersion;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  creationDataVersion = (pIVar1)->GetCreationDataVersion();
  return creationDataVersion;
}

// 0x3ce178 CTank::QueryVehicleDamage
MAreal CTank::QueryVehicleDamage(bool undriveablefull) {
  IVehicle *pIVar1;
  MAreal queryVehicleDamage;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  queryVehicleDamage = (pIVar1)->QueryVehicleDamage(undriveablefull);
  return queryVehicleDamage;
}

// 0x3ce1a8 CTank::QueryVehicleDamageInternal
MAreal CTank::QueryVehicleDamageInternal() {
  IVehicle *pIVar1;
  MAreal queryVehicleDamageInternal;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  queryVehicleDamageInternal = (pIVar1)->QueryVehicleDamageInternal();
  return queryVehicleDamageInternal;
}

// 0x3ce1d8 CTank::QueryVehicleDeathState
eVehicleDeathState CTank::QueryVehicleDeathState() {
  IVehicle *pIVar1;
  eVehicleDeathState queryVehicleDeathState;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  queryVehicleDeathState = (pIVar1)->QueryVehicleDeathState();
  return queryVehicleDeathState;
}

// 0x3ce208 CTank::ForceBreakdown
void CTank::ForceBreakdown() {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ForceBreakdown();
  return;
}

// 0x3ce238 CTank::GetDamagePart
struct IVehicleDamagePart *CTank::GetDamagePart(int32 index) {
  IVehicle *pIVar1;
  IVehicleDamagePart *damagePart;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  damagePart = (pIVar1)->GetDamagePart(index);
  return damagePart;
}

// 0x3ce268 CTank::GetMovingPart
struct IVehicleMovingPart *CTank::GetMovingPart(int32 index) {
  IVehicle *pIVar1;
  IVehicleMovingPart *movingPart;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  movingPart = (pIVar1)->GetMovingPart(index);
  return movingPart;
}

// 0x3ce298 CTank::IsWheelShot
bool CTank::IsWheelShot(eWheelIndex i) {
  IVehicle *pIVar1;
  bool isWheelShot;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  isWheelShot = (pIVar1)->IsWheelShot(i);
  return isWheelShot;
}

// 0x3ce2c8 CTank::IsWheelDetached
bool CTank::IsWheelDetached(eWheelIndex i) {
  IVehicle *pIVar1;
  bool isWheelDetached;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  isWheelDetached = (pIVar1)->IsWheelDetached(i);
  return isWheelDetached;
}

// 0x3ce2f8 CTank::GetWheelContactPosition
struct MAv4 CTank::GetWheelContactPosition(eWheelIndex i) {
  IVehicle *pIVar1;
  MAv4 MVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  MVar3 = (pIVar1)->GetWheelContactPosition(i);
  return AP_VEC<MAv4>(MVar3.m_Vector);
}

// 0x3ce328 CTank::GetWheelCentrePosition
struct MAv4 CTank::GetWheelCentrePosition(eWheelIndex i) {
  IVehicle *pIVar1;
  MAv4 MVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  MVar3 = (pIVar1)->GetWheelCentrePosition(i);
  return AP_VEC<MAv4>(MVar3.m_Vector);
}

// 0x3ce358 CTank::GetDamageWheelContactPosition
struct MAv4 CTank::GetDamageWheelContactPosition(eWheelIndex i) {
  IVehicle *pIVar1;
  MAv4 MVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  MVar3 = (pIVar1)->GetDamageWheelContactPosition(i);
  return AP_VEC<MAv4>(MVar3.m_Vector);
}

// 0x3ce388 CTank::MoveAMovingPart
void CTank::MoveAMovingPart(int32 index, struct MAm4 &T, bool bOverride, bool bID) {
	auto *T__p = &T;
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->MoveAMovingPart(index, *(T__p), bOverride, bID);
  return;
}

// 0x3ce3b8 CTank::ForceDPStateChange
void CTank::ForceDPStateChange(int32 dpid, eState newstate, PHobject *pLinkMeInstead, bool nofragments) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ForceDPStateChange(dpid, newstate, pLinkMeInstead, nofragments);
  return;
}

// 0x3ce3e8 CTank::GetFlattenedPartTransform
void CTank::GetFlattenedPartTransform(int32 partindex, struct MAm4 &out) {
	auto *out__p = &out;
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->GetFlattenedPartTransform(partindex, *(out__p));
  return;
}

// 0x3ce418 CTank::GetDoorOpenPosition
float CTank::GetDoorOpenPosition(int32 partID, ePartSubType partST, bool &isheoff, struct sDoorAnimationState *pDoorAnimationState) {
	auto *isheoff__p = &isheoff;
  IVehicle *pIVar1;
  float fVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  fVar3 = (pIVar1)->GetDoorOpenPosition(partID, partST, *(isheoff__p), pDoorAnimationState);
  return fVar3;
}

// 0x3ce448 CTank::IsDoorBlocked
bool CTank::IsDoorBlocked(ePartSubType stype, float atposition) {
  IVehicle *pIVar1;
  bool isDoorBlocked;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  isDoorBlocked = (pIVar1)->IsDoorBlocked(stype, atposition);
  return isDoorBlocked;
}

// 0x3ce478 CTank::ExpandedBoundingBoxCheck
uint CTank::ExpandedBoundingBoxCheck(float scale, struct PHWorlCollisionResult *resultlist, MAint maxresults) {
  IVehicle *pIVar1;
  uint expandedBoundingBoxCheck;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  expandedBoundingBoxCheck = (pIVar1)->ExpandedBoundingBoxCheck(scale, resultlist, maxresults);
  return expandedBoundingBoxCheck;
}

// 0x3ce4a8 CTank::IsImmobilised
bool CTank::IsImmobilised() {
  IVehicle *pIVar1;
  bool isImmobilised;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  isImmobilised = (pIVar1)->IsImmobilised();
  return isImmobilised;
}

// 0x3ce4d8 CTank::IsDead
bool CTank::IsDead() {
  IVehicle *pIVar1;
  bool isDead;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  isDead = (pIVar1)->IsDead();
  return isDead;
}

// 0x3ce508 CTank::GetVehicleWidth
float CTank::GetVehicleWidth() {
  IVehicle *pIVar1;
  float vehicleWidth;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  vehicleWidth = (pIVar1)->GetVehicleWidth();
  return vehicleWidth;
}

// 0x3ce538 CTank::GetVehicleSize
struct MAv3 CTank::GetVehicleSize() {
  IVehicle *pIVar1;
  MAv3 MVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  MVar3 = (pIVar1)->GetVehicleSize();
  return AP_VEC<MAv3>(MVar3.m_Vector);
}

// 0x3ce568 CTank::GetVehicleChassisBaseHeight
float CTank::GetVehicleChassisBaseHeight() {
  IVehicle *pIVar1;
  float vehicleChassisBaseHeight;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  vehicleChassisBaseHeight = (pIVar1)->GetVehicleChassisBaseHeight();
  return vehicleChassisBaseHeight;
}

// 0x3ce598 CTank::RegisterBulletHit
bool CTank::RegisterBulletHit(struct MAv4 &hitpoint, struct MAv4 &hitnorm, float distance, float d1, float d2, float d3) {
	auto *hitpoint__p = &hitpoint;
	auto *hitnorm__p = &hitnorm;
  IVehicle *pIVar1;
  bool bVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  bVar3 = (pIVar1)->RegisterBulletHit(*(hitpoint__p), *(hitnorm__p), distance, d1, d2, d3);
  return bVar3;
}

// 0x3ce5c8 CTank::Kaboom
void CTank::Kaboom() {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->Kaboom();
  return;
}

// 0x3ce5f8 CTank::ReleaseRTModel
bool CTank::ReleaseRTModel(struct MAv4 &refpos) {
	auto *refpos__p = &refpos;
  IVehicle *pIVar1;
  bool bVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  bVar3 = (pIVar1)->ReleaseRTModel(*(refpos__p));
  return bVar3;
}

// 0x3ce628 CTank::NumRTModelsHeld
uint CTank::NumRTModelsHeld() {
  IVehicle *pIVar1;
  uint numRTModelsHeld;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  numRTModelsHeld = (pIVar1)->NumRTModelsHeld();
  return numRTModelsHeld;
}

// 0x3ce658 CTank::BulletHolder
void *CTank::BulletHolder() {
  IVehicle *pIVar1;
  void *bulletHolder;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  bulletHolder = (pIVar1)->BulletHolder();
  return bulletHolder;
}

// 0x3ce688 CTank::BulletsHeld
uint CTank::BulletsHeld() {
  IVehicle *pIVar1;
  uint bulletsHeld;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  bulletsHeld = (pIVar1)->BulletsHeld();
  return bulletsHeld;
}

// 0x3ce6b8 CTank::ReleaseBulletHolder
void CTank::ReleaseBulletHolder() {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ReleaseBulletHolder();
  return;
}

// 0x3ce6e8 CTank::ReleaseDamageSectionHolder
bool CTank::ReleaseDamageSectionHolder() {
  IVehicle *pIVar1;
  bool releaseDamageSectionHolder;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  releaseDamageSectionHolder = (pIVar1)->ReleaseDamageSectionHolder();
  return releaseDamageSectionHolder;
}

// 0x3ce718 CTank::ReleaseMovingPartHolder
bool CTank::ReleaseMovingPartHolder() {
  IVehicle *pIVar1;
  bool releaseMovingPartHolder;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  releaseMovingPartHolder = (pIVar1)->ReleaseMovingPartHolder();
  return releaseMovingPartHolder;
}

// 0x3ce748 CTank::ReleaseAnimatingPanelManager
bool CTank::ReleaseAnimatingPanelManager() {
  IVehicle *pIVar1;
  bool bVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  bVar3 = (pIVar1)->ReleaseAnimatingPanelManager()
  ;
  return bVar3;
}

// 0x3ce778 CTank::ReleaseCollisionShape
bool CTank::ReleaseCollisionShape() {
  IVehicle *pIVar1;
  bool releaseCollisionShape;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  releaseCollisionShape = (pIVar1)->ReleaseCollisionShape();
  return releaseCollisionShape;
}

// 0x3ce7a8 CTank::ActivateLamp
void CTank::ActivateLamp(ePartSubType type, bool b, bool o) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ActivateLamp(type, b, o);
  return;
}

// 0x3ce7d8 CTank::DisableBrakeSound
void CTank::DisableBrakeSound(bool b) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->DisableBrakeSound(b);
  return;
}

// 0x3ce808 CTank::SetEngineTweak
void CTank::SetEngineTweak(float f) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetEngineTweak(f);
  return;
}

// 0x3ce838 CTank::SetTractionTweak
void CTank::SetTractionTweak(float f) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetTractionTweak(f);
  return;
}

// 0x3ce868 CTank::GetHandling
struct CAutoPtr_IHandling_int_ CTank::GetHandling() {
  IVehicle *pIVar1;
  CAutoPtr_IHandling_int_ CVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  CVar3 = (pIVar1)->GetHandling();
  return CAutoPtr_IHandling_int_{(decltype(CAutoPtr_IHandling_int_::m_pPointer))(CVar3.m_pPointer)};
}

// 0x3ce898 CTank::GetSoundData
void CTank::GetSoundData(struct VEHICLE_SOUND_DATA2 &soundData) {
	auto *soundData__p = &soundData;
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->GetSoundData(*(soundData__p));
  return;
}

// 0x3ce8c8 CTank::SetDriver
void CTank::SetDriver(struct CAutoPtr_ICharacter_int_ driver, bool bCanBeDetached) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetDriver(CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(driver.m_pPointer)}, bCanBeDetached);
  return;
}

// 0x3ce8f8 CTank::GetDriver
struct CAutoPtr_ICharacter_int_ CTank::GetDriver() {
  IVehicle *pIVar1;
  CAutoPtr_ICharacter_int_ CVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  CVar3 = (pIVar1)->GetDriver();
  return CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(CVar3.m_pPointer)};
}

// 0x3ce928 CTank::AddPassenger
bool CTank::AddPassenger(struct CAutoPtr_ICharacter_int_ piChar, bool bCanBeDetached) {
  IVehicle *pIVar1;
  bool bVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  bVar3 = (pIVar1)->AddPassenger(CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(piChar.m_pPointer)}, bCanBeDetached);
  return bVar3;
}

// 0x3ce958 CTank::RemovePassenger
bool CTank::RemovePassenger(struct CAutoPtr_ICharacter_int_ piChar) {
  IVehicle *pIVar1;
  bool bVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  bVar3 = (pIVar1)->RemovePassenger(CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(piChar.m_pPointer)});
  return bVar3;
}

// 0x3ce988 CTank::GetPassengers
uint CTank::GetPassengers(struct CAutoPtr_ICharacter_int_ *pCharacters, uint max_) {
  IVehicle *pIVar1;
  uint passengers;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  passengers = (pIVar1)->GetPassengers(pCharacters, max_);
  return passengers;
}

// 0x3ce9b8 CTank::GetPassenger
struct CAutoPtr_ICharacter_int_ CTank::GetPassenger(EVehicleDoor passengerDoor) {
  IVehicle *pIVar1;
  CAutoPtr_ICharacter_int_ CVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  CVar3 = (pIVar1)->GetPassenger(passengerDoor);
  return CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(CVar3.m_pPointer)};
}

// 0x3ce9e8 CTank::ForcePark
void CTank::ForcePark(bool b) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ForcePark(b);
  return;
}

// 0x3cea18 CTank::GetSpecification
struct CAutoPtr_const_IVehicleSpecification_int_ CTank::GetSpecification() {
  IVehicle *pIVar1;
  CAutoPtr_const_IVehicleSpecification_int_ CVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  CVar3 = (pIVar1)->GetSpecification()
  ;
  return CAutoPtr_const_IVehicleSpecification_int_{(decltype(CAutoPtr_const_IVehicleSpecification_int_::m_pPointer))(CVar3.m_pPointer)};
}

// 0x3cea48 CTank::GetPhysicsPriority
eVehiclePriority CTank::GetPhysicsPriority() {
  IVehicle *pIVar1;
  eVehiclePriority physicsPriority;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  physicsPriority = (pIVar1)->GetPhysicsPriority();
  return physicsPriority;
}

// 0x3cea78 CTank::GetRenderingPriority
eVehiclePriority CTank::GetRenderingPriority() {
  IVehicle *pIVar1;
  eVehiclePriority renderingPriority;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  renderingPriority = (pIVar1)->GetRenderingPriority();
  return renderingPriority;
}

// 0x3ceaa8 CTank::SFXRenderingPriority
eVehiclePriority CTank::SFXRenderingPriority() {
  IVehicle *pIVar1;
  eVehiclePriority sFXRenderingPriority;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  sFXRenderingPriority = (pIVar1)->SFXRenderingPriority();
  return sFXRenderingPriority;
}

// 0x3cead8 CTank::DissolveMulti
bool CTank::DissolveMulti(bool b) {
  return false;
}

// 0x3ceae0 CTank::GetMulti
PHmulti *CTank::GetMulti() {
  IVehicle *pIVar1;
  PHmulti *multi;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  multi = (pIVar1)->GetMulti();
  return multi;
}

// 0x3ceb10 CTank::SetOverrideIVehicle
void CTank::SetOverrideIVehicle(struct CAutoPtr_IVehicle_int_ piProxy) {
	m_piVehicle.m_pPointer->SetOverrideIVehicle(piProxy);
}

// 0x3ceb40 CTank::GetBoundingBoxHack
bool CTank::GetBoundingBoxHack(struct MAv4 &hack) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  AP_SET4(hack.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  return false;
}

// 0x3ceb60 CTank::SetPhysicsPriority
void CTank::SetPhysicsPriority(eVehiclePriority pri) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetPhysicsPriority(pri);
  return;
}

// 0x3ceb90 CTank::SetRenderingPriority
void CTank::SetRenderingPriority(eVehiclePriority pri) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetRenderingPriority(pri);
  return;
}

// 0x3cebc0 CTank::SetCollisionGroup
void CTank::SetCollisionGroup(uint32 grp) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetCollisionGroup(grp);
  return;
}

// 0x3cebf0 CTank::SetCollisionLineCheckFlags
void CTank::SetCollisionLineCheckFlags(uint32 flags) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetCollisionLineCheckFlags(flags);
  return;
}

// 0x3cec20 CTank::GetCollisionGroup
uint32 CTank::GetCollisionGroup() {
  IVehicle *pIVar1;
  uint32 collisionGroup;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  collisionGroup = (pIVar1)->GetCollisionGroup();
  return collisionGroup;
}

// 0x3cec50 CTank::GetCollisionLineCheckFlags
uint32 CTank::GetCollisionLineCheckFlags() {
  IVehicle *pIVar1;
  uint32 collisionLineCheckFlags;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  collisionLineCheckFlags = (pIVar1)->GetCollisionLineCheckFlags();
  return collisionLineCheckFlags;
}

// 0x3cec80 CTank::UseAIOverrideHandling
void CTank::UseAIOverrideHandling(eCheatSettings cheat) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->UseAIOverrideHandling(cheat);
  return;
}

// 0x3cecb0 CTank::UseRecordedVehiclePhysics
void CTank::UseRecordedVehiclePhysics(bool onoff) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->UseRecordedVehiclePhysics(onoff);
  return;
}

// 0x3cece0 CTank::InvincibleTyres
void CTank::InvincibleTyres(bool onoff) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->InvincibleTyres(onoff);
  return;
}

// 0x3ced10 CTank::GetPosition
struct MAv4 CTank::GetPosition() {
	return static_cast<IMovingObject *>(m_piVehicle.m_pPointer)->GetPosition();
}

// 0x3ced40 CTank::GetHeading
MAreal CTank::GetHeading() {
  IVehicle *pIVar1;
  MAreal heading;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  heading = (pIVar1)->GetHeading();
  return heading;
}

// 0x3ced70 CTank::GetSpeed
MAreal CTank::GetSpeed() {
  IVehicle *pIVar1;
  MAreal speed;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  speed = (pIVar1)->GetSpeed();
  return speed;
}

// 0x3ceda0 CTank::GetVelocity
struct MAv4 CTank::GetVelocity() {
  IVehicle *pIVar1;
  MAv4 MVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  MVar3 = (pIVar1)->GetVelocity()
  ;
  return AP_VEC<MAv4>(MVar3.m_Vector);
}

// 0x3cedd0 CTank::GetBoundingRadius
MAreal CTank::GetBoundingRadius() {
  IVehicle *pIVar1;
  MAreal boundingRadius;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  boundingRadius = (pIVar1)->GetBoundingRadius();
  return boundingRadius;
}

// 0x3cee00 CTank::GetTopSpeed
MAreal CTank::GetTopSpeed() {
  IVehicle *pIVar1;
  MAreal MVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  MVar3 = (pIVar1)->GetTopSpeed()
  ;
  return MVar3;
}

// 0x3cee30 CTank::GetMatrix
struct MAm4 CTank::GetMatrix() {
	return static_cast<IMovingObject *>(m_piVehicle.m_pPointer)->GetMatrix();
}

// 0x3cee70 CTank::movingObjectWidth
float CTank::movingObjectWidth() {
  IVehicle *pIVar1;
  float movingObjectWidth2;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  movingObjectWidth2 = (pIVar1)->movingObjectWidth();
  return movingObjectWidth2;
}

// 0x3ceea0 CTank::movingObjectLength
float CTank::movingObjectLength() {
  IVehicle *pIVar1;
  float movingObjectLength2;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  movingObjectLength2 = (pIVar1)->movingObjectLength();
  return movingObjectLength2;
}

// 0x3ceed0 CTank::movingObjectHeight
float CTank::movingObjectHeight() {
  IVehicle *pIVar1;
  float movingObjectHeight2;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  movingObjectHeight2 = (pIVar1)->movingObjectHeight();
  return movingObjectHeight2;
}

// 0x3cef00 CTank::IncPhysicalChildren
bool CTank::IncPhysicalChildren() {
  IVehicle *pIVar1;
  bool incPhysicalChildren;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  incPhysicalChildren = (pIVar1)->IncPhysicalChildren();
  return incPhysicalChildren;
}

// 0x3cef30 CTank::DecPhysicalChildren
void CTank::DecPhysicalChildren() {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->DecPhysicalChildren();
  return;
}

// 0x3cef60 CTank::GetDefaultMutableCollisionShape
struct cMutableCollisionShape *CTank::GetDefaultMutableCollisionShape() {
  IVehicle *pIVar1;
  cMutableCollisionShape *defaultMutableCollisionShape;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  defaultMutableCollisionShape = (pIVar1)->GetDefaultMutableCollisionShape();
  return defaultMutableCollisionShape;
}

// 0x3cef90 CTank::SwapCollisionShape
void CTank::SwapCollisionShape(struct cMutableCollisionShape *pShape) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SwapCollisionShape(pShape);
  return;
}

// 0x3cefc0 CTank::ResetCollisionShape
void CTank::ResetCollisionShape() {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ResetCollisionShape();
  return;
}

// 0x3ceff0 CTank::GetCollisionShape
struct cMutableCollisionShape *CTank::GetCollisionShape() {
  IVehicle *pIVar1;
  cMutableCollisionShape *collisionShape;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  collisionShape = (pIVar1)->GetCollisionShape();
  return collisionShape;
}

// 0x3cf020 CTank::TruckSendVehicleManipulationPacket
void CTank::TruckSendVehicleManipulationPacket(struct SVehicleManipulationPacket &unused0) {
	auto *param_2 = &unused0;
  return;
}

// 0x3cf028 CTank::TrailerVetManipulationPacket
void CTank::TrailerVetManipulationPacket(struct SVehicleManipulationPacket &unused0) {
	auto *param_2 = &unused0;
  return;
}

// 0x3cf030 CTank::TruckContact
void CTank::TruckContact() {
  return;
}

// 0x3cf038 CTank::CanHook
bool CTank::CanHook() {
  return false;
}

// 0x3cf040 CTank::Hooked
bool CTank::Hooked() {
  return false;
}

// 0x3cf048 CTank::TrailerHookup
void CTank::TrailerHookup(struct CAutoPtr_IVehicle_int_ unused0) {
  return;
}

// 0x3cf050 CTank::TrailerUnHook
void CTank::TrailerUnHook() {
  return;
}

// 0x3cf058 CTank::GetHookPos
struct MAv4 CTank::GetHookPos() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  unsigned __int128 auVar1;
  
  AP_LNSET<8,8>(auVar1, 0);
  AP_LNSET<0,8>(auVar1, SUB168(ZEXT416(0x3f800000),0) << 0x20);
  return AP_VEC<MAv4>((auVar1 << 0x40));
}

// 0x3cf080 CTank::RegisterCallback
void CTank::RegisterCallback(struct CAutoPtr_IHookupCallbackHandler_int_ unused0) {
  return;
}

// 0x3cf088 CTank::UnregisterCallback
void CTank::UnregisterCallback() {
  return;
}

