// STATUS: PORTED untested: 0x1a0728(PS2 crashed on every random input; reviewed by hand twice; delay const DAT_00432b64 assumed -FLT_MAX)
// bucket: manual   PS2 file: Projects/Driver4/Life/Instances/CLifeInstance_Vehicle.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Instances/CLifeInstance_Vehicle.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// 0x19f918 CLifeInstance_Vehicle::State::SaveState
void CLifeInstance_Vehicle__State::SaveState(struct CAutoPtr_CLifeInstance_Vehicle_int_ pMIVehicle) {
	CLifeInstance_Vehicle *veh = pMIVehicle.m_pPointer;
	if (veh != nullptr) {
		this->m_ePhysicsPriority = veh->GetPhysicsPriority();
		this->m_bCanSmashStuff = veh->GetSmashStuff();
		this->m_position = veh->GetPosition();
		this->m_matrix = veh->GetMatrix();
	}
}

// 0x19f9d0 CLifeInstance_Vehicle::State::SetState
void CLifeInstance_Vehicle__State::SetState(struct CAutoPtr_CLifeInstance_Vehicle_int_ pMIVehicle) {
	CLifeInstance_Vehicle *veh = pMIVehicle.m_pPointer;
	if (veh != nullptr) {
		veh->SetISoftness(this->m_fISoftness);
		veh->SetESoftness(this->m_fESoftness);
		veh->SetIFragility(this->m_fIFragility);
		veh->SetBulletSoftness(this->m_fBulletSofness);
		veh->SetInvincibleTyres(this->m_bInvincibleTyres);
		veh->SetMustangHandling(this->m_bMustangHandling);
		veh->SetTintValue(this->m_iTintValue);
		veh->SetSmashStuff(this->m_bCanSmashStuff);
		veh->SetPhysicsPriority(this->m_ePhysicsPriority);
		if (this->m_animatedPart[0] != false) {
			veh->AnimateVehiclePart(PST_BLDOOR, 1.0f, 0.0f, 1.0f);
		}
		if (this->m_animatedPart[1] != false) {
			veh->AnimateVehiclePart(PST_BRDOOR, 1.0f, 0.0f, 1.0f);
		}
	}
}

// 0x19fb48 CLifeInstance_Vehicle::~CLifeInstance_Vehicle
CLifeInstance_Vehicle::~CLifeInstance_Vehicle() {

  return;
}

// 0x19fcb8 CLifeInstance_Vehicle::CLifeInstance_Vehicle
CLifeInstance_Vehicle::CLifeInstance_Vehicle() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	// long long dummy;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  
  fVar4 = 1.0f;
  fVar3 = 0.0f;
  fVar2 = 0.0f;

  ((HamsterRandomClass *)(&this->m_hamsterRandom))->HamsterRandomClass::seed(0x1e22b);
  (this->m_spoolPosition).m_Vector.v[1] = 0.0f;
  fVar1 = (this->m_spoolPosition).m_Vector.v[1];
  this->m_eCreationMethod = (ECreationMethod__171_31555)(~ECreationMethod_UseCreationData);
  (this->m_State).m_iTintValue = -1;
  (this->m_State).m_ePhysicsPriority = eVehicleControlCivAIBeached;
  AP_F4((this->m_initialPosition).m_Vector)[0] = fVar1;
  AP_F4((this->m_initialPosition).m_Vector)[1] = fVar1;
  AP_F4((this->m_initialPosition).m_Vector)[2] = fVar1;
  AP_F4((this->m_initialPosition).m_Vector)[3] = 1.0f;
  AP_F4((this->m_positionChangePerGameStep).m_Vector)[0] = fVar1;
  AP_F4((this->m_positionChangePerGameStep).m_Vector)[1] = fVar1;
  AP_F4((this->m_positionChangePerGameStep).m_Vector)[2] = fVar1;
  AP_F4((this->m_positionChangePerGameStep).m_Vector)[3] = fVar1;
  AP_F4((this->m_orientation).m_Quaternion)[0] = fVar1;
  AP_F4((this->m_orientation).m_Quaternion)[1] = fVar2 + fVar1;
  AP_F4((this->m_orientation).m_Quaternion)[2] = fVar3 + fVar1;
  AP_F4((this->m_orientation).m_Quaternion)[3] = fVar4 * 1.0f;
  this->m_pData = 0;
  (this->m_State).m_fISoftness = 1.0f;
  (this->m_State).m_fESoftness = 1.0f;
  (this->m_State).m_fIFragility = 1.0f;
  (this->m_State).m_bInvincibleTyres = false;
  (this->m_State).m_bMustangHandling = false;
  (this->m_State).m_bCanSmashStuff = false;
  (this->m_State).m_animatedPart[0] = false;
  (this->m_State).m_animatedPart[1] = false;
  (this->m_spoolPosition).m_Vector.v[0] = 0.0f;
  this->m_fFelonyLevel = 0.0f;
  this->m_fGoonFelonyLevel = 0.0f;
  this->m_bResourceRequested = false;
  this->m_initialGameStepIndex = 0;
}

// 0x19ff00 CLifeInstance_Vehicle::SetMatrix
void CLifeInstance_Vehicle::SetMatrix(struct MAm4 &m4Matrix) {
	// locals in the PS2 build (incl. inlined callees):
	// PHobject *pObj;
	// struct MAv3 v3NewPos;
	// struct MAq qNewOri;
	// struct MAm4 &m;
	auto *m4Matrix__p = &m4Matrix;
  IVehicle *pIVar1;
  CAutoPtr_IHandling_int_ CVar2;
  PHbaseObj *pPVar3;
  MAq MVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  MAv3 v3NewPos;
  MAq qNewOri;
  
  fVar5 = 0.0f;
  fVar6 = 0.0f;
  fVar7 = 0.0f;
  fVar8 = 0.0f;
  pIVar1 = (this->m_piVehicle).m_pPointer;
  if (pIVar1 != (IVehicle *)0x0) {
    CVar2 = (pIVar1)->GetHandling();
    pPVar3 = (PHbaseObj *)((IHandlingInternal *)(CVar2.m_pPointer))->GetPhysicsObject();
    AP_F4(v3NewPos.m_Vector)[0] = fVar5 + AP_F4((m4Matrix__p->m_Matrix).col[3])[0];
    AP_F4(v3NewPos.m_Vector)[1] = fVar6 + AP_F4((m4Matrix__p->m_Matrix).col[3])[1];
    AP_F4(v3NewPos.m_Vector)[2] = fVar7 + AP_F4((m4Matrix__p->m_Matrix).col[3])[2];
    AP_F4(v3NewPos.m_Vector)[3] = fVar8 - fVar8;
    MVar4 = MAq::construct(*(m4Matrix__p));
    AP_F4(qNewOri.m_Quaternion)[0] = AP_F4(MVar4.m_Quaternion)[0];
    AP_F4(qNewOri.m_Quaternion)[1] = AP_F4(MVar4.m_Quaternion)[1];
    AP_F4(qNewOri.m_Quaternion)[2] = AP_F4(MVar4.m_Quaternion)[2];
    AP_F4(qNewOri.m_Quaternion)[3] = AP_F4(MVar4.m_Quaternion)[3];
    phObjectPositionAndOrientationSet(pPVar3,&v3NewPos,&qNewOri);
  }
  return;
}

// 0x19ffa0 CLifeInstance_Vehicle::GetPosition
struct MAv4 CLifeInstance_Vehicle::GetPosition() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SDependentObjectReference r;
	MAv4 result;
	if (this->m_piVehicle.m_pPointer == nullptr) {
		if (this->m_bCreated == false) {
			result = this->m_initialPosition;
		} else {
			SDependentObjectReference r;
			r.list = this->m_SpoolHandler.m_ref.list;
			IMovingObject *over = r.list->m_positional.piOverrideMovingObject;
			if (over == nullptr) {
				result = r.list->m_positional.v4LastKnownPosition;
			} else {
				result = over->GetPosition();
			}
		}
	} else {
		result = this->m_piVehicle.m_pPointer->GetPosition();
	}
	return result;
}

// 0x1a0030 CLifeInstance_Vehicle::GetHeadingVector
struct MAv4 CLifeInstance_Vehicle::GetHeadingVector() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SDependentObjectReference r;
	// MAreal x;
	// int128_t vec1;
	// float result;
	// uint128_t t2;
	// uint128_t t1;
	MAv4 result;
	if (this->m_piVehicle.m_pPointer == nullptr) {
		SDependentObjectReference r;
		r.list = this->m_SpoolHandler.m_ref.list;
		IMovingObject *over = r.list->m_positional.piOverrideMovingObject;
		if (over == nullptr) {
			float h = r.list->m_positional.fLastKnownHeading;
			AP_SET4(result.m_Vector, vu0_sin(h), 0.0f, vu0_cos(h), 0.0f);
		} else {
			result = over->GetHeadingVector();
		}
	} else {
		result = this->m_piVehicle.m_pPointer->GetHeadingVector();
	}
	return result;
}

// 0x1a00d8 CLifeInstance_Vehicle::GetVelocity
struct MAv4 CLifeInstance_Vehicle::GetVelocity() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SDependentObjectReference r;
	// uint128_t t2;
	// uint128_t t1;
  IVehicle *pIVar1;
  IMovingObject *pIVar2;
  MAv4 MVar3;
  SDependentObjectReference r;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  if (pIVar1 == (IVehicle *)0x0) {
    r.list = (this->m_SpoolHandler).m_ref.list;
    pIVar2 = ((r.list)->m_positional).piOverrideMovingObject;
    if (pIVar2 == (IMovingObject *)0x0) {
      { unsigned __int128 ap_v = (ZEXT816(0)); memcpy((void *)&(MVar3.m_Vector), &ap_v, 16); }
    }
    else {
      MVar3 = (pIVar2)->GetVelocity();
    }
  }
  else {
    MVar3 = (pIVar1)->GetVelocity();
  }
  return AP_VEC<MAv4>(MVar3.m_Vector);
}

