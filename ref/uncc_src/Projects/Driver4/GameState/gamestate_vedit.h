// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_GAMESTATE_GAMESTATE_VEDIT_H
#define PROJECTS_DRIVER4_GAMESTATE_GAMESTATE_VEDIT_H

typedef struct {
	MAreal a;
	MAreal b;
	MAreal c;
	MAreal d;
	MAint nroots;
	float roots[3];
} MAcubic;

struct sRGBtint {
	unsigned char rgb[3];
};

struct SAttractorParkedVehicle {
	Base m_base;
	Direction m_direction;
	
	SAttractorParkedVehicle& operator=();
	SAttractorParkedVehicle();
	SAttractorParkedVehicle();
	MAv4 GetPosition();
	EAttractorType GetType();
	EAttractorSubType GetSubType();
	MAv4 GetDirection();
};

enum eVPropID {
	eVPropVersion = 1,
	eVPropTerminator = -1431633921,
	eVPropIDField = -1431699456,
	eVProp_first = 0,
	eVProp_mass = 0,
	eVProp_sus_force = 1,
	eVProp_sus_damp = 2,
	eVProp_max_sus_compression = 3,
	eVProp_susnorm = 4,
	eVProp_susinit = 5,
	eVProp_friction_K0 = 6,
	eVProp_friction_K1 = 7,
	eVProp_friction_K2 = 8,
	eVProp_Flfriction = 9,
	eVProp_friction_base = 10,
	eVProp_ffast = 11,
	eVProp_rfast = 12,
	eVProp_rolling_friction = 13,
	eVProp_angular_damping = 14,
	eVProp_MOI_x = 15,
	eVProp_MOI_y = 16,
	eVProp_MOI_z = 17,
	eVProp_thrust_fwd = 18,
	eVProp_thrust_rvs = 19,
	eVProp_thrust_spn = 20,
	eVProp_wheelspin_thresh = 21,
	eVProp_reverse_thresh = 22,
	eVProp_reverse_scale = 23,
	eVProp_footbrake_unlock = 24,
	eVProp_rideheight = 25,
	eVProp_MOIscale = 26,
	eVProp_Rlfriction = 27,
	eVProp_MOIscale2 = 28,
	eVProp_bAllowAutoBrake = 29,
	eVProp_COGh = 30,
	eVProp_COMoffset_y = 31,
	eVProp_COMoffset_z = 32,
	eVProp_PrAxisRotate_x = 33,
	eVProp_PrAxisRotate_y = 34,
	eVProp_PrAxisRotate_z = 35,
	eVProp_Toughness = 36,
	eVProp_Fragility = 37,
	eVProp_FrontCrumpleLength = 38,
	eVProp_RearCrumpleLength = 39,
	eVProp_Rpm0 = 40,
	eVProp_Rpm1 = 41,
	eVProp_Rpm2 = 42,
	eVProp_ImpulseScale = 43,
	eVProp_RevUp = 44,
	eVProp_RevUp2 = 45,
	eVProp_RevDown = 46,
	eVProp_RevDown2 = 47,
	eVProp_Ratio0 = 48,
	eVProp_Ratio1 = 49,
	eVProp_Ratio2 = 50,
	eVProp_Ratio3 = 51,
	eVProp_Ratio4 = 52,
	eVProp_Ratio5 = 53,
	eVProp_Ratio6 = 54,
	eVProp_BikeCrashLat = 55,
	eVProp_BikeCrashNorm = 56,
	eVProp_ASCH_LF = 57,
	eVProp_ASCH_FS = 58,
	eVProp_HandbrakeSpin = 59,
	eVProp_EngineHeat = 60,
	eVProp_EngineCool = 61,
	eVProp_BoatOnThrottleFlickReduce = 62,
	eVProp_BoatOffThrottleFlickReduce = 63,
	eVProp_BoatPlaneSpeed0 = 64,
	eVProp_BoatPlaneSpeed1 = 65,
	eVProp_BoatPlaneSpeed2 = 66,
	eVProp_Height = 67,
	eVProp_Width = 68,
	eVProp_Length = 69,
	eVProp_LatGrip = 70,
	eVProp_LatGripClip = 71,
	eVProp_FrontBrake = 72,
	eVProp_RearBrake = 73,
	eVProp_FullSteerSpeed = 74,
	eVProp_SteerTwist = 75,
	eVProp_WheelieSteerFactor = 76,
	eVProp_BrakeBetterSteering = 77,
	eVProp_HandRearLat = 78,
	eVProp_HandLatFrontMax = 79,
	eVProp_HandLatFrontMin = 80,
	eVProp_HandStop = 81,
	eVProp_HandFreeStop = 82,
	eVProp_HandDampYawMax = 83,
	eVProp_HandDampYawMin = 84,
	eVProp_HandDampYawRate = 85,
	eVProp_BurnOutSpeed = 86,
	eVProp_BurnOutFullLeanSpeed = 87,
	eVProp_BurnOutDampYaw = 88,
	eVProp_BurnOutRearLat = 89,
	eVProp_BurnOutSteerLongFactor = 90,
	eVProp_BurnOutNoSteerDampYaw = 91,
	eVProp_BurnOutCounterSteerDampYaw = 92,
	eVProp_DonutTwist = 93,
	eVProp_DonutLong = 94,
	eVProp_ReverseImpulse = 95,
	eVProp_RollingResistance = 96,
	eVProp_WindResistance = 97,
	eVProp_WeightTransfer = 98,
	eVProp_WheelieAccClip = 99,
	eVProp_WheelieTwist = 100,
	eVProp_WheelieHeight = 101,
	eVProp_WheelieBalance = 102,
	eVProp_WheelieStop = 103,
	eVProp_StoppieTwist = 104,
	eVProp_StoppieAccClip = 105,
	eVProp_StoppieSpeed = 106,
	eVProp_StoppieBalance = 107,
	eVProp_LeanAngle = 108,
	eVProp_LeanLess = 109,
	eVProp_LeanWheelieFactor = 110,
	eVProp_FullLeanSpeed = 111,
	eVProp_LeanTwist = 112,
	eVProp_MaxLeanDiffInitial = 113,
	eVProp_LeanDiffRate = 114,
	eVProp_MaxLeanDiffMax = 115,
	eVProp_PowerSlideThreshold = 116,
	eVProp_PowerSlideLeanFactor = 117,
	eVProp_PowerSlideLatFront = 118,
	eVProp_PowerSlideLatRear = 119,
	eVProp_DampPitch = 120,
	eVProp_DampRoll = 121,
	eVProp_DampYaw = 122,
	eVProp_DampYawRate = 123,
	eVProp_YawClip = 124,
	eVProp_DampAngVelInAir = 125,
	eVProp_DampAngVelCrash = 126,
	eVProp_DampLinearVelInAir = 127,
	eVProp_BikeCrashLong = 128,
	eVProp_RegainGripRate = 129,
	eVProp_InAirOnGround = 130,
	eVProp_BikeSpare1 = 131,
	eVProp_BikeSpare2 = 132,
	eVProp_BikeSpare3 = 133,
	eVProp_BikeSpare4 = 134,
	eVProp_LowSpeedWheelAngDiv = 135,
	eVProp_HighSpeedWheelAngDiv = 136,
	eVProp_SpeedWheelAng = 137,
	eVProp_ShockTransmission = 138,
	eVProp_Softness = 139,
	eVProp_LandGravity = 140,
	eVProp_AirGravity = 141,
	eVProp_Colour1RGBA = 142,
	eVProp_Colour2RGBA = 143,
	eVProp_Colour3RGBA = 144,
	eVProp_Colour4RGBA = 145,
	eVProp_Colour5RGBA = 146,
	eVProp_Colour6RGBA = 147,
	eVProp_Colour7RGBA = 148,
	eVProp_Colour8RGBA = 149,
	eVProp_Colour9RGBA = 150,
	eVProp_Colour10RGBA = 151,
	eVProp_Colour11RGBA = 152,
	eVProp_Colour12RGBA = 153,
	eVProp_Colour13RGBA = 154,
	eVProp_Colour14RGBA = 155,
	eVProp_Colour15RGBA = 156,
	eVProp_Colour16RGBA = 157,
	eVProp_FrontWheelCrumpleLength = 158,
	eVProp_RearWheelCrumpleLength = 159,
	eVProp_TopSpeed = 160,
	eVProp_WBlur1 = 161,
	eVProp_WBlur2 = 162,
	eVProp_WBlur3 = 163,
	eVProp_CivChance = 164,
	eVProp_EngineDamageWeight = 165,
	eVProp_AggressiveBrakingPressure = 166,
	eVProp_BoatBuoyancy = 167,
	eVProp_BoatBuoyancyDamp = 168,
	eVProp_BoatForwardThrust = 169,
	eVProp_BoatReverseThrust = 170,
	eVProp_BoatHullRadius = 171,
	eVProp_BoatWaveScale = 172,
	eVProp_BoatMaxSteerAngle = 173,
	eVProp_BoatLeanAngle = 174,
	eVProp_BoatLeanTwist = 175,
	eVProp_BoatDampPitch = 176,
	eVProp_BoatDampYaw = 177,
	eVProp_BoatDampYawHuge = 178,
	eVProp_BoatDampRoll = 179,
	eVProp_BoatDampUpVel = 180,
	eVProp_BoatDampForwardVel = 181,
	eVProp_BoatDampReverseVel = 182,
	eVProp_BoatDampLateralVel = 183,
	eVProp_ChangeDownFactor = 184,
	eVProp_KickDownFactor = 185,
	eVProp_BlipFactor = 186,
	eVProp_ReverseTopSpeed = 187,
	eVProp_SusDrawClamp = 188,
	eVProp_WheelSoft = 189,
	eVProp_SteerAngle = 190,
	eVProp_SirenColour1RGBA = 191,
	eVProp_SirenColour2RGBA = 192,
	eVProp_SirenColour3RGBA = 193,
	eVProp_SirenColour4RGBA = 194,
	eVProp_VehicleAutobrakesButDoesNotSteer = 195,
	eVProp_VehicleDoesNotCrumple = 196,
	eVProp_VehicleCannotDisintegrate = 197,
	eVProp_VehicleChassisDoesNotBreak = 198,
	eVProp_VehicleSwapsMainColShapes = 199,
	eVProp_VehicleWheelTransformsParentAssumedIdentity = 200,
	eVProp_VehicleIsACop = 201,
	eVProp_VehicleCannotBurnout = 202,
	eVProp_VehicleCanHave3DCollisionDebris = 203,
	eVProp_VehicleWheelsCanDetachFromImpacts = 204,
	eVProp_VehicleBreaksDownWhenWheelLost = 205,
	eVProp_VehicleCanGoCritical = 206,
	eVProp_VehicleHasWallcrawlingProblems = 207,
	eVProp_VehicleBulletproofness = 208,
	eVProp_VehicleShouldAlwaysHaveFullCollision = 209,
	eVProp_VehicleNeverParks = 210,
	eVProp_VehicleIsJitteryInsomniac = 211,
	eVProp_VehicleHasBizarreUndergroundWheelProblem = 212,
	eVProp_VehicleOverloadsBurnoutControl = 213,
	eVProp_VehicleBadlyDesignedForShootingBodgeRadius = 214,
	eVProp_VehicleHasAPickupGateBoot = 215,
	eVProp_VehicleLampsAreHighlyMorphSensitive = 216,
	eVProp_VehicleBBoxMayBeFromTheWrongCollisionShape = 217,
	eVProp_VehicleHas2in1SirenLights = 218,
	eVProp_VehicleWheelsAreUndetachable = 219,
	eVProp_VehicleIsUnhookableTrailer = 220,
	eVProp_BrakingFactor = 221,
	eVProp_AutobrakeScaler = 222,
	eVProp_sus_forceR = 223,
	eVProp_sus_dampR = 224,
	eVProp_rideheightR = 225,
	eVProp_BrakingBias = 226,
	eVProp_LOD1switchPS2 = 227,
	eVProp_LOD2switchPS2 = 228,
	eVProp_LOD3switchPS2 = 229,
	eVProp_LOD4switchPS2 = 230,
	eVProp_LOD1switchXB = 231,
	eVProp_LOD2switchXB = 232,
	eVProp_LOD3switchXB = 233,
	eVProp_LOD4switchXB = 234,
	eVProp_LOD1switchPC = 235,
	eVProp_LOD2switchPC = 236,
	eVProp_LOD3switchPC = 237,
	eVProp_LOD4switchPC = 238,
	eVProp_AggressiveBrakingAllowed = 239,
	eVProp_PerformancePartsAvailable = 240,
	eVProp_PaintOptionsAvailable = 241,
	eVProp_ModelOptionsAvailable = 242,
	eVProp_MiscOptionsAvailable = 243,
	eVProp_AutobrakeActivate = 244,
	eVProp_WSDecayStartSpeed = 245,
	eVProp_WSDecayEndSpeed = 246,
	eVProp_WSeffect = 247,
	eVProp_ChaseCamOffsetX = 248,
	eVProp_ChaseCamOffsetY = 249,
	eVProp_ChaseCamOffsetZ = 250,
	eVProp_GarageCamHeading = 251,
	eVProp_GarageCamElevation = 252,
	eVProp_GarageCamZoom = 253,
	eVProp_Level1Damage = 254,
	eVProp_Level2Damage = 255,
	eVProp_Level3Damage = 256,
	eVProp_L1DmgThrust = 257,
	eVProp_L2DmgThrust = 258,
	eVProp_L3DmgThrust = 259,
	eVProp_L1DmgPull = 260,
	eVProp_L2DmgPull = 261,
	eVProp_L3DmgPull = 262,
	eVProp_SpinThrustScale = 263,
	eVProp_SpinThrustSR = 264,
	eVProp_CorneringDragReduce = 265,
	eVProp_CorneringSteerAssist = 266,
	eVProp_VehicleHasSirenLights = 267,
	eVProp_VehicleHasSirenSounds = 268,
	eVProp_GarageCamOffsetY = 269,
	eVProp_LinkedThrustMultiply = 270,
	eVProp_PerformancePartsFitted = 271,
	eVProp_ModelOptionsFitted = 272,
	eVProp_MiscOptionsFitted = 273,
	eVProp_SteerSensitivitySteepness = 274,
	eVProp_Gear0 = 275,
	eVProp_Gear1 = 276,
	eVProp_Gear2 = 277,
	eVProp_Gear3 = 278,
	eVProp_Gear4 = 279,
	eVProp_Gear5 = 280,
	eVProp_Gear6 = 281,
	eVProp_NumGears = 282,
	eVProp_HandlingPerformanceRating = 283,
	eVProp_SpeedPerformanceRating = 284,
	eVProp_AccelPerformanceRating = 285,
	eVProp_SirenSpeed = 286,
	eVProp_SirenSize1 = 287,
	eVProp_SirenSize2 = 288,
	eVProp_SirenSize3 = 289,
	eVProp_Siren3Bright = 290,
	eVProp_ExhaustSize = 291,
	eVProp_SusDrawMinClamp = 292,
	eNumTweakVals = 293,
	eVProp_last = 292,
	eVPropID_WSDecayStartSpeed = 245,
	eVPropID_WSDecayEndSpeed = 246,
	eVPropID_WSeffect = 247,
	eVProp_max_wheel_friction = 9,
	eVProp_CrashThreshold = 128
};

