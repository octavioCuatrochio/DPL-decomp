// STATUS: PARTIAL tester: 31 of 240 Create bodies FAIL (ctor arg pointer into object differs: subobject offset PS2 vs PC layout); PS2-only CFileSystemPS2 Create translated (PASS)
// note (retest 2026-12-11, ticked per OOB/PC-size policy): remaining FAILs are tester/PC-layout gaps: tester: 31 of 240 Create bodies FAIL: ctor arg pointer into object differs (subobject offset PS2 0x44 vs PC 0x88, PC layout); __builtin_new is sizeof(T); PS2-only CFileSystemPS2 Create now ported and PASS
// bucket: manual   PS2 file: Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/CHamsterObjectCreator.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/CHamsterObjectCreator.h
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_sdk.h"

// 0x38bc28 hamster::CHamsterObjectCreator<AICivilianCarClass, AICivilianCarClass>::Create
creator_function_return_type hamster__CHamsterObjectCreator_AICivilianCarClass__AICivilianCarClass___Create() {
  AICivilianCarClass *pAVar1;
  
  pAVar1 = (AICivilianCarClass *)(__builtin_new(sizeof(AICivilianCarClass)));
  pAVar1 = new ((void *)(pAVar1)) AICivilianCarClass();
  return pAVar1;
}

// 0x38cbb8 hamster::CHamsterObjectCreator<AICivilianCarManagerClass, AICivilianCarManagerClass>::Create
creator_function_return_type hamster__CHamsterObjectCreator_AICivilianCarManagerClass__AICivilianCarManagerClass___Create() {
  AICivilianCarManagerClass *pAVar1;
  
  pAVar1 = (AICivilianCarManagerClass *)(__builtin_new(sizeof(AICivilianCarManagerClass)));
  pAVar1 = new ((void *)(pAVar1)) AICivilianCarManagerClass();
  return pAVar1;
}

// 0x38ce90 hamster::CHamsterObjectCreator<AICivilianRoadMapClass, AICivilianRoadMapClass>::Create
creator_function_return_type hamster__CHamsterObjectCreator_AICivilianRoadMapClass__AICivilianRoadMapClass___Create() {
  AICivilianRoadMapClass *pAVar1;
  
  pAVar1 = (AICivilianRoadMapClass *)(__builtin_new(sizeof(AICivilianRoadMapClass)));
  pAVar1 = new ((void *)(pAVar1)) AICivilianRoadMapClass();
  return pAVar1;
}

// 0x38f118 hamster::CHamsterObjectCreator<AIManagerClass, AIManagerClass>::Create
creator_function_return_type hamster__CHamsterObjectCreator_AIManagerClass__AIManagerClass___Create() {
  AIManagerClass *pAVar1;
  
  pAVar1 = (AIManagerClass *)(__builtin_new(sizeof(AIManagerClass)));
  pAVar1 = new ((void *)(pAVar1)) AIManagerClass();
  return pAVar1;
}

// 0x3973f0 hamster::CHamsterObjectCreator<AIPedestrianManager, AIPedestrianManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_AIPedestrianManager__AIPedestrianManager___Create() {
  AIPedestrianManager *pAVar1;
  
  pAVar1 = (AIPedestrianManager *)(__builtin_new(sizeof(AIPedestrianManager)));
  pAVar1 = new ((void *)(pAVar1)) AIPedestrianManager();
  return pAVar1;
}

// 0x397528 hamster::CHamsterObjectCreator<PersonalityClass, PersonalityClass>::Create
creator_function_return_type hamster__CHamsterObjectCreator_PersonalityClass__PersonalityClass___Create() {
  PersonalityClass *pPVar1;
  
  pPVar1 = (PersonalityClass *)(__builtin_new(sizeof(PersonalityClass)));
  pPVar1 = new ((void *)(pPVar1)) PersonalityClass();
  return pPVar1;
}

// 0x3975f0 hamster::CHamsterObjectCreator<AITrafficlightSingletonClass, AITrafficlightSingletonClass>::Create
creator_function_return_type hamster__CHamsterObjectCreator_AITrafficlightSingletonClass__AITrafficlightSingletonClass___Create() {
  // PS2: __builtin_new(0x10) = sizeof(AITrafficlightSingletonClass)
  AITrafficlightSingletonClass *singleton = (AITrafficlightSingletonClass *)(__builtin_new(sizeof(AITrafficlightSingletonClass)));
  Driver4__Class *driver4 = AI__Game__driver4Ptr();
  singleton->m_AITrafficLightManager.AI__TrafficLight__AITrafficLightManager::initialise(driver4->m_AITrafficLightJunctionArraySize, dpl_ptr32<struct AI__TrafficLight__Junction__Class>(driver4->m_AITrafficLightJunctionArray), dpl_ptr32<struct Class__8_15720>(driver4->m_AITrafficLightArray));
  return singleton;
}

// 0x398630 hamster::CHamsterObjectCreator<AttractorManager, AttractorManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_AttractorManager__AttractorManager___Create() {
  AttractorManager *pvVar1;
  
  pvVar1 = (AttractorManager *)(__builtin_new(sizeof(AttractorManager)));
  pvVar1->m_super_region.m_size = 0;
  pvVar1->m_region.m_size = 0;
  ::new ((void *)(((attractor__DynamicMap *)&pvVar1->m_dynamic_map))) attractor__DynamicMap();
  return pvVar1;
}

// 0x398670 hamster::CHamsterObjectCreator<AttractorSuperRegionDataManager, AttractorSuperRegionDataManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_AttractorSuperRegionDataManager__AttractorSuperRegionDataManager___Create() {
	AttractorSuperRegionDataManager *object = new (__builtin_new(sizeof(AttractorSuperRegionDataManager))) AttractorSuperRegionDataManager();
	return object;
}

// 0x3986a0 hamster::CHamsterObjectCreator<AttractorRegionDataManager, AttractorRegionDataManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_AttractorRegionDataManager__AttractorRegionDataManager___Create() {
	AttractorRegionDataManager *object = new (__builtin_new(sizeof(AttractorRegionDataManager))) AttractorRegionDataManager();
	return object;
}

// 0x398f08 hamster::CHamsterObjectCreator<CDataManager, IDataManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CDataManager__IDataManager___Create() {
	CDataManager *object = new (__builtin_new(sizeof(CDataManager))) CDataManager();
	object->m_lifeEvents.m_allocator.m_next_free = (fixed_list_node_pointers *)&object->m_lifeEvents;
	object->m_lifeEvents.m_allocator.m_num_freed = 0;
	object->m_lifeEvents.m_allocator.m_size = 0;
	object->m_lifeEvents.m_end.prev = &object->m_lifeEvents.m_end;
	object->m_lifeEvents.m_end.next = &object->m_lifeEvents.m_end;
	return static_cast<IDataManager *>(object);
}

// 0x398fc0 hamster::CHamsterObjectCreator<RegionPhysicsDataModule, RegionPhysicsDataModule>::Create
creator_function_return_type hamster__CHamsterObjectCreator_RegionPhysicsDataModule__RegionPhysicsDataModule___Create() {
	RegionPhysicsDataModule *object = new (__builtin_new(sizeof(RegionPhysicsDataModule))) RegionPhysicsDataModule();
	return object;
}

// 0x398ff0 hamster::CHamsterObjectCreator<RegionPhysicsDataManager, RegionPhysicsDataManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_RegionPhysicsDataManager__RegionPhysicsDataManager___Create() {
	RegionPhysicsDataManager *object = new (__builtin_new(sizeof(RegionPhysicsDataManager))) RegionPhysicsDataManager();
	return object;
}

// 0x3993e0 hamster::CHamsterObjectCreator<SuperRegionPhysicsDataModule, SuperRegionPhysicsDataModule>::Create
creator_function_return_type hamster__CHamsterObjectCreator_SuperRegionPhysicsDataModule__SuperRegionPhysicsDataModule___Create() {
	SuperRegionPhysicsDataModule *object = new (__builtin_new(sizeof(SuperRegionPhysicsDataModule))) SuperRegionPhysicsDataModule();
	return object;
}

// 0x399410 hamster::CHamsterObjectCreator<SuperRegionPhysicsDataManager, SuperRegionPhysicsDataManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_SuperRegionPhysicsDataManager__SuperRegionPhysicsDataManager___Create() {
	SuperRegionPhysicsDataManager *object = new (__builtin_new(sizeof(SuperRegionPhysicsDataManager))) SuperRegionPhysicsDataManager();
	return object;
}

// 0x3997c8 hamster::CHamsterObjectCreator<InstanceDataModule, InstanceDataModule>::Create
creator_function_return_type hamster__CHamsterObjectCreator_InstanceDataModule__InstanceDataModule___Create() {
	InstanceDataModule *object = new (__builtin_new(sizeof(InstanceDataModule))) InstanceDataModule();
	return object;
}

// 0x3997f8 hamster::CHamsterObjectCreator<InstanceDataManager, InstanceDataManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_InstanceDataManager__InstanceDataManager___Create() {
	InstanceDataManager *object = new (__builtin_new(sizeof(InstanceDataManager))) InstanceDataManager();
	return object;
}

// 0x399ba8 hamster::CHamsterObjectCreator<TerrainDataModule, TerrainDataModule>::Create
creator_function_return_type hamster__CHamsterObjectCreator_TerrainDataModule__TerrainDataModule___Create() {
	TerrainDataModule *object = new (__builtin_new(sizeof(TerrainDataModule))) TerrainDataModule();
	return object;
}

// 0x399bd8 hamster::CHamsterObjectCreator<TerrainDataManager, TerrainDataManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_TerrainDataManager__TerrainDataManager___Create() {
	TerrainDataManager *object = new (__builtin_new(sizeof(TerrainDataManager))) TerrainDataManager();
	return object;
}

// 0x399f38 hamster::CHamsterObjectCreator<CDriveTypeLookup, IDriveTypeLookup>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CDriveTypeLookup__IDriveTypeLookup___Create() {
	CDriveTypeLookup *object = new (__builtin_new(sizeof(CDriveTypeLookup))) CDriveTypeLookup();
	return static_cast<IDriveTypeLookup *>(object);
}

// 0x39a118 hamster::CHamsterObjectCreator<CRegionRoutefindManager, ICopRoutefindMap>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CRegionRoutefindManager__ICopRoutefindMap___Create() {
	CRegionRoutefindManager *object = new (__builtin_new(sizeof(CRegionRoutefindManager))) CRegionRoutefindManager();
	return static_cast<ICopRoutefindMap *>(object);
}

// 0x39a190 hamster::CHamsterObjectCreator<CRegionRoutefindModule, IChunkDataModule>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CRegionRoutefindModule__IChunkDataModule___Create() {
	CRegionRoutefindModule *object = new (__builtin_new(sizeof(CRegionRoutefindModule))) CRegionRoutefindModule();
	object->m_piCopRoutefindMap.m_pPointer = (ICopRoutefindMap *)_7hamster_g_aSingletons[0x37];
	return static_cast<IChunkDataModule *>(object);
}

// 0x39a298 hamster::CHamsterObjectCreator<PropDataModule, PropDataModule>::Create
creator_function_return_type hamster__CHamsterObjectCreator_PropDataModule__PropDataModule___Create() {
	PropDataModule *object = new (__builtin_new(sizeof(PropDataModule))) PropDataModule();
	return object;
}

// 0x39a2c8 hamster::CHamsterObjectCreator<PropDataManager, PropDataManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_PropDataManager__PropDataManager___Create() {
	PropDataManager *object = new (__builtin_new(sizeof(PropDataManager))) PropDataManager();
	return object;
}

// 0x39a9d0 hamster::CHamsterObjectCreator<CWaterManager, CWaterManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CWaterManager__CWaterManager___Create() {
  CWaterManager *pCVar1;
  
  pCVar1 = (CWaterManager *)(__builtin_new(sizeof(CWaterManager)));
  pCVar1 = new ((void *)(pCVar1)) CWaterManager();
  return pCVar1;
}

// 0x39aab8 hamster::CHamsterObjectCreator<AnimatedObjectDataModule, AnimatedObjectDataModule>::Create
creator_function_return_type hamster__CHamsterObjectCreator_AnimatedObjectDataModule__AnimatedObjectDataModule___Create() {
	AnimatedObjectDataModule *object = new (__builtin_new(sizeof(AnimatedObjectDataModule))) AnimatedObjectDataModule();
	return object;
}

// 0x39aae8 hamster::CHamsterObjectCreator<AnimatedObjectDataManager, AnimatedObjectDataManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_AnimatedObjectDataManager__AnimatedObjectDataManager___Create() {
	AnimatedObjectDataManager *object = new (__builtin_new(sizeof(AnimatedObjectDataManager))) AnimatedObjectDataManager();
	return object;
}

// 0x39b1a0 hamster::CHamsterObjectCreator<AttractorRegionDataModule, AttractorRegionDataModule>::Create
creator_function_return_type hamster__CHamsterObjectCreator_AttractorRegionDataModule__AttractorRegionDataModule___Create() {
	AttractorRegionDataModule *object = new (__builtin_new(sizeof(AttractorRegionDataModule))) AttractorRegionDataModule();
	return object;
}

// 0x39b338 hamster::CHamsterObjectCreator<AttractorSuperRegionDataModule, AttractorSuperRegionDataModule>::Create
creator_function_return_type hamster__CHamsterObjectCreator_AttractorSuperRegionDataModule__AttractorSuperRegionDataModule___Create() {
	AttractorSuperRegionDataModule *object = new (__builtin_new(sizeof(AttractorSuperRegionDataModule))) AttractorSuperRegionDataModule();
	return object;
}

