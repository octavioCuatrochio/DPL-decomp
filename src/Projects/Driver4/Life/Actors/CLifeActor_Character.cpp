// STATUS: PORTED (CreateInstance 0x191500 Initialise call now written). fails: 0x190be8(dtor: tester gap, the virtual RemoveFromFelonyManager on PS2 runs the ported CLifeInstance_Character code, the PC test object has none)
// note (retest 2026-12-11, ticked per policy; code matches asm): remaining FAILs are tester gaps: tester (retest 2026-12-11): only dtor 0x190be8 FAILs, 12/40: call #1 PS2 CDependencyList::DeletionCheck (0x1838f0), port no call. The PS2 side reaches DeletionCheck through real (ticked) callee code (RemoveFromCreationList / virtual RemoveFromFelonyManager on a garbage m_piCharacterInstance), the port's dispatch does not; dtor body matches asm. All other 90 functions PASS/UNTESTED
// bucket: broken   PS2 file: Projects/Driver4/Life/Actors/CLifeActor_Character.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/CLifeActor_Character.cpp
#include "dpl.h"
#include "vu0_math.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1908b8 CLifeActor_Character::CLifeActor_Character
// The PS2 inlines CWeapon's constructor with other arguments; the real CWeapon() would call
// CWeapon::Initialise (and so IsCheatActive) an extra time. Copy-construct from raw bytes instead:
// that only sets the vtable and runs no user code (every field is written below).
alignas(CWeapon) static unsigned char s_weaponRaw[sizeof(CWeapon)];
CLifeActor_Character::CLifeActor_Character() : m_weapon(reinterpret_cast<const CWeapon &>(s_weaponRaw)) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	m_created = false;
	// m_weapon: inlined CWeapon constructor with the era's default weapon, then CWeapon::Initialise
	IWeaponsStore *store = (IWeaponsStore *)_7hamster_g_aSingletons[ESingletonType_WeaponsStore];
	EWeapons weaponType = (((CCharacterCategoryManager *)_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager])->GetEra() == ECCMEra_Now)
	    ? (EWeapons)8 : (EWeapons)1;
	struct WeaponData *weaponDataPtr = &store->weaponData(weaponType);
	m_weapon.m_bInfiniteClips = true;
	m_weapon.m_totalAmmo = 0;
	m_weapon.m_ammo = 0;
	m_weapon.m_fireCounter = 0;
	m_weapon.m_accuracyCounter = 0;
	m_weapon.m_weaponData = weaponDataPtr;
	m_weapon.CWeapon::Initialise(weaponDataPtr, 999, true, 0);
	// MAv2 m_spoolPosition: y is zeroed first and its value spread into the vectors below; x is zeroed later
	m_spoolPosition.m_Vector.v[1] = 0.0f;
	float zero = m_spoolPosition.m_Vector.v[1];
	{
		float v[4];
		v[0] = zero; v[1] = zero; v[2] = zero; v[3] = zero;
		memcpy(&m_positionChangePerGameStep.m_Vector, v, 16);
		v[3] = 1.0f;
		memcpy(&m_targetPosition.m_Vector, v, 16);
		memcpy(&m_initialPosition.m_Vector, v, 16);
	}
	m_spoolPosition.m_Vector.v[0] = 0.0f;
	// the 15 call-back stacks (inlined fuz::fixed_list constructor): empty list, allocator at its first node
#define LIFE_CB_INIT(list) \
	(list).m_allocator.m_next_free = (struct fixed_list_node_pointers *)&(list); \
	(list).m_allocator.m_num_freed = 0; \
	(list).m_allocator.m_size = 0; \
	(list).m_end.prev = &(list).m_end; \
	(list).m_end.next = &(list).m_end;
	LIFE_CB_INIT(m_positionCallBackStack)
	LIFE_CB_INIT(m_positionChangePerGameStepCallBackStack)
	LIFE_CB_INIT(m_constrainPositionChangeCallBackStack)
	LIFE_CB_INIT(m_physicsObjectTypesCallBackStack)
	LIFE_CB_INIT(m_headingCallBackStack)
	LIFE_CB_INIT(m_headingChangePerGameStepCallBackStack)
	LIFE_CB_INIT(m_crouchCallBackStack)
	LIFE_CB_INIT(m_strafeAndWeaponDrawnCallBackStack)
	LIFE_CB_INIT(m_shootIfWeaponDrawnCallBackStack)
	LIFE_CB_INIT(m_meleeCallBackStack)
	LIFE_CB_INIT(m_weaponDrawnCallBackStack)
	LIFE_CB_INIT(m_vehiclePtrCallBackStack)
	LIFE_CB_INIT(m_vehicleDoorCallBackStack)
	LIFE_CB_INIT(m_targetPositionCallBackStack)
	LIFE_CB_INIT(m_targetInaccuracyCallBackStack)
#undef LIFE_CB_INIT
	m_stepsSincelastFired = -1;
	m_defaultPhysicsObjectTypes = (EPhysicsObjectTypes)4;   // ePHOTDynamics
	m_targetInaccuracy = zero;
	m_health = 1.0f;
	m_defaultCollisionType = (ECollisionType)2;              // ccmOBJECT_COLLISION_ONLY
	m_vehiclePtr.m_pPointer = nullptr;
	m_initialGameStepIndex = 0;
	m_vehicleDoor = (EVehicleDoor)0;                          // EVehicleDoor_FrontLeft
	m_initialHeading = zero;
	m_headingChangePerGameStep = zero;
	m_constrainPositionChange = false;
	m_crouch = false;
	m_cowerIfCrouched = false;
	m_strafeAndWeaponDrawn = false;
	m_shootIfWeaponDrawn = false;
	m_melee = false;
	m_weaponDrawn = false;
	m_arrested = false;
}

// 0x190be8 CLifeActor_Character::~CLifeActor_Character
CLifeActor_Character::~CLifeActor_Character() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeActor_Character *pToCopy;
	// struct CLifeActor_Character *from;
	// struct CLifeActor_Character *p;
	// struct ILifeActor *from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_const_Life__Actor__Character__TargetInaccuracyCallBackClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_const_Life__Actor__Character__TargetPositionCallBackClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_const_Life__Actor__Character__VehicleDoorCallBackClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_const_Life__Actor__Character__VehiclePtrCallBackClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_const_Life__Actor__Character__WeaponDrawnCallBackClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_const_Life__Actor__Character__MeleeCallBackClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_const_Life__Actor__Character__ShootIfWeaponDrawnCallBackClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_const_Life__Actor__Character__StrafeAndWeaponDrawnCallBackClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_const_Life__Actor__Character__CrouchCallBackClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_const_Life__Actor__Character__HeadingChangePerGameStepCallBackClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_const_Life__Actor__Character__HeadingCallBackClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_const_Life__Actor__Character__PhysicsObjectTypesCallBackClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_const_Life__Actor__Character__ConstrainPositionChangeCallBackClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_const_Life__Actor__Character__PositionChangePerGameStepCallBackClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_const_Life__Actor__Character__PositionCallBackClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// int __in_chrg;
  ILifeInstance_Character *pIVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  fixed_list_node_pointers *pfVar5;
  fixed_list_node_pointers *pfVar6;
  fixed_list_node_pointers *pfVar7;
  fixed_list_node_pointers *pfVar8;
  fixed_list_node_pointers *pfVar9;
  fixed_list_node_pointers *pfVar10;
  fixed_list_node_pointers *pfVar11;
  fixed_list_node_pointers *pfVar12;
  fixed_list_node_pointers *pfVar13;
  CLifeInstances *this_00;
  fixed_list_node_pointers *pfVar14;
  fixed_list_node_pointers *pfVar15;
  fixed_list_node_pointers *pfVar16;
  fixed_list_node_pointers *pfVar17;
  CAutoPtr_ILifeEntity_int_ entity;
  fixed_list_node_pointers *pfVar18;
  fixed_list_node_pointers *pfVar19;
  fixed_list_node_pointers *pfVar20;
  fixed_list_node_pointers *pfVar21;
  fixed_list_node_pointers *pfVar22;
  fixed_list_node_pointers *pfVar23;
  fixed_list_node_pointers *pfVar24;
  fixed_list_node_pointers *pfVar25;
  fixed_list_node_pointers *pfVar26;
  fixed_list_node_pointers *pfVar27;
  fixed_list_node_pointers *pfVar28;
  fixed_list_node_pointers *pfVar29;

  this_00 = &getLifeInstanceManager();
  ((CLifeInstances *)(this_00))->CLifeInstances::RemoveFromCreationList(CAutoPtr_ILifeActor_int_{(decltype(CAutoPtr_ILifeActor_int_::m_pPointer))(this)});
  entity.m_pPointer = (ILifeEntity *)0x0;
  if (this != (CLifeActor_Character *)0x0) {
    entity.m_pPointer = (ILifeEntity *)this;
  }
  ((CLifeEntityManager *)(_7hamster_g_aSingletons[0xa6]))->CLifeEntityManager::UnregisterUpdate(entity);
  pIVar1 = (this->m_piCharacterInstance).m_pPointer;
  if (pIVar1 == (ILifeInstance_Character *)0x0) {
    ((SpoolableResourceManager *)(_7hamster_g_aSingletons[0x4c]))->SpoolableResourceManager::ReleaseEntity(SpooledPackageType_CharacterSkins, (SpooledEntryID)this->m_skin, &this->m_spoolPosition, ESpoolPriority_Required);
    pfVar14 = (this->m_targetInaccuracyCallBackStack).m_end.next;
  }
  else {
    (pIVar1)->RemoveFromFelonyManager();
    pfVar14 = (this->m_targetInaccuracyCallBackStack).m_end.next;
  }
                    /* inlined from Z:/SDK/fuz/fuz/container/memory_op.hpp */
  pfVar16 = &(this->m_positionChangePerGameStepCallBackStack).m_end;
  (this->m_vehiclePtr).m_pPointer = (CLifeActor_Vehicle *)0x0;
  pfVar15 = &(this->m_targetInaccuracyCallBackStack).m_end;
  pfVar19 = &(this->m_targetPositionCallBackStack).m_end;
  pfVar17 = &(this->m_positionCallBackStack).m_end;
  pfVar20 = &(this->m_vehicleDoorCallBackStack).m_end;
  pfVar21 = &(this->m_vehiclePtrCallBackStack).m_end;
  pfVar22 = &(this->m_weaponDrawnCallBackStack).m_end;
  pfVar23 = &(this->m_meleeCallBackStack).m_end;
  pfVar24 = &(this->m_shootIfWeaponDrawnCallBackStack).m_end;
  pfVar25 = &(this->m_strafeAndWeaponDrawnCallBackStack).m_end;
  pfVar29 = &(this->m_crouchCallBackStack).m_end;
  pfVar18 = &(this->m_headingChangePerGameStepCallBackStack).m_end;
  pfVar26 = &(this->m_headingCallBackStack).m_end;
  pfVar27 = &(this->m_physicsObjectTypesCallBackStack).m_end;
  pfVar28 = &(this->m_constrainPositionChangeCallBackStack).m_end;
  if (pfVar14 != pfVar15) {
    for (pfVar14 = pfVar14->next; pfVar14 != pfVar15; pfVar14 = pfVar14->next) {
    }
  }
  pfVar14 = (this->m_constrainPositionChangeCallBackStack).m_end.next;
  pfVar15 = (this->m_targetPositionCallBackStack).m_end.next;
  pfVar2 = (this->m_vehicleDoorCallBackStack).m_end.next;
  pfVar3 = (this->m_vehiclePtrCallBackStack).m_end.next;
  pfVar4 = (this->m_weaponDrawnCallBackStack).m_end.next;
  pfVar5 = (this->m_meleeCallBackStack).m_end.next;
  pfVar6 = (this->m_shootIfWeaponDrawnCallBackStack).m_end.next;
  pfVar7 = (this->m_strafeAndWeaponDrawnCallBackStack).m_end.next;
  pfVar8 = (this->m_crouchCallBackStack).m_end.next;
  pfVar9 = (this->m_headingChangePerGameStepCallBackStack).m_end.next;
  pfVar10 = (this->m_headingCallBackStack).m_end.next;
  pfVar11 = (this->m_physicsObjectTypesCallBackStack).m_end.next;
  pfVar12 = (this->m_positionChangePerGameStepCallBackStack).m_end.next;
  pfVar13 = (this->m_positionCallBackStack).m_end.next;
  if (pfVar15 != pfVar19) {
    for (pfVar15 = pfVar15->next; pfVar15 != pfVar19; pfVar15 = pfVar15->next) {
    }
  }
  if (pfVar2 != pfVar20) {
    for (pfVar15 = pfVar2->next; pfVar15 != pfVar20; pfVar15 = pfVar15->next) {
    }
  }
  if (pfVar3 != pfVar21) {
    for (pfVar15 = pfVar3->next; pfVar15 != pfVar21; pfVar15 = pfVar15->next) {
    }
  }
  if (pfVar4 != pfVar22) {
    for (pfVar15 = pfVar4->next; pfVar15 != pfVar22; pfVar15 = pfVar15->next) {
    }
  }
  if (pfVar5 != pfVar23) {
    for (pfVar15 = pfVar5->next; pfVar15 != pfVar23; pfVar15 = pfVar15->next) {
    }
  }
  if (pfVar6 != pfVar24) {
    for (pfVar15 = pfVar6->next; pfVar15 != pfVar24; pfVar15 = pfVar15->next) {
    }
  }
  if (pfVar7 != pfVar25) {
    for (pfVar15 = pfVar7->next; pfVar15 != pfVar25; pfVar15 = pfVar15->next) {
    }
  }
  if (pfVar8 != pfVar29) {
    for (pfVar15 = pfVar8->next; pfVar15 != pfVar29; pfVar15 = pfVar15->next) {
    }
  }
  if (pfVar9 != pfVar18) {
    for (pfVar15 = pfVar9->next; pfVar15 != pfVar18; pfVar15 = pfVar15->next) {
    }
  }
  if (pfVar10 != pfVar26) {
    for (pfVar15 = pfVar10->next; pfVar15 != pfVar26; pfVar15 = pfVar15->next) {
    }
  }
  if (pfVar11 != pfVar27) {
    for (pfVar15 = pfVar11->next; pfVar15 != pfVar27; pfVar15 = pfVar15->next) {
    }
  }
  if (pfVar14 != pfVar28) {
    for (pfVar14 = pfVar14->next; pfVar14 != pfVar28; pfVar14 = pfVar14->next) {
    }
  }
  if (pfVar12 != pfVar16) {
    for (pfVar14 = pfVar12->next; pfVar14 != pfVar16; pfVar14 = pfVar14->next) {
    }
  }
  if (pfVar13 != pfVar17) {
    for (pfVar14 = pfVar13->next; pfVar14 != pfVar17; pfVar14 = pfVar14->next) {
    }
  }

  return;
}