// 0x1a0160 CLifeInstance_Vehicle::AnimateVehiclePart
void CLifeInstance_Vehicle::AnimateVehiclePart(ePartSubType part, MAreal time, MAreal start, MAreal end) {
	// locals in the PS2 build (incl. inlined callees):
	// struct sOpenCarDoorInstruction animate;
	// ePartSubType ipid;
	// MAreal itime;
	// MAreal istart;
	// MAreal iend;
	// PS2: the boot flag is the byte right after m_animatedPart[2] (State +0x172), not a named field in dpl.h
	// PS2: the boot flag is the byte right after m_animatedPart[2] (State +0x172), not a named field in dpl.h
	if (part == PST_BLDOOR) {
		this->m_State.m_animatedPart[0] = true;
	} else if (part == PST_BRDOOR) {
		this->m_State.m_animatedPart[1] = true;
	} else if (part == PST_BOOT) {
		reinterpret_cast<bool *>(this->m_State.m_animatedPart)[2] = true;
	}
	if (this->IVehiclePtr().m_pPointer != nullptr) {
		sOpenCarDoorInstruction animate;
		animate.data.isslidingdoor = 0;
		animate.data.fForceNonPhysical = 0;
		animate.data.fForcePhysical = 0;
		animate.data.fBlendToPhysics = 0;
		animate.data.fBlendFromPhysics = 0;
		animate.data.delay = -3.4028235e38f; // DAT_00432b64
		animate.msgid = eMsgOpenCarDoor;
		animate.data.partID = part;
		animate.data.time = time;
		animate.data.startangle = start;
		animate.data.endangle = end;
		CAutoPtr_IVehicle_int_ veh = this->IVehiclePtr();
		veh.m_pPointer->SendVehicleMessage(*((IVehicleMessage *)&animate));
	}
}

// 0x1a0298 CLifeInstance_Vehicle::IsCoreCreatePossible
bool CLifeInstance_Vehicle::IsCoreCreatePossible() {
  void *this_00;
  bool isDeprecated;
  bool isEntityLoaded;
  bool bVar3;
  
  this_00 = _7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager];
  isDeprecated = ((CIVehicleManager *)(_7hamster_g_aSingletons[ESingletonType_VehicleManager]))->IsDeprecated(this->m_eVehicleType);
  isEntityLoaded = ((SpoolableResourceManager *)(this_00))->IsEntityLoaded(SpooledPackageType_Vehicles, (short)this->m_eVehicleType);
  bVar3 = isEntityLoaded;
  if ((isDeprecated) && (bVar3 = false, !isEntityLoaded)) {
    bVar3 = isEntityLoaded;
  }
  return bVar3;
}

