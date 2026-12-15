// STATUS: PORTED fails: 0x194f38 matrix (6/~40 trials, garbage quaternion through MAm4::initFromQandV3: PS2 flushes denormal/NaN to ~0, port gives nan; PS2 FPU; tester?)
// bucket: broken   PS2 file: Projects/Driver4/Life/Actors/CLifeActor_Vehicle.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/CLifeActor_Vehicle.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"
#include <string.h>

// QueryInterface target for an actor interface on the vehicle instance (PS2 adds a fixed sub-object offset; null stays null)
static IQueryActorInterface *vehicleQuery(ILifeInstance_Vehicle *inst, EActorInterface eInterface) {
	if (inst == nullptr) return nullptr;
	switch (eInterface) {
	case EActorInterface_Atom: return nullptr;  // handled by caller (ILifeAtom_HasCreationData)
	case EActorInterface_FelonyRegisteredObject: return static_cast<QueryGameInterface_IFelonyRegisteredObject_ *>(inst);
	case EActorInterface_GetDamage: return static_cast<QueryGameInterface_IGetDamage_ *>(inst);
	case EActorInterface_GetPhysicsObject: return static_cast<QueryGameInterface_IGetPhysicsObject_ *>(inst);
	case EActorInterface_GetPosition: return static_cast<QueryGameInterface_IGetPosition_ *>(inst);
	case EActorInterface_SetMatrix: return static_cast<QueryGameInterface_ISetMatrix_ *>(inst);
	case EActorInterface_Lightable: return static_cast<QueryGameInterface_ILightable_ *>(inst);
	case EActorInterface_MovingObject: return static_cast<QueryGameInterface_IMovingObject_ *>(inst);
	case EActorInterface_VehicleStats: return static_cast<QueryGameInterface_IVehicleStats_ *>(inst);
	default: return nullptr;
	}
}

static SpoolableResourceManager *spoolMgr() { return (SpoolableResourceManager *)_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager]; }

