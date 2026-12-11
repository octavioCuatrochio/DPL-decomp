// STATUS: NOT STARTED

#include "CBikeHandling.h"

struct sBikeCreationData {
	uint32 version : 8;
	uint32 size : 8;
	uint32 hasvelocity : 1;
	uint32 pad16 : 15;
	sWheelState wheels[2];
};

struct sBikeReplaySnapshotData {
	sPhysicsObjectPositionVelocitySnapshot physics;
	sWheelState wheels[2];
	
	sBikeReplaySnapshotData& operator=();
	sBikeReplaySnapshotData();
	sBikeReplaySnapshotData();
	void linearinterpolate();
};

struct sBikeWheel {
	float susCompression;
	float prevSusCompression;
	int32 surfaceType;
	float pointVel;
	MAv4 wheelDispD3P;
	
	sBikeWheel& operator=();
	sBikeWheel();
	sBikeWheel();
	void Reset();
};

// warning: multiple differing types with the same name (size not equal)
struct sWheelSFX {
	CVSfxWheelSmoke *pWheelSmoke;
	CVSfxDust *pWheelDust;
	CSfxLeaves *pLeaves;
	CVSkidmark *pWheelSkids;
	
	sWheelSFX& operator=();
	sWheelSFX();
	sWheelSFX();
	void Draw();
	void Shutdown(CAutoPtr<ISFXServer,int> piMgr);
};

struct sExhaustFX {
	CVSfxExhaustSmoke *pExhaustSmoke[4];
	sCosmeticInfo Exhausts[4];
	uint nExhausts;
	
	sExhaustFX& operator=();
	sExhaustFX();
	sExhaustFX();
	void Reset();
	void Shutdown(CAutoPtr<ISFXServer,int> piMgr);
	void Stop();
	void Initialise();
};