// 0x1a0310 CLifeInstance_Vehicle::CoreCreate
void CLifeInstance_Vehicle::CoreCreate() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IVehicle_int_ truck;
	// struct CLifeInstance_Vehicle *pToCopy;
	// struct CLifeInstance_Vehicle *from;
	// struct CLifeInstance_Vehicle *p;
	// struct IMovingObject &movingObject;
	// struct IMovingObject *pToCopy;
	// struct IMovingObject *from;
	// struct IMovingObject *p;
	if (this->m_piVehicle.m_pPointer == nullptr && this->m_eCreationMethod != ECreationMethod__171_31555__ECreationMethod_DoNotCreate) {
		this->m_piVehicle = this->CreateVehicle();
		if (this->m_piVehicle.m_pPointer == nullptr) {
			AIManagerDeleteLeastSignificantVehicle(true);
			this->m_piVehicle = this->CreateVehicle();
			if (this->m_piVehicle.m_pPointer == nullptr) {
				return;
			}
		}
		if (this->m_fFelonyLevel != 0.0f) {
			CAutoPtr_const_IVehicle_int_ v;
			v.m_pPointer = this->m_piVehicle.m_pPointer;
			((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->SetVehicleFelonyLevel(v, this->m_fFelonyLevel, E_PATROLCARTYPE_COP);
		}
		if (this->m_fGoonFelonyLevel != 0.0f) {
			CAutoPtr_const_IVehicle_int_ v;
			v.m_pPointer = this->m_piVehicle.m_pPointer;
			((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->SetVehicleFelonyLevel(v, this->m_fGoonFelonyLevel, (AIFelonySystemPatrolCarTypeEnum)1);
		}
		CAutoPtr_const_IVehicleSpecification_int_ spec = this->m_piVehicle.m_pPointer->GetSpecification();
		this->m_eVehicleType = ((CVehicleSpecification *)spec.m_pPointer)->GetVehicleType();
		if (this->IsTrailer()) {
			if (this->m_piHookedTo.m_pPointer != nullptr) {
				CAutoPtr_IVehicle_int_ hookedVeh = this->m_piHookedTo.m_pPointer->IVehiclePtr();
				hookedVeh.m_pPointer->TruckHookup(this->m_piVehicle);
			}
			CAutoPtr_IHookupCallbackHandler_int_ handler;
			handler.m_pPointer = static_cast<IHookupCallbackHandler *>(this);
			this->m_piVehicle.m_pPointer->RegisterCallback(handler);
		}
		CAutoPtr_CLifeInstance_Vehicle_int_ self;
		self.m_pPointer = this;
		this->m_State.SetState(self);
		MovingObjectManagerElementClass element;
		element.m_ptr.m_pPointer = static_cast<IMovingObject *>(this->m_piVehicle.m_pPointer);
		element.m_type = MovingObjectManagerTypeVehicle;
		((MovingObjectManagerClass *)_7hamster_g_aSingletons[0x6f])->addMovingObject(element);
		if (this->m_eMaintainDamage == EMaintainDamageState_BufferGrabbed) {
			this->m_eMaintainDamage = EMaintainDamageState_BufferUngrabbed;
			this->m_piVehicle.m_pPointer->RestoreDamage(this->m_State.m_creationData);
		}
		if (this->m_createDamaged != false) {
			vehicleDamage__DamageVehicle(this->m_piVehicle, PST_FLDOOR, 0.9f);
			vehicleDamage__DamageVehicle(this->m_piVehicle, PST_FRDOOR, 0.9f);
			vehicleDamage__DamageVehicle(this->m_piVehicle, PST_BLDOOR, 0.9f);
			vehicleDamage__DamageVehicle(this->m_piVehicle, PST_BRDOOR, 0.9f);
			vehicleDamage__DamageVehicle(this->m_piVehicle, PST_BONNET, 0.9f);
			vehicleDamage__DamageVehicle(this->m_piVehicle, PST_BBUMPER, 0.9f);
		}
		((CTargetManager *)_7hamster_g_aSingletons[0xb2])->RegisterTargetVehicle(self);
	}
}

// 0x1a0570 CLifeInstance_Vehicle::CoreDelete
void CLifeInstance_Vehicle::CoreDelete() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ICreateVehicle_int_ piCreate;
	// struct CLifeInstance_Vehicle *pToCopy;
	// struct CLifeInstance_Vehicle *from;
	// struct CLifeInstance_Vehicle *p;
	// struct IMovingObject &movingObject;
	// struct IMovingObject *pToCopy;
	// struct IMovingObject *from;
	// struct IMovingObject *p;
	// struct SSizeAndAlignment size;
	// struct ICreateVehicle *result;
	// struct CAutoPtr_const_IVehicle_int_ piToDelete1;
	// struct IVehicle *p;
	// struct IVehicle *from;
	if (this->m_piVehicle.m_pPointer != nullptr) {
		CAutoPtr_const_IVehicle_int_ pingOut;
		pingOut.m_pPointer = this->m_piVehicle.m_pPointer;
		((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->Notify_VehiclePingOut(pingOut);
		CAutoPtr_const_CLifeInstance_Vehicle_int_ constSelf;
		constSelf.m_pPointer = this;
		((CTargetManager *)_7hamster_g_aSingletons[0xb2])->UnregisterTargetVehicle(constSelf);
		MovingObjectManagerElementClass element;
		element.m_type = MovingObjectManagerTypeVehicle;
		element.m_ptr.m_pPointer = static_cast<IMovingObject *>(this->m_piVehicle.m_pPointer);
		((MovingObjectManagerClass *)_7hamster_g_aSingletons[0x6f])->removeMovingObject(element);
		if (this->m_eMaintainDamage == EMaintainDamageState_BufferUngrabbed) {
			SSizeAndAlignment size = this->GetCreationDataSizeAndAlignment(0);
			if (size.nSize < 0x101) {
				this->m_eMaintainDamage = EMaintainDamageState_BufferGrabbed;
				this->SaveCreationData(this->m_State.m_creationData, size.nSize, 0);
			}
		}
		CAutoPtr_CLifeInstance_Vehicle_int_ self;
		self.m_pPointer = this;
		this->m_State.SaveState(self);
		this->m_damage = this->GetDamage();
		if (this->IsTrailer()) {
			this->m_piVehicle.m_pPointer->UnregisterCallback();
		}
		this->m_v4LastKnownPosition = this->m_piVehicle.m_pPointer->GetPosition();
		this->m_lastKnownHeading = this->m_piVehicle.m_pPointer->GetHeading();
		ICreateVehicle *piCreate = nullptr;
		if (_7hamster_g_aSingletons[0xc4] != nullptr) {
			piCreate = static_cast<ICreateVehicle *>((IVehicleManager *)_7hamster_g_aSingletons[0xc4]);
		}
		CAutoPtr_const_IVehicle_int_ piToDelete;
		piToDelete.m_pPointer = this->m_piVehicle.m_pPointer;
		this->m_piVehicle.m_pPointer = nullptr;
		piCreate->DeleteObject(piToDelete);
		this->m_piVehicle.m_pPointer = nullptr;
	}
}

// 0x1a0728 CLifeInstance_Vehicle::CreateVehicle
struct CAutoPtr_IVehicle_int_ CLifeInstance_Vehicle::CreateVehicle() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IVehicle_int_ piVehicle;
	// struct CAutoPtr_ICreateVehicle_int_ piCreate;
	// struct ICreateVehicle *result;
	// struct SDependentObjectReference r;
	// struct MAv3 v3Velocity;
	// uint128_t t2;
	// uint128_t t1;
	// struct sSimpleInstruction_eMsgSetVehicleDoesntBlowUpWhenShotUp_ msg;
	// struct IOverridePhysics__cMaskedSnapshot snap;
	// MAreal x;
	// float result;
	// int128_t vec1;
	// MAreal dummy;
	ICreateVehicle *piCreate = nullptr;
	if (_7hamster_g_aSingletons[0xc4] != nullptr) {
		piCreate = static_cast<ICreateVehicle *>((IVehicleManager *)_7hamster_g_aSingletons[0xc4]);
	}
	IVehicle *veh = nullptr; // PS2: uninitialised (s3) when the creation method is neither 0 nor 1
	if (this->m_eCreationMethod == ECreationMethod_UseCreationData) {
		veh = piCreate->CreateVehicle((tVehicleModelUID)this->m_eVehicleType, this->m_v4LastKnownPosition, this->m_initialHeading, false, true, true).m_pPointer;
	} else if (this->m_eCreationMethod == ECreationMethod__171_31555__ECreationMethod_UseSpoolHandler) {
		SDependentObjectReference r;
		MAv4 pos;
		r.list = this->m_SpoolHandler.m_ref.list;
		IMovingObject *over = r.list->m_positional.piOverrideMovingObject;
		if (over == nullptr) {
			pos = r.list->m_positional.v4LastKnownPosition;
		} else {
			pos = over->GetPosition();
		}
		r.list = this->m_SpoolHandler.m_ref.list;
		over = r.list->m_positional.piOverrideMovingObject;
		MAreal heading;
		if (over == nullptr) {
			heading = r.list->m_positional.fLastKnownHeading;
		} else {
			heading = over->GetHeading();
		}
		veh = piCreate->CreateVehicle((tVehicleModelUID)this->m_eVehicleType, pos, heading, false, true, true).m_pPointer;
		if (veh != nullptr) {
			r.list = this->m_SpoolHandler.m_ref.list;
			over = r.list->m_positional.piOverrideMovingObject;
			MAv4 vel;
			if (over == nullptr) {
				AP_SET4(vel.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
			} else {
				vel = over->GetVelocity();
			}
			MAv3 v3Velocity;
			AP_SET4(v3Velocity.m_Vector, 0.0f + AP_F4(vel.m_Vector)[0], 0.0f + AP_F4(vel.m_Vector)[1], 0.0f + AP_F4(vel.m_Vector)[2], 0.0f - 0.0f);
			CAutoPtr_IHandling_int_ handling = veh->GetHandling();
			OBobject *pObj = (OBobject *)((IHandlingInternal *)(handling.m_pPointer))->GetPhysicsObject();
			phObjectVelocitySet(pObj, &v3Velocity);
		}
	}
	if (this->m_bCanExplode == false) {
		sSimpleInstruction_eMsgSetVehicleDoesntBlowUpWhenShotUp_ msg;
		msg.msgid = eMsgSetVehicleDoesntBlowUpWhenShotUp;
		veh->SendVehicleMessage(*((IVehicleMessage *)&msg));
	}
	if (this->m_eCreationMethod != ECreationMethod__171_31555__ECreationMethod_UseSpoolHandler && this->m_fInitialSpeed != 0.0f) {
		float speed = this->m_fInitialSpeed;
		float s = vu0_sin(this->m_initialHeading);
		float c = vu0_cos(this->m_initialHeading);
		IOverridePhysics__cMaskedSnapshot snap;
		snap.flags = 0;
		MAv4 vin;
		AP_SET4(vin.m_Vector, s * speed, 0.0f * speed, c * speed, 0.0f * speed);
		snap.SetVelocity(AP_VEC<MAv4ref>(vin.m_Vector));
		snap.SetShortHop(false);
		veh->ApplyPhysicsState(&snap);
	}
	CAutoPtr_IVehicle_int_ result;
	result.m_pPointer = veh;
	return result;
}

// 0x1a0a00 CLifeInstance_Vehicle::AdjustFelony
void CLifeInstance_Vehicle::AdjustFelony(float fAmount, AIFelonySystemPatrolCarTypeEnum eFelonyType) {
	if (this->m_piVehicle.m_pPointer != nullptr) {
		AIFelonySystemFelonyManagerClass *mgr = (AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b];
		CAutoPtr_const_IVehicle_int_ v1;
		v1.m_pPointer = this->m_piVehicle.m_pPointer;
		float cur = mgr->GetVehicleFelonyLevel(v1, eFelonyType);
		mgr = (AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b];
		CAutoPtr_const_IVehicle_int_ v2;
		v2.m_pPointer = this->m_piVehicle.m_pPointer;
		mgr->SetVehicleFelonyLevel(v2, cur + fAmount, eFelonyType);
	}
	if (eFelonyType == E_PATROLCARTYPE_COP) {
		float v = this->m_fFelonyLevel + fAmount;
		this->m_fFelonyLevel = v;
		if (1.0f < v) {
			this->m_fFelonyLevel = 1.0f;
		}
		if (this->m_fFelonyLevel < 0.0f) {
			this->m_fFelonyLevel = 0.0f;
		}
	} else {
		float v = this->m_fGoonFelonyLevel + fAmount;
		this->m_fGoonFelonyLevel = v;
		if (1.0f < v) {
			this->m_fGoonFelonyLevel = 1.0f;
		}
		if (this->m_fGoonFelonyLevel < 0.0f) {
			this->m_fGoonFelonyLevel = 0.0f;
		}
	}
}

// 0x1a0b20 CLifeInstance_Vehicle::ApplySoftSave
void CLifeInstance_Vehicle::ApplySoftSave(struct SSoftSave &softSave) {
	// locals in the PS2 build (incl. inlined callees):
	// struct IOverridePhysics__cMaskedSnapshot snap;
	// struct MAm4 &m;
	// struct CLifeInstance_Vehicle *pToCopy;
	// struct CLifeInstance_Vehicle *from;
	// struct CLifeInstance_Vehicle *p;
	this->m_eMaintainDamage = EMaintainDamageState_BufferGrabbed;
	AP_SET4(this->m_v4LastKnownPosition.m_Vector, AP_F4(softSave.m_restartPoint.m_Matrix.col[3])[0], AP_F4(softSave.m_restartPoint.m_Matrix.col[3])[1], AP_F4(softSave.m_restartPoint.m_Matrix.col[3])[2], AP_F4(softSave.m_restartPoint.m_Matrix.col[3])[3]);
	this->Delete();
	this->m_eMaintainDamage = EMaintainDamageState_BufferUngrabbed;
	AP_SET4(this->m_v4LastKnownPosition.m_Vector, AP_F4(softSave.m_restartPoint.m_Matrix.col[3])[0], AP_F4(softSave.m_restartPoint.m_Matrix.col[3])[1], AP_F4(softSave.m_restartPoint.m_Matrix.col[3])[2], AP_F4(softSave.m_restartPoint.m_Matrix.col[3])[3]);
	this->Create();
	this->SetStealable(true);
	this->m_piVehicle.m_pPointer->RestoreDamage(softSave.civVehicleStateData);
	IOverridePhysics__cMaskedSnapshot snap;
	snap.flags = 0;
	snap.SetPosition(AP_VEC<MAv4ref>(softSave.m_restartPoint.m_Matrix.col[3]));
	MAq q = MAq::construct(softSave.m_restartPoint);
	snap.SetOrientation(AP_VEC<MAqref>(q.m_Quaternion));
	snap.SetShortHop(false);
	this->m_piVehicle.m_pPointer->ApplyPhysicsState(&snap);
	CAutoPtr_CLifeInstance_Vehicle_int_ self;
	self.m_pPointer = this;
	softSave.vehicleStateData.SetState(self);
}

// 0x1a0c28 CLifeInstance_Vehicle::MoveVehicle
void CLifeInstance_Vehicle::MoveVehicle(MAv4ref position) {
	// locals in the PS2 build (incl. inlined callees):
	// PHobject *pObj;
	// struct MAm4 matrix;
	// struct MAq rot;
	// struct MAv3 pos;
	// struct MAv3 rv;
	// uint128_t t1;
	// uint128_t t2;
	if (this->m_piVehicle.m_pPointer != nullptr) {
		CAutoPtr_IHandling_int_ handling = this->m_piVehicle.m_pPointer->GetHandling();
		OBobject *pObj = (OBobject *)((IHandlingInternal *)(handling.m_pPointer))->GetPhysicsObject();
		MAm4 matrix = this->m_piVehicle.m_pPointer->GetMatrix();
		MAq rot = MAq::construct(matrix);
		MAv3 pos;
		AP_SET4(pos.m_Vector, 0.0f + AP_F4(position.m_Vector)[0], 0.0f + AP_F4(position.m_Vector)[1], 0.0f + AP_F4(position.m_Vector)[2], 0.0f - 0.0f);
		phObjectPositionAndOrientationSet((PHbaseObj *)pObj, &pos, &rot);
		MAv3 rv;
		AP_SET4(rv.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		phObjectVelocitySet(pObj, &rv);
		phObjectAngularVelocitySet(pObj, &rv);
	}
}

// 0x1a0d10 CLifeInstance_Vehicle::matrix
struct MAm4 CLifeInstance_Vehicle::matrix(unsigned int gameStepIndex) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 thePosition;
	// struct MAq theOrientation;
	// MAreal result;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAm4 result;
	if (this->m_piVehicle.m_pPointer != nullptr) {
		return this->m_piVehicle.m_pPointer->GetMatrix();
	}
	MAv4 p = this->position(gameStepIndex);
	MAq theOrientation = this->orientation(gameStepIndex);
	MAv3 v;
	AP_SET4(v.m_Vector, AP_F4(p.m_Vector)[0], AP_F4(p.m_Vector)[1], AP_F4(p.m_Vector)[2], 0.0f);
	MAm4 result;
	memset((void *)&result, 0, sizeof(result));
	result.initFromQandV3(theOrientation, v);
	return result;
}

// 0x1a0e28 CLifeInstance_Vehicle::doorAnimStartVehicleSpacePosition
struct MAv4 CLifeInstance_Vehicle::doorAnimStartVehicleSpacePosition(EVehicleDoor vehicleDoor) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 vehicleMatrix;
	// uint128_t t1;
	// uint128_t t2;
  IVehicle *pIVar1;
  uint32_t uVar2;
  CAutoPtr_const_IVehicleSpecification_int_ CVar3;
  MAv4 MVar4;
  float afVar5 [4];
  MAv4 MVar8;
  MAv4 MVar7;
  MAv4 MVar6;
  MAm4 vehicleMatrix;
  
  CVar3 = (this)->vehicleSpecificationPtr();
  if ((CVar3.m_pPointer != (IVehicleSpecification *)0x0) && (pIVar1 = (this->m_piVehicle).m_pPointer, pIVar1 != (IVehicle *)0x0)) {
    vehicleMatrix = (pIVar1)->GetMatrix();
    MVar4 = getDoorAnimStartVehicleSpacePosition(CAutoPtr_const_IVehicle_int_{(decltype(CAutoPtr_const_IVehicle_int_::m_pPointer))((this->m_piVehicle).m_pPointer)}, vehicleDoor, &vehicleMatrix, true);
    AP_F4(MVar4.m_Vector)[0] = AP_F4(MVar4.m_Vector)[0];
    AP_F4(MVar4.m_Vector)[1] = AP_F4(MVar4.m_Vector)[1];
    AP_F4(MVar4.m_Vector)[2] = AP_F4(MVar4.m_Vector)[2];
    AP_F4(MVar4.m_Vector)[3] = AP_F4(MVar4.m_Vector)[3];
    return AP_VEC<MAv4>(MVar4.m_Vector);
  }
  switch(vehicleDoor) {
  case EVehicleDoor_FrontLeft:
  case EVehicleDoor_MiddleLeft:
    uVar2 = 0x40000000;
    break;
  case EVehicleDoor_FrontRight:
  case EVehicleDoor_MiddleRight:
    uVar2 = 0x40000000;
    goto LAB_001a0f5c;
  case EVehicleDoor_SideBackLeft:
  case EVehicleDoor_BackLeft:
    uVar2 = 0xc0000000;
    break;
  case EVehicleDoor_SideBackRight:
  case EVehicleDoor_BackRight:
    uVar2 = 0xc0000000;
LAB_001a0f5c:
    AP_F4(MVar7.m_Vector)[0] = 1.2f;
    AP_F4(MVar7.m_Vector)[1] = 0.0f;
    AP_F4(MVar7.m_Vector)[2] = BITCAST(float,uVar2);
    AP_F4(MVar7.m_Vector)[3] = 1.0f;
    return AP_VEC<MAv4>(MVar7.m_Vector);
  default:
    { unsigned __int128 ap_v = ((ZEXT816(0x3f80000000000000) << 0x40)); memcpy((void *)&(afVar5), &ap_v, 16); }
    AP_F4(MVar8.m_Vector)[0] = afVar5[0];
    AP_F4(MVar8.m_Vector)[1] = afVar5[1];
    AP_F4(MVar8.m_Vector)[2] = afVar5[2];
    AP_F4(MVar8.m_Vector)[3] = afVar5[3];
    return AP_VEC<MAv4>(MVar8.m_Vector);
  }
  AP_F4(MVar6.m_Vector)[0] = -1.2f;
  AP_F4(MVar6.m_Vector)[1] = 0.0f;
  AP_F4(MVar6.m_Vector)[2] = BITCAST(float,uVar2);
  AP_F4(MVar6.m_Vector)[3] = 1.0f;
  return AP_VEC<MAv4>(MVar6.m_Vector);
}

// 0x1a0fb8 CLifeInstance_Vehicle::IsTrailer
bool CLifeInstance_Vehicle::IsTrailer() {
	bool loaded = ((SpoolableResourceManager *)_7hamster_g_aSingletons[0x4c])->IsEntityLoaded(SpooledPackageType_Vehicles, (SpooledEntryID)(uint16_t)this->m_eVehicleType);
	if (loaded) {
		CAutoPtr_const_IVehicleSpecification_int_ spec = ((IVehicleSpecificationManager *)_7hamster_g_aSingletons[0xc1])->GetVehicleSpecification((tVehicleModelUID)this->m_eVehicleType);
		if (spec.m_pPointer != nullptr) {
			return ((CVehicleSpecification *)spec.m_pPointer)->VehicleIsARigTrailer();
		}
	}
	return false;
}

// 0x1a1178 CLifeInstance_Vehicle::Initialise
struct CAutoPtr_ILifeInstance_Vehicle_int_ CLifeInstance_Vehicle::Initialise(MAm4ref initialMatrix, uint32 vehicleType, unsigned int initialGameStepIndex, struct MAv4 &initialPosition, struct MAv4 &positionChangePerGameStep, struct MAq &orientation, MAreal initialSpeed, MAv2ref spoolPosition) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 v4;
	// struct CLifeInstance_Vehicle *pToCopy;
	// struct CLifeInstance_Vehicle *from;
	// struct CLifeInstance_Vehicle *p;
	// struct ILifeInstance_Vehicle *from;
	auto *initialPosition__p = &initialPosition;
	auto *positionChangePerGameStep__p = &positionChangePerGameStep;
	auto *orientation__p = &orientation;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  uint64_t uVar5;
  MAreal MVar6;
  
  this->m_initialGameStepIndex = initialGameStepIndex;
  fVar1 = AP_F4(initialPosition__p->m_Vector)[1];
  fVar2 = AP_F4(initialPosition__p->m_Vector)[2];
  fVar3 = AP_F4(initialPosition__p->m_Vector)[3];
  AP_F4((this->m_initialPosition).m_Vector)[0] = AP_F4(initialPosition__p->m_Vector)[0];
  AP_F4((this->m_initialPosition).m_Vector)[1] = fVar1;
  AP_F4((this->m_initialPosition).m_Vector)[2] = fVar2;
  AP_F4((this->m_initialPosition).m_Vector)[3] = fVar3;
  fVar1 = AP_F4(positionChangePerGameStep__p->m_Vector)[1];
  fVar2 = AP_F4(positionChangePerGameStep__p->m_Vector)[2];
  fVar3 = AP_F4(positionChangePerGameStep__p->m_Vector)[3];
  AP_F4((this->m_positionChangePerGameStep).m_Vector)[0] = AP_F4(positionChangePerGameStep__p->m_Vector)[0];
  AP_F4((this->m_positionChangePerGameStep).m_Vector)[1] = fVar1;
  AP_F4((this->m_positionChangePerGameStep).m_Vector)[2] = fVar2;
  AP_F4((this->m_positionChangePerGameStep).m_Vector)[3] = fVar3;
  fVar1 = AP_F4(orientation__p->m_Quaternion)[0];
  fVar2 = AP_F4(orientation__p->m_Quaternion)[1];
  fVar3 = AP_F4(orientation__p->m_Quaternion)[2];
  fVar4 = AP_F4(orientation__p->m_Quaternion)[3];
  this->m_bCanExplode = true;
  this->m_fInitialSpeed = initialSpeed;
  AP_F4((this->m_orientation).m_Quaternion)[0] = fVar1;
  AP_F4((this->m_orientation).m_Quaternion)[1] = fVar2;
  AP_F4((this->m_orientation).m_Quaternion)[2] = fVar3;
  AP_F4((this->m_orientation).m_Quaternion)[3] = fVar4;
  uVar5 = *(uint64_t *)(spoolPosition.m_Vector).v;
  this->m_eVehicleType = (tVehicleModelUID)(vehicleType);
  *(uint64_t *)(this->m_spoolPosition).m_Vector.v = uVar5;
  MVar6 = maATan2(AP_F4((initialMatrix.m_Matrix).col[2])[0],AP_F4((initialMatrix.m_Matrix).col[2])[2]);
  this->m_initialHeading = MVar6;
  fVar1 = AP_F4((initialMatrix.m_Matrix).col[3])[0];
  fVar2 = AP_F4((initialMatrix.m_Matrix).col[3])[1];
  fVar3 = AP_F4((initialMatrix.m_Matrix).col[3])[2];
  fVar4 = AP_F4((initialMatrix.m_Matrix).col[3])[3];
  this->m_bOwned = true;
  this->m_lastKnownHeading = MVar6;
  AP_F4((this->m_v4LastKnownPosition).m_Vector)[0] = fVar1;
  AP_F4((this->m_v4LastKnownPosition).m_Vector)[1] = fVar2;
  AP_F4((this->m_v4LastKnownPosition).m_Vector)[2] = fVar3;
  AP_F4((this->m_v4LastKnownPosition).m_Vector)[3] = fVar4;
  this->m_eMaintainDamage = EMaintainDamageState_BufferUngrabbed;
  (this->m_piVehicle).m_pPointer = (IVehicle *)0x0;
  (this->m_piHookedTo).m_pPointer = (ILifeInstance_Vehicle *)0x0;
  this->m_bCreated = false;
  this->m_haveSoftSave = false;
  this->m_createDamaged = false;
  this->m_damage = 0.0f;
  return CAutoPtr_ILifeInstance_Vehicle_int_{(decltype(CAutoPtr_ILifeInstance_Vehicle_int_::m_pPointer))((ILifeInstance_Vehicle *)this)};
}

// 0x1a1230 CLifeInstance_Vehicle::IVehiclePtr
struct CAutoPtr_IVehicle_int_ CLifeInstance_Vehicle::IVehiclePtr() {
  return CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))((this->m_piVehicle).m_pPointer)};
}

