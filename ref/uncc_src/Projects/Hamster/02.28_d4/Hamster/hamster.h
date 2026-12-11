// STATUS: NOT STARTED

#ifndef PROJECTS_HAMSTER_02_28_D4_HAMSTER_HAMSTER_H
#define PROJECTS_HAMSTER_02_28_D4_HAMSTER_HAMSTER_H

enum EFactoryType {
	EFactoryType_File = 0,
	EFactoryType_ChunkBuffer = 1,
	EObjectType_Renderer = 2,
	EFactoryType_RuntimeModelModule = 3,
	EFactoryType_OccluderModule = 4,
	EFactoryType_Font = 5,
	EFactoryType_TextStrings = 6,
	EFactoryType_BackupLoop = 7,
	EObjectType_FPSCounter = 8,
	EObjectType_UserSubmenu = 9,
	EFactoryType_Skeleton = 10,
	EFactoryType_GenericSubAnimation = 11,
	EFactoryType_PropLocatorManager = 12,
	EFactoryType_PropLocator = 13,
	EFactoryType_AnimClipsModule = 14,
	EFactoryType_HAnimControl = 15,
	EFactoryType_Movie = 16,
	EFactoryType_Subtitles = 17,
	EFactoryType_InputMap = 18,
	EFactoryType_CompressedStream = 19,
	EFactoryType_CompressedStreamReader = 20,
	EFactoryType_hamsterRandom = 21,
	EFactoryType_CurveSegment = 22,
	EFactoryType_StraightSegment = 23,
	EFactoryType_GenericPavement = 24,
	EFactoryType_AIPedestrian = 25,
	EFactoryType_Behaviour_CopCarAI = 26,
	EFactoryType_ChaseCarCoordinator = 27,
	EFactoryType_ChaseTarget = 28,
	EFactoryType_ChaseAntiTarget = 29,
	EFactoryType_ChasePursuer = 30,
	EFactoryType_FelonyVirtualVehicle = 31,
	EFactoryType_Helicopter = 32,
	EFactoryType_PatrolCharacter = 33,
	EFactoryType_PatrolVehicle = 34,
	EFactoryType_AISplineInitialisable = 35,
	EFactoryType_AIVehicle = 36,
	EFactoryType_AICurveSegment = 37,
	EFactoryType_AICivilianCar = 38,
	EFactoryType_AIJourney = 39,
	EFactoryType_AIMonorailMoverHandling = 40,
	EFactoryType_AITramVehicleHandling = 41,
	EFactoryType_AIMissionCurve = 42,
	EFactoryType_AIMissionVehicleManipulator = 43,
	EFactoryType_AIMissionVirtualVehicleManipulator = 44,
	EFactoryType_SuperRegionPhysicsDataModule = 45,
	EFactoryType_RegionPhysicsDataModule = 46,
	EFactoryType_InstanceDataModule = 47,
	EFactoryType_TerrainDataModule = 48,
	EFactoryType_RegionRoutefindModule = 49,
	EFactoryType_AnimatedObjectDataModule = 50,
	EFactoryType_PropDataModule = 51,
	EFactoryType_AttractorSuperRegionDataModule = 52,
	EFactoryType_AttractorRegionDataModule = 53,
	EFactoryType_SceneDataModule = 54,
	EFactoryType_InteriorSceneDataModule = 55,
	EFactoryType_ProjectedMeshDataModule = 56,
	EFactoryType_SpooledVehicleSoundModule = 57,
	EFactoryType_SpoolingTextModule = 58,
	ESingletonType_SpoolCentre = 59,
	EFactoryType_ScriptHandler = 60,
	EFactoryType_MenuGui = 61,
	EFactoryType_MenuViewer = 62,
	EFactoryType_MenuMovieReleaser = 63,
	EFactoryType_InputMap_Character = 64,
	EFactoryType_InputMap_CharacterInVehicle = 65,
	EFactoryType_InputMap_Interpolation = 66,
	EFactoryType_InputMap_PhysicsDebugRender = 67,
	EFactoryType_VehicleSoundSpecification = 68,
	EFactoryType_Weapon = 69,
	EFactoryType_FlareManager = 70,
	EFactoryType_Character = 71,
	EFactoryType_CharacterTarget = 72,
	EFactoryType_RegularUpdate = 73,
	EFactoryType_VehicleChaseCamera = 74,
	EFactoryType_Camera_Chase = 75,
	EFactoryType_Camera_Bonnet = 76,
	EFactoryType_ThrillCamTM = 77,
	EFactoryType_Camera_Character_3rdPerson = 78,
	EFactoryType_Camera_Character_Dead_Player = 79,
	EFactoryType_Camera_MatrixOffset = 80,
	EFactoryType_Camera_Fixed = 81,
	EFactoryType_Camera_Tracking = 82,
	EFactoryType_Camera_Tracking_Character = 83,
	EFactoryType_Camera_Free = 84,
	EFactoryType_Camera_FPS = 85,
	EFactoryType_InputMap_ChaseCamera = 86,
	EFactoryType_InputMap_FreeCamera = 87,
	EFactoryType_GameOverlay = 88,
	EFactoryType_OverheadMap = 89,
	EFactoryType_InputMap_Driver3 = 90,
	EFactoryType_InputMap_Pause = 91,
	EFactoryType_MoviePlayer = 92,
	EFactoryType_LifeInstanceFactory = 93,
	EFactoryType_LifeSceneData = 94,
	EFactoryType_LifeStringCollection = 95,
	EFactoryType_LifeSpooledSoundBankTable = 96,
	EFactoryType_LifePermanentSoundBankTable = 97,
	EFactoryType_LifeWireCollectionManager = 98,
	EFactoryType_ScriptCounterCollection = 99,
	EFactoryType_NetworkDataCollection = 100,
	EFactoryType_ActorSets = 101,
	EFactoryType_LifeNodeFactory = 102,
	EFactoryType_LifeActorFactory = 103,
	EFactoryType_LifePropertyStreamInit = 104,
	EFactoryType_LifeNodePropertyStream = 105,
	EFactoryType_LifeActorPropertyStream = 106,
	EFactoryType_LifeActorCollection = 107,
	EFactoryType_LifeNodeCollection = 108,
	EFactoryType_ActiveLifeNodeCollection = 109,
	ESingletonType_ActiveLifeNodeCollectionManager = 110,
	EFactoryType_LifeActor_Vehicle = 111,
	EFactoryType_LifeActor_Path = 112,
	EFactoryType_LifeActor_Character = 113,
	EFactoryType_LifeActor_ObjectiveIcon = 114,
	EFactoryType_LifeActor_TestVolume = 115,
	EFactoryType_LifeActor_AIChaseTarget = 116,
	EFactoryType_LifeActor_LifeEventLoad = 117,
	EFactoryType_LifeActor_OnlineLobby = 118,
	EFactoryType_LifeActor_Marker = 119,
	EFactoryType_LifeActor_Collectable = 120,
	EFactoryType_LifeActor_Prop = 121,
	EFactoryType_LifeActor_WorldProp = 122,
	EFactoryType_LifeActor_RestartPoint = 123,
	EFactoryType_LifeActor_Camera = 124,
	EFactoryType_LifeActor_AmbientAudio = 125,
	EFactoryType_LifeActor_Helicopter = 126,
	EFactoryType_LifeActor_SpecialEffect = 127,
	EFactoryType_LifeActor_Switch = 128,
	EFactoryType_LifeActor_Train = 129,
	EFactoryType_LifeActor_Cop = 130,
	EFactoryType_LifeActor_NetworkItem = 131,
	EFactoryType_LifeInstance_Area = 132,
	EFactoryType_LifeInstance_Camera = 133,
	EFactoryType_LifeInstance_Character = 134,
	EFactoryType_LifeInstance_Vehicle = 135,
	EFactoryType_LifeInstance_Volume = 136,
	EFactoryType_LifeInstance_Prop = 137,
	EFactoryType_LifeInstance_Attractor = 138,
	EFactoryType_LifeInstance_Collectable = 139,
	EFactoryType_LifeInstance_AnimatedProp = 140,
	EFactoryType_LifeInstance_Marker = 141,
	EFactoryType_LifeInstance_ObjectiveIcon = 142,
	EFactoryType_ActorCreationLifeNode = 143,
	EFactoryType_CharacterPathMoveLifeNode = 144,
	EFactoryType_CharacterPathAttackLifeNode = 145,
	EFactoryType_CharacterAttackLifeNode = 146,
	EFactoryType_CharacterDrawWeaponLifeNode = 147,
	EFactoryType_CharacterShootLifeNode = 148,
	EFactoryType_CharacterGetInToVehicleLifeNode = 149,
	EFactoryType_CharacterGetOutOfVehicleLifeNode = 150,
	EFactoryType_CharacterTargetLifeNode = 151,
	EFactoryType_CharacterFaceLifeNode = 152,
	EFactoryType_CharacterCrouchLifeNode = 153,
	EFactoryType_CharacterWatchCrouchedLifeNode = 154,
	EFactoryType_VehiclePathMoveLifeNode = 155,
	EFactoryType_HelicopterPathMoveLifeNode = 156,
	EFactoryType_CharacterPlayActionLifeNode = 157,
	EFactoryType_CharacterFaceDrawTargetLifeNode = 158,
	EFactoryType_CharacterFaceDrawTargetShootLifeNode = 159,
	EFactoryType_CharacterAnimationLifeNode = 160,
	EFactoryType_CharacterSoundControlLifeNode = 161,
	EFactoryType_AreaWatchLifeNode = 162,
	EFactoryType_DebugTextLifeNode = 163,
	EFactoryType_CameraSelectLifeNode = 164,
	EFactoryType_VehicleWatchLifeNode = 165,
	EFactoryType_DisplayMessageLifeNode = 166,
	EFactoryType_CharacterWatchLifeNode = 167,
	EFactoryType_ProximityCheckLifeNode = 168,
	EFactoryType_LifeNode_Timer = 169,
	EFactoryType_LifeNode_Accumulator = 170,
	EFactoryType_LifeNode_GroupBroadcast = 171,
	EFactoryType_LifeNode_Converter = 172,
	EFactoryType_LifeNode_CounterControl = 173,
	EFactoryType_LifeNode_CounterWatch = 174,
	EFactoryType_LifeNode_Iterator = 175,
	EFactoryType_LifeNode_Random = 176,
	EFactoryType_LifeNode_Tally = 177,
	EFactoryType_LifeNode_RandomTimer = 178,
	EFactoryType_LifeNode_LogicStart = 179,
	EFactoryType_LifeNode_LogicStop = 180,
	EFactoryType_LifeNode_MissionStart = 181,
	EFactoryType_LifeNode_MissionComplete = 182,
	EFactoryType_LifeNode_MissionFailed = 183,
	EFactoryType_NetworkStartNode = 184,
	EFactoryType_NetworkRespawnNode = 185,
	EFactoryType_NetworkStatusWatchNode = 186,
	EFactoryType_NetworkCounterControlNode = 187,
	EFactoryType_NetworkCounterWatchNode = 188,
	EFactoryType_NetworkDataControlNode = 189,
	EFactoryType_NetworkDataWatchNode = 190,
	EFactoryType_NetworkPlayerCollisionNode = 191,
	EFactoryType_NetworkTimerNode = 192,
	EFactoryType_NetworkEndNode = 193,
	EFactoryType_NetworkPlayerControl = 194,
	EFactoryType_NetworkGameWatch = 195,
	EFactoryType_NetworkResults = 196,
	EFactoryType_NetworkMessage = 197,
	EFactoryType_NetworkDebug = 198,
	EFactoryType_NetworkPlayerWatch = 199,
	EFactoryType_CharacterWatchCrouched = 200,
	EFactoryType_CharacterWatchTargetedByPlayer = 201,
	EFactoryType_CharacterWatchWeaponDrawn = 202,
	EFactoryType_CharacterWatchFacedByPlayer = 203,
	EFactoryType_LifeNode_IsInVehicle = 204,
	EFactoryType_CharacterLineOfSight = 205,
	EFactoryType_CharacterReloading = 206,
	EFactoryType_CharacterAlerted = 207,
	EFactoryType_CharacterWatchIsShooting = 208,
	EFactoryType_LifeNode_VehicleAIAvoid = 209,
	EFactoryType_LifeNode_VehicleAIChase = 210,
	EFactoryType_LifeNode_VehicleAIConvoy = 211,
	EFactoryType_LifeNode_VehicleAIGoto = 212,
	EFactoryType_LifeNode_VehicleAIRacetrack = 213,
	EFactoryType_LifeNode_VehicleAIStop = 214,
	EFactoryType_LifeNode_VehicleAIWander = 215,
	EFactoryType_LifeNode_VehicleAINegotiator = 216,
	EFactoryType_LifeNode_DebugText = 217,
	EFactoryType_LifeNode_DisplayMessage = 218,
	EFactoryType_LifeNode_PlayAudio = 219,
	EFactoryType_LifeNode_InputWatch = 220,
	EFactoryType_LifeNode_InputControl = 221,
	EFactoryType_LifeNode_CountdownIntro = 222,
	EFactoryType_LifeNode_HUDBarControl = 223,
	EFactoryType_LifeNode_HUDBarInitialise = 224,
	EFactoryType_LifeNode_HUDBarWatch = 225,
	EFactoryType_LifeNode_HUDClockControl = 226,
	EFactoryType_LifeNode_HUDClockWatch = 227,
	EFactoryType_LifeNode_HUDDistanceControl = 228,
	EFactoryType_LifeNode_HUDLapCounterControl = 229,
	EFactoryType_LifeNode_HUDLapCounterWatch = 230,
	EFactoryType_LifeNode_TutorialMessage = 231,
	EFactoryType_LifeNode_MotionBlur = 232,
	EFactoryType_LifeNode_PlayStreamedAudio = 233,
	EFactoryType_LifeNode_ScreenShake = 234,
	EFactoryType_LifeNode_AmbientMusic = 235,
	EFactoryType_LifeNode_MusicControl = 236,
	EFactoryType_LifeNode_HUDItemFlash = 237,
	EFactoryType_LifeNode_CharacterWatch = 238,
	EFactoryType_LifeNode_ChaserWatch = 239,
	EFactoryType_LifeNode_VehicleWatch = 240,
	EFactoryType_LifeNode_VolumeWatch = 241,
	EFactoryType_LifeNode_CollisionWatch = 242,
	EFactoryType_LifeNode_PropWatch = 243,
	EFactoryType_LifeNode_CollectableWatch = 244,
	EFactoryType_LifeNode_SwitchWatch = 245,
	EFactoryType_LifeNode_HelicopterWatch = 246,
	EFactoryType_LifeNode_ObjectiveControl = 247,
	EFactoryType_LifeNode_VehicleControl = 248,
	EFactoryType_LifeNode_Teleport = 249,
	EFactoryType_LifeNode_FelonyControl = 250,
	EFactoryType_LifeNode_ActorSet = 251,
	EFactoryType_LifeNode_HealthControl = 252,
	EFactoryType_LifeNode_RandomActorEnable = 253,
	EFactoryType_LifeNode_PropControl = 254,
	EFactoryType_LifeNode_PropHide = 255,
	EFactoryType_LifeNode_PropMove = 256,
	EFactoryType_LifeNode_PropAnimation = 257,
	EFactoryType_LifeNode_AttachObject = 258,
	EFactoryType_LifeNode_TrainMove = 259,
	EFactoryType_LifeNode_DestroyActorsInVolume = 260,
	EFactoryType_LifeNode_HelicopterControl = 261,
	EFactoryType_LifeNode_VehiclePartControl = 262,
	EFactoryType_StatusControlNode = 263,
	EFactoryType_StatusWatchNode = 264,
	EFactoryType_LifeNode_PlayFMV = 265,
	EFactoryType_LifeNode_ScreenFade = 266,
	EFactoryType_LifeNode_IGCS = 267,
	EFactoryType_LifeNode_PlayerProfileWatch = 268,
	EFactoryType_LifeNode_PlayerProfileControl = 269,
	EFactoryType_LifeNode_GiveWeapon = 270,
	EFactoryType_LifeNode_CopControl = 271,
	EFactoryType_LifeNode_CivilianTrafficControl = 272,
	EFactoryType_LifeNode_CivilianTrafficOverride = 273,
	EFactoryType_LifeNode_PedestrianDensity = 274,
	EFactoryType_SetTimeLifeNode = 275,
	EFactoryType_TimeWatchNode = 276,
	EFactoryType_LifeNode_VEditControl = 277,
	EFactoryType_LifeNode_GoonVehicleControl = 278,
	EFactoryType_LifeNode_PedestrianDensityOverride = 279,
	EFactoryType_LifeNode_DestroyCivilianTraffic = 280,
	EFactoryType_LifeNode_DestroyPedestrians = 281,
	EFactoryType_LifeNode_CivilianExclusion = 282,
	EFactoryType_LifeNode_CivilianVehicleTypeControl = 283,
	EFactoryType_LifeNode_CopDifficultyControl = 284,
	EFactoryType_LifeNode_CameraSelect = 285,
	EFactoryType_LifeNode_CameraControl = 286,
	EFactoryType_LifeNode_TamperedVehicle = 287,
	EFactoryType_LifeNode_VEditLaunch = 288,
	EFactoryType_LifeProgressionEvent = 289,
	EFactoryType_LifeEventDataModule = 290,
	EFactoryType_LifeInstanceCollection = 291,
	EFactoryType_LifePlayer = 292,
	EFactoryType_LifeEventCreationData = 293,
	EFactoryType_LifeLogic = 294,
	EFactoryType_DependencyList = 295,
	EFactoryType_PlayerDriverBehaviour = 296,
	EFactoryType_ChaseTargetDriverBehaviour = 297,
	EFactoryType_PursuerAndTarget = 298,
	EFactoryType_InputMap_FootActionButton = 299,
	EFactoryType_InputMap_SkipButton = 300,
	EFactoryType_Life_AIPursuer = 301,
	EFactoryType_Life_AITarget = 302,
	EFactoryType_Life_AIAntiTarget = 303,
	EFactoryType_VehicleSpecificationModule = 304,
	EFactoryType_VO3Module = 305,
	EFactoryType_VSCTModule = 306,
	EFactoryType_InputMap_Vehicle = 307,
	EFactoryType_InputMap_VehicleBike = 308,
	EFactoryType_InputMap_Crane = 309,
	EFactoryType_InputMap_Tank = 310,
	EFactoryType_InputModifier_AnalogueSteer = 311,
	EFactoryType_InputModifier_DigitalSteer = 312,
	EFactoryType_InputModifier_DigitalSteerBike = 313,
	EFactoryType_VehicleBehaviour_InputMap = 314,
	EFactoryType_CraneBehaviour_InputMap = 315,
	EFactoryType_TankBehaviour_InputMap = 316,
	EFactoryType_VehicleBehaviour_DefineInputMap = 317,
	EFactoryType_Bike_Handling = 318,
	EFactoryType_Boat_Handling = 319,
	EFactoryType_Vehicle = 320,
	EFactoryType_PlayerVehicleBehaviour = 321,
	EFactoryType_Car_Handling = 322,
	EFactoryType_VehicleSpecification = 323,
	EFactoryType_ATruck = 324,
	EFactoryType_ATrailer = 325,
	EFactoryType_ACTrailer = 326,
	EFactoryType_CarrierTruck = 327,
	EFactoryType_Forklift = 328,
	EFactoryType_Crane = 329,
	EFactoryType_TowTruck = 330,
	EFactoryType_Tank = 331,
	EFactoryType_Fake1_DoNotUse = 332,
	EFactoryType_Fake2_DoNotUse = 333,
	EFactoryType_End = 334
};