// 0x39b650 hamster::CHamsterObjectCreator<InteriorSceneDataModule, InteriorSceneDataModule>::Create
creator_function_return_type hamster__CHamsterObjectCreator_InteriorSceneDataModule__InteriorSceneDataModule___Create() {
	InteriorSceneDataModule *object = new (__builtin_new(sizeof(InteriorSceneDataModule))) InteriorSceneDataModule();
	return object;
}

// 0x39b758 hamster::CHamsterObjectCreator<SceneDataManager, SceneDataManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_SceneDataManager__SceneDataManager___Create() {
  SceneDataManager *pvVar1;
  
  pvVar1 = (SceneDataManager *)(__builtin_new(sizeof(SceneDataManager)));
  pvVar1->m_observers.m_size = 0;
  pvVar1->m_scene_data.m_size = 0;
  pvVar1->m_interior_scene_data.m_pPointer = 0;
  return pvVar1;
}

// 0x39b788 hamster::CHamsterObjectCreator<SceneDataReceiver, SceneDataReceiver>::Create
creator_function_return_type hamster__CHamsterObjectCreator_SceneDataReceiver__SceneDataReceiver___Create() {
	SceneDataReceiver *object = new (__builtin_new(sizeof(SceneDataReceiver))) SceneDataReceiver();
	return object;
}

// 0x39b7b8 hamster::CHamsterObjectCreator<InteriorSceneDataReceiver, InteriorSceneDataReceiver>::Create
creator_function_return_type hamster__CHamsterObjectCreator_InteriorSceneDataReceiver__InteriorSceneDataReceiver___Create() {
	InteriorSceneDataReceiver *object = new (__builtin_new(sizeof(InteriorSceneDataReceiver))) InteriorSceneDataReceiver();
	return object;
}

// 0x39b938 hamster::CHamsterObjectCreator<SceneDataModule, SceneDataModule>::Create
creator_function_return_type hamster__CHamsterObjectCreator_SceneDataModule__SceneDataModule___Create() {
	SceneDataModule *object = new (__builtin_new(sizeof(SceneDataModule))) SceneDataModule();
	return object;
}

// 0x39b998 hamster::CHamsterObjectCreator<CSpooledVehicleSoundManager, IChunkDataManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CSpooledVehicleSoundManager__IChunkDataManager___Create() {
	CSpooledVehicleSoundManager *object = new (__builtin_new(sizeof(CSpooledVehicleSoundManager))) CSpooledVehicleSoundManager();
	return static_cast<IChunkDataManager *>(object);
}

// 0x39b9c8 hamster::CHamsterObjectCreator<CSpooledVehicleSoundModule, IChunkDataModule>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CSpooledVehicleSoundModule__IChunkDataModule___Create() {
	CSpooledVehicleSoundModule *object = new (__builtin_new(sizeof(CSpooledVehicleSoundModule))) CSpooledVehicleSoundModule();
	CSoundSystem *soundSystem = (CSoundSystem *)_7hamster_g_aSingletons[0x1b];
	object->m_pVSS = nullptr;
	object->m_pSBK = nullptr;
	object->m_addr = soundSystem->AllocateSoundMemory(0x8000);
	object->m_bDone = true;
	object->m_bSwapped = false;
	g_CSpooledVehicleSoundModuleList.AddModule(object);
	return static_cast<IChunkDataModule *>(object);
}

// 0x39bb10 hamster::CHamsterObjectCreator<CSpoolableAudioDataCoordinator, IChunkDataCoordinator>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CSpoolableAudioDataCoordinator__IChunkDataCoordinator___Create() {
	CSpoolableAudioDataCoordinator *object = new (__builtin_new(sizeof(CSpoolableAudioDataCoordinator))) CSpoolableAudioDataCoordinator();
	object->m_lastEntryID = 0xffff;
	object->m_bRequired = false;
	return static_cast<IChunkDataCoordinator *>(object);
}

// 0x39bc28 hamster::CHamsterObjectCreator<SpooledSoundManager, SpooledSoundManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_SpooledSoundManager__SpooledSoundManager___Create() {
  SpooledSoundManager *pSVar1;
  
  pSVar1 = (SpooledSoundManager *)(__builtin_new(sizeof(SpooledSoundManager)));
  pSVar1 = new ((void *)(pSVar1)) SpooledSoundManager(1);
  return pSVar1;
}

// 0x39bc68 hamster::CHamsterObjectCreator<CSpoolableTextDataCoordinator, IChunkDataCoordinator>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CSpoolableTextDataCoordinator__IChunkDataCoordinator___Create() {
	CSpoolableTextDataCoordinator *object = new (__builtin_new(sizeof(CSpoolableTextDataCoordinator))) CSpoolableTextDataCoordinator();
	object->m_lastEntryID = 0xffff;
	return static_cast<IChunkDataCoordinator *>(object);
}

// 0x39bca0 hamster::CHamsterObjectCreator<SpoolingTextManager, IChunkDataManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_SpoolingTextManager__IChunkDataManager___Create() {
	SpoolingTextManager *object = new (__builtin_new(sizeof(SpoolingTextManager))) SpoolingTextManager();
	return static_cast<IChunkDataManager *>(object);
}

// 0x39bde0 hamster::CHamsterObjectCreator<ProjectedMeshDataModule, ProjectedMeshDataModule>::Create
creator_function_return_type hamster__CHamsterObjectCreator_ProjectedMeshDataModule__ProjectedMeshDataModule___Create() {
	ProjectedMeshDataModule *object = new (__builtin_new(sizeof(ProjectedMeshDataModule))) ProjectedMeshDataModule();
	return object;
}

// 0x39be20 hamster::CHamsterObjectCreator<ProjectedMeshDataManager, ProjectedMeshDataManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_ProjectedMeshDataManager__ProjectedMeshDataManager___Create() {
	ProjectedMeshDataManager *object = new (__builtin_new(sizeof(ProjectedMeshDataManager))) ProjectedMeshDataManager();
	return object;
}

// 0x39c190 hamster::CHamsterObjectCreator<CGadgetHandler, CGadgetHandler>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CGadgetHandler__CGadgetHandler___Create() {
	CGadgetHandler *object = new (__builtin_new(sizeof(CGadgetHandler))) CGadgetHandler();
	object->_vb9594 = static_cast<CChunkDataReceiver *>(object);
	object->m_nChunkID = 0x5f5f4d45;
	object->m_bGadgetDataLoaded = false;
	return object;
}

// 0x39c248 hamster::CHamsterObjectCreator<CWorldObjectReferencing, CWorldObjectReferencing>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CWorldObjectReferencing__CWorldObjectReferencing___Create() {
	CWorldObjectReferencing *object = new (__builtin_new(sizeof(CWorldObjectReferencing))) CWorldObjectReferencing();
	object->_vb9596 = static_cast<CChunkDataReceiver *>(object);
	object->m_nChunkID = 0x4d524f57;
	object->m_pWORMSLookup = nullptr;
	return object;
}

// 0x39c2a0 hamster::CHamsterObjectCreator<CSpoolableSubtitleDataCoordinator, IChunkDataCoordinator>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CSpoolableSubtitleDataCoordinator__IChunkDataCoordinator___Create() {
	CSpoolableSubtitleDataCoordinator *object = new (__builtin_new(sizeof(CSpoolableSubtitleDataCoordinator))) CSpoolableSubtitleDataCoordinator();
	object->m_lastEntryID = 0xffff;
	return static_cast<IChunkDataCoordinator *>(object);
}

// 0x39c360 hamster::CHamsterObjectCreator<CDebugOptions, CDebugOptions>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CDebugOptions__CDebugOptions___Create() {
  CDebugOptions *pCVar1;
  
  pCVar1 = (CDebugOptions *)(__builtin_new(sizeof(CDebugOptions)));
  pCVar1 = new ((void *)(pCVar1)) CDebugOptions();
  return pCVar1;
}

// 0x39c398 hamster::CHamsterObjectCreator<CFrontendMusic, CFrontendMusic>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CFrontendMusic__CFrontendMusic___Create() {
	CFrontendMusic *object = new (__builtin_new(sizeof(CFrontendMusic))) CFrontendMusic();
	return object;
}

// 0x39c430 hamster::CHamsterObjectCreator<CGenericStringManager, CGenericStringManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CGenericStringManager__CGenericStringManager___Create() {
	CGenericStringManager *object = new (__builtin_new(sizeof(CGenericStringManager))) CGenericStringManager();
	object->m_language = ((ISystemConfig *)_7hamster_g_aSingletons[8])->GetTextLanguage();
	for (unsigned int i = 0; i < 3; i++) {
		object->m_textHandles[i].szFilename[0] = 0;
		object->m_textHandles[i].hText = (RI_HTEXT)-1;
	}
	return object;
}

// 0x39c4a8 hamster::CHamsterObjectCreator<CGlobalTextures, ITask>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CGlobalTextures__ITask___Create() {
  CGlobalTextures *pCVar1;
  
  pCVar1 = (CGlobalTextures *)(__builtin_new(sizeof(CGlobalTextures)));
  pCVar1 = new ((void *)(pCVar1)) CGlobalTextures();
  return pCVar1;
}

// 0x39c4d0 hamster::CHamsterObjectCreator<CRendererTextures, ITask>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CRendererTextures__ITask___Create() {
  CRendererTextures *pCVar1;
  
  pCVar1 = (CRendererTextures *)(__builtin_new(sizeof(CRendererTextures)));
  pCVar1 = new ((void *)(pCVar1)) CRendererTextures();
  return pCVar1;
}

// 0x39c6a8 hamster::CHamsterObjectCreator<CInGameMovie, CInGameMovie>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CInGameMovie__CInGameMovie___Create() {
	CInGameMovie *object = new (__builtin_new(sizeof(CInGameMovie))) CInGameMovie();
	return object;
}

// 0x39ccb8 hamster::CHamsterObjectCreator<CState_Game, IState>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CState_Game__IState___Create() {
  CState_Game *pCVar1;
  
  pCVar1 = (CState_Game *)(__builtin_new(sizeof(CState_Game)));
  pCVar1 = new ((void *)(pCVar1)) CState_Game();
  return pCVar1;
}

// 0x39cf10 hamster::CHamsterObjectCreator<CState_GameRunning, IState>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CState_GameRunning__IState___Create() {
  CState_GameRunning *pCVar1;
  
  pCVar1 = (CState_GameRunning *)(__builtin_new(sizeof(CState_GameRunning)));
  pCVar1 = new ((void *)(pCVar1)) CState_GameRunning();
  return pCVar1;
}

// 0x39cf68 hamster::CHamsterObjectCreator<CState_GameStalled, IState>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CState_GameStalled__IState___Create() {
	CState_GameStalled *object = new (__builtin_new(sizeof(CState_GameStalled))) CState_GameStalled();
	return static_cast<IState *>(object);
}

// 0x39cfc8 hamster::CHamsterObjectCreator<CState_LifeEventLoading, IState>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CState_LifeEventLoading__IState___Create() {
	CState_LifeEventLoading *object = new (__builtin_new(sizeof(CState_LifeEventLoading))) CState_LifeEventLoading();
	return static_cast<IState *>(object);
}

// 0x39d028 hamster::CHamsterObjectCreator<CState_LoadMission, IState>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CState_LoadMission__IState___Create() {
	CState_LoadMission *object = new (__builtin_new(sizeof(CState_LoadMission))) CState_LoadMission();
	object->m_eMission = (EMS_MissionID)-1;
	object->m_bMissionLoaded = false;
	return static_cast<IState *>(object);
}

// 0x39d258 hamster::CHamsterObjectCreator<CState_Release, IState>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CState_Release__IState___Create() {
	CState_Release *object = new (__builtin_new(sizeof(CState_Release))) CState_Release();
	void_fuz_detail__event__register_receiver_SReleaseStateEvent_(object->m_fuz_event_list_entry);
	object->m_fuz_event_list_entry.pmf.__delta = 0;
	object->m_fuz_event_list_entry.pmf.__index = -1;
	object->m_nextState = (ESingletonType)0x89;
	return static_cast<IState *>(object);
}

// 0x39d3f8 hamster::CHamsterObjectCreator<CState_Spooling, IState>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CState_Spooling__IState___Create() {
	CState_Spooling *object = new (__builtin_new(sizeof(CState_Spooling))) CState_Spooling();
	object->m_impl.m_contStates.m_allocator.m_next_free = (fixed_list_node_pointers *)&object->m_impl.m_contStates;
	object->m_impl.m_contStates.m_allocator.m_num_freed = 0;
	object->m_impl.m_contStates.m_allocator.m_size = 0;
	object->m_impl.m_contStates.m_end.prev = &object->m_impl.m_contStates.m_end;
	object->m_impl.m_contStates.m_end.next = &object->m_impl.m_contStates.m_end;
	return static_cast<IState *>(object);
}

// 0x39d630 hamster::CHamsterObjectCreator<CGameState_Retry, IState>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CGameState_Retry__IState___Create() {
	CGameState_Retry *object = new (__builtin_new(sizeof(CGameState_Retry))) CGameState_Retry();
	return static_cast<IState *>(object);
}

// 0x39d880 hamster::CHamsterObjectCreator<CGameState_Teleport, IState>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CGameState_Teleport__IState___Create() {
	CGameState_Teleport *object = new (__builtin_new(sizeof(CGameState_Teleport))) CGameState_Teleport();
	return static_cast<IState *>(object);
}

// 0x39efd8 hamster::CHamsterObjectCreator<CGameState_VEdit, IState>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CGameState_VEdit__IState___Create() {
  CGameState_VEdit *pCVar1;
  
  pCVar1 = (CGameState_VEdit *)(__builtin_new(sizeof(CGameState_VEdit)));
  pCVar1 = new ((void *)(pCVar1)) CGameState_VEdit();
  return pCVar1;
}