// 0x1a1238 CLifeInstance_Vehicle::Touch
void CLifeInstance_Vehicle::Touch() {
  this->m_eCreationMethod = ECreationMethod__171_31555__ECreationMethod_UseSpoolHandler;
  return;
}

// 0x1a1248 CLifeInstance_Vehicle::Untouch
void CLifeInstance_Vehicle::Untouch() {
  this->m_eCreationMethod = ECreationMethod_UseCreationData;
  return;
}

// 0x1a1250 CLifeInstance_Vehicle::SetISoftness
void CLifeInstance_Vehicle::SetISoftness(float fISoftness) {
	// locals in the PS2 build (incl. inlined callees):
	// float isoft;
  IVehicle *pIVar1;
  
  (this->m_State).m_fISoftness = fISoftness;
  pIVar1 = (this->m_piVehicle).m_pPointer;
  if (pIVar1 != nullptr) {
    (pIVar1)->SetIValue(eDamageMultiplier, fISoftness);
  }
  return;
}

// 0x1a1290 CLifeInstance_Vehicle::SetESoftness
void CLifeInstance_Vehicle::SetESoftness(float fESoftness) {
	// locals in the PS2 build (incl. inlined callees):
	// float isoft;
  IVehicle *pIVar1;
  
  (this->m_State).m_fESoftness = fESoftness;
  pIVar1 = (this->m_piVehicle).m_pPointer;
  if (pIVar1 != nullptr) {
    (pIVar1)->SetIValue(eExplosionDamageMultiplier, fESoftness);
  }
  return;
}