enum ECageType {
	ECageType_Files = 0,
	ECageType_TextStrings = 1,
	ECageType_GenericSubAnimation = 2,
	ECageType_HAnimControl = 3,
	ECageType_Movies = 4,
	ECageType_Subtitles = 5,
	ECageType_HamsterInputMaps = 6,
	ECageType_CurveSegment = 7,
	ECageType_StraightSegment = 8,
	ECageType_GenericPavement = 9,
	ECageType_AIPedestrianCage = 10,
	ECageType_CopCarAIManager = 11,
	ECageType_FelonyManager = 12,
	ECageType_CopCarAI = 13,
	ECageType_ChaseCarCoordinator = 14,
	ECageType_ChaseTarget = 15,
	ECageType_ChaseAntiTarget = 16,
	ECageType_ChasePursuer = 17,
	ECageType_FelonyVirtualVehicle = 18,
	ECageType_Helicopter = 19,
	ECageType_PatrolCharacter = 20,
	ECageType_PatrolVehicle = 21,
	ECageType_Weapon = 22,
	ECageType_CharacterTarget = 23,
	ECageType_PlayerVehicleBehaviour = 24,
	ECageType_Cameras = 25,
	ECageType_MoviePlayer = 26,
	ECageType_InputMaps = 27,
	ECageType_LifeActorCollection = 28,
	ECageType_LifeNodeCollection = 29,
	ECageType_LifeSystemActors_Small = 30,
	ECageType_LifeSystemActors_Medium = 31,
	ECageType_LifeSystemActors_Large = 32,
	ECageType_LifeSystem_CharacterInstances = 33,
	ECageType_LifeSystem_VehicleInstances = 34,
	ECageType_LifeSystem_SmallInstances = 35,
	ECageType_LifeSystem_MediumInstances = 36,
	ECageType_LifeSystem_LargeInstances = 37,
	ECageType_MissionNodes_Small = 38,
	ECageType_MissionNodes_Medium = 39,
	ECageType_MissionNodes_Large = 40,
	ECageType_LifeProgressionEvent = 41,
	ECageType_DependencyList = 42,
	ECageType_Life_AIPursuer = 43,
	ECageType_Life_AITarget = 44,
	ECageType_Life_AIAntiTarget = 45,
	ECageType_Fake1_DoNotUse = 46,
	ECageType_Fake2_DoNotUse = 47,
	ECageType_End = 48
};

