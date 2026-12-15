// STATUS: PORTED untested: 0x19ce38(PS2 crashes: null LifePlayer factory result; hand-reviewed x2)
// bucket: manual   PS2 file: Projects/Driver4/Life/Instances/CLifeInstance_Character.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Instances/CLifeInstance_Character.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x19bf80 CLifeInstance_Character::State::SetState
void CLifeInstance_Character__State::SetState(struct CAutoPtr_CLifeInstance_Character_int_ pMICharacter) {
	// Hand-written from the asm (0x19bf80). (The felony levels are pushed twice when the character is
	// in the felony manager, as on the PS2.)
	CLifeInstance_Character *p = pMICharacter.m_pPointer;
	if (p == nullptr) {
		return;
	}
	p->DoNotUseIdleAnims(this->m_bDoNotUseIdleAnims);
	if (this->m_bAddToFelonyManager) {
		p->AddToFelonyManager();
		p->SetFelony(this->m_fFelony, (AIFelonySystemPatrolCarTypeEnum)0);
		p->SetFelony(this->m_fGoonFelony, (AIFelonySystemPatrolCarTypeEnum)1);
	} else {
		p->RemoveFromFelonyManager();
	}
	p->SetArmour(this->m_fVulnerability);
	p->SetFelony(this->m_fFelony, (AIFelonySystemPatrolCarTypeEnum)0);
	p->SetFelony(this->m_fGoonFelony, (AIFelonySystemPatrolCarTypeEnum)1);
}

// 0x19c0a0 CLifeInstance_Character::State::SaveState
void CLifeInstance_Character__State::SaveState(struct CAutoPtr_CLifeInstance_Character_int_ pMICharacter) {
	// Hand-written from the asm (0x19c0a0).
	CLifeInstance_Character *p = pMICharacter.m_pPointer;
	if (p == nullptr) {
		return;
	}
	this->m_fVulnerability = p->GetArmour();
	this->m_fFelony = p->GetFelony((AIFelonySystemPatrolCarTypeEnum)0);
	this->m_fGoonFelony = p->GetFelony((AIFelonySystemPatrolCarTypeEnum)1);
	this->m_position = p->GetPosition();
	this->m_matrix = p->GetMatrix();
}

// 0x19c178 CLifeInstance_Character::CLifeInstance_Character
// The PS2 inlines CWeapon's constructor with other arguments (stores + one CWeapon::Initialise below); letting C++
// run the real CWeapon() first would call IWeaponsStore::weaponData and CWeapon::Initialise an extra time.
// Copy-construct m_weapon from raw bytes instead: that only sets the vtable (every field is written below).
alignas(CWeapon) static unsigned char s_instWeaponRaw[sizeof(CWeapon)];
CLifeInstance_Character::CLifeInstance_Character() : m_weapon(reinterpret_cast<const CWeapon &>(s_instWeaponRaw)) {
	// Hand-written from the asm (0x19c178). The base ILifeInstance_Character() and the vtables come from C++;
	// the inlined CWeapon() and HamsterRandomClass::asInt32 stay inline.
	this->m_State.m_fFelony = 0.0f;
	this->m_ePlayerNumber = (EPlayer)0xefcdab0;
	this->m_requestPosition.m_Vector.v[0] = 0.0f;   // sd $zero: both lanes
	this->m_requestPosition.m_Vector.v[1] = 0.0f;
	AP_SET4(this->m_positionChangePerGameStep.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	this->m_constrainPositionChange = true;
	this->m_State.m_fVulnerability = 1.0f;
	AP_SET4(this->m_initialPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	this->m_initialHeading = 0.0f;
	this->m_headingChangePerGameStep = 0.0f;
	this->m_State.m_fGoonFelony = 0.0f;
	this->m_State.m_bAddToFelonyManager = false;
	this->m_State.m_bDoNotUseIdleAnims = false;
	this->m_initialGameStepIndex = 0;
	this->m_crouch = false;
	this->m_cowerIfCrouched = false;
	this->m_strafeAndWeaponDrawn = false;
	IWeaponsStore *store = (IWeaponsStore *)_7hamster_g_aSingletons[ESingletonType_WeaponsStore];
	ECCMEra era = ((CCharacterCategoryManager *)_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager])->GetEra();
	struct WeaponData *weaponDataPtr = &store->weaponData(era != ECCMEra_Now ? (EWeapons)1 : (EWeapons)8);  // vtable[9]
	this->m_weapon.m_bInfiniteClips = true;            // inlined CWeapon(weaponDataPtr)
	this->m_weapon.m_totalAmmo = 0;
	this->m_weapon.m_ammo = 0;
	this->m_weapon.m_fireCounter = 0;
	this->m_weapon.m_accuracyCounter = 0;
	this->m_weapon.m_weaponData = weaponDataPtr;
	this->m_weapon.CWeapon::Initialise(weaponDataPtr, 999, true, 0);
	AP_SET4(this->m_targetPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	this->m_inaccuracy = 0.0f;
	this->m_health = 1.0f;
	this->m_shootIfWeaponDrawn = false;
	this->m_melee = false;
	this->m_weaponDrawn = false;
	this->m_vehiclePtr.m_pPointer = nullptr;
	this->m_vehicleDoor = EVehicleDoor_FrontLeft;
	this->m_syncVehicleInfoPlayerActorPtr.m_pPointer = nullptr;
	this->m_arrested = false;
	this->m_hamsterRandom.seed(0x1e22b);
	HamsterRandomClass &rnd = this->m_hamsterRandom;   // inlined asInt32
	int index = rnd.m_index != 0 ? rnd.m_index - 1 : 16;
	rnd.m_index = index;
	rnd.m_state[index] += rnd.m_state[(index + 5) % 17];
	int32 r = rnd.m_state[rnd.m_index];
	AP_SET4(this->m_stuckDirectionUnit.m_Vector, 0.0f, 0.0f, 1.0f, 0.0f);
	this->m_eCreationMethod = ECreationMethod_UseSpoolHandler;
	this->m_possiblyStuckStepCount = 0;
	this->m_stuckStepCount = 0;
	this->m_numberOfStepsUntilAngrySound = (uint32_t)r % 300u + 300u;   // divu
}

// 0x19c450 CLifeInstance_Character::~CLifeInstance_Character
CLifeInstance_Character::~CLifeInstance_Character() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeInstance_Character *pToCopy;
	// struct CLifeInstance_Character *from;
	// struct CLifeInstance_Character *p;
  CAutoPtr_ILifeEntity_int_ entity;

  if (this->m_bOwned == false) {
    ((SpoolableResourceManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager]))->ReleaseEntity(SpooledPackageType_CharacterSkins, this->m_skin, &this->m_requestPosition, ESpoolPriority_Required);
  }
  entity.m_pPointer = nullptr;
  if (this != nullptr) {
    entity.m_pPointer = (ILifeEntity *)this;
  }
  ((CLifeEntityManager *)(_7hamster_g_aSingletons[ESingletonType_LifeEntityManager]))->UnregisterUpdate(entity);
  this->Delete();

  return;
}

// 0x19c5a0 CLifeInstance_Character::Create
bool CLifeInstance_Character::Create() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeInstance_Character *p;
	// struct CLifeInstance_Character *pToCopy;
	// struct CLifeInstance_Character *from;
	// struct ISpoolableMissionObject *from;
  CAutoPtr_ISpoolableMissionObject_int_ piDependee;
  bool bEnableSpooling;
  CLifeInstance_Character *pCVar1;
  CAutoPtr_const_IMovingObject_int_ piMovingObject;
  
  if (this->m_bCreated == false) {
    this->m_bCreated = true;
    if (this->m_eCreationMethod != ECreationMethod_ForceOnFoot) {
      this->m_eCreationMethod = ECreationMethod_ExportedCreationData;
    }
    piDependee.m_pPointer = (ISpoolableMissionObject *)(this->m_vehiclePtr).m_pPointer;
    bEnableSpooling = this->m_ePlayerNumber == 0xefcdab0;
    pCVar1 = (CLifeInstance_Character *)0x0;
    if (bEnableSpooling) {
      pCVar1 = this;
    }
    piMovingObject.m_pPointer = (IMovingObject *)0x0;
    if (pCVar1 != (CLifeInstance_Character *)0x0) {
      piMovingObject.m_pPointer = (IMovingObject *)pCVar1;
    }
    if (piDependee.m_pPointer == (ISpoolableMissionObject *)0x0) {
      ((CSpoolableMissionObject *)(&this->m_SpoolHandler))->CSpoolableMissionObject::Initialise(CAutoPtr_ISpoolableMissionObject_int_{(decltype(CAutoPtr_ISpoolableMissionObject_int_::m_pPointer))(this)}, piMovingObject, AP_VEC<MAv4ref>(*&(this->m_v4LastKnownPosition).m_Vector), 0.0f);
    }
    else {
      ((CSpoolableMissionObject *)(&this->m_SpoolHandler))->CSpoolableMissionObject::Initialise(CAutoPtr_ISpoolableMissionObject_int_{(decltype(CAutoPtr_ISpoolableMissionObject_int_::m_pPointer))(this)}, piMovingObject, piDependee, CAutoPtr_IVirtualObject_int_{(decltype(CAutoPtr_IVirtualObject_int_::m_pPointer))(0x0)}, bEnableSpooling);
    }
    this->m_bCreated = true;
  }
  return true;
}

// 0x19c650 CLifeInstance_Character::GetPosition
struct MAv4 CLifeInstance_Character::GetPosition(EGetPositionFeature eFeature) {
	// Hand-written from the asm (0x19c650). Feature 2 (head) is 0.45 above the position.
	MAv4 p;
	CCharacter *c = this->m_piCharacter.m_pPointer;
	if (c != nullptr) {
		p = c->GetPosition();
	} else {
		MAm4 m = this->m_SpoolHandler.GetMatrix();
		p.m_Vector = m.m_Matrix.col[3];
	}
	if ((int)eFeature == 2) {
		AP_F4(p.m_Vector)[1] = AP_F4(p.m_Vector)[1] + 0.45f;
	}
	return p;
}

// 0x19c6e0 CLifeInstance_Character::GetHeadingVector
struct MAv4 CLifeInstance_Character::GetHeadingVector() {
	// Hand-written from the asm (0x19c6e0). Without a character, CSpoolableMissionObject::
	// GetHeadingVector is inlined: the override moving object, else (sin h, 0, cos h, 0) of the last
	// known heading (VU0 table sine/cosine).
	CCharacter *c = this->m_piCharacter.m_pPointer;
	if (c != nullptr) {
		return c->GetMovingObject().m_pPointer->GetHeadingVector();
	}
	SDependentObjectReference r = this->m_SpoolHandler.m_ref;
	SPositionalStuff &ps = r.list->m_positional;
	if (ps.piOverrideMovingObject != nullptr) {
		return ps.piOverrideMovingObject->GetHeadingVector();
	}
	float h = ps.fLastKnownHeading;
	MAv4 v;
	float *f = AP_F4(v.m_Vector);
	f[0] = vu0_sin(h);
	f[1] = 0.0f;
	f[2] = vu0_cos(h);
	f[3] = 0.0f;
	return v;
}

