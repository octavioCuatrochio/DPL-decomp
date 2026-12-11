// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/ActorWatches/Vehicle/LifeNode_VehicleWatch.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ActorWatches/Vehicle/LifeNode_VehicleWatch.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c1d98 CLifeNode_VehicleWatch::OnInitialise
void CLifeNode_VehicleWatch::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// int flags;
  int flags = 0; // PS2 stack slot (a mocked GetFlags leaves it untouched)
  
  (this->m_pPlayersVehicle).m_pPointer = (IVehicle *)0x0;
  (this->m_pVehicleActor).m_pPointer = (ILifeActor *)0x0;
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetFlags((char *)"Flags", flags);
  this->m_bSingleShot = (bool)((byte)flags & 1);
  this->m_bIncludeInitialSuccess = (bool)((byte)(flags >> 2) & 1);
  this->m_bIncludeInitialFailure = (bool)((byte)(flags >> 3) & 1);
  this->m_bUsingPlayersCar = (bool)((byte)(flags >> 4) & 1);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetWireCollection((char *)"pWireCollection", this->m_wireCollection);
  if (this->m_bUsingPlayersCar == false) {
    ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetActor((char *)"Vehicle", this->m_pVehicleActor);
  }
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetEnum((char *)"WatchOver", this->m_iWatchOver)
  ;
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetScalar((char *)"Value", this->m_fValue);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetEnum((char *)"Wheel Type", this->m_wheelType)
  ;
  return;
}

// 0x1c1e90 CLifeNode_VehicleWatch::OnEnable
void CLifeNode_VehicleWatch::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// bool initialStatus;
	// bool on;
  bool bIncludeInitialSuccess;
  char cVar2;
  bool statusCheck;
  ICharacter *playerCharacter;
  CAutoPtr_IVehicle_int_ vehicle;
  
  playerCharacter = ((CLifeSystem *)(_7hamster_g_aSingletons[ESingletonType_LifeSystem]))->GetPlayerCharacter();
  vehicle = (playerCharacter)->GetVehicle();
  (this->m_pPlayersVehicle).m_pPointer = vehicle.m_pPointer;
  statusCheck = this->StatusCheck();
  bIncludeInitialSuccess = this->m_bIncludeInitialSuccess;
  (this->m_stateChanger).m_state = statusCheck;
  (this->m_stateChanger).m_bInitialised = true;
  if (bIncludeInitialSuccess != false) {
    if (!statusCheck) {
      cVar2 = this->m_bIncludeInitialFailure;
      goto LAB_001c1f10;
    }
    wireToFire = eWire_Success;
    if (this->m_bSingleShot != false) {
      enabled = false;
    }
  }
  cVar2 = this->m_bIncludeInitialFailure;
LAB_001c1f10:
  if (((cVar2 != '\0') && (!statusCheck)) && (wireToFire = eWire_Fail, this->m_bSingleShot != false)) {
    enabled = false;
  }
  return;
}

// 0x1c1f50 CLifeNode_VehicleWatch::OnUpdate
int CLifeNode_VehicleWatch::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  bool bVar1;
  bool statusCheck;
  ICharacter *playerCharacter;
  CAutoPtr_IVehicle_int_ vehicle;
  
  if (this->m_bUsingPlayersCar != false) {
    playerCharacter = ((CLifeSystem *)(_7hamster_g_aSingletons[ESingletonType_LifeSystem]))->GetPlayerCharacter();
    vehicle = (playerCharacter)->GetVehicle();
    (this->m_pPlayersVehicle).m_pPointer = vehicle.m_pPointer;
  }
  statusCheck = this->StatusCheck();
  bVar1 = (this->m_stateChanger).m_state;
  (this->m_stateChanger).m_state = statusCheck;
  if (statusCheck != bVar1) {
    if (statusCheck) {
      wireToFire = eWire_Success;
    }
    else {
      wireToFire = eWire_Fail;
    }
    if (this->m_bSingleShot != false) {
      enabled = false;
    }
  }
  return 1;
}