// 0x194228 CLifeActor_Vehicle::CLifeActor_Vehicle
CLifeActor_Vehicle::CLifeActor_Vehicle() {
	// locals in the PS2 build (incl. inlined callees):
	// long long dummy;
	// uint128_t t1;
	// uint128_t t2;

  AP_SET4((this->m_orientation).m_Quaternion, 0.0f, 0.0f, 0.0f, 1.0f);
  AP_SET4((this->m_initialPosition).m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
  AP_SET4((this->m_positionChangePerGameStep).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  (this->m_spoolingPosition).m_Vector.v[0] = 0.0f;
  (this->m_spoolingPosition).m_Vector.v[1] = 0.0f;
  this->m_bSpoolRequested = false;
  this->m_initialGameStepIndex = 0;
}

// 0x1942c0 CLifeActor_Vehicle::~CLifeActor_Vehicle
CLifeActor_Vehicle::~CLifeActor_Vehicle() {
	getLifeInstanceManager().RemoveFromCreationList(CAutoPtr_ILifeActor_int_{static_cast<ILifeActor *>(this)});
	ILifeInstance_Vehicle *inst = m_piVehicleInstance.m_pPointer;
	if (inst != nullptr) {
		inst->SetUnowned();
	} else if (m_bSpoolRequested) {
		spoolMgr()->ReleaseEntity(SpooledPackageType_Vehicles, (SpooledEntryID)(uint16)m_vehicleType, &m_spoolingPosition, ESpoolPriority_Required);
		m_bSpoolRequested = false;
	}
}

// 0x194370 CLifeActor_Vehicle::Initialise
struct CAutoPtr_ILifeActor_int_ CLifeActor_Vehicle::Initialise(struct CAutoPtr_CLifePropertyStream_int_ piProperties, unsigned int unused1, uint64 uid, struct SLifeDataObjects *pDataObjects) {
	m_pOwner.m_pPointer = pDataObjects->m_lifeEventData.m_pPointer;
	m_iTintValue = -1;
	m_iFlags = 1;
	m_bCanSmashStuff = false;
	m_piVehicleInstance.m_pPointer = nullptr;
	m_fIFragility = 1.0f;
	m_fISoftness = 1.0f;
	m_fESoftness = 1.0f;
	m_UID = uid;
	CLifePropertyStream *props = piProperties.m_pPointer;
	props->GetAssetID((char *)"Vehicle Type", m_vehicleType);
	props->GetMatrix((char *)"Matrix", m_initialMatrix);
	props->GetScalar((char *)"Initial Speed", m_fInitialSpeed);
	props->GetScalar((char *)"Initial Felony", m_fInitialFelony);
	props->GetScalar((char *)"Impact Softness", m_fISoftness);
	props->GetScalar((char *)"Explosion Softness", m_fESoftness);
	props->GetScalar((char *)"Bullet Softness", m_fBSoftness);
	props->GetScalar((char *)"Impact Fragility", m_fIFragility);
	props->GetInteger((char *)"Tint Value", m_iTintValue);
	props->GetOptionalActor((char *)"Attached Vehicle", m_pAttachedToActor);
	props->GetFlags((char *)"Flags", m_iFlags);
	m_bCanSmashStuff = true;
	// PS2 max.s
	m_fISoftness = m_fISoftness > 0.0f ? m_fISoftness : 0.0f;
	if ((m_iFlags & 0x20000) != 0) {
		// inlined HamsterRandomClass::asUint32, then signed % 0xf
		HamsterRandomClass *rnd = (HamsterRandomClass *)_7hamster_g_aSingletons[ESingletonType_LifeSystemRandom];
		int32 r = (int32)fuz_inline::hamster_uint32(*rnd);
		m_iTintValue = r % 0xf;
	}
	if (m_iTintValue < -1) m_iTintValue = -1;
	getLifeInstanceManager().AskForInstance(CAutoPtr_ILifeActor_int_{static_cast<ILifeActor *>(this)}, (m_iFlags & 1) != 0);
	m_spoolingPosition.m_Vector.v[0] = AP_F4(m_initialMatrix.m_Matrix.col[3])[0];
	m_spoolingPosition.m_Vector.v[1] = AP_F4(m_initialMatrix.m_Matrix.col[3])[2];
	if ((m_iFlags & 0x100000) != 0) {
		spoolMgr()->GetEntityPosition(SpooledPackageType_Missions, (SpooledEntryID)m_pOwner.m_pPointer->m_dataObjects.m_fingerprint.m_eventID, m_spoolingPosition);
	}
	if ((m_iFlags & 0x2000000) == 0) {
		spoolMgr()->RequestEntity(SpooledPackageType_Vehicles, (SpooledEntryID)(uint16)m_vehicleType, &m_spoolingPosition, ESpoolPriority_Required);
		m_bSpoolRequested = true;
	} else {
		m_bSpoolRequested = false;
	}
	m_piVehicleInstance.m_pPointer = nullptr;
	m_initialGameStepIndex = (unsigned int)((CGameTime *)_7hamster_g_aSingletons[ESingletonType_Time])->m_nGameFrame;
	float zero4[4] = {0.0f, 0.0f, 0.0f, 0.0f};
	memcpy(&m_positionChangePerGameStep, zero4, 16);
	memcpy(&m_initialPosition, &AP_F4(m_initialMatrix.m_Matrix.col[3])[0], 16);
	m_orientation = MAq::construct(m_initialMatrix);
	memcpy(&m_pPositionAtStart, &m_initialPosition, 16);
	return CAutoPtr_ILifeActor_int_{static_cast<ILifeActor *>(this)};
}

// 0x1946a8 CLifeActor_Vehicle::OverrideVehicleStartPoint
void CLifeActor_Vehicle::OverrideVehicleStartPoint(MAv4ref position) {
	float *col3 = AP_F4(m_initialMatrix.m_Matrix.col[3]);
	if (!m_bSpoolRequested) {
		memcpy(col3, &position, 16);
		m_spoolingPosition.m_Vector.v[0] = AP_F4(position.m_Vector)[0];
		m_spoolingPosition.m_Vector.v[1] = AP_F4(position.m_Vector)[2];
	} else {
		spoolMgr()->ReleaseEntity(SpooledPackageType_Vehicles, (SpooledEntryID)(uint16)m_vehicleType, &m_spoolingPosition, ESpoolPriority_Required);
		memcpy(col3, &position, 16);
		m_spoolingPosition.m_Vector.v[0] = AP_F4(position.m_Vector)[0];
		m_spoolingPosition.m_Vector.v[1] = AP_F4(position.m_Vector)[2];
		spoolMgr()->RequestEntity(SpooledPackageType_Vehicles, (SpooledEntryID)(uint16)m_vehicleType, &m_spoolingPosition, ESpoolPriority_Required);
		ILifeInstance_Vehicle *inst = m_piVehicleInstance.m_pPointer;
		if (inst != nullptr) {
			MAv2 spoolPos = m_spoolingPosition;
			inst->UpdateSpoolingPosition(spoolPos);
		}
	}
}

// 0x1947c8 CLifeActor_Vehicle::CreateInstance
struct CAutoPtr_ISpoolableMissionObject_int_ CLifeActor_Vehicle::CreateInstance() {
	// the factory returns the ILifeInstance subobject (PS2: instance + 4; the downcast is null-safe, asm movn)
	ILifeInstance_Vehicle *inst = static_cast<ILifeInstance_Vehicle *>((ILifeInstance *)hamster__CreateObject(EFactoryType_LifeInstance_Vehicle));
	hamster__GetFactoryName(EFactoryType_LifeInstance_Vehicle);
	m_piVehicleInstance.m_pPointer = inst;
	if (m_bSpoolRequested) {
		inst->SetResourceRequested();
	}
	inst = m_piVehicleInstance.m_pPointer;
	if (inst == nullptr) {
		return CAutoPtr_ISpoolableMissionObject_int_{nullptr};
	}
	inst->SetOwnerLifeEventID(m_pOwner.m_pPointer->GetLifeEventID());
	inst->SetCreationDataForCreate(nullptr, 0);
	MAv2 spoolPos = m_spoolingPosition;
	inst->Initialise(m_initialMatrix, (uint32)(uint16)m_vehicleType, (unsigned int)((CGameTime *)_7hamster_g_aSingletons[ESingletonType_Time])->m_nGameFrame, m_initialPosition, m_positionChangePerGameStep, m_orientation, m_fInitialSpeed, spoolPos);
	inst->SetISoftness(m_fISoftness);
	inst->SetESoftness(m_fESoftness);
	inst->SetBulletSoftness(m_fBSoftness);
	inst->SetIFragility(m_fIFragility);
	inst->SetTintValue(m_iTintValue);
	inst->SetInvincibleTyres(false);
	inst->SetSmashStuff(m_bCanSmashStuff);
	inst->SetPhysicsPriority(m_bCanSmashStuff ? eVehicleControlAIPhysicsActor : eVehicleControlCivAIBeached);
	inst->SetUID(m_UID);
	inst->SetDoesExplode(((m_iFlags >> 0x15) & 1) == 0);
	inst->CreateDamaged(((m_iFlags >> 0x12) & 1) != 0);
	if (m_fInitialFelony != 0.0f) {
		inst->SetFelony(m_fInitialFelony, E_PATROLCARTYPE_COP);
	}
	if ((m_iFlags & 1) != 0) {
		this->Create();
	}
	return CAutoPtr_ISpoolableMissionObject_int_{static_cast<ISpoolableMissionObject *>(m_piVehicleInstance.m_pPointer)};
}

// 0x194ab0 CLifeActor_Vehicle::Create
bool CLifeActor_Vehicle::Create() {
	if (!m_bSpoolRequested) {
		spoolMgr()->RequestEntity(SpooledPackageType_Vehicles, (SpooledEntryID)(uint16)m_vehicleType, &m_spoolingPosition, ESpoolPriority_Required);
		if (m_piVehicleInstance.m_pPointer != nullptr) {
			m_piVehicleInstance.m_pPointer->SetResourceRequested();
		}
		m_bSpoolRequested = true;
	}
	ILifeInstance_Vehicle *inst = m_piVehicleInstance.m_pPointer;
	if (inst != nullptr) {
		inst->SetUID(m_UID);
		static_cast<ISpoolableMissionObject *>(m_piVehicleInstance.m_pPointer)->Create();
		m_piVehicleInstance.m_pPointer->SetStealable(((m_iFlags >> 16) & 1) == 0);
		m_pOwner.m_pPointer->m_debug.AddActorLogMessage(m_UID, (char *)"Vehicle", (char *)"Enable");
	}
	return m_piVehicleInstance.m_pPointer != nullptr;
}

// 0x194bb0 CLifeActor_Vehicle::CreateAtSafePositionNearPoint
bool CLifeActor_Vehicle::CreateAtSafePositionNearPoint(struct MAv4 point, float heading) {
	if (!m_bSpoolRequested) {
		MAv2 tempForReferenceIntoSpoolHandler;
		tempForReferenceIntoSpoolHandler.m_Vector.v[0] = AP_F4(point.m_Vector)[0];
		tempForReferenceIntoSpoolHandler.m_Vector.v[1] = AP_F4(point.m_Vector)[2];
		spoolMgr()->RequestEntity(SpooledPackageType_Vehicles, (SpooledEntryID)(uint16)m_vehicleType, &tempForReferenceIntoSpoolHandler, ESpoolPriority_Required);
		if (m_piVehicleInstance.m_pPointer != nullptr) {
			m_piVehicleInstance.m_pPointer->SetResourceRequested();
		}
		m_bSpoolRequested = true;
	}
	if (m_piVehicleInstance.m_pPointer != nullptr) {
		m_piVehicleInstance.m_pPointer->SetUID(m_UID);
		m_piVehicleInstance.m_pPointer->CreateAtSafePositionNearPoint(point, heading);
		static_cast<ISpoolableMissionObject *>(m_piVehicleInstance.m_pPointer)->Create();
		m_piVehicleInstance.m_pPointer->SetStealable(((m_iFlags >> 16) & 1) == 0);
		m_pOwner.m_pPointer->m_debug.AddActorLogMessage(m_UID, (char *)"Vehicle", (char *)"Enable");
	}
	return m_piVehicleInstance.m_pPointer != nullptr;
}

// 0x194cf8 CLifeActor_Vehicle::Delete
void CLifeActor_Vehicle::Delete() {
	ILifeInstance_Vehicle *inst = m_piVehicleInstance.m_pPointer;
	if (inst == nullptr) return;
	static_cast<ISpoolableMissionObject *>(inst)->Delete();
	if ((m_iFlags & 0x2000000) != 0) {
		if (m_bSpoolRequested) {
			spoolMgr()->ReleaseEntity(SpooledPackageType_Vehicles, (SpooledEntryID)(uint16)m_vehicleType, &m_spoolingPosition, ESpoolPriority_Required);
			if (m_piVehicleInstance.m_pPointer != nullptr) {
				m_piVehicleInstance.m_pPointer->SetResourceUnrequested();
			}
			m_bSpoolRequested = false;
		}
	}
	m_pOwner.m_pPointer->m_debug.AddActorLogMessage(m_UID, (char *)"Vehicle", (char *)"Disable");
}

// 0x194db8 CLifeActor_Vehicle::QueryInterface
struct CAutoPtr_IQueryActorInterface_int_ CLifeActor_Vehicle::QueryInterface(EActorInterface eInterface) {
	ILifeInstance_Vehicle *inst = m_piVehicleInstance.m_pPointer;
	IQueryActorInterface *result = nullptr;
	if (eInterface == EActorInterface_Atom) {
		if (inst != nullptr) result = (IQueryActorInterface *)static_cast<ILifeAtom_HasCreationData *>(inst);
	} else {
		result = vehicleQuery(inst, eInterface);
	}
	return CAutoPtr_IQueryActorInterface_int_{(decltype(CAutoPtr_IQueryActorInterface_int_::m_pPointer))result};
}

// 0x194e78 CLifeActor_Vehicle::QueryInterface
struct CAutoPtr_const_IQueryActorInterface_int_ CLifeActor_Vehicle::QueryInterface__c(EActorInterface eInterface) {
	ILifeInstance_Vehicle *inst = m_piVehicleInstance.m_pPointer;
	IQueryActorInterface *result = nullptr;
	if (eInterface == EActorInterface_Atom) {
		if (inst != nullptr) result = (IQueryActorInterface *)static_cast<ILifeAtom_HasCreationData *>(inst);
	} else {
		result = vehicleQuery(inst, eInterface);
	}
	return CAutoPtr_const_IQueryActorInterface_int_{(decltype(CAutoPtr_const_IQueryActorInterface_int_::m_pPointer))result};
}

// 0x194f38 CLifeActor_Vehicle::matrix
struct MAm4 CLifeActor_Vehicle::matrix(unsigned int gameStepIndex) {
	ILifeInstance_Vehicle *inst = m_piVehicleInstance.m_pPointer;
	if (inst != nullptr) {
		return inst->matrix(gameStepIndex);
	}
	MAq theOrientation;
	memcpy(&theOrientation, &m_orientation, 16);
	MAv3 v;
	float vf[4] = {AP_F4(m_initialPosition.m_Vector)[0], AP_F4(m_initialPosition.m_Vector)[1], AP_F4(m_initialPosition.m_Vector)[2], 0.0f};
	memcpy(&v, vf, 16);
	MAm4 result;
	result.initFromQandV3(theOrientation, v);
	return result;
}

// 0x194ff8 CLifeActor_Vehicle::doorAnimStartVehicleSpacePosition
struct MAv4 CLifeActor_Vehicle::doorAnimStartVehicleSpacePosition(EVehicleDoor vehicleDoor) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  ILifeInstance_Vehicle *pIVar1;
  uint32_t uVar2;
  MAv4 MVar3;
  float afVar4 [4];
  MAv4 MVar7;
  MAv4 MVar6;
  MAv4 MVar5;
  
  pIVar1 = (this->m_piVehicleInstance).m_pPointer;
  if (pIVar1 != (ILifeInstance_Vehicle *)0x0) {
    MVar3 = (pIVar1)->doorAnimStartVehicleSpacePosition(vehicleDoor);
    AP_F4(MVar3.m_Vector)[0] = AP_F4(MVar3.m_Vector)[0];
    AP_F4(MVar3.m_Vector)[1] = AP_F4(MVar3.m_Vector)[1];
    AP_F4(MVar3.m_Vector)[2] = AP_F4(MVar3.m_Vector)[2];
    AP_F4(MVar3.m_Vector)[3] = AP_F4(MVar3.m_Vector)[3];
    return AP_VEC<MAv4>(MVar3.m_Vector);
  }
  switch(vehicleDoor) {
  case EVehicleDoor_FrontLeft:
  case EVehicleDoor_MiddleLeft:
    uVar2 = 0x40000000;
    break;
  case EVehicleDoor_FrontRight:
  case EVehicleDoor_MiddleRight:
    uVar2 = 0x40000000;
    goto LAB_001950e8;
  case EVehicleDoor_SideBackLeft:
  case EVehicleDoor_BackLeft:
    uVar2 = 0xc0000000;
    break;
  case EVehicleDoor_SideBackRight:
  case EVehicleDoor_BackRight:
    uVar2 = 0xc0000000;
LAB_001950e8:
    AP_F4(MVar6.m_Vector)[0] = 1.2f;
    AP_F4(MVar6.m_Vector)[1] = 0.0f;
    AP_F4(MVar6.m_Vector)[2] = BITCAST(float,uVar2);
    AP_F4(MVar6.m_Vector)[3] = 1.0f;
    return AP_VEC<MAv4>(MVar6.m_Vector);
  default:
    { unsigned __int128 ap_v = ((ZEXT816(0x3f80000000000000) << 0x40)); memcpy((void *)&(afVar4), &ap_v, 16); }
    AP_F4(MVar7.m_Vector)[0] = afVar4[0];
    AP_F4(MVar7.m_Vector)[1] = afVar4[1];
    AP_F4(MVar7.m_Vector)[2] = afVar4[2];
    AP_F4(MVar7.m_Vector)[3] = afVar4[3];
    return AP_VEC<MAv4>(MVar7.m_Vector);
  }
  AP_F4(MVar5.m_Vector)[0] = -1.2f;
  AP_F4(MVar5.m_Vector)[1] = 0.0f;
  AP_F4(MVar5.m_Vector)[2] = BITCAST(float,uVar2);
  AP_F4(MVar5.m_Vector)[3] = 1.0f;
  return AP_VEC<MAv4>(MVar5.m_Vector);
}

// 0x195140 CLifeActor_Vehicle::doorAnimStartWorldSpaceHeading
float CLifeActor_Vehicle::doorAnimStartWorldSpaceHeading(unsigned int gameStepIndex, EVehicleDoor vehicleDoor) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAq theOrientation;
	// float heading;
	// unsigned int gameStepIndex;
	// EVehicleDoor vehicleDoor;
  ILifeInstance_Vehicle *pIVar1;
  float fVar2;
  float fVar3;
  MAq theOrientation;
  
  pIVar1 = (this->m_piVehicleInstance).m_pPointer;
  if (pIVar1 == (ILifeInstance_Vehicle *)0x0) {
    AP_F4(theOrientation.m_Quaternion)[0] = AP_F4((this->m_orientation).m_Quaternion)[0];
    AP_F4(theOrientation.m_Quaternion)[1] = AP_F4((this->m_orientation).m_Quaternion)[1];
    AP_F4(theOrientation.m_Quaternion)[2] = AP_F4((this->m_orientation).m_Quaternion)[2];
    AP_F4(theOrientation.m_Quaternion)[3] = AP_F4((this->m_orientation).m_Quaternion)[3];
    fVar2 = AI__quaternionToEulerYaw(theOrientation);
    pIVar1 = (this->m_piVehicleInstance).m_pPointer;
    if (pIVar1 == (ILifeInstance_Vehicle *)0x0) {
      fVar2 = fVar2 + 0.0f;
    }
    else {
      fVar3 = (pIVar1)->doorAnimStartVehicleSpaceHeading(vehicleDoor);
      fVar2 = fVar2 + fVar3;
    }
  }
  else {
    fVar2 = (pIVar1)->doorAnimStartWorldSpaceHeading(gameStepIndex, vehicleDoor);
  }
  return fVar2;
}