// 0x191038 CLifeActor_Character::Initialise
struct CAutoPtr_ILifeActor_int_ CLifeActor_Character::Initialise(struct CAutoPtr_CLifePropertyStream_int_ piProperties, unsigned int nActorReference, uint64 uid, struct SLifeDataObjects *pDataObjects) {
	// locals in the PS2 build (incl. inlined callees):
	// int nFlags;
	// struct CAutoPtr_ILifeActor_int_ vehicleLifeActorPtr;
	// struct MAv2 pos;
	// bool bIsPresent;
	// int weaponProperty;
	// float healthProperty;
	// struct ILifeActor *p;
	// struct MAv4 startPosition;
	// struct CLifeActor_Character *pToCopy;
	// struct CLifeActor_Character *from;
	// struct CLifeActor_Character *p;
	// struct ILifeActor *from;
	// int type;
	// MAreal x;
	// MAreal y;
	// struct MAv2 result;
	// uint128_t t1;
	// uint128_t t2;
	m_fFelony = 0.0f;
	m_bAddToFelonyManager = false;
	m_piCharacterInstance.m_pPointer = nullptr;
	m_fVulnerability = 1.0f;
	m_pOwner.m_pPointer = pDataObjects->m_lifeEventData.m_pPointer;
	piProperties.m_pPointer->GetAssetID((char *)"Character Skin Type", m_skin);
	piProperties.m_pPointer->GetMatrix((char *)"Matrix", m_matrix);
	piProperties.m_pPointer->GetScalar((char *)"Initial Felony", m_fFelony);
	struct CAutoPtr_ILifeActor_int_ vehicleLifeActorPtr = {};   // null: GetActor-style out-params leave it unwritten on a miss
	vehicleLifeActorPtr.m_pPointer = nullptr;
	piProperties.m_pPointer->GetOptionalActor((char *)"Initial Vehicle", vehicleLifeActorPtr);
	m_vehiclePtr.m_pPointer = (struct CLifeActor_Vehicle *)vehicleLifeActorPtr.m_pPointer;
	piProperties.m_pPointer->GetEnum((char *)"Initial Vehicle Seat", m_originalSeat);
	int nFlags;
	piProperties.m_pPointer->GetFlags((char *)"Flags", nFlags);
	m_UID = uid;
	m_bAddToFelonyManager = ((nFlags >> 19) & 1) != 0;
	m_bCreateFromStart = (nFlags & 1) != 0;
	m_bDoNotUseIdleAnims = ((nFlags >> 21) & 1) != 0;
	m_bPlayer = ((nFlags >> 16) & 1) != 0;
	m_ePlayerNumber = m_bPlayer ? (EPlayer)0 : (EPlayer)0xefcdab0;
	if (m_bPlayer) {
		((struct CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem])->RegisterPlayerActor(
		    CAutoPtr_ILifeActor_int_{static_cast<struct ILifeActor *>(this)});
		struct MAv4 startPosition;
		if (((struct IInitialisationData *)_7hamster_g_aSingletons[ESingletonType_InitialisationData])->GetForcedStartLocation(startPosition)) {
			m_matrix.m_Matrix.col[3] = startPosition.m_Vector;
			if (m_vehiclePtr.m_pPointer != nullptr) {
				m_vehiclePtr.m_pPointer->OverrideVehicleStartPoint(startPosition);
			}
		}
		if (m_vehiclePtr.m_pPointer != nullptr) {
			int vehicleType = VEHICLE_SELECTION_HACK__GetCurrentVehicleType();
			if (vehicleType != -1) {
				m_vehiclePtr.m_pPointer->OverrideVehicleType(vehicleType);
			}
		}
		float col3[4];
		memcpy(col3, &m_matrix.m_Matrix.col[3], 16);
		((struct CLifeSystemSpoolCentre *)_7hamster_g_aSingletons[ESingletonType_LifeSystemSpoolCentre])->SetSpoolCentre(col3[0], col3[2]);
	}
	m_bCreateFromStart = (nFlags & 1) != 0;
	if (m_bPlayer) {
		m_bAddToFelonyManager = true;
	}
	struct SpoolableResourceManager *spool = (struct SpoolableResourceManager *)_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager];
	struct MAv2 pos;
	{
		float col3[4];
		memcpy(col3, &m_matrix.m_Matrix.col[3], 16);
		pos.m_Vector.v[0] = col3[0];
		pos.m_Vector.v[1] = col3[2];
	}
	bool present = spool->IsEntityPresent((SpooledPackageType)2, (SpooledEntryID)m_skin);   // SpooledPackageType_CharacterSkins
	if (!present) {
		// fall back to a default skin that is already loaded
		if (spool->IsEntityLoaded((SpooledPackageType)2, (SpooledEntryID)0x1d)) {
			m_skin = 0x1d;
		} else if (spool->IsEntityLoaded((SpooledPackageType)2, (SpooledEntryID)4)) {
			m_skin = 4;
		}
	}
	m_skinOK = present;
	m_spoolPosition = pos;
	if ((nFlags & 0x200000) != 0) {
		((struct SpoolableResourceManager *)_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager])->GetEntityPosition(
		    (SpooledPackageType)1, (SpooledEntryID)pDataObjects->m_lifeEventData.m_pPointer->m_dataObjects.m_fingerprint.m_eventID,
		    m_spoolPosition);   // SpooledPackageType_Missions
	}
	spool->RequestEntity((SpooledPackageType)2, (SpooledEntryID)m_skin, &m_spoolPosition, (ESpoolPriority)1);   // ESpoolPriority_Required
	getLifeInstanceManager().AskForInstance(CAutoPtr_ILifeActor_int_{static_cast<struct ILifeActor *>(this)}, m_bCreateFromStart);
	m_initialGameStepIndex = (unsigned int)((struct CGameTime *)_7hamster_g_aSingletons[ESingletonType_Time])->m_nGameFrame;
	{
		float v[4] = {0.0f, 0.0f, 0.0f, 0.0f};
		memcpy(&m_positionChangePerGameStep.m_Vector, v, 16);
	}
	m_initialPosition.m_Vector = m_matrix.m_Matrix.col[3];
	m_constrainPositionChange = false;
	{
		float col2[4];
		memcpy(col2, &m_matrix.m_Matrix.col[2], 16);
		m_initialHeading = maATan2(col2[0], col2[2]);
	}
	m_headingChangePerGameStep = 0.0f;
	m_crouch = false;
	m_cowerIfCrouched = false;
	m_strafeAndWeaponDrawn = false;
	int weaponProperty = -1;
	piProperties.m_pPointer->GetEnum((char *)"Weapon", weaponProperty);
	struct WeaponData *weaponData = &((IWeaponsStore *)_7hamster_g_aSingletons[ESingletonType_WeaponsStore])->weaponData((EWeapons)weaponProperty);
	{
		// m_weapon = CWeapon(weaponData, 999, true, 0): a temporary built by the inlined constructor, Initialise'd,
		// copied member-wise into m_weapon (m_weapon keeps its own vtable); the temporary's destructor is inlined.
		alignas(16) unsigned char buf[sizeof(CWeapon)];
		memcpy(buf, (void *)&m_weapon, sizeof(CWeapon));   // PC vtable pointer of a CWeapon
		CWeapon *tmp = (CWeapon *)buf;
		tmp->m_weaponData = weaponData;
		tmp->m_totalAmmo = 0;
		tmp->m_ammo = 0;
		tmp->m_bInfiniteClips = true;
		tmp->m_fireCounter = 0;
		tmp->m_accuracyCounter = 0;
		tmp->CWeapon::Initialise(weaponData, 999, true, 0);
		m_weapon.m_weaponData = tmp->m_weaponData;
		m_weapon.m_totalAmmo = tmp->m_totalAmmo;
		m_weapon.m_ammo = tmp->m_ammo;
		m_weapon.m_bInfiniteClips = tmp->m_bInfiniteClips;
		m_weapon.m_fireCounter = tmp->m_fireCounter;
		m_weapon.m_accuracyCounter = tmp->m_accuracyCounter;
	}
	m_defaultCollisionType = (ECollisionType)2;   // ccmOBJECT_COLLISION_ONLY
	m_shootIfWeaponDrawn = false;
	m_melee = false;
	m_weaponDrawn = false;
	m_vehicleDoor = (EVehicleDoor)0;
	m_targetInaccuracy = 0.0f;
	m_arrested = false;
	{
		float v[4] = {0.0f, 0.0f, 0.0f, 1.0f};
		memcpy(&m_targetPosition.m_Vector, v, 16);
	}
	m_defaultPhysicsObjectTypes = (EPhysicsObjectTypes)4;   // ePHOTDynamics
	float healthProperty = 1.0f;
	piProperties.m_pPointer->GetScalar((char *)"Initial Health", healthProperty);
	if (1.5f < healthProperty) {
		m_health = 1.5f;
	} else if (healthProperty < 0.0f) {
		m_health = 0.0f;
	} else {
		m_health = healthProperty;
	}
	((struct CLifeEntityManager *)_7hamster_g_aSingletons[ESingletonType_LifeEntityManager])->RegisterUpdate(
	    CAutoPtr_ILifeEntity_int_{static_cast<struct ILifeEntity *>(this)});
	struct CAutoPtr_ILifeActor_int_ result = {};   // null: GetActor-style out-params leave it unwritten on a miss
	result.m_pPointer = static_cast<struct ILifeActor *>(this);
	return result;
}

// 0x191500 CLifeActor_Character::CreateInstance
struct CAutoPtr_ISpoolableMissionObject_int_ CLifeActor_Character::CreateInstance() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeInstance_int_ piLI;
	// struct CWeapon weaponToHandIn;
	// creator_function_return_type p;
	// struct ILifeInstance_Character *result;
	// struct ILifeInstance_Vehicle *result;
	// struct ILifeInstance_Character *p;
	// struct ISpoolableMissionObject *from;
	struct CAutoPtr_ISpoolableMissionObject_int_ result;
	struct CAutoPtr_IQueryActorInterface_int_ vehicleAtom;
	vehicleAtom.m_pPointer = nullptr;
	if (m_vehiclePtr.m_pPointer != nullptr) {
		vehicleAtom = m_vehiclePtr.m_pPointer->QueryInterface((EActorInterface)0);   // EActorInterface_Atom
		if (vehicleAtom.m_pPointer == nullptr) {
			result.m_pPointer = nullptr;
			return result;
		}
	}
	creator_function_return_type created = hamster__CreateObject((EFactoryType)0x86);   // EFactoryType_LifeInstance_Character
	hamster__GetFactoryName((EFactoryType)0x86);
	// the factory returns the ILifeAtom_HasCreationData subobject (PS2: instance + 4)
	struct ILifeInstance_Character *instance = created == nullptr ? nullptr
	    : static_cast<struct ILifeInstance_Character *>((struct ILifeAtom_HasCreationData *)created);
	m_piCharacterInstance.m_pPointer = instance;
	instance->SetOwnerLifeEventID(m_pOwner.m_pPointer->GetLifeEventID());
	// CWeapon weaponToHandIn = m_weapon: the PS2 runs the constructor, copies the members and inlines the destructor
	alignas(16) unsigned char weaponBuffer[sizeof(struct CWeapon)];
	struct CWeapon *weaponToHandIn = new (weaponBuffer) CWeapon();
	*weaponToHandIn = m_weapon;
	{
		// the vehicle's atom interface is the ILifeAtom_HasCreationData subobject of its ILifeInstance_Vehicle (PS2: atom - 4)
		struct ILifeInstance_Vehicle *vehicleInstance = vehicleAtom.m_pPointer == nullptr ? nullptr
		    : static_cast<struct ILifeInstance_Vehicle *>((struct ILifeAtom_HasCreationData *)vehicleAtom.m_pPointer);
		struct CAutoPtr_ILifeInstance_Vehicle_int_ vehicleInstancePtr;
		vehicleInstancePtr.m_pPointer = vehicleInstance;
		struct CAutoPtr_CLifeActor_Character_int_ syncActor;
		syncActor.m_pPointer = (m_ePlayerNumber != (EPlayer)0xefcdab0) ? this : nullptr;
		m_piCharacterInstance.m_pPointer->Initialise(m_ePlayerNumber, (SpooledEntryID)(unsigned short)m_skin, m_matrix,   // vtable[14]
		    vehicleInstancePtr, m_originalSeat, m_initialGameStepIndex, m_spoolPosition, m_initialPosition,
		    m_positionChangePerGameStep, m_constrainPositionChange, m_initialHeading, m_headingChangePerGameStep,
		    m_crouch, m_cowerIfCrouched, m_strafeAndWeaponDrawn, *weaponToHandIn, m_shootIfWeaponDrawn, m_melee,
		    m_weaponDrawn, m_targetInaccuracy, m_vehicleDoor, syncActor, m_targetPosition, m_arrested, m_health);
	}
	m_vehiclePtr = actorVehiclePtr();
	if (m_bCreateFromStart) {
		Create();
	}
	m_piCharacterInstance.m_pPointer->DoNotUseIdleAnims(m_bDoNotUseIdleAnims);
	result.m_pPointer = m_piCharacterInstance.m_pPointer;
	return result;
}

// 0x191750 CLifeActor_Character::Create
bool CLifeActor_Character::Create() {
	if (m_piCharacterInstance.m_pPointer != nullptr) {
		m_piCharacterInstance.m_pPointer->Create();
		m_vehiclePtr = actorVehiclePtr();
		m_piCharacterInstance.m_pPointer->DoNotUseIdleAnims(m_bDoNotUseIdleAnims);
		m_piCharacterInstance.m_pPointer->setHealth(m_health);
		m_piCharacterInstance.m_pPointer->SetArmour(m_fVulnerability);
		m_piCharacterInstance.m_pPointer->SetUID(m_UID);
		if (m_bAddToFelonyManager) {
			static_cast<struct IFelonyRegisteredObject *>(m_piCharacterInstance.m_pPointer)->AddToFelonyManager();
			if (!(m_fFelony == 0.0f)) {
				static_cast<struct IFelonyRegisteredObject *>(m_piCharacterInstance.m_pPointer)->SetFelony(m_fFelony, (AIFelonySystemPatrolCarTypeEnum)0);
			}
		}
		m_pOwner.m_pPointer->m_debug.AddActorLogMessage(m_UID, (char *)"Character", (char *)"Enable");
	}
	m_created = true;
	return m_piCharacterInstance.m_pPointer != nullptr;
}

// 0x1918a0 CLifeActor_Character::CreateAtSafePositionNearPoint
bool CLifeActor_Character::CreateAtSafePositionNearPoint(struct MAv4 point, float heading) {
	if (m_piCharacterInstance.m_pPointer != nullptr) {
		m_piCharacterInstance.m_pPointer->Create();
		m_vehiclePtr = actorVehiclePtr();
		m_piCharacterInstance.m_pPointer->DoNotUseIdleAnims(m_bDoNotUseIdleAnims);
		m_piCharacterInstance.m_pPointer->setHealth(m_health);
		m_piCharacterInstance.m_pPointer->SetArmour(m_fVulnerability);
		m_piCharacterInstance.m_pPointer->SetUID(m_UID);
		m_piCharacterInstance.m_pPointer->CreateAtSafePositionNearPoint(point, heading);
		if (m_bAddToFelonyManager) {
			static_cast<struct IFelonyRegisteredObject *>(m_piCharacterInstance.m_pPointer)->AddToFelonyManager();
			if (!(m_fFelony == 0.0f)) {
				static_cast<struct IFelonyRegisteredObject *>(m_piCharacterInstance.m_pPointer)->SetFelony(m_fFelony, (AIFelonySystemPatrolCarTypeEnum)0);
			}
		}
		m_pOwner.m_pPointer->m_debug.AddActorLogMessage(m_UID, (char *)"Character", (char *)"Enable");
	}
	m_created = true;
	return m_piCharacterInstance.m_pPointer != nullptr;
}

// inlined QueryInterface of the character instance: the IQueryActorInterface base for each supported interface
static struct IQueryActorInterface *CharacterInstanceQuery(struct ILifeInstance_Character *p, EActorInterface eInterface) {
	switch ((uint32)eInterface) {
	case EActorInterface_Atom:
		return static_cast<struct IQueryActorInterface *>(static_cast<struct ILifeInstance *>(static_cast<struct ILifeAtom_HasCreationData *>(p)));
	case EActorInterface_GetPosition:
		return static_cast<struct IQueryActorInterface *>(static_cast<struct QueryGameInterface_IGetPosition_ *>(p));
	case EActorInterface_MovingObject:
		return static_cast<struct IQueryActorInterface *>(static_cast<struct QueryGameInterface_IMovingObject_ *>(p));
	case EActorInterface_FelonyRegisteredObject:
		return static_cast<struct IQueryActorInterface *>(static_cast<struct QueryGameInterface_IFelonyRegisteredObject_ *>(p));
	case EActorInterface_GetPhysicsObject:
		return static_cast<struct IQueryActorInterface *>(static_cast<struct QueryGameInterface_IGetPhysicsObject_ *>(p));
	default:
		return nullptr;
	}
}

// 0x191a28 CLifeActor_Character::QueryInterface
struct CAutoPtr_IQueryActorInterface_int_ CLifeActor_Character::QueryInterface(EActorInterface eInterface) {
	// locals in the PS2 build (incl. inlined callees):
	// struct ILifeInstance_Character *p;
	return CAutoPtr_IQueryActorInterface_int_{CharacterInstanceQuery(m_piCharacterInstance.m_pPointer, eInterface)};
}

// 0x191aa8 CLifeActor_Character::QueryInterface
struct CAutoPtr_const_IQueryActorInterface_int_ CLifeActor_Character::QueryInterface__c(EActorInterface eInterface) {
	// locals in the PS2 build (incl. inlined callees):
	// struct ILifeInstance_Character *p;
	return CAutoPtr_const_IQueryActorInterface_int_{CharacterInstanceQuery(m_piCharacterInstance.m_pPointer, eInterface)};
}