// 0x19c798 CLifeInstance_Character::GetVelocity
struct MAv4 CLifeInstance_Character::GetVelocity() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SDependentObjectReference r;
	// uint128_t t2;
	// uint128_t t1;
  CCharacter *pCVar1;
  IMovingObject *pIVar2;
  CAutoPtr_const_IMovingObject_int_ CVar3;
  MAv4 MVar4;
  SDependentObjectReference r;
  
  pCVar1 = (this->m_piCharacter).m_pPointer;
  if (pCVar1 == (CCharacter *)0x0) {
    r.list = (this->m_SpoolHandler).m_ref.list;
    pIVar2 = ((r.list)->m_positional).piOverrideMovingObject;
    if (pIVar2 == (IMovingObject *)0x0) {
      { unsigned __int128 ap_v = (ZEXT816(0)); memcpy((void *)&(MVar4.m_Vector), &ap_v, 16); }
    }
    else {
      MVar4 = (pIVar2)->GetVelocity();
    }
  }
  else {
    CVar3 = (pCVar1)->GetMovingObject();
    MVar4 = ((CVar3.m_pPointer))->GetVelocity();
  }
  return AP_VEC<MAv4>(MVar4.m_Vector);
}

// 0x19c830 CLifeInstance_Character::GetSpeed
MAreal CLifeInstance_Character::GetSpeed() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SDependentObjectReference r;
  CCharacter *pCVar1;
  IMovingObject *pIVar2;
  CAutoPtr_const_IMovingObject_int_ movingObject;
  MAreal MVar4;
  SDependentObjectReference r;
  
  pCVar1 = (this->m_piCharacter).m_pPointer;
  if (pCVar1 == nullptr) {
    r.list = (this->m_SpoolHandler).m_ref.list;
    pIVar2 = ((r.list)->m_positional).piOverrideMovingObject;
    if (pIVar2 == nullptr) {
      MVar4 = 0.0f;
    }
    else {
      MVar4 = (pIVar2)->GetSpeed();
    }
  }
  else {
    movingObject = (pCVar1)->GetMovingObject();
    MVar4 = ((movingObject.m_pPointer))->GetSpeed();
  }
  return MVar4;
}

// 0x19c8c0 CLifeInstance_Character::movingObjectWidth
float CLifeInstance_Character::movingObjectWidth() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SDependentObjectReference r;
  CCharacter *pCVar1;
  IMovingObject *pIVar2;
  CAutoPtr_const_IMovingObject_int_ movingObject;
  float fVar4;
  SDependentObjectReference r;
  
  pCVar1 = (this->m_piCharacter).m_pPointer;
  if (pCVar1 == nullptr) {
    r.list = (this->m_SpoolHandler).m_ref.list;
    pIVar2 = ((r.list)->m_positional).piOverrideMovingObject;
    if (pIVar2 == nullptr) {
      fVar4 = 0.0f;
    }
    else {
      fVar4 = (pIVar2)->movingObjectWidth();
    }
  }
  else {
    movingObject = (pCVar1)->GetMovingObject();
    fVar4 = ((movingObject.m_pPointer))->movingObjectWidth();
  }
  return fVar4;
}

// 0x19c950 CLifeInstance_Character::movingObjectLength
float CLifeInstance_Character::movingObjectLength() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SDependentObjectReference r;
  CCharacter *pCVar1;
  IMovingObject *pIVar2;
  CAutoPtr_const_IMovingObject_int_ movingObject;
  float fVar4;
  SDependentObjectReference r;
  
  pCVar1 = (this->m_piCharacter).m_pPointer;
  if (pCVar1 == nullptr) {
    r.list = (this->m_SpoolHandler).m_ref.list;
    pIVar2 = ((r.list)->m_positional).piOverrideMovingObject;
    if (pIVar2 == nullptr) {
      fVar4 = 0.0f;
    }
    else {
      fVar4 = (pIVar2)->movingObjectLength();
    }
  }
  else {
    movingObject = (pCVar1)->GetMovingObject();
    fVar4 = ((movingObject.m_pPointer))->movingObjectLength();
  }
  return fVar4;
}

// 0x19c9e0 CLifeInstance_Character::movingObjectHeight
float CLifeInstance_Character::movingObjectHeight() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SDependentObjectReference r;
  CCharacter *pCVar1;
  IMovingObject *pIVar2;
  CAutoPtr_const_IMovingObject_int_ movingObject;
  float fVar4;
  SDependentObjectReference r;
  
  pCVar1 = (this->m_piCharacter).m_pPointer;
  if (pCVar1 == nullptr) {
    r.list = (this->m_SpoolHandler).m_ref.list;
    pIVar2 = ((r.list)->m_positional).piOverrideMovingObject;
    if (pIVar2 == nullptr) {
      fVar4 = 0.0f;
    }
    else {
      fVar4 = (pIVar2)->movingObjectHeight();
    }
  }
  else {
    movingObject = (pCVar1)->GetMovingObject();
    fVar4 = ((movingObject.m_pPointer))->movingObjectHeight();
  }
  return fVar4;
}

// 0x19ca70 CLifeInstance_Character::Notify
void CLifeInstance_Character::Notify(ENotification eNotification, EDetails unused1, struct CAutoPtr_ICharacter_int_ characterPtr, EVehicleDoor unused3) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IVehicle_int_ piVehicle;
	// struct CAutoPtr_ILifeInstance_Vehicle_int_ piVehicleInstance;
	// tVehicleModelUID vehicleModelUID;
	// struct CAutoPtr_IVehicle_int_ vehiclePtr;
	// LifeAcquirableVehicleManagerAutoPtrClass missionvehman;
	// Hand-written from the asm (0x19ca70). 0: started getting in; 4: in the vehicle; 5: out of it.
	const EPlayer kNoPlayer = (EPlayer)0xefcdab0;
	int notification = (int)eNotification;
	if (notification == 0) {
		CAutoPtr_IVehicle_int_ entering = this->m_piCharacter.m_pPointer->GetEnteringVehicle();   // vtable[72]
		IVehicle *vehicle = entering.m_pPointer;
		ILifeInstance_Vehicle *instance = nullptr;
		if (vehicle != nullptr) {
			instance = lifeSystemSearch__FindVehicleInstanceFromVehiclePtr(CAutoPtr_const_IVehicle_int_{vehicle}).m_pPointer;
		}
		if (this->m_ePlayerNumber != kNoPlayer) {
			tVehicleModelUID type = ((CVehicleSpecification *)vehicle->GetSpecification().m_pPointer)->GetVehicleType();
			getLifeInstanceManager().InformPlayerEnteringVehicle(type);
			if (instance == nullptr && vehicle != nullptr &&
				vehicle != getLifeInstanceManager().GetSoftSaveVehicle().m_pPointer) {
				lifeAcquirableVehicleManagerGetSingleton()->lifeAcquirableVehicleManagerAddVehicle(
					CAutoPtr_IVehicle_int_{vehicle}, CAutoPtr_ILifeInstance_Vehicle_int_{nullptr});   // vtable[11]
				vehicleAcquisitionGetSingleton()->acquirableVehicleManagerBorrowVehicle(CAutoPtr_IVehicle_int_{vehicle});  // vtable[7]
			}
		}
	}
	if ((unsigned int)(notification - 4) >= 2u) {
		return;
	}
	if (notification == 4) {
		IVehicle *vehicle = this->m_piCharacter.m_pPointer->GetVehicle().m_pPointer;   // vtable[70]
		ILifeInstance_Vehicle *instance = nullptr;
		if (vehicle != nullptr) {
			instance = lifeSystemSearch__FindVehicleInstanceFromVehiclePtr(CAutoPtr_const_IVehicle_int_{vehicle}).m_pPointer;
		}
		if (instance != nullptr) {
			instance->Touch();   // vtable[16]
			instance->GetSpoolHandler()->SetDependent(&this->m_SpoolHandler);   // vtable[13]
		}
		if (vehicle != nullptr && this->m_ePlayerNumber != kNoPlayer) {
			vehicle->SetEngineTweak(1.0f);     // vtable[58]
			vehicle->SetTractionTweak(1.0f);   // vtable[59]
			IHandling *handling = vehicle->GetHandling().m_pPointer;   // vtable[26]
			static_cast<IHandlingInternal *>(handling)->UseAIOverrideHandling((eCheatSettings)0);
		}
		if (this->m_ePlayerNumber != kNoPlayer) {
			this->m_vehiclePtr.m_pPointer = instance;
			CLifeActor_Character *actor = this->m_syncVehicleInfoPlayerActorPtr.m_pPointer;
			if (actor != nullptr) {
				CAutoPtr_ILifeActor_int_ vehicleActor = lifeSystemSearch__FindActorFromVehicleInstance(
					CAutoPtr_ILifeInstance_Vehicle_int_{instance});
				actor->setActorVehiclePtr(CAutoPtr_CLifeActor_Vehicle_int_{(CLifeActor_Vehicle *)vehicleActor.m_pPointer});
			}
		}
		return;
	}
	// notification == 5
	CAutoPtr_IVehicle_int_ vehiclePtr = this->m_piCharacter.m_pPointer->GetVehicle();
	if (vehiclePtr.m_pPointer == nullptr) {
		vehiclePtr = this->m_piCharacter.m_pPointer->GetEnteringVehicle();
	}
	if (this->m_ePlayerNumber != kNoPlayer) {
		this->m_vehiclePtr.m_pPointer = nullptr;
		if (this->m_syncVehicleInfoPlayerActorPtr.m_pPointer != nullptr) {
			this->m_syncVehicleInfoPlayerActorPtr.m_pPointer->setActorVehiclePtr(CAutoPtr_CLifeActor_Vehicle_int_{nullptr});
		}
		ILifeAcquirableVehicleManager *missionvehman = lifeAcquirableVehicleManagerGetSingleton();
		if (missionvehman->GetMissionVehicle(vehiclePtr).m_pPointer == nullptr &&   // vtable[9]
			vehiclePtr.m_pPointer != getLifeInstanceManager().GetSoftSaveVehicle().m_pPointer) {
			vehicleAcquisitionGetSingleton()->acquirableVehicleManagerReturnVehicle(vehiclePtr);   // vtable[8]
			missionvehman->lifeAcquirableVehicleManagerRemoveVehicle(vehiclePtr);   // vtable[12]
		}
	}
	this->m_SpoolHandler.UnsetDependent();
	if (vehiclePtr.m_pPointer != nullptr && this->m_ePlayerNumber != kNoPlayer) {
		tVehicleModelUID type = ((CVehicleSpecification *)vehiclePtr.m_pPointer->GetSpecification().m_pPointer)->GetVehicleType();
		CLifeInstances &instances = getLifeInstanceManager();
		struct MAv4 position = this->GetPosition();   // IGetPosition::GetPosition() of the +0xc base (vtable slot 3)
		instances.InformPlayerExitingVehicle(type, position);
	}
	this->m_eCreationMethod = ECreationMethod_UseSpoolHandler;
}

