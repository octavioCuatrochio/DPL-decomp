// STATUS: NOT STARTED

#include "handling.h"

struct Randy {
	uint32 idum;
	uint32 jflone;
	uint32 jflmsk;
	
	Randy& operator=();
	Randy();
	Randy();
	void Reset();
	void Seed();
	MAreal maRand();
};

float debug_lf = 0.f;
float debug_wa = 0.f;
float debug_ab = 0.f;
bool g_bNewSlippy = false;

struct {
	float maxdef;
	float relaxation;
	float relaxation2;
	float K;
} RubberParameters = {
	/* .maxdef = */ 0.03f,
	/* .relaxation = */ 8.f,
	/* .relaxation2 = */ 28.f,
	/* .K = */ 25.f
};

float g_FakeBumpyScale = 1.f;
float ghaWetness = 0.f;
MAreal ghaBrakeLock = 0.5f;
PHengine *&g_pEngine = g_physics_engine;
int doneonce = 0;
PHobject *g_pCar = NULL;
float gHackDisplayAutobrake = 0.f;
MAv3 g_DebugForceVector;
PHLineCollisionParameters stuff[12];
PHLineCollisionResult result[12];
int g_iNextWheel;
int g_wiNextWheel;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

MAv3 normalOr0(MAv3 src) {
	MAv3 res;
	float ll;
	MAv3 *this;
	MAv3 dummy;
	MAreal dummy;
	float a;
	float b;
	float c;
	MAreal x;
	MAreal y;
	MAreal y;
	uint128_t t1;
	uint128_t t2;
}

float GetFakeBumpinessForSurface(int32 material, MAv4ref where) {
	int qx;
	int qz;
	int xcell;
	int zcell;
	Randy mcRand;
	float fX;
	float fZ;
	float tI1;
	float tI2;
	float sH;
	MAreal result;
	MAreal result;
	uint seed;
	MAreal resultReal;
	uint seed;
	MAreal resultReal;
	uint seed;
	MAreal resultReal;
	uint seed;
	MAreal resultReal;
	MAreal y;
}

void FindSurfaceSetup(CAR_DATA_D3P *cp, MAv3 *nearPoint, float length) {
	MAm4 *this;
	MAreal dummy;
}

void FindSurfaceResult(CAR_DATA_D3P *cp, MAv3 *nearPoint, MAv3 *surfaceNormal, MAv3 *surfacePoint, PHobject **phitobj, int32 *surfaceType, float &waterIntercept) {
	MAreal dist;
	MAreal wdist;
	MAreal dummy;
	MAv3 *this;
	MAreal dummy;
	MAv3 *this;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	MAv3 *this;
}

void FindSurfaceGuessResult(CAR_DATA_D3P *cp, MAv3 *nearPoint, MAv3 *surfaceNormal, MAv3 *surfacePoint, PHobject **phitobj, int32 *surfaceType, HAwheel *pwheel) {
	MAreal dummy;
	MAv3 *this;
	MAm4 *this;
	MAv3 *this;
	MAm4 *this;
	MAv3 *this;
	MAm4 *this;
	MAv3 dummy;
	MAreal result;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	MAv3 *this;
}

void FindSurfaceFakeResult(CAR_DATA_D3P *cp, MAv3 *nearPoint, MAv3 *surfaceNormal, MAv3 *surfacePoint, PHobject **phitobj, int32 *surfaceType, float *pCompressions, MAv4 *pNormals, int *pMaterials) {
	int *pMaterials;
	int wiNextWheel;
	MAreal dummy;
	MAv3 *this;
	MAv3 *this;
	MAv4 &rhs;
	MAreal dummy;
	MAv3 *this;
}

bool haInitCar(CAR_DATA_D3P *cp, CAutoPtr<const IVehicleSpecification,int> pSpec, sPhysicsObjectPositionCreationState &PPdata, sPhysicsObjectVelocityCreationState &VPdata, PHcollisionModel *pColModel, PHengine *pEngine) {
	MAv3 zero;
	int32 i;
	cVehicleProperties *pParams;
	MAv3 massTensor;
	SEngineAndGearBoxConfig gc;
	float maxForwardSpeed;
	float maxForwardSpeed2;
	uint128_t t1;
	uint128_t t2;
	MAv3 pos;
	MAq ori;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal w;
	MAreal w;
	MAreal z;
	MAreal y;
	MAreal x;
	long int dummy;
	sPhysicsObjectPositionCreationState *this;
	MAq Q;
	MAv3 P;
	MAreal z;
	MAreal y;
	MAreal x;
	MAreal x;
	MAreal y;
	MAreal z;
	uint128_t t2;
	uint128_t t1;
	MAreal w;
	MAreal z;
	MAreal y;
	MAreal x;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal w;
	long int dummy;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	uint128_t t1;
	uint128_t t2;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal dummy;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal result;
	MAv3 dummy;
	MAreal x;
	MAreal y;
}

