// STATUS: NOT STARTED

#ifndef PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_VEHICLE_CVEHICLESPECIFICATION_H
#define PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_VEHICLE_CVEHICLESPECIFICATION_H

typedef MMmodelList PHmodelList;

enum ePartType {
	PT_UNDEFINED = 0,
	PT_PANEL = 1,
	PT_WHEEL = 2,
	PT_COSMETIC = 3,
	PT_HEADER = 4,
	PT_FRAGMENT = 5,
	PT_SKID = 6,
	PT_TRACK = 7,
	PT_LAMP = 8,
	PT_SHADOW = 9,
	PT_INVALID = 10,
	PT_MOVINGPART = 31,
	PT_PANEL_BIT = 1,
	PT_WHEEL_BIT = 2,
	PT_COSMETIC_BIT = 4,
	PT_HEADER_BIT = 8,
	PT_FRAGMENT_BIT = 16,
	PT_SKID_BIT = 32,
	PT_TRACK_BIT = 64,
	PT_LAMP_BIT = 128,
	PT_SHADOW_BIT = 256,
	PT_INVALID_BIT = 512,
	PT_MOVINGPART_BIT = 1073741824
};

enum eVehicleType {
	eVehicleType_None = 0,
	eVehicleType_Car = 1,
	eVehicleType_Truck = 2,
	eVehicleType_SportsBike = 3,
	eVehicleType_Boat = 4,
	eVehicleType_RigTruck = 5,
	eVehicleType_RigTrailer = 6,
	eVehicleType_CarrierTruck = 7,
	eVehicleType_Forklift = 8,
	eVehicleType_RoadBike = 9,
	eVehicleType_Moped = 10,
	eVehicleType_Crane = 11,
	eVehicleType_TowTruck = 12,
	eVehicleType_Tank = 13,
	eVehicleType_Bike = 3,
	eVehicleType_NumTypes = 4
};

struct SOldVehicleHierarchyPart {
	uint16 m_eType;
	uint16 m_eSubType;
	uint16 m_uiParentIndex;
	uint16 m_uiChildIndex;
	uint16 m_uiSiblingIndex;
	uint16 m_ModelHandle;
	uint16 m_PhysicsModelRef;
	uint16 pad;
	MAm4 m_m4Transform;
};

struct sVehicleExtraPhysicsData {
	MAm4 DSTrans;
	MAm4 DSPhysTrans;
	MAv3 DSMOI;
	float DSmass;
	unsigned int pad[3];
};

struct SNewVehicleHierarchyHeader : SOldVehicleHierarchyHeader {
	uint16 m_uiNumMarkerPoints;
	uint16 m_uiNumMovingParts;
	uint16 m_uiNumDamagingParts;
	uint16 m_uiNumInstanceParts;
	short unsigned int pad16[4];
};

struct SNewVehicleHierarchyMovingPart {
	MAv4 m_RotationPos;
	MAv4 m_RotationAxis;
};

struct SNewVehicleHierarchyMarkerPoint {
	MAv4 m_Pos;
	MAq m_Rotation;
};

struct SNewVehicleHierarchyInstancePart {
	MAm4 m_Trans;
};

struct IGetDriveType : IInterface {
	IGetDriveType& operator=();
	IGetDriveType();
	IGetDriveType();
	/* vtable[1] */ virtual IGetDriveType(IGetDriveType*, int, void);
	/* vtable[2] */ virtual Type GetDriveType();
};

struct sCosmeticInfo {
	MAv4 pos;
	int32 DPID;
	int32 PID;
	bool ispresent;
};

struct sLampInfo {
	sCosmeticInfo info;
	ePartSubType type;
	bool canblur;
};

struct sPanelWindowInfo {
	MAv4 window[4];
	bool haswindow;
};

struct sVisitNode {
	uint32 part;
	uint32 pop;
};

struct CAutoPtr<IVehicleSoundSpecification,int> {
	IVehicleSoundSpecification *m_pPointer;
	
	CAutoPtr<IVehicleSoundSpecification,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IVehicleSoundSpecification,int>& operator=();
	IVehicleSoundSpecification* operator->();
	IVehicleSoundSpecification* operator IVehicleSoundSpecification *();
	bool operator<();
};

