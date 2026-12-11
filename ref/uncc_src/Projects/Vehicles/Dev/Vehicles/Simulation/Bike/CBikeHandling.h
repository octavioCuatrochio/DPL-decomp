// STATUS: NOT STARTED

#ifndef PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_BIKE_CBIKEHANDLING_H
#define PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_BIKE_CBIKEHANDLING_H

enum eBikeMovementState {
	eBikeForward = 0,
	eBikeReverse = 1,
	eBikeStopped = 2,
	eBikeError2 = 3
};

struct IOverridePhysics : IInterface {
	IOverridePhysics& operator=();
	IOverridePhysics();
	IOverridePhysics();
	/* vtable[1] */ virtual IOverridePhysics(IOverridePhysics*, int, void);
	/* vtable[2] */ virtual void ApplyPhysicsState();
};

enum ePhysicsState {
	eNormal = 0,
	eMobileInfiniteMass = 1,
	eSleep = 2,
	eStatic = 3,
	eNumStates = 4
};

struct IHandlingInternal : IHandling, ILodHint, ISaveRestoreSnapshot, IAIHandlingOverride, IOverridePhysics {
	IHandlingInternal& operator=();
	IHandlingInternal();
	IHandlingInternal();
	/* vtable[1] */ virtual IHandlingInternal(IHandlingInternal*, int, void);
	/* vtable[44] */ virtual void SetVehicle();
	/* vtable[45] */ virtual void UnSetVehicle();
	/* vtable[46] */ virtual void SendManipulationPacket();
	/* vtable[2] */ virtual MAm4 GetMatrix();
	/* vtable[3] */ virtual MAm4 GetMatrix();
	/* vtable[47] */ virtual void Step();
	/* vtable[48] */ virtual void SaveCreationData();
	/* vtable[49] */ virtual size_t GetCreationDataSize();
	/* vtable[50] */ virtual uint32 GetCreationDataVersion();
	/* vtable[51] */ virtual void GetSoundData();
	/* vtable[52] */ virtual void UseRecordedVehiclePhysics();
	/* vtable[53] */ virtual void SetEngineTweak();
	/* vtable[54] */ virtual void SetTractionTweak();
	/* vtable[55] */ virtual bool IsImmobilised();
	/* vtable[56] */ virtual bool MakeStatic();
	/* vtable[57] */ virtual bool MakeDynamic();
	/* vtable[58] */ virtual bool MakeInfiniteMass();
	/* vtable[59] */ virtual ePhysicsState GetPhysicsState();
	/* vtable[60] */ virtual PHobject* GetPhysicsObject();
	/* vtable[61] */ virtual void MsgDriverInVehicle();
	/* vtable[62] */ virtual void MsgEngineOnAlready();
	/* vtable[63] */ virtual void ResetWheels();
	/* vtable[64] */ virtual void Teleport();
	/* vtable[65] */ virtual void NotifyTeleport();
	/* vtable[66] */ virtual void Draw();
	/* vtable[67] */ virtual void ActivateCollisionClamp();
};

struct sBikeRiderData {
	MAreal m_leanFrontBack;
	MAreal m_StoppieWheelie;
	MAreal m_steerAngle;
	MAreal m_leanAngle;
	MAreal m_throttle;
};

struct sVehicleDataHeader {
	uint8 version;
	uint8 size;
	uint16 mainphysicsoffset;
	uint16 handlingoffset;
	uint16 vehicleoffset;
	uint32 hasMEextradata : 1;
	uint32 hasVelPhysics : 1;
	uint32 pad32 : 30;
	
	sVehicleDataHeader& operator=();
	sVehicleDataHeader();
	void* GetHandlingObject();
	void* GetVehicleObject();
	void* GetPhysics();
	bool IsValidForCreation();
	sVehicleDataHeader();
};

struct sWheelState {
	MAreal suspension;
};

extern size_t sizeof_cbikehandling;
extern float CBikeHandling::m_fUpdateInterval;
extern __vtbl_ptr_type CBikeHandling::IOverridePhysics virtual table[4];
extern __vtbl_ptr_type CBikeHandling::IAIHandlingOverride virtual table[4];
extern __vtbl_ptr_type CBikeHandling::ISaveRestoreSnapshot virtual table[6];
extern __vtbl_ptr_type CBikeHandling::ILodHint virtual table[5];
extern __vtbl_ptr_type CBikeHandling virtual table[69];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CFactory<CBikeHandling,EFactoryType_Bike_Handling,ECageType_End> factory_bike_Handling;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CBikeHandling::~CBikeHandling(int __in_chrg);
MAint maSolveCubic(MAcubic *eqn);
void CreateInPlace_CBikeHandling(void *pmemory);
creator_function_return_type hamster::CHamsterObjectCreator<CBikeHandling, IHandling>::Create();
void _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Simulation_Bike_CBikeHandling.cppOSaaaa();

#endif // PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_BIKE_CBIKEHANDLING_H