struct CBikeHandling : IHandlingInternal {
private:
	sBikeWheel m_theWheels[2];
	PHobject *m_body;
	float m_accelInputRaw;
	float m_accelRamp;
	float m_throttle;
	bool m_brakeIsPressed;
	float m_steerInputRaw;
	float m_steerInput;
	float m_steerInputSlow;
	bool m_handBrakeInput;
	bool m_burnOutInput;
	float m_fBurnOutInput;
	float m_leanFBInput;
	float m_prevForwardVel;
	MAv4 m_prevLinearVel;
	float m_forwardVel;
	float m_linearVelMag;
	float m_actualSlideAngle;
	float m_steerAngle;
	float m_drawAngle;
	CEngineAndGearBox m_gearBox;
	CSinkingVehicleHandling m_sinking;
	float m_lateralSlideFactor[2];
	float m_maxSteerDiff;
	float m_maxSteerSlowDiff;
	float m_smokeAlpha;
	float m_dampYaw;
	MAv3 m_rearWheelRoadPos;
	bool m_hasDriver;
	bool m_hasEverHadDriver;
	bool m_wasCounterSteering;
	bool m_resetSteering;
	float m_prevWheelAngle;
	float m_prevFrontWheelSpeed;
	float m_prevRearWheelSpeed;
	MAv3 m_prevRearWheelRoadPos;
	sWheelSFX m_rearWheelSFX;
	sExhaustFX m_ExFX;
	CAutoPtr<ISFXServer,int> m_piSFXServer;
	CAutoPtr<IVehicleManager,int> m_piVehicleManager;
	bool m_bHitDynamic[2];
	bool m_bikeIsSunk;
	int m_wheelsInWaterCount;
	MAv4 m_prevNormal;
	MAv4 m_prevLateral;
	MAv4 m_prevLongitudinal;
	bool m_fromLeft;
	float m_lastGroundHeight;
	int m_FFindex;
	int m_SAindex;
	int m_HBindex;
	float m_stoppedLean;
	eBikeState m_state;
	float m_frontWheelAngleForAnim;
	float m_frontWheelAngleStart;
	float m_animTimer;
	float m_animTime;
	MAq m_animStartOrientation;
	MAq m_animFinalOrientation;
	MAv4 m_animCentre;
	eBikeMovementState m_movestate;
	ePhysicsState m_PhysicsState;
	float m_bored;
	CAutoPtr<IVehicle,int> m_piVehicleInternal;
	CAutoPtr<IVehicle,int> m_piVehicle;
	CAutoPtr<const IVehicleSpecification,int> m_piSpecification;
	static float m_fUpdateInterval;
	float m_fTimeSinceLastUpdate;
	float m_fDreaPhaseIn;
	bool m_bOverWater;
	bool m_bHaveBounced;
	eCheatSettings m_TrainingWheels;
	MAreal m_NitroRampTime;
	bool m_bNitro;
	sSedatePhysicsObject m_Rockabye;
	MAm4 m_m4PreviousMatrix;
	
public:
	CBikeHandling& operator=();
	CBikeHandling();
	CBikeHandling();
	/* vtable[1] */ virtual CBikeHandling(CBikeHandling*, int, void);
	/* vtable[2] */ virtual ELodHint GetLodHint();
	/* vtable[3] */ virtual void SetLodHint(ELodHint eLodHint);
	/* vtable[2] */ virtual SSizeAndAlignment GetReplaySnapshotSizeAndAlignment();
	/* vtable[3] */ virtual void SaveReplaySnapshot(void *pBuffer, unsigned int nSize);
	/* vtable[4] */ virtual void RestoreReplaySnapshot(void *pBuffer1, void *pBuffer2, float frac);
	/* vtable[2] */ virtual void ApplyPhysicsState(cMaskedSnapshot *pState);
	/* vtable[37] */ virtual bool Initialise(MAv4 v4Position, MAq qOrientation, CAutoPtr<const IVehicleSpecification,int> piSpecification);
	/* vtable[38] */ virtual bool Initialise();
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
	/* vtable[44] */ virtual void SetVehicle(CAutoPtr<IVehicle,int> piVehicle);
	/* vtable[45] */ virtual void UnSetVehicle();
	/* vtable[60] */ virtual PHobject* GetPhysicsObject();
	/* vtable[66] */ virtual void Draw(CAutoPtr<IViewport_Draw,int> piViewport, MAm4 &m4VehicleMatrix);
	/* vtable[46] */ virtual void SendManipulationPacket(SVehicleManipulationPacket &rPacket);
	/* vtable[2] */ virtual MAm4 GetMatrix(float t);
	/* vtable[3] */ virtual MAm4 GetMatrix();
	/* vtable[48] */ virtual void SaveCreationData(void *pData, sVehicleDataHeader &hdr);
	/* vtable[49] */ virtual size_t GetCreationDataSize();
	/* vtable[50] */ virtual uint32 GetCreationDataVersion();
	/* vtable[51] */ virtual void GetSoundData(VEHICLE_SOUND_DATA2 &soundData);
	/* vtable[47] */ virtual void Step();
	void StepSfx();
	/* vtable[2] */ virtual void UseAIOverrideHandling(eCheatSettings setting);
	void UpdatePhysicsValues();
	/* vtable[52] */ virtual void UseRecordedVehiclePhysics();
	/* vtable[53] */ virtual void SetEngineTweak();
	/* vtable[54] */ virtual void SetTractionTweak();
	/* vtable[55] */ virtual bool IsImmobilised();
	/* vtable[56] */ virtual bool MakeStatic();
	/* vtable[57] */ virtual bool MakeDynamic();
	/* vtable[58] */ virtual bool MakeInfiniteMass();
	/* vtable[59] */ virtual ePhysicsState GetPhysicsState();
	void GoToSleep(bool sleep);
	/* vtable[4] */ virtual MAv4 GetPosition();
	/* vtable[5] */ virtual MAq GetOrientation();
	/* vtable[6] */ virtual MAreal GetHeading();
	/* vtable[7] */ virtual MAreal GetSpeed();
	/* vtable[8] */ virtual MAv4 GetVelocity();
	/* vtable[9] */ virtual bool GetHandbrakeState();
	/* vtable[25] */ virtual MAreal GetFrontWheelSpeed();
	/* vtable[24] */ virtual MAreal GetRearWheelSpeed();
	/* vtable[29] */ virtual void GetWheelSuspensionCompressions(float *afCompressions);
	/* vtable[30] */ virtual bool GetWheelContactFrame(eWheelIndex i, MAm4 &out);
	/* vtable[31] */ virtual void GetAllWheelContactFrames(MAm4 *frame, bool *valid, float fStepFraction, bool dointerp);
	/* vtable[32] */ virtual void DonateWheelSuspensionCompressions();
	/* vtable[33] */ virtual void ActivateDirectPositioningWithSuspensionMode();
	/* vtable[26] */ virtual void GetWheelDrawOffsets(float *afCompressions);
	/* vtable[27] */ virtual MAreal GetWheelDrawAngle();
	/* vtable[28] */ virtual MAreal GetWheelAngle();
	/* vtable[20] */ virtual bool IsStopped();
	/* vtable[21] */ virtual eBikeState BikeGetState();
	/* vtable[23] */ virtual eBikeMovementState BikeGetMovementState();
	/* vtable[22] */ virtual bool GetBikeRiderData(sBikeRiderData &bikeData);
	/* vtable[10] */ virtual MAreal GetRPM();
	/* vtable[11] */ virtual MAreal GetEngineLoad();
	/* vtable[12] */ virtual MAreal IsSkidding(bool rearWheel);
	/* vtable[13] */ virtual bool IsLeftDoorOpen();
	/* vtable[14] */ virtual bool IsRightDoorOpen();
	/* vtable[15] */ virtual bool IsBraking();
	/* vtable[16] */ virtual bool IsEngineRunning();
	/* vtable[17] */ virtual bool IsReversing();
	/* vtable[18] */ virtual int32 GetSurfaceUnderWheel(eWheelIndex wheel);
	/* vtable[19] */ virtual bool IsSunk();
	/* vtable[34] */ virtual float GetUpdateFraction();
	/* vtable[35] */ virtual float GetUpdateRate();
	/* vtable[36] */ virtual bool IsOverWater();
private:
	float CalcTopSpeed();
	void SavePrevState();
	bool CoreInitialise(MAv4 position, MAq qOrientation, CAutoPtr<const IVehicleSpecification,int> piSpecification);
	bool TimeToUpdate();
	bool InitBike(CAutoPtr<const IVehicleSpecification,int> pSpec, MAv3 startpos, MAq orientation, PHcollisionModel *pColModel);
	bool FindSurfaceD3P(MAm4 &where, MAv4 *nearPoint, MAv4 *surfaceNormal, MAv4 *surfacePoint, PHobject **phitobj, int32 wheeli, bool canCrashBike, int32 *surfaceType, bool &doPoolWaterTest, int lineCheckType);
	void NormalBikePhysics();
	void CrashedBikePhysics();
	MAreal GetFrontWheelSpeedUninterpolated();
	MAreal GetRearWheelSpeedUninterpolated();
	PHushort GetLineCheckType();
	int IsFrontWheel(int w);
	int IsRearWheel(int w);
	MAv4 GetWheelOffset(int i);
	void ProcessInput();
	void CrashBike(bool forceCrash);
	MAreal UpdateDrawFraction();
	MAreal UpdateInterpolate(MAv3 &newval, MAv3 &oldval);
	MAreal UpdateInterpolate();
	MAv3 UpdateInterpolate();
	MAv3 UpdateInterpolate();
	MAm4 GetUninterpolatedMatrix();
	cVehicleProperties* GetHandlingProperties();
};

