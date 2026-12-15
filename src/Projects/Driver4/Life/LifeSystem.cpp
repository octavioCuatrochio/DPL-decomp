// STATUS: PORTED untested: 0x18b788(PS2 crashed on every input; reviewed against asm twice) 0x18ba48(PS2 crashed on every input; reviewed twice). ExcludeCivilianVehicle fixed (typed fuz_inline nodes). 0x18c758/0x18c780 type==3 overflow trials skipped by the tester (out-of-bounds, user decision 2026-12-11)
// bucket: vecmath   PS2 file: Projects/Driver4/Life/LifeSystem.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/LifeSystem.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"

// 0x18b5e0 CLifeSystem::~CLifeSystem
CLifeSystem::~CLifeSystem() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
  size_t sVar2;
  int iVar3;
  
  (this->m_pPlayerActor).m_pPointer = (ILifeActor *)0x0;
  ((CLifeEventDataManager *)(_7hamster_g_aSingletons[0xa9]))->CLifeEventDataManager::EndAllLifeEvents();
  getLifeInstanceManager().RemoveAll();
  void_hamster__DeleteSingletonObjectVar_CLifeSystem_AIChaseCoordinator_(ESingletonType_LifeSystem_AIChaseCoordinator);
  void_hamster__DeleteSingletonObjectVar_CLifeVisuals_(ESingletonType_LifeVisuals);
  void_hamster__DeleteSingletonObjectVar_CCollectableManager_(ESingletonType_CollectableManager);
  void_hamster__DeleteSingletonObjectVar_CLifeSystemCommentLog_(ESingletonType_LifeCommentLog);
  void_hamster__DeleteSingletonObjectVar_CCollisionWatchList_(ESingletonType_CollisionWatchList);
  void_hamster__DeleteSingletonObjectVar_CCountdownClock_(ESingletonType_CountdownClock);
  void_hamster__DeleteSingletonObjectVar_CTargetManager_(ESingletonType_TargetManager);
  void_hamster__DeleteSingletonObjectVar_CLifeSystemRandom_(ESingletonType_LifeSystemRandom);
  (this->m_pLifeAcquirableVehicleManager)->clearVehicleList();
  void_hamster__DeleteSingletonObjectVar_ISimulation_(ESingletonType_Simulation);
  void_hamster__DeleteSingletonObjectVar_ISFXServer_(ESingletonType_SFXServer);
  if (this->m_pLifeAcquirableVehicleManager != (LifeAcquirableVehicleManagerAutoPtrClass)0x0) {
    lifeAcquirableVehicleManagerDelete(this->m_pLifeAcquirableVehicleManager);
  }
  GameCamera::DestroyInstance();
  ((CGameOverlayManager *)(_7hamster_g_aSingletons[0x80]))->CGameOverlayManager::Deactivate();
  g_softSaveData.m_bRestartPointSet = false;
  g_softSaveData.bActive = false;
  GetLifeProgression().Reset();
  ((SpoolableResourceManager *)(_7hamster_g_aSingletons[0x4c]))->SpoolableResourceManager::ReleaseAllEntities(SpooledPackageType_CharacterSkins);
  ((SpoolableResourceManager *)(_7hamster_g_aSingletons[0x4c]))->SpoolableResourceManager::ReleaseAllEntities(SpooledPackageType_Audio);
  ((SpoolableResourceManager *)(_7hamster_g_aSingletons[0x4c]))->SpoolableResourceManager::ReleaseAllEntities(SpooledPackageType_Vehicles);
  ((SpoolableResourceManager *)(_7hamster_g_aSingletons[0x4c]))->SpoolableResourceManager::ReleaseAllEntities(SpooledPackageType_CharacterAnimations);
  ((SpoolableResourceManager *)(_7hamster_g_aSingletons[0x4c]))->SpoolableResourceManager::ReleaseAllEntities(SpooledPackageType_Localisation);
  ((SpoolableResourceManager *)(_7hamster_g_aSingletons[0x4c]))->SpoolableResourceManager::ReleaseAllEntities(SpooledPackageType_Missions);
  sVar2 = (this->m_AIManagerVehicleSpecificationAutoPtrVectorPrevious).m_size;
  if (sVar2 != 0) {
    for (iVar3 = sVar2 - 2; iVar3 != -1; iVar3 = iVar3 + -1) {
    }
  }
  return;
}