// 0x1c1ff0 CLifeNode_VehicleWatch::StatusCheck
bool CLifeNode_VehicleWatch::StatusCheck() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeInstance_Vehicle_int_ piVehicleInstance;
	// struct CAutoPtr_IVehicle_int_ piVehicle;
	// struct ILifeInstance_Vehicle *result;
	// struct CAutoPtr_ICharacter_int_ pcharacter;
	// tVSCTEntry *pVSCT;
	// struct CAutoPtr_const_IVehicleSpecification_int_ piSpec;
	// struct cVehicleProperties temp;
	// struct sCustomCar dummy;
	// uint32 standardparts;
	// struct sCustomCar *pCustom;
	// float suspense[8];
	// MAreal result;
	// struct MAv3 dummy;
	// MAreal speed;
	// MAreal x;
	ILifeInstance_Vehicle *piVehicleInstance = nullptr;
	ILifeActor *actor = m_pVehicleActor.m_pPointer;
	if (actor != nullptr) {
		IQueryActorInterface *q = actor->QueryInterface(EActorInterface_Atom).m_pPointer;
		if (q != nullptr) {
			piVehicleInstance = static_cast<ILifeInstance_Vehicle *>(static_cast<ILifeAtom_HasCreationData *>(static_cast<ILifeInstance *>(q)));
		}
	}
	IVehicle *pVehicle = nullptr;
	if (m_bUsingPlayersCar == false) {
		if (piVehicleInstance != nullptr) {
			pVehicle = piVehicleInstance->IVehiclePtr().m_pPointer;
		}
	} else {
		pVehicle = m_pPlayersVehicle.m_pPointer;
	}
	if (pVehicle == nullptr) {
		return false;
	}
	CAutoPtr_IVehicle_int_ vehiclePtr;
	vehiclePtr.m_pPointer = pVehicle;
	switch (m_iWatchOver) {
	case 1:
		return m_fValue <= pVehicle->QueryVehicleDamage(true);
	case 2:
		return pVehicle->IsImmobilised();
	case 3: {
		if (!(m_bUsingPlayersCar != false && pVehicle != nullptr)) {
			if (piVehicleInstance == nullptr) {
				return false;
			}
		}
		float speed = static_cast<IMovingObject *>(pVehicle)->GetSpeed();
		return fabsf(speed) * 2.237f < m_fValue;
	}
	case 4: {
		AIFelonySystemFelonyManagerClass *felony = (AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b];
		CAutoPtr_const_IVehicle_int_ constVehicle;
		constVehicle.m_pPointer = pVehicle;
		float level = felony->GetVehicleFelonyLevel(constVehicle, (AIFelonySystemPatrolCarTypeEnum)0);
		return m_fValue < level;
	}
	case 5:
		return this->CheckWheelShot(vehiclePtr);
	case 6:
		return this->CheckWheelDetached(vehiclePtr);
	case 7:
		return pVehicle->QueryVehicleDeathState() == eVDSBlownUp;
	case 8:
		return pVehicle->Hooked();
	case 9: {
		CVSCTManager *vsct = (CVSCTManager *)_7hamster_g_aSingletons[0xc3];
		CVehicleSpecification *spec = (CVehicleSpecification *)pVehicle->GetSpecification().m_pPointer;
		tVSCTEntry *entry = vsct->GetVSCTEntry(spec->CVehicleSpecification::GetVehicleType());
		if (entry != nullptr && (entry->vehicleFlags & 0x80U) != 0) {
			return true;
		}
		spec = (CVehicleSpecification *)pVehicle->GetSpecification().m_pPointer;
		cVehicleProperties props;
		props.cVehicleProperties::SetDefaults();
		sCustomCar dummy;
		dummy.sCustomCar::Reset();
		dummy.sCustomCar::Apply(&props, &spec->m_HandlingMagicVals, false);
		uint32 dummyKitParts = dummy.KitParts;
		sCustomCar *pCustom = pVehicle->GetCustomCarData();
		if (pCustom != nullptr && dummyKitParts != pCustom->KitParts) {
			return true;
		}
		spec = (CVehicleSpecification *)pVehicle->GetSpecification().m_pPointer;
		return ((spec->CVehicleSpecification::GetVehicleType() >> 0xc) & 0xf) != 0;
	}
	case 10: {
		float suspense[8];
		memset(suspense, 0, sizeof(suspense));
		IHandling *handling = pVehicle->GetHandling().m_pPointer;
		handling->GetWheelSuspensionCompressions(suspense);
		if (0.001f <= suspense[0]) return false;
		if (0.001f <= suspense[1]) return false;
		if (0.001f <= suspense[2]) return false;
		return suspense[3] < 0.001f;
	}
	case 0xb: {
		IHandling *handling = pVehicle->GetHandling().m_pPointer;
		OBobject *obj = (OBobject *)static_cast<IHandlingInternal *>(handling)->GetPhysicsObject();
		float *av = phObjectAngularVelocity(obj);
		float sum = av[0] * av[0];
		sum = sum + av[1] * av[1];
		sum = sum + av[2] * av[2];
		return m_fValue <= sqrtf(sum);
	}
	case 0xc: {
		CAutoPtr_ICharacter_int_ pcharacter;
		uint count = pVehicle->GetPassengers(&pcharacter, 1);
		return count == 1;
	}
	default:
		break;
	}
	return false;
}