// 0x191b28 CLifeActor_Character::Update
int CLifeActor_Character::Update() {
	// locals in the PS2 build (incl. inlined callees):
	// EPhysicsObjectTypes physicsObjectTypes;
	// ECollisionType collisionType;
	// bool desiredMove;
	// struct CAutoPtr_CLifeActor_Vehicle_int_ vehiclePtr;
	// struct MAv4 playersPosition;
	// bool isIncapacitated;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal x;
	// float result;
	// int128_t vec1;
	// struct CAutoPtr_ILifeInstance_Vehicle_int_ beforeStepInstanceVehiclePtr;
	// struct CAutoPtr_ILifeInstance_Vehicle_int_ afterStepInstanceVehiclePtr;
	// struct MAv4 afterStepPosition;
	// MAreal result;
	// struct MAv2 result;
	// struct MAv4 positionAfterStep;
	// struct MAv2 positionChange2d;
	if (!m_created) {
		return 1;
	}
	m_stepsSincelastFired = m_stepsSincelastFired + 1;
	if (((struct CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem])->m_characterManagerStepCounter != 0) {
		return 1;
	}
	if (m_bPlayer) {
		return 1;
	}
	struct IPlayer *player = ((struct CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem])->GetPlayer((EPlayer)0);
	// set when a position / position-change / constrain call-back drives this character
	int scripted = 0;
	unsigned int gameStepIndex = (unsigned int)((struct CGameTime *)_7hamster_g_aSingletons[ESingletonType_Time])->m_nGameFrame;
	ECollisionType collisionType = m_defaultCollisionType;
	EPhysicsObjectTypes physicsObjectTypes = m_defaultPhysicsObjectTypes;
	struct MAv4 startPosition = position(gameStepIndex);
	m_initialPosition = startPosition;
	if (positionCallBackPtr().m_pPointer != nullptr) {
		scripted = 1;
		m_initialPosition = positionCallBackPtr().m_pPointer->lifeActorCharacterPositionCallBack(gameStepIndex);
	}
	{
		float v[4] = {0.0f, 0.0f, 0.0f, 0.0f};
		memcpy(&m_positionChangePerGameStep.m_Vector, v, 16);
	}
	if (positionChangePerGameStepCallBackPtr().m_pPointer != nullptr) {
		scripted = 1;
		m_positionChangePerGameStep = positionChangePerGameStepCallBackPtr().m_pPointer->lifeActorCharacterPositionChangePerGameStepCallBack(gameStepIndex);
	}
	m_constrainPositionChange = false;
	if (constrainPositionChangeCallBackPtr().m_pPointer != nullptr) {
		scripted = 1;
		m_constrainPositionChange = constrainPositionChangeCallBackPtr().m_pPointer->lifeActorCharacterConstrainPositionChangeCallBack(gameStepIndex);
	}
	if (physicsObjectTypesCallBackPtr().m_pPointer != nullptr) {
		physicsObjectTypes = physicsObjectTypesCallBackPtr().m_pPointer->lifeActorCharacterPhysicsObjectTypesCallBack(collisionType);
	}
	m_initialHeading = heading(gameStepIndex);
	if (headingCallBackPtr().m_pPointer != nullptr) {
		m_initialHeading = headingCallBackPtr().m_pPointer->lifeActorCharacterHeadingCallBack(gameStepIndex);
	}
	m_headingChangePerGameStep = 0.0f;
	if (headingChangePerGameStepCallBackPtr().m_pPointer != nullptr) {
		m_headingChangePerGameStep = headingChangePerGameStepCallBackPtr().m_pPointer->lifeActorCharacterHeadingChangePerGameStepCallBack(gameStepIndex);
	}
	m_crouch = false;
	m_cowerIfCrouched = false;
	if (crouchCallBackPtr().m_pPointer != nullptr) {
		m_crouch = crouchCallBackPtr().m_pPointer->lifeActorCharacterCrouchCallBack(gameStepIndex, m_cowerIfCrouched);
	}
	m_strafeAndWeaponDrawn = false;
	if (strafeAndWeaponDrawnCallBackPtr().m_pPointer != nullptr) {
		m_strafeAndWeaponDrawn = strafeAndWeaponDrawnCallBackPtr().m_pPointer->lifeActorCharacterStrafeAndWeaponDrawnCallBack(gameStepIndex);
	}
	m_weaponDrawn = false;
	if (weaponDrawnCallBackPtr().m_pPointer != nullptr) {
		m_weaponDrawn = weaponDrawnCallBackPtr().m_pPointer->lifeActorCharacterWeaponDrawnCallBack(gameStepIndex);
	}
	m_targetInaccuracy = 0.0f;
	if (targetInaccuracyCallBackPtr().m_pPointer != nullptr) {
		m_targetInaccuracy = targetInaccuracyCallBackPtr().m_pPointer->lifeActorCharacterTargetInaccuracyCallBack(gameStepIndex);
	}
	m_melee = false;
	if (meleeCallBackPtr().m_pPointer != nullptr) {
		m_melee = meleeCallBackPtr().m_pPointer->lifeActorCharacterMeleeCallBack(gameStepIndex);
	}
	struct CAutoPtr_CLifeActor_Vehicle_int_ vehicle = actorVehiclePtr();
	if (vehiclePtrCallBackPtr().m_pPointer != nullptr) {
		vehicle = vehiclePtrCallBackPtr().m_pPointer->lifeActorCharacterVehiclePtrCallBack(gameStepIndex);
	}
	m_vehicleDoor = vehicleDoor();
	if (vehicleDoorCallBackPtr().m_pPointer != nullptr) {
		m_vehicleDoor = vehicleDoorCallBackPtr().m_pPointer->lifeActorCharacterVehicleDoorCallBack(gameStepIndex);
	}
	{
		float v[4] = {0.0f, 0.0f, 0.0f, 1.0f};
		memcpy(&m_targetPosition.m_Vector, v, 16);
	}
	if (targetPositionCallBackPtr().m_pPointer != nullptr) {
		m_targetPosition = targetPositionCallBackPtr().m_pPointer->lifeActorCharacterTargetPositionCallBack(gameStepIndex);
	} else {
		// default target: 3 m ahead along the heading, 1.26 m up (VU0 table sine / cosine)
		float s = vu0_sin(m_initialHeading) * 3.0f;
		float c = vu0_cos(m_initialHeading) * 3.0f;
		float p[4];
		memcpy(p, &m_initialPosition.m_Vector, 16);
		float t[4];
		t[0] = p[0] + s;
		t[1] = p[1] + 1.26f;   // 0x3fa147ae
		t[2] = p[2] + c;
		t[3] = p[3] + 0.0f;
		memcpy(&m_targetPosition.m_Vector, t, 16);
	}
	struct MAv4 playersPosition = player->GetPosition();
	// (the PS2 also normalises target - initial position here into a local that is never read)
	m_shootIfWeaponDrawn = false;
	if (shootIfWeaponDrawnCallBackPtr().m_pPointer != nullptr) {
		bool shoot = shootIfWeaponDrawnCallBackPtr().m_pPointer->lifeActorCharacterShootIfWeaponDrawnCallBack(gameStepIndex);
		m_shootIfWeaponDrawn = shoot;
		if (shoot) {
			m_stepsSincelastFired = 0;
		}
	}
	if (!m_bPlayer) {
		DealWtihPlayerCollision(playersPosition, m_initialPosition, m_positionChangePerGameStep);
	}
	bool stunned = false;   // meleed or ballistic: no own movement this step
	struct ILifeInstance_Character *instance = m_piCharacterInstance.m_pPointer;
	if (instance != nullptr && instance->GetCharacter() != nullptr) {
		if (instance->GetCharacter()->IsMeleed()) {
			stunned = true;
		} else if (instance->GetCharacter()->IsBallistic()) {
			stunned = true;
		}
		if (instance->GetCharacter()->CanTarget(m_targetPosition)) {
			m_shootIfWeaponDrawn = m_shootIfWeaponDrawn != false;
		} else {
			m_shootIfWeaponDrawn = false;
		}
	}
	if (stunned) {
		m_headingChangePerGameStep = 0.0f;
		float v[4] = {0.0f, 0.0f, 0.0f, 0.0f};
		memcpy(&m_positionChangePerGameStep.m_Vector, v, 16);
	}
	if (m_piCharacterInstance.m_pPointer == nullptr) {
		if (m_shootIfWeaponDrawn && m_weapon.CWeapon::CanShoot()) {
			m_weapon.CWeapon::Shoot();
		}
	} else {
		struct CAutoPtr_ILifeInstance_Vehicle_int_ oldVehicleInstance = m_piCharacterInstance.m_pPointer->instanceVehiclePtr();
		struct CAutoPtr_ILifeInstance_Vehicle_int_ vehicleInstance;
		vehicleInstance.m_pPointer = vehicle.m_pPointer != nullptr ? vehicle.m_pPointer->m_piVehicleInstance.m_pPointer : nullptr;
		bool constrain = stunned ? false : (m_constrainPositionChange != false);
		AIColliderVectorClass &colliders = _Q34Life5Actor9Character_AIColliderVector;
		// dpl.h: the AIColliderArray parameter's type was lost (another `Class`): the PS2 passes the collider vector
		m_piCharacterInstance.m_pPointer->step(gameStepIndex, m_initialPosition, m_positionChangePerGameStep, constrain,
		    physicsObjectTypes, collisionType, m_initialHeading, m_headingChangePerGameStep, m_crouch, m_cowerIfCrouched,
		    m_strafeAndWeaponDrawn, m_shootIfWeaponDrawn, m_melee, m_weaponDrawn, m_targetInaccuracy, vehicleInstance,
		    m_vehicleDoor, m_targetPosition, m_arrested, m_weapon, (unsigned int)colliders.m_size,
		    (struct AI__Road__Class *)(void *)&colliders);
		struct CAutoPtr_ILifeInstance_Vehicle_int_ newVehicleInstance = m_piCharacterInstance.m_pPointer->instanceVehiclePtr();
		if (newVehicleInstance.m_pPointer != oldVehicleInstance.m_pPointer) {
			if (newVehicleInstance.m_pPointer == nullptr) {
				m_vehiclePtr.m_pPointer = nullptr;
			} else {
				m_vehiclePtr.m_pPointer = (struct CLifeActor_Vehicle *)lifeSystemSearch__FindActorFromVehicleInstance(newVehicleInstance).m_pPointer;
			}
		}
		if (1e-05f < health() && (uint32_t)colliders.m_size < 0x40) {
			struct MAv4 here = position(gameStepIndex);
			float h[4];
			memcpy(h, &here.m_Vector, 16);
			struct MAv2 position2d;
			position2d.m_Vector.v[0] = h[0];
			position2d.m_Vector.v[1] = h[2];
			alignas(16) unsigned char colliderBuf[sizeof(struct AI__Collider__Class)];
			struct AI__Collider__Class *collider = new (colliderBuf) AI__Collider__Class(position2d, h[1], h[1] + 1.8f, 0.35f);
			uint32_t size = (uint32_t)colliders.m_size;
			if (size < 0x40) {
				memcpy(&colliders.m_array[size * 3], collider, 24);
				colliders.m_size = size + 1;
			}
		}
		if (scripted == 0) {
			struct CCharacter *character = m_piCharacterInstance.m_pPointer->GetCharacter();
			if (character != nullptr) {
				struct MAv4 now = character->GetPosition();
				float n[4], s[4];
				memcpy(n, &now.m_Vector, 16);
				memcpy(s, &startPosition.m_Vector, 16);
				float dx = n[0] - s[0];
				float dz = n[2] - s[2];
				if (1e-05f < dx * dx + dz * dz) {
					// it has been moved by something else: collide with everything from now on
					m_defaultCollisionType = (ECollisionType)0;            // ccmOBJECT_AND_LINE_COLLISION
					m_defaultPhysicsObjectTypes = (EPhysicsObjectTypes)5;  // ePHOTStaticsAndDynamics
				}
			}
		}
	}
	m_weapon.CWeapon::Step();
	return 1;
}

// 0x192478 CLifeActor_Character::pushPositionCallBackPtr
void CLifeActor_Character::pushPositionCallBackPtr(struct CAutoPtr_const_Life__Actor__Character__PositionCallBackClass_int_ positionCallBackPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// PositionCallBackIterator i;
	// struct fixed_node_hamster__CAutoPtr_const_Life__Actor__Character__PositionCallBackClass_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_hamster__CAutoPtr_const_Life__Actor__Character__PositionCallBackClass_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
  size_t sVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  if (4 < (this->m_positionCallBackStack).m_allocator.m_size) {
    pfVar3 = (this->m_positionCallBackStack).m_end.prev;
    pfVar4 = pfVar3->prev;
    pfVar3->prev = (this->m_positionCallBackStack).m_allocator.m_next_free;
    (this->m_positionCallBackStack).m_allocator.m_next_free = pfVar3;
    sVar1 = (this->m_positionCallBackStack).m_allocator.m_size;
    (this->m_positionCallBackStack).m_allocator.m_num_freed =
         (this->m_positionCallBackStack).m_allocator.m_num_freed + 1;
    (this->m_positionCallBackStack).m_allocator.m_size = sVar1 - 1;
    pfVar4->next = &(this->m_positionCallBackStack).m_end;
    (this->m_positionCallBackStack).m_end.prev = pfVar4;
  }
  pfVar3 = (this->m_positionCallBackStack).m_end.next;
  pfVar4 = &(this->m_positionCallBackStack).m_end;
  if (pfVar3 == pfVar4) {
LAB_001924f0:
    pfVar3 = (this->m_positionCallBackStack).m_allocator.m_next_free;
    if ((this->m_positionCallBackStack).m_allocator.m_num_freed == 0) {
      pfVar3[1].prev = (fixed_list_node_pointers *)positionCallBackPtr.m_pPointer;
      (this->m_positionCallBackStack).m_allocator.m_next_free =
           (fixed_list_node_pointers *)&pfVar3[1].next;
    }
    else {
      pfVar4 = ((this->m_positionCallBackStack).m_allocator.m_next_free)->prev;
      pfVar3[1].prev = (fixed_list_node_pointers *)positionCallBackPtr.m_pPointer;
      (this->m_positionCallBackStack).m_allocator.m_next_free = pfVar4;
      (this->m_positionCallBackStack).m_allocator.m_num_freed =
           (this->m_positionCallBackStack).m_allocator.m_num_freed - 1;
    }
    (this->m_positionCallBackStack).m_allocator.m_size =
         (this->m_positionCallBackStack).m_allocator.m_size + 1;
    pfVar3->prev = &(this->m_positionCallBackStack).m_end;
    pfVar3->next = (this->m_positionCallBackStack).m_end.next;
    ((this->m_positionCallBackStack).m_end.next)->prev = pfVar3;
    (this->m_positionCallBackStack).m_end.next = pfVar3;
  }
  else {
    pfVar2 = pfVar3[1].prev;
    while (pfVar2 != (fixed_list_node_pointers *)positionCallBackPtr.m_pPointer) {
      pfVar3 = pfVar3->next;
      if (pfVar3 == pfVar4) goto LAB_001924f0;
      pfVar2 = pfVar3[1].prev;
    }
  }
  return;
}

// 0x192560 CLifeActor_Character::pushPositionChangePerGameStepCallBackPtr
void CLifeActor_Character::pushPositionChangePerGameStepCallBackPtr(struct CAutoPtr_const_Life__Actor__Character__PositionChangePerGameStepCallBackClass_int_ positionChangePerGameStepCallBackPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// PositionChangePerGameStepCallBackIterator i;
	// struct fixed_node_hamster__CAutoPtr_const_Life__Actor__Character__PositionChangePerGameStepCallBackClass_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_hamster__CAutoPtr_const_Life__Actor__Character__PositionChangePerGameStepCallBackClass_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
  size_t sVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  if (4 < (this->m_headingCallBackStack).m_allocator.m_size) {
    pfVar3 = (this->m_headingCallBackStack).m_end.prev;
    pfVar4 = pfVar3->prev;
    pfVar3->prev = (this->m_headingCallBackStack).m_allocator.m_next_free;
    (this->m_headingCallBackStack).m_allocator.m_next_free = pfVar3;
    sVar1 = (this->m_headingCallBackStack).m_allocator.m_size;
    (this->m_headingCallBackStack).m_allocator.m_num_freed =
         (this->m_headingCallBackStack).m_allocator.m_num_freed + 1;
    (this->m_headingCallBackStack).m_allocator.m_size = sVar1 - 1;
    pfVar4->next = &(this->m_headingCallBackStack).m_end;
    (this->m_headingCallBackStack).m_end.prev = pfVar4;
  }
  pfVar3 = (this->m_positionChangePerGameStepCallBackStack).m_end.next;
  pfVar4 = &(this->m_positionChangePerGameStepCallBackStack).m_end;
  if (pfVar3 == pfVar4) {
LAB_001925d8:
    pfVar3 = (this->m_positionChangePerGameStepCallBackStack).m_allocator.m_next_free;
    if ((this->m_positionChangePerGameStepCallBackStack).m_allocator.m_num_freed == 0) {
      pfVar3[1].prev = (fixed_list_node_pointers *)positionChangePerGameStepCallBackPtr.m_pPointer;
      (this->m_positionChangePerGameStepCallBackStack).m_allocator.m_next_free =
           (fixed_list_node_pointers *)&pfVar3[1].next;
    }
    else {
      pfVar4 = ((this->m_positionChangePerGameStepCallBackStack).m_allocator.m_next_free)->prev;
      pfVar3[1].prev = (fixed_list_node_pointers *)positionChangePerGameStepCallBackPtr.m_pPointer;
      (this->m_positionChangePerGameStepCallBackStack).m_allocator.m_next_free = pfVar4;
      (this->m_positionChangePerGameStepCallBackStack).m_allocator.m_num_freed =
           (this->m_positionChangePerGameStepCallBackStack).m_allocator.m_num_freed - 1;
    }
    (this->m_positionChangePerGameStepCallBackStack).m_allocator.m_size =
         (this->m_positionChangePerGameStepCallBackStack).m_allocator.m_size + 1;
    pfVar3->prev = &(this->m_positionChangePerGameStepCallBackStack).m_end;
    pfVar3->next = (this->m_positionChangePerGameStepCallBackStack).m_end.next;
    ((this->m_positionChangePerGameStepCallBackStack).m_end.next)->prev = pfVar3;
    (this->m_positionChangePerGameStepCallBackStack).m_end.next = pfVar3;
  }
  else {
    pfVar2 = pfVar3[1].prev;
    while (pfVar2 != (fixed_list_node_pointers *)positionChangePerGameStepCallBackPtr.m_pPointer) {
      pfVar3 = pfVar3->next;
      if (pfVar3 == pfVar4) goto LAB_001925d8;
      pfVar2 = pfVar3[1].prev;
    }
  }
  return;
}

// 0x192648 CLifeActor_Character::pushConstrainPositionChangeCallBackPtr
void CLifeActor_Character::pushConstrainPositionChangeCallBackPtr(struct CAutoPtr_const_Life__Actor__Character__ConstrainPositionChangeCallBackClass_int_ constrainPositionChangeCallBackPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// ConstrainPositionChangeCallBackIterator i;
	// struct fixed_node_hamster__CAutoPtr_const_Life__Actor__Character__ConstrainPositionChangeCallBackClass_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_hamster__CAutoPtr_const_Life__Actor__Character__ConstrainPositionChangeCallBackClass_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
  size_t sVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  if (4 < (this->m_headingCallBackStack).m_allocator.m_size) {
    pfVar3 = (this->m_headingCallBackStack).m_end.prev;
    pfVar4 = pfVar3->prev;
    pfVar3->prev = (this->m_headingCallBackStack).m_allocator.m_next_free;
    (this->m_headingCallBackStack).m_allocator.m_next_free = pfVar3;
    sVar1 = (this->m_headingCallBackStack).m_allocator.m_size;
    (this->m_headingCallBackStack).m_allocator.m_num_freed =
         (this->m_headingCallBackStack).m_allocator.m_num_freed + 1;
    (this->m_headingCallBackStack).m_allocator.m_size = sVar1 - 1;
    pfVar4->next = &(this->m_headingCallBackStack).m_end;
    (this->m_headingCallBackStack).m_end.prev = pfVar4;
  }
  pfVar3 = (this->m_constrainPositionChangeCallBackStack).m_end.next;
  pfVar4 = &(this->m_constrainPositionChangeCallBackStack).m_end;
  if (pfVar3 == pfVar4) {
LAB_001926c0:
    pfVar3 = (this->m_constrainPositionChangeCallBackStack).m_allocator.m_next_free;
    if ((this->m_constrainPositionChangeCallBackStack).m_allocator.m_num_freed == 0) {
      pfVar3[1].prev = (fixed_list_node_pointers *)constrainPositionChangeCallBackPtr.m_pPointer;
      (this->m_constrainPositionChangeCallBackStack).m_allocator.m_next_free =
           (fixed_list_node_pointers *)&pfVar3[1].next;
    }
    else {
      pfVar4 = ((this->m_constrainPositionChangeCallBackStack).m_allocator.m_next_free)->prev;
      pfVar3[1].prev = (fixed_list_node_pointers *)constrainPositionChangeCallBackPtr.m_pPointer;
      (this->m_constrainPositionChangeCallBackStack).m_allocator.m_next_free = pfVar4;
      (this->m_constrainPositionChangeCallBackStack).m_allocator.m_num_freed =
           (this->m_constrainPositionChangeCallBackStack).m_allocator.m_num_freed - 1;
    }
    (this->m_constrainPositionChangeCallBackStack).m_allocator.m_size =
         (this->m_constrainPositionChangeCallBackStack).m_allocator.m_size + 1;
    pfVar3->prev = &(this->m_constrainPositionChangeCallBackStack).m_end;
    pfVar3->next = (this->m_constrainPositionChangeCallBackStack).m_end.next;
    ((this->m_constrainPositionChangeCallBackStack).m_end.next)->prev = pfVar3;
    (this->m_constrainPositionChangeCallBackStack).m_end.next = pfVar3;
  }
  else {
    pfVar2 = pfVar3[1].prev;
    while (pfVar2 != (fixed_list_node_pointers *)constrainPositionChangeCallBackPtr.m_pPointer) {
      pfVar3 = pfVar3->next;
      if (pfVar3 == pfVar4) goto LAB_001926c0;
      pfVar2 = pfVar3[1].prev;
    }
  }
  return;
}