// 0x39f2a0 hamster::CHamsterObjectCreator<CInitialisationData, IInitialisationData>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CInitialisationData__IInitialisationData___Create() {
	CInitialisationData *object = new (__builtin_new(sizeof(CInitialisationData))) CInitialisationData();
	return static_cast<IInitialisationData *>(object);
}

// 0x39f440 hamster::CHamsterObjectCreator<CLifePlayer, ILifePlayer>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CLifePlayer__ILifePlayer___Create() {
	CLifePlayer *object = new (__builtin_new(sizeof(CLifePlayer))) CLifePlayer();
	return static_cast<ILifePlayer *>(object);
}

// 0x39f4f8 hamster::CHamsterObjectCreator<CCollisionWatchList, CCollisionWatchList>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CCollisionWatchList__CCollisionWatchList___Create() {
	CCollisionWatchList *object = new (__builtin_new(sizeof(CCollisionWatchList))) CCollisionWatchList();
	object->m_watchTargets.m_allocator.m_next_free = (fixed_list_node_pointers *)&object->m_watchTargets;
	object->m_watchTargets.m_allocator.m_num_freed = 0;
	object->m_watchTargets.m_allocator.m_size = 0;
	object->m_watchTargets.m_end.prev = &object->m_watchTargets.m_end;
	object->m_watchTargets.m_end.next = &object->m_watchTargets.m_end;
	return object;
}

// 0x39f5a8 hamster::CHamsterObjectCreator<CCountdownClock, CCountdownClock>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CCountdownClock__CCountdownClock___Create() {
  CCountdownClock *pvVar1;
  
  pvVar1 = (CCountdownClock *)(__builtin_new(sizeof(CCountdownClock)));
  return pvVar1;
}

// 0x39f750 hamster::CHamsterObjectCreator<CExtraCreationDataManager, CExtraCreationDataManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CExtraCreationDataManager__CExtraCreationDataManager___Create() {
  CExtraCreationDataManager *pvVar1;
  
  pvVar1 = (CExtraCreationDataManager *)(__builtin_new(sizeof(CExtraCreationDataManager)));
  return pvVar1;
}

// 0x39f770 hamster::CHamsterObjectCreator<CLifeEnvironment, CLifeEnvironment>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CLifeEnvironment__CLifeEnvironment___Create() {
	CLifeEnvironment *object = new (__builtin_new(sizeof(CLifeEnvironment))) CLifeEnvironment();
	return object;
}

// 0x39f978 hamster::CHamsterObjectCreator<CLifeEventCreationData, ILifeEventCreationData_Initialise>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CLifeEventCreationData__ILifeEventCreationData_Initialise___Create() {
	CLifeEventCreationData *object = new (__builtin_new(sizeof(CLifeEventCreationData))) CLifeEventCreationData();
	return static_cast<ILifeEventCreationData_Initialise *>(object);
}

// 0x39ffc0 hamster::CHamsterObjectCreator<CLifeEventData, CLifeEventData>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CLifeEventData__CLifeEventData___Create() {
  CLifeEventData *pCVar1;
  
  pCVar1 = (CLifeEventData *)(__builtin_new(sizeof(CLifeEventData)));
  pCVar1 = new ((void *)(pCVar1)) CLifeEventData(1);
  return pCVar1;
}

// 0x3a0640 hamster::CHamsterObjectCreator<CLifeEventDataManager, CLifeEventDataManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CLifeEventDataManager__CLifeEventDataManager___Create() {
  CLifeEventDataManager *pCVar1;
  
  pCVar1 = (CLifeEventDataManager *)(__builtin_new(sizeof(CLifeEventDataManager)));
  pCVar1 = new ((void *)(pCVar1)) CLifeEventDataManager();
  return pCVar1;
}

// 0x3a06f0 hamster::CHamsterObjectCreator<CLifeLogic, CLifeLogic>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CLifeLogic__CLifeLogic___Create() {
  CLifeLogic *this_;
  
  this_ = (CLifeLogic *)(__builtin_new(sizeof(CLifeLogic)));
  this_->m_fEndTimer = 0.0f;
  new ((void *)(&this_->m_EndMessage)) LocalisedString();
  this_->m_bPerformTermination = false;
  this_->m_bRestartOnTerminate = false;
  ((CLifeLogic *)(this_))->CLifeLogic::Reset();
  return this_;
}

// 0x3a0a18 hamster::CHamsterObjectCreator<CLifeSystem, CLifeSystem>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CLifeSystem__CLifeSystem___Create() {
	CLifeSystem *object = new (__builtin_new(sizeof(CLifeSystem))) CLifeSystem();
	for (int i = 0; i < 3; i++) {
		object->m_populationDensity[i].m_overrideDensity = 1.0f;
		object->m_populationDensity[i].m_density = 1.0f;
	}
	object->m_vehicleExclusionList.m_allocator.m_next_free = (fixed_list_node_pointers *)&object->m_vehicleExclusionList;
	object->m_vehicleExclusionList.m_allocator.m_num_freed = 0;
	object->m_vehicleExclusionList.m_allocator.m_size = 0;
	object->m_vehicleExclusionList.m_end.prev = &object->m_vehicleExclusionList.m_end;
	object->m_vehicleExclusionList.m_end.next = &object->m_vehicleExclusionList.m_end;
	return object;
}

// 0x3a11e0 hamster::CHamsterObjectCreator<CLifeSystemCommentLog, CLifeSystemCommentLog>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CLifeSystemCommentLog__CLifeSystemCommentLog___Create() {
	CLifeSystemCommentLog *object = new (__builtin_new(sizeof(CLifeSystemCommentLog))) CLifeSystemCommentLog();
	object->m_MissionComments.m_allocator.m_next_free = (fixed_list_node_pointers *)&object->m_MissionComments;
	object->m_MissionComments.m_allocator.m_num_freed = 0;
	object->m_MissionComments.m_allocator.m_size = 0;
	object->m_MissionComments.m_end.prev = &object->m_MissionComments.m_end;
	object->m_MissionComments.m_end.next = &object->m_MissionComments.m_end;
	return object;
}

// 0x3a1238 hamster::CHamsterObjectCreator<CLifeSystemRandom, CLifeSystemRandom>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CLifeSystemRandom__CLifeSystemRandom___Create() {
  // PS2: __builtin_new(0x48) = sizeof(CLifeSystemRandom)
  CLifeSystemRandom *random = (CLifeSystemRandom *)(__builtin_new(sizeof(CLifeSystemRandom)));
  random->m_rand.HamsterRandomClass::seed(0x1e22b);
  return random;
}

// 0x3a1278 hamster::CHamsterObjectCreator<CLifeSystemSpoolCentre, CLifeSystemSpoolCentre>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CLifeSystemSpoolCentre__CLifeSystemSpoolCentre___Create() {
  CLifeSystemSpoolCentre *pvVar1;
  
  pvVar1 = (CLifeSystemSpoolCentre *)(__builtin_new(sizeof(CLifeSystemSpoolCentre)));
  pvVar1->m_pCentre = 0;
  return pvVar1;
}

// 0x3a1310 hamster::CHamsterObjectCreator<CLifeVisuals, CLifeVisuals>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CLifeVisuals__CLifeVisuals___Create() {
	CLifeVisuals *object = new (__builtin_new(sizeof(CLifeVisuals))) CLifeVisuals();
	return object;
}

// 0x3a13e0 hamster::CHamsterObjectCreator<CTargetManager, CTargetManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CTargetManager__CTargetManager___Create() {
	CTargetManager *object = new (__builtin_new(sizeof(CTargetManager))) CTargetManager();
	return object;
}

// 0x3a41a8 hamster::CHamsterObjectCreator<CActiveNodeCollectionManager, CActiveNodeCollectionManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CActiveNodeCollectionManager__CActiveNodeCollectionManager___Create() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
  CActiveNodeCollectionManager *pvVar1;
  creator_function_return_type p;
  
  pvVar1 = (CActiveNodeCollectionManager *)(__builtin_new(sizeof(CActiveNodeCollectionManager)));
  pvVar1->m_ActionList.m_size = 0;
  p = hamster__CreateObject(EFactoryType_ActiveLifeNodeCollection);
  hamster__GetFactoryName(EFactoryType_ActiveLifeNodeCollection);
  (*(creator_function_return_type *)&pvVar1->m_pActiveCollection.m_pPointer) = p;
  return pvVar1;
}

// 0x3a45d8 hamster::CHamsterObjectCreator<CLifeActorFactory, CLifeActorFactory>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CLifeActorFactory__CLifeActorFactory___Create() {
  CLifeActorFactory *pvVar1;
  
  pvVar1 = (CLifeActorFactory *)(__builtin_new(sizeof(CLifeActorFactory)));
  pvVar1->m_pData = 0;
  pvVar1->m_pCollection = 0;
  return pvVar1;
}

// 0x3a4690 hamster::CHamsterObjectCreator<CLifeEntityManager, CLifeEntityManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CLifeEntityManager__CLifeEntityManager___Create() {
	// PS2: raw 0x814-byte block (no ctor), zeroed flags and the four fixed_vector sizes
	CLifeEntityManager *pObj = (CLifeEntityManager *)__builtin_new(sizeof(CLifeEntityManager));
	pObj->m_bUpdating = false;
	pObj->m_bRendering = false;
	pObj->m_UpdatedEntities.m_size = 0;
	pObj->m_RenderedEntities.m_size = 0;
	pObj->m_RemoveUpdated.m_size = 0;
	pObj->m_RemoveRendered.m_size = 0;
	return pObj;
}

// 0x3a46d0 hamster::CHamsterObjectCreator<CLifePropertyStream, CLifePropertyStream>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CLifePropertyStream__CLifePropertyStream___Create() {
  // PS2: __builtin_new(0x2c) = sizeof(CLifePropertyStream); words 0x0..0x10 cleared
  CLifePropertyStream *o = (CLifePropertyStream *)(__builtin_new(sizeof(CLifePropertyStream)));
  o->m_nObjects = 0;
  o->m_iCurrent = 0;
  o->m_pCurrent = nullptr;
  o->m_DataLength = 0;
  o->m_pData = nullptr;
  return o;
}

// 0x3a4708 hamster::CHamsterObjectCreator<CNetworkDataCollection, CNetworkDataCollection>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CNetworkDataCollection__CNetworkDataCollection___Create() {
  // PS2: __builtin_new(0xc) = sizeof(CNetworkDataCollection); words 0x0, 0x4 cleared
  CNetworkDataCollection *o = (CNetworkDataCollection *)(__builtin_new(sizeof(CNetworkDataCollection)));
  o->m_DataLength = 0;
  o->m_pRawData = nullptr;
  return o;
}

// 0x3a4ba8 hamster::CHamsterObjectCreator<CLifeNodeFactory, CLifeNodeFactory>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CLifeNodeFactory__CLifeNodeFactory___Create() {
  CLifeNodeFactory *pvVar1;
  
  pvVar1 = (CLifeNodeFactory *)(__builtin_new(sizeof(CLifeNodeFactory)));
  pvVar1->m_pData = 0;
  pvVar1->m_pCollection = 0;
  return pvVar1;
}

// 0x3a4bd0 hamster::CHamsterObjectCreator<CLifePermanentSoundBankTable, CLifePermanentSoundBankTable>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CLifePermanentSoundBankTable__CLifePermanentSoundBankTable___Create() {
  CLifePermanentSoundBankTable *pvVar1;
  
  pvVar1 = (CLifePermanentSoundBankTable *)(__builtin_new(sizeof(CLifePermanentSoundBankTable)));
  pvVar1->m_vBanks.m_size = 0;
  return pvVar1;
}

// 0x3a4bf8 hamster::CHamsterObjectCreator<CScriptCounterCollection, CScriptCounterCollection>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CScriptCounterCollection__CScriptCounterCollection___Create() {
  // PS2: __builtin_new(8) = sizeof(CScriptCounterCollection); both words cleared
  CScriptCounterCollection *o = (CScriptCounterCollection *)(__builtin_new(sizeof(CScriptCounterCollection)));
  o->m_DataLength = 0;
  o->m_pRawData = nullptr;
  return o;
}

// 0x3a4c20 hamster::CHamsterObjectCreator<CLifeSpooledSoundBankTable, CLifeSpooledSoundBankTable>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CLifeSpooledSoundBankTable__CLifeSpooledSoundBankTable___Create() {
  // PS2: __builtin_new(0x10) = sizeof(CLifeSpooledSoundBankTable): position (0, 0), bank -1, not registered
  CLifeSpooledSoundBankTable *o = (CLifeSpooledSoundBankTable *)(__builtin_new(sizeof(CLifeSpooledSoundBankTable)));
  AP_F4(o->m_position.m_Vector)[1] = 0.0f;
  o->m_bank = -1;
  AP_F4(o->m_position.m_Vector)[0] = 0.0f;
  o->m_bRegistered = false;
  return o;
}

// 0x3a4c58 hamster::CHamsterObjectCreator<CStringCollection, CStringCollection>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CStringCollection__CStringCollection___Create() {
  // PS2: __builtin_new(8) = sizeof(CStringCollection); both words cleared
  CStringCollection *o = (CStringCollection *)(__builtin_new(sizeof(CStringCollection)));
  o->m_DataLength = 0;
  o->m_pData = nullptr;
  return o;
}

// 0x3a4c80 hamster::CHamsterObjectCreator<CWireCollectionManager, CWireCollectionManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CWireCollectionManager__CWireCollectionManager___Create() {
  // PS2: __builtin_new(0xc) = sizeof(CWireCollectionManager); words 0x0, 0x4 cleared
  CWireCollectionManager *o = (CWireCollectionManager *)(__builtin_new(sizeof(CWireCollectionManager)));
  o->m_DataLength = 0;
  o->m_pDataBlock = nullptr;
  return o;
}