enum EAddWipe {
	EAddWipe_Replace = 0,
	EAddWipe_Add = 1
};

enum eGarageOptionFlags {
	eGOF_BullBar = 1,
	eGOF_BulletproofGlass = 2,
	eGOF_TintedGlass = 4,
	eGOF_BulletproofTyres = 8,
	eGOF_PerformanceSprings = 1,
	eGOF_PerformanceDampers = 2,
	eGOF_PerformanceRideHeight = 4,
	eGOF_PerformanceBrakes = 8,
	eGOF_PerformanceEngine1 = 16,
	eGOF_PerformanceEngine2 = 32,
	eGOF_PerformanceEngine3 = 64,
	eGOF_PerformanceNitroKit = 128,
	eGOF_PerformanceNitroSmall = 256,
	eGOF_PerformanceNitroMed = 512,
	eGOF_PerformanceNitroLarge = 1024,
	eGOF_PerformanceVentedBonnet = 2048,
	eGOF_PerformanceSkirts = 4096,
	eGOF_PerformanceFSpoiler = 8192,
	eGOF_PerformanceRSpoiler = 16384,
	eGOF_ResprayBase = 1,
	eGOF_PaintJob1 = 2,
	eGOF_PaintJob2 = 4,
	eGOF_PaintJob3 = 8,
	eGOF_PaintJob4 = 16,
	eGOF_BonnetRespray = 32,
	eGOF_FrontSpoilerRespray = 64,
	eGOF_RearSpoilerRespray = 128,
	eGOF_FrontBumperRespray = 256,
	eGOF_RearBumperRespray = 512,
	eGOF_SideSkirtsRespray = 1024,
	eGOF_WheelsRespray = 2048,
	eGOF_Bonnet1 = 1,
	eGOF_Bonnet2 = 2,
	eGOF_Bonnet3 = 4,
	eGOF_FrontSpoiler1 = 8,
	eGOF_FrontSpoiler2 = 16,
	eGOF_FrontSpoiler3 = 32,
	eGOF_RearSpoiler1 = 64,
	eGOF_RearSpoiler2 = 128,
	eGOF_RearSpoiler3 = 256,
	eGOF_FrontBumper1 = 512,
	eGOF_FrontBumper2 = 1024,
	eGOF_FrontBumper3 = 2048,
	eGOF_RearBumper1 = 4096,
	eGOF_RearBumper2 = 8192,
	eGOF_RearBumper3 = 16384,
	eGOF_SideSkirts1 = 32768,
	eGOF_SideSkirts2 = 65536,
	eGOF_SideSkirts3 = 131072,
	eGOF_Wheels1 = 262144,
	eGOF_Wheels2 = 524288,
	eGOF_Wheels3 = 1048576,
	eGOF_Wheels4 = 2097152,
	eGOF_Wheels5 = 4194304,
	eGOF_Wheels6 = 8388608,
	eGOF_RoofOption = 16777216,
	eGOF_HighestBitUsed = 25
};