struct SHamsterObject_OnHeap<CBikeHandling,hamster::EFactoryType,EFactoryType_Bike_Handling,IHandling> {
	SHamsterObject_OnHeap<CBikeHandling,hamster::EFactoryType,EFactoryType_Bike_Handling,IHandling>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CBikeHandling,hamster::EFactoryType,EFactoryType_Bike_Handling,IHandling>,hamster::SHamsterObject_InCage<CBikeHandling,hamster::EFactoryType,EFactoryType_Bike_Handling,IHandling,ECageType_End> > : SHamsterObject_OnHeap<CBikeHandling,hamster::EFactoryType,EFactoryType_Bike_Handling,IHandling> {
};

struct CHamsterObject<CBikeHandling,hamster::EFactoryType,EFactoryType_Bike_Handling,IHandling,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CBikeHandling,hamster::EFactoryType,EFactoryType_Bike_Handling,IHandling>,hamster::SHamsterObject_InCage<CBikeHandling,hamster::EFactoryType,EFactoryType_Bike_Handling,IHandling,ECageType_End> > {
};

struct CFactory<CBikeHandling,EFactoryType_Bike_Handling,ECageType_End> : CHamsterObject<CBikeHandling,hamster::EFactoryType,EFactoryType_Bike_Handling,IHandling,ECageType_End> {
};

size_t sizeof_cbikehandling = 912;
float CBikeHandling::m_fUpdateInterval = 0.04f;

__vtbl_ptr_type CBikeHandling::IOverridePhysics virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::~CBikeHandling,
		/* .__delta2 = */ -12120
	},
	/* [2] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::ApplyPhysicsState,
		/* .__delta2 = */ 2504
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CBikeHandling::IAIHandlingOverride virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::~CBikeHandling,
		/* .__delta2 = */ -12120
	},
	/* [2] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::UseAIOverrideHandling,
		/* .__delta2 = */ 3496
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CBikeHandling::ISaveRestoreSnapshot virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::~CBikeHandling,
		/* .__delta2 = */ -12120
	},
	/* [2] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::GetReplaySnapshotSizeAndAlignment,
		/* .__delta2 = */ 2080
	},
	/* [3] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::SaveReplaySnapshot,
		/* .__delta2 = */ 2104
	},
	/* [4] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::RestoreReplaySnapshot,
		/* .__delta2 = */ 2200
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CBikeHandling::ILodHint virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::~CBikeHandling,
		/* .__delta2 = */ -12120
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::GetLodHint,
		/* .__delta2 = */ 2024
	},
	/* [3] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::SetLodHint,
		/* .__delta2 = */ 2032
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CBikeHandling virtual table[69] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::~CBikeHandling,
		/* .__delta2 = */ -12120
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::GetMatrix,
		/* .__delta2 = */ 23296
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::GetMatrix,
		/* .__delta2 = */ 23336
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::GetPosition,
		/* .__delta2 = */ 23752
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::GetOrientation,
		/* .__delta2 = */ 23816
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::GetHeading,
		/* .__delta2 = */ 23848
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::GetSpeed,
		/* .__delta2 = */ 23920
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::GetVelocity,
		/* .__delta2 = */ 23928
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::GetHandbrakeState,
		/* .__delta2 = */ 23984
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::GetRPM,
		/* .__delta2 = */ 24296
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::GetEngineLoad,
		/* .__delta2 = */ 24328
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::IsSkidding,
		/* .__delta2 = */ 616
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::IsLeftDoorOpen,
		/* .__delta2 = */ 3760
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::IsRightDoorOpen,
		/* .__delta2 = */ 3768
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::IsBraking,
		/* .__delta2 = */ 24360
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::IsEngineRunning,
		/* .__delta2 = */ 24416
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::IsReversing,
		/* .__delta2 = */ 24528
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::GetSurfaceUnderWheel,
		/* .__delta2 = */ 24624
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::IsSunk,
		/* .__delta2 = */ 3776
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::IsStopped,
		/* .__delta2 = */ 3720
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::BikeGetState,
		/* .__delta2 = */ 23176
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::GetBikeRiderData,
		/* .__delta2 = */ 23192
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::BikeGetMovementState,
		/* .__delta2 = */ 23184
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::GetRearWheelSpeed,
		/* .__delta2 = */ 16
	},
	/* [25] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::GetFrontWheelSpeed,
		/* .__delta2 = */ 23992
	},
	/* [26] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::GetWheelDrawOffsets,
		/* .__delta2 = */ 24184
	},
	/* [27] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::GetWheelDrawAngle,
		/* .__delta2 = */ 24224
	},
	/* [28] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::GetWheelAngle,
		/* .__delta2 = */ 24240
	},
	/* [29] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::GetWheelSuspensionCompressions,
		/* .__delta2 = */ 24120
	},
	/* [30] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::GetWheelContactFrame,
		/* .__delta2 = */ 3656
	},
	/* [31] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::GetAllWheelContactFrames,
		/* .__delta2 = */ 3664
	},
	/* [32] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::DonateWheelSuspensionCompressions,
		/* .__delta2 = */ 3704
	},
	/* [33] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::ActivateDirectPositioningWithSuspensionMode,
		/* .__delta2 = */ 3712
	},
	/* [34] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::GetUpdateFraction,
		/* .__delta2 = */ 3784
	},
	/* [35] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::GetUpdateRate,
		/* .__delta2 = */ 3808
	},
	/* [36] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::IsOverWater,
		/* .__delta2 = */ 3840
	},
	/* [37] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::Initialise,
		/* .__delta2 = */ 22928
	},
	/* [38] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::Initialise,
		/* .__delta2 = */ -11936
	},
	/* [39] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::MsgBikeGetOn,
		/* .__delta2 = */ -11040
	},
	/* [40] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::MsgBikeGetOff,
		/* .__delta2 = */ -10488
	},
	/* [41] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::MsgBikePickUp,
		/* .__delta2 = */ -9912
	},
	/* [42] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::MsgBikeSetLeanSide,
		/* .__delta2 = */ -8264
	},
	/* [43] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::MsgBikeRiderBailed,
		/* .__delta2 = */ 23040
	},
	/* [44] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::SetVehicle,
		/* .__delta2 = */ 3328
	},
	/* [45] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::UnSetVehicle,
		/* .__delta2 = */ 3344
	},
	/* [46] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::SendManipulationPacket,
		/* .__delta2 = */ -7680
	},
	/* [47] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::Step,
		/* .__delta2 = */ -5912
	},
	/* [48] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::SaveCreationData,
		/* .__delta2 = */ -6672
	},
	/* [49] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::GetCreationDataSize,
		/* .__delta2 = */ -7016
	},
	/* [50] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::GetCreationDataVersion,
		/* .__delta2 = */ 3488
	},
	/* [51] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::GetSoundData,
		/* .__delta2 = */ 240
	},
	/* [52] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::UseRecordedVehiclePhysics,
		/* .__delta2 = */ 3600
	},
	/* [53] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::SetEngineTweak,
		/* .__delta2 = */ 3608
	},
	/* [54] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::SetTractionTweak,
		/* .__delta2 = */ 3616
	},
	/* [55] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::IsImmobilised,
		/* .__delta2 = */ 3624
	},
	/* [56] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::MakeStatic,
		/* .__delta2 = */ 3632
	},
	/* [57] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::MakeDynamic,
		/* .__delta2 = */ 3640
	},
	/* [58] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::MakeInfiniteMass,
		/* .__delta2 = */ 23440
	},
	/* [59] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::GetPhysicsState,
		/* .__delta2 = */ 3648
	},
	/* [60] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::GetPhysicsObject,
		/* .__delta2 = */ 24912
	},
	/* [61] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::MsgDriverInVehicle,
		/* .__delta2 = */ 2624
	},
	/* [62] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::MsgEngineOnAlready,
		/* .__delta2 = */ 2664
	},
	/* [63] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::ResetWheels,
		/* .__delta2 = */ 2808
	},
	/* [64] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::Teleport,
		/* .__delta2 = */ 3032
	},
	/* [65] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::NotifyTeleport,
		/* .__delta2 = */ 3128
	},
	/* [66] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBikeHandling::Draw,
		/* .__delta2 = */ 2488
	},
	/* [67] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IHandlingInternal::ActivateCollisionClamp,
		/* .__delta2 = */ 1560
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