// 0x192730 CLifeActor_Character::pushPhysicsObjectTypesCallBackPtr
void CLifeActor_Character::pushPhysicsObjectTypesCallBackPtr(struct CAutoPtr_const_Life__Actor__Character__PhysicsObjectTypesCallBackClass_int_ physicsObjectTypesCallBackPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// PhysicsObjectTypesCallBackIterator i;
	// struct fixed_node_hamster__CAutoPtr_const_Life__Actor__Character__PhysicsObjectTypesCallBackClass_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_hamster__CAutoPtr_const_Life__Actor__Character__PhysicsObjectTypesCallBackClass_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
  size_t sVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  if (4 < (this->m_headingCallBackStack).m_allocator.m_size) {
    pfVar3 = (this->m_headingCallBackStack).m_end.prev;
    pfVar4 = pfVar3->prev;
    pfVar3->prev = (this->m_headingCallBackStack).m_allocator.m_next_free;
    (this->m_headingCallBackStack).m_allocator.m_next_free = pfVar3;
    sVar1 = (this->m_headingCallBackStack).m_allocator.m_size;
    (this->m_headingCallBackStack).m_allocator.m_num_freed =
         (this->m_headingCallBackStack).m_allocator.m_num_freed + 1;
    (this->m_headingCallBackStack).m_allocator.m_size = sVar1 - 1;
    pfVar4->next = &(this->m_headingCallBackStack).m_end;
    (this->m_headingCallBackStack).m_end.prev = pfVar4;
  }
  pfVar3 = (this->m_physicsObjectTypesCallBackStack).m_end.next;
  pfVar4 = &(this->m_physicsObjectTypesCallBackStack).m_end;
  if (pfVar3 == pfVar4) {
LAB_001927a8:
    pfVar3 = (this->m_physicsObjectTypesCallBackStack).m_allocator.m_next_free;
    if ((this->m_physicsObjectTypesCallBackStack).m_allocator.m_num_freed == 0) {
      pfVar3[1].prev = (fixed_list_node_pointers *)physicsObjectTypesCallBackPtr.m_pPointer;
      (this->m_physicsObjectTypesCallBackStack).m_allocator.m_next_free =
           (fixed_list_node_pointers *)&pfVar3[1].next;
    }
    else {
      pfVar4 = ((this->m_physicsObjectTypesCallBackStack).m_allocator.m_next_free)->prev;
      pfVar3[1].prev = (fixed_list_node_pointers *)physicsObjectTypesCallBackPtr.m_pPointer;
      (this->m_physicsObjectTypesCallBackStack).m_allocator.m_next_free = pfVar4;
      (this->m_physicsObjectTypesCallBackStack).m_allocator.m_num_freed =
           (this->m_physicsObjectTypesCallBackStack).m_allocator.m_num_freed - 1;
    }
    (this->m_physicsObjectTypesCallBackStack).m_allocator.m_size =
         (this->m_physicsObjectTypesCallBackStack).m_allocator.m_size + 1;
    pfVar3->prev = &(this->m_physicsObjectTypesCallBackStack).m_end;
    pfVar3->next = (this->m_physicsObjectTypesCallBackStack).m_end.next;
    ((this->m_physicsObjectTypesCallBackStack).m_end.next)->prev = pfVar3;
    (this->m_physicsObjectTypesCallBackStack).m_end.next = pfVar3;
  }
  else {
    pfVar2 = pfVar3[1].prev;
    while (pfVar2 != (fixed_list_node_pointers *)physicsObjectTypesCallBackPtr.m_pPointer) {
      pfVar3 = pfVar3->next;
      if (pfVar3 == pfVar4) goto LAB_001927a8;
      pfVar2 = pfVar3[1].prev;
    }
  }
  return;
}

// 0x192818 CLifeActor_Character::pushHeadingCallBackPtr
void CLifeActor_Character::pushHeadingCallBackPtr(struct CAutoPtr_const_Life__Actor__Character__HeadingCallBackClass_int_ headingCallBackPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// HeadingCallBackIterator i;
	// struct fixed_node_hamster__CAutoPtr_const_Life__Actor__Character__HeadingCallBackClass_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_hamster__CAutoPtr_const_Life__Actor__Character__HeadingCallBackClass_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
  size_t sVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  if (4 < (this->m_headingCallBackStack).m_allocator.m_size) {
    pfVar3 = (this->m_headingCallBackStack).m_end.prev;
    pfVar4 = pfVar3->prev;
    pfVar3->prev = (this->m_headingCallBackStack).m_allocator.m_next_free;
    (this->m_headingCallBackStack).m_allocator.m_next_free = pfVar3;
    sVar1 = (this->m_headingCallBackStack).m_allocator.m_size;
    (this->m_headingCallBackStack).m_allocator.m_num_freed =
         (this->m_headingCallBackStack).m_allocator.m_num_freed + 1;
    (this->m_headingCallBackStack).m_allocator.m_size = sVar1 - 1;
    pfVar4->next = &(this->m_headingCallBackStack).m_end;
    (this->m_headingCallBackStack).m_end.prev = pfVar4;
  }
  pfVar3 = (this->m_headingCallBackStack).m_end.next;
  pfVar4 = &(this->m_headingCallBackStack).m_end;
  if (pfVar3 == pfVar4) {
LAB_00192890:
    pfVar3 = (this->m_headingCallBackStack).m_allocator.m_next_free;
    if ((this->m_headingCallBackStack).m_allocator.m_num_freed == 0) {
      pfVar3[1].prev = (fixed_list_node_pointers *)headingCallBackPtr.m_pPointer;
      (this->m_headingCallBackStack).m_allocator.m_next_free =
           (fixed_list_node_pointers *)&pfVar3[1].next;
    }
    else {
      pfVar4 = ((this->m_headingCallBackStack).m_allocator.m_next_free)->prev;
      pfVar3[1].prev = (fixed_list_node_pointers *)headingCallBackPtr.m_pPointer;
      (this->m_headingCallBackStack).m_allocator.m_next_free = pfVar4;
      (this->m_headingCallBackStack).m_allocator.m_num_freed =
           (this->m_headingCallBackStack).m_allocator.m_num_freed - 1;
    }
    (this->m_headingCallBackStack).m_allocator.m_size =
         (this->m_headingCallBackStack).m_allocator.m_size + 1;
    pfVar3->prev = &(this->m_headingCallBackStack).m_end;
    pfVar3->next = (this->m_headingCallBackStack).m_end.next;
    ((this->m_headingCallBackStack).m_end.next)->prev = pfVar3;
    (this->m_headingCallBackStack).m_end.next = pfVar3;
  }
  else {
    pfVar2 = pfVar3[1].prev;
    while (pfVar2 != (fixed_list_node_pointers *)headingCallBackPtr.m_pPointer) {
      pfVar3 = pfVar3->next;
      if (pfVar3 == pfVar4) goto LAB_00192890;
      pfVar2 = pfVar3[1].prev;
    }
  }
  return;
}

// 0x192900 CLifeActor_Character::pushHeadingChangePerGameStepCallBackPtr
void CLifeActor_Character::pushHeadingChangePerGameStepCallBackPtr(struct CAutoPtr_const_Life__Actor__Character__HeadingChangePerGameStepCallBackClass_int_ headingChangePerGameStepCallBackPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// HeadingChangePerGameStepCallBackIterator i;
	// struct fixed_node_hamster__CAutoPtr_const_Life__Actor__Character__HeadingChangePerGameStepCallBackClass_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_hamster__CAutoPtr_const_Life__Actor__Character__HeadingChangePerGameStepCallBackClass_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
  size_t sVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  if (4 < (this->m_headingChangePerGameStepCallBackStack).m_allocator.m_size) {
    pfVar3 = (this->m_headingChangePerGameStepCallBackStack).m_end.prev;
    pfVar4 = pfVar3->prev;
    pfVar3->prev = (this->m_headingChangePerGameStepCallBackStack).m_allocator.m_next_free;
    (this->m_headingChangePerGameStepCallBackStack).m_allocator.m_next_free = pfVar3;
    sVar1 = (this->m_headingChangePerGameStepCallBackStack).m_allocator.m_size;
    (this->m_headingChangePerGameStepCallBackStack).m_allocator.m_num_freed =
         (this->m_headingChangePerGameStepCallBackStack).m_allocator.m_num_freed + 1;
    (this->m_headingChangePerGameStepCallBackStack).m_allocator.m_size = sVar1 - 1;
    pfVar4->next = &(this->m_headingChangePerGameStepCallBackStack).m_end;
    (this->m_headingChangePerGameStepCallBackStack).m_end.prev = pfVar4;
  }
  pfVar3 = (this->m_headingChangePerGameStepCallBackStack).m_end.next;
  pfVar4 = &(this->m_headingChangePerGameStepCallBackStack).m_end;
  if (pfVar3 == pfVar4) {
LAB_00192978:
    pfVar3 = (this->m_headingChangePerGameStepCallBackStack).m_allocator.m_next_free;
    if ((this->m_headingChangePerGameStepCallBackStack).m_allocator.m_num_freed == 0) {
      pfVar3[1].prev = (fixed_list_node_pointers *)headingChangePerGameStepCallBackPtr.m_pPointer;
      (this->m_headingChangePerGameStepCallBackStack).m_allocator.m_next_free =
           (fixed_list_node_pointers *)&pfVar3[1].next;
    }
    else {
      pfVar4 = ((this->m_headingChangePerGameStepCallBackStack).m_allocator.m_next_free)->prev;
      pfVar3[1].prev = (fixed_list_node_pointers *)headingChangePerGameStepCallBackPtr.m_pPointer;
      (this->m_headingChangePerGameStepCallBackStack).m_allocator.m_next_free = pfVar4;
      (this->m_headingChangePerGameStepCallBackStack).m_allocator.m_num_freed =
           (this->m_headingChangePerGameStepCallBackStack).m_allocator.m_num_freed - 1;
    }
    (this->m_headingChangePerGameStepCallBackStack).m_allocator.m_size =
         (this->m_headingChangePerGameStepCallBackStack).m_allocator.m_size + 1;
    pfVar3->prev = &(this->m_headingChangePerGameStepCallBackStack).m_end;
    pfVar3->next = (this->m_headingChangePerGameStepCallBackStack).m_end.next;
    ((this->m_headingChangePerGameStepCallBackStack).m_end.next)->prev = pfVar3;
    (this->m_headingChangePerGameStepCallBackStack).m_end.next = pfVar3;
  }
  else {
    pfVar2 = pfVar3[1].prev;
    while (pfVar2 != (fixed_list_node_pointers *)headingChangePerGameStepCallBackPtr.m_pPointer) {
      pfVar3 = pfVar3->next;
      if (pfVar3 == pfVar4) goto LAB_00192978;
      pfVar2 = pfVar3[1].prev;
    }
  }
  return;
}

// 0x1929e8 CLifeActor_Character::pushCrouchCallBackPtr
void CLifeActor_Character::pushCrouchCallBackPtr(struct CAutoPtr_const_Life__Actor__Character__CrouchCallBackClass_int_ crouchCallBackPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// CrouchCallBackIterator i;
	// struct fixed_node_hamster__CAutoPtr_const_Life__Actor__Character__CrouchCallBackClass_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_hamster__CAutoPtr_const_Life__Actor__Character__CrouchCallBackClass_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
  size_t sVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  if (4 < (this->m_crouchCallBackStack).m_allocator.m_size) {
    pfVar3 = (this->m_crouchCallBackStack).m_end.prev;
    pfVar4 = pfVar3->prev;
    pfVar3->prev = (this->m_crouchCallBackStack).m_allocator.m_next_free;
    (this->m_crouchCallBackStack).m_allocator.m_next_free = pfVar3;
    sVar1 = (this->m_crouchCallBackStack).m_allocator.m_size;
    (this->m_crouchCallBackStack).m_allocator.m_num_freed =
         (this->m_crouchCallBackStack).m_allocator.m_num_freed + 1;
    (this->m_crouchCallBackStack).m_allocator.m_size = sVar1 - 1;
    pfVar4->next = &(this->m_crouchCallBackStack).m_end;
    (this->m_crouchCallBackStack).m_end.prev = pfVar4;
  }
  pfVar3 = (this->m_crouchCallBackStack).m_end.next;
  pfVar4 = &(this->m_crouchCallBackStack).m_end;
  if (pfVar3 == pfVar4) {
LAB_00192a60:
    pfVar3 = (this->m_crouchCallBackStack).m_allocator.m_next_free;
    if ((this->m_crouchCallBackStack).m_allocator.m_num_freed == 0) {
      pfVar3[1].prev = (fixed_list_node_pointers *)crouchCallBackPtr.m_pPointer;
      (this->m_crouchCallBackStack).m_allocator.m_next_free =
           (fixed_list_node_pointers *)&pfVar3[1].next;
    }
    else {
      pfVar4 = ((this->m_crouchCallBackStack).m_allocator.m_next_free)->prev;
      pfVar3[1].prev = (fixed_list_node_pointers *)crouchCallBackPtr.m_pPointer;
      (this->m_crouchCallBackStack).m_allocator.m_next_free = pfVar4;
      (this->m_crouchCallBackStack).m_allocator.m_num_freed =
           (this->m_crouchCallBackStack).m_allocator.m_num_freed - 1;
    }
    (this->m_crouchCallBackStack).m_allocator.m_size =
         (this->m_crouchCallBackStack).m_allocator.m_size + 1;
    pfVar3->prev = &(this->m_crouchCallBackStack).m_end;
    pfVar3->next = (this->m_crouchCallBackStack).m_end.next;
    ((this->m_crouchCallBackStack).m_end.next)->prev = pfVar3;
    (this->m_crouchCallBackStack).m_end.next = pfVar3;
  }
  else {
    pfVar2 = pfVar3[1].prev;
    while (pfVar2 != (fixed_list_node_pointers *)crouchCallBackPtr.m_pPointer) {
      pfVar3 = pfVar3->next;
      if (pfVar3 == pfVar4) goto LAB_00192a60;
      pfVar2 = pfVar3[1].prev;
    }
  }
  return;
}

// 0x192ad0 CLifeActor_Character::pushStrafeAndWeaponDrawnCallBackPtr
void CLifeActor_Character::pushStrafeAndWeaponDrawnCallBackPtr(struct CAutoPtr_const_Life__Actor__Character__StrafeAndWeaponDrawnCallBackClass_int_ strafeAndWeaponDrawnCallBackPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// StrafeAndWeaponDrawnCallBackIterator i;
	// struct fixed_node_hamster__CAutoPtr_const_Life__Actor__Character__StrafeAndWeaponDrawnCallBackClass_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_hamster__CAutoPtr_const_Life__Actor__Character__StrafeAndWeaponDrawnCallBackClass_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
  size_t sVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  if (4 < (this->m_strafeAndWeaponDrawnCallBackStack).m_allocator.m_size) {
    pfVar3 = (this->m_strafeAndWeaponDrawnCallBackStack).m_end.prev;
    pfVar4 = pfVar3->prev;
    pfVar3->prev = (this->m_strafeAndWeaponDrawnCallBackStack).m_allocator.m_next_free;
    (this->m_strafeAndWeaponDrawnCallBackStack).m_allocator.m_next_free = pfVar3;
    sVar1 = (this->m_strafeAndWeaponDrawnCallBackStack).m_allocator.m_size;
    (this->m_strafeAndWeaponDrawnCallBackStack).m_allocator.m_num_freed =
         (this->m_strafeAndWeaponDrawnCallBackStack).m_allocator.m_num_freed + 1;
    (this->m_strafeAndWeaponDrawnCallBackStack).m_allocator.m_size = sVar1 - 1;
    pfVar4->next = &(this->m_strafeAndWeaponDrawnCallBackStack).m_end;
    (this->m_strafeAndWeaponDrawnCallBackStack).m_end.prev = pfVar4;
  }
  pfVar3 = (this->m_strafeAndWeaponDrawnCallBackStack).m_end.next;
  pfVar4 = &(this->m_strafeAndWeaponDrawnCallBackStack).m_end;
  if (pfVar3 == pfVar4) {
LAB_00192b48:
    pfVar3 = (this->m_strafeAndWeaponDrawnCallBackStack).m_allocator.m_next_free;
    if ((this->m_strafeAndWeaponDrawnCallBackStack).m_allocator.m_num_freed == 0) {
      pfVar3[1].prev = (fixed_list_node_pointers *)strafeAndWeaponDrawnCallBackPtr.m_pPointer;
      (this->m_strafeAndWeaponDrawnCallBackStack).m_allocator.m_next_free =
           (fixed_list_node_pointers *)&pfVar3[1].next;
    }
    else {
      pfVar4 = ((this->m_strafeAndWeaponDrawnCallBackStack).m_allocator.m_next_free)->prev;
      pfVar3[1].prev = (fixed_list_node_pointers *)strafeAndWeaponDrawnCallBackPtr.m_pPointer;
      (this->m_strafeAndWeaponDrawnCallBackStack).m_allocator.m_next_free = pfVar4;
      (this->m_strafeAndWeaponDrawnCallBackStack).m_allocator.m_num_freed =
           (this->m_strafeAndWeaponDrawnCallBackStack).m_allocator.m_num_freed - 1;
    }
    (this->m_strafeAndWeaponDrawnCallBackStack).m_allocator.m_size =
         (this->m_strafeAndWeaponDrawnCallBackStack).m_allocator.m_size + 1;
    pfVar3->prev = &(this->m_strafeAndWeaponDrawnCallBackStack).m_end;
    pfVar3->next = (this->m_strafeAndWeaponDrawnCallBackStack).m_end.next;
    ((this->m_strafeAndWeaponDrawnCallBackStack).m_end.next)->prev = pfVar3;
    (this->m_strafeAndWeaponDrawnCallBackStack).m_end.next = pfVar3;
  }
  else {
    pfVar2 = pfVar3[1].prev;
    while (pfVar2 != (fixed_list_node_pointers *)strafeAndWeaponDrawnCallBackPtr.m_pPointer) {
      pfVar3 = pfVar3->next;
      if (pfVar3 == pfVar4) goto LAB_00192b48;
      pfVar2 = pfVar3[1].prev;
    }
  }
  return;
}