// 0x1951e0 CLifeActor_Vehicle::RequestSpooledCharacterAtNewLocation
bool CLifeActor_Vehicle::RequestSpooledCharacterAtNewLocation(struct MAv4 position, float heading) {
	MAv2 twoDimensionalPositionOld = m_spoolingPosition;
	MAv2 twoDimensionalPositionNew;
	twoDimensionalPositionNew.m_Vector.v[0] = AP_F4(position.m_Vector)[0];
	twoDimensionalPositionNew.m_Vector.v[1] = AP_F4(position.m_Vector)[2];
	float zero4[4] = {0.0f, 0.0f, 0.0f, 0.0f};
	memcpy(&m_positionChangePerGameStep, zero4, 16);
	memcpy(&m_initialMatrix.m_Matrix.col[3], &position, 16);
	memcpy(&m_initialPosition, &position, 16);
	memcpy(&m_pPositionAtStart, &position, 16);
	m_orientation = MAq::construct(m_initialMatrix);
	m_spoolingPosition = twoDimensionalPositionNew;
	if (m_bSpoolRequested) {
		spoolMgr()->ReleaseEntity(SpooledPackageType_Vehicles, (SpooledEntryID)(uint16)m_vehicleType, &twoDimensionalPositionOld, ESpoolPriority_Required);
		spoolMgr()->RequestEntity(SpooledPackageType_Vehicles, (SpooledEntryID)(uint16)m_vehicleType, &twoDimensionalPositionNew, ESpoolPriority_Required);
		ILifeInstance_Vehicle *inst = m_piVehicleInstance.m_pPointer;
		if (inst != nullptr) {
			MAv2 spoolPos = m_spoolingPosition;
			inst->UpdateSpoolingPosition(spoolPos);
		}
	}
	return true;
}