// 0x19ce38 CLifeInstance_Character::CreatePlayer
void CLifeInstance_Character::CreatePlayer() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
	// struct CLifeInstance_Character *pToCopy;
	// struct CLifeInstance_Character *from;
	// struct CLifeInstance_Character *p;
	// struct ILifeInstance_Character *from;
	// Hand-written from the asm (0x19ce38).
	this->CreateCharacterAndDriver();
	ILifePlayer *player = (ILifePlayer *)hamster__CreateObject(EFactoryType_LifePlayer);
	hamster__GetFactoryName(EFactoryType_LifePlayer);   // result unused (inlined factory cast check)
	this->m_piPlayer.m_pPointer = player;
	player->Initialise(CAutoPtr_ILifeInstance_Character_int_{static_cast<ILifeInstance_Character *>(this)});  // vtable[22]
	SpoolableResourceManager *spool = (SpoolableResourceManager *)_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager];
	if (this->m_vehiclePtr.m_pPointer != nullptr) {
		int vehicleType = this->m_vehiclePtr.m_pPointer->GetVehicleType();   // vtable[31]
		spool->SetEntityPriority(SpooledPackageType_Vehicles, (SpooledEntryID)(vehicleType & 0xffff), ESpoolPriority_Required);
	}
	IFelonyManager *felony = (IFelonyManager *)_7hamster_g_aSingletons[ESingletonType_FelonyManager];
	CAutoPtr_CCharacter_int_ character = this->m_piPlayer.m_pPointer->GetCharacter();   // vtable[17]
	felony->AddFelonySuspect(CAutoPtr_const_CCharacter_int_{character.m_pPointer}, 0.0f, 0.0f, 0, 0, false);  // vtable[13]
}

// 0x19cf28 CLifeInstance_Character::CreateCharacterAndDriver
void CLifeInstance_Character::CreateCharacterAndDriver() {
	// locals in the PS2 build (incl. inlined callees):
	// ePartSubType fxPos;
	// EVehicleDoor seatingDoor;
	// struct MAv4 v4DrivePosition;
	// struct sCosmeticInfo cosmeticInfo;
	// struct CAutoPtr_IWeapon_int_ weaponPtr;
	// uint128_t t2;
	// uint128_t t1;
	// float fHeading;
	// struct SDependentObjectReference r;
	// MAreal x;
	// float result;
	// int128_t vec1;
	// MAreal dummy;
	// Hand-written from the asm (0x19cf28). In a vehicle: seated at its seat's cosmetic part; else on foot at
	// the last known position (the spool handler's, CSpoolableMissionObject::GetPosition/GetHeading inlined),
	// looking 10 units ahead along (sin h, 0, cos h) (VU0 table sine/cosine).
	const EPlayer kNoPlayer = (EPlayer)0xefcdab0;
	CCharacterManager *characters = (CCharacterManager *)_7hamster_g_aSingletons[ESingletonType_CharacterManager];
	this->m_piCharacter.m_pPointer = nullptr;
	if (this->m_vehiclePtr.m_pPointer != nullptr) {
		this->m_vehiclePtr.m_pPointer->Touch();   // vtable[16]
		CAutoPtr_IVehicle_int_ piVehicle = this->m_vehiclePtr.m_pPointer->IVehiclePtr();   // vtable[15]
		if (piVehicle.m_pPointer != nullptr) {
			int subtype = 0;
			EVehicleDoor door = EVehicleDoor_FrontLeft;
			switch (this->m_seatingPosition) {   // jump table 0x432a30
			case 1: subtype = 0xa; door = (EVehicleDoor)0; break;
			case 2: subtype = 0xb; door = (EVehicleDoor)1; break;
			case 3: subtype = 0x2c; door = (EVehicleDoor)2; break;
			case 4: subtype = 0x2d; door = (EVehicleDoor)3; break;
			case 7: subtype = 0x30; door = (EVehicleDoor)6; break;
			case 8: subtype = 0x31; door = (EVehicleDoor)7; break;
			default: break;
			}
			this->m_vehicleDoor = door;
			CVehicleSpecification *spec = (CVehicleSpecification *)piVehicle.m_pPointer->GetSpecification().m_pPointer;
			struct sCosmeticInfo cosmeticInfo;
			AP_SET4(cosmeticInfo.pos.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
			cosmeticInfo.DPID = -1;
			cosmeticInfo.PID = -1;
			cosmeticInfo.ispresent = false;
			spec->GetCosmeticInfo(PT_COSMETIC, (ePartSubType)subtype, cosmeticInfo, 0);
			struct MAv4 v4DrivePosition = cosmeticInfo.pos;
			CAutoPtr_IWeapon_int_ weapon{nullptr};
			if (this->m_ePlayerNumber == kNoPlayer && (this->m_strafeAndWeaponDrawn || this->m_weaponDrawn)) {
				weapon.m_pPointer = &this->m_weapon;
			}
			ECharacterRoles role = this->m_ePlayerNumber != kNoPlayer ? eCharacterRole_Player : eCharacterRole_MissionBased;
			CAutoPtr_ICharacter_int_ c = characters->CreateCharacter(this->m_eCharacterType, piVehicle, v4DrivePosition, role,
				this->m_vehicleDoor, eACond_Sitting, eAState_Default, weapon, eWeaponAnimType_1Handed, this->m_health);
			this->m_piCharacter.m_pPointer = (CCharacter *)c.m_pPointer;
		}
	}
	if (this->m_piCharacter.m_pPointer != nullptr) {
		return;
	}
	MAreal fHeading = this->m_initialHeading;
	if (this->m_eCreationMethod == ECreationMethod_UseSpoolHandler) {
		SPositionalStuff &ps = this->m_SpoolHandler.m_ref.list->m_positional;
		if (ps.piOverrideMovingObject != nullptr) {
			this->m_v4LastKnownPosition = ps.piOverrideMovingObject->GetPosition();   // vtable[3]
		} else {
			this->m_v4LastKnownPosition = ps.v4LastKnownPosition;
		}
		SPositionalStuff &ps2 = this->m_SpoolHandler.m_ref.list->m_positional;
		if (ps2.piOverrideMovingObject != nullptr) {
			fHeading = ps2.piOverrideMovingObject->GetHeading();   // vtable[5]
		} else {
			fHeading = ps2.fLastKnownHeading;
		}
	}
	CAutoPtr_IWeapon_int_ weapon{nullptr};
	if (this->m_ePlayerNumber == kNoPlayer && (this->m_strafeAndWeaponDrawn || this->m_weaponDrawn)) {
		weapon.m_pPointer = &this->m_weapon;
	}
	struct MAv4 velocity;
	AP_SET4(velocity.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	float sinH = vu0_sin(fHeading);
	float cosH = vu0_cos(fHeading);
	struct MAv4 target;
	const float *last = AP_F4(this->m_v4LastKnownPosition.m_Vector);
	AP_SET4(target.m_Vector, last[0] + sinH * 10.0f, last[1] + 0.0f * 10.0f, last[2] + cosH * 10.0f, last[3] + 0.0f * 10.0f);
	ECharacterRoles role = this->m_ePlayerNumber != kNoPlayer ? eCharacterRole_Player : eCharacterRole_MissionBased;
	CAutoPtr_ICharacter_int_ c = characters->CreateCharacter(this->m_eCharacterType, this->m_v4LastKnownPosition, fHeading,
		(EnumAnimCondition)1, role, velocity, this->m_strafeAndWeaponDrawn, weapon, target, this->m_crouch, this->m_health);
	this->m_piCharacter.m_pPointer = (CCharacter *)c.m_pPointer;
}

// 0x19d298 CLifeInstance_Character::CoreCreate
void CLifeInstance_Character::CoreCreate() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeInstance_Character *pToCopy;
	// struct CLifeInstance_Character *from;
	// struct CLifeInstance_Character *p;
	// Hand-written from the asm (0x19d298).
	if (this->m_piCharacter.m_pPointer == nullptr && this->m_eCreationMethod != ECreationMethod_DoNotCreate) {
		for (;;) {   // until a character exists: free a pedestrian slot after each failed attempt
			if (this->m_ePlayerNumber == (EPlayer)0xefcdab0) {
				this->CreateCharacterAndDriver();
			} else {
				this->CreatePlayer();
			}
			if (this->m_piCharacter.m_pPointer == nullptr) {
				((AIPedestrianManager *)_7hamster_g_aSingletons[ESingletonType_AIPedestrianManager])->deleteLeastSignificantPedestrian();
			}
			if (this->m_piCharacter.m_pPointer != nullptr) {
				break;
			}
		}
		this->m_piCharacter.m_pPointer->RegisterObserver(
			CAutoPtr_ICharacterObserver_int_{static_cast<ICharacterObserver *>(this)});
		this->m_State.SetState(CAutoPtr_CLifeInstance_Character_int_{this});
		MovingObjectManagerElementClass element;
		element.m_type = MovingObjectManagerTypeCharacter;
		element.m_ptr.m_pPointer = static_cast<IMovingObject *>(this->m_piCharacter.m_pPointer);
		((MovingObjectManagerClass *)_7hamster_g_aSingletons[ESingletonType_movingObjectManager])->addMovingObject(element);
		if (this->m_ePlayerNumber == (EPlayer)0xefcdab0) {
			((CTargetManager *)_7hamster_g_aSingletons[ESingletonType_TargetManager])->RegisterTargetCharacter(
				CAutoPtr_CLifeInstance_Character_int_{this});
		}
	}
	if (this->m_piCharacter.m_pPointer != nullptr) {
		this->m_piCharacter.m_pPointer->DoNotUseIdleAnims(this->m_State.m_bDoNotUseIdleAnims);
	}
}

// 0x19d3c8 CLifeInstance_Character::CoreDelete
void CLifeInstance_Character::CoreDelete() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeInstance_Character *pToCopy;
	// struct CLifeInstance_Character *from;
	// struct CLifeInstance_Character *p;
	// struct void_hamster__SHamsterDelete d;
	// struct CAutoPtr_const_ICharacter_int_ piToDelete1;
	// struct CCharacter *p;
	// struct ICharacter *from;
	// Hand-written from the asm (0x19d3c8).
	if (this->m_piCharacter.m_pPointer == nullptr) {
		return;
	}
	((CTargetManager *)_7hamster_g_aSingletons[ESingletonType_TargetManager])->UnregisterTargetCharacter(
		CAutoPtr_CLifeInstance_Character_int_{this});
	MovingObjectManagerElementClass element;
	element.m_type = MovingObjectManagerTypeCharacter;
	element.m_ptr.m_pPointer = static_cast<IMovingObject *>(this->m_piCharacter.m_pPointer);
	((MovingObjectManagerClass *)_7hamster_g_aSingletons[ESingletonType_movingObjectManager])->removeMovingObject(element);
	this->m_State.SaveState(CAutoPtr_CLifeInstance_Character_int_{this});
	this->m_v4LastKnownPosition = this->CLifeInstance_Character::GetPosition(EGetPositionFeature_Centre);   // jal: not virtual
	IFelonyManager *felony = (IFelonyManager *)_7hamster_g_aSingletons[ESingletonType_FelonyManager];
	if (felony->GetFelonIndex(CAutoPtr_const_ICharacter_int_{static_cast<ICharacter *>(this->m_piCharacter.m_pPointer)}) != -1) {  // vtable[17]
		felony->RemoveFelonySuspect(CAutoPtr_const_ICharacter_int_{static_cast<ICharacter *>(this->m_piCharacter.m_pPointer)});  // vtable[14]
	}
	if (this->m_ePlayerNumber != (EPlayer)0xefcdab0) {
		void_hamster__SHamsterDelete d = void_hamster__SHamsterDelete();
		d(this->m_piPlayer.m_pPointer);
		this->m_piPlayer.m_pPointer = nullptr;
	}
	this->m_piCharacter.m_pPointer->UnregisterObserver(
		CAutoPtr_ICharacterObserver_int_{static_cast<ICharacterObserver *>(this)});
	IDelete_const_ICharacter_ *characters = (IDelete_const_ICharacter_ *)_7hamster_g_aSingletons[ESingletonType_CharacterManager];
	CAutoPtr_const_ICharacter_int_ piToDelete1{static_cast<ICharacter *>(this->m_piCharacter.m_pPointer)};
	this->m_piCharacter.m_pPointer = nullptr;
	characters->DeleteObject(piToDelete1);   // vtable[2]
	this->m_piCharacter.m_pPointer = nullptr;
}