// 0x192bb8 CLifeActor_Character::pushShootIfWeaponDrawnCallBackPtr
void CLifeActor_Character::pushShootIfWeaponDrawnCallBackPtr(struct CAutoPtr_const_Life__Actor__Character__ShootIfWeaponDrawnCallBackClass_int_ shootIfWeaponDrawnCallBackPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// ShootIfWeaponDrawnCallBackIterator i;
	// struct fixed_node_hamster__CAutoPtr_const_Life__Actor__Character__ShootIfWeaponDrawnCallBackClass_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_hamster__CAutoPtr_const_Life__Actor__Character__ShootIfWeaponDrawnCallBackClass_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
  size_t sVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  if (4 < (this->m_shootIfWeaponDrawnCallBackStack).m_allocator.m_size) {
    pfVar3 = (this->m_shootIfWeaponDrawnCallBackStack).m_end.prev;
    pfVar4 = pfVar3->prev;
    pfVar3->prev = (this->m_shootIfWeaponDrawnCallBackStack).m_allocator.m_next_free;
    (this->m_shootIfWeaponDrawnCallBackStack).m_allocator.m_next_free = pfVar3;
    sVar1 = (this->m_shootIfWeaponDrawnCallBackStack).m_allocator.m_size;
    (this->m_shootIfWeaponDrawnCallBackStack).m_allocator.m_num_freed =
         (this->m_shootIfWeaponDrawnCallBackStack).m_allocator.m_num_freed + 1;
    (this->m_shootIfWeaponDrawnCallBackStack).m_allocator.m_size = sVar1 - 1;
    pfVar4->next = &(this->m_shootIfWeaponDrawnCallBackStack).m_end;
    (this->m_shootIfWeaponDrawnCallBackStack).m_end.prev = pfVar4;
  }
  pfVar3 = (this->m_shootIfWeaponDrawnCallBackStack).m_end.next;
  pfVar4 = &(this->m_shootIfWeaponDrawnCallBackStack).m_end;
  if (pfVar3 == pfVar4) {
LAB_00192c30:
    pfVar3 = (this->m_shootIfWeaponDrawnCallBackStack).m_allocator.m_next_free;
    if ((this->m_shootIfWeaponDrawnCallBackStack).m_allocator.m_num_freed == 0) {
      pfVar3[1].prev = (fixed_list_node_pointers *)shootIfWeaponDrawnCallBackPtr.m_pPointer;
      (this->m_shootIfWeaponDrawnCallBackStack).m_allocator.m_next_free =
           (fixed_list_node_pointers *)&pfVar3[1].next;
    }
    else {
      pfVar4 = ((this->m_shootIfWeaponDrawnCallBackStack).m_allocator.m_next_free)->prev;
      pfVar3[1].prev = (fixed_list_node_pointers *)shootIfWeaponDrawnCallBackPtr.m_pPointer;
      (this->m_shootIfWeaponDrawnCallBackStack).m_allocator.m_next_free = pfVar4;
      (this->m_shootIfWeaponDrawnCallBackStack).m_allocator.m_num_freed =
           (this->m_shootIfWeaponDrawnCallBackStack).m_allocator.m_num_freed - 1;
    }
    (this->m_shootIfWeaponDrawnCallBackStack).m_allocator.m_size =
         (this->m_shootIfWeaponDrawnCallBackStack).m_allocator.m_size + 1;
    pfVar3->prev = &(this->m_shootIfWeaponDrawnCallBackStack).m_end;
    pfVar3->next = (this->m_shootIfWeaponDrawnCallBackStack).m_end.next;
    ((this->m_shootIfWeaponDrawnCallBackStack).m_end.next)->prev = pfVar3;
    (this->m_shootIfWeaponDrawnCallBackStack).m_end.next = pfVar3;
  }
  else {
    pfVar2 = pfVar3[1].prev;
    while (pfVar2 != (fixed_list_node_pointers *)shootIfWeaponDrawnCallBackPtr.m_pPointer) {
      pfVar3 = pfVar3->next;
      if (pfVar3 == pfVar4) goto LAB_00192c30;
      pfVar2 = pfVar3[1].prev;
    }
  }
  return;
}

// 0x192ca0 CLifeActor_Character::pushMeleeCallBackPtr
void CLifeActor_Character::pushMeleeCallBackPtr(struct CAutoPtr_const_Life__Actor__Character__MeleeCallBackClass_int_ meleeCallBackPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// MeleeCallBackIterator i;
	// struct fixed_node_hamster__CAutoPtr_const_Life__Actor__Character__MeleeCallBackClass_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_hamster__CAutoPtr_const_Life__Actor__Character__MeleeCallBackClass_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
  size_t sVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  if (4 < (this->m_meleeCallBackStack).m_allocator.m_size) {
    pfVar3 = (this->m_meleeCallBackStack).m_end.prev;
    pfVar4 = pfVar3->prev;
    pfVar3->prev = (this->m_meleeCallBackStack).m_allocator.m_next_free;
    (this->m_meleeCallBackStack).m_allocator.m_next_free = pfVar3;
    sVar1 = (this->m_meleeCallBackStack).m_allocator.m_size;
    (this->m_meleeCallBackStack).m_allocator.m_num_freed =
         (this->m_meleeCallBackStack).m_allocator.m_num_freed + 1;
    (this->m_meleeCallBackStack).m_allocator.m_size = sVar1 - 1;
    pfVar4->next = &(this->m_meleeCallBackStack).m_end;
    (this->m_meleeCallBackStack).m_end.prev = pfVar4;
  }
  pfVar3 = (this->m_meleeCallBackStack).m_end.next;
  pfVar4 = &(this->m_meleeCallBackStack).m_end;
  if (pfVar3 == pfVar4) {
LAB_00192d18:
    pfVar3 = (this->m_meleeCallBackStack).m_allocator.m_next_free;
    if ((this->m_meleeCallBackStack).m_allocator.m_num_freed == 0) {
      pfVar3[1].prev = (fixed_list_node_pointers *)meleeCallBackPtr.m_pPointer;
      (this->m_meleeCallBackStack).m_allocator.m_next_free =
           (fixed_list_node_pointers *)&pfVar3[1].next;
    }
    else {
      pfVar4 = ((this->m_meleeCallBackStack).m_allocator.m_next_free)->prev;
      pfVar3[1].prev = (fixed_list_node_pointers *)meleeCallBackPtr.m_pPointer;
      (this->m_meleeCallBackStack).m_allocator.m_next_free = pfVar4;
      (this->m_meleeCallBackStack).m_allocator.m_num_freed =
           (this->m_meleeCallBackStack).m_allocator.m_num_freed - 1;
    }
    (this->m_meleeCallBackStack).m_allocator.m_size =
         (this->m_meleeCallBackStack).m_allocator.m_size + 1;
    pfVar3->prev = &(this->m_meleeCallBackStack).m_end;
    pfVar3->next = (this->m_meleeCallBackStack).m_end.next;
    ((this->m_meleeCallBackStack).m_end.next)->prev = pfVar3;
    (this->m_meleeCallBackStack).m_end.next = pfVar3;
  }
  else {
    pfVar2 = pfVar3[1].prev;
    while (pfVar2 != (fixed_list_node_pointers *)meleeCallBackPtr.m_pPointer) {
      pfVar3 = pfVar3->next;
      if (pfVar3 == pfVar4) goto LAB_00192d18;
      pfVar2 = pfVar3[1].prev;
    }
  }
  return;
}

// 0x192d88 CLifeActor_Character::pushWeaponDrawnCallBackPtr
void CLifeActor_Character::pushWeaponDrawnCallBackPtr(struct CAutoPtr_const_Life__Actor__Character__WeaponDrawnCallBackClass_int_ weaponDrawnCallBackPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// WeaponDrawnCallBackIterator i;
	// struct fixed_node_hamster__CAutoPtr_const_Life__Actor__Character__WeaponDrawnCallBackClass_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_hamster__CAutoPtr_const_Life__Actor__Character__WeaponDrawnCallBackClass_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
  size_t sVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  if (4 < (this->m_weaponDrawnCallBackStack).m_allocator.m_size) {
    pfVar3 = (this->m_weaponDrawnCallBackStack).m_end.prev;
    pfVar4 = pfVar3->prev;
    pfVar3->prev = (this->m_weaponDrawnCallBackStack).m_allocator.m_next_free;
    (this->m_weaponDrawnCallBackStack).m_allocator.m_next_free = pfVar3;
    sVar1 = (this->m_weaponDrawnCallBackStack).m_allocator.m_size;
    (this->m_weaponDrawnCallBackStack).m_allocator.m_num_freed =
         (this->m_weaponDrawnCallBackStack).m_allocator.m_num_freed + 1;
    (this->m_weaponDrawnCallBackStack).m_allocator.m_size = sVar1 - 1;
    pfVar4->next = &(this->m_weaponDrawnCallBackStack).m_end;
    (this->m_weaponDrawnCallBackStack).m_end.prev = pfVar4;
  }
  pfVar3 = (this->m_weaponDrawnCallBackStack).m_end.next;
  pfVar4 = &(this->m_weaponDrawnCallBackStack).m_end;
  if (pfVar3 == pfVar4) {
LAB_00192e00:
    pfVar3 = (this->m_weaponDrawnCallBackStack).m_allocator.m_next_free;
    if ((this->m_weaponDrawnCallBackStack).m_allocator.m_num_freed == 0) {
      pfVar3[1].prev = (fixed_list_node_pointers *)weaponDrawnCallBackPtr.m_pPointer;
      (this->m_weaponDrawnCallBackStack).m_allocator.m_next_free =
           (fixed_list_node_pointers *)&pfVar3[1].next;
    }
    else {
      pfVar4 = ((this->m_weaponDrawnCallBackStack).m_allocator.m_next_free)->prev;
      pfVar3[1].prev = (fixed_list_node_pointers *)weaponDrawnCallBackPtr.m_pPointer;
      (this->m_weaponDrawnCallBackStack).m_allocator.m_next_free = pfVar4;
      (this->m_weaponDrawnCallBackStack).m_allocator.m_num_freed =
           (this->m_weaponDrawnCallBackStack).m_allocator.m_num_freed - 1;
    }
    (this->m_weaponDrawnCallBackStack).m_allocator.m_size =
         (this->m_weaponDrawnCallBackStack).m_allocator.m_size + 1;
    pfVar3->prev = &(this->m_weaponDrawnCallBackStack).m_end;
    pfVar3->next = (this->m_weaponDrawnCallBackStack).m_end.next;
    ((this->m_weaponDrawnCallBackStack).m_end.next)->prev = pfVar3;
    (this->m_weaponDrawnCallBackStack).m_end.next = pfVar3;
  }
  else {
    pfVar2 = pfVar3[1].prev;
    while (pfVar2 != (fixed_list_node_pointers *)weaponDrawnCallBackPtr.m_pPointer) {
      pfVar3 = pfVar3->next;
      if (pfVar3 == pfVar4) goto LAB_00192e00;
      pfVar2 = pfVar3[1].prev;
    }
  }
  return;
}

// 0x192e70 CLifeActor_Character::pushVehiclePtrCallBackPtr
void CLifeActor_Character::pushVehiclePtrCallBackPtr(struct CAutoPtr_const_Life__Actor__Character__VehiclePtrCallBackClass_int_ vehiclePtrCallBackPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// VehiclePtrCallBackIterator i;
	// struct fixed_node_hamster__CAutoPtr_const_Life__Actor__Character__VehiclePtrCallBackClass_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_hamster__CAutoPtr_const_Life__Actor__Character__VehiclePtrCallBackClass_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
  size_t sVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  if (4 < (this->m_vehiclePtrCallBackStack).m_allocator.m_size) {
    pfVar3 = (this->m_vehiclePtrCallBackStack).m_end.prev;
    pfVar4 = pfVar3->prev;
    pfVar3->prev = (this->m_vehiclePtrCallBackStack).m_allocator.m_next_free;
    (this->m_vehiclePtrCallBackStack).m_allocator.m_next_free = pfVar3;
    sVar1 = (this->m_vehiclePtrCallBackStack).m_allocator.m_size;
    (this->m_vehiclePtrCallBackStack).m_allocator.m_num_freed =
         (this->m_vehiclePtrCallBackStack).m_allocator.m_num_freed + 1;
    (this->m_vehiclePtrCallBackStack).m_allocator.m_size = sVar1 - 1;
    pfVar4->next = &(this->m_vehiclePtrCallBackStack).m_end;
    (this->m_vehiclePtrCallBackStack).m_end.prev = pfVar4;
  }
  pfVar3 = (this->m_vehiclePtrCallBackStack).m_end.next;
  pfVar4 = &(this->m_vehiclePtrCallBackStack).m_end;
  if (pfVar3 == pfVar4) {
LAB_00192ee8:
    pfVar3 = (this->m_vehiclePtrCallBackStack).m_allocator.m_next_free;
    if ((this->m_vehiclePtrCallBackStack).m_allocator.m_num_freed == 0) {
      pfVar3[1].prev = (fixed_list_node_pointers *)vehiclePtrCallBackPtr.m_pPointer;
      (this->m_vehiclePtrCallBackStack).m_allocator.m_next_free =
           (fixed_list_node_pointers *)&pfVar3[1].next;
    }
    else {
      pfVar4 = ((this->m_vehiclePtrCallBackStack).m_allocator.m_next_free)->prev;
      pfVar3[1].prev = (fixed_list_node_pointers *)vehiclePtrCallBackPtr.m_pPointer;
      (this->m_vehiclePtrCallBackStack).m_allocator.m_next_free = pfVar4;
      (this->m_vehiclePtrCallBackStack).m_allocator.m_num_freed =
           (this->m_vehiclePtrCallBackStack).m_allocator.m_num_freed - 1;
    }
    (this->m_vehiclePtrCallBackStack).m_allocator.m_size =
         (this->m_vehiclePtrCallBackStack).m_allocator.m_size + 1;
    pfVar3->prev = &(this->m_vehiclePtrCallBackStack).m_end;
    pfVar3->next = (this->m_vehiclePtrCallBackStack).m_end.next;
    ((this->m_vehiclePtrCallBackStack).m_end.next)->prev = pfVar3;
    (this->m_vehiclePtrCallBackStack).m_end.next = pfVar3;
  }
  else {
    pfVar2 = pfVar3[1].prev;
    while (pfVar2 != (fixed_list_node_pointers *)vehiclePtrCallBackPtr.m_pPointer) {
      pfVar3 = pfVar3->next;
      if (pfVar3 == pfVar4) goto LAB_00192ee8;
      pfVar2 = pfVar3[1].prev;
    }
  }
  return;
}

// 0x192f58 CLifeActor_Character::pushVehicleDoorCallBackPtr
void CLifeActor_Character::pushVehicleDoorCallBackPtr(struct CAutoPtr_const_Life__Actor__Character__VehicleDoorCallBackClass_int_ vehicleDoorCallBackPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// VehicleDoorCallBackIterator i;
	// struct fixed_node_hamster__CAutoPtr_const_Life__Actor__Character__VehicleDoorCallBackClass_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_hamster__CAutoPtr_const_Life__Actor__Character__VehicleDoorCallBackClass_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
  size_t sVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  if (4 < (this->m_vehicleDoorCallBackStack).m_allocator.m_size) {
    pfVar3 = (this->m_vehicleDoorCallBackStack).m_end.prev;
    pfVar4 = pfVar3->prev;
    pfVar3->prev = (this->m_vehicleDoorCallBackStack).m_allocator.m_next_free;
    (this->m_vehicleDoorCallBackStack).m_allocator.m_next_free = pfVar3;
    sVar1 = (this->m_vehicleDoorCallBackStack).m_allocator.m_size;
    (this->m_vehicleDoorCallBackStack).m_allocator.m_num_freed =
         (this->m_vehicleDoorCallBackStack).m_allocator.m_num_freed + 1;
    (this->m_vehicleDoorCallBackStack).m_allocator.m_size = sVar1 - 1;
    pfVar4->next = &(this->m_vehicleDoorCallBackStack).m_end;
    (this->m_vehicleDoorCallBackStack).m_end.prev = pfVar4;
  }
  pfVar3 = (this->m_vehicleDoorCallBackStack).m_end.next;
  pfVar4 = &(this->m_vehicleDoorCallBackStack).m_end;
  if (pfVar3 == pfVar4) {
LAB_00192fd0:
    pfVar3 = (this->m_vehicleDoorCallBackStack).m_allocator.m_next_free;
    if ((this->m_vehicleDoorCallBackStack).m_allocator.m_num_freed == 0) {
      pfVar3[1].prev = (fixed_list_node_pointers *)vehicleDoorCallBackPtr.m_pPointer;
      (this->m_vehicleDoorCallBackStack).m_allocator.m_next_free =
           (fixed_list_node_pointers *)&pfVar3[1].next;
    }
    else {
      pfVar4 = ((this->m_vehicleDoorCallBackStack).m_allocator.m_next_free)->prev;
      pfVar3[1].prev = (fixed_list_node_pointers *)vehicleDoorCallBackPtr.m_pPointer;
      (this->m_vehicleDoorCallBackStack).m_allocator.m_next_free = pfVar4;
      (this->m_vehicleDoorCallBackStack).m_allocator.m_num_freed =
           (this->m_vehicleDoorCallBackStack).m_allocator.m_num_freed - 1;
    }
    (this->m_vehicleDoorCallBackStack).m_allocator.m_size =
         (this->m_vehicleDoorCallBackStack).m_allocator.m_size + 1;
    pfVar3->prev = &(this->m_vehicleDoorCallBackStack).m_end;
    pfVar3->next = (this->m_vehicleDoorCallBackStack).m_end.next;
    ((this->m_vehicleDoorCallBackStack).m_end.next)->prev = pfVar3;
    (this->m_vehicleDoorCallBackStack).m_end.next = pfVar3;
  }
  else {
    pfVar2 = pfVar3[1].prev;
    while (pfVar2 != (fixed_list_node_pointers *)vehicleDoorCallBackPtr.m_pPointer) {
      pfVar3 = pfVar3->next;
      if (pfVar3 == pfVar4) goto LAB_00192fd0;
      pfVar2 = pfVar3[1].prev;
    }
  }
  return;
}

