// STATUS: NOT STARTED

#include "CHandling.h"

struct car_data_previous {
	MAreal wheelangle;
	MAreal wheelspeedR;
	MAreal wheelspeedF;
	sPWheel *pPwheel[8];
};

struct sCarCreationData {
	uint32 version : 8;
	uint32 size : 8;
	uint32 hasvelocity : 1;
	uint32 pad16 : 15;
	sWheelState wheels[8];
};

struct sCarReplaySnapshotData {
	sPhysicsObjectPositionVelocitySnapshot physics;
	sWheelState wheels[8];
	
	sCarReplaySnapshotData& operator=();
	sCarReplaySnapshotData();
	sCarReplaySnapshotData();
	void linearinterpolate();
};

struct sEngineExhaustFX {
	CVSfxExhaustSmoke *pExhaustSmoke[4];
	
	sEngineExhaustFX& operator=();
	sEngineExhaustFX();
	sEngineExhaustFX();
	void Reset();
	void Stop();
	void Draw();
	void Shutdown(CAutoPtr<ISFXServer,int> piMgr);
};

// warning: multiple differing types with the same name (size not equal)
struct sWheelSFX {
	CVSfxWheelSmoke *pWheelSmoke;
	CVSkidmark *pWheelSkids;
	CVSfxDust *pWheelDust;
	CSfxLeaves *pLeaves;
	bool bKickSparks;
	
	sWheelSFX& operator=();
	sWheelSFX();
	sWheelSFX();
	void Draw();
	bool Any();
	void Stop();
	void Shutdown();
};