extern bool fromveditwipe::bPendingGameRunning;
extern bool g_bMenuSFXDrawOverride;
extern uint garage_store::MVgarageslot;
extern int garage_store::SSgarageslot;
extern cVehicleProperties *garage_store::pModBaseVO3;
extern tVehicleModelUID garage_store::lastout;
extern bool garage_store::bTutorial;
extern bool garage_store::bFreeOfCharge;
extern bool garage_store::bBypassCharacterDraw;
extern bool garage_store::bDontPlayAcceptSound;
extern bool garage_store::bInGarageMode;
extern bool garage_store::bentryvehicleexit;
extern bool garage_store::bTTA;
extern int g_nPriceTag[35];
extern bool g_bEngStage2Swap;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type CGameState_VEdit::IInformOnDeletion virtual table[4];
extern __vtbl_ptr_type CGameState_VEdit::IUserCommand virtual table[4];
extern __vtbl_ptr_type CGameState_VEdit virtual table[9];
extern __vtbl_ptr_type attractor::ArrayInserterNearest<SAttractorParkedVehicle> virtual table[4];
extern __vtbl_ptr_type cGarageCamera virtual table[6];
extern __vtbl_ptr_type wipe::fade_from_vedit virtual table[5];
extern __vtbl_ptr_type wipe::fade_from_colour virtual table[5];
extern __vtbl_ptr_type attractor::AccessorObject<attractor::pred::AlwaysTrue> virtual table[3];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CAutoPtr<IVehicle,int> garage_store::piModVehicle;
extern cVehicleProperties garage_store::modprops;
extern cCatchModVehicleDeletion garage_store::shortstop;
extern CSingleton<CGameState_VEdit,EStateType_VEdit,ECageType_End> state_gameVEdit;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern size_t boost::mpl::size_t<8>::value;
extern __vtbl_ptr_type garage_store::cCatchModVehicleDeletion virtual table[4];