// 0x3a4ca8 hamster::CHamsterObjectCreator<CActorSets, CActorSets>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CActorSets__CActorSets___Create() {
  CActorSets *pvVar1;
  
  pvVar1 = (CActorSets *)(__builtin_new(sizeof(CActorSets)));
  pvVar1->m_pDataBlock = 0;
  return pvVar1;
}

// 0x3a5c30 hamster::CHamsterObjectCreator<CLifeNode_VEditLaunch, ILifeNode>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CLifeNode_VEditLaunch__ILifeNode___Create() {
  // PS2: __builtin_new(0x30); BaseLifeNode ctor, the CLifeNode_VEditLaunch vtable, the WireCollection member ctor
  // (the implicit constructor; m_bEnabled is left uninitialised as on the PS2)
  CLifeNode_VEditLaunch *node = new (__builtin_new(sizeof(CLifeNode_VEditLaunch))) CLifeNode_VEditLaunch;
  return static_cast<ILifeNode *>(node);
}

// 0x3a8288 hamster::CHamsterObjectCreator<CLifeSceneData, CLifeSceneData>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CLifeSceneData__CLifeSceneData___Create() {
  CLifeSceneData *pvVar1;
  
  pvVar1 = (CLifeSceneData *)(__builtin_new(sizeof(CLifeSceneData)));
  pvVar1->m_vModules.m_size = 0;
  return pvVar1;
}

// 0x3a86e0 hamster::CHamsterObjectCreator<CPlayerDriverBehaviour, IPlayerDriverBehaviour>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CPlayerDriverBehaviour__IPlayerDriverBehaviour___Create() {
  CPlayerDriverBehaviour *pCVar1;
  
  pCVar1 = (CPlayerDriverBehaviour *)(__builtin_new(sizeof(CPlayerDriverBehaviour)));
  pCVar1 = new ((void *)(pCVar1)) CPlayerDriverBehaviour();
  return pCVar1;
}

// 0x3a8708 hamster::CHamsterObjectCreator<LifeAcquirableVehicleManagerClass, LifeAcquirableVehicleManagerClass>::Create
creator_function_return_type hamster__CHamsterObjectCreator_LifeAcquirableVehicleManagerClass__LifeAcquirableVehicleManagerClass___Create() {
	LifeAcquirableVehicleManagerClass *object = new (__builtin_new(sizeof(LifeAcquirableVehicleManagerClass))) LifeAcquirableVehicleManagerClass();
	object->m_lVehicles.m_allocator.m_next_free = (fixed_list_node_pointers *)&object->m_lVehicles;
	object->m_lVehicles.m_allocator.m_num_freed = 0;
	object->m_lVehicles.m_allocator.m_size = 0;
	object->m_lVehicles.m_end.prev = &object->m_lVehicles.m_end;
	object->m_lVehicles.m_end.next = &object->m_lVehicles.m_end;
	return object;
}

// 0x3a8dd8 hamster::CHamsterObjectCreator<CLifeSystem_AIChaseCoordinator, CLifeSystem_AIChaseCoordinator>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CLifeSystem_AIChaseCoordinator__CLifeSystem_AIChaseCoordinator___Create() {
  CLifeSystem_AIChaseCoordinator *pCVar1;
  
  pCVar1 = (CLifeSystem_AIChaseCoordinator *)(__builtin_new(sizeof(CLifeSystem_AIChaseCoordinator)));
  pCVar1 = new ((void *)(pCVar1)) CLifeSystem_AIChaseCoordinator();
  return pCVar1;
}

// 0x3a8fe0 hamster::CHamsterObjectCreator<CCollectableManager, CCollectableManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CCollectableManager__CCollectableManager___Create() {
	CCollectableManager *object = new (__builtin_new(sizeof(CCollectableManager))) CCollectableManager();
	object->m_collectableObjects.m_allocator.m_next_free = (fixed_list_node_pointers *)&object->m_collectableObjects;
	object->m_collectableObjects.m_allocator.m_num_freed = 0;
	object->m_collectableObjects.m_allocator.m_size = 0;
	object->m_collectableObjects.m_end.prev = &object->m_collectableObjects.m_end;
	object->m_collectableObjects.m_end.next = &object->m_collectableObjects.m_end;
	return object;
}

// 0x3a90c8 hamster::CHamsterObjectCreator<CLoadingScreen, CLoadingScreen>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CLoadingScreen__CLoadingScreen___Create() {
  CLoadingScreen *pCVar1;
  
  pCVar1 = (CLoadingScreen *)(__builtin_new(sizeof(CLoadingScreen)));
  pCVar1 = new ((void *)(pCVar1)) CLoadingScreen();
  return pCVar1;
}

// 0x3a9150 hamster::CHamsterObjectCreator<CControllerStateTree, IState>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CControllerStateTree__IState___Create() {
  CControllerStateTree *pCVar1;
  
  pCVar1 = (CControllerStateTree *)(__builtin_new(sizeof(CControllerStateTree)));
  pCVar1 = new ((void *)(pCVar1)) CControllerStateTree();
  return pCVar1;
}

// 0x3a91a8 hamster::CHamsterObjectCreator<CLoadState, IState>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CLoadState__IState___Create() {
	CLoadState *object = new (__builtin_new(sizeof(CLoadState))) CLoadState();
	return static_cast<IState *>(object);
}

// 0x3a9438 hamster::CHamsterObjectCreator<CState_ChooseCity, IState>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CState_ChooseCity__IState___Create() {
  CState_ChooseCity *pCVar1;
  
  pCVar1 = (CState_ChooseCity *)(__builtin_new(sizeof(CState_ChooseCity)));
  pCVar1 = new ((void *)(pCVar1)) CState_ChooseCity();
  return pCVar1;
}

// 0x3a9550 hamster::CHamsterObjectCreator<CState_Controller, IState>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CState_Controller__IState___Create() {
	CState_Controller *object = new (__builtin_new(sizeof(CState_Controller))) CState_Controller();
	return static_cast<IState *>(object);
}

// 0x3a96b8 hamster::CHamsterObjectCreator<CState_Frontend, IState>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CState_Frontend__IState___Create() {
  CState_Frontend *pCVar1;
  
  pCVar1 = (CState_Frontend *)(__builtin_new(sizeof(CState_Frontend)));
  pCVar1 = new ((void *)(pCVar1)) CState_Frontend();
  return pCVar1;
}

// 0x3a9710 hamster::CHamsterObjectCreator<CState_FrontendLoader, IState>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CState_FrontendLoader__IState___Create() {
	CState_FrontendLoader *object = new (__builtin_new(sizeof(CState_FrontendLoader))) CState_FrontendLoader();
	return static_cast<IState *>(object);
}

// 0x3a97a8 hamster::CHamsterObjectCreator<CState_GameAssets, IState>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CState_GameAssets__IState___Create() {
	CState_GameAssets *object = new (__builtin_new(sizeof(CState_GameAssets))) CState_GameAssets();
	return static_cast<IState *>(object);
}

// 0x3a9810 hamster::CHamsterObjectCreator<CState_Intro, IState>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CState_Intro__IState___Create() {
	CState_Intro *object = new (__builtin_new(sizeof(CState_Intro))) CState_Intro();
	return static_cast<IState *>(object);
}

// 0x3a9870 hamster::CHamsterObjectCreator<CState_LoadEssentials, IState>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CState_LoadEssentials__IState___Create() {
	CState_LoadEssentials *object = new (__builtin_new(sizeof(CState_LoadEssentials))) CState_LoadEssentials();
	return static_cast<IState *>(object);
}

// 0x3a98a0 hamster::CHamsterObjectCreator<CState_Main, IState>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CState_Main__IState___Create() {
	CState_Main *object = new (__builtin_new(sizeof(CState_Main))) CState_Main();
	object->m_impl.m_contStates.m_allocator.m_next_free = (fixed_list_node_pointers *)&object->m_impl.m_contStates;
	object->m_impl.m_contStates.m_allocator.m_num_freed = 0;
	object->m_impl.m_contStates.m_allocator.m_size = 0;
	object->m_impl.m_contStates.m_end.prev = &object->m_impl.m_contStates.m_end;
	object->m_impl.m_contStates.m_end.next = &object->m_impl.m_contStates.m_end;
	return static_cast<IState *>(object);
}

// 0x3aa960 hamster::CHamsterObjectCreator<CState_Movie, IState>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CState_Movie__IState___Create() {
	CState_Movie *object = new (__builtin_new(sizeof(CState_Movie))) CState_Movie();
	return static_cast<IState *>(object);
}

// 0x3aa9c0 hamster::CHamsterObjectCreator<CState_Reload, IState>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CState_Reload__IState___Create() {
	CState_Reload *object = new (__builtin_new(sizeof(CState_Reload))) CState_Reload();
	return static_cast<IState *>(object);
}

// 0x3aacf0 hamster::CHamsterObjectCreator<CState_MULoadSaveProfile, IState>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CState_MULoadSaveProfile__IState___Create() {
	CState_MULoadSaveProfile *object = new (__builtin_new(sizeof(CState_MULoadSaveProfile))) CState_MULoadSaveProfile();
	_7hamster_g_aSingletons[0xbc] = hamster__CreateObject(ESingletonType_MULoadSaveProfileFlow);
	object->m_piFlow.m_pPointer = (IMemoryUnitFlow *)_7hamster_g_aSingletons[0xbc];
	return static_cast<IState *>(object);
}

// 0x3aae00 hamster::CHamsterObjectCreator<CAutoSaveHandler, CAutoSaveHandler>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CAutoSaveHandler__CAutoSaveHandler___Create() {
  CAutoSaveHandler *pCVar1;
  
  pCVar1 = (CAutoSaveHandler *)(__builtin_new(sizeof(CAutoSaveHandler)));
  pCVar1 = new ((void *)(pCVar1)) CAutoSaveHandler();
  return pCVar1;
}

// 0x3aafa0 hamster::CHamsterObjectCreator<CMUAutoSave, IAutoSave>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CMUAutoSave__IAutoSave___Create() {
	CMUAutoSave *object = new (__builtin_new(sizeof(CMUAutoSave))) CMUAutoSave();
	object->SetAutoSaveFile();
	return static_cast<IAutoSave *>(object);
}

// 0x3ab008 hamster::CHamsterObjectCreator<CMemoryCardIconPS2, CMemoryCardIconPS2>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CMemoryCardIconPS2__CMemoryCardIconPS2___Create() {
  CMemoryCardIconPS2 *pvVar1;
  
  pvVar1 = (CMemoryCardIconPS2 *)(__builtin_new(sizeof(CMemoryCardIconPS2)));
  return pvVar1;
}

// 0x3ab028 hamster::CHamsterObjectCreator<CState_MUBootup, IState>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CState_MUBootup__IState___Create() {
  CState_MUBootup *pCVar1;
  
  pCVar1 = (CState_MUBootup *)(__builtin_new(sizeof(CState_MUBootup)));
  pCVar1 = new ((void *)(pCVar1)) CState_MUBootup();
  return pCVar1;
}

// 0x3ab080 hamster::CHamsterObjectCreator<CMUBootupFlow, IMemoryUnitFlow>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CMUBootupFlow__IMemoryUnitFlow___Create() {
	CMUBootupFlow *object = new (__builtin_new(sizeof(CMUBootupFlow))) CMUBootupFlow();
	_7hamster_g_aSingletons[0xbf] = hamster__CreateObject(ESingletonType_MemoryCardIconPS2);
	return static_cast<IMemoryUnitFlow *>(object);
}

// 0x3ab178 hamster::CHamsterObjectCreator<CMULoadSaveProfileFlow, IMemoryUnitFlow>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CMULoadSaveProfileFlow__IMemoryUnitFlow___Create() {
	CMULoadSaveProfileFlow *object = new (__builtin_new(sizeof(CMULoadSaveProfileFlow))) CMULoadSaveProfileFlow();
	return static_cast<IMemoryUnitFlow *>(object);
}

// 0x3ab210 hamster::CHamsterObjectCreator<CGameMenuLink, IGameMenuLink>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CGameMenuLink__IGameMenuLink___Create() {
	CGameMenuLink *object = new (__builtin_new(sizeof(CGameMenuLink))) CGameMenuLink();
	return static_cast<IGameMenuLink *>(object);
}

// 0x3abbe0 hamster::CHamsterObjectCreator<CMenuGui, IMenuGUI>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CMenuGui__IMenuGUI___Create() {
  CMenuGui *pCVar1;
  
  pCVar1 = (CMenuGui *)(__builtin_new(sizeof(CMenuGui)));
  pCVar1 = new ((void *)(pCVar1)) CMenuGui(1);
  return pCVar1;
}

// 0x3ac0f8 hamster::CHamsterObjectCreator<CMenuManager, IMenuManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CMenuManager__IMenuManager___Create() {
  CMenuManager *pCVar1;
  
  pCVar1 = (CMenuManager *)(__builtin_new(sizeof(CMenuManager)));
  pCVar1 = new ((void *)(pCVar1)) CMenuManager();
  return pCVar1;
}

// 0x3ac468 hamster::CHamsterObjectCreator<CMenuMovie, IMenuMovie>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CMenuMovie__IMenuMovie___Create() {
	CMenuMovie *object = new (__builtin_new(sizeof(CMenuMovie))) CMenuMovie();
	return static_cast<IMenuMovie *>(object);
}

// 0x3ac498 hamster::CHamsterObjectCreator<CMenuMovieReleaser, ITask>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CMenuMovieReleaser__ITask___Create() {
	CMenuMovieReleaser *object = new (__builtin_new(sizeof(CMenuMovieReleaser))) CMenuMovieReleaser();
	return static_cast<ITask *>(object);
}