// 0x19d500 CLifeInstance_Character::GetFelony
float CLifeInstance_Character::GetFelony(AIFelonySystemPatrolCarTypeEnum eFelonyType) {
	// Hand-written from the asm (0x19d500).
	AIFelonySystemFelonyManagerClass *fm = (AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b];
	CCharacter *c = this->m_piCharacter.m_pPointer;
	CAutoPtr_const_ICharacter_int_ ic = {(ICharacter *)c};
	if (c == nullptr || fm->GetFelonIndex(ic) == -1) {
		return 0.0f;
	}
	ic.m_pPointer = (ICharacter *)this->m_piCharacter.m_pPointer;
	if (eFelonyType == 0) {
		return ((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->GetCopFelonyLevel(ic);
	}
	return ((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->GetGoonFelonyLevel(ic);
}

// 0x19d5a8 CLifeInstance_Character::AddToFelonyManager
void CLifeInstance_Character::AddToFelonyManager() {
	// Hand-written from the asm (0x19d5a8).
	AIFelonySystemFelonyManagerClass *fm = (AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b];
	CCharacter *c = this->m_piCharacter.m_pPointer;
	CAutoPtr_const_ICharacter_int_ ic = {(ICharacter *)c};
	if (c != nullptr && fm->GetFelonIndex(ic) == -1) {
		CAutoPtr_const_CCharacter_int_ cc = {this->m_piCharacter.m_pPointer};
		((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->AddFelonySuspect(cc, 0.0f, 0.0f, 0, 0, false);
		ic.m_pPointer = (ICharacter *)this->m_piCharacter.m_pPointer;
		((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->SetFelonyLevel(ic, this->m_State.m_fFelony, (AIFelonySystemPatrolCarTypeEnum)0);
	}
	this->m_State.m_bAddToFelonyManager = true;
}

// 0x19d660 CLifeInstance_Character::RemoveFromFelonyManager
void CLifeInstance_Character::RemoveFromFelonyManager() {
	// Hand-written from the asm (0x19d660).
	AIFelonySystemFelonyManagerClass *fm = (AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b];
	CCharacter *c = this->m_piCharacter.m_pPointer;
	CAutoPtr_const_ICharacter_int_ ic = {(ICharacter *)c};
	if (c != nullptr && fm->GetFelonIndex(ic) != -1) {
		ic.m_pPointer = (ICharacter *)this->m_piCharacter.m_pPointer;
		((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->RemoveFelonySuspect(ic);
	}
	this->m_State.m_bAddToFelonyManager = false;
}

// 0x19d6e0 CLifeInstance_Character::SetFelony
void CLifeInstance_Character::SetFelony(float fFelony, AIFelonySystemPatrolCarTypeEnum eFelonyType) {
	// Hand-written from the asm (0x19d6e0).
	AIFelonySystemFelonyManagerClass *fm = (AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b];
	CCharacter *c = this->m_piCharacter.m_pPointer;
	CAutoPtr_const_ICharacter_int_ ic = {(ICharacter *)c};
	if (c != nullptr && this->m_State.m_bAddToFelonyManager && fm->GetFelonIndex(ic) != -1) {
		ic.m_pPointer = (ICharacter *)this->m_piCharacter.m_pPointer;
		((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->SetFelonyLevel(ic, fFelony, eFelonyType);
	}
	if (eFelonyType != 0) {
		this->m_State.m_fGoonFelony = fFelony;
	} else {
		this->m_State.m_fFelony = fFelony;
	}
}

// 0x19d790 CLifeInstance_Character::AdjustFelony
void CLifeInstance_Character::AdjustFelony(float fAmount, AIFelonySystemPatrolCarTypeEnum eFelonyType) {
	// Hand-written from the asm (0x19d790): the manager gets cop felony + amount; the cached cop
	// felony is adjusted and clamped to [0, 1] whatever eFelonyType is.
	AIFelonySystemFelonyManagerClass *fm = (AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b];
	CCharacter *c = this->m_piCharacter.m_pPointer;
	CAutoPtr_const_ICharacter_int_ ic = {(ICharacter *)c};
	if (c != nullptr && this->m_State.m_bAddToFelonyManager) {
		if (fm->GetFelonIndex(ic) != -1) {
			ic.m_pPointer = (ICharacter *)this->m_piCharacter.m_pPointer;
			float cur = ((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->GetCopFelonyLevel(ic);
			ic.m_pPointer = (ICharacter *)this->m_piCharacter.m_pPointer;
			((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->SetFelonyLevel(ic, cur + fAmount, eFelonyType);
		} else {
			CAutoPtr_const_CCharacter_int_ cc = {this->m_piCharacter.m_pPointer};
			((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->AddFelonySuspect(cc, fAmount, 0.0f, 0, 0, false);
		}
	}
	float f = this->m_State.m_fFelony + fAmount;
	this->m_State.m_fFelony = f;
	if (1.0f < f) {
		this->m_State.m_fFelony = 1.0f;
	}
	if (this->m_State.m_fFelony < 0.0f) {
		this->m_State.m_fFelony = 0.0f;
	}
}

// 0x19d8c8 CLifeInstance_Character::step
void CLifeInstance_Character::step(unsigned int initialGameStepIndex, struct MAv4 &initialPosition, struct MAv4 &positionChangePerGameStep, bool constrainPositionChange, EPhysicsObjectTypes physicsObjectTypes, ECollisionType collisionType, float initialHeading, float headingChangePerGameStep, bool crouch, bool cowerIfCrouched, bool strafeAndWeaponDrawn, bool shootIfWeaponDrawn, bool melee, bool weaponDrawn, float inaccuracy, struct CAutoPtr_ILifeInstance_Vehicle_int_ vehiclePtr, EVehicleDoor vehicleDoor, struct MAv4 &targetPosition, bool arrested, struct CWeapon &returnWeapon, unsigned int AIColliderArraySize, struct AI__Road__Class *AIColliderArray) {
	// locals in the PS2 build (incl. inlined callees):
	// bool cowerIfCrouched;
	// bool strafeAndWeaponDrawn;
	// bool shootIfWeaponDrawn;
	// bool melee;
	// bool weaponDrawn;
	// bool arrested;
	// unsigned int AIColliderArraySize;
	// struct AI__Road__Class *AIColliderArray;
	// struct MAv4 beforeStepPosition;
	// float positionChangePerGameStepDistanceSquared;
	// float positionChangePerGameStepDistance;
	// float reciprocalPositionChangePerGameStepDistance;
	// struct MAv4 positionChangeDirectionUnit;
	// bool onMissionTruckBeforeStep;
	// bool angry;
	// bool lyingOnTheGround;
	// struct MAv4 stuckPositionChangePerGameStep;
	// bool collidedWithObject;
	// struct PHCharacterWorldCollisionResult characterWorldCollisionResult;
	// struct AI__Road__Class *collidedColliderPtr;
	// struct MAv2 colliderCollisionNormalDirectionUnit2d;
	// struct MAv4 &rhs;
	// MAreal result;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv2 result;
	// bool possiblyStuck;
	// struct MAm4 afterStepCCharacterMatrix;
	// MAreal dummy;
	// Hand-written from the asm (0x19d8c8). VU0 4-lane dot products are summed x+y, +z, +w like vaddy/z/w.x.
	this->m_initialGameStepIndex = initialGameStepIndex;
	this->m_initialPosition = initialPosition;
	this->m_positionChangePerGameStep = positionChangePerGameStep;
	this->m_constrainPositionChange = constrainPositionChange;
	this->m_initialHeading = initialHeading;
	this->m_headingChangePerGameStep = headingChangePerGameStep;
	this->m_crouch = crouch;
	this->m_strafeAndWeaponDrawn = strafeAndWeaponDrawn;
	this->m_shootIfWeaponDrawn = shootIfWeaponDrawn;
	this->m_melee = melee;
	this->m_weaponDrawn = weaponDrawn;
	this->m_inaccuracy = inaccuracy;
	this->m_vehicleDoor = vehicleDoor;
	this->m_cowerIfCrouched = cowerIfCrouched;
	this->m_targetPosition = targetPosition;
	this->m_arrested = arrested;
	CCharacter *character = this->m_piCharacter.m_pPointer;
	if (character == nullptr) {
		if (shootIfWeaponDrawn && this->m_weapon.CanShoot()) {
			this->m_weapon.Shoot();
		}
	} else {
		bool moving = false;
		struct MAv4 beforeStepPosition = character->GetPosition();   // vtable[3]
		float positionChangePerGameStepDistanceSquared = 0.0f;
		float positionChangePerGameStepDistance = 0.0f;
		float reciprocalPositionChangePerGameStepDistance = 0.0f;
		struct MAv4 positionChangeDirectionUnit = AI__directionUnit(positionChangePerGameStep,
			positionChangePerGameStepDistanceSquared, positionChangePerGameStepDistance,
			reciprocalPositionChangePerGameStepDistance);
		IVehicle *vehicleBeforeStep = this->m_piCharacter.m_pPointer->GetVehicle().m_pPointer;   // vtable[70]
		bool onMissionTruckBeforeStep = this->standingOnMissionTruck();   // vtable[57]
		if (this->m_strafeAndWeaponDrawn || this->m_melee || this->m_weaponDrawn) {
			const float *d = AP_F4(positionChangePerGameStep.m_Vector);
			float sq = d[0] * d[0] + d[1] * d[1];
			sq = sq + d[2] * d[2];
			sq = sq + d[3] * d[3];
			moving = 1e-05f < fabsf(sq);
		}
		bool meleed = false;
		if (this->GetCharacter() != nullptr) {   // vtable[22]
			meleed = this->GetCharacter()->IsMeleed();   // vtable[97]
		}
		if (moving && 0.0f < this->m_health && !meleed) {
			unsigned int steps = this->m_numberOfStepsUntilAngrySound;
			if (steps != 0) {
				steps = steps - 1;
			} else {
				((CCharacterSoundManager *)_7hamster_g_aSingletons[ESingletonType_CharacterSoundManager])->PlayCharacterSound(
					CAutoPtr_const_CCharacter_int_{this->m_piCharacter.m_pPointer}, 1);
				HamsterRandomClass &rnd = this->m_hamsterRandom;
				int index = rnd.m_index != 0 ? rnd.m_index - 1 : 16;
				rnd.m_index = index;
				rnd.m_state[index] += rnd.m_state[(index + 5) % 17];
				steps = (uint32_t)rnd.m_state[rnd.m_index] % 300u + 300u;   // divu
			}
			this->m_numberOfStepsUntilAngrySound = steps;
		}
		struct MAv4 stuckPositionChangePerGameStep = positionChangePerGameStep;
		if (this->m_stuckStepCount != 0) {
			this->m_stuckStepCount = this->m_stuckStepCount - 1;
			const float *d = AP_F4(positionChangePerGameStep.m_Vector);
			const float *u = AP_F4(this->m_stuckDirectionUnit.m_Vector);
			float dot = d[0] * u[0] + d[1] * u[1];
			dot = dot + d[2] * u[2];
			dot = dot + d[3] * u[3];
			if (dot < 0.0f) {
				this->m_stuckStepCount = 0;
			} else {
				AP_SET4(stuckPositionChangePerGameStep.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
			}
		}
		struct PHCharacterWorldCollisionResult characterWorldCollisionResult;
		bool collidedWithObject = false;
		struct AI__Collider__Class *collidedColliderPtr = nullptr;
		struct MAv2 colliderCollisionNormalDirectionUnit2d;
		colliderCollisionNormalDirectionUnit2d.m_Vector.v[0] = 0.0f;
		colliderCollisionNormalDirectionUnit2d.m_Vector.v[1] = 1.0f;
		CCharacter *stepCharacter = this->m_piCharacter.m_pPointer;
		CAutoPtr_IVehicle_int_ stepVehicle{nullptr};
		if (vehiclePtr.m_pPointer != nullptr) {
			stepVehicle = vehiclePtr.m_pPointer->IVehiclePtr();   // vtable[15]
		}
		float floorY = AP_F4(initialPosition.m_Vector)[1] + AP_F4(positionChangePerGameStep.m_Vector)[1] * 4.0f;
		// dpl.h types AIColliderArray as AI__Road__Class*; the mangled name (PCQ32AI8Collider5Class) says
		// AI::Collider::Class, the type stepWithVelocity takes: same pointer, passed through.
		AI__Character__stepWithVelocity(*stepCharacter, initialPosition, stuckPositionChangePerGameStep, initialHeading,
			headingChangePerGameStep, crouch, cowerIfCrouched, false, strafeAndWeaponDrawn, shootIfWeaponDrawn, nullptr,
			melee, weaponDrawn, false, inaccuracy, stepVehicle, false, vehicleDoor, CAutoPtr_CTarget_int_{nullptr},
			targetPosition, arrested, this->m_weapon, constrainPositionChange, collisionType, physicsObjectTypes, floorY,
			collidedWithObject, nullptr, characterWorldCollisionResult, AIColliderArraySize,
			reinterpret_cast<struct AI__Collider__Class *>(AIColliderArray), collidedColliderPtr,
			colliderCollisionNormalDirectionUnit2d);
		IVehicle *vehicleAfterStep = this->m_piCharacter.m_pPointer->GetVehicle().m_pPointer;
		if (vehicleAfterStep != vehicleBeforeStep) {
			if (vehicleAfterStep == nullptr) {
				this->m_vehiclePtr.m_pPointer = nullptr;
			} else {
				this->m_vehiclePtr.m_pPointer = lifeSystemSearch__FindVehicleInstanceFromVehiclePtr(
					CAutoPtr_const_IVehicle_int_{vehicleAfterStep}).m_pPointer;
			}
		}
		bool onMissionTruck = this->standingOnMissionTruck();
		if (onMissionTruck != onMissionTruckBeforeStep) {
			if (vehiclePtr.m_pPointer == nullptr || !onMissionTruck) {
				this->m_vehiclePtr.m_pPointer = nullptr;
			} else {
				this->m_vehiclePtr.m_pPointer = vehiclePtr.m_pPointer;
			}
		}
		this->m_health = this->m_piCharacter.m_pPointer->GetHealth();   // vtable[121]
		if (this->m_stuckStepCount == 0) {
			bool possiblyStuck = false;
			const float *s4 = AP_F4(stuckPositionChangePerGameStep.m_Vector);
			float sq = s4[0] * s4[0] + s4[1] * s4[1];
			sq = sq + s4[2] * s4[2];
			sq = sq + s4[3] * s4[3];
			if (1e-05f < sq && !this->m_piCharacter.m_pPointer->IsMeleeing() &&   // vtable[100]
				this->m_piCharacter.m_pPointer->GetCrouchState() == eCrouchState_notCrouched) {   // vtable[109]
				struct MAm4 afterStepCCharacterMatrix = this->m_piCharacter.m_pPointer->GetMatrix();   // vtable[4]
				const float *a = AP_F4(afterStepCCharacterMatrix.m_Matrix.col[3]);
				const float *b = AP_F4(beforeStepPosition.m_Vector);
				float dx = (a[0] - b[0]) * 0.25f, dy = (a[1] - b[1]) * 0.25f;
				float dz = (a[2] - b[2]) * 0.25f, dw = (a[3] - b[3]) * 0.25f;
				float moved = dx * dx + dy * dy;
				moved = moved + dz * dz;
				moved = moved + dw * dw;
				float half = positionChangePerGameStepDistance * 0.5f;
				if (moved < half * half) {
					possiblyStuck = true;
				}
			}
			if (possiblyStuck) {
				this->m_possiblyStuckStepCount = this->m_possiblyStuckStepCount + 1;
			} else {
				this->m_possiblyStuckStepCount = 0;
			}
			if (this->m_possiblyStuckStepCount == 0x10) {
				this->m_stuckStepCount = 0x3c;
				this->m_stuckDirectionUnit = positionChangeDirectionUnit;
			}
		}
	}
	// CWeapon copy into returnWeapon, keeping its vtable.
	returnWeapon.m_weaponData = this->m_weapon.m_weaponData;
	returnWeapon.m_totalAmmo = this->m_weapon.m_totalAmmo;
	returnWeapon.m_ammo = this->m_weapon.m_ammo;
	returnWeapon.m_bInfiniteClips = this->m_weapon.m_bInfiniteClips;
	returnWeapon.m_fireCounter = this->m_weapon.m_fireCounter;
	returnWeapon.m_accuracyCounter = this->m_weapon.m_accuracyCounter;
	this->m_weapon.Step();
}

// 0x19dfb0 CLifeInstance_Character::Update
int CLifeInstance_Character::Update() {
	// Hand-written from the asm (0x19dfb0): replay the stored step parameters through the
	// virtual step() with the current game frame and no AI colliders.
	this->step((unsigned int)((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame,
		this->m_initialPosition, this->m_positionChangePerGameStep, this->m_constrainPositionChange,
		ePHOTDynamics, ccmOBJECT_COLLISION_ONLY, this->m_initialHeading, this->m_headingChangePerGameStep,
		this->m_crouch, this->m_cowerIfCrouched, this->m_strafeAndWeaponDrawn, this->m_shootIfWeaponDrawn,
		this->m_melee, this->m_weaponDrawn, this->m_inaccuracy, this->m_vehiclePtr, this->m_vehicleDoor,
		this->m_targetPosition, this->m_arrested, this->m_weapon, 0, nullptr);
	return 4;
}

// 0x19e088 CLifeInstance_Character::weapon
struct CWeapon CLifeInstance_Character::weapon() {
	// Hand-written from the asm (0x19e088): a copy of the live character's weapon state
	// (accuracy counter reset), or of the stored weapon when there is no character.
	// The PS2 inlines CWeapon's copy (vtable + fields); r is the single NRVO return.
	CWeapon r = this->m_weapon;
	CCharacter *c = this->m_piCharacter.m_pPointer;
	if (c != nullptr) {
		IWeapon *w = c->GetWeapon__c().m_pPointer;
		WeaponData *data = w->GetWeaponData();
		uint32 total = w->totalAmmo();
		uint32 ammo = w->GetAmmo();
		bool infinite = w->HasInfinteAmmo();
		int32 fire = w->fireCounter();
		r.m_weaponData = data;
		r.m_totalAmmo = total;
		r.m_ammo = ammo;
		r.m_bInfiniteClips = infinite;
		r.m_fireCounter = fire;
		r.m_accuracyCounter = 0;
	}
	return r;
}

// 0x19e1d0 CLifeInstance_Character::targetPosition
struct MAv4 CLifeInstance_Character::targetPosition() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CTarget_int_ p_target;
  CCharacter *pCVar1;
  bool bVar2;
  CAutoPtr_CTarget_int_ p_target;
  CAutoPtr_ICharacter_int_ CVar3;
  MAv4 MVar4;
  
  pCVar1 = (this->m_piCharacter).m_pPointer;
  if (pCVar1 == (CCharacter *)0x0) {
    MVar4.m_Vector = *&(this->m_targetPosition).m_Vector;
  }
  else {
    p_target = (pCVar1)->GetActualTarget();
    bVar2 = ((CTarget *)(p_target.m_pPointer))->CTarget::IsValid();
    if (bVar2) {
      if ((p_target.m_pPointer)->m_eType == ETarget_Character) {
        CVar3 = ((CTarget *)(p_target.m_pPointer))->CTarget::GetCharacter();
        if (CVar3.m_pPointer == (ICharacter *)0x0) {
          MVar4.m_Vector = *&(this->m_targetPosition).m_Vector;
        }
        else {
          MVar4 = ((CVar3.m_pPointer))->GetTargettablePosition();
        }
      }
      else {
        MVar4 = ((CTarget *)(p_target.m_pPointer))->CTarget::GetPosition();
      }
    }
    else {
      MVar4.m_Vector = *&(this->m_targetPosition).m_Vector;
    }
  }
  return AP_VEC<MAv4>(MVar4.m_Vector);
}

// 0x19e280 CLifeInstance_Character::setHealth
void CLifeInstance_Character::setHealth(float health) {
	// Hand-written from the asm (0x19e280): clamp to [0, 1.5]; the player's character scales by the
	// player's maximum health.
	this->m_health = health;
	if (1.5f < health) {
		this->m_health = 1.5f;
	} else if (health < 0.0f) {
		this->m_health = 0.0f;
	}
	if (this->m_piCharacter.m_pPointer == nullptr) {
		return;
	}
	IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayer((EPlayer)0);
	if (player->GetCharacter().m_pPointer == this->m_piCharacter.m_pPointer) {
		this->m_health = this->m_health * ((ILifePlayer *)player)->GetMaxHealth();
	}
	this->m_piCharacter.m_pPointer->SetHealth(this->m_health);
}

// 0x19e350 CLifeInstance_Character::speed
float CLifeInstance_Character::speed(Enum__8_28228 AICharacterSpeed) {
	// Hand-written from the asm (0x19e350; jump table 0x432a50).
	if (this->m_piCharacter.m_pPointer != nullptr) {
		return AI__Character__Speed__enumToFloat(AICharacterSpeed, *this->m_piCharacter.m_pPointer);
	}
	switch ((uint32)AICharacterSpeed) {
	case 1: return this->strafeSpeed();
	case 2: return this->walkSpeed();
	case 3: return this->runSpeed();
	case 4: return this->dashSpeed();
	default: return 0.0f;
	}
}

// Inlined in SoftSave/ApplySoftSave: the character drives, or is getting out while still driving.
static bool InVehicle(CLifeInstance_Character *self) {
	if (self->m_piCharacter.m_pPointer == nullptr) {
		return false;
	}
	EDriverEmbarkationState state = self->m_piCharacter.m_pPointer->GetEmbarkationState();   // vtable[119]
	if (state == EDriverEmbarkationState_Driving) {
		return true;
	}
	if (state != EDriverEmbarkationState_GettingOut) {
		return false;
	}
	return self->m_piCharacter.m_pPointer->IsDriving();   // vtable[83]
}

// 0x19e3f8 CLifeInstance_Character::SoftSave
void CLifeInstance_Character::SoftSave(struct SSoftSave &softSave) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeInstance_Character *pToCopy;
	// struct CLifeInstance_Character *from;
	// struct CLifeInstance_Character *p;
	// struct CAutoPtr_ILifeActor_int_ pActor;
	// EDriverEmbarkationState eState;
	// struct CAutoPtr_IVehicle_int_ pVehicle;
	// struct SSizeAndAlignment size;
	// Hand-written from the asm (0x19e3f8).
	this->m_haveSoftSave = true;
	softSave.bHaveVehicle = false;
	softSave.bHaveLifeEventVehicle = false;
	softSave.characterStateData.SaveState(CAutoPtr_CLifeInstance_Character_int_{this});
	struct MAm4 matrix = this->GetMatrix();
	if (softSave.m_bRestartPointSet == false) {
		softSave.m_restartPoint = matrix;
		softSave.m_bRestartPointSet = true;
	}
	softSave.m_time = ((CLifeEnvironment *)_7hamster_g_aSingletons[ESingletonType_LifeEnvironment])->GetLifeTime().seconds;
	if (this->m_vehiclePtr.m_pPointer != nullptr && this->m_vehiclePtr.m_pPointer->OwnedByAMission()) {
		CAutoPtr_ILifeActor_int_ actor = lifeSystemSearch__FindActorFromVehicleInstance(this->m_vehiclePtr);
		softSave.bHaveLifeEventVehicle = true;
		softSave.bHaveVehicle = true;
		softSave.lifeEventVehicle_UID = actor.m_pPointer->GetUID();
		this->m_vehiclePtr.m_pPointer->SoftSave(softSave);
		return;
	}
	if (InVehicle(this)) {
		softSave.bHaveLifeEventVehicle = false;
		softSave.bHaveVehicle = true;
		CAutoPtr_IVehicle_int_ vehicle = this->m_piCharacter.m_pPointer->GetVehicle();
		softSave.vehicleStateData.SaveState(vehicle);
		softSave.vehicleType = ((CVehicleSpecification *)vehicle.m_pPointer->GetSpecification().m_pPointer)->GetVehicleType();
		struct SSizeAndAlignment size = vehicle.m_pPointer->GetCreationDataSizeAndAlignment(0);
		vehicle.m_pPointer->SaveCreationData(softSave.civVehicleStateData, size.nSize, 0);
	}
}

// 0x19e618 CLifeInstance_Character::ApplySoftSave
bool CLifeInstance_Character::ApplySoftSave(struct SSoftSave &softSave) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeInstance_Character *pToCopy;
	// struct CLifeInstance_Character *from;
	// struct CLifeInstance_Character *p;
	// EDriverEmbarkationState eState;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv4 v4;
	// MAreal heading;
	// struct CAutoPtr_IVehicle_int_ pNewVehicle;
	// Hand-written from the asm (0x19e618).
	if (this->m_haveSoftSave == false) {
		return true;
	}
	softSave.characterStateData.SetState(CAutoPtr_CLifeInstance_Character_int_{this});
	((CLifeEnvironment *)_7hamster_g_aSingletons[ESingletonType_LifeEnvironment])->SetLifeTime(softSave.m_time);
	this->m_piCharacter.m_pPointer->SetMatrix(softSave.characterStateData.m_matrix);   // vtable[23]
	((CLifeSystemSpoolCentre *)_7hamster_g_aSingletons[ESingletonType_LifeSystemSpoolCentre])->SetPlayerSpoolCentre(
		static_cast<IGetPosition *>(this->m_piPlayer.m_pPointer));
	if (softSave.bHaveLifeEventVehicle) {
		CAutoPtr_ILifeActor_int_ actor = lifeSystemSearch__FindActor(softSave.lifeEventVehicle_UID);
		ILifeInstance_Vehicle *instance = ((CLifeActor_Vehicle *)actor.m_pPointer)->m_piVehicleInstance.m_pPointer;
		if (instance == nullptr) {
			return false;
		}
		if (InVehicle(this)) {
			this->m_piCharacter.m_pPointer->ExitVehicleImmediate();   // vtable[47]
		}
		instance->ApplySoftSave(softSave);   // vtable[27]
		CCharacter *character = this->m_piCharacter.m_pPointer;
		CAutoPtr_IVehicle_int_ vehicle = instance->IVehiclePtr();   // vtable[15]
		struct MAv4 offset;
		AP_SET4(offset.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
		ECharacterType type = this->m_piCharacter.m_pPointer->GetCharacterType();
		ECharacterRoles role = this->m_piCharacter.m_pPointer->GetRole();
		character->Reset(vehicle, offset, type, role, EVehicleDoor_FrontLeft, eACond_Default, eAState_Default,
			CAutoPtr_IWeapon_int_{nullptr}, eWeaponAnimType_Undef, softSave.characterStateData.m_fHealth);   // vtable[17]
		return true;
	}
	if (softSave.bHaveVehicle) {
		struct MAv4 forward;
		forward.m_Vector = softSave.vehicleStateData.m_matrix.m_Matrix.col[2];
		MAreal heading = maATan2(AP_F4(forward.m_Vector)[0], AP_F4(forward.m_Vector)[2]);
		struct MAv4 position;
		position.m_Vector = softSave.m_restartPoint.m_Matrix.col[3];
		CAutoPtr_IVehicle_int_ vehicle = getLifeInstanceManager().CreateVehicle(softSave.vehicleType, position, heading);
		if (InVehicle(this)) {
			this->m_piCharacter.m_pPointer->ExitVehicleImmediate();
		}
		vehicle.m_pPointer->RestoreDamage(softSave.civVehicleStateData);   // vtable[14]
		CCharacter *character = this->m_piCharacter.m_pPointer;
		struct MAv4 offset;
		AP_SET4(offset.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
		ECharacterType type = this->m_piCharacter.m_pPointer->GetCharacterType();
		ECharacterRoles role = this->m_piCharacter.m_pPointer->GetRole();
		character->Reset(vehicle, offset, type, role, EVehicleDoor_FrontLeft, eACond_Default, eAState_Default,
			CAutoPtr_IWeapon_int_{nullptr}, eWeaponAnimType_Undef, softSave.characterStateData.m_fHealth);
		softSave.vehicleStateData.SetVehicleState(vehicle);
		return true;
	}
	struct MAv4 forward;
	forward.m_Vector = softSave.m_restartPoint.m_Matrix.col[2];
	MAreal heading = maATan2(AP_F4(forward.m_Vector)[0], AP_F4(forward.m_Vector)[2]);
	CCharacter *character = this->m_piCharacter.m_pPointer;
	ECharacterType type = character->GetCharacterType();
	character->Reset(*(struct MAv4 *)&softSave.m_restartPoint.m_Matrix.col[3], heading, type, (EnumAnimCondition)1, eCharacterRole_Player,
		nullptr, false, CAutoPtr_IWeapon_int_{nullptr}, nullptr, CAutoPtr_ICharacter_int_{nullptr}, false,
		softSave.characterStateData.m_fHealth, false);   // vtable[16]
	if (InVehicle(this)) {
		this->m_piCharacter.m_pPointer->ExitVehicleImmediate();
	}
	return true;
}

// 0x19ec38 Initialise__23CLifeInstance_Character7EPlayerUsRC4MAm4GQ27hamstert8CAutoPtr2Z21ILifeInstance_VehicleZiiUiRC4MAv2RC4MAv4T8bffT10_N210_RC7CWeaponT10_N210_f12EVehicleDoorGQ27hamstert8CAutoPtr2Z20CLifeActor_CharacterZiT8T10_f
struct CAutoPtr_ILifeInstance_Character_int_ CLifeInstance_Character::Initialise(EPlayer ePlayer, SpooledEntryID skin, MAm4ref creationMatrix, struct CAutoPtr_ILifeInstance_Vehicle_int_ pVehicleInstance, int seatingPosition, unsigned int initialGameStepIndex, struct MAv2 &requestPosition, struct MAv4 &initialPosition, struct MAv4 &positionChangePerGameStep, bool constrainPositionChange, float initialHeading, float headingChangePerGameStep, bool crouch, bool cowerIfCrouched, bool strafeAndWeaponDrawn, struct CWeapon &weapon, bool shootIfWeaponDrawn, bool melee, bool weaponDrawn, float inaccuracy, EVehicleDoor vehicleDoor, struct CAutoPtr_CLifeActor_Character_int_ syncVehicleInfoPlayerActorPtr, struct MAv4 &targetPosition, bool arrested, float health) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 &initialPosition;
	// struct MAv4 &positionChangePerGameStep;
	// struct CWeapon &weapon;
	// EVehicleDoor vehicleDoor;
	// struct MAv4 &targetPosition;
	// ECharacterType eCharacterType;
	// uint128_t t1;
	// uint128_t t2;
	// struct CLifeInstance_Character *pToCopy;
	// struct CLifeInstance_Character *from;
	// struct CLifeInstance_Character *p;
	// struct ILifeInstance_Character *from;
	// Hand-written from the asm (0x19ec38). The CWeapon copy keeps this weapon's vtable; asInt32 is inlined.
	this->m_initialGameStepIndex = initialGameStepIndex;
	this->m_requestPosition = requestPosition;
	this->m_initialPosition = initialPosition;
	this->m_positionChangePerGameStep = positionChangePerGameStep;
	this->m_cowerIfCrouched = cowerIfCrouched;
	this->m_constrainPositionChange = constrainPositionChange;
	this->m_crouch = crouch;
	this->m_strafeAndWeaponDrawn = strafeAndWeaponDrawn;
	this->m_initialHeading = initialHeading;
	this->m_headingChangePerGameStep = headingChangePerGameStep;
	this->m_weapon.m_weaponData = weapon.m_weaponData;
	this->m_weapon.m_totalAmmo = weapon.m_totalAmmo;
	this->m_weapon.m_ammo = weapon.m_ammo;
	this->m_weapon.m_bInfiniteClips = weapon.m_bInfiniteClips;
	this->m_weapon.m_fireCounter = weapon.m_fireCounter;
	this->m_weapon.m_accuracyCounter = weapon.m_accuracyCounter;
	this->m_shootIfWeaponDrawn = shootIfWeaponDrawn;
	this->m_melee = melee;
	this->m_weaponDrawn = weaponDrawn;
	this->m_vehiclePtr = pVehicleInstance;
	this->m_vehicleDoor = vehicleDoor;
	this->m_inaccuracy = inaccuracy;
	this->m_syncVehicleInfoPlayerActorPtr = syncVehicleInfoPlayerActorPtr;
	this->m_targetPosition = targetPosition;
	this->m_arrested = arrested;
	this->m_health = health;
	this->m_skin = skin;
	HamsterRandomClass &rnd = this->m_hamsterRandom;
	int index = rnd.m_index != 0 ? rnd.m_index - 1 : 16;
	rnd.m_index = index;
	rnd.m_state[index] += rnd.m_state[(index + 5) % 17];
	int32 r = rnd.m_state[rnd.m_index];
	AP_SET4(this->m_stuckDirectionUnit.m_Vector, 0.0f, 0.0f, 1.0f, 0.0f);
	this->m_v4LastKnownPosition = this->m_initialPosition;
	this->m_possiblyStuckStepCount = 0;
	this->m_stuckStepCount = 0;
	this->m_ePlayerNumber = ePlayer;
	this->m_numberOfStepsUntilAngrySound = (uint32_t)r % 300u + 300u;   // divu
	ECharacterType type = (ECharacterType)(uint16_t)skin;
	if (ePlayer != (EPlayer)0xefcdab0) {
		type = ((CCharacterCategoryManager *)_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager])->GetPlayerAvatar();
	}
	this->m_eCharacterType = type;
	this->m_seatingPosition = seatingPosition;
	this->m_bOwned = true;
	this->m_piCharacter.m_pPointer = nullptr;
	this->m_pChaseTarget.m_pPointer = nullptr;
	this->m_piPathParameter.m_pPointer = nullptr;
	this->m_pRecording.m_pPointer = nullptr;
	this->m_bCreated = false;
	this->m_haveSoftSave = false;
	return CAutoPtr_ILifeInstance_Character_int_{static_cast<ILifeInstance_Character *>(this)};
}

// 0x19ee48 CLifeInstance_Character::Delete
void CLifeInstance_Character::Delete() {
  if (this->m_bCreated != false) {
    this->m_bCreated = false;
    ((CSpoolableMissionObject *)(&this->m_SpoolHandler))->Uninitialise(false);
    this->m_bCreated = false;
  }
  return;
}

// 0x19ee88 CLifeInstance_Character::Touch
void CLifeInstance_Character::Touch() {
  ILifeInstance_Vehicle *pIVar1;
  
  pIVar1 = (this->m_vehiclePtr).m_pPointer;
  if (pIVar1 == nullptr) {
    this->m_eCreationMethod = ECreationMethod_UseSpoolHandler;
  }
  else {
    (pIVar1)->Touch();
  }
  return;
}

// 0x19eec8 CLifeInstance_Character::GetCreationDataSizeAndAlignment
struct SSizeAndAlignment CLifeInstance_Character::GetCreationDataSizeAndAlignment(unsigned int unused0) {
	// Hand-written from the asm (0x19eec8): no creation data.
	(void)unused0;
	SSizeAndAlignment r;
	r.nSize = 0;
	r.nAlignment = 4;
	return r;
}

// 0x19eee0 CLifeInstance_Character::SaveCreationData
void CLifeInstance_Character::SaveCreationData(void *pBuffer, unsigned int unused1, unsigned int nSize) {
  return;
}

// 0x19eee8 CLifeInstance_Character::SetUID
void CLifeInstance_Character::SetUID(uint64 uid) {
  this->m_UID = uid;
  return;
}

// 0x19eef0 CLifeInstance_Character::GetUID
uint64 CLifeInstance_Character::GetUID() {
  return this->m_UID;
}

// 0x19eef8 CLifeInstance_Character::GetPosition
struct MAv4 CLifeInstance_Character::GetPosition() {
  MAv4 MVar1;
  
  MVar1 = this->GetPosition(EGetPositionFeature_Centre);
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x19ef18 CLifeInstance_Character::GetMatrix
struct MAm4 CLifeInstance_Character::GetMatrix() {
	// Hand-written from the asm (0x19ef18).
	CCharacter *c = this->m_piCharacter.m_pPointer;
	if (c == nullptr) {
		return this->m_SpoolHandler.GetMatrix();
	}
	return c->GetMovingObject().m_pPointer->GetMatrix();
}

// 0x19ef90 CLifeInstance_Character::IsCoreCreatePossible
bool CLifeInstance_Character::IsCoreCreatePossible() {
  bool isEntityLoaded;
  
  isEntityLoaded = ((SpoolableResourceManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager]))->IsEntityLoaded(SpooledPackageType_CharacterSkins, this->m_skin);
  return isEntityLoaded;
}

// 0x19efb8 CLifeInstance_Character::IsCreated
bool CLifeInstance_Character::IsCreated() {
  return this->m_bCreated;
}

// 0x19efc0 CLifeInstance_Character::GetSpoolHandler
struct CSpoolableMissionObject *CLifeInstance_Character::GetSpoolHandler() {
  return &this->m_SpoolHandler;
}

// 0x19efc8 CLifeInstance_Character::SetUnowned
void CLifeInstance_Character::SetUnowned() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeInstance_Character *pToCopy;
	// struct CLifeInstance_Character *from;
	// struct CLifeInstance_Character *p;
	// struct ISpoolableMissionObject *from;
  this->m_bOwned = false;
  if (this->m_bCreated == false) {
    getLifeInstanceManager().MarkForRemoval(
        CAutoPtr_ISpoolableMissionObject_int_{static_cast<ISpoolableMissionObject *>(this)});
  }
  else {
    this->m_SpoolHandler.DeletionCheck(false);
  }
  return;
}

// 0x19f020 CLifeInstance_Character::IsOwned
bool CLifeInstance_Character::IsOwned() {
  return this->m_bOwned;
}

// 0x19f028 CLifeInstance_Character::IsWorldObjectCreated
bool CLifeInstance_Character::IsWorldObjectCreated() {
  return (this->m_piCharacter).m_pPointer != nullptr;
}

// 0x19f038 CLifeInstance_Character::CreateAtSafePositionNearPoint
bool CLifeInstance_Character::CreateAtSafePositionNearPoint(struct MAv4 point, float heading) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  AP_COPY4((this->m_v4LastKnownPosition).m_Vector, point.m_Vector);
  this->m_initialHeading = heading;
  AP_SET4((this->m_positionChangePerGameStep).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  return true;
}

// 0x19f060 CLifeInstance_Character::GetActualTarget
struct CAutoPtr_CTarget_int_ CLifeInstance_Character::GetActualTarget() {
  CCharacter *pCVar1;
  CAutoPtr_CTarget_int_ CVar2;
  
  pCVar1 = (this)->GetCharacter();
  if (pCVar1 == (CCharacter *)0x0) {
    CVar2.m_pPointer = (CTarget *)0x0;
  }
  else {
    pCVar1 = (this)->GetCharacter();
    CVar2 = (pCVar1)->GetActualTarget();
  }
  return CAutoPtr_CTarget_int_{(decltype(CAutoPtr_CTarget_int_::m_pPointer))(CVar2.m_pPointer)};
}

// 0x19f0c8 CLifeInstance_Character::SetImmune
void CLifeInstance_Character::SetImmune(bool isImmune, AIFelonySystemPatrolCarTypeEnum eFelonyType) {
  CCharacter *pCVar1;
  
  pCVar1 = (this->m_piCharacter).m_pPointer;
  if (pCVar1 != (CCharacter *)0x0) {
    ((AIFelonySystemFelonyManagerClass *)(_7hamster_g_aSingletons[0x2b]))->SetFelonIsImmune(CAutoPtr_const_ICharacter_int_{(decltype(CAutoPtr_const_ICharacter_int_::m_pPointer))(pCVar1)}, isImmune, eFelonyType);
  }
  (this->m_State).m_bImmune[eFelonyType] = isImmune;
  return;
}

// 0x19f138 CLifeInstance_Character::HasATail
bool CLifeInstance_Character::HasATail(AIFelonySystemPatrolCarTypeEnum ePatrolCarType) {
  CCharacter *pCVar1;
  uint8_t uVar2;
  
  pCVar1 = (this->m_piCharacter).m_pPointer;
                    /* end of inlined section */
  uVar2 = 0;
  if (pCVar1 != (CCharacter *)0x0) {
    uVar2 = ((AIFelonySystemFelonyManagerClass *)(_7hamster_g_aSingletons[0x2b]))->IsFelonBeingChased(CAutoPtr_const_ICharacter_int_{(decltype(CAutoPtr_const_ICharacter_int_::m_pPointer))(pCVar1)}, ePatrolCarType);
  }
  return (bool)uVar2;
}

// 0x19f180 CLifeInstance_Character::GetArmour
float CLifeInstance_Character::GetArmour() {
  return (this->m_State).m_fVulnerability;
}

// 0x19f188 CLifeInstance_Character::SetArmour
void CLifeInstance_Character::SetArmour(float fArmour) {
  CCharacter *pCVar1;
  
  if (fArmour < 0.0f) {
    fArmour = 0.0f;
  }
  if (1.0f < fArmour) {
    fArmour = 1.0f;
  }
  pCVar1 = (this->m_piCharacter).m_pPointer;
  if (pCVar1 != nullptr) {
    (pCVar1)->SetArmour(fArmour);
  }
  (this->m_State).m_fVulnerability = fArmour;
  return;
}

// 0x19f208 CLifeInstance_Character::DoNotUseIdleAnims
void CLifeInstance_Character::DoNotUseIdleAnims(bool bYesNo) {
  CCharacter *pCVar1;
  
  (this->m_State).m_bDoNotUseIdleAnims = bYesNo;
  pCVar1 = (this->m_piCharacter).m_pPointer;
  if (pCVar1 != nullptr) {
    (pCVar1)->DoNotUseIdleAnims(bYesNo);
  }
  return;
}

// 0x19f240 CLifeInstance_Character::GetPhysicsObject
PHbaseObj *CLifeInstance_Character::GetPhysicsObject() {
  ILifeInstance_Vehicle *pIVar1;
  PHbaseObj *pPVar2;
  
  pIVar1 = (this->m_vehiclePtr).m_pPointer;
  if (pIVar1 == nullptr) {
    pPVar2 = nullptr;
  }
  else {
    pPVar2 = (PHbaseObj *)(pIVar1)->GetPhysicsObject();
  }
  return pPVar2;
}

// 0x19f280 CLifeInstance_Character::position
struct MAv4 CLifeInstance_Character::position(unsigned int gameStepIndex) {
	// Hand-written from the asm (0x19f280).
	CCharacter *c = this->m_piCharacter.m_pPointer;
	if (c == nullptr) {
		return AI__Move__position(gameStepIndex, this->m_initialGameStepIndex, this->m_initialPosition, this->m_positionChangePerGameStep);
	}
	MAm4 m = c->GetMatrix();
	MAv4 r;
	r.m_Vector = m.m_Matrix.col[3];
	return r;
}

// 0x19f2d8 CLifeInstance_Character::heading
float CLifeInstance_Character::heading(unsigned int gameStepIndex) {
  CCharacter *pCVar1;
  float fVar2;
  
  pCVar1 = (this->m_piCharacter).m_pPointer;
  if (pCVar1 == nullptr) {
    fVar2 = AI__Move__heading(gameStepIndex,this->m_initialGameStepIndex,this->m_initialHeading, this->m_headingChangePerGameStep);
  }
  else {
    fVar2 = (pCVar1)->GetHeading();
  }
  return fVar2;
}

// 0x19f328 CLifeInstance_Character::crouch
bool CLifeInstance_Character::crouch() {
  CCharacter *pCVar1;
  uint8_t uVar2;
  
  pCVar1 = (this->m_piCharacter).m_pPointer;
  if (pCVar1 == nullptr) {
    uVar2 = this->m_crouch;
  }
  else {
    uVar2 = (pCVar1)->IsCrouching();
  }
  return (bool)uVar2;
}

// 0x19f360 CLifeInstance_Character::cowerIfCrouched
bool CLifeInstance_Character::cowerIfCrouched() {
  return this->m_cowerIfCrouched;
}

// 0x19f368 CLifeInstance_Character::strafeAndWeaponDrawn
bool CLifeInstance_Character::strafeAndWeaponDrawn() {
  CCharacter *pCVar1;
  uint8_t uVar2;
  
  pCVar1 = (this->m_piCharacter).m_pPointer;
  if (pCVar1 == nullptr) {
    uVar2 = this->m_strafeAndWeaponDrawn;
  }
  else {
    uVar2 = (pCVar1)->IsStrafing();
  }
  return (bool)uVar2;
}

// 0x19f3a0 CLifeInstance_Character::shootIfWeaponDrawn
bool CLifeInstance_Character::shootIfWeaponDrawn() {
  CCharacter *pCVar1;
  uint8_t uVar2;
  
  pCVar1 = (this->m_piCharacter).m_pPointer;
  if (pCVar1 == nullptr) {
    uVar2 = this->m_shootIfWeaponDrawn;
  }
  else {
    uVar2 = (pCVar1)->IsShooting();
  }
  return (bool)uVar2;
}

// 0x19f3d8 CLifeInstance_Character::melee
bool CLifeInstance_Character::melee() {
  return this->m_melee;
}

// 0x19f3e0 CLifeInstance_Character::weaponDrawn
bool CLifeInstance_Character::weaponDrawn() {
  CCharacter *pCVar1;
  uint8_t uVar2;
  
  pCVar1 = (this->m_piCharacter).m_pPointer;
  if (pCVar1 == nullptr) {
    uVar2 = this->m_weaponDrawn;
  }
  else {
    uVar2 = (pCVar1)->IsWeaponDrawn();
  }
  return (bool)uVar2;
}

// 0x19f418 CLifeInstance_Character::inaccuracy
float CLifeInstance_Character::inaccuracy() {
  return this->m_inaccuracy;
}

// 0x19f420 CLifeInstance_Character::isReloading
bool CLifeInstance_Character::isReloading() {
  CCharacter *pCVar1;
  bool bVar2;
  
  pCVar1 = (this->m_piCharacter).m_pPointer;
  if (pCVar1 == nullptr) {
    bVar2 = false;
  }
  else {
    bVar2 = (pCVar1)->IsReloading();
  }
  return bVar2;
}

// 0x19f458 CLifeInstance_Character::floorPHObjectPtr
PHobject *CLifeInstance_Character::floorPHObjectPtr() {
  CCharacter *pCVar1;
  PHobject *pPVar2;
  
  pCVar1 = (this->m_piCharacter).m_pPointer;
  if (pCVar1 == nullptr) {
    pPVar2 = nullptr;
  }
  else {
    pPVar2 = (pCVar1)->GetFloorObject();
  }
  return pPVar2;
}

// 0x19f490 CLifeInstance_Character::standingOnMissionTruck
bool CLifeInstance_Character::standingOnMissionTruck() {
  CCharacter *pCVar1;
  bool bVar2;
  
  pCVar1 = (this->m_piCharacter).m_pPointer;
  if (pCVar1 == nullptr) {
    bVar2 = false;
  }
  else {
    bVar2 = (pCVar1)->IsStandingOnMissionTruck();
  }
  return bVar2;
}

// 0x19f4c8 CLifeInstance_Character::inVehicle
bool CLifeInstance_Character::inVehicle() {
  CAutoPtr_IVehicle_int_ iVehiclePtr;
  CAutoPtr_ILifeInstance_Vehicle_int_ CVar2;
  
  iVehiclePtr = (this)->IVehiclePtr();
  if ((iVehiclePtr.m_pPointer == nullptr) && (CVar2 = (this)->instanceVehiclePtr(), CVar2.m_pPointer == nullptr)) {
    return false;
  }
  return true;
}

// 0x19f538 CLifeInstance_Character::IVehiclePtr
struct CAutoPtr_IVehicle_int_ CLifeInstance_Character::IVehiclePtr() {
	// Hand-written from the asm (0x19f538).
	CCharacter *c = this->m_piCharacter.m_pPointer;
	if (c != nullptr) {
		return c->GetVehicle();
	}
	ILifeInstance_Vehicle *v = this->m_vehiclePtr.m_pPointer;
	if (v == nullptr) {
		CAutoPtr_IVehicle_int_ none = {nullptr};
		return none;
	}
	return v->IVehiclePtr();
}

// 0x19f588 CLifeInstance_Character::instanceVehiclePtr
struct CAutoPtr_ILifeInstance_Vehicle_int_ CLifeInstance_Character::instanceVehiclePtr() {
  return CAutoPtr_ILifeInstance_Vehicle_int_{(decltype(CAutoPtr_ILifeInstance_Vehicle_int_::m_pPointer))((this->m_vehiclePtr).m_pPointer)};
}

// 0x19f590 CLifeInstance_Character::enteringIVehiclePtr
struct CAutoPtr_const_IVehicle_int_ CLifeInstance_Character::enteringIVehiclePtr() {
  CCharacter *pCVar1;
  CAutoPtr_IVehicle_int_ CVar2;
  
  pCVar1 = (this->m_piCharacter).m_pPointer;
  if (pCVar1 == (CCharacter *)0x0) {
    CVar2.m_pPointer = (IVehicle *)0x0;
  }
  else {
    CVar2 = (pCVar1)->GetEnteringVehicle();
  }
  return CAutoPtr_const_IVehicle_int_{(decltype(CAutoPtr_const_IVehicle_int_::m_pPointer))(CVar2.m_pPointer)};
}

// 0x19f5c8 CLifeInstance_Character::vehicleDoor
EVehicleDoor CLifeInstance_Character::vehicleDoor() {
  CCharacter *pCVar1;
  EVehicleDoor EVar2;
  
  pCVar1 = (this->m_piCharacter).m_pPointer;
  if (pCVar1 == nullptr) {
    EVar2 = this->m_vehicleDoor;
  }
  else {
    EVar2 = (pCVar1)->GetVehicleDoor();
  }
  return EVar2;
}

// 0x19f600 CLifeInstance_Character::arrested
bool CLifeInstance_Character::arrested() {
  CCharacter *pCVar1;
  uint8_t uVar2;
  
  pCVar1 = (this->m_piCharacter).m_pPointer;
  if (pCVar1 == nullptr) {
    uVar2 = this->m_arrested;
  }
  else {
    uVar2 = (pCVar1)->IsArrested();
  }
  return (bool)uVar2;
}

// 0x19f638 CLifeInstance_Character::health
float CLifeInstance_Character::health() {
  CCharacter *pCVar1;
  float fVar2;
  
  pCVar1 = (this->m_piCharacter).m_pPointer;
  if (pCVar1 == nullptr) {
    fVar2 = this->m_health;
  }
  else {
    fVar2 = (pCVar1)->GetHealth();
  }
  return fVar2;
}

// 0x19f670 CLifeInstance_Character::walkSpeed
float CLifeInstance_Character::walkSpeed() {
  CCharacter *pCVar1;
  float fVar2;
  
  pCVar1 = (this->m_piCharacter).m_pPointer;
  if (pCVar1 == nullptr) {
    fVar2 = 1.938f;
  }
  else {
    fVar2 = (pCVar1)->GetWalkSpeed();
  }
  return fVar2;
}

// 0x19f6b8 CLifeInstance_Character::runSpeed
float CLifeInstance_Character::runSpeed() {
  CCharacter *pCVar1;
  float fVar2;
  
  pCVar1 = (this->m_piCharacter).m_pPointer;
  if (pCVar1 == nullptr) {
    fVar2 = 4.7999997f;
  }
  else {
    fVar2 = (pCVar1)->GetRunSpeed();
  }
  return fVar2;
}

// 0x19f700 CLifeInstance_Character::dashSpeed
float CLifeInstance_Character::dashSpeed() {
  CCharacter *pCVar1;
  float fVar2;
  
  pCVar1 = (this->m_piCharacter).m_pPointer;
  if (pCVar1 == nullptr) {
    fVar2 = 7.5f;
  }
  else {
    fVar2 = (pCVar1)->GetDashSpeed();
  }
  return fVar2;
}

// 0x19f740 CLifeInstance_Character::strafeSpeed
float CLifeInstance_Character::strafeSpeed() {
  CCharacter *pCVar1;
  float fVar2;
  
  pCVar1 = (this->m_piCharacter).m_pPointer;
  if (pCVar1 == nullptr) {
    fVar2 = 4.7999997f;
  }
  else {
    fVar2 = (pCVar1)->GetStrafeSpeed();
  }
  return fVar2;
}

// 0x19f790 CLifeInstance_Character::PlayMissionSpecificAnimation
bool CLifeInstance_Character::PlayMissionSpecificAnimation(unsigned int hashName, unsigned int slot, bool startnow) {
  CCharacter *pCVar1;
  
  pCVar1 = (this->m_piCharacter).m_pPointer;
                    /* end of inlined section */
  if (pCVar1 != nullptr) {
    (pCVar1)->PlayMissionAnimation(hashName, startnow);
  }
  return true;
}

// 0x19f7d0 CLifeInstance_Character::KillMissionAnimations
void CLifeInstance_Character::KillMissionAnimations() {
  CCharacter *pCVar1;
  
  pCVar1 = (this->m_piCharacter).m_pPointer;
  if (pCVar1 != nullptr) {
    (pCVar1)->KillMissionAnimations();
  }
  return;
}

// 0x19f808 CLifeInstance_Character::IsPlayMissionSpecificAnimation
eMissionAnimationPlayingState CLifeInstance_Character::IsPlayMissionSpecificAnimation(unsigned int hashName, unsigned int slot) {
  CCharacter *pCVar1;
  eMissionAnimationPlayingState eVar2;
  
  pCVar1 = (this->m_piCharacter).m_pPointer;
  if (pCVar1 == nullptr) {
    eVar2 = eMissionAnimationPlayingState_finished;
  }
  else {
    eVar2 = (pCVar1)->IsMissionAnimationPlaying(hashName, slot);
  }
  return eVar2;
}

// 0x19f840 CLifeInstance_Character::GetTargettablePosition
struct MAv4 CLifeInstance_Character::GetTargettablePosition() {
	// Hand-written from the asm (0x19f840).
	CCharacter *c = this->m_piCharacter.m_pPointer;
	if (c != nullptr) {
		return c->GetTargettablePosition();
	}
	return this->GetPosition();   // own IGetPosition::GetPosition() (vtable slot 3 of the +0xc base)
}

// 0x19f888 CLifeInstance_Character::GetEmbarkationState
EDriverEmbarkationState CLifeInstance_Character::GetEmbarkationState() {
  CCharacter *pCVar1;
  EDriverEmbarkationState EVar2;
  
  pCVar1 = (this->m_piCharacter).m_pPointer;
  if (pCVar1 == nullptr) {
    EVar2 = EDriverEmbarkationState_OutOfVehicle;
  }
  else {
    EVar2 = (pCVar1)->GetEmbarkationState();
  }
  return EVar2;
}

// 0x19f8c0 CLifeInstance_Character::IsExitingMissionTruck
bool CLifeInstance_Character::IsExitingMissionTruck() {
  CCharacter *pCVar1;
  bool bVar2;
  
  pCVar1 = (this->m_piCharacter).m_pPointer;
  if (pCVar1 == nullptr) {
    bVar2 = false;
  }
  else {
    bVar2 = (pCVar1)->IsExitingMissionTruck();
  }
  return bVar2;
}

