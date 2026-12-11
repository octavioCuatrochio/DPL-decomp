// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MAINSTATE_CSTATE_MAIN_H
#define PROJECTS_DRIVER4_MAINSTATE_CSTATE_MAIN_H

enum ESingletonType {
	ESingletonType_Game = 0,
	ESingletonType_GameRepository = 1,
	ESingletonType_FileSystem = 2,
	EObjectType_RendererHandler = 3,
	EObjectType_MainRenderer = 4,
	ESingletonType_DebugModel = 5,
	ESingletonType_RuntimeModelManager = 6,
	ESingletonType_OccluderManager = 7,
	ESingletonType_SystemConfig = 8,
	ESingletonType_TaskManager = 9,
	ESingletonType_FontManager = 10,
	ESingletonType_TextManager = 11,
	EObjectType_Framework = 12,
	EObjectType_DebugDisplayHandler_Observer = 13,
	EObjectType_Loop = 14,
	EObjectType_HamsterInitialisation = 15,
	EObjectType_UserCommandProxy = 16,
	EObjectType_UserMainMenu = 17,
	EObjectType_MouseControl = 18,
	ESingletonType_MouseQuery = 19,
	ESingletonType_StatusText = 20,
	ESingletonType_OSControl = 21,
	ESingletonType_SkeletonManager = 22,
	ESingletonType_BinaryAnimationLoader = 23,
	ESingletonType_AnimClipsManager = 24,
	ESingletonType_AnimIndexManager = 25,
	ESingletonType_HAnimSystem = 26,
	ESingletonType_SoundSystem = 27,
	ESingletonType_Sound = 28,
	ESingletonType_MusicSystem = 29,
	ESingletonType_Music = 30,
	ESingletonType_CDPlayer = 31,
	ESingletonType_Gamepad = 32,
	ESingletonType_MemoryUnit = 33,
	ESingletonType_d3phys = 34,
	ESingletonType_RoadData = 35,
	ESingletonType_RoadMap = 36,
	ESingletonType_Time = 37,
	ESingletonType_AIPedestrianManager = 38,
	ESingletonType_AIPersonalityManager = 39,
	ESingletonType_Trafficlight_Singleton = 40,
	ESingletonType_AIManager = 41,
	ESingletonType_CopCarAIManager = 42,
	ESingletonType_FelonyManager = 43,
	ESingletonType_AICivilianCarManager = 44,
	ESingletonType_AICivilianRoadMap = 45,
	ESingletonType_AIMonorail = 46,
	ESingletonType_AITram = 47,
	ESingletonType_AttractorManager = 48,
	ESingletonType_DataManager = 49,
	ESingletonType_SpoolDataFactory = 50,
	ESingletonType_SuperRegionPhysicsDataManager = 51,
	ESingletonType_RegionPhysicsDataManager = 52,
	ESingletonType_InstanceDataManager = 53,
	ESingletonType_TerrainDataManager = 54,
	ESingletonType_RegionRoutefindManager = 55,
	ESingletonType_AnimatedObjectDataManager = 56,
	ESingletonType_PropDataManager = 57,
	ESingletonType_AttractorSuperRegionDataManager = 58,
	ESingletonType_AttractorRegionDataManager = 59,
	ESingletonType_SceneDataReceiver = 60,
	ESingletonType_InteriorSceneDataReceiver = 61,
	ESingletonType_SceneDataManager = 62,
	ESingletonType_ProjectedMeshDataManager = 63,
	ESingletonType_VO3Server = 64,
	ESingletonType_WaterManager = 65,
	ESingletonType_MissionData = 66,
	ESingletonType_MissionSceneData = 67,
	ESingletonType_DriveTypeLookup = 68,
	ESingletonType_SpooledVehicleSoundManager = 69,
	ESingletonType_SpooledSoundManager = 70,
	ESingletonType_SpoolableAudioDataCoordinator = 71,
	ESingletonType_SpoolableTextDataCoordinator = 72,
	ESingletonType_SpoolingTextManager = 73,
	ESingletonType_SpoolableSubtitleDataCoordinator = 74,
	ESingletonType_SpoolManager = 75,
	ESingletonType_SpoolableResourceManager = 76,
	ESingletonType_CitySpoolLoader = 77,
	ESingletonType_InitialisationData = 78,
	ESingletonType_MenuManager = 79,
	ESingletonType_MenuScreenLoader = 80,
	ESingletonType_GameMenuLink = 81,
	ESingletonType_MenuSound = 82,
	ESingletonType_MenuMovie = 83,
	ESingletonType_Simulation = 84,
	ESingletonType_DriverManager = 85,
	ESingletonType_Physics = 86,
	ESingletonType_StaticInstanceManager = 87,
	ESingletonType_PropManager = 88,
	ESingletonType_FragmentManager = 89,
	ESingletonType_AnimatedObjectManager = 90,
	ESingletonType_TerrainSearch = 91,
	ESingletonType_LightingEnvironment = 92,
	ESingletonType_residentArea = 93,
	ESingletonType_GameSoundManager = 94,
	ESingletonType_VehicleSoundManager = 95,
	ESingletonType_CharacterSoundManager = 96,
	ESingletonType_ObjectSoundManager = 97,
	ESingletonType_CollisionSoundManager = 98,
	ESingletonType_GunSoundManager = 99,
	ESingletonType_WheelSoundManager = 100,
	ESingletonType_AmbientSoundManager = 101,
	ESingletonType_ReverbSoundManager = 102,
	ESingletonType_CopSoundManager = 103,
	ESingletonType_GameMusicManager = 104,
	ESingletonType_VehicleSoundSpecManager = 105,
	ESingletonType_WeaponsStore = 106,
	ESingletonType_killkillkill = 107,
	ESingletonType_SFXServer = 108,
	ESingletonType_LitterManager = 109,
	ESingletonType_vehicleAcquisition = 110,
	ESingletonType_movingObjectManager = 111,
	ESingletonType_Rumble = 112,
	ESingletonType_CharacterManager = 113,
	ESingletonType_CharacterCategoryManager = 114,
	ESingletonType_CharacterTargetManager = 115,
	ESingletonType_InputManager_Simulation = 116,
	ESingletonType_InputManager_Visuals = 117,
	ESingletonType_InputManager_Frontend = 118,
	ESingletonType_SkyManager = 119,
	ESingletonType_ProjectedMeshManager = 120,
	ESingletonType_TrafficLightManager = 121,
	ESingletonType_ParticleEffectManager = 122,
	ESingletonType_ParticleEffectSearchManager = 123,
	ESingletonType_ParticleEffectTest = 124,
	ESingletonType_ParticleEffectGFXMemoryManager = 125,
	ESingletonType_GameLog = 126,
	ESingletonType_GenericViewport = 127,
	ESingletonType_GameOverlayManager = 128,
	ESingletonType_InGameSubtitleManager = 129,
	ESingletonType_InGameSubtitles = 130,
	EStateType_Main = 131,
	EStateType_Controller = 132,
	EStateType_Intro = 133,
	EStateType_GameAssets = 134,
	EStateType_LoadEssentials = 135,
	EStateType_MUBootUp = 136,
	EStateType_Frontend = 137,
	EStateType_FrontendLoader = 138,
	EStateType_ChooseCity = 139,
	EStateType_MULoadSaveProfile = 140,
	EStateType_Game = 141,
	EStateType_PreLoad = 142,
	EStateType_Loading = 143,
	EStateType_LoadMission = 144,
	EStateType_Spooling = 145,
	EStateType_LifeEventLoading = 146,
	EStateType_GameRunning = 147,
	EStateType_GameStalled = 148,
	EStateType_GameRetry = 149,
	EStateType_Teleport = 150,
	EStateType_VEdit = 151,
	EStateType_Release = 152,
	EStateType_Reload = 153,
	EStateType_Exit = 154,
	EStateType_Movie = 155,
	ESingletonType_ControllerStateTree = 156,
	ESingletonType_InGameMovie = 157,
	ESingletonType_MissionStatus = 158,
	ESingletonType_LoadingScreen = 159,
	ESingletonType_WipeManager = 160,
	ESingletonType_ProfileSettings = 161,
	ESingletonType_FrontendMusic = 162,
	ESingletonType_GenericStringManager = 163,
	ESingletonType_GlobalTextures = 164,
	ESingletonType_RendererTextures = 165,
	ESingletonType_LifeEntityManager = 166,
	ESingletonType_LifeSystem_AIChaseCoordinator = 167,
	ESingletonType_LifeSystem = 168,
	ESingletonType_LifeEventDataManager = 169,
	ESingletonType_lifeAcquirableVehicleManager = 170,
	ESingletonType_GadgetHandler = 171,
	ESingletonType_WorldObjectReferencingHandler = 172,
	ESingletonType_LifeVisuals = 173,
	ESingletonType_LifeSystemRandom = 174,
	ESingletonType_LifeEnvironment = 175,
	ESingletonType_LifeInstances = 176,
	ESingletonType_CountdownClock = 177,
	ESingletonType_TargetManager = 178,
	ESingletonType_ExtraCreationDataManager = 179,
	ESingletonType_CollisionWatchList = 180,
	ESingletonType_LifeCommentLog = 181,
	ESingletonType_LifeSystemSpoolCentre = 182,
	ESingletonType_CollectableManager = 183,
	ESingletonType_PlayableGame = 184,
	ESingletonType_AutoSave = 185,
	ESingletonType_FaultyDisc = 186,
	ESingletonType_MUBootupFlow = 187,
	ESingletonType_MULoadSaveProfileFlow = 188,
	ESingletonType_MUSaveProfileFlow = 189,
	ESingletonType_AutoSaveHandler = 190,
	ESingletonType_MemoryCardIconPS2 = 191,
	ESingletonType_DebugOptions = 192,
	ESingletonType_VehicleSpecificationManager = 193,
	ESingletonType_VO3Manager = 194,
	ESingletonType_VSCTManager = 195,
	ESingletonType_VehicleManager = 196,
	ESingletonType_Fake1_DoNotUse = 197,
	ESingletonType_Fake2_DoNotUse = 198,
	ESingletonType_End = 199
};