// 0x1a12d0 CLifeInstance_Vehicle::SetBulletSoftness
void CLifeInstance_Vehicle::SetBulletSoftness(float fBulletSoftness) {
  IVehicle *pIVar1;
  
  (this->m_State).m_fBulletSofness = fBulletSoftness;
  pIVar1 = (this->m_piVehicle).m_pPointer;
  if (pIVar1 != nullptr) {
    (pIVar1)->SetIValue(eBulletDamageMultiplier, fBulletSoftness);
  }
  return;
}

// 0x1a1310 CLifeInstance_Vehicle::SetIFragility
void CLifeInstance_Vehicle::SetIFragility(float fIFragility) {
	// locals in the PS2 build (incl. inlined callees):
	// float ifrag;
  IVehicle *pIVar1;
  
  (this->m_State).m_fIFragility = fIFragility;
  pIVar1 = (this->m_piVehicle).m_pPointer;
  if (pIVar1 != nullptr) {
    (pIVar1)->SetIValue(eFragility, fIFragility);
  }
  return;
}

// 0x1a1350 CLifeInstance_Vehicle::SetTintValue
void CLifeInstance_Vehicle::SetTintValue(int iTintValue) {
  IVehicle *pIVar1;
  
  (this->m_State).m_iTintValue = iTintValue;
  pIVar1 = (this->m_piVehicle).m_pPointer;
  if ((pIVar1 != nullptr) && (iTintValue != -1)) {
    (pIVar1)->SetTint(iTintValue);
  }
  return;
}

// 0x1a1398 CLifeInstance_Vehicle::SetInvincibleTyres
void CLifeInstance_Vehicle::SetInvincibleTyres(bool bInvincibleTyres) {
  IVehicle *pIVar1;
  
  (this->m_State).m_bInvincibleTyres = bInvincibleTyres;
  pIVar1 = (this->m_piVehicle).m_pPointer;
  if (pIVar1 != nullptr) {
    (pIVar1)->InvincibleTyres(bInvincibleTyres);
  }
  return;
}

// 0x1a13d8 CLifeInstance_Vehicle::GetPhysicsPriority
eVehicleControl CLifeInstance_Vehicle::GetPhysicsPriority() {
  IVehicle *pIVar1;
  eVehiclePriority eVar2;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  if (pIVar1 == nullptr) {
    eVar2 = (this->m_State).m_ePhysicsPriority;
  }
  else {
    eVar2 = (pIVar1)->GetPhysicsPriority();
  }
  return eVar2;
}

// 0x1a1418 CLifeInstance_Vehicle::SetPhysicsPriority
void CLifeInstance_Vehicle::SetPhysicsPriority(eVehicleControl eControl) {
  IVehicle *pIVar1;
  
  (this->m_State).m_ePhysicsPriority = eControl;
  pIVar1 = (this->m_piVehicle).m_pPointer;
  if (pIVar1 != nullptr) {
    (pIVar1)->SetPhysicsPriority(eControl);
    pIVar1 = (this->m_piVehicle).m_pPointer;
    (pIVar1)->SetRenderingPriority(eControl);
  }
  return;
}

// 0x1a1490 CLifeInstance_Vehicle::SetPhysicsState
void CLifeInstance_Vehicle::SetPhysicsState(eVehicleMainPhysicsState physicsState) {
  IVehicle *pIVar1;
  
  (this->m_State).m_ePhysicsState = physicsState;
  pIVar1 = (this->m_piVehicle).m_pPointer;
  if (pIVar1 != nullptr) {
    (pIVar1)->SetPhysicsState(physicsState);
  }
  return;
}

// 0x1a14c8 CLifeInstance_Vehicle::SetMustangHandling
void CLifeInstance_Vehicle::SetMustangHandling(bool bOn) {
	this->m_State.m_bMustangHandling = bOn;
	if (this->m_piVehicle.m_pPointer != nullptr) {
		this->m_piVehicle.m_pPointer->UseAIOverrideHandling((eCheatSettings)(bOn ? 1 : 0));
	}
}

// 0x1a1508 CLifeInstance_Vehicle::SetResourceRequested
void CLifeInstance_Vehicle::SetResourceRequested() {
  this->m_bResourceRequested = true;
  return;
}

// 0x1a1518 CLifeInstance_Vehicle::SetResourceUnrequested
void CLifeInstance_Vehicle::SetResourceUnrequested() {
  this->m_bResourceRequested = false;
  return;
}

// 0x1a1520 CLifeInstance_Vehicle::GetCreationDataSizeAndAlignment
struct SSizeAndAlignment CLifeInstance_Vehicle::GetCreationDataSizeAndAlignment(uint32 flags) {
	if (this->m_piVehicle.m_pPointer == nullptr) {
		SSizeAndAlignment zero;
		zero.nSize = 0;
		zero.nAlignment = 0;
		return zero;
	}
	return static_cast<ISaveCreationData *>(this->m_piVehicle.m_pPointer)->GetCreationDataSizeAndAlignment(flags);
}

// 0x1a1578 CLifeInstance_Vehicle::SaveCreationData
void CLifeInstance_Vehicle::SaveCreationData(void *pBuffer, unsigned int nSize, uint32 flags) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  if (pIVar1 != nullptr) {
    (pIVar1)->SaveCreationData(pBuffer, nSize, flags);
  }
  return;
}

// 0x1a15b0 CLifeInstance_Vehicle::Create
bool CLifeInstance_Vehicle::Create() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeInstance_Vehicle *pToCopy;
	// struct CLifeInstance_Vehicle *from;
	// struct CLifeInstance_Vehicle *p;
	// struct ISpoolableMissionObject *from;
  CAutoPtr_const_IMovingObject_int_ piMovingObject;
  
  if (this->m_bCreated == false) {
    this->m_eCreationMethod = ECreationMethod_UseCreationData;
    this->m_bCreated = true;
    piMovingObject.m_pPointer = (IMovingObject *)this;
    if (this == (CLifeInstance_Vehicle *)0x0) {
      piMovingObject.m_pPointer = (IMovingObject *)0x0;
    }
    ((CSpoolableMissionObject *)(&this->m_SpoolHandler))->CSpoolableMissionObject::Initialise(CAutoPtr_ISpoolableMissionObject_int_{(decltype(CAutoPtr_ISpoolableMissionObject_int_::m_pPointer))(this)}, piMovingObject, AP_VEC<MAv4ref>(*&(this->m_v4LastKnownPosition).m_Vector), this->m_lastKnownHeading);
  }
  return true;
}

// 0x1a1600 CLifeInstance_Vehicle::Delete
void CLifeInstance_Vehicle::Delete() {
  char cVar1;
  bool isTrailer;
  
  if (this->m_bCreated == false) {
    cVar1 = this->m_bOwned;
  }
  else {
    this->m_bCreated = false;
    isTrailer = this->IsTrailer();
    ((CSpoolableMissionObject *)(&this->m_SpoolHandler))->Uninitialise(!isTrailer);
    cVar1 = this->m_bOwned;
  }
  if (cVar1 == '\0') {
    if (this->m_bResourceRequested != false) {
      ((SpoolableResourceManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager]))->ReleaseEntity(SpooledPackageType_Vehicles, (short)this->m_eVehicleType, &this->m_spoolPosition, ESpoolPriority_Required);
      this->m_bResourceRequested = false;
    }
    (this->m_piHookedTo).m_pPointer = nullptr;
  }
  else {
    (this->m_piHookedTo).m_pPointer = nullptr;
  }
  return;
}