struct CCarHandling : IHandlingInternal {
private:
	CAR_DATA_D3P m_handlingData;
	car_data_previous m_handlingPrev;
	MAm4 m_m4PreviousMatrix;
	sWheelPair *m_WheelPairs[4];
	CAutoPtr<const IVehicleSpecification,int> m_piSpecification;
	CAutoPtr<IVehicle,int> m_piVehicleInternal;
	static float m_fUpdateRate;
	static float m_fUpdateInterval;
	static float m_fSFXUpdateInterval;
	static float m_fREVERSING_GRACE_TIME;
	MAv4 m_SusNSupplied[8];
	float m_fTimeSinceLastUpdate;
	float m_fTimeSinceLastSFXUpdate;
	float m_ReversingTime;
	float m_GoingNowhereFastTime;
	float m_MaybeGoingSomewhereTime;
	float m_HeadOverHeelsTime;
	MAreal drawwheelangle;
	int m_WheelForcesHackTime;
	eWheelIndex m_RearWheelLookup;
	float m_SusSupplied[8];
	int m_SusSurfSupplied[8];
	float m_fBurnout;
	eCheatSettings m_TrainingWheels;
	bool m_bThankyougodblessyousir;
	bool m_bRearWheelsPresent;
	bool m_bReversing;
	bool m_bDPWS;
	bool m_bSplashSound;
	bool m_bTeleported;
	ePhysicsState m_PhysicsState;
	float m_Boredom;
	MAreal m_BrakeToReverseDelay;
	MAreal m_NitroRampTime;
	sSedatePhysicsObject m_Rockabye;
	float m_fDreaPhaseIn;
	bool m_bOverWater;
	bool m_bHaveBounced;
	sEngineExhaustFX m_ExFX;
	sWheelSFX m_WSFX[8];
	static float m_fDriver2MaxSteer;
	static float WHEEL_LAG;
	
public:
	CCarHandling& operator=();
	CCarHandling();
	CCarHandling();
	/* vtable[1] */ virtual CCarHandling(CCarHandling*, int, void);
	/* vtable[2] */ virtual ELodHint GetLodHint();
	/* vtable[3] */ virtual void SetLodHint(ELodHint eLodHint);
	/* vtable[2] */ virtual SSizeAndAlignment GetReplaySnapshotSizeAndAlignment();
	/* vtable[3] */ virtual void SaveReplaySnapshot(void *pBuffer, unsigned int nSize);
	/* vtable[4] */ virtual void RestoreReplaySnapshot(void *pBuffer1, void *pBuffer2, float frac);
	/* vtable[2] */ virtual void ApplyPhysicsState(cMaskedSnapshot *pState);
	/* vtable[37] */ virtual bool Initialise(void *pData, CAutoPtr<const IVehicleSpecification,int> piSpecification);
	/* vtable[38] */ virtual bool Initialise();
	/* vtable[44] */ virtual void SetVehicle(CAutoPtr<IVehicle,int> piVehicle);
	/* vtable[45] */ virtual void UnSetVehicle();
	CAutoPtr<const IVehicleSpecification,int> GetSpecification();
	/* vtable[39] */ virtual void MsgBikeGetOn(bool fromLeft, float duration);
	/* vtable[40] */ virtual void MsgBikeGetOff(bool fromLeft, float duration);
	/* vtable[41] */ virtual void MsgBikePickUp(bool fromLeft, float duration);
	/* vtable[42] */ virtual void MsgBikeSetLeanSide(bool left, float duration);
	/* vtable[43] */ virtual void MsgBikeRiderBailed();
	/* vtable[61] */ virtual void MsgDriverInVehicle(bool inVehicle);
	/* vtable[62] */ virtual void MsgEngineOnAlready();
	/* vtable[63] */ virtual void ResetWheels();
	/* vtable[64] */ virtual void Teleport(MAv4 position, MAq orientation, MAv4 velocity);
	/* vtable[65] */ virtual void NotifyTeleport(bool shorthop);
	/* vtable[46] */ virtual void SendManipulationPacket(SVehicleManipulationPacket &rPacket);
	/* vtable[2] */ virtual MAm4 GetMatrix(float t);
	/* vtable[3] */ virtual MAm4 GetMatrix();
	/* vtable[47] */ virtual void Step();
	/* vtable[48] */ virtual void SaveCreationData(void *pData, sVehicleDataHeader &hdr);
	/* vtable[50] */ virtual uint32 GetCreationDataVersion();
	/* vtable[49] */ virtual size_t GetCreationDataSize();
	/* vtable[51] */ virtual void GetSoundData(VEHICLE_SOUND_DATA2 &soundData);
	/* vtable[56] */ virtual bool MakeStatic();
	/* vtable[57] */ virtual bool MakeDynamic();
	/* vtable[58] */ virtual bool MakeInfiniteMass();
	/* vtable[59] */ virtual ePhysicsState GetPhysicsState();
	/* vtable[4] */ virtual MAv4 GetPosition();
	/* vtable[5] */ virtual MAq GetOrientation();
	/* vtable[6] */ virtual MAreal GetHeading();
	/* vtable[7] */ virtual MAreal GetSpeed();
	/* vtable[8] */ virtual MAv4 GetVelocity();
	/* vtable[9] */ virtual bool GetHandbrakeState();
	/* vtable[28] */ virtual MAreal GetWheelAngle();
	/* vtable[27] */ virtual MAreal GetWheelDrawAngle();
	/* vtable[25] */ virtual MAreal GetFrontWheelSpeed();
	/* vtable[24] */ virtual MAreal GetRearWheelSpeed();
	/* vtable[20] */ virtual bool IsStopped();
	/* vtable[21] */ virtual eBikeState BikeGetState();
	/* vtable[23] */ virtual eBikeMovementState BikeGetMovementState();
	/* vtable[22] */ virtual bool GetBikeRiderData();
	/* vtable[26] */ virtual void GetWheelDrawOffsets(float *afCompressions);
	/* vtable[29] */ virtual void GetWheelSuspensionCompressions(float *afCompressions);
	/* vtable[30] */ virtual bool GetWheelContactFrame(eWheelIndex wi, MAm4 &frame, float fStepFraction, bool dointerp);
	/* vtable[31] */ virtual void GetAllWheelContactFrames(MAm4 *frame, bool *valid, float fStepFraction, bool dointerp);
	/* vtable[32] */ virtual void DonateWheelSuspensionCompressions(float *alms, MAv4 *norms, int *surfs);
	/* vtable[33] */ virtual void ActivateDirectPositioningWithSuspensionMode(bool y);
	/* vtable[10] */ virtual MAreal GetRPM();
	/* vtable[11] */ virtual MAreal GetEngineLoad();
	/* vtable[12] */ virtual MAreal IsSkidding(bool leftWheel);
	/* vtable[13] */ virtual bool IsLeftDoorOpen();
	/* vtable[14] */ virtual bool IsRightDoorOpen();
	/* vtable[15] */ virtual bool IsBraking();
	/* vtable[16] */ virtual bool IsEngineRunning();
	bool IsReversingInternal();
	/* vtable[17] */ virtual bool IsReversing();
	/* vtable[18] */ virtual int32 GetSurfaceUnderWheel(eWheelIndex wheel);
	/* vtable[19] */ virtual bool IsSunk();
	/* vtable[60] */ virtual PHobject* GetPhysicsObject();
	/* vtable[2] */ virtual void UseAIOverrideHandling(eCheatSettings setting);
	/* vtable[52] */ virtual void UseRecordedVehiclePhysics(bool onoff);
	/* vtable[53] */ virtual void SetEngineTweak(float f);
	/* vtable[54] */ virtual void SetTractionTweak(float f);
	/* vtable[55] */ virtual bool IsImmobilised();
	/* vtable[34] */ virtual float GetUpdateFraction();
	/* vtable[35] */ virtual float GetUpdateRate();
	/* vtable[67] */ virtual void ActivateCollisionClamp();
	/* vtable[36] */ virtual bool IsOverWater();
private:
	bool CoreInitialise(sCarCreationData &data, sPhysicsObjectPositionCreationState &PPdata, sPhysicsObjectVelocityCreationState &VPdata, CAutoPtr<const IVehicleSpecification,int> piSpecification);
	void ProcessPad();
	bool TimeToUpdate();
	bool TimeToUpdateSFX();
	MAreal UpdateDrawFraction();
	MAreal UpdateInterpolate(MAv3 newval, MAv3 oldval);
	MAreal UpdateInterpolate();
	MAv3 UpdateInterpolate();
	MAv3 UpdateInterpolate();
	bool RearWheelsOnGround();
	bool FrontWheelsOnGround();
	cVehicleProperties* GetHandlingProperties();
	void UpdatePhysicsValues();
	void GoToSleep(bool sleep);
	MAm4 GetUninterpolatedMatrix();
public:
	/* vtable[66] */ virtual void Draw(CAutoPtr<IViewport_Draw,int> piViewport, MAm4 &m4VehicleMatrix);
};