void D4SafeDeleteSomebodyElsesVehicle(CAutoPtr<IVehicle,int> piVehicle);
void ParkVehicle(CAutoPtr<IVehicle,int> piVehicle);
void garage_store::SaveModVehicleFelonyToSlot();
void garage_store::RestoreModVehicleFelonyFromSlot();
void garage_store::SetCurrentModCar(CAutoPtr<IVehicle,int> piVehicle, uint gslot, bool saving);
void garage_store::RefreshModVehicle();
void garage_store::SeverModVehicleConnectionToProfile();
int32 garage_store::HowManyVehiclesPlayerCollected();
void garage_store::SetRestoredSoftSavedVehicle(CAutoPtr<IVehicle,int> piVehicle);
bool SetupJumpToGarage();
void DisappearDriverAndPassengers(CAutoPtr<IVehicle,int> piVehicle, bool disappear);
bool ModVehicleHasPart(eVPropID group, eGarageOptionFlags option);
bool CarDoesNotHaveOption(eVPropID group, eGarageOptionFlags option);
bool PartsIsFactoryFitted(eVPropID group, eGarageOptionFlags option);
EPartsAvailability GetPartsAvailability(eVPropID group, eGarageOptionFlags option);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical1>(SCreatePhysical1 &create_parameters, TPhysical &container, Physical **fragment);
bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical2>(SCreatePhysical2 &create_parameters, TPhysical &container, Physical **fragment);
bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical3>(SCreatePhysical3 &create_parameters, TPhysical &container, Physical **fragment);
bool bool FragmentManager::CreateFragmentImpl<fragment::NonPhysical, fuz::fixed_list<fragment::NonPhysical, 60, ri::fuz_container_failure_policy>, fragment::SCreateNonPhysical>(SCreateNonPhysical &create_parameters, TNonPhysical &container, NonPhysical **fragment);
fixed_list_node_pointers* fuz::fixed_node_allocator<fragment::StaticNonPhysical, 20, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(StaticNonPhysical &val);
bool bool FragmentManager::CreateFragmentImpl<fragment::StaticNonPhysical, fuz::fixed_list<fragment::StaticNonPhysical, 20, ri::fuz_container_failure_policy>, fragment::SCreateStaticNonPhysical>(SCreateStaticNonPhysical &create_parameters, TStaticNonPhysical &container, StaticNonPhysical **fragment);
fixed_list_node_pointers* fuz::fixed_node_allocator<fragment::VehiclePanel, 20, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(VehiclePanel &val);
bool bool FragmentManager::CreateFragmentImpl<fragment::VehiclePanel, fuz::fixed_list<fragment::VehiclePanel, 20, ri::fuz_container_failure_policy>, fragment::SCreateVehiclePanel1>(SCreateVehiclePanel1 &create_parameters, TVehiclePanel &container, VehiclePanel **fragment);
void fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy>::push_front(Grenade &val);
bool bool FragmentManager::CreateFragmentImpl<fragment::Grenade, fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy>, fragment::SCreateGrenade>(SCreateGrenade &create_parameters, TGrenade &container, Grenade **fragment);
void fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy>::push_front(Flash &val);
bool bool FragmentManager::CreateFragmentImpl<fragment::Flash, fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy>, fragment::SCreateFlash>(SCreateFlash &create_parameters, TFlash &container, Flash **fragment);
void fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy>::push_front(Rocket &val);
bool bool FragmentManager::CreateFragmentImpl<fragment::Rocket, fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy>, fragment::SCreateRocket>(SCreateRocket &create_parameters, TRocket &container, Rocket **fragment);
void void FragmentManager::RemoveFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy> >(Physical *frag, TPhysical &container);
void void FragmentManager::RemoveFragmentImpl<fragment::NonPhysical, fuz::fixed_list<fragment::NonPhysical, 60, ri::fuz_container_failure_policy> >(NonPhysical *frag, TNonPhysical &container);
void void FragmentManager::RemoveFragmentImpl<fragment::StaticNonPhysical, fuz::fixed_list<fragment::StaticNonPhysical, 20, ri::fuz_container_failure_policy> >(StaticNonPhysical *frag, TStaticNonPhysical &container);
void void FragmentManager::RemoveFragmentImpl<fragment::VehiclePanel, fuz::fixed_list<fragment::VehiclePanel, 20, ri::fuz_container_failure_policy> >(VehiclePanel *frag, TVehiclePanel &container);
void void FragmentManager::RemoveFragmentImpl<fragment::Grenade, fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy> >(Grenade *frag, TGrenade &container);
void void FragmentManager::RemoveFragmentImpl<fragment::Flash, fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy> >(Flash *frag, TFlash &container);
void void FragmentManager::RemoveFragmentImpl<fragment::Rocket, fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy> >(Rocket *frag, TRocket &container);
fade_from_colour* hamster::CManualPtrImpl::ptr<wipe::fade_from_colour>::type CWipeManager::AddWipe<wipe::fade_from_colour>(fade_from_colour &val, EAddWipe eAddType, bool bSpeedDependent);
fade_from_vedit* hamster::CManualPtrImpl::ptr<wipe::fade_from_vedit>::type CWipeManager::AddWipe<wipe::fade_from_vedit>(fade_from_vedit &val, EAddWipe eAddType, bool bSpeedDependent);
void void __make_heap<SAttractorParkedVehicle **, attractor::InserterNearestPred<SAttractorParkedVehicle>, SAttractorParkedVehicle *, int>(SAttractorParkedVehicle **__first, SAttractorParkedVehicle **__last, InserterNearestPred<SAttractorParkedVehicle> __comp);
void void __pop_heap_aux<SAttractorParkedVehicle **, SAttractorParkedVehicle *, attractor::InserterNearestPred<SAttractorParkedVehicle> >(SAttractorParkedVehicle **__first, SAttractorParkedVehicle **__last, InserterNearestPred<SAttractorParkedVehicle> __comp);
void void __partial_sort<SAttractorParkedVehicle **, SAttractorParkedVehicle *, attractor::InserterNearestPred<SAttractorParkedVehicle> >(SAttractorParkedVehicle **__first, SAttractorParkedVehicle **__middle, SAttractorParkedVehicle **__last, InserterNearestPred<SAttractorParkedVehicle> __comp);
void void __introsort_loop<SAttractorParkedVehicle **, SAttractorParkedVehicle *, int, attractor::InserterNearestPred<SAttractorParkedVehicle> >(SAttractorParkedVehicle **__first, SAttractorParkedVehicle **__last, int __depth_limit, InserterNearestPred<SAttractorParkedVehicle> __comp);
void void __final_insertion_sort<SAttractorParkedVehicle **, attractor::InserterNearestPred<SAttractorParkedVehicle> >(SAttractorParkedVehicle **__first, SAttractorParkedVehicle **__last, InserterNearestPred<SAttractorParkedVehicle> __comp);
SAttractorParkedVehicle** SAttractorParkedVehicle ** __lower_bound<SAttractorParkedVehicle **, float, attractor::InserterNearestPred<SAttractorParkedVehicle>, int>(SAttractorParkedVehicle **__first, SAttractorParkedVehicle **__last, float &__val, InserterNearestPred<SAttractorParkedVehicle> __comp);
MAint maSolveCubic(MAcubic *eqn);
void wipe::fade_from_colour::~fade_from_colour(int __in_chrg);
void wipe::fade_from_vedit::~fade_from_vedit(int __in_chrg);
void cGarageCamera::~cGarageCamera(int __in_chrg);
bool MenuSFXDrawOverride();
void attractor::ArrayInserterNearest<SAttractorParkedVehicle>::~ArrayInserterNearest(int __in_chrg);
bool garage_store::InGarageMode();
void garage_store::SaveModVehicleDamage();
bool garage_store::IsEntryVehicle();
void garage_store::SetEntryVehicleFlag(bool b);
bool garage_store::TestTrackActive();
void garage_store::SetTestTrackActive(bool b);
void garage_store::SetTutorial(bool b);
void garage_store::SetFreeOfCharge(bool b);
bool garage_store::IsTutorial();
bool garage_store::IsFreeOfCharge();
void garage_store::UnlockAllVehiclesInGarage();
void garage_store::SetSoftSavedVehicle(CAutoPtr<IVehicle,int> piSSV);
void CGameState_VEdit::~CGameState_VEdit(int __in_chrg);
void DisappearPhysicalPanels(CAutoPtr<IVehicle,int> piVehicle, bool disappear);
bool IsARigCab(tVehicleModelUID type);
void SetGarageMenuOptionEnable(eVPropID group, eGarageOptionFlags option, CAutoPtr<IGameMenuLink_Actions,int> piLink);
bool StringEqualsInsensitive(char *str1, char *str2);
bool DoesVehicleHavePoppedTyre(CAutoPtr<IVehicle,int> piVehicle);
void attractor::AccessorObject<attractor::pred::AlwaysTrue>::AddResult(Base &attractor, float distSq);
creator_function_return_type hamster::CHamsterObjectCreator<CGameState_VEdit, IState>::Create();
void garage_store::cCatchModVehicleDeletion::~cCatchModVehicleDeletion(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_GameState_gamestate_vedit.cpphGaaaa();

#endif // PROJECTS_DRIVER4_GAMESTATE_GAMESTATE_VEDIT_H