// 0x3ac6c8 hamster::CHamsterObjectCreator<CMenuSound, IMenuSound>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CMenuSound__IMenuSound___Create() {
  CMenuSound *pCVar1;
  
  pCVar1 = (CMenuSound *)(__builtin_new(sizeof(CMenuSound)));
  pCVar1 = new ((void *)(pCVar1)) CMenuSound();
  return pCVar1;
}

// 0x3ac7c0 hamster::CHamsterObjectCreator<CMenuViewer, IMenuViewer>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CMenuViewer__IMenuViewer___Create() {
  CMenuViewer *pCVar1;
  
  pCVar1 = (CMenuViewer *)(__builtin_new(sizeof(CMenuViewer)));
  pCVar1 = new ((void *)(pCVar1)) CMenuViewer();
  return pCVar1;
}

// 0x3aca08 hamster::CHamsterObjectCreator<CMenuScreenLoader, IMenuScreenLoader>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CMenuScreenLoader__IMenuScreenLoader___Create() {
  CMenuScreenLoader *pCVar1;
  
  pCVar1 = (CMenuScreenLoader *)(__builtin_new(sizeof(CMenuScreenLoader)));
  pCVar1 = new ((void *)(pCVar1)) CMenuScreenLoader();
  return pCVar1;
}

// 0x3aca30 hamster::CHamsterObjectCreator<CGameOverlay, CGameOverlay>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CGameOverlay__CGameOverlay___Create() {
  CGameOverlay *pvVar1;
  CBarFiller *this_;
  int iVar2;
  
  iVar2 = 2;
  pvVar1 = (CGameOverlay *)(__builtin_new(sizeof(CGameOverlay)));
  this_ = ((CBarFiller *)&pvVar1->m_cMissionBars[0]);
  do {
    iVar2 = iVar2 + -1;
    new ((void *)(this_)) CBarFiller();
    this_ = this_ + 1;
  } while (iVar2 != -1);
  new ((void *)(((CDistanceOverlay *)&pvVar1->m_cDistance))) CDistanceOverlay();
  (*(uint32_t *)&pvVar1->m_fMapZoom.target) = 0;
  (*(uint32_t *)&pvVar1->m_fMapZoom.value) = 0;
  (*(uint32_t *)&pvVar1->m_fMapZoom.incStep) = 0;
  (*(uint32_t *)&pvVar1->m_fMapZoom.decStep) = 0;
  (*(uint32_t *)&pvVar1->m_fMapZoom.maxVal) = 0;
  (*(uint32_t *)&pvVar1->m_fMapZoom.minVal) = 0;
  new ((void *)(((COneTimeSound *)&pvVar1->m_cPagerIcon))) COneTimeSound();
  (*(uint8_t *)&pvVar1->m_bInitialised) = 0;
  return pvVar1;
}

// 0x3acb38 hamster::CHamsterObjectCreator<CGameOverlayManager, CGameOverlayManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CGameOverlayManager__CGameOverlayManager___Create() {
	CGameOverlayManager *object = new (__builtin_new(sizeof(CGameOverlayManager))) CGameOverlayManager();
	return object;
}

// 0x3acc68 hamster::CHamsterObjectCreator<COverheadMap, COverheadMap>::Create
creator_function_return_type hamster__CHamsterObjectCreator_COverheadMap__COverheadMap___Create() {
  COverheadMap *pCVar1;
  
  pCVar1 = (COverheadMap *)(__builtin_new(sizeof(COverheadMap)));
  pCVar1 = new ((void *)(pCVar1)) COverheadMap();
  return pCVar1;
}

// 0x3acd28 hamster::CHamsterObjectCreator<CInGameSubtitles, CInGameSubtitles>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CInGameSubtitles__CInGameSubtitles___Create() {
  CInGameSubtitles *pCVar1;
  
  pCVar1 = (CInGameSubtitles *)(__builtin_new(sizeof(CInGameSubtitles)));
  pCVar1 = new ((void *)(pCVar1)) CInGameSubtitles();
  return pCVar1;
}

// 0x3acf60 hamster::CHamsterObjectCreator<CProfileSettings, CProfileSettings>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CProfileSettings__CProfileSettings___Create() {
  CProfileSettings *pCVar1;
  
  pCVar1 = (CProfileSettings *)(__builtin_new(sizeof(CProfileSettings)));
  pCVar1 = new ((void *)(pCVar1)) CProfileSettings();
  return pCVar1;
}

// 0x3ad060 hamster::CHamsterObjectCreator<CFlareManager, IFlareManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CFlareManager__IFlareManager___Create() {
	CFlareManager *object = new (__builtin_new(sizeof(CFlareManager))) CFlareManager();
	object->m_pI = object;
	return static_cast<IFlareManager *>(object);
}

// 0x3afe60 hamster::CHamsterObjectCreator<CSFXServer, ISFXServer>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CSFXServer__ISFXServer___Create() {
  CSFXServer *pCVar1;
  
  pCVar1 = (CSFXServer *)(__builtin_new(sizeof(CSFXServer)));
  pCVar1 = new ((void *)(pCVar1)) CSFXServer();
  return pCVar1;
}

// 0x3afe88 hamster::CHamsterObjectCreator<CProjectedMeshManager, CProjectedMeshManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CProjectedMeshManager__CProjectedMeshManager___Create() {
	CProjectedMeshManager *object = new (__builtin_new(sizeof(CProjectedMeshManager))) CProjectedMeshManager();
	object->m_fTreeShadowOpacity = 1.0f;
	object->m_fStreetLampOpacity = 1.0f;
	object->m_fStreetLampSizeXModifier = 1.0f;
	object->m_fStreetLampSizeYModifier = 1.0f;
	return object;
}

// 0x3b02d8 hamster::CHamsterObjectCreator<CTrafficLightManager, CTrafficLightManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CTrafficLightManager__CTrafficLightManager___Create() {
  CTrafficLightManager *pCVar1;
  
  pCVar1 = (CTrafficLightManager *)(__builtin_new(sizeof(CTrafficLightManager)));
  pCVar1 = new ((void *)(pCVar1)) CTrafficLightManager();
  return pCVar1;
}

// 0x3b03c0 hamster::CHamsterObjectCreator<CParticleEffectGFXMemoryManager, CParticleEffectGFXMemoryManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CParticleEffectGFXMemoryManager__CParticleEffectGFXMemoryManager___Create() {
  CParticleEffectGFXMemoryManager *pCVar1;
  
  pCVar1 = (CParticleEffectGFXMemoryManager *)(__builtin_new(sizeof(CParticleEffectGFXMemoryManager)));
  pCVar1 = new ((void *)(pCVar1)) CParticleEffectGFXMemoryManager();
  return pCVar1;
}

// 0x3b1380 hamster::CHamsterObjectCreator<CParticleEffectSearchManager, CParticleEffectSearchManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CParticleEffectSearchManager__CParticleEffectSearchManager___Create() {
  CParticleEffectSearchManager *pCVar1;
  
  pCVar1 = (CParticleEffectSearchManager *)(__builtin_new(sizeof(CParticleEffectSearchManager)));
  pCVar1 = new ((void *)(pCVar1)) CParticleEffectSearchManager();
  return pCVar1;
}

// 0x3b13a8 hamster::CHamsterObjectCreator<CParticleEffectManager, CParticleEffectManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CParticleEffectManager__CParticleEffectManager___Create() {
	CParticleEffectManager *object = new (__builtin_new(sizeof(CParticleEffectManager))) CParticleEffectManager();
	object->_vb17649 = static_cast<CChunkDataReceiver *>(object);
	object->m_nChunkID = 0x54445450;
	object->m_EffectsDrawChain.m_next = &object->m_EffectsDrawChain;
	object->m_EffectsDrawChain.m_prev = &object->m_EffectsDrawChain;
	return object;
}

// 0x3b1570 hamster::CHamsterObjectCreator<CParticleEffectTest, CParticleEffectTest>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CParticleEffectTest__CParticleEffectTest___Create() {
	// PS2: raw 0x18-byte block (no ctor): flags, counter and both effect handles zeroed
	CParticleEffectTest *pObj = (CParticleEffectTest *)__builtin_new(sizeof(CParticleEffectTest));
	pObj->m_bStepCalled = false;
	pObj->m_bEffectsActive = false;
	pObj->m_uiCounter = 0;
	memset(&pObj->m_hParticleEffect1, 0, sizeof(pObj->m_hParticleEffect1));
	memset(&pObj->m_hParticleEffect2, 0, sizeof(pObj->m_hParticleEffect2));
	return pObj;
}

// 0x3b2408 hamster::CHamsterObjectCreator<CSimulation, ISimulation>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CSimulation__ISimulation___Create() {
	CSimulation *object = new (__builtin_new(sizeof(CSimulation))) CSimulation();
	object->m_constructionTime.time_ = (int32)AP_COP0_COUNT();   // mfc0 $2, $9 (COP0 Count), not the host TSC
	return static_cast<ISimulation *>(object);
}

// 0x3b2aa0 hamster::CHamsterObjectCreator<CAmbientSoundManager, CAmbientSoundManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CAmbientSoundManager__CAmbientSoundManager___Create() {
  CAmbientSoundManager *pCVar1;
  
  pCVar1 = (CAmbientSoundManager *)(__builtin_new(sizeof(CAmbientSoundManager)));
  pCVar1 = new ((void *)(pCVar1)) CAmbientSoundManager();
  return pCVar1;
}

// 0x3b2ae8 hamster::CHamsterObjectCreator<CCharacterSoundManager, CCharacterSoundManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CCharacterSoundManager__CCharacterSoundManager___Create() {
	CCharacterSoundManager *object = new (__builtin_new(sizeof(CCharacterSoundManager))) CCharacterSoundManager();
	object->m_bInitialised = false;
	object->m_cLoader.Initialise((char *)"AUDIO:SOUNDS\\CHRSOUND.DAT");
	for (int i = 0; i < 4; i++) {
		object->m_pcCharacterSoundModules[i] = new (operator_new(sizeof(CharacterSoundModule), (char *)"z:/Projects/Driver4/Simulation/Audio/CharacterSoundManager.cpp", 0x28)) CharacterSoundModule(&object->m_cLoader, 0x15c + i);
	}
	return object;
}

// 0x3b2c00 hamster::CHamsterObjectCreator<CCollisionSoundManager, CCollisionSoundManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CCollisionSoundManager__CCollisionSoundManager___Create() {
  // PS2: __builtin_new(0x270) = sizeof(CCollisionSoundManager); the 6 channels, then the 3 scrapes (CScrapeSound ctor inlined)
  CCollisionSoundManager *manager = (CCollisionSoundManager *)(__builtin_new(sizeof(CCollisionSoundManager)));
  for (int i = 0; i < 6; i++) new ((void *)(&manager->m_channels[i])) COneTimeSound();
  for (int i = 0; i < 3; i++) {
    CScrapeSound &scrape = manager->m_cScrapes[i];
    new ((void *)(&scrape.m_channel)) COneTimeSound();
    scrape.m_pScrape = nullptr;
    scrape.m_alive = 0;
    scrape.m_volume.value = 0.0f;
    scrape.m_volume.incStep = 0.01f;   // 0x3c23d70a
    scrape.m_volume.decStep = 0.01f;
    scrape.m_volume.target = 0.0f;
  }
  manager->m_bInitialised = false;
  return manager;
}

// 0x3b2dd0 hamster::CHamsterObjectCreator<CCopSoundManager, CCopSoundManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CCopSoundManager__CCopSoundManager___Create() {
  // PS2: __builtin_new(0x70) = sizeof(CCopSoundManager)
  CCopSoundManager *manager = (CCopSoundManager *)(__builtin_new(sizeof(CCopSoundManager)));
  new ((void *)(&manager->m_cChannel)) COneTimeSound();
  manager->m_bInitialised = false;
  return manager;
}

// 0x3b2e08 hamster::CHamsterObjectCreator<CGameMusicManager, CGameMusicManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CGameMusicManager__CGameMusicManager___Create() {
  CGameMusicManager *pCVar1;
  
  pCVar1 = (CGameMusicManager *)(__builtin_new(sizeof(CGameMusicManager)));
  pCVar1 = new ((void *)(pCVar1)) CGameMusicManager();
  return pCVar1;
}

// 0x3b35e8 hamster::CHamsterObjectCreator<CGameSoundManager, CGameSoundManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CGameSoundManager__CGameSoundManager___Create() {
  CGameSoundManager *pCVar1;
  
  pCVar1 = (CGameSoundManager *)(__builtin_new(sizeof(CGameSoundManager)));
  pCVar1 = new ((void *)(pCVar1)) CGameSoundManager();
  return pCVar1;
}

// 0x3b3610 hamster::CHamsterObjectCreator<CGunSoundManager, CGunSoundManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CGunSoundManager__CGunSoundManager___Create() {
  CGunSoundManager *pCVar1;
  
  pCVar1 = (CGunSoundManager *)(__builtin_new(sizeof(CGunSoundManager)));
  pCVar1 = new ((void *)(pCVar1)) CGunSoundManager();
  return pCVar1;
}

// 0x3b3638 hamster::CHamsterObjectCreator<CObjectSoundManager, CObjectSoundManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CObjectSoundManager__CObjectSoundManager___Create() {
  // PS2: __builtin_new(0x240) = sizeof(CObjectSoundManager); the 16 channels, then the chopper sound
  CObjectSoundManager *manager = (CObjectSoundManager *)(__builtin_new(sizeof(CObjectSoundManager)));
  for (int i = 0; i < 16; i++) new ((void *)(&manager->m_channels[i])) CObjectSound();
  new ((void *)(&manager->m_chopper)) COneTimeSound();
  return manager;
}