// 0x193040 CLifeActor_Character::pushTargetPositionCallBackPtr
void CLifeActor_Character::pushTargetPositionCallBackPtr(struct CAutoPtr_const_Life__Actor__Character__TargetPositionCallBackClass_int_ targetPositionCallBackPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// TargetPositionCallBackIterator i;
	// struct fixed_node_hamster__CAutoPtr_const_Life__Actor__Character__TargetPositionCallBackClass_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_hamster__CAutoPtr_const_Life__Actor__Character__TargetPositionCallBackClass_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
  size_t sVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  if (4 < (this->m_targetPositionCallBackStack).m_allocator.m_size) {
    pfVar3 = (this->m_targetPositionCallBackStack).m_end.prev;
    pfVar4 = pfVar3->prev;
    pfVar3->prev = (this->m_targetPositionCallBackStack).m_allocator.m_next_free;
    (this->m_targetPositionCallBackStack).m_allocator.m_next_free = pfVar3;
    sVar1 = (this->m_targetPositionCallBackStack).m_allocator.m_size;
    (this->m_targetPositionCallBackStack).m_allocator.m_num_freed =
         (this->m_targetPositionCallBackStack).m_allocator.m_num_freed + 1;
    (this->m_targetPositionCallBackStack).m_allocator.m_size = sVar1 - 1;
    pfVar4->next = &(this->m_targetPositionCallBackStack).m_end;
    (this->m_targetPositionCallBackStack).m_end.prev = pfVar4;
  }
  pfVar3 = (this->m_targetPositionCallBackStack).m_end.next;
  pfVar4 = &(this->m_targetPositionCallBackStack).m_end;
  if (pfVar3 == pfVar4) {
LAB_001930b8:
    pfVar3 = (this->m_targetPositionCallBackStack).m_allocator.m_next_free;
    if ((this->m_targetPositionCallBackStack).m_allocator.m_num_freed == 0) {
      pfVar3[1].prev = (fixed_list_node_pointers *)targetPositionCallBackPtr.m_pPointer;
      (this->m_targetPositionCallBackStack).m_allocator.m_next_free =
           (fixed_list_node_pointers *)&pfVar3[1].next;
    }
    else {
      pfVar4 = ((this->m_targetPositionCallBackStack).m_allocator.m_next_free)->prev;
      pfVar3[1].prev = (fixed_list_node_pointers *)targetPositionCallBackPtr.m_pPointer;
      (this->m_targetPositionCallBackStack).m_allocator.m_next_free = pfVar4;
      (this->m_targetPositionCallBackStack).m_allocator.m_num_freed =
           (this->m_targetPositionCallBackStack).m_allocator.m_num_freed - 1;
    }
    (this->m_targetPositionCallBackStack).m_allocator.m_size =
         (this->m_targetPositionCallBackStack).m_allocator.m_size + 1;
    pfVar3->prev = &(this->m_targetPositionCallBackStack).m_end;
    pfVar3->next = (this->m_targetPositionCallBackStack).m_end.next;
    ((this->m_targetPositionCallBackStack).m_end.next)->prev = pfVar3;
    (this->m_targetPositionCallBackStack).m_end.next = pfVar3;
  }
  else {
    pfVar2 = pfVar3[1].prev;
    while (pfVar2 != (fixed_list_node_pointers *)targetPositionCallBackPtr.m_pPointer) {
      pfVar3 = pfVar3->next;
      if (pfVar3 == pfVar4) goto LAB_001930b8;
      pfVar2 = pfVar3[1].prev;
    }
  }
  return;
}

// 0x193128 CLifeActor_Character::pushTargetInaccuracyCallBackPtr
void CLifeActor_Character::pushTargetInaccuracyCallBackPtr(struct CAutoPtr_const_Life__Actor__Character__TargetInaccuracyCallBackClass_int_ targetInaccuracyCallBackPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// TargetInaccuracyCallBackIterator i;
	// struct fixed_node_hamster__CAutoPtr_const_Life__Actor__Character__TargetInaccuracyCallBackClass_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_hamster__CAutoPtr_const_Life__Actor__Character__TargetInaccuracyCallBackClass_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
  size_t sVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  if (4 < (this->m_targetInaccuracyCallBackStack).m_allocator.m_size) {
    pfVar3 = (this->m_targetInaccuracyCallBackStack).m_end.prev;
    pfVar4 = pfVar3->prev;
    pfVar3->prev = (this->m_targetInaccuracyCallBackStack).m_allocator.m_next_free;
    (this->m_targetInaccuracyCallBackStack).m_allocator.m_next_free = pfVar3;
    sVar1 = (this->m_targetInaccuracyCallBackStack).m_allocator.m_size;
    (this->m_targetInaccuracyCallBackStack).m_allocator.m_num_freed =
         (this->m_targetInaccuracyCallBackStack).m_allocator.m_num_freed + 1;
    (this->m_targetInaccuracyCallBackStack).m_allocator.m_size = sVar1 - 1;
    pfVar4->next = &(this->m_targetInaccuracyCallBackStack).m_end;
    (this->m_targetInaccuracyCallBackStack).m_end.prev = pfVar4;
  }
  pfVar3 = (this->m_targetInaccuracyCallBackStack).m_end.next;
  pfVar4 = &(this->m_targetInaccuracyCallBackStack).m_end;
  if (pfVar3 == pfVar4) {
LAB_001931a0:
    pfVar3 = (this->m_targetInaccuracyCallBackStack).m_allocator.m_next_free;
    if ((this->m_targetInaccuracyCallBackStack).m_allocator.m_num_freed == 0) {
      pfVar3[1].prev = (fixed_list_node_pointers *)targetInaccuracyCallBackPtr.m_pPointer;
      (this->m_targetInaccuracyCallBackStack).m_allocator.m_next_free =
           (fixed_list_node_pointers *)&pfVar3[1].next;
    }
    else {
      pfVar4 = ((this->m_targetInaccuracyCallBackStack).m_allocator.m_next_free)->prev;
      pfVar3[1].prev = (fixed_list_node_pointers *)targetInaccuracyCallBackPtr.m_pPointer;
      (this->m_targetInaccuracyCallBackStack).m_allocator.m_next_free = pfVar4;
      (this->m_targetInaccuracyCallBackStack).m_allocator.m_num_freed =
           (this->m_targetInaccuracyCallBackStack).m_allocator.m_num_freed - 1;
    }
    (this->m_targetInaccuracyCallBackStack).m_allocator.m_size =
         (this->m_targetInaccuracyCallBackStack).m_allocator.m_size + 1;
    pfVar3->prev = &(this->m_targetInaccuracyCallBackStack).m_end;
    pfVar3->next = (this->m_targetInaccuracyCallBackStack).m_end.next;
    ((this->m_targetInaccuracyCallBackStack).m_end.next)->prev = pfVar3;
    (this->m_targetInaccuracyCallBackStack).m_end.next = pfVar3;
  }
  else {
    pfVar2 = pfVar3[1].prev;
    while (pfVar2 != (fixed_list_node_pointers *)targetInaccuracyCallBackPtr.m_pPointer) {
      pfVar3 = pfVar3->next;
      if (pfVar3 == pfVar4) goto LAB_001931a0;
      pfVar2 = pfVar3[1].prev;
    }
  }
  return;
}

// 0x193210 CLifeActor_Character::RequestSpooledCharacterAtNewLocation
bool CLifeActor_Character::RequestSpooledCharacterAtNewLocation(struct MAv4 position, float heading) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 twoDimensionalPositionNew;
	// MAreal x;
	// MAreal y;
	// struct MAv2 result;
	// uint128_t t1;
	// uint128_t t2;
	float p[4];
	memcpy(p, &position.m_Vector, 16);
	m_initialHeading = heading;
	AP_COPY4(m_initialPosition.m_Vector, position.m_Vector);
	m_headingChangePerGameStep = 0.0f;
	AP_SET4(m_positionChangePerGameStep.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	SpoolableResourceManager *manager = (SpoolableResourceManager *)_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager];
	manager->ReleaseEntity(SpooledPackageType_CharacterSkins, (SpooledEntryID)(uint16)m_skin, &m_spoolPosition, ESpoolPriority_Required);
	// m_spoolPosition = MAv2(position.x, position.z)
	m_spoolPosition.m_Vector.v[0] = p[0];
	m_spoolPosition.m_Vector.v[1] = p[2];
	manager = (SpoolableResourceManager *)_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager];
	manager->RequestEntity(SpooledPackageType_CharacterSkins, (SpooledEntryID)(uint16)m_skin, &m_spoolPosition, ESpoolPriority_Required);
	return true;
}

// 0x193408 Life::Actor::Character::step
void Life__Actor__Character__step() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
  bool bVar1;
  int size;
  
  size = _Q34Life5Actor9Character_AIColliderVector.m_size - 2;
  if (_Q34Life5Actor9Character_AIColliderVector.m_size != 0) {
    do {
      bVar1 = size != -1;
      size = size + -1;
    } while (bVar1);
  }
  _Q34Life5Actor9Character_AIColliderVector.m_size = 0;
  return;
}

// 0x193458 CLifeActor_Character::GetActualTarget
struct CAutoPtr_CTarget_int_ CLifeActor_Character::GetActualTarget() {
  ILifeInstance_Character *pIVar1;
  CAutoPtr_CTarget_int_ CVar2;
  
  pIVar1 = (this->m_piCharacterInstance).m_pPointer;
  if (pIVar1 == (ILifeInstance_Character *)0x0) {
    CVar2.m_pPointer = (CTarget *)0x0;
  }
  else {
    CVar2 = (pIVar1)->GetActualTarget();
  }
  return CAutoPtr_CTarget_int_{(decltype(CAutoPtr_CTarget_int_::m_pPointer))(CVar2.m_pPointer)};
}

// 0x193490 CLifeActor_Character::Delete
void CLifeActor_Character::Delete() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeActor_Character *pToCopy;
	// struct CLifeActor_Character *from;
	// struct CLifeActor_Character *p;
	struct CAutoPtr_ILifeEntity_int_ entity;
	entity.m_pPointer = static_cast<struct ILifeEntity *>(this);   // null stays null
	((struct CLifeEntityManager *)_7hamster_g_aSingletons[0xa6])->UnregisterUpdate(entity);
	m_piCharacterInstance.m_pPointer->Delete();
	struct CLifeEventData *owner = m_pOwner.m_pPointer;
	m_created = false;
	owner->m_debug.AddActorLogMessage(m_UID, (char *)"Character", (char *)"Disable");
}

// 0x193500 CLifeActor_Character::GetTargettablePosition
struct MAv4 CLifeActor_Character::GetTargettablePosition() {
  ILifeInstance_Character *pIVar1;
  MAv4 MVar2;
  
  pIVar1 = (this->m_piCharacterInstance).m_pPointer;
  if (pIVar1 == (ILifeInstance_Character *)0x0) {
    MVar2.m_Vector = *&(this->m_initialPosition).m_Vector;
  }
  else {
    MVar2 = (pIVar1)->GetTargettablePosition();
  }
  return AP_VEC<MAv4>(MVar2.m_Vector);
}

// 0x193538 CLifeActor_Character::GetFelony
MAreal CLifeActor_Character::GetFelony(AIFelonySystemPatrolCarTypeEnum eFelonyType) {
  ILifeInstance_Character *pIVar1;
  MAreal MVar2;
  
  pIVar1 = (this->m_piCharacterInstance).m_pPointer;
  if (pIVar1 == nullptr) {
    MVar2 = this->m_fFelony;
  }
  else {
    MVar2 = BITCAST(MAreal,(pIVar1)->GetFelony(eFelonyType));
  }
  return MVar2;
}

// 0x193578 CLifeActor_Character::HasATail
bool CLifeActor_Character::HasATail() {
	struct ILifeInstance_Character *instance = m_piCharacterInstance.m_pPointer;
	if (instance == nullptr) return false;
	if (static_cast<struct IFelonyRegisteredObject *>(instance)->HasATail((AIFelonySystemPatrolCarTypeEnum)0)) return true;
	return static_cast<struct IFelonyRegisteredObject *>(m_piCharacterInstance.m_pPointer)->HasATail((AIFelonySystemPatrolCarTypeEnum)1);
}

// 0x193608 CLifeActor_Character::position
struct MAv4 CLifeActor_Character::position(unsigned int gameStepIndex) {
  ILifeInstance_Character *pIVar1;
  MAv4 MVar2;
  
  pIVar1 = (this->m_piCharacterInstance).m_pPointer;
  if (pIVar1 == (ILifeInstance_Character *)0x0) {
    MVar2 = AI__Move__position(gameStepIndex, this->m_initialGameStepIndex, this->m_initialPosition, this->m_positionChangePerGameStep);
  }
  else {
    MVar2 = (pIVar1)->position(gameStepIndex);
  }
  return AP_VEC<MAv4>(MVar2.m_Vector);
}

// 0x193660 CLifeActor_Character::numberOfGameStepsUntilUpdate
unsigned int CLifeActor_Character::numberOfGameStepsUntilUpdate() {
  return ((CLifeSystem *)(_7hamster_g_aSingletons[ESingletonType_LifeSystem]))->m_characterManagerStepCounter;
}

// 0x193670 CLifeActor_Character::positionCallBackPtr
struct CAutoPtr_const_Life__Actor__Character__PositionCallBackClass_int_ CLifeActor_Character::positionCallBackPtr() {
  if ((this->m_positionCallBackStack).m_allocator.m_size == 0) {
    return CAutoPtr_const_Life__Actor__Character__PositionCallBackClass_int_{(decltype(CAutoPtr_const_Life__Actor__Character__PositionCallBackClass_int_::m_pPointer))((PositionCallBackClass *)0x0)};
  }
  return CAutoPtr_const_Life__Actor__Character__PositionCallBackClass_int_{(decltype(CAutoPtr_const_Life__Actor__Character__PositionCallBackClass_int_::m_pPointer))((PositionCallBackClass *)(this->m_positionCallBackStack).m_end.next[1].prev)};
}

// 0x193690 CLifeActor_Character::removePositionCallBackPtr
void CLifeActor_Character::removePositionCallBackPtr(struct CAutoPtr_const_Life__Actor__Character__PositionCallBackClass_int_ positionCallBackPtr) {
	m_positionCallBackStack.remove(positionCallBackPtr);   // the PS2 passes a copy of the CAutoPtr
}

// 0x1936b8 CLifeActor_Character::positionChangePerGameStepCallBackPtr
struct CAutoPtr_const_Life__Actor__Character__PositionChangePerGameStepCallBackClass_int_ CLifeActor_Character::positionChangePerGameStepCallBackPtr() {
  if ((this->m_positionChangePerGameStepCallBackStack).m_allocator.m_size == 0) {
    return CAutoPtr_const_Life__Actor__Character__PositionChangePerGameStepCallBackClass_int_{(decltype(CAutoPtr_const_Life__Actor__Character__PositionChangePerGameStepCallBackClass_int_::m_pPointer))((PositionChangePerGameStepCallBackClass *)0x0)};
  }
  return CAutoPtr_const_Life__Actor__Character__PositionChangePerGameStepCallBackClass_int_{(decltype(CAutoPtr_const_Life__Actor__Character__PositionChangePerGameStepCallBackClass_int_::m_pPointer))((PositionChangePerGameStepCallBackClass *)(this->m_positionChangePerGameStepCallBackStack).m_end.next[1].prev)};
}

// 0x1936d8 CLifeActor_Character::removePositionChangePerGameStepCallBackPtr
void CLifeActor_Character::removePositionChangePerGameStepCallBackPtr(struct CAutoPtr_const_Life__Actor__Character__PositionChangePerGameStepCallBackClass_int_ positionChangePerGameStepCallBackPtr) {
	m_positionChangePerGameStepCallBackStack.remove(positionChangePerGameStepCallBackPtr);   // the PS2 passes a copy of the CAutoPtr
}

// 0x193700 CLifeActor_Character::constrainPositionChangeCallBackPtr
struct CAutoPtr_const_Life__Actor__Character__ConstrainPositionChangeCallBackClass_int_ CLifeActor_Character::constrainPositionChangeCallBackPtr() {
  if ((this->m_constrainPositionChangeCallBackStack).m_allocator.m_size == 0) {
    return CAutoPtr_const_Life__Actor__Character__ConstrainPositionChangeCallBackClass_int_{(decltype(CAutoPtr_const_Life__Actor__Character__ConstrainPositionChangeCallBackClass_int_::m_pPointer))((ConstrainPositionChangeCallBackClass *)0x0)};
  }
  return CAutoPtr_const_Life__Actor__Character__ConstrainPositionChangeCallBackClass_int_{(decltype(CAutoPtr_const_Life__Actor__Character__ConstrainPositionChangeCallBackClass_int_::m_pPointer))((ConstrainPositionChangeCallBackClass *)(this->m_constrainPositionChangeCallBackStack).m_end.next[1].prev)};
}