struct CVehicleSpecification : IGetDriveType {
private:
	EFactoryType m_htype;
	eVehicleType m_hclass;
	SOldVehicleHierarchyHeader *m_pHeader;
	SOldVehicleHierarchyPart *m_pParts;
	sVehicleExtraPhysicsData *m_pVEPD;
	SNewVehicleHierarchyHeader *m_pNewHeader;
	SNewVehicleHierarchyPart *m_pNewParts;
	SNewVehicleHierarchyDamagingPart *m_pDParts;
	SNewVehicleHierarchyMovingPart *m_pMParts;
	SNewVehicleHierarchyMarkerPoint *m_pMarkers;
	SNewVehicleHierarchyInstancePart *m_pIParts;
	unsigned int m_MarkerPointLUT[64];
	unsigned int m_DamagePartLUT[20];
	unsigned int m_MovingPartLUT[20];
	unsigned int m_InstancePartLUT[20];
	sVisitNode m_VisitLists[4][84];
	PHmodelList *m_pModelList;
	PHcollisionModel *m_pCollisionModel;
	uint32 *m_pBulletData;
	int32 m_nDamageSections;
	MAreal m_BoundingRadius;
	MAreal m_ChassisBase;
	int32 m_GrillDPID;
	int32 m_BonnetDPID;
	int32 m_BootDPID;
	unsigned int m_TraversalLUT[20];
	float m_Bounds[3];
	MAv4 m_bbox[8];
	uint8 m_LongBoxIndex;
	uint8 m_LongBoxZAxis;
	int m_bWheelIsValid[8];
	MAv4 m_WheelPositions[8];
	float m_WheelRadii[8];
	float m_WheelWidth[8];
	MAv4 m_RideHeight[8];
	MAreal m_damagewheelradius;
	MAreal m_RSC;
	MAreal m_RestHeight;
	int32 m_damagewheelpart;
	MAreal m_SwingarmLength;
	MAv4 m_FocusPoint;
	MAv4 m_CameraPositions[10];
	PI_MODEL_HANDLE m_LODhandle;
	PI_MODEL_HANDLE m_Allin1lighthandle;
	uint m_CID;
	uint m_nExhausts;
	sCosmeticInfo m_Exhausts[4];
	sCosmeticInfo m_Engine;
	sCosmeticInfo m_HookPoint;
	sLampInfo m_LampInfo[20];
	int m_HLLS[2];
	bool m_bHasSidelights;
	bool m_bHasSirenLights;
	sPanelWindowInfo m_Window[20];
	uint m_NumPanelOptions;
	CAutoPtr<IVehicleSoundSpecification,int> m_piSoundSpec;
	cVehicleProperties m_HandlingMagicVals;
	static bool g_bTankEnable;
	
public:
	CVehicleSpecification& operator=();
	CVehicleSpecification();
protected:
	CVehicleSpecification();
	/* vtable[1] */ virtual CVehicleSpecification(CVehicleSpecification*, int, void);
public:
	void Initialise(SOldVehicleHierarchyHeader *pHeader, CAutoPtr<IVehicleSpecificationManager,int> piMgr, uint nContainerID);
	tVehicleModelUID GetVehicleType();
	/* vtable[2] */ virtual Type GetDriveType();
	eVehicleType GetVehicleClass();
	EFactoryType GetObjectType();
	EFactoryType GetHandlingType();
	EFactoryType GetDefaultInputMapType();
	EFactoryType GetVehicleBehaviourType();
	MAreal GetBoundingRadius();
	PHcollisionModel* GetCollisionModel();
	int GetTinyHackCollisionModel();
	PHcollisionModel* GetPartCollisionModel(uint modelref);
	PHmodelList* GetModelList();
	bool IsWheelPresent(eWheelIndex i);
	MAv4 GetWheelContactPosition(eWheelIndex i, cVehicleProperties *pMods);
	MAreal GetWheelRadius(eWheelIndex i);
	MAreal GetWheelTyreWidth(eWheelIndex i);
	MAv4 GetWheelCentrePosition(eWheelIndex i, cVehicleProperties *pMods);
	MAreal GetDamageWheelRadius();
	MAv4 GetDamageWheelContactPosition(eWheelIndex i, cVehicleProperties *pMods);
	MAv4 GetCameraPosition(EFXType i);
	MAv4& AccessCameraPostion(EFXType i);
	MAv4 GetFocusPoint();
	PI_MODEL_HANDLE GetLODmodelID();
	PI_MODEL_HANDLE GetAllin1lightmodel();
	uint GetContainerID();
	uint32* GetBulletData();
	uint32* GetTraversalToSequentialLUT();
	void GetMarkerPosition(MAv4 &out, ePartType ptype, ePartSubType stype);
	MAreal GetCameraIgnoreRadius();
	bool GetModelFromPart(ePartType type, ePartSubType stype, int skip, PI_MODEL_HANDLE &ret, MAm4 &transret, PHcollisionModel *&pColRet);
	bool VehicleEntryAllowed(ePartSubType pst);
	void RegisterVehicleSounds(CAutoPtr<IVehicleSoundSpecification,int> piSoundSpec);
	CAutoPtr<IVehicleSoundSpecification,int> GetVehicleSounds();
	MAreal GetRestHeight(bool recalculate);
	float GetRestSuspensionCompression(float *afSuspensionCompression, bool recalculate);
	void GetRestSuspensionCompression();
	SOldVehicleHierarchyHeader* GetHierarchy();
	SNewVehicleHierarchyHeader* GetNewHierarchy();
	SNewVehicleHierarchyPart* GetNewHierarchyParts();
	int32 GetNumDamageSections();
	SNewVehicleHierarchyMovingPart* GetMovingParts();
	SNewVehicleHierarchyDamagingPart* GetDamagingParts();
	SNewVehicleHierarchyMarkerPoint* GetMarkerPoints();
	SNewVehicleHierarchyInstancePart* GetInstanceParts();
	uint32* GetMarkerPointLUT();
	uint32* GetDamagingPartLUT();
	uint32* GetMovingPartLUT();
	uint32* GetInstancePartLUT();
	int32 GetMovingPartIndex(ePartType type, ePartSubType stype);
	int32 GetDamagingPartIndex(ePartType type, ePartSubType stype);
	int32 GetPartIndex(ePartType type, ePartSubType stype);
	sVisitNode* GetVisitList(ePartType type);
	MAreal GetBounds(uint i);
	MAv4 GetBBox(uint i);
	MAreal GetChassisBase();
	int32 GetDamageWheel();
	int32 GetGrillDPID();
	int32 GetBonnetDPID();
	int32 GetBootDPID();
	sCosmeticInfo& GetHookPoint();
	uint8 GetLongBoxIndex();
	uint8 GetLongBoxZAxis();
	MAreal GetSwingarmLength();
	uint GetNumExhausts();
	sCosmeticInfo& GetExhaust(uint index);
	sCosmeticInfo& GetEngine();
	sLampInfo* GetLampInfo();
	void GetHeadlights(int *HLLS);
	bool HasSidelights();
	void GetCosmeticInfo(SNewVehicleHierarchyPart *pPart, sCosmeticInfo &out);
	void GetCosmeticInfo();
	sPanelWindowInfo& GetPanelWindow(int32 part);
	MAv4 GetSirenColour(ePartSubType stype);
	cVehicleProperties* GetHandlingParams();
	bool VehicleAutobrakesButDoesNotSteer();
	bool VehicleDoesNotCrumple();
	bool VehicleCannotDisintegrate();
	bool VehicleChassisDoesNotBreak();
	bool VehicleSwapsMainColShapes();
	bool VehicleWheelTransformsParentAssumedIdentity();
	bool VehicleIsACop();
	bool VehicleHasSirenLights();
	bool VehicleHasSirenSounds();
	bool VehicleCannotBurnout();
	bool VehicleCanHave3DCollisionDebris();
	bool VehicleWheelsCanDetachFromImpacts();
	bool VehicleBreaksDownWhenWheelLost();
	bool VehicleCanGoCritical();
	bool VehicleHasWallcrawlingProblems();
	float VehicleBulletproofness();
	bool VehicleShouldAlwaysHaveFullCollision();
	bool VehicleNeverParks();
	bool VehicleIsJitteryInsomniac();
	bool VehicleHasBizarreUndergroundWheelProblem();
	bool VehicleOverloadsBurnoutControl();
	float VehicleBadlyDesignedForShootingBodgeRadius();
	bool VehicleHasAPickupGateBoot();
	bool VehicleLampsAreHighlyMorphSensitive();
	bool VehicleBBoxMayBeFromTheWrongCollisionShape();
	bool VehicleHas2in1SirenLights();
	bool VehicleWheelsAreUndetachable();
	bool VehicleIsUnhookableTrailer();
	bool VehicleIsARigTrailer();
	bool VehicleRequiresForkliftExitHack();
	bool VehicleDoesNotMorphUntilBlownUp();
	uint GetNumPanelOptions();
	static MAreal GetAdjustedSuspensionCompression(/* parameters unknown */);
	static cVehicleProperties* GetBaseHandlingCharacteristics(/* parameters unknown */);
	static cVehicleProperties* GetDefaultCarBaseHandlingCharacteristics(/* parameters unknown */);
	static cVehicleProperties* GetSuperCarHandling(/* parameters unknown */);
	static char* GetVO3FileName(/* parameters unknown */);
	static char* GetVO3FileNameNoPath(/* parameters unknown */);
private:
	void FillVisitList(ePartType type);
	void FillVisitLists();
	void InitLamps();
	void FixupContainerID(uint nContainerID);
public:
	static MAv4 GetRideheightAdjust(/* parameters unknown */);
	static void SetTankBehaviourCreateAllowed(/* parameters unknown */);
	static bool GetTankBehaviourCreateAllowed(/* parameters unknown */);
};