void haAddTyreForces(CAR_DATA_D3P *cp, cVehicleProperties *pParams, CAutoPtr<const IVehicleSpecification,int> piSpec, CAutoPtr<const IVehicle,int> piVehicle, bool bDPWS, bool bCheatWheelTest, float *pUseTheseCompressions, MAv4 *pUseTheseNormals, int *pUseTheseMaterials) {
	bool counterSteering;
	MAv3 linearVelocity;
	MAv3 angularVelocity;
	int32 i;
	float frictionScale;
	float frictionScaleTimesFrictionBase;
	bool doPoolWaterTest;
	uint wheelOnGroundCount;
	MAv3 torquemada;
	uint128_t t1;
	uint128_t t2;
	float &FS;
	float &FSxFB;
	cVehicleProperties *pParams;
	MAreal speed;
	MAv3 dummy;
	MAreal result;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	float forwardVel;
	bool engineRunning;
	MAreal frontFS;
	MAreal rearFS;
	MAreal LVdotFacingDirection;
	MAreal LS;
	float topspeedlimiter;
	float lvslip;
	float lvslipadjustLF;
	float lvslipadjustFS;
	float flimfric;
	float rlimfric;
	float frontFStemp;
	uint numforcingwheelsattached;
	MAreal wallcrawloffset;
	MAv3 carY;
	MAreal bumpscale;
	MAreal sf;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	int windex;
	int windex;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal result;
	MAv3 dummy;
	MAm4 *this;
	MAreal s1;
	MAv3 dummy;
	MAreal result;
	MAreal y;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	MAreal x;
	MAreal cosine;
	MAreal cosine;
	MAreal fResult;
	MAreal cosine;
	MAreal fResult;
	cVehicleProperties *this;
	cVehicleProperties *this;
	float lvslipLF;
	float lvslipFS;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	HAwheel *pwheel;
	int i;
	cVehicleProperties *pParams;
	MAreal fsus;
	MAreal requiredImpulsePerFrame;
	MAreal requiredForce;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	HAwheel *pwheel;
	MAv3 wheelPos;
	HAwheel *pwheel;
	HAwheel *pwheel;
	int32 i;
	CAR_DATA_D3P *cp;
	int32 i;
	MAm4 *this;
	MAm4 *this;
	eWheelIndex i;
	MAreal dummy;
	MAv4 result;
	eWheelIndex i;
	MAreal dummy;
	cVehicleProperties *this;
	cVehicleProperties *this;
	CAR_DATA_D3P *cp;
	MAv4 temp;
	MAm4 *this;
	MAm4 *this;
	MAv3 result;
	HAwheel *pwheel;
	MAreal oldCompression;
	MAreal newCompression;
	MAv3 wheelPos;
	MAv3 surfacePoint;
	MAv3 normalDirection;
	MAv3 lateralDirection;
	MAreal friction_coef;
	MAreal wetness;
	PHobject *phitobj;
	float teflon;
	MAv3 susdir;
	HAwheel *pwheel;
	HAwheel *pwheel;
	float waterIntercept;
	MAm4 *this;
	eWheelIndex i;
	MAreal dummy;
	MAv4 result;
	eWheelIndex i;
	MAreal dummy;
	MAv4 wheelAxisDirection;
	MAm4 *this;
	MAm4 *this;
	int windex;
	int windex;
	float sn;
	float cs;
	float th;
	float crap;
	MAreal &sine2;
	MAreal in1;
	MAreal in2;
	long128 dummyVec;
	MAreal dummy;
	long128 vec1;
	MAreal &out3;
	long128 vec1;
	MAreal dummy;
	MAreal dummy;
	MAv4 forwards;
	MAreal result;
	MAreal result;
	MAreal dummy;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	ePhysicsMaterials matt;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal s;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAv3 dummy;
	MAreal result;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAv3 pointVel;
	MAv3 force;
	MAv3 rearLateralDirection;
	MAreal lateralForce;
	MAreal susForce;
	MAv3 pointVelN;
	float pointVelL;
	float latlimit;
	float fclutch;
	float drivingforce;
	float brakingforce;
	float rf;
	int i;
	MAm4 *this;
	MAreal result;
	MAv3 dummy;
	uint128_t t2;
	uint128_t t1;
	float result;
	int128_t vec1;
	MAreal dummy;
	float result;
	int128_t vec1;
	MAreal dummy;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAv3 *this;
	MAv3 dummy;
	MAreal result;
	MAreal x;
	MAm4 *this;
	MAv3 hop;
	MAv3 hov;
	MAv3 hoav;
	MAv3 dummy;
	MAreal result;
	MAv3 dummy;
	MAreal result;
	MAreal dummy;
	MAreal result;
	MAv3 dummy;
	MAreal x;
	MAreal s;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
	int windex;
	int windex;
	cVehicleProperties *pParams;
	MAreal speed;
	MAv3 dummy;
	MAreal result;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAv3 dummy;
	MAreal result;
	MAreal x;
	int windex;
	cVehicleProperties *this;
	cVehicleProperties *this;
	int windex;
	MAreal LVdotLFD;
	MAv3 dummy;
	MAreal s1;
	MAreal f;
	MAreal guess_longitudinal_traction;
	MAreal y;
	MAreal cosine;
	MAreal cosine;
	MAreal fResult;
	MAreal cosine;
	MAreal fResult;
	CAR_DATA_D3P *cp;
	cVehicleProperties *this;
	MAv3 dummy;
	MAreal result;
	int windex;
	int windex;
	MAreal hack;
	MAv3 dummy;
	MAreal result;
	MAreal s;
	MAreal dummy;
	int windex;
	int windex;
	MAreal s;
	MAreal dummy;
	MAreal s;
	MAreal dummy;
	ePhysicsMaterials matt;
	MAreal dummy;
	eVehicleControl pri;
	MAv3 dummy;
	MAreal result;
	MAreal dummy;
	cVehicleProperties *this;
	MAreal dummy;
	int i;
	float f;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal dummy;
	MAreal dummy;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAm4 *this;
	MAv3 dummy;
	MAreal result;
	MAreal s;
	MAreal dummy;
	MAreal s;
	MAreal s;
	MAreal dummy;
	int i;
	MAv3 dummy;
	MAreal result;
	MAreal dummy;
	MAreal s;
	MAreal s;
	MAreal dummy;
	MAv3 temp;
	MAreal s;
	MAreal dummy;
	MAv3 *this;
	MAv3 dummy;
	MAreal result;
	MAreal ratio;
	MAv3 dummy;
	MAreal result;
	float fForwardComponantOfVelocity;
	MAv3 m_rubberDeformation;
	MAv3 dummy;
	MAreal x;
	int windex;
	int windex;
	MAv3 velOfGroundRelativeToTyreSurface;
	float decay;
	MAm4 *this;
	MAm4 *this;
	MAreal x;
	MAv3 dummy;
	MAreal result;
	MAreal dummy;
	MAreal result;
	MAv3 dummy;
	MAreal result;
	MAv3 dummy;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	MAreal result;
	MAv3 dummy;
	MAreal dummy;
	MAv3 dummy;
	MAreal result;
	MAreal dummy;
	MAv3 dummy;
	MAreal result;
	MAreal dummy;
	MAreal dummy;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal dummy;
	MAreal s;
	MAreal carYdot;
	MAm4 *this;
	MAreal dummy;
	MAreal s;
	MAreal s;
	MAreal dummy;
	MAreal carYdot;
	MAm4 *this;
	MAreal a;
	MAreal s;
	MAreal s;
	MAreal dummy;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAv3 dummy;
	MAreal result;
	MAreal dummy;
	MAm4 *this;
	MAreal dummy;
	int i;
	MAv3 dummy;
	MAreal result;
	MAreal dummy;
	MAv3 hop;
	MAv3 reactforce;
	MAreal massdiff;
	MAv3 &rhs;
	MAreal dummy;
	MAv3 dummy;
	MAreal result;
	PHcollisionFrameInfo ffinfo;
	PHcollisionModel *pCol;
	MAm4 *this;
	MAreal dummy;
	MAm4 *this;
	MAm4 *this;
	uint128_t t1;
	uint128_t t2;
	MAint prims;
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
	MAm4 *this;
	MAv3 dummy;
	MAreal result;
	MAreal x;
	eVehicleControl pri;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal amt;
	eVehicleControl pri;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAv3 inertiaTensor;
	MAreal zd;
	float angularDamping;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal dummy;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAv3 dummy;
	MAreal result;
	MAreal dummy;
	MAreal s;
	MAreal dummy;
	MAv3 zero;
	float c;
	float d;
	uint128_t t1;
	uint128_t t2;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAv3 gravity;
	cVehicleProperties *this;
	cVehicleProperties *this;
	uint128_t t1;
	uint128_t t2;
	MAv3 TLV;
	MAv3 TLA;
	MAreal dummy;
	MAv3 dummy;
	MAreal result;
	MAv3 dummy;
	MAreal result;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal dummy;
}