// 0x195310 CLifeActor_Vehicle::OverrideVehicleType
void CLifeActor_Vehicle::OverrideVehicleType(int type) {
                    /* end of inlined section */
  if (this->m_bSpoolRequested == false) {
    this->m_vehicleType = type;
  }
  else {
    ((SpoolableResourceManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager]))->ReleaseEntity(SpooledPackageType_Vehicles, (SpooledEntryID)this->m_vehicleType, &this->m_spoolingPosition, ESpoolPriority_Required);
    this->m_vehicleType = type;
    ((SpoolableResourceManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager]))->RequestEntity(SpooledPackageType_Vehicles, (SpooledEntryID)this->m_vehicleType, &this->m_spoolingPosition, ESpoolPriority_Required);
  }
  return;
}

// 0x1953a0 CLifeActor_Vehicle::PHobjectPtr
PHobject *CLifeActor_Vehicle::PHobjectPtr() {
  ILifeInstance_Vehicle *pIVar1;
  PHobject *pPVar2;
  
  pIVar1 = (this->m_piVehicleInstance).m_pPointer;
  if (pIVar1 == nullptr) {
    pPVar2 = nullptr;
  }
  else {
    pPVar2 = (PHobject *)(pIVar1)->GetPhysicsObject();
  }
  return pPVar2;
}