// 0x1a1688 CLifeInstance_Vehicle::GetMatrix
struct MAm4 CLifeInstance_Vehicle::GetMatrix() {
	if (this->m_piVehicle.m_pPointer == nullptr) {
		return this->m_SpoolHandler.GetMatrix();
	}
	return this->m_piVehicle.m_pPointer->GetMatrix();
}

// 0x1a16e0 CLifeInstance_Vehicle::GetSpeed
MAreal CLifeInstance_Vehicle::GetSpeed() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SDependentObjectReference r;
  IVehicle *pIVar1;
  IMovingObject *pIVar2;
  MAreal MVar3;
  SDependentObjectReference r;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  if (pIVar1 == nullptr) {
    r.list = (this->m_SpoolHandler).m_ref.list;
    pIVar2 = ((r.list)->m_positional).piOverrideMovingObject;
    if (pIVar2 == nullptr) {
      MVar3 = 0.0f;
    }
    else {
      MVar3 = (pIVar2)->GetSpeed();
    }
  }
  else {
    MVar3 = (pIVar1)->GetSpeed();
  }
  return MVar3;
}

// 0x1a1760 CLifeInstance_Vehicle::movingObjectWidth
float CLifeInstance_Vehicle::movingObjectWidth() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SDependentObjectReference r;
  IVehicle *pIVar1;
  IMovingObject *pIVar2;
  float fVar3;
  SDependentObjectReference r;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  if (pIVar1 == nullptr) {
    r.list = (this->m_SpoolHandler).m_ref.list;
    pIVar2 = ((r.list)->m_positional).piOverrideMovingObject;
    if (pIVar2 == nullptr) {
      fVar3 = 0.0f;
    }
    else {
      fVar3 = (pIVar2)->movingObjectWidth();
    }
  }
  else {
    fVar3 = (pIVar1)->movingObjectWidth();
  }
  return fVar3;
}

// 0x1a17e0 CLifeInstance_Vehicle::movingObjectLength
float CLifeInstance_Vehicle::movingObjectLength() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SDependentObjectReference r;
  IVehicle *pIVar1;
  IMovingObject *pIVar2;
  float fVar3;
  SDependentObjectReference r;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  if (pIVar1 == nullptr) {
    r.list = (this->m_SpoolHandler).m_ref.list;
    pIVar2 = ((r.list)->m_positional).piOverrideMovingObject;
    if (pIVar2 == nullptr) {
      fVar3 = 0.0f;
    }
    else {
      fVar3 = (pIVar2)->movingObjectLength();
    }
  }
  else {
    fVar3 = (pIVar1)->movingObjectLength();
  }
  return fVar3;
}

// 0x1a1860 CLifeInstance_Vehicle::movingObjectHeight
float CLifeInstance_Vehicle::movingObjectHeight() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SDependentObjectReference r;
  IVehicle *pIVar1;
  IMovingObject *pIVar2;
  float fVar3;
  SDependentObjectReference r;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  if (pIVar1 == nullptr) {
    r.list = (this->m_SpoolHandler).m_ref.list;
    pIVar2 = ((r.list)->m_positional).piOverrideMovingObject;
    if (pIVar2 == nullptr) {
      fVar3 = 0.0f;
    }
    else {
      fVar3 = (pIVar2)->movingObjectHeight();
    }
  }
  else {
    fVar3 = (pIVar1)->movingObjectHeight();
  }
  return fVar3;
}

// 0x1a18e8 CLifeInstance_Vehicle::IsImmobilised
bool CLifeInstance_Vehicle::IsImmobilised() {
  IVehicle *pIVar1;
  bool bVar2;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  if (pIVar1 == nullptr) {
    bVar2 = false;
  }
  else {
    bVar2 = (pIVar1)->IsImmobilised();
  }
  return bVar2;
}

// 0x1a1920 CLifeInstance_Vehicle::SendVehicleMessage
void CLifeInstance_Vehicle::SendVehicleMessage(IVehicleMessage &msg) {
	auto *msg__p = &msg;
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  if (pIVar1 != (IVehicle *)0x0) {
    (pIVar1)->SendVehicleMessage(*(msg__p));
  }
  return;
}

// 0x1a1958 CLifeInstance_Vehicle::Explode
void CLifeInstance_Vehicle::Explode() {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  if (pIVar1 != nullptr) {
    (pIVar1)->Explode();
  }
  return;
}

// 0x1a1990 CLifeInstance_Vehicle::GetSmashStuff
bool CLifeInstance_Vehicle::GetSmashStuff() {
  return (this->m_State).m_bCanSmashStuff;
}

// 0x1a1998 CLifeInstance_Vehicle::SetSmashStuff
void CLifeInstance_Vehicle::SetSmashStuff(bool bSmashStuff) {
  (this->m_State).m_bCanSmashStuff = bSmashStuff;
  return;
}

// 0x1a19a0 CLifeInstance_Vehicle::CreateDamaged
void CLifeInstance_Vehicle::CreateDamaged(bool damaged) {
  this->m_createDamaged = damaged;
  return;
}

// 0x1a19a8 CLifeInstance_Vehicle::SetDoesExplode
void CLifeInstance_Vehicle::SetDoesExplode(bool bExplodes) {
  this->m_bCanExplode = bExplodes;
  return;
}

// 0x1a19b0 CLifeInstance_Vehicle::SetLights
void CLifeInstance_Vehicle::SetLights(bool bLights) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  if (pIVar1 != nullptr) {
    (pIVar1)->ActivateLamp(PST_LSIRENLIGHT1, bLights, false);
    pIVar1 = (this->m_piVehicle).m_pPointer;
    (pIVar1)->ActivateLamp(PST_LSIRENLIGHT2, bLights, false);
    pIVar1 = (this->m_piVehicle).m_pPointer;
    (pIVar1)->ActivateLamp(PST_RSIRENLIGHT1, bLights, false);
    pIVar1 = (this->m_piVehicle).m_pPointer;
    (pIVar1)->ActivateLamp(PST_RSIRENLIGHT2, bLights, false);
  }
  return;
}

// 0x1a1a70 CLifeInstance_Vehicle::GetDamage
float CLifeInstance_Vehicle::GetDamage() {
  IVehicle *pIVar1;
  float fVar2;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  if (pIVar1 == nullptr) {
    fVar2 = this->m_damage;
  }
  else {
    fVar2 = (pIVar1)->QueryVehicleDamage(true);
  }
  return fVar2;
}

// 0x1a1ab0 CLifeInstance_Vehicle::GetPhysicsObject
PHbaseObj *CLifeInstance_Vehicle::GetPhysicsObject() {
	if (this->m_piVehicle.m_pPointer == nullptr) {
		return (PHbaseObj *)(intptr_t)-1; // PS2: 0xffffffff (lui/ori), 64-bit register -1
	}
	CAutoPtr_IHandling_int_ handling = this->m_piVehicle.m_pPointer->GetHandling();
	return (PHbaseObj *)((IHandlingInternal *)(handling.m_pPointer))->GetPhysicsObject();
}

// 0x1a1b00 CLifeInstance_Vehicle::HookupCallback
void CLifeInstance_Vehicle::HookupCallback(struct CAutoPtr_IVehicle_int_ pVehicle) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeInstance_Vehicle_int_ missionveh;
	if (pVehicle.m_pPointer == nullptr) {
		this->m_SpoolHandler.UnsetDependent();
		this->m_piHookedTo.m_pPointer = nullptr;
	} else {
		CAutoPtr_const_IVehicle_int_ cv;
		cv.m_pPointer = pVehicle.m_pPointer;
		CAutoPtr_ILifeInstance_Vehicle_int_ missionveh = lifeSystemSearch__FindVehicleInstanceFromVehiclePtr(cv);
		if (missionveh.m_pPointer != nullptr) {
			CSpoolableMissionObject *handler = missionveh.m_pPointer->GetSpoolHandler();
			handler->SetDependent(&this->m_SpoolHandler);
			this->m_piHookedTo.m_pPointer = missionveh.m_pPointer;
		}
	}
}

// 0x1a1b78 CLifeInstance_Vehicle::SetCreationDataForCreate
void CLifeInstance_Vehicle::SetCreationDataForCreate(void *pData, uint32 iSize) {
  if (iSize != 0) {
    this->m_pData = pData;
    this->m_eCreationMethod = ECreationMethod_UseCreationData;
  }
  return;
}

// 0x1a1b90 CLifeInstance_Vehicle::IsCreated
bool CLifeInstance_Vehicle::IsCreated() {
  return this->m_bCreated;
}

// 0x1a1b98 CLifeInstance_Vehicle::GetSpoolHandler
struct CSpoolableMissionObject *CLifeInstance_Vehicle::GetSpoolHandler() {
  return &this->m_SpoolHandler;
}

// 0x1a1ba0 CLifeInstance_Vehicle::SetUnowned
void CLifeInstance_Vehicle::SetUnowned() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeInstance_Vehicle *pToCopy;
	// struct CLifeInstance_Vehicle *from;
	// struct CLifeInstance_Vehicle *p;
	// struct ISpoolableMissionObject *from;
  this->m_bOwned = false;
  if (this->m_bCreated == false) {
    CAutoPtr_ISpoolableMissionObject_int_ obj;
    obj.m_pPointer = static_cast<ISpoolableMissionObject *>(this);
    getLifeInstanceManager().MarkForRemoval(obj);
  }
  else {
    ((CSpoolableMissionObject *)(&this->m_SpoolHandler))->CSpoolableMissionObject::DeletionCheck(false);
  }
  return;
}