// 0x3b36a8 hamster::CHamsterObjectCreator<CReverbSoundManager, CReverbSoundManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CReverbSoundManager__CReverbSoundManager___Create() {
  CReverbSoundManager *pvVar1;
  
  pvVar1 = (CReverbSoundManager *)(__builtin_new(sizeof(CReverbSoundManager)));
  (*(uint32_t *)&pvVar1->m_currentDepth.target) = 0;
  (*(uint32_t *)&pvVar1->m_currentDepth.value) = 0;
  (*(uint32_t *)&pvVar1->m_currentDepth.incStep) = 0;
  (*(uint32_t *)&pvVar1->m_currentDepth.decStep) = 0;
  (*(uint32_t *)&pvVar1->m_currentDepth.maxVal) = 0;
  (*(uint32_t *)&pvVar1->m_currentDepth.minVal) = 0;
  return pvVar1;
}

// 0x3b3820 hamster::CHamsterObjectCreator<CVehicleSoundManager, CVehicleSoundManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CVehicleSoundManager__CVehicleSoundManager___Create() {
  CVehicleSoundManager *pCVar1;
  
  pCVar1 = (CVehicleSoundManager *)(__builtin_new(sizeof(CVehicleSoundManager)));
  pCVar1 = new ((void *)(pCVar1)) CVehicleSoundManager();
  return pCVar1;
}

// 0x3b3920 hamster::CHamsterObjectCreator<CVehicleSoundSpecManager, IVehicleSoundSpecManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CVehicleSoundSpecManager__IVehicleSoundSpecManager___Create() {
	CVehicleSoundSpecManager *object = new (__builtin_new(sizeof(CVehicleSoundSpecManager))) CVehicleSoundSpecManager();
	return static_cast<IVehicleSoundSpecManager *>(object);
}

// 0x3b3968 hamster::CHamsterObjectCreator<CWheelSoundManager, CWheelSoundManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CWheelSoundManager__CWheelSoundManager___Create() {
  // PS2: __builtin_new(0x14) = sizeof(CWheelSoundManager)
  CWheelSoundManager *manager = (CWheelSoundManager *)(__builtin_new(sizeof(CWheelSoundManager)));
  manager->m_bInitialised = false;
  return manager;
}

// 0x3b43e8 hamster::CHamsterObjectCreator<CCharacter, ICharacter>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CCharacter__ICharacter___Create() {
  CCharacter *pCVar1;
  
  pCVar1 = (CCharacter *)(__builtin_new(sizeof(CCharacter)));
  pCVar1 = new ((void *)(pCVar1)) CCharacter();
  return pCVar1;
}

// 0x3b4558 hamster::CHamsterObjectCreator<CCharacterCategoryManager, CCharacterCategoryManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CCharacterCategoryManager__CCharacterCategoryManager___Create() {
  CCharacterCategoryManager *pCVar1;
  
  pCVar1 = (CCharacterCategoryManager *)(__builtin_new(sizeof(CCharacterCategoryManager)));
  pCVar1 = new ((void *)(pCVar1)) CCharacterCategoryManager();
  return pCVar1;
}

// 0x3b4f78 hamster::CHamsterObjectCreator<CCharacterManager, CCharacterManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CCharacterManager__CCharacterManager___Create() {
	return hamster__SHamsterNew_CCharacterManager___New();
}

// 0x3b5188 hamster::CHamsterObjectCreator<CCharacterTargetManager, CCharacterTargetManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CCharacterTargetManager__CCharacterTargetManager___Create() {
  // PS2: __builtin_new(0x810) = sizeof(CCharacterTargetManager); the 32 CTargets of m_a_targetArray (+0x10,
  // stride 0x40) constructed in order, then the head / counts cleared around the cage registration
  CCharacterTargetManager *mgr = (CCharacterTargetManager *)(__builtin_new(sizeof(CCharacterTargetManager)));
  for (int i = 0; i < 32; i++)
    new ((void *)&mgr->m_a_targetArray[i]) CTarget();
  mgr->m_p_targetHead.m_pPointer = nullptr;
  hamster__CreateCageObject(ECageType_CharacterTarget,0x82);
  mgr->m_uiNumTargets = 0;
  mgr->m_uiTargetArrayCount = 0;
  return mgr;
}

// 0x3b57c0 hamster::CHamsterObjectCreator<CWeaponsStore, IWeaponsStore>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CWeaponsStore__IWeaponsStore___Create() {
  CWeaponsStore *pCVar1;
  
  pCVar1 = (CWeaponsStore *)(__builtin_new(sizeof(CWeaponsStore)));
  pCVar1 = new ((void *)(pCVar1)) CWeaponsStore();
  return pCVar1;
}

// 0x3b58a8 hamster::CHamsterObjectCreator<FrontendInputManager, IInputManager_detail>::Create
creator_function_return_type hamster__CHamsterObjectCreator_FrontendInputManager__IInputManager_detail___Create() {
	FrontendInputManager *object = new (__builtin_new(sizeof(FrontendInputManager))) FrontendInputManager();
	return static_cast<IInputManager_detail *>(object);
}

// 0x3b5990 hamster::CHamsterObjectCreator<SimulationInputManager, IInputManager_detail>::Create
creator_function_return_type hamster__CHamsterObjectCreator_SimulationInputManager__IInputManager_detail___Create() {
	SimulationInputManager *object = new (__builtin_new(sizeof(SimulationInputManager))) SimulationInputManager();
	return static_cast<IInputManager_detail *>(object);
}

// 0x3b5a18 hamster::CHamsterObjectCreator<VisualsInputManager, IInputManager_detail>::Create
creator_function_return_type hamster__CHamsterObjectCreator_VisualsInputManager__IInputManager_detail___Create() {
	VisualsInputManager *object = new (__builtin_new(sizeof(VisualsInputManager))) VisualsInputManager();
	return static_cast<IInputManager_detail *>(object);
}

// 0x3b5bb8 hamster::CHamsterObjectCreator<ResidentAreaClass, ResidentAreaClass>::Create
creator_function_return_type hamster__CHamsterObjectCreator_ResidentAreaClass__ResidentAreaClass___Create() {
  ResidentAreaClass *pRVar1;
  
  pRVar1 = (ResidentAreaClass *)(__builtin_new(sizeof(ResidentAreaClass)));
  pRVar1 = new ((void *)(pRVar1)) ResidentAreaClass();
  return pRVar1;
}

// 0x3b63a0 hamster::CHamsterObjectCreator<StaticInstanceManager, StaticInstanceManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_StaticInstanceManager__StaticInstanceManager___Create() {
	StaticInstanceManager *object = new (__builtin_new(sizeof(StaticInstanceManager))) StaticInstanceManager();
	object->m_region.m_allocator.m_next_free = (fixed_list_node_pointers *)&object->m_region;
	object->m_region.m_allocator.m_num_freed = 0;
	object->m_region.m_allocator.m_size = 0;
	object->m_region.m_end.prev = &object->m_region.m_end;
	object->m_region.m_end.next = &object->m_region.m_end;
	object->m_spooling_config.Clear();
	return object;
}

// 0x3b64d0 hamster::CHamsterObjectCreator<CTerrainSearch, CTerrainSearch>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CTerrainSearch__CTerrainSearch___Create() {
  CTerrainSearch *pvVar1;
  
  pvVar1 = (CTerrainSearch *)(__builtin_new(sizeof(CTerrainSearch)));
  return pvVar1;
}

// 0x3b67f8 hamster::CHamsterObjectCreator<CVehicleSoundSpec, IVehicleSoundSpecification>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CVehicleSoundSpec__IVehicleSoundSpecification___Create() {
	CVehicleSoundSpec *object = new (__builtin_new(sizeof(CVehicleSoundSpec))) CVehicleSoundSpec();
	return static_cast<IVehicleSoundSpecification *>(object);
}

// 0x3b6d60 hamster::CHamsterObjectCreator<Ckillkillkill, Ikillkillkill>::Create
creator_function_return_type hamster__CHamsterObjectCreator_Ckillkillkill__Ikillkillkill___Create() {
	Ckillkillkill *object = new (__builtin_new(sizeof(Ckillkillkill))) Ckillkillkill();
	object->m_piRandomNumberGenerator.seed(0x1e22b);
	return static_cast<Ikillkillkill *>(object);
}

// 0x3b6e70 hamster::CHamsterObjectCreator<VehicleAcquisitionClass, VehicleAcquisitionClass>::Create
creator_function_return_type hamster__CHamsterObjectCreator_VehicleAcquisitionClass__VehicleAcquisitionClass___Create() {
	VehicleAcquisitionClass *object = new (__builtin_new(sizeof(VehicleAcquisitionClass))) VehicleAcquisitionClass();
	return object;
}

// 0x3b7658 hamster::CHamsterObjectCreator<MovingObjectManagerClass, MovingObjectManagerClass>::Create
creator_function_return_type hamster__CHamsterObjectCreator_MovingObjectManagerClass__MovingObjectManagerClass___Create() {
	MovingObjectManagerClass *object = new (__builtin_new(sizeof(MovingObjectManagerClass))) MovingObjectManagerClass();
	object->m_elementList.m_allocator.m_next_free = (fixed_list_node_pointers *)&object->m_elementList;
	object->m_elementList.m_allocator.m_num_freed = 0;
	object->m_elementList.m_allocator.m_size = 0;
	object->m_elementList.m_end.prev = &object->m_elementList.m_end;
	object->m_elementList.m_end.next = &object->m_elementList.m_end;
	return object;
}

// 0x3b7720 hamster::CHamsterObjectCreator<CRumble, CRumble>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CRumble__CRumble___Create() {
  CRumble *pvVar1;
  
  pvVar1 = (CRumble *)(__builtin_new(sizeof(CRumble)));
  return pvVar1;
}

// 0x3b7ba0 hamster::CHamsterObjectCreator<PropManager, PropManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_PropManager__PropManager___Create() {
  PropManager *pPVar1;
  
  pPVar1 = (PropManager *)(__builtin_new(sizeof(PropManager)));
  pPVar1 = new ((void *)(pPVar1)) PropManager();
  return pPVar1;
}

// 0x3b9710 hamster::CHamsterObjectCreator<FragmentManager, FragmentManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_FragmentManager__FragmentManager___Create() {
	void_FragmentManager *object = new (__builtin_new(sizeof(void_FragmentManager))) void_FragmentManager();
	return object;
}

// 0x3b9900 hamster::CHamsterObjectCreator<CSkyManager, CSkyManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CSkyManager__CSkyManager___Create() {
  CSkyManager *pCVar1;
  
  pCVar1 = (CSkyManager *)(__builtin_new(sizeof(CSkyManager)));
  pCVar1 = new ((void *)(pCVar1)) CSkyManager(1);
  return pCVar1;
}

// 0x3b9980 hamster::CHamsterObjectCreator<AnimatedObjectManager, AnimatedObjectManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_AnimatedObjectManager__AnimatedObjectManager___Create() {
	AnimatedObjectManager *object = new (__builtin_new(sizeof(AnimatedObjectManager))) AnimatedObjectManager();
	object->m_free_anim_objects.m_next = &object->m_free_anim_objects;
	object->m_free_anim_objects.m_prev = &object->m_free_anim_objects;
	object->m_used_anim_objects.m_next = &object->m_used_anim_objects;
	object->m_used_anim_objects.m_prev = &object->m_used_anim_objects;
	for (int i = 0; i < 30; i++) {
		void_ri__chain__insert_anim_obj__AnimProp__ri__chain__impl__DefaultGroupId_(object->m_free_anim_objects, object->m_anim_object[i]);
	}
	return object;
}

// 0x3bb690 hamster::CHamsterObjectCreator<LightingEnvironment, LightingEnvironment>::Create
creator_function_return_type hamster__CHamsterObjectCreator_LightingEnvironment__LightingEnvironment___Create() {
  LightingEnvironment *pLVar1;
  
  pLVar1 = (LightingEnvironment *)(__builtin_new(sizeof(LightingEnvironment)));
  pLVar1 = new ((void *)(pLVar1)) LightingEnvironment();
  return pLVar1;
}

// 0x3bd4a0 hamster::CHamsterObjectCreator<LitterManager, LitterManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_LitterManager__LitterManager___Create() {
  LitterManager *pLVar1;
  
  pLVar1 = (LitterManager *)(__builtin_new(sizeof(LitterManager)));
  pLVar1 = new ((void *)(pLVar1)) LitterManager(1);
  return pLVar1;
}

// 0x3bdad0 hamster::CHamsterObjectCreator<CDriver4, IGame>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CDriver4__IGame___Create() {
	CDriver4 *object = new (__builtin_new(sizeof(CDriver4))) CDriver4();
	link_ITimeFrame_ri__chain__impl__DefaultGroupId_ *timeFrameLink = object;
	timeFrameLink->m_next = timeFrameLink;
	timeFrameLink->m_prev = timeFrameLink;
	return static_cast<IGame *>(object);
}

// 0x3be720 hamster::CHamsterObjectCreator<CGameRepository, IGameRepository>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CGameRepository__IGameRepository___Create() {
	CGameRepository *object = new (__builtin_new(sizeof(CGameRepository))) CGameRepository();
	return static_cast<IGameRepository *>(object);
}

// 0x3becb8 hamster::CHamsterObjectCreator<CitySpoolLoader, CitySpoolLoader>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CitySpoolLoader__CitySpoolLoader___Create() {
  CitySpoolLoader *pCVar1;
  
  pCVar1 = (CitySpoolLoader *)(__builtin_new(sizeof(CitySpoolLoader)));
  pCVar1 = new ((void *)(pCVar1)) CitySpoolLoader();
  return pCVar1;
}