// warning: multiple differing types with the same name (size not equal)
struct type {
	char a;
};

extern char *hamster::g_aSingletonNames[198];
extern char *hamster::g_aFactoryNames[333];
extern char *hamster::g_aCageNames[47];
extern char ri_detail::temp_string::buffer_container<char, ri_detail::temp_string::default_string_context>::buffer[256];
extern __wchar_t ri_detail::temp_string::buffer_container<wchar_t, ri_detail::temp_string::default_string_context>::buffer[256];
extern typed_node<hamster::cage_detail::cage_handler_data> _Q32rit9singleton1ZQ37hamster11cage_detail17cage_handler_data75create_node__Q22rit9singleton1ZQ37hamster11cage_detail17cage_handler_data.0$t;
extern typed_node<fuz::fixed_vector<hamster::cage_detail::cage_object_registration_refcount,128,ri::fuz_container_failure_policy> > _Q32rit9singleton1ZQ23fuzt12fixed_vector3ZQ37hamster11cage_detail33cage_object_registration_refcountUi128ZQ22ri28fuz_container_failure_policy155create_node__Q22rit9singleton1ZQ23fuzt12fixed_vector3ZQ37hamster11cage_detail33cage_object_registration_refcountUi128ZQ22ri28fuz_container_failure_policy.0$t;
extern char ri_detail::temp_string::buffer_container<char, hamster::memory_tracker>::buffer[256];
extern typed_node<hamster::CWrappableObjectHandler<hamster::EFactoryType,EFactoryType_File,334> > _Q32rit9singleton1ZQ27hamstert23CWrappableObjectHandler3ZQ27hamster12EFactoryTypeQ27hamster12EFactoryType0Ui334_125create_node__Q22rit9singleton1ZQ27hamstert23CWrappableObjectHandler3ZQ27hamster12EFactoryTypeQ27hamster12EFactoryType0Ui334.0$t;
extern typed_node<hamster::current_selector_singleton> _Q32rit9singleton1ZQ27hamster26current_selector_singleton71create_node__Q22rit9singleton1ZQ27hamster26current_selector_singleton.0$t;
extern typed_node<hamster::registration_pair_singleton> _Q32rit9singleton1ZQ27hamster27registration_pair_singleton72create_node__Q22rit9singleton1ZQ27hamster27registration_pair_singleton.0$t;
extern typed_node<hamster::CWrappableObjectHandler<hamster::ESingletonType,ESingletonType_Game,199> > _Q32rit9singleton1ZQ27hamstert23CWrappableObjectHandler3ZQ27hamster14ESingletonTypeQ27hamster14ESingletonType0Ui199_129create_node__Q22rit9singleton1ZQ27hamstert23CWrappableObjectHandler3ZQ27hamster14ESingletonTypeQ27hamster14ESingletonType0Ui199.0$t;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern cage_registration_container *_Q32rit9singleton1ZQ23fuzt12fixed_vector3ZQ37hamster11cage_detail33cage_object_registration_refcountUi128ZQ22ri28fuz_container_failure_policy147get__Q22rit9singleton1ZQ23fuzt12fixed_vector3ZQ37hamster11cage_detail33cage_object_registration_refcountUi128ZQ22ri28fuz_container_failure_policy.0$node;
extern current_selector_singleton *_Q32rit9singleton1ZQ27hamster26current_selector_singleton63get__Q22rit9singleton1ZQ27hamster26current_selector_singleton.0$node;
extern registration_pair_singleton *_Q32rit9singleton1ZQ27hamster27registration_pair_singleton64get__Q22rit9singleton1ZQ27hamster27registration_pair_singleton.0$node;
extern singleton_storage_array hamster::g_aSingletons;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern cage_handler_data *_Q32rit9singleton1ZQ37hamster11cage_detail17cage_handler_data67get__Q22rit9singleton1ZQ37hamster11cage_detail17cage_handler_data.0$node;
extern CWrappableObjectHandler<hamster::EFactoryType,EFactoryType_File,334> *_Q32rit9singleton1ZQ27hamstert23CWrappableObjectHandler3ZQ27hamster12EFactoryTypeQ27hamster12EFactoryType0Ui334_117get__Q22rit9singleton1ZQ27hamstert23CWrappableObjectHandler3ZQ27hamster12EFactoryTypeQ27hamster12EFactoryType0Ui334.0$node;
extern CWrappableObjectHandler<hamster::ESingletonType,ESingletonType_Game,199> *_Q32rit9singleton1ZQ27hamstert23CWrappableObjectHandler3ZQ27hamster14ESingletonTypeQ27hamster14ESingletonType0Ui199_121get__Q22rit9singleton1ZQ27hamstert23CWrappableObjectHandler3ZQ27hamster14ESingletonTypeQ27hamster14ESingletonType0Ui199.0$node;