struct IVehicleSoundSpecification : IInterface {
	IVehicleSoundSpecification& operator=();
	IVehicleSoundSpecification();
	IVehicleSoundSpecification();
	/* vtable[1] */ virtual IVehicleSoundSpecification(IVehicleSoundSpecification*, int, void);
	/* vtable[2] */ virtual bool Initialise();
	/* vtable[3] */ virtual SHornSpec& GetHornSpec();
	/* vtable[4] */ virtual SReverseSpec& GetReverseSpec();
	/* vtable[5] */ virtual SSuspensionSpec& GetSuspensionSpec();
	/* vtable[6] */ virtual SSampleSpec& GetAirBrakeSpec();
	/* vtable[7] */ virtual SSampleSpec& GetIgnitionSpec();
	/* vtable[8] */ virtual SSampleSpec& GetDoorOpenSpec();
	/* vtable[9] */ virtual SSampleSpec& GetDoorCloseSpec();
	/* vtable[10] */ virtual SSampleSpec& GetNitroSpec();
	/* vtable[11] */ virtual SSampleSpec& GetWaterImpactSpec();
	/* vtable[12] */ virtual SSampleSpec& GetEngineDyingSpec();
	/* vtable[13] */ virtual SSampleSpec& GetFlatTyreSpec();
	/* vtable[14] */ virtual SSampleSpec& GetBlowoutSpec();
	/* vtable[15] */ virtual SSampleSpec& GetRainSpec();
	/* vtable[16] */ virtual SSampleSpec& GetWakeSpec();
	/* vtable[17] */ virtual SEngineSpec& GetLoadedEngineSpec();
	/* vtable[18] */ virtual SEngineSpec& GetUnloadedEngineSpec();
	/* vtable[19] */ virtual SHookUpSpec& GetHookUpSpec();
	/* vtable[20] */ virtual SSampleSpec& GetSlidingDoorSpec();
	/* vtable[21] */ virtual SCargoBaySpec& GetCargoBayDoorSpec();
	/* vtable[22] */ virtual SSampleSpec& GetWindowCrackSpec();
	/* vtable[23] */ virtual SSampleSpec& GetWindowShatterSpec();
	/* vtable[24] */ virtual uint32 GetVehicleType();
};