// 0x1a1bf8 CLifeInstance_Vehicle::IsOwned
bool CLifeInstance_Vehicle::IsOwned() {
	// locals in the PS2 build (incl. inlined callees):
	// bool bReturn;
	// struct CAutoPtr_IVehicle_int_ pPlayerVehicle;
  char cVar1;
  ICharacter *playerCharacter;
  CAutoPtr_IVehicle_int_ vehicle;
  CAutoPtr_IVehicle_int_ iVehiclePtr;
  
  cVar1 = this->m_bOwned;
  if ((bool)cVar1 == false) {
    playerCharacter = ((CLifeSystem *)(_7hamster_g_aSingletons[ESingletonType_LifeSystem]))->GetPlayerCharacter();
    vehicle = (playerCharacter)->GetVehicle();
    if (vehicle.m_pPointer != nullptr) {
      iVehiclePtr = (this)->IVehiclePtr();
      cVar1 = iVehiclePtr.m_pPointer == vehicle.m_pPointer;
    }
  }
  return (bool)cVar1;
}

// 0x1a1c80 CLifeInstance_Vehicle::OwnedByAMission
bool CLifeInstance_Vehicle::OwnedByAMission() {
  return this->m_bOwned;
}

// 0x1a1c88 CLifeInstance_Vehicle::GetUID
uint64 CLifeInstance_Vehicle::GetUID() {
  return this->m_UID;
}

// 0x1a1c90 CLifeInstance_Vehicle::SetUID
void CLifeInstance_Vehicle::SetUID(uint64 uid) {
  this->m_UID = uid;
  return;
}

// 0x1a1ca0 CLifeInstance_Vehicle::GetFelony
float CLifeInstance_Vehicle::GetFelony(AIFelonySystemPatrolCarTypeEnum eFelonyType) {
	if (this->m_piVehicle.m_pPointer == nullptr) {
		if (eFelonyType == E_PATROLCARTYPE_COP) {
			return this->m_fFelonyLevel;
		}
		return this->m_fGoonFelonyLevel;
	}
	CAutoPtr_const_IVehicle_int_ v;
	v.m_pPointer = this->m_piVehicle.m_pPointer;
	return ((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->GetVehicleFelonyLevel(v, eFelonyType);
}

// 0x1a1cf0 CLifeInstance_Vehicle::SetFelony
void CLifeInstance_Vehicle::SetFelony(float fFelony, AIFelonySystemPatrolCarTypeEnum eFelonyType) {
	if (this->m_piVehicle.m_pPointer == nullptr) {
		if (eFelonyType == E_PATROLCARTYPE_COP) {
			this->m_fFelonyLevel = fFelony;
		} else {
			this->m_fGoonFelonyLevel = fFelony;
		}
	} else {
		CAutoPtr_const_IVehicle_int_ v;
		v.m_pPointer = this->m_piVehicle.m_pPointer;
		((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->SetVehicleFelonyLevel(v, fFelony, eFelonyType);
	}
}

// 0x1a1d48 CLifeInstance_Vehicle::HasATail
bool CLifeInstance_Vehicle::HasATail(AIFelonySystemPatrolCarTypeEnum ePatrolCarType) {
  return false;
}

// 0x1a1d50 CLifeInstance_Vehicle::AddToFelonyManager
void CLifeInstance_Vehicle::AddToFelonyManager() {
  return;
}

// 0x1a1d58 CLifeInstance_Vehicle::RemoveFromFelonyManager
void CLifeInstance_Vehicle::RemoveFromFelonyManager() {
  return;
}

// 0x1a1d60 CLifeInstance_Vehicle::SetImmune
void CLifeInstance_Vehicle::SetImmune(bool isImmune, AIFelonySystemPatrolCarTypeEnum eFelonyType) {
  return;
}

// 0x1a1d68 CLifeInstance_Vehicle::SoftSave
void CLifeInstance_Vehicle::SoftSave(struct SSoftSave &softSave) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SSizeAndAlignment size;
	// struct CLifeInstance_Vehicle *pToCopy;
	// struct CLifeInstance_Vehicle *from;
	// struct CLifeInstance_Vehicle *p;
	this->m_haveSoftSave = true;
	CAutoPtr_CLifeInstance_Vehicle_int_ self;
	self.m_pPointer = this;
	softSave.vehicleStateData.SaveLifeInstanceState(self);
	SSizeAndAlignment size = this->GetCreationDataSizeAndAlignment(0);
	this->SaveCreationData(softSave.civVehicleStateData, size.nSize, 0);
}

// 0x1a1df0 CLifeInstance_Vehicle::IsWorldObjectCreated
bool CLifeInstance_Vehicle::IsWorldObjectCreated() {
  return (this->m_piVehicle).m_pPointer != nullptr;
}

// 0x1a1e00 CLifeInstance_Vehicle::CreateAtSafePositionNearPoint
bool CLifeInstance_Vehicle::CreateAtSafePositionNearPoint(struct MAv4 point, float direction) {
  this->m_lastKnownHeading = direction;
  AP_COPY4((this->m_v4LastKnownPosition).m_Vector, point.m_Vector);
  this->m_initialHeading = direction;
  return true;
}

// 0x1a1e18 CLifeInstance_Vehicle::UpdateSpoolingPosition
void CLifeInstance_Vehicle::UpdateSpoolingPosition(MAv2ref spoolingPosition) {
  *(uint64_t *)(this->m_spoolPosition).m_Vector.v = *(uint64_t *)(spoolingPosition.m_Vector).v;
  return;
}

// 0x1a1e28 CLifeInstance_Vehicle::step
void CLifeInstance_Vehicle::step(unsigned int initialGameStepIndex, struct MAv4 &initialPosition, struct MAv4 &positionChangePerGameStep, struct MAq &orientation) {
  float fVar1;
  float fVar2;
  float fVar3;
  
  this->m_initialGameStepIndex = initialGameStepIndex;
  fVar1 = AP_F4(initialPosition.m_Vector)[1];
  fVar2 = AP_F4(initialPosition.m_Vector)[2];
  fVar3 = AP_F4(initialPosition.m_Vector)[3];
  AP_SET4((this->m_initialPosition).m_Vector, AP_F4(initialPosition.m_Vector)[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4(positionChangePerGameStep.m_Vector)[1];
  fVar2 = AP_F4(positionChangePerGameStep.m_Vector)[2];
  fVar3 = AP_F4(positionChangePerGameStep.m_Vector)[3];
  AP_SET4((this->m_positionChangePerGameStep).m_Vector, AP_F4(positionChangePerGameStep.m_Vector)[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4(orientation.m_Quaternion)[1];
  fVar2 = AP_F4(orientation.m_Quaternion)[2];
  fVar3 = AP_F4(orientation.m_Quaternion)[3];
  AP_SET4((this->m_orientation).m_Quaternion, AP_F4(orientation.m_Quaternion)[0], fVar1, fVar2, fVar3);
  return;
}

// 0x1a1e48 CLifeInstance_Vehicle::position
struct MAv4 CLifeInstance_Vehicle::position(unsigned int gameStepIndex) {
	return this->GetPosition();
}

// 0x1a1e78 CLifeInstance_Vehicle::orientation
struct MAq CLifeInstance_Vehicle::orientation(unsigned int unused0) {
  IVehicle *pIVar1;
  MAq MVar2;
  MAm4 MStack_50;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  if (pIVar1 == (IVehicle *)0x0) {
    MVar2.m_Quaternion = *&(this->m_orientation).m_Quaternion;
  }
  else {
    MStack_50 = (pIVar1)->GetMatrix();
    MVar2 = MAq::construct(MStack_50);
  }
  return AP_VEC<MAq>(MVar2.m_Quaternion);
}

// 0x1a1ec0 CLifeInstance_Vehicle::doorAnimStartWorldSpacePosition
struct MAv4 CLifeInstance_Vehicle::doorAnimStartWorldSpacePosition(unsigned int gameStepIndex, EVehicleDoor vehicleDoor) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 theMatrix;
	if (this->m_piVehicle.m_pPointer == nullptr) {
		MAm4 theMatrix = this->matrix(gameStepIndex);
		MAv4 p = this->doorAnimStartVehicleSpacePosition(vehicleDoor);
		float x = AP_F4(p.m_Vector)[0];
		float y = AP_F4(p.m_Vector)[1];
		float z = AP_F4(p.m_Vector)[2];
		float w = AP_F4(p.m_Vector)[3];
		MAv4 r;
		for (int i = 0; i < 4; i++) {
			AP_F4(r.m_Vector)[i] = AP_F4(theMatrix.m_Matrix.col[0])[i] * x + AP_F4(theMatrix.m_Matrix.col[1])[i] * y + AP_F4(theMatrix.m_Matrix.col[2])[i] * z + AP_F4(theMatrix.m_Matrix.col[3])[i] * w;
		}
		return r;
	}
	CAutoPtr_const_IVehicle_int_ vehiclePtr;
	vehiclePtr.m_pPointer = this->m_piVehicle.m_pPointer;
	return getDoorAnimStartWorldSpacePosition(vehiclePtr, vehicleDoor, nullptr, true);
}

// 0x1a1f68 CLifeInstance_Vehicle::doorAnimStartVehicleSpaceHeading
float CLifeInstance_Vehicle::doorAnimStartVehicleSpaceHeading(EVehicleDoor vehicleDoor) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_IVehicleSpecification_int_ thisVehicleSpecificationPtr;
  CAutoPtr_const_IVehicleSpecification_int_ CVar1;
  float fVar2;
  
  CVar1 = (this)->vehicleSpecificationPtr();
  if (CVar1.m_pPointer == (IVehicleSpecification *)0x0) {
    fVar2 = 0.0f;
  }
  else {
    fVar2 = getDoorAnimStartVehicleSpaceHeading(CAutoPtr_const_IVehicleSpecification_int_{(decltype(CAutoPtr_const_IVehicleSpecification_int_::m_pPointer))(CVar1.m_pPointer)}, vehicleDoor);
  }
  return fVar2;
}

// 0x1a1fb8 CLifeInstance_Vehicle::doorAnimStartWorldSpaceHeading
float CLifeInstance_Vehicle::doorAnimStartWorldSpaceHeading(unsigned int gameStepIndex, EVehicleDoor vehicleDoor) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAq theOrientation;
  CAutoPtr_const_IVehicle_int_ vehiclePtr;
  MAq MVar1;
  float fVar2;
  float fVar3;
  MAq theOrientation;
  
  vehiclePtr.m_pPointer = (this->m_piVehicle).m_pPointer;
  if (vehiclePtr.m_pPointer == (IVehicle *)0x0) {
    MVar1 = (this)->orientation(gameStepIndex);
    AP_F4(theOrientation.m_Quaternion)[0] = AP_F4(MVar1.m_Quaternion)[0];
    AP_F4(theOrientation.m_Quaternion)[1] = AP_F4(MVar1.m_Quaternion)[1];
    AP_F4(theOrientation.m_Quaternion)[2] = AP_F4(MVar1.m_Quaternion)[2];
    AP_F4(theOrientation.m_Quaternion)[3] = AP_F4(MVar1.m_Quaternion)[3];
    fVar2 = AI__quaternionToEulerYaw(theOrientation);
    fVar3 = (this)->doorAnimStartVehicleSpaceHeading(vehicleDoor);
    fVar2 = fVar2 + fVar3;
  }
  else {
    fVar2 = getDoorAnimStartWorldSpaceHeading(vehiclePtr,vehicleDoor);
  }
  return fVar2;
}

// 0x1a2040 CLifeInstance_Vehicle::vehicleSpecificationPtr
struct CAutoPtr_const_IVehicleSpecification_int_ CLifeInstance_Vehicle::vehicleSpecificationPtr() {
  IVehicle *pIVar1;
  CAutoPtr_const_IVehicleSpecification_int_ CVar2;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  if (pIVar1 == (IVehicle *)0x0) {
    CVar2.m_pPointer =
         (IVehicleSpecification *)((((CVehicleSpecificationManager_Proper *)(_7hamster_g_aSingletons[0xc1]))->GetVehicleSpecification(this->m_eVehicleType)).m_pPointer);
  }
  else {
    CVar2 = (pIVar1)->GetSpecification()
    ;
  }
  return CAutoPtr_const_IVehicleSpecification_int_{(decltype(CAutoPtr_const_IVehicleSpecification_int_::m_pPointer))(CVar2.m_pPointer)};
}

// 0x1a2098 CLifeInstance_Vehicle::handlingInternalPtr
struct CAutoPtr_const_IHandlingInternal_int_ CLifeInstance_Vehicle::handlingInternalPtr() {
  IVehicle *pIVar1;
  CAutoPtr_IHandling_int_ CVar2;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  if (pIVar1 == (IVehicle *)0x0) {
    CVar2.m_pPointer = (IHandling *)0x0;
  }
  else {
    CVar2 = (pIVar1)->GetHandling();
  }
  return CAutoPtr_const_IHandlingInternal_int_{(decltype(CAutoPtr_const_IHandlingInternal_int_::m_pPointer))((IHandlingInternal *)CVar2.m_pPointer)};
}

// 0x1a20d0 CLifeInstance_Vehicle::width
float CLifeInstance_Vehicle::width() {
  IVehicle *pIVar1;
  float fVar2;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  if (pIVar1 == nullptr) {
    fVar2 = 2.0f;
  }
  else {
    fVar2 = (pIVar1)->movingObjectWidth();
  }
  return fVar2;
}

// 0x1a2118 CLifeInstance_Vehicle::height
float CLifeInstance_Vehicle::height() {
  IVehicle *pIVar1;
  float fVar2;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  if (pIVar1 == nullptr) {
    fVar2 = 1.5f;
  }
  else {
    fVar2 = (pIVar1)->movingObjectHeight();
  }
  return fVar2;
}

// 0x1a2160 CLifeInstance_Vehicle::length
float CLifeInstance_Vehicle::length() {
  IVehicle *pIVar1;
  float fVar2;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  if (pIVar1 == nullptr) {
    fVar2 = 5.0f;
  }
  else {
    fVar2 = (pIVar1)->movingObjectLength();
  }
  return fVar2;
}

// 0x3a3860 LifeInstance_Vehicle::PossiblyStealable::PossiblyStealable
LifeInstance_Vehicle__PossiblyStealable::LifeInstance_Vehicle__PossiblyStealable() {

  this->m_bStealable = false;
}

// 0x3a39d0 LifeInstance_Vehicle::PossiblyStealable::~PossiblyStealable
LifeInstance_Vehicle__PossiblyStealable::~LifeInstance_Vehicle__PossiblyStealable() {
  bool isTrailer;

  if (this->m_bCreated != false) {
    this->m_bCreated = false;
    isTrailer = (((CLifeInstance_Vehicle *)this))->CLifeInstance_Vehicle::IsTrailer();
    ((CSpoolableMissionObject *)(&this->m_SpoolHandler))->Uninitialise(!isTrailer);
  }
  if (this->m_bOwned == false) {
    if (this->m_bResourceRequested != false) {
      ((SpoolableResourceManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager]))->ReleaseEntity(SpooledPackageType_Vehicles, (short)this->m_eVehicleType, &this->m_spoolPosition, ESpoolPriority_Required);
      this->m_bResourceRequested = false;
    }
    (this->m_piHookedTo).m_pPointer = nullptr;
  }
  else {
    (this->m_piHookedTo).m_pPointer = nullptr;
  }

  return;
}

// 0x3a3ba8 LifeInstance_Vehicle::PossiblyStealable::CoreCreate
void LifeInstance_Vehicle__PossiblyStealable::CoreCreate() {
	// locals in the PS2 build (incl. inlined callees):
	// struct LifeInstance_Vehicle__PossiblyStealable *pToCopy;
	// struct LifeInstance_Vehicle__PossiblyStealable *from;
	// struct LifeInstance_Vehicle__PossiblyStealable *p;
	// struct ILifeInstance_Vehicle *from;
  LifeAcquirableVehicleManagerAutoPtrClass pIVar1;
  
  if (((this->m_piVehicle).m_pPointer == (IVehicle *)0x0) && (((CLifeInstance_Vehicle *)((CLifeInstance_Vehicle *)this))->CLifeInstance_Vehicle::CoreCreate(), this->m_bStealable != false) ) {
    pIVar1 = lifeAcquirableVehicleManagerGetSingleton();
    (pIVar1)->lifeAcquirableVehicleManagerAddVehicle(CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))((this->m_piVehicle).m_pPointer)}, CAutoPtr_ILifeInstance_Vehicle_int_{(decltype(CAutoPtr_ILifeInstance_Vehicle_int_::m_pPointer))(this)});
  }
  return;
}