// 0x3bf9f8 hamster::CHamsterObjectCreator<SpoolableResourceManager, SpoolableResourceManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_SpoolableResourceManager__SpoolableResourceManager___Create() {
  SpoolableResourceManager *pSVar1;
  
  pSVar1 = (SpoolableResourceManager *)(__builtin_new(sizeof(SpoolableResourceManager)));
  pSVar1 = new ((void *)(pSVar1)) SpoolableResourceManager(1);
  return pSVar1;
}

// 0x3bfa28 hamster::CHamsterObjectCreator<SpoolCentre, SpoolCentre>::Create
creator_function_return_type hamster__CHamsterObjectCreator_SpoolCentre__SpoolCentre___Create() {
  SpoolCentre *pvVar1;
  
  pvVar1 = (SpoolCentre *)(__builtin_new(sizeof(SpoolCentre)));
  (*(uint32_t *)&pvVar1->m_centre.m_Vector.v[1]) = 0;
  (*(uint32_t *)&pvVar1->m_centre.m_Vector.v[0]) = 0;
  (*(uint32_t *)&pvVar1->m_requestedCentre.m_Vector.v[1]) = 0;
  (*(uint32_t *)&pvVar1->m_requestedCentre.m_Vector.v[0]) = 0;
  (*(uint8_t *)&pvVar1->m_bAttached) = 0;
  return pvVar1;
}

// 0x3c0d30 hamster::CHamsterObjectCreator<SpoolDataFactory, SpoolDataFactory>::Create
creator_function_return_type hamster__CHamsterObjectCreator_SpoolDataFactory__SpoolDataFactory___Create() {
  SpoolDataFactory *pSVar1;
  
  pSVar1 = (SpoolDataFactory *)(__builtin_new(sizeof(SpoolDataFactory)));
  pSVar1 = new ((void *)(pSVar1)) SpoolDataFactory();
  return pSVar1;
}

// 0x3c2518 hamster::CHamsterObjectCreator<SpoolManager, SpoolManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_SpoolManager__SpoolManager___Create() {
  SpoolManager *pSVar1;
  
  pSVar1 = (SpoolManager *)(__builtin_new(sizeof(SpoolManager)));
  pSVar1 = new ((void *)(pSVar1)) SpoolManager();
  return pSVar1;
}

// 0x3c2868 hamster::CHamsterObjectCreator<CGenericViewport, IGenericViewport>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CGenericViewport__IGenericViewport___Create() {
  CGenericViewport *pCVar1;
  
  pCVar1 = (CGenericViewport *)(__builtin_new(sizeof(CGenericViewport)));
  pCVar1 = new ((void *)(pCVar1)) CGenericViewport();
  return pCVar1;
}

// 0x3c3248 hamster::CHamsterObjectCreator<CFPSCamera, IFPSCamera>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CFPSCamera__IFPSCamera___Create() {
	CFPSCamera *object = new (__builtin_new(sizeof(CFPSCamera))) CFPSCamera();
	return static_cast<IFPSCamera *>(object);
}

// 0x3c5008 hamster::CHamsterObjectCreator<CWipeManager, CWipeManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CWipeManager__CWipeManager___Create() {
  CWipeManager *pCVar1;
  
  pCVar1 = (CWipeManager *)(__builtin_new(sizeof(CWipeManager)));
  pCVar1 = new ((void *)(pCVar1)) CWipeManager();
  return pCVar1;
}

// 0x3c65c0 hamster::CHamsterObjectCreator<CBinaryKeyFrameAnimationLoader, CBinaryKeyFrameAnimationLoader>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CBinaryKeyFrameAnimationLoader__CBinaryKeyFrameAnimationLoader___Create() {
  // PS2: __builtin_new(0x1c) = sizeof(CBinaryKeyFrameAnimationLoader): no file (-1), no buffer, no clips
  CBinaryKeyFrameAnimationLoader *o = (CBinaryKeyFrameAnimationLoader *)(__builtin_new(sizeof(CBinaryKeyFrameAnimationLoader)));
  o->m_animation_data_buffer = nullptr;
  o->m_fp = (RI_HFILE)-1;
  o->m_pClipMem = nullptr;
  o->m_nClipsToLoad = 0;
  o->m_iNextClip = 0;
  return o;
}

// 0x3c6600 hamster::CHamsterObjectCreator<CAnimClipsManager, CAnimClipsManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CAnimClipsManager__CAnimClipsManager___Create() {
  CAnimClipsManager *pCVar1;
  
  pCVar1 = (CAnimClipsManager *)(__builtin_new(sizeof(CAnimClipsManager)));
  pCVar1 = new ((void *)(pCVar1)) CAnimClipsManager();
  return pCVar1;
}

// 0x3c6628 hamster::CHamsterObjectCreator<CAnimClipsModule, CAnimClipsModule>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CAnimClipsModule__CAnimClipsModule___Create() {
	CAnimClipsModule *object = new (__builtin_new(sizeof(CAnimClipsModule))) CAnimClipsModule();
	object->m_uiEntryID = 0xffff;
	object->m_bDataRegistered = false;
	return object;
}

// 0x3c6668 hamster::CHamsterObjectCreator<CAnimIndexManager, CAnimIndexManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CAnimIndexManager__CAnimIndexManager___Create() {
	CAnimIndexManager *object = new (__builtin_new(sizeof(CAnimIndexManager))) CAnimIndexManager();
	return object;
}

// 0x3c66b0 hamster::CHamsterObjectCreator<CSkeleton, CSkeleton>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CSkeleton__CSkeleton___Create() {
	CSkeleton *object = new (__builtin_new(sizeof(CSkeleton))) CSkeleton();
	return object;
}

// 0x3c66e0 hamster::CHamsterObjectCreator<CPropLocator, CPropLocator>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CPropLocator__CPropLocator___Create() {
  CPropLocator *pvVar1;
  
  pvVar1 = (CPropLocator *)(__builtin_new(sizeof(CPropLocator)));
  return pvVar1;
}

// 0x3c6700 hamster::CHamsterObjectCreator<CPropLocatorManager, CPropLocatorManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CPropLocatorManager__CPropLocatorManager___Create() {
	CPropLocatorManager *object = new (__builtin_new(sizeof(CPropLocatorManager))) CPropLocatorManager();
	return object;
}

// 0x3c6730 hamster::CHamsterObjectCreator<CSkeletonManager, CSkeletonManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CSkeletonManager__CSkeletonManager___Create() {
	CSkeletonManager *object = new (__builtin_new(sizeof(CSkeletonManager))) CSkeletonManager();
	object->_vb9811 = static_cast<CChunkDataReceiver *>(object);
	object->m_nChunkID = 0x42435055;
	return object;
}

// 0x3c6bf8 hamster::CHamsterObjectCreator<CMusicSystem, CMusicSystem>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CMusicSystem__CMusicSystem___Create() {
  CMusicSystem *pCVar1;
  
  pCVar1 = (CMusicSystem *)(__builtin_new(sizeof(CMusicSystem)));
  pCVar1 = new ((void *)(pCVar1)) CMusicSystem();
  return pCVar1;
}

// 0x3c6c20 hamster::CHamsterObjectCreator<CSoundSystem, CSoundSystem>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CSoundSystem__CSoundSystem___Create() {
  CSoundSystem *pCVar1;
  
  pCVar1 = (CSoundSystem *)(__builtin_new(sizeof(CSoundSystem)));
  pCVar1 = new ((void *)(pCVar1)) CSoundSystem();
  return pCVar1;
}

// 0x3c6c70 hamster::CHamsterObjectCreator<CCDPlayer, CCDPlayer>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CCDPlayer__CCDPlayer___Create() {
  CCDPlayer *pvVar1;
  
  pvVar1 = (CCDPlayer *)(__builtin_new(sizeof(CCDPlayer)));
  return pvVar1;
}

// 0x3c6c90 hamster::CHamsterObjectCreator<CMusic, CMusic>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CMusic__CMusic___Create() {
  CMusic *pCVar1;
  
  pCVar1 = (CMusic *)(__builtin_new(sizeof(CMusic)));
  pCVar1 = new ((void *)(pCVar1)) CMusic();
  return pCVar1;
}

// 0x3c6cb8 hamster::CHamsterObjectCreator<CSound, CSound>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CSound__CSound___Create() {
  CSound *pCVar1;
  
  pCVar1 = (CSound *)(__builtin_new(sizeof(CSound)));
  pCVar1 = new ((void *)(pCVar1)) CSound();
  return pCVar1;
}

// 0x3c7038 hamster::CHamsterObjectCreator<CGamepad, CGamepad>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CGamepad__CGamepad___Create() {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
  CGamepad *pvVar1;
  uint32_t *puVar2;
  int i;
  
  pvVar1 = (CGamepad *)(__builtin_new(sizeof(CGamepad)));
  (*(uint8_t *)&pvVar1->bInitialised) = 0;
  i = 1;
  puVar2 = ((uint32_t *)&pvVar1->pPads[1]);
  do {
    *puVar2 = 0;
    i = i + -1;
    puVar2 = puVar2 + -1;
  } while (-1 < i);
  return pvVar1;
}

// 0x3c7080 hamster::CHamsterObjectCreator<CMemoryUnitPS2, IMemoryUnit>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CMemoryUnitPS2__IMemoryUnit___Create() {
	CMemoryUnitPS2 *object = new (__builtin_new(sizeof(CMemoryUnitPS2))) CMemoryUnitPS2();
	return static_cast<IMemoryUnit *>(object);
}

// 0x3c79e0 hamster::CHamsterObjectCreator<CChunkBuffer, IChunkBuffer>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CChunkBuffer__IChunkBuffer___Create() {
  CChunkBuffer *pCVar1;
  
  pCVar1 = (CChunkBuffer *)(__builtin_new(sizeof(CChunkBuffer)));
  pCVar1 = new ((void *)(pCVar1)) CChunkBuffer();
  return pCVar1;
}

// 0x3c7b80 hamster::CHamsterObjectCreator<CFileSystemPS2, IFileSystem>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CFileSystemPS2__IFileSystem___Create() {
	// CFileSystemPS2::CFileSystemPS2 inlined
	CFileSystemPS2 *object = (CFileSystemPS2 *)(__builtin_new(sizeof(CFileSystemPS2)));
	object = new ((void *)(object)) CFileSystemPS2; // vtable only
	sceCdInit(0);
	sceCdMmode(2);
	sceCdDiskReady(0);
	object->m_fileHandle = -1;
	object->m_dirListing = nullptr;
	object->m_nFiles = 0;
	object->m_dirLSN = 0;
	object->m_bBusy = false;
	return object;
}

// 0x3c8558 hamster::CHamsterObjectCreator<CGameFont, IGameFont>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CGameFont__IGameFont___Create() {
  CGameFont *pCVar1;
  
  pCVar1 = (CGameFont *)(__builtin_new(sizeof(CGameFont)));
  pCVar1 = new ((void *)(pCVar1)) CGameFont(1);
  return pCVar1;
}

// 0x3c8580 hamster::CHamsterObjectCreator<CFontManager, IFontManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CFontManager__IFontManager___Create() {
  CFontManager *pCVar1;
  
  pCVar1 = (CFontManager *)(__builtin_new(sizeof(CFontManager)));
  pCVar1 = new ((void *)(pCVar1)) CFontManager();
  return pCVar1;
}

// 0x3c85a8 hamster::CHamsterObjectCreator<CTextManager, ITextManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CTextManager__ITextManager___Create() {
	CTextManager *object = new (__builtin_new(sizeof(CTextManager))) CTextManager();
	hamster__CreateCageObject(ECageType_TextStrings, 10);
	return static_cast<ITextManager *>(object);
}

// 0x3c9480 hamster::CHamsterObjectCreator<CUserCommandProxy, IUserCommandProxy>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CUserCommandProxy__IUserCommandProxy___Create() {
	CUserCommandProxy *object = new (__builtin_new(sizeof(CUserCommandProxy))) CUserCommandProxy();
	return static_cast<IUserCommandProxy *>(object);
}

// 0x3c94b0 hamster::CHamsterObjectCreator<CTaskManager, ITaskManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CTaskManager__ITaskManager___Create() {
	CTaskManager *object = new (__builtin_new(sizeof(CTaskManager))) CTaskManager();
	object->m_tasks._M_c.m_allocator.m_next_free = (fixed_list_node_pointers *)&object->m_tasks._M_c;
	object->m_tasks._M_c.m_allocator.m_num_freed = 0;
	object->m_tasks._M_c.m_allocator.m_size = 0;
	object->m_tasks._M_c.m_end.prev = &object->m_tasks._M_c.m_end;
	object->m_tasks._M_c.m_end.next = &object->m_tasks._M_c.m_end;
	return static_cast<ITaskManager *>(object);
}

// 0x3c9500 hamster::CHamsterObjectCreator<CLoop, CLoop>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CLoop__CLoop___Create() {
	CLoop *object = new (__builtin_new(sizeof(CLoop))) CLoop();
	object->m_timeframes.m_next = &object->m_timeframes;
	object->m_timeframes.m_prev = &object->m_timeframes;
	return object;
}

// 0x3c9528 hamster::CHamsterObjectCreator<CStatusText, IStatusText>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CStatusText__IStatusText___Create() {
	CStatusText *object = new (__builtin_new(sizeof(CStatusText))) CStatusText();
	return static_cast<IStatusText *>(object);
}

// 0x3c9558 hamster::CHamsterObjectCreator<mouse_control_detail::CMouseControl, IMouseControl>::Create
creator_function_return_type hamster__CHamsterObjectCreator_mouse_control_detail__CMouseControl__IMouseControl___Create() {
	mouse_control_detail__CMouseControl *object = new (__builtin_new(sizeof(mouse_control_detail__CMouseControl))) mouse_control_detail__CMouseControl();
	return static_cast<IMouseControl *>(object);
}