// 0x193720 CLifeActor_Character::removeConstrainPositionChangeCallBackPtr
void CLifeActor_Character::removeConstrainPositionChangeCallBackPtr(struct CAutoPtr_const_Life__Actor__Character__ConstrainPositionChangeCallBackClass_int_ constrainPositionChangeCallBackPtr) {
	m_constrainPositionChangeCallBackStack.remove(constrainPositionChangeCallBackPtr);   // the PS2 passes a copy of the CAutoPtr
}

// 0x193748 CLifeActor_Character::physicsObjectTypesCallBackPtr
struct CAutoPtr_const_Life__Actor__Character__PhysicsObjectTypesCallBackClass_int_ CLifeActor_Character::physicsObjectTypesCallBackPtr() {
  if ((this->m_physicsObjectTypesCallBackStack).m_allocator.m_size == 0) {
    return CAutoPtr_const_Life__Actor__Character__PhysicsObjectTypesCallBackClass_int_{(decltype(CAutoPtr_const_Life__Actor__Character__PhysicsObjectTypesCallBackClass_int_::m_pPointer))((PhysicsObjectTypesCallBackClass *)0x0)};
  }
  return CAutoPtr_const_Life__Actor__Character__PhysicsObjectTypesCallBackClass_int_{(decltype(CAutoPtr_const_Life__Actor__Character__PhysicsObjectTypesCallBackClass_int_::m_pPointer))((PhysicsObjectTypesCallBackClass *)(this->m_physicsObjectTypesCallBackStack).m_end.next[1].prev)};
}

// 0x193768 CLifeActor_Character::removePhysicsObjectTypesCallBackPtr
void CLifeActor_Character::removePhysicsObjectTypesCallBackPtr(struct CAutoPtr_const_Life__Actor__Character__PhysicsObjectTypesCallBackClass_int_ physicsObjectTypesCallBackPtr) {
	m_physicsObjectTypesCallBackStack.remove(physicsObjectTypesCallBackPtr);   // the PS2 passes a copy of the CAutoPtr
}

// 0x193790 CLifeActor_Character::headingCallBackPtr
struct CAutoPtr_const_Life__Actor__Character__HeadingCallBackClass_int_ CLifeActor_Character::headingCallBackPtr() {
  if ((this->m_headingCallBackStack).m_allocator.m_size == 0) {
    return CAutoPtr_const_Life__Actor__Character__HeadingCallBackClass_int_{(decltype(CAutoPtr_const_Life__Actor__Character__HeadingCallBackClass_int_::m_pPointer))((HeadingCallBackClass *)0x0)};
  }
  return CAutoPtr_const_Life__Actor__Character__HeadingCallBackClass_int_{(decltype(CAutoPtr_const_Life__Actor__Character__HeadingCallBackClass_int_::m_pPointer))((HeadingCallBackClass *)(this->m_headingCallBackStack).m_end.next[1].prev)};
}

// 0x1937b0 CLifeActor_Character::removeHeadingCallBackPtr
void CLifeActor_Character::removeHeadingCallBackPtr(struct CAutoPtr_const_Life__Actor__Character__HeadingCallBackClass_int_ headingCallBackPtr) {
	m_headingCallBackStack.remove(headingCallBackPtr);   // the PS2 passes a copy of the CAutoPtr
}

// 0x1937d8 CLifeActor_Character::headingChangePerGameStepCallBackPtr
struct CAutoPtr_const_Life__Actor__Character__HeadingChangePerGameStepCallBackClass_int_ CLifeActor_Character::headingChangePerGameStepCallBackPtr() {
  if ((this->m_headingChangePerGameStepCallBackStack).m_allocator.m_size == 0) {
    return CAutoPtr_const_Life__Actor__Character__HeadingChangePerGameStepCallBackClass_int_{(decltype(CAutoPtr_const_Life__Actor__Character__HeadingChangePerGameStepCallBackClass_int_::m_pPointer))((HeadingChangePerGameStepCallBackClass *)0x0)};
  }
  return CAutoPtr_const_Life__Actor__Character__HeadingChangePerGameStepCallBackClass_int_{(decltype(CAutoPtr_const_Life__Actor__Character__HeadingChangePerGameStepCallBackClass_int_::m_pPointer))((HeadingChangePerGameStepCallBackClass *)(this->m_headingChangePerGameStepCallBackStack).m_end.next[1].prev)};
}

// 0x1937f8 CLifeActor_Character::removeHeadingChangePerGameStepCallBackPtr
void CLifeActor_Character::removeHeadingChangePerGameStepCallBackPtr(struct CAutoPtr_const_Life__Actor__Character__HeadingChangePerGameStepCallBackClass_int_ headingChangePerGameStepCallBackPtr) {
	m_headingChangePerGameStepCallBackStack.remove(headingChangePerGameStepCallBackPtr);   // the PS2 passes a copy of the CAutoPtr
}

// 0x193820 CLifeActor_Character::heading
float CLifeActor_Character::heading(unsigned int gameStepIndex) {
  ILifeInstance_Character *pIVar1;
  float fVar2;
  
  pIVar1 = (this->m_piCharacterInstance).m_pPointer;
  if (pIVar1 == nullptr) {
    fVar2 = AI__Move__heading(gameStepIndex,this->m_initialGameStepIndex,this->m_initialHeading, this->m_headingChangePerGameStep);
  }
  else {
    fVar2 = (pIVar1)->heading(gameStepIndex);
  }
  return fVar2;
}

// 0x193878 CLifeActor_Character::crouch
bool CLifeActor_Character::crouch() {
  ILifeInstance_Character *pIVar1;
  uint8_t uVar2;
  
  pIVar1 = (this->m_piCharacterInstance).m_pPointer;
  if (pIVar1 == nullptr) {
    uVar2 = this->m_crouch;
  }
  else {
    uVar2 = (pIVar1)->crouch();
  }
  return (bool)uVar2;
}

// 0x1938b0 CLifeActor_Character::crouchCallBackPtr
struct CAutoPtr_const_Life__Actor__Character__CrouchCallBackClass_int_ CLifeActor_Character::crouchCallBackPtr() {
  if ((this->m_crouchCallBackStack).m_allocator.m_size == 0) {
    return CAutoPtr_const_Life__Actor__Character__CrouchCallBackClass_int_{(decltype(CAutoPtr_const_Life__Actor__Character__CrouchCallBackClass_int_::m_pPointer))((CrouchCallBackClass *)0x0)};
  }
  return CAutoPtr_const_Life__Actor__Character__CrouchCallBackClass_int_{(decltype(CAutoPtr_const_Life__Actor__Character__CrouchCallBackClass_int_::m_pPointer))((CrouchCallBackClass *)(this->m_crouchCallBackStack).m_end.next[1].prev)};
}

// 0x1938d0 CLifeActor_Character::removeCrouchCallBackPtr
void CLifeActor_Character::removeCrouchCallBackPtr(struct CAutoPtr_const_Life__Actor__Character__CrouchCallBackClass_int_ crouchCallBackPtr) {
  CAutoPtr_const_Life__Actor__Character__CrouchCallBackClass_int_ aCStack_20 [4];
  
  aCStack_20[0] =
       (CAutoPtr_const_Life__Actor__Character__CrouchCallBackClass_int_)CAutoPtr_const_Life__Actor__Character__CrouchCallBackClass_int_{(decltype(CAutoPtr_const_Life__Actor__Character__CrouchCallBackClass_int_::m_pPointer))(crouchCallBackPtr.m_pPointer)}
  ;
  ((fuz__fixed_list_hamster__CAutoPtr_Life__Actor__Character__CrouchCallBackClass__int___5__ri__fuz_container_failure_policy_ *)(&this->m_crouchCallBackStack))->fuz__fixed_list_hamster__CAutoPtr_Life__Actor__Character__CrouchCallBackClass__int___5__ri__fuz_container_failure_policy_::remove((aCStack_20)[0]);
  return;
}

// 0x1938f8 CLifeActor_Character::strafeAndWeaponDrawnCallBackPtr
struct CAutoPtr_const_Life__Actor__Character__StrafeAndWeaponDrawnCallBackClass_int_ CLifeActor_Character::strafeAndWeaponDrawnCallBackPtr() {
  if ((this->m_strafeAndWeaponDrawnCallBackStack).m_allocator.m_size == 0) {
    return CAutoPtr_const_Life__Actor__Character__StrafeAndWeaponDrawnCallBackClass_int_{(decltype(CAutoPtr_const_Life__Actor__Character__StrafeAndWeaponDrawnCallBackClass_int_::m_pPointer))((StrafeAndWeaponDrawnCallBackClass *)0x0)};
  }
  return CAutoPtr_const_Life__Actor__Character__StrafeAndWeaponDrawnCallBackClass_int_{(decltype(CAutoPtr_const_Life__Actor__Character__StrafeAndWeaponDrawnCallBackClass_int_::m_pPointer))((StrafeAndWeaponDrawnCallBackClass *)(this->m_strafeAndWeaponDrawnCallBackStack).m_end.next[1].prev)};
}

// 0x193918 CLifeActor_Character::removeStrafeAndWeaponDrawnCallBackPtr
void CLifeActor_Character::removeStrafeAndWeaponDrawnCallBackPtr(struct CAutoPtr_const_Life__Actor__Character__StrafeAndWeaponDrawnCallBackClass_int_ strafeAndWeaponDrawnCallBackPtr) {
	m_strafeAndWeaponDrawnCallBackStack.remove(strafeAndWeaponDrawnCallBackPtr);   // the PS2 passes a copy of the CAutoPtr
}

// 0x193948 CLifeActor_Character::shootIfWeaponDrawn
bool CLifeActor_Character::shootIfWeaponDrawn() {
  ILifeInstance_Character *pIVar1;
  uint8_t uVar2;
  
  pIVar1 = (this->m_piCharacterInstance).m_pPointer;
  if (pIVar1 == nullptr) {
    uVar2 = this->m_shootIfWeaponDrawn;
  }
  else {
    uVar2 = (pIVar1)->shootIfWeaponDrawn();
  }
  return (bool)uVar2;
}

// 0x193980 CLifeActor_Character::weaponDrawn
bool CLifeActor_Character::weaponDrawn() {
  ILifeInstance_Character *pIVar1;
  uint8_t uVar2;
  
  pIVar1 = (this->m_piCharacterInstance).m_pPointer;
  if (pIVar1 == nullptr) {
    uVar2 = this->m_weaponDrawn;
  }
  else {
    uVar2 = (pIVar1)->weaponDrawn();
  }
  return (bool)uVar2;
}

// 0x1939b8 CLifeActor_Character::isReloading
bool CLifeActor_Character::isReloading() {
  ILifeInstance_Character *pIVar1;
  bool bVar2;
  
  pIVar1 = (this->m_piCharacterInstance).m_pPointer;
  if (pIVar1 == nullptr) {
    bVar2 = false;
  }
  else {
    bVar2 = (pIVar1)->isReloading();
  }
  return bVar2;
}

// 0x1939f0 CLifeActor_Character::floorPHObjectPtr
PHobject *CLifeActor_Character::floorPHObjectPtr() {
  ILifeInstance_Character *pIVar1;
  PHobject *pPVar2;
  
  pIVar1 = (this->m_piCharacterInstance).m_pPointer;
  if (pIVar1 == nullptr) {
    pPVar2 = nullptr;
  }
  else {
    pPVar2 = (pIVar1)->floorPHObjectPtr();
  }
  return pPVar2;
}

// 0x193a28 CLifeActor_Character::standingOnMissionTruck
bool CLifeActor_Character::standingOnMissionTruck() {
  ILifeInstance_Character *pIVar1;
  bool bVar2;
  
  pIVar1 = (this->m_piCharacterInstance).m_pPointer;
  if (pIVar1 == nullptr) {
    bVar2 = false;
  }
  else {
    bVar2 = (pIVar1)->standingOnMissionTruck();
  }
  return bVar2;
}

// 0x193a60 CLifeActor_Character::inVehicle
bool CLifeActor_Character::inVehicle() {
  bool bVar1;
  CAutoPtr_IVehicle_int_ iVehiclePtr;
  CAutoPtr_ILifeInstance_Vehicle_int_ instanceVehiclePtr2;
  CAutoPtr_CLifeActor_Vehicle_int_ actorVehiclePtr2;
  
  iVehiclePtr = this->IVehiclePtr();
  bVar1 = true;
  if (iVehiclePtr.m_pPointer == nullptr) {
    instanceVehiclePtr2 = this->instanceVehiclePtr();
    if (instanceVehiclePtr2.m_pPointer == nullptr) {
      actorVehiclePtr2 = this->actorVehiclePtr();
      bVar1 = actorVehiclePtr2.m_pPointer != nullptr;
    }
    else {
      bVar1 = true;
    }
  }
  return bVar1;
}

// 0x193aa8 CLifeActor_Character::IVehiclePtr
struct CAutoPtr_IVehicle_int_ CLifeActor_Character::IVehiclePtr() {
  ILifeInstance_Character *pIVar1;
  CLifeActor_Vehicle *this_00;
  CAutoPtr_IVehicle_int_ CVar2;
  
  pIVar1 = (this->m_piCharacterInstance).m_pPointer;
  if (pIVar1 == (ILifeInstance_Character *)0x0) {
    this_00 = (this->m_vehiclePtr).m_pPointer;
    CVar2.m_pPointer = (IVehicle *)0x0;
    if (this_00 != (CLifeActor_Vehicle *)0x0) {
      CVar2 = ((CLifeActor_Vehicle *)(this_00))->CLifeActor_Vehicle::IVehiclePtr();
    }
  }
  else {
    CVar2 = (pIVar1)->IVehiclePtr();
  }
  return CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))(CVar2.m_pPointer)};
}

// 0x193af8 CLifeActor_Character::instanceVehiclePtr
struct CAutoPtr_ILifeInstance_Vehicle_int_ CLifeActor_Character::instanceVehiclePtr() {
  ILifeInstance_Character *pIVar1;
  CLifeActor_Vehicle *pCVar2;
  CAutoPtr_ILifeInstance_Vehicle_int_ CVar3;
  
  pIVar1 = (this->m_piCharacterInstance).m_pPointer;
  if (pIVar1 == (ILifeInstance_Character *)0x0) {
    pCVar2 = (this->m_vehiclePtr).m_pPointer;
                    /* end of inlined section */
    CVar3.m_pPointer = (ILifeInstance_Vehicle *)0x0;
    if (pCVar2 != (CLifeActor_Vehicle *)0x0) {
      CVar3.m_pPointer = (pCVar2->m_piVehicleInstance).m_pPointer;
    }
  }
  else {
    CVar3 = (pIVar1)->instanceVehiclePtr();
  }
  return CAutoPtr_ILifeInstance_Vehicle_int_{(decltype(CAutoPtr_ILifeInstance_Vehicle_int_::m_pPointer))(CVar3.m_pPointer)};
}

// 0x193b40 CLifeActor_Character::actorVehiclePtr
struct CAutoPtr_CLifeActor_Vehicle_int_ CLifeActor_Character::actorVehiclePtr() {
  return CAutoPtr_CLifeActor_Vehicle_int_{(decltype(CAutoPtr_CLifeActor_Vehicle_int_::m_pPointer))((this->m_vehiclePtr).m_pPointer)};
}

// 0x193b48 CLifeActor_Character::setActorVehiclePtr
void CLifeActor_Character::setActorVehiclePtr(struct CAutoPtr_CLifeActor_Vehicle_int_ vehiclePtr) {
  (this->m_vehiclePtr).m_pPointer = vehiclePtr.m_pPointer;
  return;
}

// 0x193b50 CLifeActor_Character::enteringIVehiclePtr
struct CAutoPtr_const_IVehicle_int_ CLifeActor_Character::enteringIVehiclePtr() {
  ILifeInstance_Character *pIVar1;
  CAutoPtr_const_IVehicle_int_ CVar2;
  
  pIVar1 = (this->m_piCharacterInstance).m_pPointer;
  if (pIVar1 == (ILifeInstance_Character *)0x0) {
    CVar2.m_pPointer = (IVehicle *)0x0;
  }
  else {
    CVar2 = (pIVar1)->enteringIVehiclePtr();
  }
  return CAutoPtr_const_IVehicle_int_{(decltype(CAutoPtr_const_IVehicle_int_::m_pPointer))(CVar2.m_pPointer)};
}

// 0x193b88 CLifeActor_Character::vehicleDoor
EVehicleDoor CLifeActor_Character::vehicleDoor() {
  ILifeInstance_Character *pIVar1;
  EVehicleDoor EVar2;
  
  pIVar1 = (this->m_piCharacterInstance).m_pPointer;
  if (pIVar1 == nullptr) {
    EVar2 = this->m_vehicleDoor;
  }
  else {
    EVar2 = (pIVar1)->vehicleDoor();
  }
  return EVar2;
}

// 0x193bc0 CLifeActor_Character::targetPosition
struct MAv4 CLifeActor_Character::targetPosition() {
  ILifeInstance_Character *pIVar1;
  MAv4 MVar2;
  
  pIVar1 = (this->m_piCharacterInstance).m_pPointer;
  if (pIVar1 == (ILifeInstance_Character *)0x0) {
    MVar2.m_Vector = *&(this->m_targetPosition).m_Vector;
  }
  else {
    MVar2 = (pIVar1)->targetPosition();
  }
  return AP_VEC<MAv4>(MVar2.m_Vector);
}