size_alignment_pair hamster::cage_detail::get_registered_size_and_alignment(ECageType eCage);
void hamster::cage_detail::UnregisterCagedType(ECageType eCage, size_t size, size_t alignment);
void hamster::wrappable_object_handler_detail::UnregisterWrapper(creators_type *creators, wrapper_creator_function_type pCreator, enum_integral_type id);
void hamster::SetSelector(int selector_type_id, int selector);
cage_handler_data* ri::singleton<hamster::cage_detail::cage_handler_data>::create_node();
cage_registration_container* ri::singleton<fuz::fixed_vector<hamster::cage_detail::cage_object_registration_refcount, 128, ri::fuz_container_failure_policy> >::create_node();
pair<hamster::cage_detail::cage_object_registration_refcount *,hamster::cage_detail::cage_object_registration_refcount *> pair<hamster::cage_detail::cage_object_registration_refcount *, hamster::cage_detail::cage_object_registration_refcount *> __equal_range<hamster::cage_detail::cage_object_registration_refcount *, hamster::cage_detail::cage_object_registration_refcount, hamster::cage_detail::cage_object_registration_cage_sort, int>(cage_object_registration_refcount *__first, cage_object_registration_refcount *__last, cage_object_registration_refcount &__val, cage_object_registration_cage_sort __comp);
cage_object_registration_refcount* hamster::cage_detail::cage_object_registration_refcount * lower_bound<hamster::cage_detail::cage_object_registration_refcount *, hamster::cage_detail::cage_object_registration_refcount, hamster::cage_detail::cage_object_registration_refcount_sort>(cage_object_registration_refcount *__first, cage_object_registration_refcount *__last, cage_object_registration_refcount &__val, cage_object_registration_refcount_sort __comp);
cage_object_registration_refcount* hamster::cage_detail::cage_object_registration_refcount * upper_bound<hamster::cage_detail::cage_object_registration_refcount *, hamster::cage_detail::cage_object_registration_refcount, hamster::cage_detail::cage_object_registration_refcount_sort>(cage_object_registration_refcount *__first, cage_object_registration_refcount *__last, cage_object_registration_refcount &__val, cage_object_registration_refcount_sort __comp);
pair<hamster::cage_detail::cage_object_registration_refcount *,hamster::cage_detail::cage_object_registration_refcount *> pair<hamster::cage_detail::cage_object_registration_refcount *, hamster::cage_detail::cage_object_registration_refcount *> __equal_range<hamster::cage_detail::cage_object_registration_refcount *, hamster::cage_detail::cage_object_registration_refcount, hamster::cage_detail::cage_object_registration_refcount_sort, int>(cage_object_registration_refcount *__first, cage_object_registration_refcount *__last, cage_object_registration_refcount &__val, cage_object_registration_refcount_sort __comp);
CWrappableObjectHandler<hamster::EFactoryType,EFactoryType_File,334>* ri::singleton<hamster::CWrappableObjectHandler<hamster::EFactoryType, 0, 334> >::create_node();
current_selector_singleton* ri::singleton<hamster::current_selector_singleton>::create_node();
registration_pair_singleton* ri::singleton<hamster::registration_pair_singleton>::create_node();
pair<hamster::registration_pair *,hamster::registration_pair *> pair<hamster::registration_pair *, hamster::registration_pair *> __equal_range<hamster::registration_pair *, unsigned int, int>(registration_pair *__first, registration_pair *__last, unsigned int &__val);
CWrappableObjectHandler<hamster::ESingletonType,ESingletonType_Game,199>* ri::singleton<hamster::CWrappableObjectHandler<hamster::ESingletonType, 0, 199> >::create_node();
deleter_node*& ri_detail::singleton::deleter_list_begin();
cage_data& hamster::cage_detail::get_cage_data_ref(size_t nCage);
cage_registration_container& ri::singleton<fuz::fixed_vector<hamster::cage_detail::cage_object_registration_refcount, 128, ri::fuz_container_failure_policy> >::get();
void hamster::cage_detail::RegisterCagedType(ECageType eCage, size_t size, size_t alignment);
void* hamster::cage_detail::AllocateCageSlot(ECageType eCage);
void hamster::cage_detail::FreeCageSlot(ECageType eCage, void *ptr);
void hamster::CreateCageObject(ECageType eCage, size_t capacity);
void hamster::DeleteCageObject(ECageType eCage);
ECageType hamster::FindCageSlot(void *ptr);
size_t hamster::GetCageFreeSlotCount(ECageType eCage);
void hamster::wrappable_object_handler_detail::RegisterObject(creators_type *creators, leaf_creator_function_type pCreator, enum_integral_type id);
void hamster::wrappable_object_handler_detail::UnregisterObject();
void hamster::wrappable_object_handler_detail::RegisterWrapper(creators_type *creators, wrapper_creator_function_type pCreator, enum_integral_type id);
creator_function_return_type hamster::wrappable_object_handler_detail::CreateObject(creators_type *creators, enum_integral_type id);
creator_function_return_type hamster::CreateObject(EFactoryType eFactoryID);
void hamster::RegisterObject(leaf_creator_function_type pCreator, EFactoryType eFactoryID);
void hamster::UnregisterObject(EFactoryType eFactoryID);
void hamster::RegisterWrapper(wrapper_creator_function_type pCreator, EFactoryType eFactoryID);
void hamster::UnregisterWrapper(wrapper_creator_function_type pCreator, EFactoryType eFactoryID);
char* hamster::GetSingletonName(ESingletonType e);
char* hamster::GetFactoryName(EFactoryType e);
char* hamster::GetCageName(ECageType e);
bool hamster::operator<(registration_pair &lhs, registration_pair &rhs);
bool hamster::operator<(registration_pair &lhs, uint32_t rhs);
bool hamster::operator<(uint32_t lhs, registration_pair &rhs);
uint32_t hamster::MakeSelectorTypeSelectorPair(int selector_type_id, int selector);
current_selector_singleton& ri::singleton<hamster::current_selector_singleton>::get();
int& hamster::GetCurrentSelectorReference(int selector_type_id);
registration_pair_singleton& ri::singleton<hamster::registration_pair_singleton>::get();
registration_pair_range hamster::registration_pair_equal_range(uint32_t selector_type_selector_pair);
void hamster::registration_pair_sorted_insert(registration_pair &pair);
void hamster::RegisterSelectorObjects(uint32_t selector_type_selector_pair);
void hamster::UnregisterSelectorObjects(uint32_t selector_type_selector_pair);
int hamster::GenerateSelectorTypeID();
void hamster::RegisterSelectableObject(void (*reg)(/* parameters unknown */), void (*unreg)(/* parameters unknown */), int selector_type_id, int selector);
int hamster::GetSelector(int selector_type_id);
bool hamster::IsSelectorUsed(int selector_type_id, int selector);
bool hamster::IsSelectorSet(int selector_type_id, int selector);
creator_function_return_type hamster::CreateObject(ESingletonType eSingletonType);
void hamster::RegisterObject(leaf_creator_function_type pCreator, ESingletonType eSingletonType);
void hamster::UnregisterObject(ESingletonType eSingletonType);
void hamster::RegisterWrapper(wrapper_creator_function_type pCreator, ESingletonType eSingletonType);
void hamster::UnregisterWrapper(wrapper_creator_function_type pCreator, ESingletonType eSingletonType);
void ri::singleton<hamster::cage_detail::cage_handler_data>::destroy_node();
void ri::singleton<fuz::fixed_vector<hamster::cage_detail::cage_object_registration_refcount, 128, ri::fuz_container_failure_policy> >::destroy_node();
wrapper_creator_function_type* void *(**) find<void *(**), void *(*)>(wrapper_creator_function_type *__first, wrapper_creator_function_type *__last, creator_function_return_type (*&__val)(/* parameters unknown */));
void ri::singleton<hamster::CWrappableObjectHandler<hamster::EFactoryType, 0, 334> >::destroy_node();
void ri::singleton<hamster::current_selector_singleton>::destroy_node();
void ri::singleton<hamster::registration_pair_singleton>::destroy_node();
void ri::singleton<hamster::CWrappableObjectHandler<hamster::ESingletonType, 0, 199> >::destroy_node();
void ri_detail::singleton::delete_all();
cage_handler_data& ri::singleton<hamster::cage_detail::cage_handler_data>::get();
cage_object_registration_refcount* fuz::fixed_vector<hamster::cage_detail::cage_object_registration_refcount, 128, ri::fuz_container_failure_policy>::insert(cage_object_registration_refcount *at, cage_object_registration_refcount &val);
char* char * ri::temp_string_c<hamster::memory_tracker>(char *format);
CWrappableObjectHandler<hamster::EFactoryType,EFactoryType_File,334>& ri::singleton<hamster::CWrappableObjectHandler<hamster::EFactoryType, 0, 334> >::get();
registration_pair* fuz::fixed_vector<hamster::registration_pair, 32, ri::fuz_container_failure_policy>::insert(registration_pair *at, registration_pair &val);
CWrappableObjectHandler<hamster::ESingletonType,ESingletonType_Game,199>& ri::singleton<hamster::CWrappableObjectHandler<hamster::ESingletonType, 0, 199> >::get();
registration_pair* hamster::registration_pair * __upper_bound<hamster::registration_pair *, hamster::registration_pair, int>(registration_pair *__first, registration_pair *__last, registration_pair &__val);

#endif // PROJECTS_HAMSTER_02_28_D4_HAMSTER_HAMSTER_H