// 0x1c2498 CLifeNode_VehicleWatch::CheckWheelDetached
bool CLifeNode_VehicleWatch::CheckWheelDetached(struct CAutoPtr_IVehicle_int_ pVehicle) {
	// locals in the PS2 build (incl. inlined callees):
	// bool status;
  bool status;
  eWheelIndex i;
  
  status = false;
  switch(this->m_wheelType) {
  case 1:
    status = ((pVehicle.m_pPointer))->IsWheelDetached(eWheelFL);
    if (!status) {
      return false;
    }
    status = ((pVehicle.m_pPointer))->IsWheelDetached(eWheelFR);
    if (status) {
      status = ((pVehicle.m_pPointer))->IsWheelDetached(eWheelBL);
      if (status) {
        status = ((pVehicle.m_pPointer))->IsWheelDetached(eWheelBR);
        return status;
      }
      return false;
    }
    return false;
  case 2:
    status = ((pVehicle.m_pPointer))->IsWheelDetached(eWheelFL);
    if ((((status) || (status = ((pVehicle.m_pPointer))->IsWheelDetached(eWheelFR), status)) || (status = ((pVehicle.m_pPointer))->IsWheelDetached(eWheelBL), status)) || (status = ((pVehicle.m_pPointer))->IsWheelDetached(eWheelBR), status)) {
      return true;
    }
    return false;
  case 3:
    i = eWheelFL;
    break;
  case 4:
    i = eWheelFR;
    break;
  case 5:
    i = eWheelBL;
    break;
  case 6:
    i = eWheelBR;
    break;
  default:
    goto switchD_001c24d4_default;
  }
  status = ((pVehicle.m_pPointer))->IsWheelDetached(i);
switchD_001c24d4_default:
  return status;
}

// 0x1c2640 CLifeNode_VehicleWatch::CheckWheelShot
bool CLifeNode_VehicleWatch::CheckWheelShot(struct CAutoPtr_IVehicle_int_ pVehicle) {
	// locals in the PS2 build (incl. inlined callees):
	// bool status;
  bool status;
  eWheelIndex i;
  
  status = false;
  switch(this->m_wheelType) {
  case 1:
    status = ((pVehicle.m_pPointer))->IsWheelShot(eWheelFL);
    if (!status) {
      return false;
    }
    status = ((pVehicle.m_pPointer))->IsWheelShot(eWheelFR);
    if (status) {
      status = ((pVehicle.m_pPointer))->IsWheelShot(eWheelBL);
      if (status) {
        status = ((pVehicle.m_pPointer))->IsWheelShot(eWheelBR);
        return status;
      }
      return false;
    }
    return false;
  case 2:
    status = ((pVehicle.m_pPointer))->IsWheelShot(eWheelFL);
    if ((((status) || (status = ((pVehicle.m_pPointer))->IsWheelShot(eWheelFR), status)) || (status = ((pVehicle.m_pPointer))->IsWheelShot(eWheelBL), status)) || (status = ((pVehicle.m_pPointer))->IsWheelShot(eWheelBR), status)) {
      return true;
    }
    return false;
  case 3:
    i = eWheelFL;
    break;
  case 4:
    i = eWheelFR;
    break;
  case 5:
    i = eWheelBL;
    break;
  case 6:
    i = eWheelBR;
    break;
  default:
    goto switchD_001c267c_default;
  }
  status = ((pVehicle.m_pPointer))->IsWheelShot(i)
  ;
switchD_001c267c_default:
  return status;
}

// 0x1c2828 CLifeNode_VehicleWatch::OnDisable
void CLifeNode_VehicleWatch::OnDisable() {
  return;
}