enum EFXType {
	FX_UNDEFINED = 0,
	FX_LEFT_HEADLIGHT = 1,
	FX_LEFT_BRAKELIGHT = 2,
	FX_LEFT_INDICATOR = 3,
	FX_RIGHT_INDICATOR = 4,
	FX_BACK_LEFT_INDICATOR = 3,
	FX_BACK_RIGHT_INDICATOR = 4,
	FX_LEFT_REVERSELIGHT = 5,
	FX_EXHAUST = 6,
	FX_ENGINE = 7,
	FX_FOCUS_POINT = 8,
	FX_SIREN = 9,
	FX_DRIVER_POS = 10,
	FX_PASS_POS = 11,
	FX_IMPULSE_POINT = 12,
	FX_EXTRA1 = 13,
	FX_EXTRA2 = 14,
	FX_EXTRA3 = 15,
	FX_CAMERA_FIRST = 16,
	FX_CAMERA_R_BUMPER = 16,
	FX_CAMERA_CHASE = 17,
	FX_CAMERA_BUMPER = 18,
	FX_CAMERA_DRIVER = 19,
	FX_CAMERA_LWHEEL = 20,
	FX_CAMERA_RWHEEL = 21,
	FX_CAMERA_BOOT = 22,
	FX_CAMERA_BONNET = 23,
	FX_CAMERA_RIG = 24,
	FX_CAMERA_CUTSCENE = 25,
	FX_CAMERA_LAST = 25,
	FX_TL_VLARGE_I = 26,
	FX_TL_VSMALL_I = 27,
	FX_TL_HLARGE_M = 28,
	FX_TL_VLARGE_M = 29,
	FX_TL_VLARGE_N = 30,
	FX_TL_VSMALL_N = 31,
	FX_S_LIGHT_HAZE = 32,
	FX_S_LIGHT_CONE = 33,
	FX_COUPLING = 34,
	FX_RAMP_BUTTON = 35,
	FX_RIGHT_HEADLIGHT = 36,
	FX_RIGHT_BRAKELIGHT = 37,
	FX_FRONT_LEFT_INDICATOR = 38,
	FX_FRONT_RIGHT_INDICATOR = 39,
	FX_RIGHT_REVERSELIGHT = 40,
	FX_BADDIE_POS = 41,
	FX_BOAT_ENTRY = 42,
	FX_LADDER_POS = 43,
	FX_ML_PASS_POS = 44,
	FX_MR_PASS_POS = 45,
	FX_BL_PASS_POS = 46,
	FX_BR_PASS_POS = 47,
	FX_BL_PASS2_POS = 48,
	FX_BR_PASS2_POS = 49,
	FX_LSIDESTAND = 50,
	FX_RSIDESTAND = 51,
	NUM_OF_FX_TYPES = 52
};

