// STATUS: NOT STARTED

#ifndef PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_CAR_CHANDLING_H
#define PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_CAR_CHANDLING_H

struct ISFXServer : CISFXServer {
};

struct sPhysicsObjectPositionCreationState {
	uint8 version;
	uint8 size;
	float position[4];
	float orientation[4];
	
	sPhysicsObjectPositionCreationState& operator=();
	sPhysicsObjectPositionCreationState();
	sPhysicsObjectPositionCreationState();
	void Get();
	void Set();
};

struct sPhysicsObjectPositionVelocitySnapshot {
	MAv3 position;
	MAq orientation;
	MAv3 velocity;
	MAv3 AM;
	
	sPhysicsObjectPositionVelocitySnapshot& operator=();
	sPhysicsObjectPositionVelocitySnapshot();
	sPhysicsObjectPositionVelocitySnapshot();
	void Get(PHobject *pObj);
	void Set();
	void LinearInterpolate(sPhysicsObjectPositionVelocitySnapshot &data1, sPhysicsObjectPositionVelocitySnapshot &data2, float frac);
};

struct sPWheel {
	MAm4 m_contactFrame;
	MAv4 m_pointVelocity;
	MAreal suscompress;
	float skiddingAmount;
	float skiddingVelocity;
	
	sPWheel& operator=();
	sPWheel();
	sPWheel();
	void operator=();
	void Reset();
};

struct sSedatePhysicsObject {
	MAv4 refpos;
	MAv4 refaxis;
	
	sSedatePhysicsObject& operator=();
	sSedatePhysicsObject();
	sSedatePhysicsObject();
	void Reset();
	bool IsMoving(MAv4ref pos, MAv4ref axis);
};

struct CAutoPtr<ISFXServer,int> {
	ISFXServer *m_pPointer;
	
	CAutoPtr<ISFXServer,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ISFXServer,int>& operator=();
	ISFXServer* operator->();
	ISFXServer* operator ISFXServer *();
	bool operator<();
};

struct CAR_DATA_D3P {
	MAm4 where;
	MAv3 twist;
	MAv3 impulse;
	HAwheel *pwheel[8];
	PHobject *body;
	float direction;
	float wheelSpeedR;
	float wheelSpeedF;
	float speed;
	float pad;
	int32 numwheels;
	float forceautobrake;
	float acceleration;
	float wheelAngle;
	float fwheelspin;
	int32 handbrake;
	float autobrake;
	char aggressiveBraking;
	uint8 framesInTheAir;
	CEngineAndGearBox m_gearBox;
	CSinkingVehicleHandling m_sinking;
	float m_thrustInput;
	float m_thrustInput2;
	bool m_sunk;
	int m_wheelsInWaterCount;
	bool m_hasDriver;
	bool m_hasEverHadDriver;
	float EngineTweak;
	float TractionTweak;
	bool m_burnOutInput;
	bool bcollisionclamp;
	bool firstFrame;
	int m_iSuspensionCheckFlag;
	eVehiclePriority mypri;
	float m_accel_normal;
	bool bcheat;
	uint8 wheelsincontact;
	bool nitro;
	bool brakeLock;
	bool brakesLocking;
	float brakeLockDelay;
	float RHdiff;
	
	CAR_DATA_D3P& operator=();
	CAR_DATA_D3P();
	CAR_DATA_D3P(CAR_DATA_D3P*, int, void);
	void Log();
	CAR_DATA_D3P();
};

extern size_t sizeof_ccarhandling;
extern float CCarHandling::m_fUpdateRate;
extern float CCarHandling::m_fUpdateInterval;
extern float CCarHandling::m_fSFXUpdateInterval;
extern float CCarHandling::m_fREVERSING_GRACE_TIME;
extern float CCarHandling::m_fDriver2MaxSteer;
extern float CCarHandling::WHEEL_LAG;
extern __vtbl_ptr_type CCarHandling::IOverridePhysics virtual table[4];
extern __vtbl_ptr_type CCarHandling::IAIHandlingOverride virtual table[4];
extern __vtbl_ptr_type CCarHandling::ISaveRestoreSnapshot virtual table[6];
extern __vtbl_ptr_type CCarHandling::ILodHint virtual table[5];
extern __vtbl_ptr_type CCarHandling virtual table[69];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CFactory<CCarHandling,EFactoryType_Car_Handling,ECageType_End> factory_Handling;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CCarHandling::~CCarHandling(int __in_chrg);
float ComputeWheelspin(float fthrust, float &wheelSpeed, float &speed, float &wheelspin);
void CreateInPlace_CCarHandling(void *pmemory);
MAreal GetNitroBoost();
float WSDecayStartSpeed(cVehicleProperties *pProps);
float WSDecayEndSpeed(cVehicleProperties *pProps);
creator_function_return_type hamster::CHamsterObjectCreator<CCarHandling, IHandling>::Create();
void _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Simulation_Car_CHandling.cppKDaaaa();

#endif // PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_CAR_CHANDLING_H