// 0x3a3c10 LifeInstance_Vehicle::PossiblyStealable::CoreDelete
void LifeInstance_Vehicle__PossiblyStealable::CoreDelete() {
  CAutoPtr_IVehicle_int_ vehicleAutoPtr;
  LifeAcquirableVehicleManagerAutoPtrClass pIVar1;
  
  vehicleAutoPtr.m_pPointer = (this->m_piVehicle).m_pPointer;
  if (vehicleAutoPtr.m_pPointer != (IVehicle *)0x0) {
    if (this->m_bStealable != false) {
      pIVar1 = lifeAcquirableVehicleManagerGetSingleton();
      (pIVar1)->lifeAcquirableVehicleManagerRemoveVehicle(CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))(vehicleAutoPtr.m_pPointer)});
    }
    ((CLifeInstance_Vehicle *)((CLifeInstance_Vehicle *)this))->CLifeInstance_Vehicle::CoreDelete();
  }
  return;
}

// 0x3a3c78 LifeInstance_Vehicle::PossiblyStealable::SetStealable
void LifeInstance_Vehicle__PossiblyStealable::SetStealable(bool bStealable) {
	// locals in the PS2 build (incl. inlined callees):
	// struct LifeInstance_Vehicle__PossiblyStealable *pToCopy;
	// struct LifeInstance_Vehicle__PossiblyStealable *from;
	// struct LifeInstance_Vehicle__PossiblyStealable *p;
	// struct ILifeInstance_Vehicle *from;
  CAutoPtr_IVehicle_int_ vehicleAutoPtr;
  LifeAcquirableVehicleManagerAutoPtrClass pIVar1;
  
  vehicleAutoPtr.m_pPointer = (this->m_piVehicle).m_pPointer;
  if (bStealable != this->m_bStealable) {
    if (vehicleAutoPtr.m_pPointer == (IVehicle *)0x0) {
      this->m_bStealable = bStealable;
      return;
    }
    if (bStealable) {
      pIVar1 = lifeAcquirableVehicleManagerGetSingleton();
      (pIVar1)->lifeAcquirableVehicleManagerAddVehicle(CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))(vehicleAutoPtr.m_pPointer)}, CAutoPtr_ILifeInstance_Vehicle_int_{(decltype(CAutoPtr_ILifeInstance_Vehicle_int_::m_pPointer))(this)});
      this->m_bStealable = true;
      return;
    }
    pIVar1 = lifeAcquirableVehicleManagerGetSingleton();
    (pIVar1)->lifeAcquirableVehicleManagerRemoveVehicle(CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))(vehicleAutoPtr.m_pPointer)});
  }
  this->m_bStealable = bStealable;
  return;
}

// 0x3a3d18 LifeInstance_Vehicle::PossiblyStealable::GetStealable
bool LifeInstance_Vehicle__PossiblyStealable::GetStealable() {
  return this->m_bStealable;
}