// 0x3c9588 hamster::CHamsterObjectCreator<CUserMenu_Main, IUserMenu>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CUserMenu_Main__IUserMenu___Create() {
	CUserMenu_Main *object = new (__builtin_new(sizeof(CUserMenu_Main))) CUserMenu_Main();
	return static_cast<IUserMenu *>(object);
}

// 0x3c95b8 hamster::CHamsterObjectCreator<CUserMenu_Sub, IUserMenu>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CUserMenu_Sub__IUserMenu___Create() {
	CUserMenu_Sub *object = new (__builtin_new(sizeof(CUserMenu_Sub))) CUserMenu_Sub();
	return static_cast<IUserMenu *>(object);
}

// 0x3c95e8 hamster::CHamsterObjectCreator<CFramework_PS2, IFramework>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CFramework_PS2__IFramework___Create() {
	return static_cast<IFramework *>(hamster__SHamsterNew_CFramework_PS2___New());
}

// 0x3c9608 hamster::CHamsterObjectCreator<CHamsterInitialisation, IInterface>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CHamsterInitialisation__IInterface___Create() {
	CHamsterInitialisation *object = new (__builtin_new(sizeof(CHamsterInitialisation))) CHamsterInitialisation();
	return static_cast<IInterface *>(object);
}

// 0x3c99d0 hamster::CHamsterObjectCreator<HAnimSystem, HAnimSystem>::Create
creator_function_return_type hamster__CHamsterObjectCreator_HAnimSystem__HAnimSystem___Create() {
  // PS2: __builtin_new(4) = sizeof(HAnimSystem); the skeleton manager pointer cleared
  HAnimSystem *o = (HAnimSystem *)(__builtin_new(sizeof(HAnimSystem)));
  o->m_p_SkeletonManager.m_pPointer = nullptr;
  return o;
}

// 0x3caa20 hamster::CHamsterObjectCreator<COSControl, IOSControl>::Create
creator_function_return_type hamster__CHamsterObjectCreator_COSControl__IOSControl___Create() {
	COSControl *object = new (__builtin_new(sizeof(COSControl))) COSControl();
	return static_cast<IOSControl *>(object);
}

// 0x3caa80 hamster::CHamsterObjectCreator<Cd3phys, Id3phys>::Create
creator_function_return_type hamster__CHamsterObjectCreator_Cd3phys__Id3phys___Create() {
	Cd3phys *object = new (__builtin_new(sizeof(Cd3phys))) Cd3phys();
	return static_cast<Id3phys *>(object);
}

// 0x3caf20 hamster::CHamsterObjectCreator<HamsterRandomClass, HamsterRandomClass>::Create
creator_function_return_type hamster__CHamsterObjectCreator_HamsterRandomClass__HamsterRandomClass___Create() {
  HamsterRandomClass *this_;
  
  this_ = (HamsterRandomClass *)(__builtin_new(sizeof(HamsterRandomClass)));
  ((HamsterRandomClass *)(this_))->HamsterRandomClass::seed(0x1e22b);
  return this_;
}

// 0x3cb008 hamster::CHamsterObjectCreator<CRendererHandler, IRendererHandler>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CRendererHandler__IRendererHandler___Create() {
  CRendererHandler *pCVar1;
  
  pCVar1 = (CRendererHandler *)(__builtin_new(sizeof(CRendererHandler)));
  pCVar1 = new ((void *)(pCVar1)) CRendererHandler();
  return pCVar1;
}

// 0x3cb030 hamster::CHamsterObjectCreator<DebugModel, IDebugModel>::Create
creator_function_return_type hamster__CHamsterObjectCreator_DebugModel__IDebugModel___Create() {
	DebugModel *object = new (__builtin_new(sizeof(DebugModel))) DebugModel();
	return static_cast<IDebugModel *>(object);
}

// 0x3cb060 hamster::CHamsterObjectCreator<COccluderManager, IOccluderManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_COccluderManager__IOccluderManager___Create() {
  COccluderManager *pCVar1;
  
  pCVar1 = (COccluderManager *)(__builtin_new(sizeof(COccluderManager)));
  pCVar1 = new ((void *)(pCVar1)) COccluderManager();
  return pCVar1;
}

// 0x3cb088 hamster::CHamsterObjectCreator<COccluderModule, IOccluderModule>::Create
creator_function_return_type hamster__CHamsterObjectCreator_COccluderModule__IOccluderModule___Create() {
	COccluderModule *object = new (__builtin_new(sizeof(COccluderModule))) COccluderModule();
	return static_cast<IOccluderModule *>(object);
}

// 0x3cb0c0 hamster::CHamsterObjectCreator<CRuntimeModelManager, IRuntimeModelManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CRuntimeModelManager__IRuntimeModelManager___Create() {
	CRuntimeModelManager *object = new (__builtin_new(sizeof(CRuntimeModelManager))) CRuntimeModelManager();
	return static_cast<IRuntimeModelManager *>(object);
}

// 0x3cb138 hamster::CHamsterObjectCreator<CRuntimeModelModule, IRuntimeModelModule>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CRuntimeModelModule__IRuntimeModelModule___Create() {
	CRuntimeModelModule *object = new (__builtin_new(sizeof(CRuntimeModelModule))) CRuntimeModelModule();
	object->m_modelContainer.m_pPointer = nullptr;
	object->m_piDrawToModule.m_pPointer = nullptr;
	object->m_containerID = -1;
	object->m_numModels = -1;
	object->m_numVertsPerModel = -1;
	object->m_numUsedVertices = nullptr;
	return static_cast<IRuntimeModelModule *>(object);
}

// 0x3cb190 hamster::CHamsterObjectCreator<CPS2Renderer, IRenderer>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CPS2Renderer__IRenderer___Create() {
  CPS2Renderer *pCVar1;
  
  pCVar1 = (CPS2Renderer *)(__builtin_new(sizeof(CPS2Renderer)));
  pCVar1 = new ((void *)(pCVar1)) CPS2Renderer();
  return pCVar1;
}

// 0x3cb908 hamster::CHamsterObjectCreator<CRoadData, IRoadData>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CRoadData__IRoadData___Create() {
	CRoadData *object = new (__builtin_new(sizeof(CRoadData))) CRoadData();
	return static_cast<IRoadData *>(object);
}

// 0x3cb970 hamster::CHamsterObjectCreator<CSystemConfig, ISystemConfig>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CSystemConfig__ISystemConfig___Create() {
  CSystemConfig *pCVar1;
  
  pCVar1 = (CSystemConfig *)(__builtin_new(sizeof(CSystemConfig)));
  pCVar1 = new ((void *)(pCVar1)) CSystemConfig();
  return pCVar1;
}

// 0x3cb998 hamster::CHamsterObjectCreator<CGameTime, CGameTime>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CGameTime__CGameTime___Create() {
  CGameTime *pvVar1;
  
  pvVar1 = (CGameTime *)(__builtin_new(sizeof(CGameTime)));
  return pvVar1;
}

// 0x3cb9b8 hamster::CHamsterObjectCreator<CFPSCounter, IFPSCounter>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CFPSCounter__IFPSCounter___Create() {
	CFPSCounter *object = new (__builtin_new(sizeof(CFPSCounter))) CFPSCounter();
	return static_cast<IFPSCounter *>(object);
}

// 0x3cf5b0 hamster::CHamsterObjectCreator<CTowTruck, IVehicle>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CTowTruck__IVehicle___Create() {
	return static_cast<IVehicle *>(hamster__SHamsterNew_CTowTruck___New());
}

// 0x3cf5d0 hamster::CHamsterObjectCreator<CTank, IVehicle>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CTank__IVehicle___Create() {
	return static_cast<IVehicle *>(hamster__SHamsterNew_CTank___New());
}

// 0x3cf660 hamster::CHamsterObjectCreator<CVO3Manager, CVO3Manager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CVO3Manager__CVO3Manager___Create() {
  CVO3Manager *pCVar1;
  
  pCVar1 = (CVO3Manager *)(__builtin_new(sizeof(CVO3Manager)));
  pCVar1 = new ((void *)(pCVar1)) CVO3Manager();
  return pCVar1;
}

// 0x3cf688 hamster::CHamsterObjectCreator<CVO3Module, IChunkDataModule>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CVO3Module__IChunkDataModule___Create() {
	CVO3Module *object = new (__builtin_new(sizeof(CVO3Module))) CVO3Module();
	return static_cast<IChunkDataModule *>(object);
}

// 0x3cf6b8 hamster::CHamsterObjectCreator<CVSCTManager, CVSCTManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CVSCTManager__CVSCTManager___Create() {
	CVSCTManager *object = new (__builtin_new(sizeof(CVSCTManager))) CVSCTManager();
	object->m_lModules.m_allocator.m_next_free = (fixed_list_node_pointers *)&object->m_lModules;
	object->m_lModules.m_allocator.m_num_freed = 0;
	object->m_lModules.m_allocator.m_size = 0;
	object->m_lModules.m_end.prev = &object->m_lModules.m_end;
	object->m_lModules.m_end.next = &object->m_lModules.m_end;
	object->m_eModuleType = (EFactoryType)0x132;
	object->m_eSpoolType = (ESpoolType)2;
	return object;
}

// 0x3cf718 hamster::CHamsterObjectCreator<CVSCTModule, IChunkDataModule>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CVSCTModule__IChunkDataModule___Create() {
	CVSCTModule *object = new (__builtin_new(sizeof(CVSCTModule))) CVSCTModule();
	return static_cast<IChunkDataModule *>(object);
}

// 0x3d0358 hamster::CHamsterObjectCreator<CVehicleSpecificationManager_Proper, IVehicleSpecificationManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CVehicleSpecificationManager_Proper__IVehicleSpecificationManager___Create() {
  CVehicleSpecificationManager_Proper *pCVar1;
  
  pCVar1 = (CVehicleSpecificationManager_Proper *)(__builtin_new(sizeof(CVehicleSpecificationManager_Proper)));
  pCVar1 = new ((void *)(pCVar1)) CVehicleSpecificationManager_Proper();
  return pCVar1;
}

// 0x3d04e8 hamster::CHamsterObjectCreator<{anonymous}::CVehicleSpecificationModule, IChunkDataModule>::Create
creator_function_return_type hamster__CHamsterObjectCreator__anonymous___CVehicleSpecificationModule__IChunkDataModule___Create() {
	_anonymous___CVehicleSpecificationModule *object = new (__builtin_new(sizeof(_anonymous___CVehicleSpecificationModule))) _anonymous___CVehicleSpecificationModule();
	object->m_vehicleData.m_pNext = object->m_vehicleData.m_Stack;
	return static_cast<IChunkDataModule *>(object);
}

// 0x3d0f88 hamster::CHamsterObjectCreator<CBikeHandling, IHandling>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CBikeHandling__IHandling___Create() {
  CBikeHandling *pCVar1;
  
  pCVar1 = (CBikeHandling *)(__builtin_new(sizeof(CBikeHandling)));
  pCVar1 = new ((void *)(pCVar1)) CBikeHandling();
  return pCVar1;
}

// 0x3d2510 hamster::CHamsterObjectCreator<CCarHandling, IHandling>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CCarHandling__IHandling___Create() {
  CCarHandling *pCVar1;
  
  pCVar1 = (CCarHandling *)(__builtin_new(sizeof(CCarHandling)));
  pCVar1 = new ((void *)(pCVar1)) CCarHandling();
  return pCVar1;
}

// 0x3d5988 hamster::CHamsterObjectCreator<CATruck, IVehicle>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CATruck__IVehicle___Create() {
  CATruck *pCVar1;
  
  pCVar1 = (CATruck *)(__builtin_new(sizeof(CATruck)));
  pCVar1 = new ((void *)(pCVar1)) CATruck();
  return pCVar1;
}

// 0x3d59b0 hamster::CHamsterObjectCreator<CATrailer, IVehicle>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CATrailer__IVehicle___Create() {
  CATrailer *pCVar1;
  
  pCVar1 = (CATrailer *)(__builtin_new(sizeof(CATrailer)));
  pCVar1 = new ((void *)(pCVar1)) CATrailer();
  return pCVar1;
}

// 0x3d7968 hamster::CHamsterObjectCreator<CVehicle, IVehicle>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CVehicle__IVehicle___Create() {
  CVehicle *pCVar1;
  
  pCVar1 = (CVehicle *)(__builtin_new(sizeof(CVehicle)));
  pCVar1 = new ((void *)(pCVar1)) CVehicle();
  return pCVar1;
}

// 0x3d8768 hamster::CHamsterObjectCreator<CVehicleManager, IVehicleManager>::Create
creator_function_return_type hamster__CHamsterObjectCreator_CVehicleManager__IVehicleManager___Create() {
	CVehicleManager *object = new (__builtin_new(sizeof(CVehicleManager))) CVehicleManager();
	return static_cast<IVehicleManager *>(object);
}

// 0x3d8ab8 hamster::CHamsterObjectCreator<IVehicleSpecificationInternal, IVehicleSpecification>::Create
creator_function_return_type hamster__CHamsterObjectCreator_IVehicleSpecificationInternal__IVehicleSpecification___Create() {
  // PS2: __builtin_new(0x1f60); CVehicleSpecification ctor, then the IVehicleSpecificationInternal vtable (implicit ctors)
  IVehicleSpecificationInternal *spec = new (__builtin_new(sizeof(IVehicleSpecificationInternal))) IVehicleSpecificationInternal;
  return static_cast<IVehicleSpecification *>(spec);
}