struct CStateImpl<IStateHandler> : IStateHandler {
private:
	CAutoPtr<IStateHandler,int> m_piParentStateHandler;
	
public:
	CStateImpl<IStateHandler>& operator=();
	CStateImpl();
	CStateImpl();
	/* vtable[1] */ virtual CStateImpl(CStateImpl<IStateHandler>*, int, void);
	/* vtable[2] */ virtual IStateHandler* GetParentStateHandler();
	/* vtable[3] */ virtual void SetParentStateHandler(CAutoPtr<IStateHandler,int> piParentStateHandler);
	/* vtable[5] */ virtual void OnEnterState();
	/* vtable[6] */ virtual void OnLeaveState();
	/* vtable[4] */ virtual void Step();
	/* vtable[7] */ virtual bool CheckForStateChange();
};

struct CStateHandlerImpl<CStateImpl<IStateHandler> > : CStateImpl<IStateHandler> {
private:
	impl m_impl;
	
public:
	CStateHandlerImpl<CStateImpl<IStateHandler> >& operator=();
	CStateHandlerImpl();
	CStateHandlerImpl();
	/* vtable[1] */ virtual CStateHandlerImpl(CStateHandlerImpl<CStateImpl<IStateHandler> >*, int, void);
	/* vtable[8] */ virtual EStateType GetCurrentState();
	/* vtable[9] */ virtual void AdvanceToNextState();
	/* vtable[10] */ virtual void GoToPreviouslySetState();
	/* vtable[11] */ virtual void SetNextState(EStateType eState);
	/* vtable[12] */ virtual void SetWrapState(EStateType eState);
	/* vtable[5] */ virtual void OnEnterState();
	/* vtable[6] */ virtual void OnLeaveState();
	/* vtable[7] */ virtual bool CheckForStateChange();
	/* vtable[4] */ virtual void Step();
	/* vtable[13] */ virtual IState* AddState(EStateType eState);
	/* vtable[14] */ virtual void RemoveState(EStateType eState);
};