struct SHamsterObject_OnHeap<CCarHandling,hamster::EFactoryType,EFactoryType_Car_Handling,IHandling> {
	SHamsterObject_OnHeap<CCarHandling,hamster::EFactoryType,EFactoryType_Car_Handling,IHandling>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CCarHandling,hamster::EFactoryType,EFactoryType_Car_Handling,IHandling>,hamster::SHamsterObject_InCage<CCarHandling,hamster::EFactoryType,EFactoryType_Car_Handling,IHandling,ECageType_End> > : SHamsterObject_OnHeap<CCarHandling,hamster::EFactoryType,EFactoryType_Car_Handling,IHandling> {
};

struct CHamsterObject<CCarHandling,hamster::EFactoryType,EFactoryType_Car_Handling,IHandling,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CCarHandling,hamster::EFactoryType,EFactoryType_Car_Handling,IHandling>,hamster::SHamsterObject_InCage<CCarHandling,hamster::EFactoryType,EFactoryType_Car_Handling,IHandling,ECageType_End> > {
};

struct CFactory<CCarHandling,EFactoryType_Car_Handling,ECageType_End> : CHamsterObject<CCarHandling,hamster::EFactoryType,EFactoryType_Car_Handling,IHandling,ECageType_End> {
};

size_t sizeof_ccarhandling = 1088;
float CCarHandling::m_fUpdateRate = 25.f;
float CCarHandling::m_fUpdateInterval = 0.04f;
float CCarHandling::m_fSFXUpdateInterval = 0.0166666675f;
float CCarHandling::m_fREVERSING_GRACE_TIME = 0.1f;
float CCarHandling::m_fDriver2MaxSteer = 352.71f;
float CCarHandling::WHEEL_LAG = 0.5f;

__vtbl_ptr_type CCarHandling::IOverridePhysics virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::~CCarHandling,
		/* .__delta2 = */ 25056
	},
	/* [2] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::ApplyPhysicsState,
		/* .__delta2 = */ 5760
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CCarHandling::IAIHandlingOverride virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::~CCarHandling,
		/* .__delta2 = */ 25056
	},
	/* [2] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::UseAIOverrideHandling,
		/* .__delta2 = */ 7360
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CCarHandling::ISaveRestoreSnapshot virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::~CCarHandling,
		/* .__delta2 = */ 25056
	},
	/* [2] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::GetReplaySnapshotSizeAndAlignment,
		/* .__delta2 = */ 5296
	},
	/* [3] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::SaveReplaySnapshot,
		/* .__delta2 = */ 5320
	},
	/* [4] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::RestoreReplaySnapshot,
		/* .__delta2 = */ 5424
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CCarHandling::ILodHint virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::~CCarHandling,
		/* .__delta2 = */ 25056
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::GetLodHint,
		/* .__delta2 = */ 5240
	},
	/* [3] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::SetLodHint,
		/* .__delta2 = */ 5248
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CCarHandling virtual table[69] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::~CCarHandling,
		/* .__delta2 = */ 25056
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::GetMatrix,
		/* .__delta2 = */ -21464
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::GetMatrix,
		/* .__delta2 = */ -21424
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::GetPosition,
		/* .__delta2 = */ -21128
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::GetOrientation,
		/* .__delta2 = */ -21064
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::GetHeading,
		/* .__delta2 = */ -21032
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::GetSpeed,
		/* .__delta2 = */ -21000
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::GetVelocity,
		/* .__delta2 = */ -20992
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::GetHandbrakeState,
		/* .__delta2 = */ -20936
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::GetRPM,
		/* .__delta2 = */ -19776
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::GetEngineLoad,
		/* .__delta2 = */ -19744
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::IsSkidding,
		/* .__delta2 = */ -25520
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::IsLeftDoorOpen,
		/* .__delta2 = */ 6928
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::IsRightDoorOpen,
		/* .__delta2 = */ 6936
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::IsBraking,
		/* .__delta2 = */ 6944
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::IsEngineRunning,
		/* .__delta2 = */ -19712
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::IsReversing,
		/* .__delta2 = */ 7088
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::GetSurfaceUnderWheel,
		/* .__delta2 = */ -19600
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::IsSunk,
		/* .__delta2 = */ 7344
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::IsStopped,
		/* .__delta2 = */ 6816
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::BikeGetState,
		/* .__delta2 = */ 6896
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::GetBikeRiderData,
		/* .__delta2 = */ 6912
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::BikeGetMovementState,
		/* .__delta2 = */ 6904
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::GetRearWheelSpeed,
		/* .__delta2 = */ -20824
	},
	/* [25] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::GetFrontWheelSpeed,
		/* .__delta2 = */ -25808
	},
	/* [26] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::GetWheelDrawOffsets,
		/* .__delta2 = */ -20688
	},
	/* [27] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::GetWheelDrawAngle,
		/* .__delta2 = */ -20920
	},
	/* [28] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::GetWheelAngle,
		/* .__delta2 = */ 6792
	},
	/* [29] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::GetWheelSuspensionCompressions,
		/* .__delta2 = */ -20512
	},
	/* [30] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::GetWheelContactFrame,
		/* .__delta2 = */ -20424
	},
	/* [31] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::GetAllWheelContactFrames,
		/* .__delta2 = */ -20144
	},
	/* [32] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::DonateWheelSuspensionCompressions,
		/* .__delta2 = */ -19160
	},
	/* [33] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::ActivateDirectPositioningWithSuspensionMode,
		/* .__delta2 = */ 6920
	},
	/* [34] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::GetUpdateFraction,
		/* .__delta2 = */ 7512
	},
	/* [35] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::GetUpdateRate,
		/* .__delta2 = */ 7544
	},
	/* [36] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::IsOverWater,
		/* .__delta2 = */ 7592
	},
	/* [37] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::Initialise,
		/* .__delta2 = */ 25336
	},
	/* [38] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::Initialise,
		/* .__delta2 = */ 25608
	},
	/* [39] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::MsgBikeGetOn,
		/* .__delta2 = */ 6080
	},
	/* [40] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::MsgBikeGetOff,
		/* .__delta2 = */ 6088
	},
	/* [41] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::MsgBikePickUp,
		/* .__delta2 = */ 6096
	},
	/* [42] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::MsgBikeSetLeanSide,
		/* .__delta2 = */ 6104
	},
	/* [43] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::MsgBikeRiderBailed,
		/* .__delta2 = */ 6112
	},
	/* [44] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::SetVehicle,
		/* .__delta2 = */ 5952
	},
	/* [45] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::UnSetVehicle,
		/* .__delta2 = */ 5960
	},
	/* [46] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::SendManipulationPacket,
		/* .__delta2 = */ 26032
	},
	/* [47] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::Step,
		/* .__delta2 = */ 28736
	},
	/* [48] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::SaveCreationData,
		/* .__delta2 = */ -26584
	},
	/* [49] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::GetCreationDataSize,
		/* .__delta2 = */ -26928
	},
	/* [50] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::GetCreationDataVersion,
		/* .__delta2 = */ 6776
	},
	/* [51] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::GetSoundData,
		/* .__delta2 = */ -24736
	},
	/* [52] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::UseRecordedVehiclePhysics,
		/* .__delta2 = */ 7488
	},
	/* [53] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::SetEngineTweak,
		/* .__delta2 = */ 7496
	},
	/* [54] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::SetTractionTweak,
		/* .__delta2 = */ 7504
	},
	/* [55] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::IsImmobilised,
		/* .__delta2 = */ -18912
	},
	/* [56] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::MakeStatic,
		/* .__delta2 = */ -18824
	},
	/* [57] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::MakeDynamic,
		/* .__delta2 = */ -22208
	},
	/* [58] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::MakeInfiniteMass,
		/* .__delta2 = */ -18664
	},
	/* [59] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::GetPhysicsState,
		/* .__delta2 = */ 6784
	},
	/* [60] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::GetPhysicsObject,
		/* .__delta2 = */ 7352
	},
	/* [61] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::MsgDriverInVehicle,
		/* .__delta2 = */ 6120
	},
	/* [62] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::MsgEngineOnAlready,
		/* .__delta2 = */ 6208
	},
	/* [63] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::ResetWheels,
		/* .__delta2 = */ 6352
	},
	/* [64] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::Teleport,
		/* .__delta2 = */ 6600
	},
	/* [65] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::NotifyTeleport,
		/* .__delta2 = */ 6696
	},
	/* [66] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::Draw,
		/* .__delta2 = */ 7824
	},
	/* [67] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCarHandling::ActivateCollisionClamp,
		/* .__delta2 = */ 7576
	},
	/* [68] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CCarHandling,EFactoryType_Car_Handling,ECageType_End> factory_Handling;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CCarHandling::~CCarHandling(int __in_chrg) {
	uint i;
	IHandlingInternal *this;
	int __in_chrg;
	int __in_chrg;
	IHandling *this;
	IQueryHandling *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

bool CCarHandling::Initialise(MAv4 v4Position, MAq qOrientation, CAutoPtr<const IVehicleSpecification,int> piSpecification) {
	sCarCreationData cardummy;
	sPhysicsObjectPositionCreationState carcreate;
	sPhysicsObjectVelocityCreationState veldummy;
}

bool CCarHandling::Initialise(void *pData, CAutoPtr<const IVehicleSpecification,int> piSpecification) {
	sPhysicsObjectPositionCreationState *pPPData;
	sPhysicsObjectVelocityCreationState *pVPData;
	sCarCreationData nCData;
	sPhysicsObjectPositionCreationState nPPData;
	sPhysicsObjectVelocityCreationState nVPData;
}

void CCarHandling::SendManipulationPacket(SVehicleManipulationPacket &rPacket) {
	cVehicleProperties *pParams;
	float fBurnout;
	float faltthrust;
	bool bForceHandbrake;
	float fThrust;
	float fPower;
	float nitroramp;
	MAreal damage;
	MAreal fAutoBurnout;
	float fsteer;
	SVehicleManipulationPacket *this;
	CCarHandling *this;
	MAv3 cv;
	MAv3 dummy;
	MAreal result;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	float fulltuningF;
	sReturnJoinedVehicleWithoutCrashingCamera msg;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal x;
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
	CCarHandling *this;
	MAreal fRWspeed;
	MAreal y;
	MAreal x;
	MAreal fRWspeed;
	MAreal x;
	float SR;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	float result;
	int128_t vec1;
	int exp;
	float f;
	cVehicleProperties *this;
	MAreal x;
	MAreal y;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal decaybegin;
	MAreal decayend;
	MAreal diff;
	cVehicleProperties *pProps;
	cVehicleProperties *this;
	cVehicleProperties *pProps;
	cVehicleProperties *this;
	float STF;
	MAreal avg;
	uint count;
	MAreal x;
	MAreal x;
}

void CCarHandling::Step() {
	bool bNewWheelPositions;
	MAv3 oldLV;
	MAreal speed;
	MAreal forwardspeed;
	MAreal oldforwardspeed;
	MAv3 LV;
	MAv3 AV;
	float gotosleep;
	uint32 i;
	cVehicleProperties *pParams;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	float deptht;
	uint i;
	MAv3 cv;
	MAv3 dummy;
	MAreal result;
	IVehicle *p;
	IVehicle *from;
	CCarHandling *this;
	CAutoPtr<ICharacter,int> piDriver;
	CAutoPtr<ICharacter,int> pPassengers[6];
	uint nPassenger;
	uint i;
	MAv4 pos;
	MAv3 tLV;
	bool bsplash;
	MAv3 dummy;
	MAreal result;
	MAv3 dummy;
	MAreal result;
	MAreal dummy;
	MAv4 *this;
	CVSfxSplash *pSplash;
	CCarHandling *this;
	MAreal result;
	MAv3 dummy;
	MAv3 dummy;
	MAv3 dummy;
	MAreal bumpyride;
	MAreal y;
	CCarHandling *this;
	CCarHandling *this;
	sReturnJoinedVehicleWithoutCrashingCamera msg;
	CCarHandling *this;
	MAv4 carY;
	bool bGoingNowhereFast;
	MAv4 *this;
	MAv4 cdir;
	MAv4 wsv;
	float wvdotfd;
	float wspeedreal;
	float frwshack;
	float rearheatlinear;
	float rearheatcubic;
	MAv3 sposs[8];
	bool bskidding[8];
	bool bNotInWater[8];
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	MAreal result;
	MAreal x;
	MAreal x;
	MAreal x;
	MAreal y;
	HAwheel *pwheel;
	sPWheel *pPwheel;
	MAm4 *this;
	MAm4 *this;
	CCarHandling *this;
	CCarHandling *this;
	MAreal dummy;
	MAreal dummy;
	uint i;
	uint i;
	HAwheel *pwheel;
	MAreal smokealpha;
	bool bSmoking;
	eWheelIndex i;
	eWheelIndex i;
	MAreal x;
	IVehicle *p;
	CSfxWheelSmoke *this;
	CParticlesEmitter *this;
	CSfxWheelSmoke *this;
	float alpha;
	float fParticlesStartColorA;
	CParticlesEmitter *this;
	CSfxWheelSmoke *this;
	float fPositionX;
	float fPositionY;
	float fPositionZ;
	float fPositionZ;
	float fPositionY;
	float fPositionX;
	CParticlesEmitter *this;
	uint i;
	HAwheel *pwheel;
	bool bDust;
	bool bMud;
	bool bGrass;
	eWheelIndex i;
	MAreal x;
	MAreal x;
	MAreal x;
	eWheelIndex i;
	eWheelIndex i;
	eWheelIndex i;
	eWheelIndex i;
	eWheelIndex i;
	eWheelIndex i;
	IVehicle *p;
	CParticlesEmitter *this;
	CSfxWheelDust *this;
	CParticlesEmitter *this;
	CSfxWheelDust *this;
	CParticlesEmitter *this;
	MAv4 *this;
	CParticlesEmitter *this;
	eWheelIndex i;
	IVehicle *p;
	MAm4 m4Transform;
	uint i;
	HAwheel *pwheel;
	bool bSkidding;
	IVehicle *p;
	eWheelIndex i;
	float fskidalpha;
	MAreal alpha;
	HAwheel *pwheel;
	int material;
	int i;
	sWheelSFX *this;
	CParticlesEmitter *this;
	CParticlesEmitter *this;
	CSfxWheelDust *this;
	CParticlesEmitter *this;
	CSfxWheelDust *this;
	CParticlesEmitter *this;
	CParticlesEmitter *this;
	sWheelSFX *this;
	bool bExhaust;
	float exhaustalpha;
	int i;
	uint index;
	IVehicle *p;
	int i;
	uint index;
	CParticlesEmitter *this;
	uint index;
	IVehicleDamagePart *pDPexh;
	MAv4 pos;
	MAv4 dir;
	uint index;
	CSfxExhaustSmoke *this;
	CParticlesEmitter *this;
	uint index;
	MAv4 &v0;
	CSfxExhaustSmoke *this;
	float fPositionX;
	float fPositionY;
	float fPositionZ;
	float fPositionZ;
	float fPositionY;
	float fPositionX;
	CParticlesEmitter *this;
	MAv4 *this;
	STerrainInformation *pResult;
	float f1;
	MAreal x;
	MAreal y;
	float f;
	MAv3 vel;
	float vy;
	MAreal y;
	MAreal x;
	MAv3 vel;
}

size_t CCarHandling::GetCreationDataSize() {
	size_t size;
	sPhysicsObjectVelocityCreationState caraux;
	PHobject *pObj;
	MAv3 V;
	MAv3 AV;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
}

void CCarHandling::SaveCreationData(void *pData, sVehicleDataHeader &hdr) {
	sPhysicsObjectVelocityCreationState caraux;
	void *place;
	sCarCreationData *this;
	void *place;
	PHobject *pObj;
	MAq ori;
	MAv3 pos;
	PHobject *pObj;
	MAv3 V;
	MAv3 AV;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
}

MAreal CCarHandling::GetFrontWheelSpeed() {
	CCarHandling *this;
	MAreal newval;
	MAreal oldval;
	MAreal oldval;
	MAreal newval;
	CCarHandling *this;
	CCarHandling *this;
}

MAreal CCarHandling::IsSkidding(bool leftWheel) {
	float skidding;
	cVehicleProperties *pHparams;
	cVehicleProperties *this;
	cVehicleProperties *this;
	HAwheel *pwheel;
	MAv3 LV;
	MAv3 dummy;
	MAreal result;
}

void CCarHandling::GetSoundData(VEHICLE_SOUND_DATA2 &soundData) {
	CCarHandling *this;
	CCarHandling *this;
	CCarHandling *this;
	cVehicleProperties *pParams;
	cVehicleProperties *this;
	cVehicleProperties *this;
	CCarHandling *this;
	CCarHandling *this;
	CCarHandling *this;
	CCarHandling *this;
	MAreal result;
	CCarHandling *this;
	CCarHandling *this;
}

bool CCarHandling::CoreInitialise(sCarCreationData &data, sPhysicsObjectPositionCreationState &PPdata, sPhysicsObjectVelocityCreationState &VPdata, CAutoPtr<const IVehicleSpecification,int> piSpecification) {
	uint i;
	uint i;
	eWheelIndex i;
	uint j;
	sWheelPair *pWheels;
	eWheelIndex i;
	eWheelIndex i;
	eWheelIndex k;
	eWheelIndex pst;
	uint32 i;
}

bool CCarHandling::RearWheelsOnGround() {}

bool CCarHandling::MakeDynamic() {
	PHobject *pObj;
	bool bOKToMakeBallistic;
	CCarHandling *this;
}

cVehicleProperties* CCarHandling::GetHandlingProperties() {}

float ComputeWheelspin(float fthrust, float &wheelSpeed, float &speed, float &wheelspin) {
	float analogAcceleration;
	float wsBase;
	float wsFatness;
	float spincut;
	float spin;
	MAreal y;
	float alpha;
	MAreal y;
	MAreal x;
	MAreal x;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

ELodHint CCarHandling::GetLodHint() {}

void CCarHandling::SetLodHint(ELodHint eLodHint) {}

SSizeAndAlignment CCarHandling::GetReplaySnapshotSizeAndAlignment() {
	SSizeAndAlignment *this;
}

void CCarHandling::SaveReplaySnapshot(void *pBuffer, unsigned int nSize) {
	sCarReplaySnapshotData *pData;
	int i;
}

void CCarHandling::RestoreReplaySnapshot(void *pBuffer1, void *pBuffer2, float frac) {
	sCarReplaySnapshotData interm;
	sCarReplaySnapshotData *pData;
	sCarReplaySnapshotData &data1;
	sCarReplaySnapshotData &data2;
	float frac;
	float ifrac;
	sPhysicsObjectPositionVelocitySnapshot *this;
	PHobject *pObj;
}

void CCarHandling::ApplyPhysicsState(cMaskedSnapshot *pState) {}

void CCarHandling::SetVehicle(CAutoPtr<IVehicle,int> piVehicle) {}

void CCarHandling::UnSetVehicle() {
	uint i;
}

CAutoPtr<const IVehicleSpecification,int> CCarHandling::GetSpecification() {}

void CCarHandling::MsgBikeGetOn(bool fromLeft, float duration) {}

void CCarHandling::MsgBikeGetOff(bool fromLeft, float duration) {}

void CCarHandling::MsgBikePickUp(bool fromLeft, float duration) {}

void CCarHandling::MsgBikeSetLeanSide(bool left, float duration) {}

void CCarHandling::MsgBikeRiderBailed() {}

void CCarHandling::MsgDriverInVehicle(bool inVehicle) {}

void CCarHandling::MsgEngineOnAlready() {
	MAv3 forwardVel;
	uint justincase;
	MAreal result;
	MAv3 dummy;
}

void CCarHandling::ResetWheels() {
	uint i;
	sPWheel *this;
	MAm4 *this;
	uint128_t t2;
	uint128_t t1;
}

void CCarHandling::Teleport(MAv4 position, MAq orientation, MAv4 velocity) {}

void CCarHandling::NotifyTeleport(bool shorthop) {}

uint32 CCarHandling::GetCreationDataVersion() {}

ePhysicsState CCarHandling::GetPhysicsState() {}

MAreal CCarHandling::GetWheelAngle() {}

bool CCarHandling::IsStopped() {}

eBikeState CCarHandling::BikeGetState() {}

eBikeMovementState CCarHandling::BikeGetMovementState() {}

bool CCarHandling::GetBikeRiderData() {}

void CCarHandling::ActivateDirectPositioningWithSuspensionMode(bool y) {}

bool CCarHandling::IsLeftDoorOpen() {}

bool CCarHandling::IsRightDoorOpen() {}

bool CCarHandling::IsBraking() {}

bool CCarHandling::IsReversingInternal() {}

bool CCarHandling::IsReversing() {
	CCarHandling *this;
}

bool CCarHandling::IsSunk() {}

PHobject* CCarHandling::GetPhysicsObject() {}

void CCarHandling::UseAIOverrideHandling(eCheatSettings setting) {
	MAreal RSC;
	HAwheel *pwheel;
}

void CCarHandling::UseRecordedVehiclePhysics(bool onoff) {}

void CCarHandling::SetEngineTweak(float f) {}

void CCarHandling::SetTractionTweak(float f) {}

float CCarHandling::GetUpdateFraction() {}

float CCarHandling::GetUpdateRate() {}

void CCarHandling::ActivateCollisionClamp() {}

bool CCarHandling::IsOverWater() {}

MAreal CCarHandling::UpdateInterpolate(MAreal newval, MAreal oldval, MAreal frac) {}

MAreal CCarHandling::UpdateInterpolate(MAreal newval, MAreal oldval) {
	MAreal newval;
	MAreal oldval;
}

MAv3 CCarHandling::UpdateInterpolate(MAv3 newval, MAv3 oldval, MAreal frac) {
	MAreal s;
	MAreal dummy;
	MAreal dummy;
}

MAv3 CCarHandling::UpdateInterpolate(MAv3 newval, MAv3 oldval) {
	MAreal dummy;
	MAreal dummy;
}

void CCarHandling::UpdatePhysicsValues() {
	cVehicleProperties *pParams;
	MAv3 massTensor;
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
}

void CCarHandling::Draw(CAutoPtr<IViewport_Draw,int> piViewport, MAm4 &m4VehicleMatrix) {
	MAv3 LV;
	uint i;
	HAwheel *pwheel;
	sPWheel *pPwheel;
	MAv4 skpos;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAreal dummy;
	eWheelIndex i;
	MAreal dummy;
	MAv4 result;
	MAv4 *this;
	CCarHandling *this;
	CCarHandling *this;
	MAm4 *this;
	eWheelIndex i;
	MAm4 *this;
	MAv4 *this;
	STerrainInformation *pResult;
	MAreal x;
	MAreal y;
	MAm4 *this;
	MAreal dummy;
	uint i;
	HAwheel *pwheel;
	sPWheel *pPwheel;
	CVSfxSparks *pSparks;
	MAv4 sppos;
	MAv4 dir;
	MAv4 *this;
	CCarHandling *this;
	CCarHandling *this;
	MAm4 *this;
	MAreal dummy;
	MAm4 *this;
	eWheelIndex i;
	MAreal dummy;
	MAv4 *this;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
}

void CreateInPlace_CCarHandling(void *pmemory) {}

MAreal GetNitroBoost() {}

float WSDecayStartSpeed(cVehicleProperties *pProps) {}

float WSDecayEndSpeed(cVehicleProperties *pProps) {}

MAm4 CCarHandling::GetMatrix() {}

MAm4 CCarHandling::GetMatrix(float t) {}

void CCarHandling::GoToSleep(bool sleep) {}

MAv4 CCarHandling::GetPosition() {
	MAm4 transform;
}

MAq CCarHandling::GetOrientation() {}

MAreal CCarHandling::GetHeading() {}

MAreal CCarHandling::GetSpeed() {}

MAv4 CCarHandling::GetVelocity() {}

bool CCarHandling::GetHandbrakeState() {}

MAreal CCarHandling::GetWheelDrawAngle() {
	CCarHandling *this;
	MAreal newval;
	MAreal oldval;
	MAreal oldval;
	MAreal newval;
	CCarHandling *this;
}

MAreal CCarHandling::GetRearWheelSpeed() {
	float test;
	CCarHandling *this;
	MAreal newval;
	MAreal oldval;
	MAreal oldval;
	MAreal newval;
	CCarHandling *this;
}

void CCarHandling::GetWheelDrawOffsets(float *afCompressions) {
	MAreal frac;
	CCarHandling *this;
	MAreal frac;
}

void CCarHandling::GetWheelSuspensionCompressions(float *afCompressions) {}

bool CCarHandling::GetWheelContactFrame(eWheelIndex wi, MAm4 &frame, float fStepFraction, bool dointerp) {
	float frac;
	CCarHandling *this;
}

void CCarHandling::GetAllWheelContactFrames(MAm4 *frame, bool *valid, float fStepFraction, bool dointerp) {
	CCarHandling *this;
	float fStepFraction;
	bool dointerp;
	float frac;
	CCarHandling *this;
}

MAreal CCarHandling::GetRPM() {}

MAreal CCarHandling::GetEngineLoad() {}

bool CCarHandling::IsEngineRunning() {
	cVehicleProperties *pParams;
	cVehicleProperties *this;
	cVehicleProperties *this;
}

int32 CCarHandling::GetSurfaceUnderWheel(eWheelIndex wheel) {}

void CCarHandling::ProcessPad() {
	cVehicleProperties *pHparams;
	cVehicleProperties *this;
	cVehicleProperties *this;
}

MAm4 CCarHandling::GetUninterpolatedMatrix() {}

bool CCarHandling::TimeToUpdate() {}

MAreal CCarHandling::UpdateDrawFraction() {}

bool CCarHandling::TimeToUpdateSFX() {}

void CCarHandling::DonateWheelSuspensionCompressions(float *alms, MAv4 *norms, int *surfs) {}

bool CCarHandling::FrontWheelsOnGround() {}

bool CCarHandling::IsImmobilised() {}

bool CCarHandling::MakeStatic() {
	PHobject *pObj;
	bool bOKToMakeStatic;
}

bool CCarHandling::MakeInfiniteMass() {
	PHobject *pObj;
	bool bOKToMakeHackHeavy;
}

bool sSedatePhysicsObject::IsMoving(MAv4ref pos, MAv4ref axis) {
	bool ret;
	MAv4 &rhs;
	MAreal result;
	MAreal result;
}

creator_function_return_type hamster::CHamsterObjectCreator<CCarHandling, IHandling>::Create() {}

void sPhysicsObjectPositionVelocitySnapshot::Get(PHobject *pObj) {
	MAv3 AV;
	MAm3 RoT;
	MAm3 Ro;
	MAm3 IT;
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

void sPhysicsObjectPositionVelocitySnapshot::LinearInterpolate(sPhysicsObjectPositionVelocitySnapshot &data1, sPhysicsObjectPositionVelocitySnapshot &data2, float frac) {
	float ifrac;
	float vl;
	float al;
	MAv3 *this;
	MAv3 &v1;
	MAreal t;
	MAreal result;
	MAv3 dummy;
	MAreal result;
	MAv3 dummy;
	MAreal t;
	MAreal s;
	MAreal s;
	MAreal dummy;
	MAreal result;
	MAv3 dummy;
	MAreal result;
	MAv3 dummy;
	MAreal t;
	MAreal s;
	MAreal s;
	MAreal dummy;
}

void HAwheel::Reset() {
	MAm4 *this;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
}

CCarHandling* CCarHandling::CCarHandling() {
	IHandlingInternal *this;
	IHandling *this;
	IQueryHandling *this;
	IInterface *this;
}

void CCarHandling::sEngineExhaustFX::Stop() {
	CParticlesEmitter *this;
}

void CCarHandling::sEngineExhaustFX::Shutdown(CAutoPtr<ISFXServer,int> piMgr) {}

void CCarHandling::sWheelSFX::Shutdown(CAutoPtr<ISFXServer,int> piMgr) {}

MAq MAq::slerp(MAq &end, MAreal t) {
	MAq to1;
	MAq result;
	MAreal omega;
	MAreal cosom;
	MAreal sinom;
	MAreal scale0;
	MAreal scale1;
	MAreal dummy;
	MAreal &out1;
	MAreal &out2;
	MAreal &out3;
	MAreal &out4;
	MAreal in1;
	long128 vec1;
	MAreal in1;
	MAreal dummy;
	long128 dummyVec;
	long128 result;
	MAreal &out4;
	MAreal &out3;
	MAreal &out2;
	MAreal &out1;
	long128 vec1;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	MAq *this;
	MAreal t;
	MAreal dummy;
	MAreal result;
	MAreal dummy;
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

CAR_DATA_D3P* CAR_DATA_D3P::CAR_DATA_D3P() {
	MAm4 *this;
	MAm4 *this;
}

void CCarHandling::sEngineExhaustFX::Reset() {
	int i;
}

void _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Simulation_Car_CHandling.cppKDaaaa() {}