// 0x1953e0 CLifeActor_Vehicle::IVehiclePtr
struct CAutoPtr_IVehicle_int_ CLifeActor_Vehicle::IVehiclePtr() {
  ILifeInstance_Vehicle *pIVar1;
  CAutoPtr_IVehicle_int_ CVar2;
  
  pIVar1 = (this->m_piVehicleInstance).m_pPointer;
  if (pIVar1 == (ILifeInstance_Vehicle *)0x0) {
    CVar2.m_pPointer = (IVehicle *)0x0;
  }
  else {
    CVar2 = (pIVar1)->IVehiclePtr();
  }
  return CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))(CVar2.m_pPointer)};
}

// 0x195418 CLifeActor_Vehicle::GetPosition
struct MAv4 CLifeActor_Vehicle::GetPosition() {
  MAv4 MVar1;
  
  MVar1 = this->position((*(unsigned int *)&((CGameTime *)(_7hamster_g_aSingletons[0x25]))->m_nGameFrame));
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x195440 CLifeActor_Vehicle::position
struct MAv4 CLifeActor_Vehicle::position(unsigned int gameStepIndex) {
  ILifeInstance_Vehicle *pIVar1;
  MAv4 MVar2;
  
  pIVar1 = (this->m_piVehicleInstance).m_pPointer;
  if (pIVar1 == (ILifeInstance_Vehicle *)0x0) {
    MVar2.m_Vector = *&(this->m_initialPosition).m_Vector;
  }
  else {
    MVar2 = (pIVar1)->position(gameStepIndex);
  }
  return AP_VEC<MAv4>(MVar2.m_Vector);
}

// 0x195488 CLifeActor_Vehicle::vehicleSpecificationPtr
struct CAutoPtr_const_IVehicleSpecification_int_ CLifeActor_Vehicle::vehicleSpecificationPtr() {
  ILifeInstance_Vehicle *pIVar1;
  CAutoPtr_const_IVehicleSpecification_int_ CVar2;
  