extern typed_node<shutdown_detail::active> _Q32rit9singleton1ZQ215shutdown_detail6active59create_node__Q22rit9singleton1ZQ215shutdown_detail6active.0$t;
extern __vtbl_ptr_type CState_Main virtual table[16];
extern CSingleton<CState_Main,EStateType_Main,ECageType_End> singleton_State_Main;
extern bool boost::mpl::bool_<true>::value;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern active *_Q32rit9singleton1ZQ215shutdown_detail6active51get__Q22rit9singleton1ZQ215shutdown_detail6active.0$node;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

active* ri::singleton<shutdown_detail::active>::create_node();
creator_function_return_type hamster::CHamsterObjectCreator<CState_Main, IState>::Create();
deleter_node*& ri_detail::singleton::deleter_list_begin();
active& ri::singleton<shutdown_detail::active>::get();
void CState_Main::~CState_Main(int __in_chrg);
void ri::singleton<shutdown_detail::active>::destroy_node();
void void hamster::DeleteSingletonObjectVar<IState>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<IGameMenuLink>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CDebugOptions>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<IMenuSound>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<IMenuScreenLoader>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<IMenuManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<ITask>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<IInitialisationData>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<IInputManager_detail>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CProfileSettings>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CMusicSystem>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CSoundSystem>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CLoadingScreen>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<IGenericViewport>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CAutoSaveHandler>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<IAutoSave>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<IMemoryUnit>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CGamepad>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CGenericStringManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<ITextManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<IFontManager>(ESingletonType eSingletonType);
void ri_detail::singleton::delete_all();
void _GLOBAL_$I$z__Projects_Driver4_MainState_CState_Main.cppYGaaaa();

#endif // PROJECTS_DRIVER4_MAINSTATE_CSTATE_MAIN_H
