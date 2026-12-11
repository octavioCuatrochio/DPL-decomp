// STATUS: NOT STARTED

#ifndef PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_CAR_HANDLING_H
#define PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_CAR_HANDLING_H

struct sPhysicsObjectVelocityCreationState {
	uint8 version;
	uint8 size;
	float velocity[4];
	float angvel[4];
	
	sPhysicsObjectVelocityCreationState& operator=();
	sPhysicsObjectVelocityCreationState();
	sPhysicsObjectVelocityCreationState();
	void Get();
	void Set(PHobject *pObj);
};

enum ePhysicsMaterials {
	pmDefault = 0,
	pmConcrete = 1,
	pmSand = 2,
	pmGrass = 3,
	pmMud = 4,
	pmTarmac = 5,
	pmWood = 6,
	pmGravel = 7,
	pmRock = 8,
	pmCar = 9,
	pmTyre = 10,
	pmCorrugated_Metal = 11,
	pmCarpet = 12,
	pmChainlink_Fence = 13,
	pmMetal = 14,
	pmPlastic = 15,
	pmBrick = 16,
	pmWater = 17,
	pmGlass = 18,
	pmGrenade = 19,
	pmCardboard = 20,
	pmCobbles = 21,
	pmCarRough = 22,
	pmCarPanel = 23,
	pmArmsCrate = 24,
	pmEdgeOfSea = 25,
	pmCarDead = 26,
	pmLaGuardia_Grass = 27,
	pmLaGuardia_Sand = 28,
	pmKearny_Track = 29,
	pmLaGuardia_Curb = 30,
	pmRailtrack = 31,
	pmBike = 32,
	pmDefault_moveable = 33,
	pmConcrete_moveable = 34,
	pmSand_moveable = 35,
	pmGrass_moveable = 36,
	pmMud_moveable = 37,
	pmTarmac_moveable = 38,
	pmWood_moveable = 39,
	pmGravel_moveable = 40,
	pmRock_moveable = 41,
	pmCar_moveable = 42,
	pmTyre_moveable = 43,
	pmCorrugated_Metal_moveable = 44,
	pmCarpet_moveable = 45,
	pmChainlink_Fence_moveable = 46,
	pmMetal_moveable = 47,
	pmPlastic_moveable = 48,
	pmBrick_moveable = 49,
	pmWater_moveable = 50,
	pmGlass_moveable = 51,
	pmGrenade_moveable = 52,
	pmCardboard_moveable = 53,
	pmCobbles_moveable = 54,
	pmCarRough_moveable = 55,
	pmCarPanel_moveable = 56,
	pmArmsCrate_moveable = 57,
	pmEdgeOfSea_moveable = 58,
	pmCarDead_moveable = 59,
	pmLaGuardia_Grass_moveable = 60,
	pmLaGuardia_Sand_moveable = 61,
	pmKearny_Track_moveable = 62,
	pmLaGuardia_Curb_moveable = 63,
	pmRailtrack_moveable = 64,
	pmBike_moveable = 65,
	pmNUMBER_OF_PHYSICS_MATERIALS = 66
};

extern float debug_lf;
extern float debug_wa;
extern float debug_ab;
extern bool g_bNewSlippy;
extern struct {
	float maxdef;
	float relaxation;
	float relaxation2;
	float K;
} RubberParameters;
extern float g_FakeBumpyScale;
extern float ghaWetness;
extern MAreal ghaBrakeLock;
extern PHengine *&g_pEngine;
extern int doneonce;
extern PHobject *g_pCar;
extern float gHackDisplayAutobrake;
extern MAv3 g_DebugForceVector;
extern PHLineCollisionParameters stuff[12];
extern PHLineCollisionResult result[12];
extern int g_iNextWheel;
extern int g_wiNextWheel;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

MAv3 normalOr0(MAv3 src);
float GetFakeBumpinessForSurface(int32 material, MAv4ref where);
void FindSurfaceSetup(CAR_DATA_D3P *cp, MAv3 *nearPoint, float length);
void FindSurfaceResult(CAR_DATA_D3P *cp, MAv3 *nearPoint, MAv3 *surfaceNormal, MAv3 *surfacePoint, PHobject **phitobj, int32 *surfaceType, float &waterIntercept);
void FindSurfaceGuessResult(CAR_DATA_D3P *cp, MAv3 *nearPoint, MAv3 *surfaceNormal, MAv3 *surfacePoint, PHobject **phitobj, int32 *surfaceType, HAwheel *pwheel);
void FindSurfaceFakeResult(CAR_DATA_D3P *cp, MAv3 *nearPoint, MAv3 *surfaceNormal, MAv3 *surfacePoint, PHobject **phitobj, int32 *surfaceType, float *pCompressions, MAv4 *pNormals, int *pMaterials);
bool haInitCar(CAR_DATA_D3P *cp, CAutoPtr<const IVehicleSpecification,int> pSpec, sPhysicsObjectPositionCreationState &PPdata, sPhysicsObjectVelocityCreationState &VPdata, PHcollisionModel *pColModel, PHengine *pEngine);
void haAddTyreForces(CAR_DATA_D3P *cp, cVehicleProperties *pParams, CAutoPtr<const IVehicleSpecification,int> piSpec, CAutoPtr<const IVehicle,int> piVehicle, bool bDPWS, bool bCheatWheelTest, float *pUseTheseCompressions, MAv4 *pUseTheseNormals, int *pUseTheseMaterials);
void haNoseDown(CAR_DATA_D3P *cp);
float GetRestSuspensionCompression(cVehicleProperties *pParams);
void haSetWetness(float f);
float haGetWetness();
void FindSurfaceInit();
void FindSurfaceSkipWheel();
void FindSurface(CAR_DATA_D3P *cp);
MAm4* haCarMatrix(CAR_DATA_D3P *cp);
float haJounce(CAR_DATA_D3P *cp, int32 i);
int haSteer(CAR_DATA_D3P *cp);
float haSpeed(CAR_DATA_D3P *cp);
MAreal haHeading(CAR_DATA_D3P *cp);
PHobject* haPhysObj(CAR_DATA_D3P *cp);
MAv3 GET_WHEEL_RAYCAST_POS_CARSPACE(CAutoPtr<const IVehicle,int> piVehicle, int32 i);
void GET_WHEEL_RAYCAST_POS_WORLDSPACE(int32 i, CAutoPtr<const IVehicle,int> piVehicle, CAR_DATA_D3P *cp, MAv3 &vout);
bool WHEEL_IS_PRESENT(HAwheel *pwheel);
bool WHEEL_IS_PRESENT_AND_ATTACHED(HAwheel *pwheel);
bool WHEEL_APPLIES_FORCE(HAwheel **ppwheel, int i);
bool SurfaceIsTeflonImmune(ePhysicsMaterials matt);
float GetSandTrapFactor(ePhysicsMaterials matt);
float GETFORCEPERDRIVINGWHEEL(CAR_DATA_D3P *cp);
float GetSpeedAndFrictionScaleAndFrictionScaleTimesFrictionBase(MAv3 &LV, float &FS, float &FSxFB, cVehicleProperties *pParams, float fwc);
void _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Simulation_Car_handling.cppLKaaaa();

#endif // PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_CAR_HANDLING_H