  pIVar1 = (this->m_piVehicleInstance).m_pPointer;
  if (pIVar1 == (ILifeInstance_Vehicle *)0x0) {
    CVar2.m_pPointer =
         (IVehicleSpecification *)((((CVehicleSpecificationManager_Proper *)(_7hamster_g_aSingletons[0xc1]))->GetVehicleSpecification((tVehicleModelUID)(this->m_vehicleType))).m_pPointer);
  }
  else {
    CVar2 = (pIVar1)->vehicleSpecificationPtr();
  }
  return CAutoPtr_const_IVehicleSpecification_int_{(decltype(CAutoPtr_const_IVehicleSpecification_int_::m_pPointer))(CVar2.m_pPointer)};
}

// 0x1954e0 CLifeActor_Vehicle::handlingInternalPtr
struct CAutoPtr_const_IHandlingInternal_int_ CLifeActor_Vehicle::handlingInternalPtr() {
  ILifeInstance_Vehicle *pIVar1;
  CAutoPtr_const_IHandlingInternal_int_ CVar2;
  
  pIVar1 = (this->m_piVehicleInstance).m_pPointer;
  if (pIVar1 == (ILifeInstance_Vehicle *)0x0) {
    CVar2.m_pPointer = (IHandlingInternal *)0x0;
  }
  else {
    CVar2 = (pIVar1)->handlingInternalPtr();
  }
  return CAutoPtr_const_IHandlingInternal_int_{(decltype(CAutoPtr_const_IHandlingInternal_int_::m_pPointer))(CVar2.m_pPointer)};
}

// 0x195518 CLifeActor_Vehicle::width
float CLifeActor_Vehicle::width() {
  ILifeInstance_Vehicle *pIVar1;
  float fVar2;
  
  pIVar1 = (this->m_piVehicleInstance).m_pPointer;
  if (pIVar1 == nullptr) {
    fVar2 = 2.0f;
  }
  else {
    fVar2 = (pIVar1)->width();
  }
  return fVar2;
}

// 0x195558 CLifeActor_Vehicle::length
float CLifeActor_Vehicle::length() {
  ILifeInstance_Vehicle *pIVar1;
  float fVar2;
  
  pIVar1 = (this->m_piVehicleInstance).m_pPointer;
  if (pIVar1 == nullptr) {
    fVar2 = 5.0f;
  }
  else {
    fVar2 = (pIVar1)->length();
  }
  return fVar2;
}

// 0x195598 CLifeActor_Vehicle::damage
float CLifeActor_Vehicle::damage() {
  ILifeInstance_Vehicle *pIVar1;
  float fVar2;
  
  pIVar1 = (this->m_piVehicleInstance).m_pPointer;
  if (pIVar1 == nullptr) {
    fVar2 = 0.0f;
  }
  else {
    fVar2 = BITCAST(float,(pIVar1)->GetDamage());
  }
  return fVar2;
}