typedef struct {
	PHint count;
	PHprimitive *primitives;
	PHreal boundingRadius;
	PHuint flag;
} PHcollisionModel;

struct IVehicleSpecificationManager : IChunkDataManager {
	IVehicleSpecificationManager& operator=();
	IVehicleSpecificationManager();
	IVehicleSpecificationManager();
	/* vtable[1] */ virtual IVehicleSpecificationManager(IVehicleSpecificationManager*, int, void);
	/* vtable[6] */ virtual bool IsVehicleLoaded();
	/* vtable[7] */ virtual bool IsVehicleSpoolable();
	/* vtable[8] */ virtual CAutoPtr<const IVehicleSpecification,int> GetVehicleSpecification();
	/* vtable[9] */ virtual uint GetLoadedVehiclesList();
	/* vtable[10] */ virtual int FindSpoolableVehicleChunk();
	/* vtable[11] */ virtual tVehicleModelUID GetVehicleType();
	/* vtable[12] */ virtual uint NumSpoolableVehicles();
	/* vtable[13] */ virtual uint GetSpoolableVehiclesList();
	/* vtable[14] */ virtual void UpdateSpoolingList();
	/* vtable[15] */ virtual void DeprecateSpoolableVehicle();
	/* vtable[16] */ virtual void UnDeprecateSpoolableVehicle();
	/* vtable[17] */ virtual float SwapSpoolableVehicle();
	/* vtable[18] */ virtual float StartupSpoolVehicleIn();
	/* vtable[19] */ virtual void ShutdownSpoolVehicleOut();
	/* vtable[20] */ virtual void BlockIfNotLoaded();
	/* vtable[21] */ virtual void FillConfigValues();
};