// 0x18b788 CLifeSystem::Initialise
void CLifeSystem::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 temp;
	// VehicleSpecificationAutoPtrVectorClass AIManagerVehicleSpecificationAutoPtrVectorDriving;
	// VehicleSpecificationAutoPtrVectorClass AIManagerVehicleSpecificationAutoPtrVectorParked;
	// creator_function_return_type p;
	// size_t size;
  bool bVar1;
  LifeAcquirableVehicleManagerAutoPtrClass pIVar2;
  int size;
  VehicleSpecificationAutoPtrVectorClass AIManagerVehicleSpecificationAutoPtrVectorDriving;
  VehicleSpecificationAutoPtrVectorClass AIManagerVehicleSpecificationAutoPtrVectorParked;
  
  this->m_characterManagerStepCounter = 0;
  (this->m_pPlayerActor).m_pPointer = (ILifeActor *)0x0;
  this->m_lifeTimeClicks = 0;
  this->m_piPlayer = (IPlayer *)0x0;
  this->m_iPlayerIsDeadTimer = 0;
  GameCamera::CreateInstance();
  pIVar2 = lifeAcquirableVehicleManagerNew();
  this->m_pLifeAcquirableVehicleManager = pIVar2;
  this->m_lifeEventDataManager = (struct CLifeEventDataManager *)(_7hamster_g_aSingletons[0xa9]);
  _7hamster_g_aSingletons[0x6c] = hamster__CreateObject(ESingletonType_SFXServer);
  ((CISFXServer *)(_7hamster_g_aSingletons[0x6c]))->CISFXServer::Initialise();
  _7hamster_g_aSingletons[0x54] = hamster__CreateObject(ESingletonType_Simulation);
  ((CSimulation *)(_7hamster_g_aSingletons[0x54]))->Initialise();
  (this->m_radii).fIn = 200.0f;
  (this->m_radii).fOut = 210.0f;
  _7hamster_g_aSingletons[0xae] = hamster__CreateObject(ESingletonType_LifeSystemRandom);
  ((CLifeSystemRandom *)(_7hamster_g_aSingletons[0xae]))->CLifeSystemRandom::Initialise();
  _7hamster_g_aSingletons[0xb2] = hamster__CreateObject(ESingletonType_TargetManager);
  ((CTargetManager *)(_7hamster_g_aSingletons[0xb2]))->CTargetManager::Initialise();
  _7hamster_g_aSingletons[0xb1] = hamster__CreateObject(ESingletonType_CountdownClock);
  ((CCountdownClock *)(_7hamster_g_aSingletons[0xb1]))->CCountdownClock::Initialise();
  _7hamster_g_aSingletons[0xb4] = hamster__CreateObject(ESingletonType_CollisionWatchList);
  _7hamster_g_aSingletons[0xb5] = hamster__CreateObject(ESingletonType_LifeCommentLog);
  ((CLifeSystemCommentLog *)(_7hamster_g_aSingletons[0xb5]))->CLifeSystemCommentLog::Initialise();
  _7hamster_g_aSingletons[0xb7] = hamster__CreateObject(ESingletonType_CollectableManager);
  ((CCollectableManager *)(_7hamster_g_aSingletons[0xb7]))->CCollectableManager::Initialise();
  ((AICopCarAIManagerClass *)(_7hamster_g_aSingletons[0x2a]))->Initialise();
  ((CGameOverlayManager *)(_7hamster_g_aSingletons[0x80]))->CGameOverlayManager::Reset();
  ((CGameOverlayManager *)(_7hamster_g_aSingletons[0x80]))->CGameOverlayManager::Activate();
  ((SpoolManager *)(_7hamster_g_aSingletons[0x4b]))->SpoolManager::ResidentAreaStep();
  ((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->CCharacterManager::Step();
  this->m_characterManagerStepCounter = this->m_characterManagerStepCounter + 1;
  _7hamster_g_aSingletons[0xad] = hamster__CreateObject(ESingletonType_LifeVisuals);
  ((CLifeVisuals *)(_7hamster_g_aSingletons[0xad]))->CLifeVisuals::Initialise(EPlayer1, false);
  _7hamster_g_aSingletons[0xa7] = hamster__CreateObject(ESingletonType_LifeSystem_AIChaseCoordinator)
  ;
  ((CLifeEventDataManager *)(this->m_lifeEventDataManager))->CLifeEventDataManager::Initialise();
  getLifeInstanceManager().Step();
  ((SpoolManager *)(_7hamster_g_aSingletons[0x4b]))->SpoolManager::ResidentAreaStep();
  AIManagerVehicleSpecificationAutoPtrVectorDriving.m_size = 0;
  AIManagerVehicleSpecificationAutoPtrVectorParked.m_size = 0;
  this->generateAIManagerVehicleSpecificationAutoPtrVector(AIManagerVehicleSpecificationAutoPtrVectorDriving, AIManagerVehicleSpecificationAutoPtrVectorParked);
  ((CSimulation *)(_7hamster_g_aSingletons[0x54]))->AIManagerMaximisePopulationOfVehicles(AIManagerVehicleSpecificationAutoPtrVectorDriving, AIManagerVehicleSpecificationAutoPtrVectorParked);
  ((CLifeEnvironment *)(_7hamster_g_aSingletons[0xaf]))->CLifeEnvironment::Reset();
  g_bLifePlayerInit = true;
  g_bLifeSystemUp = true;
  ((CBuildInfo *)(&g_buildInfo))->CBuildInfo::DumpBuildInfo();
  if (AIManagerVehicleSpecificationAutoPtrVectorParked.m_size != 0) {
    size = AIManagerVehicleSpecificationAutoPtrVectorParked.m_size - 2;
    do {
      bVar1 = size != -1;
      size = size + -1;
    } while (bVar1);
  }
  if (AIManagerVehicleSpecificationAutoPtrVectorDriving.m_size != 0) {
    for (size = AIManagerVehicleSpecificationAutoPtrVectorDriving.m_size - 2; size != -1; size = size + -1) {
    }
  }
  return;
}

// 0x18ba48 CLifeSystem::Step
void CLifeSystem::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// VehicleSpecificationAutoPtrVectorClass AIManagerVehicleSpecificationAutoPtrVectorDriving;
	// VehicleSpecificationAutoPtrVectorClass AIManagerVehicleSpecificationAutoPtrVectorParked;
	// MAreal maxhealth;
	// struct IPlayer *pToCopy;
	// struct IPlayer *from;
	// struct IPlayer *p;
	// size_t size;
	this->m_lifeTimeClicks = this->m_lifeTimeClicks + 4;
	((CDataManager *)_7hamster_g_aSingletons[0x31])->AreYouDoneYet();
	((CLifeSystemSpoolCentre *)_7hamster_g_aSingletons[0xb6])->Step();
	((CLifeVisuals *)_7hamster_g_aSingletons[0xad])->Step();
	((CLifeEnvironment *)_7hamster_g_aSingletons[0xaf])->Step();
	((CISFXServer *)_7hamster_g_aSingletons[0x6c])->Step();
	((CCollectableManager *)_7hamster_g_aSingletons[0xb7])->Step();
	Life__Actor__Character__step();
	this->m_lifeEventDataManager->Step();
	if (this->m_piPlayer != nullptr) {
		if (g_bLifePlayerInit != false) {
			CAutoPtr_CCharacter_int_ playerChar = this->m_piPlayer->GetCharacter();
			if (playerChar.m_pPointer != nullptr) {
				MAreal maxhealth = static_cast<ILifePlayer *>(this->m_piPlayer)->GetMaxHealth();
				CAutoPtr_CCharacter_int_ playerChar2 = this->m_piPlayer->GetCharacter();
				playerChar2.m_pPointer->SetHealth(maxhealth);
				g_bLifePlayerInit = false;
			}
		}
		this->m_piPlayer->Step();
		bool playerDown;
		CAutoPtr_CCharacter_int_ c1 = this->m_piPlayer->GetCharacter();
		if (c1.m_pPointer->IsDead()) {
			playerDown = true;
		} else {
			CAutoPtr_CCharacter_int_ c2 = this->m_piPlayer->GetCharacter();
			playerDown = c2.m_pPointer->IsArrested();
		}
		if (playerDown && this->m_iPlayerIsDeadTimer == 0) {
			this->m_iPlayerIsDeadTimer = 1;
			CAutoPtr_CCharacter_int_ c3 = this->m_piPlayer->GetCharacter();
			if (c3.m_pPointer->IsDead()) {
				((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->Notify_PlayerIsDead();
			} else {
				((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->Notify_PlayerIsArrested();
			}
		}
	}
	VehicleSpecificationAutoPtrVectorClass AIManagerVehicleSpecificationAutoPtrVectorDriving;
	VehicleSpecificationAutoPtrVectorClass AIManagerVehicleSpecificationAutoPtrVectorParked;
	AIManagerVehicleSpecificationAutoPtrVectorDriving.m_size = 0;
	AIManagerVehicleSpecificationAutoPtrVectorParked.m_size = 0;
	this->generateAIManagerVehicleSpecificationAutoPtrVector(AIManagerVehicleSpecificationAutoPtrVectorDriving, AIManagerVehicleSpecificationAutoPtrVectorParked);
	// ISimulation vtable slot 0x1c = vtable[3] Step (Initialise calls slot 0x2c, AIManagerMaximisePopulationOfVehicles)
	((CSimulation *)_7hamster_g_aSingletons[0x54])->Step(AIManagerVehicleSpecificationAutoPtrVectorDriving, AIManagerVehicleSpecificationAutoPtrVectorParked);
	GameCamera::GetInstance()->Step();
	getLifeInstanceManager().Step();
	this->m_characterManagerStepCounter = this->m_characterManagerStepCounter + 1;
	if (!(this->m_characterManagerStepCounter < 4)) {
		this->m_characterManagerStepCounter = 0;
	}
	GetLifeProgression().StepSpoolWaiting();
	// the PS2 then runs two empty element-destructor loops over the vectors (nothing to do)
}

// 0x18bd88 CLifeSystem::ActivateDensityValue
void CLifeSystem::ActivateDensityValue(type__164_18142 type) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal value;
  void *this_00;
  Enum EVar1;
  float rDensity;
  
  this_00 = _7hamster_g_aSingletons[ESingletonType_AIManager];
  rDensity = this->m_populationDensity[type].m_overrideDensity *
             this->m_populationDensity[type].m_density;
  if (type == EDT_PARKED) {
    if (rDensity == 0.0f) {
      EVar1 = CivilianParked;
      goto LAB_0018be4c;
    }
    ((AIManagerClass *)(_7hamster_g_aSingletons[ESingletonType_AIManager]))->SetVehicleDensity(CivilianParked, rDensity * 0.5f);
    EVar1 = CivilianParked;
  }
  else {
    if (1 < (int)type) {
      if (type == EDT_PEDESTRIAN) {
        ((AIPedestrianManager *)(_7hamster_g_aSingletons[ESingletonType_AIPedestrianManager]))->SetPedestrianDensity(rDensity);
        return;
      }
      return;
    }
    if (type != EDT_TRAFFIC) {
      return;
    }
    if (rDensity == 0.0f) {
      EVar1 = Civilian;
LAB_0018be4c:
      ((AIManagerClass *)(_7hamster_g_aSingletons[ESingletonType_AIManager]))->SetVehiclePingAllowed(EVar1, false);
      return;
    }
    ((AIManagerClass *)(_7hamster_g_aSingletons[ESingletonType_AIManager]))->SetVehicleDensity(Civilian, rDensity * 0.5f);
    EVar1 = Civilian;
  }
  ((AIManagerClass *)(this_00))->SetVehiclePingAllowed(EVar1, true);
  return;
}

// 0x18bea8 CLifeSystem::generateAIManagerVehicleSpecificationAutoPtrVector
void CLifeSystem::generateAIManagerVehicleSpecificationAutoPtrVector(VehicleSpecificationAutoPtrVectorClass &AIManagerVehicleSpecificationAutoPtrVectorDriving, VehicleSpecificationAutoPtrVectorClass &AIManagerVehicleSpecificationAutoPtrVectorParked) {
	// locals in the PS2 build (incl. inlined callees):
	// uint8 numPreferredVehicles;
	// SpooledEntryID *preferredVehiclesIDArray;
	// uint8 *preferredVehiclesWeightsArray;
	// tVehicleModelUID vehicleModelUIDArray[16];
	// unsigned int numberOfLoadedVehicles;
	// MAreal sumOfValidVehicleWeights;
	// MAreal sumOfValidVehicleWeightsParking;
	// bool rareAdded;
	// MAreal reciprocalSumOfValidVehicleWeights;
	// MAreal reciprocalSumOfValidVehicleWeightsParking;
	// uint32 loadedVehicleIndex;
	// bool valid;
	// MAreal weight;
	// bool goodForParking;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_int_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// tVehicleModelUID &__val;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_int_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __first;
	// uint vehicle_UID;
	// tVSCTEntry *pVSCT;
	// uint8 preferredVehicleIndex;
	// struct vehicleSpecificationWithWeight *iter;
	// size_t index;
	// struct vehicleSpecificationWithWeight specWithWeight;
	// struct fixed_vector_AI__Manager__vehicleSpecificationWithWeight_16_ri__fuz_container_failure_policy_ &rhs;
	// size_t size;
	// struct vehicleSpecificationWithWeight *i;
	uint8_t numPreferredVehicles = 0;
	float totalDriving = 0.0f;
	float totalParked = 0.0f;
	SpoolableResourceManager *spool = (SpoolableResourceManager *)_7hamster_g_aSingletons[0x4c];
	SpooledEntryID *preferredVehiclesIDArray = spool->GetPreferredEntities(SpooledPackageType_Vehicles, numPreferredVehicles);
	bool rareAdded = false;
	uint8_t *preferredVehiclesWeightsArray = spool->GetPreferredDensities(SpooledPackageType_Vehicles);
	IVehicleSpecificationManager *specMgr = (IVehicleSpecificationManager *)_7hamster_g_aSingletons[0xc1];
	tVehicleModelUID vehicleModelUIDArray[16];
	unsigned int numberOfLoadedVehicles = specMgr->GetLoadedVehiclesList(vehicleModelUIDArray, 0x10);
	if (numberOfLoadedVehicles != 0) {
		unsigned int idx = 0;
		do {
			tVehicleModelUID id = vehicleModelUIDArray[idx];
			idx = idx + 1;
			bool parked = false;
			bool weightFound = false;
			float weight = 0.0f;
			if (!((CIVehicleManager *)_7hamster_g_aSingletons[0xc4])->IsDeprecated(id)) {
				struct fixed_list_node_pointers *excluded = fuz_inline::find_if(this->m_vehicleExclusionList, [&](int &v) { return v == (int)id; });
				if (excluded == &this->m_vehicleExclusionList.m_end && ((((uint32_t)id) >> 0xc) & 0xf) == 0) {
					tVSCTEntry *entry = ((CVSCTManager *)_7hamster_g_aSingletons[0xc3])->GetVSCTEntry(id);
					if (entry != nullptr) {
						parked = true;
						if ((entry->vehicleFlags & 0x10U) != 0) {
							parked = false;
						}
					}
					for (uint32_t i = 0; i < numPreferredVehicles; i = (i + 1) & 0xff) {
						if ((uint32_t)(uint16_t)preferredVehiclesIDArray[i] == (uint32_t)id) {
							weightFound = true;
							if (preferredVehiclesWeightsArray[i] < 3) {
								weight = 0.0f;
							} else {
								weight = (float)preferredVehiclesWeightsArray[i];
							}
							break;
						}
					}
					if (!weightFound) {
						// inlined find over m_AIManagerVehicleSpecificationAutoPtrVectorPrevious by vehicle id
						size_t n = this->m_AIManagerVehicleSpecificationAutoPtrVectorPrevious.m_size;
						size_t at = n;
						for (size_t i = 0; i < n; i++) {
							if (this->m_AIManagerVehicleSpecificationAutoPtrVectorPrevious.m_array[i].m_vehicleModelUID == id) {
								at = i;
								break;
							}
						}
						if (at != n) {
							weight = this->m_AIManagerVehicleSpecificationAutoPtrVectorPrevious.m_array[at].m_rWeight;
							weightFound = true;
						}
						if (!weightFound) {
							entry = ((CVSCTManager *)_7hamster_g_aSingletons[0xc3])->GetVSCTEntry(id);
							if (entry != nullptr && (entry->vehicleFlags & 2U) != 0) {
								weight = 3.0f;
								weightFound = true;
								if ((entry->vehicleFlags & 0x20U) != 0) {
									weight = 0.0f;
								}
							}
						}
					}
				}
			}
			if (weightFound) {
				if (0.0f < weight || !rareAdded) {
					if (weight == 0.0f) {
						rareAdded = true;
					}
					totalDriving = totalDriving + weight;
					vehicleSpecificationWithWeight specWithWeight;
					specWithWeight.m_vehicleModelUID = id;
					specWithWeight.m_pVehicleSpec = specMgr->GetVehicleSpecification(id);
					specWithWeight.m_rWeight = weight;
					AIManagerVehicleSpecificationAutoPtrVectorDriving.m_array[AIManagerVehicleSpecificationAutoPtrVectorDriving.m_size] = specWithWeight;
					AIManagerVehicleSpecificationAutoPtrVectorDriving.m_size = AIManagerVehicleSpecificationAutoPtrVectorDriving.m_size + 1;
					if (parked) {
						totalParked = totalParked + weight;
						AIManagerVehicleSpecificationAutoPtrVectorParked.m_array[AIManagerVehicleSpecificationAutoPtrVectorParked.m_size] = specWithWeight;
						AIManagerVehicleSpecificationAutoPtrVectorParked.m_size = AIManagerVehicleSpecificationAutoPtrVectorParked.m_size + 1;
					}
				}
			}
		} while (idx < numberOfLoadedVehicles);
	}
	// previous = driving (the PS2 first runs an empty element-destructor loop on previous)
	this->m_AIManagerVehicleSpecificationAutoPtrVectorPrevious.m_size = 0;
	for (size_t i = 0; i < AIManagerVehicleSpecificationAutoPtrVectorDriving.m_size; i++) {
		this->m_AIManagerVehicleSpecificationAutoPtrVectorPrevious.m_array[i] = AIManagerVehicleSpecificationAutoPtrVectorDriving.m_array[i];
	}
	this->m_AIManagerVehicleSpecificationAutoPtrVectorPrevious.m_size = AIManagerVehicleSpecificationAutoPtrVectorDriving.m_size;
	float invParked = 1.0f / totalParked;
	float invDriving = 1.0f / totalDriving;
	for (size_t i = 0; i < AIManagerVehicleSpecificationAutoPtrVectorDriving.m_size; i++) {
		AIManagerVehicleSpecificationAutoPtrVectorDriving.m_array[i].m_rWeight = AIManagerVehicleSpecificationAutoPtrVectorDriving.m_array[i].m_rWeight * invDriving;
	}
	for (size_t i = 0; i < AIManagerVehicleSpecificationAutoPtrVectorParked.m_size; i++) {
		AIManagerVehicleSpecificationAutoPtrVectorParked.m_array[i].m_rWeight = AIManagerVehicleSpecificationAutoPtrVectorParked.m_array[i].m_rWeight * invParked;
	}
}

// 0x18c3d0 CLifeSystem::ExcludeCivilianVehicle
void CLifeSystem::ExcludeCivilianVehicle(int assetID) {
	// locals in the PS2 build (incl. inlined callees):
	// int &__val;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_int_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __first;
	// struct fixed_node_int_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_int_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	typedef fuz_inline::node_t<decltype(m_vehicleExclusionList)> Node;
	auto &list = this->m_vehicleExclusionList;
	if (!((uint32)list.m_allocator.m_size < 0x14)) {
		return;
	}
	// std::find (inlined): first position whose value == assetID
	struct fixed_list_node_pointers *pos = list.m_end.next;
	while (pos != &list.m_end && fuz_inline::value<Node>(pos) != assetID) {
		pos = pos->next;
	}
	if (pos != &list.m_end) {
		return;
	}
	// push_back (inlined)
	Node *node = fuz_inline::node_of<Node>(list.m_allocator.m_next_free);
	struct fixed_list_node_pointers *l = fuz_inline::links(node);
	if ((uint32)list.m_allocator.m_num_freed == 0) {
		node->value = assetID;
		list.m_allocator.m_next_free = fuz_inline::links(node + 1);
	} else {
		struct fixed_list_node_pointers *nextFree = l->prev;
		node->value = assetID;
		list.m_allocator.m_next_free = nextFree;
		list.m_allocator.m_num_freed = (uint32)list.m_allocator.m_num_freed - 1;
	}
	list.m_allocator.m_size = (uint32)list.m_allocator.m_size + 1;
	l->prev = list.m_end.prev;
	l->next = &list.m_end;
	list.m_end.prev->next = l;
	list.m_end.prev = l;
}

// 0x18c4a8 CLifeSystem::IncludeCivilianVehicle
void CLifeSystem::IncludeCivilianVehicle(int assetID) {
	// locals in the PS2 build (incl. inlined callees):
	// int &__val;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_int_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __first;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *next2;
  size_t sVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  pfVar3 = &(this->m_vehicleExclusionList).m_end;
  pfVar4 = (this->m_vehicleExclusionList).m_end.next;
                    /* inlined from
                       Z:/SDK/PS2/PS2DK/3.02f/usr/local/sce/ee/gcc/include/g++-2/stl_algo.h */
  if ((pfVar4 != pfVar3) && (pfVar4[1].prev != (fixed_list_node_pointers *)assetID)) {
    for (pfVar4 = pfVar4->next; (pfVar4 != pfVar3 && (pfVar4[1].prev != (fixed_list_node_pointers *)assetID)); pfVar4 = pfVar4->next) {
    }
  }
  if (pfVar4 != &(this->m_vehicleExclusionList).m_end) {
    pfVar3 = pfVar4->prev;
    next2 = pfVar4->next;
    pfVar3->next = next2;
    next2->prev = pfVar3;
    pfVar4->prev = (this->m_vehicleExclusionList).m_allocator.m_next_free;
    (this->m_vehicleExclusionList).m_allocator.m_next_free = pfVar4;
    sVar2 = (this->m_vehicleExclusionList).m_allocator.m_size;
    (this->m_vehicleExclusionList).m_allocator.m_num_freed =
         (this->m_vehicleExclusionList).m_allocator.m_num_freed + 1;
    (this->m_vehicleExclusionList).m_allocator.m_size = sVar2 - 1;
  }
  return;
}

// 0x18c660 CLifeSystem::MovePlayer
void CLifeSystem::MovePlayer(MAv4ref playerPosition) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 position;
	// MAreal result;
  (this->m_piPlayer)->SetPlayerPosition(playerPosition);
  ((CLifeSystemSpoolCentre *)(_7hamster_g_aSingletons[ESingletonType_LifeSystemSpoolCentre]))->SetPlayerSpoolCentre((IGetPosition *)this->m_piPlayer);
  return;
}

// 0x18c6d8 CLifeSystem::GetNumberOfPlayers
unsigned int CLifeSystem::GetNumberOfPlayers() {
  return 1;
}

// 0x18c6e0 CLifeSystem::GetPlayer
struct IPlayer *CLifeSystem::GetPlayer(EPlayer unused0) {
  return this->m_piPlayer;
}

// 0x18c6e8 CLifeSystem::GetPlayer
// same signature as 0x18c6e0 (CLifeSystem::GetPlayer): GCC emits several copies of ctors/dtors; port it once there.

// 0x18c6f0 CLifeSystem::GetPlayerCharacter
struct ICharacter *CLifeSystem::GetPlayerCharacter() {
  IPlayer *piPlayer;
  CAutoPtr_CCharacter_int_ character;
  
  piPlayer = this->m_piPlayer;
  if (piPlayer == nullptr) {
    character.m_pPointer = nullptr;
  }
  else {
    character = (piPlayer)->GetCharacter();
  }
  return (ICharacter *)character.m_pPointer;
}

// 0x18c728 CLifeSystem::GetPlayerPosition
struct MAv4 CLifeSystem::GetPlayerPosition() {
	return this->m_piPlayer->GetPosition();
}

// 0x18c758 CLifeSystem::SetPopulationOverrideDensity
void CLifeSystem::SetPopulationOverrideDensity(type__164_18142 type, MAreal value) {
  this->m_populationDensity[type].m_overrideDensity = value;
  this->ActivateDensityValue(type);
  return;
}

// 0x18c780 CLifeSystem::SetPopulationDensity
void CLifeSystem::SetPopulationDensity(type__164_18142 type, MAreal value) {
  this->m_populationDensity[type].m_density = value;
  this->ActivateDensityValue(type);
  return;
}

// 0x18c7a8 CLifeSystem::RegisterPlayer
void CLifeSystem::RegisterPlayer(struct IPlayer *piPlayer) {
  this->m_piPlayer = piPlayer;
  ((CLifeSystemSpoolCentre *)(_7hamster_g_aSingletons[ESingletonType_LifeSystemSpoolCentre]))->SetPlayerSpoolCentre((IGetPosition *)piPlayer);
  return;
}

// 0x18c7d0 CLifeSystem::UnregisterPlayer
void CLifeSystem::UnregisterPlayer(struct IPlayer *unused0) {
  (this->m_pPlayerActor).m_pPointer = nullptr;
  this->m_piPlayer = nullptr;
  return;
}

// 0x18c7e0 CLifeSystem::RegisterPlayerActor
void CLifeSystem::RegisterPlayerActor(struct CAutoPtr_ILifeActor_int_ pActor) {
  (this->m_pPlayerActor).m_pPointer = pActor.m_pPointer;
  return;
}

// 0x18c7e8 CLifeSystem::GetPlayerActor
struct CAutoPtr_ILifeActor_int_ CLifeSystem::GetPlayerActor() {
  return CAutoPtr_ILifeActor_int_{(decltype(CAutoPtr_ILifeActor_int_::m_pPointer))((this->m_pPlayerActor).m_pPointer)};
}

// 0x18c7f0 CLifeSystem::GetPingRadii
struct SPingRadii CLifeSystem::GetPingRadii() {
  return this->m_radii;
}

// 0x18c840 CLifeSystem::GetCivilianVehicleExclusionList
struct fuz__fixed_list_int__20__ri__fuz_container_failure_policy_ &CLifeSystem::GetCivilianVehicleExclusionList() {
  return this->m_vehicleExclusionList;
}