// 0x193bf8 CLifeActor_Character::PlayMissionSpecificAnimation
bool CLifeActor_Character::PlayMissionSpecificAnimation(unsigned int hashName, unsigned int slot, bool startNow) {
  ILifeInstance_Character *pIVar1;
  bool bVar2;
  
  pIVar1 = (this->m_piCharacterInstance).m_pPointer;
  if (pIVar1 == nullptr) {
    bVar2 = true;
  }
  else {
    bVar2 = (pIVar1)->PlayMissionSpecificAnimation(hashName, slot, startNow);
  }
  return bVar2;
}

// 0x193c30 CLifeActor_Character::KillMissionAnimations
void CLifeActor_Character::KillMissionAnimations() {
  ILifeInstance_Character *pIVar1;
  
  pIVar1 = (this->m_piCharacterInstance).m_pPointer;
  if (pIVar1 != nullptr) {
    (pIVar1)->KillMissionAnimations();
  }
  return;
}

// 0x193c68 CLifeActor_Character::IsPlayMissionSpecificAnimation
eMissionAnimationPlayingState CLifeActor_Character::IsPlayMissionSpecificAnimation(unsigned int hashName, unsigned int slot) {
  ILifeInstance_Character *pIVar1;
  eMissionAnimationPlayingState eVar2;
  
  pIVar1 = (this->m_piCharacterInstance).m_pPointer;
  if (pIVar1 == nullptr) {
    eVar2 = eMissionAnimationPlayingState_finished;
  }
  else {
    eVar2 = (pIVar1)->IsPlayMissionSpecificAnimation(hashName, slot);
  }
  return eVar2;
}

// 0x193ca0 CLifeActor_Character::health
float CLifeActor_Character::health() {
  ILifeInstance_Character *pIVar1;
  float fVar2;
  
  pIVar1 = (this->m_piCharacterInstance).m_pPointer;
  if (pIVar1 == nullptr) {
    fVar2 = this->m_health;
  }
  else {
    fVar2 = (pIVar1)->health();
  }
  return fVar2;
}

// 0x193ce0 CLifeActor_Character::setHealth
void CLifeActor_Character::setHealth(float health) {
  ILifeInstance_Character *pIVar1;
  float fVar2;
  
  fVar2 = 1.5f;
  this->m_health = health;
  if ((1.5f < health) || (fVar2 = 0.0f, health < 0.0f)) {
    this->m_health = fVar2;
    pIVar1 = (this->m_piCharacterInstance).m_pPointer;
  }
  else {
    pIVar1 = (this->m_piCharacterInstance).m_pPointer;
  }
  if (pIVar1 != nullptr) {
    (pIVar1)->setHealth(this->m_health)
    ;
  }
  return;
}

// 0x193d50 CLifeActor_Character::speed
float CLifeActor_Character::speed(Enum__8_28228 AICharacterSpeed) {
	struct ILifeInstance_Character *instance = m_piCharacterInstance.m_pPointer;
	if (instance != nullptr) return instance->speed(AICharacterSpeed);
	switch ((uint32)AICharacterSpeed) {   // jump table at 0x431ca0
	case 1: return strafeSpeed();
	case 2: return walkSpeed();
	case 3: return runSpeed();
	case 4: return dashSpeed();
	default: return 0.0f;
	}
}

// 0x193df8 CLifeActor_Character::walkSpeed
float CLifeActor_Character::walkSpeed() {
  ILifeInstance_Character *pIVar1;
  float fVar2;
  
  pIVar1 = (this->m_piCharacterInstance).m_pPointer;
  if (pIVar1 == nullptr) {
    fVar2 = 1.938f;
  }
  else {
    fVar2 = (pIVar1)->walkSpeed();
  }
  return fVar2;
}

// 0x193e40 CLifeActor_Character::runSpeed
float CLifeActor_Character::runSpeed() {
  ILifeInstance_Character *pIVar1;
  float fVar2;
  
  pIVar1 = (this->m_piCharacterInstance).m_pPointer;
  if (pIVar1 == nullptr) {
    fVar2 = 4.7999997f;
  }
  else {
    fVar2 = (pIVar1)->runSpeed();
  }
  return fVar2;
}

// 0x193e88 CLifeActor_Character::dashSpeed
float CLifeActor_Character::dashSpeed() {
  ILifeInstance_Character *pIVar1;
  float fVar2;
  
  pIVar1 = (this->m_piCharacterInstance).m_pPointer;
  if (pIVar1 == nullptr) {
    fVar2 = 7.5f;
  }
  else {
    fVar2 = (pIVar1)->dashSpeed();
  }
  return fVar2;
}

// 0x193ec8 CLifeActor_Character::strafeSpeed
float CLifeActor_Character::strafeSpeed() {
  ILifeInstance_Character *pIVar1;
  float fVar2;
  
  pIVar1 = (this->m_piCharacterInstance).m_pPointer;
  if (pIVar1 == nullptr) {
    fVar2 = 4.7999997f;
  }
  else {
    fVar2 = (pIVar1)->strafeSpeed();
  }
  return fVar2;
}

// 0x193f10 CLifeActor_Character::DealWtihPlayerCollision
void CLifeActor_Character::DealWtihPlayerCollision(struct MAv4 &PlayersLocation, struct MAv4 &CharactersLocation, struct MAv4 &PositionChange) {
	// locals in the PS2 build (incl. inlined callees):
	// float CharacterWidth;
	// MAreal result;
  float CharactersLocation_x;
  float CharactersLocation_y;
  float CharactersLocation_z;
  float CharactersLocation_w;
  
  CharactersLocation_x = AP_F4(PlayersLocation.m_Vector)[0] - AP_F4(CharactersLocation.m_Vector)[0];
  CharactersLocation_y = AP_F4(PlayersLocation.m_Vector)[1] - AP_F4(CharactersLocation.m_Vector)[1];
  CharactersLocation_z = AP_F4(PlayersLocation.m_Vector)[2] - AP_F4(CharactersLocation.m_Vector)[2];
  CharactersLocation_w = AP_F4(PlayersLocation.m_Vector)[3] - AP_F4(CharactersLocation.m_Vector)[3];
  if ((SQRT(CharactersLocation_x * CharactersLocation_x + CharactersLocation_y * CharactersLocation_y + CharactersLocation_z * CharactersLocation_z + CharactersLocation_w * CharactersLocation_w) < 0.8f) && (0.0f < AP_F4(PositionChange.m_Vector)[0] * CharactersLocation_x + AP_F4(PositionChange.m_Vector)[1] * CharactersLocation_y + AP_F4(PositionChange.m_Vector)[2] * CharactersLocation_z + AP_F4(PositionChange.m_Vector)[3] * CharactersLocation_w)) {
    AP_SET3(PositionChange.m_Vector, 0.0f, 0.0f, 0.0f);
  }
  return;
}

// 0x193fa0 CLifeActor_Character::shootIfWeaponDrawnCallBackPtr
struct CAutoPtr_const_Life__Actor__Character__ShootIfWeaponDrawnCallBackClass_int_ CLifeActor_Character::shootIfWeaponDrawnCallBackPtr() {
  if ((this->m_shootIfWeaponDrawnCallBackStack).m_allocator.m_size == 0) {
    return CAutoPtr_const_Life__Actor__Character__ShootIfWeaponDrawnCallBackClass_int_{(decltype(CAutoPtr_const_Life__Actor__Character__ShootIfWeaponDrawnCallBackClass_int_::m_pPointer))((ShootIfWeaponDrawnCallBackClass *)0x0)};
  }
  return CAutoPtr_const_Life__Actor__Character__ShootIfWeaponDrawnCallBackClass_int_{(decltype(CAutoPtr_const_Life__Actor__Character__ShootIfWeaponDrawnCallBackClass_int_::m_pPointer))((ShootIfWeaponDrawnCallBackClass *)(this->m_shootIfWeaponDrawnCallBackStack).m_end.next[1].prev)};
}

// 0x193fc0 CLifeActor_Character::removeShootIfWeaponDrawnCallBackPtr
void CLifeActor_Character::removeShootIfWeaponDrawnCallBackPtr(struct CAutoPtr_const_Life__Actor__Character__ShootIfWeaponDrawnCallBackClass_int_ shootIfWeaponDrawnCallBackPtr) {
	m_shootIfWeaponDrawnCallBackStack.remove(shootIfWeaponDrawnCallBackPtr);   // the PS2 passes a copy of the CAutoPtr
}

// 0x193fe8 CLifeActor_Character::meleeCallBackPtr
struct CAutoPtr_const_Life__Actor__Character__MeleeCallBackClass_int_ CLifeActor_Character::meleeCallBackPtr() {
  if ((this->m_meleeCallBackStack).m_allocator.m_size == 0) {
    return CAutoPtr_const_Life__Actor__Character__MeleeCallBackClass_int_{(decltype(CAutoPtr_const_Life__Actor__Character__MeleeCallBackClass_int_::m_pPointer))((MeleeCallBackClass *)0x0)}
    ;
  }
  return CAutoPtr_const_Life__Actor__Character__MeleeCallBackClass_int_{(decltype(CAutoPtr_const_Life__Actor__Character__MeleeCallBackClass_int_::m_pPointer))((MeleeCallBackClass *)(this->m_meleeCallBackStack).m_end.next[1].prev)};
}

// 0x194008 CLifeActor_Character::removeMeleeCallBackPtr
void CLifeActor_Character::removeMeleeCallBackPtr(struct CAutoPtr_const_Life__Actor__Character__MeleeCallBackClass_int_ meleeCallBackPtr) {
  CAutoPtr_const_Life__Actor__Character__MeleeCallBackClass_int_ aCStack_20 [4];
  
  aCStack_20[0] =
       (CAutoPtr_const_Life__Actor__Character__MeleeCallBackClass_int_)CAutoPtr_const_Life__Actor__Character__MeleeCallBackClass_int_{(decltype(CAutoPtr_const_Life__Actor__Character__MeleeCallBackClass_int_::m_pPointer))(meleeCallBackPtr.m_pPointer)};
  ((fuz__fixed_list_hamster__CAutoPtr_Life__Actor__Character__MeleeCallBackClass__int___5__ri__fuz_container_failure_policy_ *)(&this->m_meleeCallBackStack))->fuz__fixed_list_hamster__CAutoPtr_Life__Actor__Character__MeleeCallBackClass__int___5__ri__fuz_container_failure_policy_::remove((aCStack_20)[0]);
  return;
}

// 0x194030 CLifeActor_Character::weaponDrawnCallBackPtr
struct CAutoPtr_const_Life__Actor__Character__WeaponDrawnCallBackClass_int_ CLifeActor_Character::weaponDrawnCallBackPtr() {
  if ((this->m_weaponDrawnCallBackStack).m_allocator.m_size == 0) {
    return CAutoPtr_const_Life__Actor__Character__WeaponDrawnCallBackClass_int_{(decltype(CAutoPtr_const_Life__Actor__Character__WeaponDrawnCallBackClass_int_::m_pPointer))((WeaponDrawnCallBackClass *)0x0)};
  }
  return CAutoPtr_const_Life__Actor__Character__WeaponDrawnCallBackClass_int_{(decltype(CAutoPtr_const_Life__Actor__Character__WeaponDrawnCallBackClass_int_::m_pPointer))((WeaponDrawnCallBackClass *)(this->m_weaponDrawnCallBackStack).m_end.next[1].prev)};
}

// 0x194050 CLifeActor_Character::removeWeaponDrawnCallBackPtr
void CLifeActor_Character::removeWeaponDrawnCallBackPtr(struct CAutoPtr_const_Life__Actor__Character__WeaponDrawnCallBackClass_int_ weaponDrawnCallBackPtr) {
	m_weaponDrawnCallBackStack.remove(weaponDrawnCallBackPtr);   // the PS2 passes a copy of the CAutoPtr
}

// 0x194078 CLifeActor_Character::vehiclePtrCallBackPtr
struct CAutoPtr_const_Life__Actor__Character__VehiclePtrCallBackClass_int_ CLifeActor_Character::vehiclePtrCallBackPtr() {
  if ((this->m_vehiclePtrCallBackStack).m_allocator.m_size == 0) {
    return CAutoPtr_const_Life__Actor__Character__VehiclePtrCallBackClass_int_{(decltype(CAutoPtr_const_Life__Actor__Character__VehiclePtrCallBackClass_int_::m_pPointer))((VehiclePtrCallBackClass *)0x0)};
  }
  return CAutoPtr_const_Life__Actor__Character__VehiclePtrCallBackClass_int_{(decltype(CAutoPtr_const_Life__Actor__Character__VehiclePtrCallBackClass_int_::m_pPointer))((VehiclePtrCallBackClass *)(this->m_vehiclePtrCallBackStack).m_end.next[1].prev)};
}

// 0x194098 CLifeActor_Character::removeVehiclePtrCallBackPtr
void CLifeActor_Character::removeVehiclePtrCallBackPtr(struct CAutoPtr_const_Life__Actor__Character__VehiclePtrCallBackClass_int_ vehiclePtrCallBackPtr) {
	m_vehiclePtrCallBackStack.remove(vehiclePtrCallBackPtr);   // the PS2 passes a copy of the CAutoPtr
}

// 0x1940c0 CLifeActor_Character::vehicleDoorCallBackPtr
struct CAutoPtr_const_Life__Actor__Character__VehicleDoorCallBackClass_int_ CLifeActor_Character::vehicleDoorCallBackPtr() {
  if ((this->m_vehicleDoorCallBackStack).m_allocator.m_size == 0) {
    return CAutoPtr_const_Life__Actor__Character__VehicleDoorCallBackClass_int_{(decltype(CAutoPtr_const_Life__Actor__Character__VehicleDoorCallBackClass_int_::m_pPointer))((VehicleDoorCallBackClass *)0x0)};
  }
  return CAutoPtr_const_Life__Actor__Character__VehicleDoorCallBackClass_int_{(decltype(CAutoPtr_const_Life__Actor__Character__VehicleDoorCallBackClass_int_::m_pPointer))((VehicleDoorCallBackClass *)(this->m_vehicleDoorCallBackStack).m_end.next[1].prev)};
}

// 0x1940e0 CLifeActor_Character::removeVehicleDoorCallBackPtr
void CLifeActor_Character::removeVehicleDoorCallBackPtr(struct CAutoPtr_const_Life__Actor__Character__VehicleDoorCallBackClass_int_ vehicleDoorCallBackPtr) {
	m_vehicleDoorCallBackStack.remove(vehicleDoorCallBackPtr);   // the PS2 passes a copy of the CAutoPtr
}

// 0x194108 CLifeActor_Character::targetPositionCallBackPtr
struct CAutoPtr_const_Life__Actor__Character__TargetPositionCallBackClass_int_ CLifeActor_Character::targetPositionCallBackPtr() {
  if ((this->m_targetPositionCallBackStack).m_allocator.m_size == 0) {
    return CAutoPtr_const_Life__Actor__Character__TargetPositionCallBackClass_int_{(decltype(CAutoPtr_const_Life__Actor__Character__TargetPositionCallBackClass_int_::m_pPointer))((TargetPositionCallBackClass *)0x0)};
  }
  return CAutoPtr_const_Life__Actor__Character__TargetPositionCallBackClass_int_{(decltype(CAutoPtr_const_Life__Actor__Character__TargetPositionCallBackClass_int_::m_pPointer))((TargetPositionCallBackClass *)(this->m_targetPositionCallBackStack).m_end.next[1].prev)};
}

// 0x194128 CLifeActor_Character::removeTargetPositionCallBackPtr
void CLifeActor_Character::removeTargetPositionCallBackPtr(struct CAutoPtr_const_Life__Actor__Character__TargetPositionCallBackClass_int_ targetPositionCallBackPtr) {
	m_targetPositionCallBackStack.remove(targetPositionCallBackPtr);   // the PS2 passes a copy of the CAutoPtr
}

// 0x194150 CLifeActor_Character::removeTargetInaccuracyCallBackPtr
void CLifeActor_Character::removeTargetInaccuracyCallBackPtr(struct CAutoPtr_const_Life__Actor__Character__TargetInaccuracyCallBackClass_int_ targetInaccuracyCallBackPtr) {
	m_targetInaccuracyCallBackStack.remove(targetInaccuracyCallBackPtr);   // the PS2 passes a copy of the CAutoPtr
}

// 0x194178 CLifeActor_Character::targetInaccuracyCallBackPtr
struct CAutoPtr_const_Life__Actor__Character__TargetInaccuracyCallBackClass_int_ CLifeActor_Character::targetInaccuracyCallBackPtr() {
  if ((this->m_targetInaccuracyCallBackStack).m_allocator.m_size == 0) {
    return CAutoPtr_const_Life__Actor__Character__TargetInaccuracyCallBackClass_int_{(decltype(CAutoPtr_const_Life__Actor__Character__TargetInaccuracyCallBackClass_int_::m_pPointer))((TargetInaccuracyCallBackClass *)0x0)};
  }
  return CAutoPtr_const_Life__Actor__Character__TargetInaccuracyCallBackClass_int_{(decltype(CAutoPtr_const_Life__Actor__Character__TargetInaccuracyCallBackClass_int_::m_pPointer))((TargetInaccuracyCallBackClass *)(this->m_targetInaccuracyCallBackStack).m_end.next[1].prev)}
  ;
}

// 0x194198 CLifeActor_Character::GetEmbarkationState
EDriverEmbarkationState CLifeActor_Character::GetEmbarkationState() {
  ILifeInstance_Character *pIVar1;
  EDriverEmbarkationState EVar2;
  
  pIVar1 = (this->m_piCharacterInstance).m_pPointer;
  if (pIVar1 == nullptr) {
    EVar2 = EDriverEmbarkationState_OutOfVehicle;
  }
  else {
    EVar2 = (pIVar1)->GetEmbarkationState();
  }
  return EVar2;
}

// 0x1941d0 CLifeActor_Character::IsExitingMissionTruck
bool CLifeActor_Character::IsExitingMissionTruck() {
  ILifeInstance_Character *pIVar1;
  bool bVar2;
  
  pIVar1 = (this->m_piCharacterInstance).m_pPointer;
  if (pIVar1 == nullptr) {
    bVar2 = false;
  }
  else {
    bVar2 = (pIVar1)->IsExitingMissionTruck();
  }
  return bVar2;
}