CFactory<CBikeHandling,EFactoryType_Bike_Handling,ECageType_End> factory_bike_Handling;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CBikeHandling::~CBikeHandling(int __in_chrg) {
	IHandlingInternal *this;
	int __in_chrg;
	int __in_chrg;
	IHandling *this;
	IQueryHandling *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

bool CBikeHandling::Initialise(void *pData, CAutoPtr<const IVehicleSpecification,int> piSpecification) {
	sPhysicsObjectPositionCreationState *pPPData;
	sPhysicsObjectVelocityCreationState *pVPData;
	sBikeCreationData nCData;
	sPhysicsObjectPositionCreationState nPPData;
	sPhysicsObjectVelocityCreationState nVPData;
	MAv4 linearVel;
	MAm4 where;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal w;
	MAreal w;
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
	PHobject *pObj;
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
	MAreal result;
	MAreal result;
}

void CBikeHandling::MsgBikeGetOn(bool fromLeft, float duration) {
	MAm4 where;
	MAm4 finalWhere;
	MAq rotQ;
	uint128_t t1;
	uint128_t t2;
	MAreal halfTheta;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
	uint128_t t1;
	uint128_t t2;
	MAreal halfTheta;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
}

void CBikeHandling::MsgBikeGetOff(bool fromLeft, float duration) {
	MAm4 where;
	MAm4 finalWhere;
	MAq rotQ;
	uint128_t t1;
	uint128_t t2;
	MAreal halfTheta;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
	uint128_t t1;
	uint128_t t2;
	MAreal halfTheta;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
}

void CBikeHandling::MsgBikePickUp(bool fromLeft, float duration) {
	MAm4 where;
	MAv4 normDir;
	MAv4 longDir;
	MAv4 latDir;
	MAv4 frontWheelPos;
	MAv4 frontSurfacePoint;
	PHobject *phitobj;
	MAv4 normalDirection;
	bool dummy;
	MAv4 rearWheelPos;
	MAv4 rearSurfacePoint;
	MAm4 finalWhere;
	MAq rotQ;
	MAm4 *this;
	uint128_t t1;
	uint128_t t2;
	CBikeHandling *this;
	uint128_t t1;
	uint128_t t2;
	MAv4 flat;
	MAreal result;
	MAreal dummy;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	uint128_t t1;
	uint128_t t1;
	uint128_t t2;
	MAreal halfTheta;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
	uint128_t t1;
	uint128_t t2;
	MAreal halfTheta;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
}

void CBikeHandling::MsgBikeSetLeanSide(bool left, float duration) {
	MAm4 where;
	MAm4 finalWhere;
	MAq rotQ;
	uint128_t t1;
	uint128_t t2;
	MAreal halfTheta;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
	uint128_t t1;
	uint128_t t2;
	MAreal halfTheta;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
}

void CBikeHandling::SendManipulationPacket(SVehicleManipulationPacket &rPacket) {
	SVehicleManipulationPacket *this;
	MAreal fRWspeed;
	MAv3 LV;
	MAreal speed;
	MAreal result;
	MAv3 dummy;
}

size_t CBikeHandling::GetCreationDataSize() {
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

void CBikeHandling::SaveCreationData(void *pData, sVehicleDataHeader &hdr) {
	sPhysicsObjectVelocityCreationState caraux;
	void *place;
	sBikeCreationData *this;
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

void CBikeHandling::Step() {
	cVehicleProperties *params;
	ELodType lod;
	MAv3 LV;
	MAv3 AV;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAm4 temp;
	MAv4 axis;
	cVehicleProperties *params;
	MAreal susmodf;
	MAreal susmodb;
	MAreal ang;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	CBikeHandling *this;
	MAreal oldval;
	CBikeHandling *this;
	MAreal oldval;
	CBikeHandling *this;
	MAreal halfTheta;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
	uint128_t t1;
	uint128_t t2;
	MAm4 result;
	CBikeHandling *this;
	MAreal newval;
	MAreal oldval;
	CBikeHandling *this;
	MAreal oldval;
	MAreal newval;
	CBikeHandling *this;
	CBikeHandling *this;
	MAreal newval;
	MAreal oldval;
	CBikeHandling *this;
	MAreal oldval;
	MAreal newval;
	CBikeHandling *this;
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
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal dummy;
	MAreal sine;
	MAreal fResult;
	MAreal cosine;
	MAreal fResult;
	MAreal x;
	MAreal x;
	MAv3 LV;
	MAreal speed;
	MAreal bumpyride;
	MAreal result;
	MAv3 dummy;
	MAreal y;
	MAreal y;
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

void CBikeHandling::StepSfx() {
	int32 surface;
	MAv3 pos;
	bool bDust;
	bool bGrass;
	bool bMud;
	CBikeHandling *this;
	CBikeHandling *this;
	CBikeHandling *this;
	MAreal dummy;
	MAreal dummy;
	IVehicle *p;
	CSfxWheelSmoke *this;
	CParticlesEmitter *this;
	MAv3 *this;
	CSfxWheelSmoke *this;
	float fPositionX;
	float fPositionY;
	float fPositionZ;
	float fPositionZ;
	float fPositionY;
	float fPositionX;
	CParticlesEmitter *this;
	CParticlesEmitter *this;
	IVehicle *p;
	CParticlesEmitter *this;
	CSfxWheelDust *this;
	CParticlesEmitter *this;
	CSfxWheelDust *this;
	CParticlesEmitter *this;
	MAm4 where;
	MAv4 dir;
	MAreal dummy;
	MAv3 *this;
	MAv4 *this;
	CParticlesEmitter *this;
	IVehicle *p;
	MAm4 m4Transform;
	MAv3 *this;
	IVehicle *p;
	float alpha;
	CVSkidmark *this;
	MAreal alpha;
	IVehicleSpecification *p;
	IVehicleSpecification *p;
	CBikeHandling *this;
	MAv3 LV;
	bool bExhaust;
	float exhaustalpha;
	MAv3 dummy;
	MAreal result;
	MAreal result;
	MAv3 dummy;
	int i;
	IVehicle *p;
	CParticlesEmitter *this;
	IVehicleDamagePart *pDPexh;
	MAm4 partTM;
	MAv4 pos;
	MAv4 dir;
	CSfxExhaustSmoke *this;
	CParticlesEmitter *this;
	CBikeHandling *this;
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
}

MAreal CBikeHandling::GetRearWheelSpeed() {
	CBikeHandling *this;
	cVehicleProperties *params;
	cVehicleProperties *this;
	cVehicleProperties *this;
	CBikeHandling *this;
	MAreal oldval;
	CBikeHandling *this;
	MAreal oldval;
	CBikeHandling *this;
}

void CBikeHandling::GetSoundData(VEHICLE_SOUND_DATA2 &soundData) {
	CBikeHandling *this;
	CBikeHandling *this;
	CBikeHandling *this;
	int i;
	CBikeHandling *this;
}

MAreal CBikeHandling::IsSkidding(bool rearWheel) {
	cVehicleProperties *params;
	float sa;
	float s;
	float maxSkid;
	MAreal x;
	cVehicleProperties *this;
	cVehicleProperties *this;
}

void CBikeHandling::SavePrevState() {
	CBikeHandling *this;
	float v;
	MAreal x;
	CBikeHandling *this;
	cVehicleProperties *params;
	cVehicleProperties *this;
	cVehicleProperties *this;
}

bool CBikeHandling::CoreInitialise(MAv4 position, MAq qOrientation, CAutoPtr<const IVehicleSpecification,int> piSpecification) {
	cVehicleProperties *params;
	int ffindex;
	SEngineAndGearBoxConfig gc;
	CBikeHandling *this;
	cVehicleProperties *params;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	eWheelIndex wheels[2];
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
}

void CBikeHandling::Draw(CAutoPtr<IViewport_Draw,int> piViewport, MAm4 &m4VehicleMatrix) {
	MAv4 pos;
	CBikeHandling *this;
	CBikeHandling *this;
	CBikeHandling *this;
	MAreal dummy;
	MAreal dummy;
	MAv4 *this;
	STerrainInformation *pResult;
	MAreal x;
}

bool CBikeHandling::FindSurfaceD3P(MAm4 &where, MAv4 *nearPoint, MAv4 *surfaceNormal, MAv4 *surfacePoint, PHobject **phitobj, int32 wheeli, bool canCrashBike, int32 *surfaceType, bool &doPoolWaterTest, int lineCheckType) {
	int32 *surfaceType;
	bool &doPoolWaterTest;
	PHLineCollisionParameters stuff;
	PHLineCollisionResult result;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	uint128_t t1;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

bool CBikeHandling::InitBike(CAutoPtr<const IVehicleSpecification,int> pSpec, MAv3 startpos, MAq orientation, PHcollisionModel *pColModel) {
	cVehicleProperties *params;
	float itx;
	float ity;
	float itz;
	MAv3 massTensor;
	MAv3 zero;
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
	uint128_t t1;
	uint128_t t2;
}

void CBikeHandling::NormalBikePhysics() {
	bool doPoolWaterTest;
	cVehicleProperties *params;
	MAv4 impulse;
	MAv4 twist;
	MAm4 where;
	MAv4 linearVel;
	MAv4 angularVel;
	MAv4 forceNormal[2];
	float forceLateralMag[2];
	MAv4 forceLongitudinal[2];
	MAv4 wheelPos[2];
	MAv4 normalDirection[2];
	MAv4 lateralDirection[2];
	MAv4 longitudinalDirection[2];
	MAv4 susForce[2];
	float newCompression[2];
	PHobject *collisionObject[2];
	MAv4 surfacePoint[2];
	PHushort type;
	float grav;
	float angVelPitch;
	float angVelRoll;
	float angVelYaw;
	float acceleration;
	float kickcivsoffeasierfactor;
	float deltaLatVel;
	float deltaNormVel;
	float deltaLongVel;
	float longThresh;
	float latThresh;
	float normThresh;
	CBikeHandling *this;
	int i;
	float norm;
	uint128_t t1;
	uint128_t t2;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	uint128_t t1;
	uint128_t t2;
	CBikeHandling *this;
	int w;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal dummy;
	float result;
	int128_t vec1;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	CBikeHandling *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal y;
	MAreal y;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAv4 lvn;
	MAreal result;
	MAreal dummy;
	MAreal result;
	MAreal fResult;
	MAreal fResult;
	cVehicleProperties *this;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	float wheelieTwist;
	int biggerWheelie;
	float wheelieDamp;
	float stoppieTwist;
	bool needToClipYaw;
	float yawClip;
	bool needToClipPitch;
	float maxTwistYaw;
	float excessTwist;
	MAv3 imp;
	MAv3 twit;
	int i;
	float kPart;
	float suspensionVel;
	float dampPart;
	float forceSuspensionMag;
	MAv4 normalDir;
	MAv4 pointVel;
	float wheelLatVel;
	bool punctured;
	float teflon;
	MAv4 totalTyreForce;
	MAv4 forceLong;
	uint128_t t1;
	uint128_t t2;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	ePhysicsMaterials surface;
	MAv4 flatNorm;
	MAv4 flatUp;
	MAv4 *this;
	MAv4 *this;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal s;
	MAreal dummy;
	MAreal result;
	MAv3 objVel;
	MAv3 objAngVel;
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
	cVehicleProperties *this;
	float brakeInput;
	CBikeHandling *this;
	int w;
	float vel;
	MAreal s;
	MAreal dummy;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal dummy;
	CBikeHandling *this;
	int w;
	float accelInput;
	float speed;
	float speedScale;
	float nitroramp;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal s;
	MAreal dummy;
	MAreal s;
	MAreal dummy;
	MAreal dummy;
	CBikeHandling *this;
	int w;
	MAreal dummy;
	MAreal dummy;
	CBikeHandling *this;
	int w;
	MAreal x;
	float stop;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal x;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal s;
	MAreal dummy;
	MAreal dummy;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal dummy;
	cVehicleProperties *this;
	cVehicleProperties *this;
	float spinAmount;
	MAreal x;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal dummy;
	CBikeHandling *this;
	int w;
	MAreal x;
	CBikeHandling *this;
	int w;
	float rearSurfaceFactor;
	float paramMinRange;
	float paramMaxRange;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal dummy;
	MAreal dummy;
	MAreal s;
	MAreal dummy;
	MAv4 result;
	MAreal s;
	MAreal dummy;
	MAreal result;
	MAreal dummy;
	CBikeHandling *this;
	int w;
	MAv4 *this;
	MAv4 &rhs;
	MAreal result;
	MAreal dummy;
	MAreal result;
	MAreal dummy;
	MAv3 objPos;
	MAv3 reactforce;
	MAreal massdiff;
	MAv3 &rhs;
	MAv3 *this;
	MAreal dummy;
	MAreal dummy;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	float resistance;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal s;
	MAreal dummy;
	MAreal s;
	MAreal dummy;
	float actualLean;
	float desiredLean;
	bool hackUseSlideLeanAngle;
	float slideLeanAngle;
	float t;
	float leanDiff;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal x;
	MAreal x;
	MAreal x;
	MAreal x;
	float amountOfSlideLeanToUse;
	cVehicleProperties *this;
	cVehicleProperties *this;
	float wheelieStoppieFactor;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal x;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal s;
	MAreal dummy;
	MAreal s;
	MAreal dummy;
	MAreal dummy;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal dummy;
	float a;
	float speedFactor;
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
	MAreal s;
	MAreal dummy;
	MAreal result;
	MAreal dummy;
	MAreal result;
	MAreal result;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal s;
	MAreal dummy;
	float a;
	float speedFactor;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	float vel;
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
	MAreal s;
	MAreal dummy;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAm3 mt;
	MAv3 am;
	MAreal s;
	MAreal dummy;
	MAreal s;
	MAreal dummy;
	MAreal s;
	MAreal dummy;
	float twistYaw;
	MAreal s;
	MAreal dummy;
	MAreal result;
	MAreal dummy;
	MAreal s;
	MAreal dummy;
	MAreal dummy;
	float leanFBFactor;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal dummy;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal dummy;
	MAreal dummy;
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
	MAreal x;
	float altitude;
	float upVel;
	MAv3 imp;
	MAv3 twit;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal dummy;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal dummy;
	MAreal dummy;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal dummy;
	MAreal dummy;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal dummy;
	float time;
	MAv4 wheelOffset;
	MAq newOrientation;
	MAv4 diff;
	MAv3 newPosition;
	MAv3 *this;
}

void CBikeHandling::CrashedBikePhysics() {
	bool doPoolWaterTest;
	cVehicleProperties *params;
	MAv4 impulse;
	MAv4 twist;
	MAm4 where;
	MAv4 linearVel;
	MAv4 angularVel;
	MAv4 forceNormal[2];
	MAv4 forceLateral[2];
	MAv4 forceLongitudinal[2];
	MAv4 wheelPos[2];
	MAv4 normalDirection[2];
	MAv4 lateralDirection[2];
	MAv4 longitudinalDirection[2];
	MAv4 susForce[2];
	float newCompression[2];
	PHushort type;
	float grav;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	CBikeHandling *this;
	int i;
	MAv4 surfacePoint;
	PHobject *phitobj;
	uint128_t t1;
	uint128_t t2;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	uint128_t t1;
	uint128_t t2;
	CBikeHandling *this;
	int w;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal dummy;
	float result;
	int128_t vec1;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal result;
	MAreal result;
	MAreal result;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal y;
	MAreal y;
	uint128_t t1;
	uint128_t t2;
	MAv4 dampLinearVel;
	MAv3 imp;
	MAv3 twit;
	CBikeHandling *this;
	CBikeHandling *this;
	float kPart;
	float suspensionVel;
	float dampPart;
	float forceSuspensionMag;
	float forceLateralMag;
	bool punctured;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal s;
	MAreal dummy;
	MAreal result;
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
	MAreal s;
	MAreal dummy;
	CBikeHandling *this;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	MAreal x;
	float amount;
	MAreal s;
	MAreal dummy;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal dummy;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal dummy;
	float altitude;
	float upVel;
	MAv4 dampLinearVel;
	MAv3 imp;
	MAv3 twit;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal dummy;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal dummy;
}

MAv4 CBikeHandling::GetWheelOffset(int i) {
	float radiusTube;
	float radiusWheel;
	cVehicleProperties *params;
	MAm4 localToWorld;
	MAv4 offsetHubToTube;
	float RadiusTube;
	bool punctured;
	MAv4 offsetTubeToGroundInWorld;
	MAm4 wToLocal;
	MAv4 OffsetBikeToContactPatch;
	CBikeHandling *this;
	int w;
	float angleScaleDown;
	float leanScaleDown;
	MAreal x;
	MAreal x;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAv4 *this;
	CBikeHandling *this;
	int w;
	MAv4 *this;
}

void CBikeHandling::ProcessInput() {
	cVehicleProperties *params;
	float steerInputRaw2;
	float steerInputRaw15;
	float flickFactor;
	float steerDiff;
	float steerSlowDiff;
	float newAngle;
	float abVel;
	float drawAngle;
	float usualAngle;
	float scaleDownMoreQuickly;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal x;
	MAreal x;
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
	cVehicleProperties *this;
	MAreal x;
	MAreal x;
	MAreal x;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal x;
	float factor;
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
	float bigAngle;
	float blendFactor;
	MAreal x;
}

void CBikeHandling::CrashBike(bool forceCrash) {}

float CBikeHandling::CalcTopSpeed() {
	cVehicleProperties *params;
	MAcubic zx;
	float a;
	float b;
	float d;
	CBikeHandling *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal a;
	MAreal b;
	MAreal d;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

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

void MAm4::setXRotation(MAreal theta) {
	MAm4 *this;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void MAm4::getTranspose(MAm4 &rhs) {
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void MAm4::initFromQandV3(MAq &q, MAv3 v) {
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

MAq MAq::construct(MAm4 &m) {
	MAq result;
	MAreal trace;
	MAreal s;
	MAq dummy;
	MAreal m_00;
	MAreal m_11;
	MAreal m_22;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void MAm3::getInverse(MAm3 &rhs) {
	MAreal invDet;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAv3 dummy;
	MAreal result;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAreal s;
	MAreal dummy;
	MAm3 *this;
	MAm3 *this;
	MAreal s;
	MAm3 *this;
	MAm3 *this;
	MAreal s;
	MAm3 *this;
	MAm3 &rhs;
}

MAint maSolveCubic(MAcubic *eqn) {
	MAreal q;
	MAreal r;
	MAreal a0;
	MAreal a1;
	MAreal a2;
	MAreal temp;
	MAreal mag;
	MAreal theta;
	MAreal s1re;
	MAreal s1im;
	MAreal s2re;
	MAreal s2im;
	MAcubic *cube;
	MAcubic *cube;
	MAcubic *cube;
	MAcubic *cube;
	MAcubic *cube;
	MAcubic *cube;
	MAreal x;
	MAreal x;
	MAreal x;
	MAreal guess;
	union {
		MAreal F;
		uint32_t I;
	} as;
	MAreal x;
	MAreal x;
	MAreal x;
	MAreal guess;
	union {
		MAreal F;
		uint32_t I;
	} as;
	MAcubic *cube;
	MAcubic *cube;
	MAreal x;
	MAreal x;
	MAreal guess;
	union {
		MAreal F;
		uint32_t I;
	} as;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	MAcubic *cube;
	MAcubic *cube;
	MAcubic *cube;
	MAcubic *cube;
}

void IHandlingInternal::ActivateCollisionClamp() {}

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

ELodHint CBikeHandling::GetLodHint() {}

void CBikeHandling::SetLodHint(ELodHint eLodHint) {}

SSizeAndAlignment CBikeHandling::GetReplaySnapshotSizeAndAlignment() {
	SSizeAndAlignment *this;
}

void CBikeHandling::SaveReplaySnapshot(void *pBuffer, unsigned int nSize) {
	sBikeReplaySnapshotData *pData;
	int i;
}

void CBikeHandling::RestoreReplaySnapshot(void *pBuffer1, void *pBuffer2, float frac) {
	sBikeReplaySnapshotData interm;
	sBikeReplaySnapshotData *pData;
	sBikeReplaySnapshotData &data1;
	sBikeReplaySnapshotData &data2;
	float frac;
	float ifrac;
	sPhysicsObjectPositionVelocitySnapshot *this;
	PHobject *pObj;
}

void CBikeHandling::ApplyPhysicsState(cMaskedSnapshot *pState) {}

CAutoPtr<const IVehicleSpecification,int> CBikeHandling::GetSpecification() {}

void CBikeHandling::MsgDriverInVehicle(bool inVehicle) {}

void CBikeHandling::MsgEngineOnAlready() {
	MAv3 forwardVel;
	uint justincase;
	MAreal result;
	MAv3 dummy;
}

void CBikeHandling::ResetWheels() {
	MAm4 id;
}

void CBikeHandling::Teleport(MAv4 position, MAq orientation, MAv4 velocity) {}

void CBikeHandling::NotifyTeleport(bool shorthop) {
	MAv3 velocity;
	MAm4 where;
	MAreal result;
}

void CBikeHandling::SetVehicle(CAutoPtr<IVehicle,int> piVehicle) {}

void CBikeHandling::UnSetVehicle() {
	sWheelSFX *this;
}

uint32 CBikeHandling::GetCreationDataVersion() {}

void CBikeHandling::UseAIOverrideHandling(eCheatSettings setting) {}

void CBikeHandling::UpdatePhysicsValues() {
	cVehicleProperties *params;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
}

void CBikeHandling::UseRecordedVehiclePhysics() {}

void CBikeHandling::SetEngineTweak() {}

void CBikeHandling::SetTractionTweak() {}

bool CBikeHandling::IsImmobilised() {}

bool CBikeHandling::MakeStatic() {}

bool CBikeHandling::MakeDynamic() {}

ePhysicsState CBikeHandling::GetPhysicsState() {}

bool CBikeHandling::GetWheelContactFrame(eWheelIndex i, MAm4 &out) {}

void CBikeHandling::GetAllWheelContactFrames(MAm4 *frame, bool *valid, float fStepFraction, bool dointerp) {}

void CBikeHandling::DonateWheelSuspensionCompressions() {}

void CBikeHandling::ActivateDirectPositioningWithSuspensionMode() {}

bool CBikeHandling::IsStopped() {}

bool CBikeHandling::IsLeftDoorOpen() {}

bool CBikeHandling::IsRightDoorOpen() {}

bool CBikeHandling::IsSunk() {}

float CBikeHandling::GetUpdateFraction() {}

float CBikeHandling::GetUpdateRate() {}

bool CBikeHandling::IsOverWater() {}

PHushort CBikeHandling::GetLineCheckType() {}

int CBikeHandling::IsFrontWheel(int w) {}

int CBikeHandling::IsRearWheel(int w) {}

MAreal CBikeHandling::UpdateDrawFraction() {}

MAreal CBikeHandling::UpdateInterpolate(MAreal newval, MAreal oldval, MAreal frac) {}

MAreal CBikeHandling::UpdateInterpolate(MAreal newval, MAreal oldval) {}

MAv3 CBikeHandling::UpdateInterpolate(MAv3 &newval, MAv3 &oldval, MAreal frac) {
	MAreal s;
	MAreal dummy;
	MAreal dummy;
}

MAv3 CBikeHandling::UpdateInterpolate(MAv3 &newval, MAv3 &oldval) {
	MAreal dummy;
	MAreal dummy;
}

void CreateInPlace_CBikeHandling(void *pmemory) {}

bool CBikeHandling::Initialise(MAv4 v4Position, MAq qOrientation, CAutoPtr<const IVehicleSpecification,int> piSpecification) {
	float afCompressions[8];
}

void CBikeHandling::MsgBikeRiderBailed() {}

eBikeState CBikeHandling::BikeGetState() {}

eBikeMovementState CBikeHandling::BikeGetMovementState() {}

bool CBikeHandling::GetBikeRiderData(sBikeRiderData &bikeData) {}

MAm4 CBikeHandling::GetMatrix() {}

MAm4 CBikeHandling::GetMatrix(float t) {}

bool CBikeHandling::MakeInfiniteMass() {
	bool bOKToMakeHackHeavy;
}

void CBikeHandling::GoToSleep(bool sleep) {}

MAv4 CBikeHandling::GetPosition() {
	MAm4 transform;
}

MAq CBikeHandling::GetOrientation() {}

MAreal CBikeHandling::GetHeading() {
	MAm4 temp;
}

MAreal CBikeHandling::GetSpeed() {}

MAv4 CBikeHandling::GetVelocity() {}

bool CBikeHandling::GetHandbrakeState() {}

MAreal CBikeHandling::GetRearWheelSpeedUninterpolated() {
	cVehicleProperties *params;
	cVehicleProperties *this;
	cVehicleProperties *this;
}

MAreal CBikeHandling::GetFrontWheelSpeedUninterpolated() {
	float v;
	MAreal x;
}

MAreal CBikeHandling::GetFrontWheelSpeed() {
	CBikeHandling *this;
	float v;
	MAreal x;
	CBikeHandling *this;
	MAreal oldval;
	CBikeHandling *this;
	MAreal oldval;
	CBikeHandling *this;
}

void CBikeHandling::GetWheelSuspensionCompressions(float *afCompressions) {}

void CBikeHandling::GetWheelDrawOffsets(float *afCompressions) {}

MAreal CBikeHandling::GetWheelDrawAngle() {}

MAreal CBikeHandling::GetWheelAngle() {}

MAreal CBikeHandling::GetRPM() {}

MAreal CBikeHandling::GetEngineLoad() {}

bool CBikeHandling::IsBraking() {}

bool CBikeHandling::IsEngineRunning() {
	cVehicleProperties *params;
	cVehicleProperties *this;
	cVehicleProperties *this;
}

bool CBikeHandling::IsReversing() {}

int32 CBikeHandling::GetSurfaceUnderWheel(eWheelIndex wheel) {}

MAm4 CBikeHandling::GetUninterpolatedMatrix() {}

bool CBikeHandling::TimeToUpdate() {}

PHobject* CBikeHandling::GetPhysicsObject() {}

cVehicleProperties* CBikeHandling::GetHandlingProperties() {}

creator_function_return_type hamster::CHamsterObjectCreator<CBikeHandling, IHandling>::Create() {}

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

CBikeHandling* CBikeHandling::CBikeHandling() {
	IHandlingInternal *this;
	IHandling *this;
	IQueryHandling *this;
	IInterface *this;
	sExhaustFX *this;
	uint128_t t1;
	uint128_t t2;
}

void CBikeHandling::sExhaustFX::Shutdown(CAutoPtr<ISFXServer,int> piMgr) {}

void CBikeHandling::sExhaustFX::Stop() {
	CParticlesEmitter *this;
}

void CBikeHandling::sExhaustFX::Reset() {
	int i;
}

void _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Simulation_Bike_CBikeHandling.cppOSaaaa() {}