struct IVehicleSpecificationInternal : IVehicleSpecification {
};

struct cBulletDataReader {
private:
	uint32 *m_pHeader;
	SBullet *m_pBullets;
	
public:
	cBulletDataReader& operator=();
	cBulletDataReader();
	cBulletDataReader();
	uint32 BulletCount();
	uint32 PanelCount();
	uint32 BulletStart();
	uint32 BulletCount();
	SBullet* GetBullets();
	SBullet* GetBullets();
private:
	void FindBullets();
};

extern size_t sizeof_cvehiclespecification;
extern bool CVehicleSpecification::g_bTankEnable;
extern char nCVehicleSpecification::VO3namebuffer[32];
extern char nCVehicleSpecification::VO3pathbuffer[260];
extern __vtbl_ptr_type CVehicleSpecification virtual table[4];
extern cVehicleProperties nVehicleHardcodedDefaults::DefaultHandling;
extern sKeyValue nVehicleHardcodedDefaults::TruckHandlingDefaults[10];
extern sKeyValue nVehicleHardcodedDefaults::TrailerHandlingDefaults[7];
extern sKeyValue nVehicleHardcodedDefaults::NiceTruckHandlingDefaults[10];
extern sKeyValue nVehicleHardcodedDefaults::SuperCarHandlingDefaults[11];
extern sKeyValue nVehicleHardcodedDefaults::TomsSpecialDefaults[13];
extern cVehicleProperties nVehicleHardcodedDefaults::TruckHandling;
extern cVehicleProperties nVehicleHardcodedDefaults::TrailerHandling;
extern cVehicleProperties nVehicleHardcodedDefaults::NiceTruckHandling;
extern cVehicleProperties nVehicleHardcodedDefaults::SuperCarHandling;
extern cVehicleProperties nVehicleHardcodedDefaults::TomsSpecialHandling;
extern float nVehicleHardcodedDefaults::DucatiHandlingDefaults[138];
extern float nVehicleHardcodedDefaults::VRodHandlingDefaults[138];
extern float nVehicleHardcodedDefaults::NiceMopedHandlingDefaults[138];
extern float nVehicleHardcodedDefaults::BoatHandlingDefaults[184];
extern cVehicleProperties nVehicleHardcodedDefaults::DucatiHandling;
extern cVehicleProperties nVehicleHardcodedDefaults::VRodHandling;
extern cVehicleProperties nVehicleHardcodedDefaults::NiceMopedHandling;
extern cVehicleProperties nVehicleHardcodedDefaults::BoatHandling;
extern CFactory<IVehicleSpecificationInternal,EFactoryType_VehicleSpecification,ECageType_End> factory_vehicleSpecification;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IVehicleSpecificationInternal virtual table[4];
extern __vtbl_ptr_type IInterface virtual table[3];

void FindAndFixAlternateCollisionShape(ePartSubType stype, SNewVehicleHierarchyHeader *pHeader, SNewVehicleHierarchyDamagingPart *pDParts, PHmodelList *pModelList);
tVehicleModelUID nVSpecTemporaryHacks::GetVehicleTypeUID(SOldVehicleHierarchyHeader *pHdr);
void CreateInPlace_CVehicleSpecification(void *pmemory);
void CVehicleSpecification::~CVehicleSpecification(int __in_chrg);
char* nCVehicleSpecification::GetVO3FileName(tVehicleModelUID muid, bool forwriting);
char* nCVehicleSpecification::GetVO3FileNameNoPath(tVehicleModelUID muid);
creator_function_return_type hamster::CHamsterObjectCreator<IVehicleSpecificationInternal, IVehicleSpecification>::Create();
void IVehicleSpecificationInternal::~IVehicleSpecificationInternal(int __in_chrg);
void _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Simulation_Vehicle_CVehicleSpecification.cppdHaaaa();

#endif // PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_VEHICLE_CVEHICLESPECIFICATION_H