void haNoseDown(CAR_DATA_D3P *cp) {
	float emmuch;
	float *where;
	float *massTensor;
	float deltaAV[3];
	MAv3 twist;
	MAv3 zero;
	eVehicleControl pri;
	eVehicleControl pri;
	MAv3 cav;
	MAreal dot;
	MAv3 dummy;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void sPhysicsObjectVelocityCreationState::Set(PHobject *pObj) {
	MAv3 V;
	MAv3 AV;
	MAm3 RoT;
	MAm3 Ro;
	MAm3 IT;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAv3 *this;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal col0_0;
	MAreal col1_1;
	MAreal col2_2;
	MAreal col2_2;
	MAreal col1_1;
	MAreal col0_0;
	MAm3 result;
	MAreal x;
	uint128_t t2;
	uint128_t t1;
	MAreal y;
	uint128_t t1;
	MAreal z;
	uint128_t t2;
	uint128_t t1;
}

void Randy::Reset() {}

float GetRestSuspensionCompression(cVehicleProperties *pParams) {
	MAreal requiredForce;
	MAreal requiredImpulsePerFrame;
	MAreal fsus;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
}

void haSetWetness(float f) {}

float haGetWetness() {}

void FindSurfaceInit() {}

void FindSurfaceSkipWheel() {}

void FindSurface(CAR_DATA_D3P *cp) {
	MAv4 temp;
	MAm4 *this;
}

MAm4* haCarMatrix(CAR_DATA_D3P *cp) {}

float haJounce(CAR_DATA_D3P *cp, int32 i) {}

int haSteer(CAR_DATA_D3P *cp) {}

float haSpeed(CAR_DATA_D3P *cp) {}

MAreal haHeading(CAR_DATA_D3P *cp) {}

PHobject* haPhysObj(CAR_DATA_D3P *cp) {}

MAv3 GET_WHEEL_RAYCAST_POS_CARSPACE(CAutoPtr<const IVehicle,int> piVehicle, int32 i) {}

void GET_WHEEL_RAYCAST_POS_WORLDSPACE(int32 i, CAutoPtr<const IVehicle,int> piVehicle, CAR_DATA_D3P *cp, MAv3 &vout) {
	int32 i;
	MAm4 *this;
}

bool WHEEL_IS_PRESENT(HAwheel *pwheel) {}

bool WHEEL_IS_PRESENT_AND_ATTACHED(HAwheel *pwheel) {
	HAwheel *pwheel;
}

bool WHEEL_APPLIES_FORCE(HAwheel **ppwheel, int i) {}

bool SurfaceIsTeflonImmune(ePhysicsMaterials matt) {}

float GetSandTrapFactor(ePhysicsMaterials matt) {}

float GETFORCEPERDRIVINGWHEEL(CAR_DATA_D3P *cp) {}

float GetSpeedAndFrictionScaleAndFrictionScaleTimesFrictionBase(MAv3 &LV, float &FS, float &FSxFB, cVehicleProperties *pParams, float fwc) {
	MAreal speed;
	MAreal result;
	MAv3 dummy;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
}

MAm3 MAm3::construct(MAm4 &m) {
	MAm3 result;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

MAm3& MAm3::operator*=(MAm3 &rhs) {
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
}

void _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Simulation_Car_handling.cppLKaaaa() {}
