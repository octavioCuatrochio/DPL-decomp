// STATUS: NOT STARTED

#ifndef PROJECTS_VEHICLES_DEV_VEHICLES_SOURCE_VEHICLES_H
#define PROJECTS_VEHICLES_DEV_VEHICLES_SOURCE_VEHICLES_H

typedef OBmulti PHmulti;

enum eWheelIndex {
	eWheelFR = 0,
	eWheelBR = 1,
	eWheelFL = 2,
	eWheelBL = 3,
	eWheelMR = 4,
	eWheelML = 5,
	eWheelML2 = 6,
	eWheelMR2 = 7,
	eMaxWheels = 8,
	g_nMaxWheels = 8
};

struct ISendVehicleManipulationPacket : IInterface {
	ISendVehicleManipulationPacket& operator=();
	ISendVehicleManipulationPacket();
	ISendVehicleManipulationPacket();
	/* vtable[1] */ virtual ISendVehicleManipulationPacket(ISendVehicleManipulationPacket*, int, void);
	/* vtable[2] */ virtual void SendManipulationPacket();
	/* vtable[3] */ virtual bool IsUnderForcedControls();
	/* vtable[4] */ virtual void ForceControls();
	/* vtable[5] */ virtual MAreal GetHornVolume();
};

struct IHandling : IQueryHandling {
	IHandling& operator=();
	IHandling();
	IHandling();
	/* vtable[1] */ virtual IHandling(IHandling*, int, void);
	/* vtable[37] */ virtual bool Initialise();
	/* vtable[38] */ virtual bool Initialise();
	/* vtable[39] */ virtual void MsgBikeGetOn();
	/* vtable[40] */ virtual void MsgBikeGetOff();
	/* vtable[41] */ virtual void MsgBikePickUp();
	/* vtable[42] */ virtual void MsgBikeSetLeanSide();
	/* vtable[43] */ virtual void MsgBikeRiderBailed();
};

enum ELodHint {
	ELodHint_Whatever = 0,
	ELodHint_AlwaysHigh = 1,
	ELodHint_DontDraw = 2,
	ELodHint_AlwaysLow = 3,
	ELodHint_DrawShadowOnly = 4,
	ELodHint_DrawTimeUpdatesOnly = 5,
	ELodHint_PanelDrawingLodsOnly = 6
};

struct SSizeAndAlignment {
	unsigned int nSize;
	unsigned int nAlignment;
};

struct ISaveRestoreSnapshot : IInterface {
	ISaveRestoreSnapshot& operator=();
	ISaveRestoreSnapshot();
	ISaveRestoreSnapshot();
	/* vtable[1] */ virtual ISaveRestoreSnapshot(ISaveRestoreSnapshot*, int, void);
	/* vtable[2] */ virtual SSizeAndAlignment GetReplaySnapshotSizeAndAlignment();
	/* vtable[3] */ virtual void SaveReplaySnapshot();
	/* vtable[4] */ virtual void RestoreReplaySnapshot();
};

// warning: multiple differing types with the same name (enum constant not equal)
enum eVehicleControl {
	eVehicleControlHighestPriority = 0,
	eVehicleControlPlayer = 1,
	eVehicleControlNetworkRemote = 2,
	eVehicleControlRaceAI = 3,
	eVehicleControlAIPhysicsActor = 4,
	eVehicleControlScripted = 5,
	eVehicleControlCopAISmashingStuff = 6,
	eVehicleControlCopAI = 7,
	eVehicleControlCivAIBeached = 8,
	eVehicleControlCivAICruising = 9,
	eVehicleControlNonPhysical = 10,
	eVehicleControlUnknown = 11,
	eVehicleControlNumTypes = 12,
	eVehicleControlLowestPlayer = 2,
	eVehicleControlHighestPlayer = 1,
	eVehiclePriorityPlayer = 1,
	eVehiclePriorityForeground = 5,
	eVehiclePriorityBackground = 9,
	eVehicleControl32Bit = -1
};

typedef eVehicleControl eVehiclePriority;

struct sCustomCar {
	uint32 version;
	float tunables[6];
	float nitro;
	uint32 KitParts;
	sRGBtint panelcolour[20];
	unsigned char panelversion[20];
	uint8 wheelversion;
	uint8 paintjob;
	sRGBtint basetint;
	uint8 pad;
	
	sCustomCar& operator=();
	sCustomCar();
	sCustomCar();
	void Reset();
	bool HasPart(eVPropID group, eGarageOptionFlags part);
	bool HasPart();
	bool HasPart();
	bool HasPart();
	void AddPart(eVPropID group, eGarageOptionFlags part);
	void AddPart();
	void AddPart();
	void AddPart();
	bool PanelIsTinted();
	void SetPanelTinted();
	void SetPanelUnTinted();
	uint8 GetPanelVersion();
	void Apply(cVehicleProperties *pProps, cVehicleProperties *pBase, bool ispremodded);
	void Enforce();
};

typedef sVehicleMessage IVehicleMessage;

struct IVehicleDamagePart : IInterface {
	IVehicleDamagePart& operator=();
	IVehicleDamagePart();
	IVehicleDamagePart();
	/* vtable[1] */ virtual IVehicleDamagePart(IVehicleDamagePart*, int, void);
	/* vtable[2] */ virtual eState GetState();
	/* vtable[3] */ virtual eWindowState GetWindowState();
	/* vtable[4] */ virtual PHobject* GetPhysics();
	/* vtable[5] */ virtual MAreal GetDamage();
	/* vtable[6] */ virtual MAreal GetTDamage();
	/* vtable[7] */ virtual MAreal GetBulletDamage();
};

struct IVehicleMovingPart : IInterface {
	IVehicleMovingPart& operator=();
	IVehicleMovingPart();
	IVehicleMovingPart();
	/* vtable[1] */ virtual IVehicleMovingPart(IVehicleMovingPart*, int, void);
	/* vtable[2] */ virtual MAm4 GetTransform();
};

struct IControlPhysicsObject : IOverridePhysics {
	IControlPhysicsObject& operator=();
	IControlPhysicsObject();
	IControlPhysicsObject();
	/* vtable[1] */ virtual IControlPhysicsObject(IControlPhysicsObject*, int, void);
	/* vtable[3] */ virtual void ApplyImpulseAtCOG();
	/* vtable[4] */ virtual void ApplyImpulseAtPoint();
};

struct IAIHandlingOverride : IInterface {
	IAIHandlingOverride& operator=();
	IAIHandlingOverride();
	IAIHandlingOverride();
	/* vtable[1] */ virtual IAIHandlingOverride(IAIHandlingOverride*, int, void);
	/* vtable[2] */ virtual void UseAIOverrideHandling();
};

struct IVehicleInteractions : IInterface {
	IVehicleInteractions& operator=();
	IVehicleInteractions();
	IVehicleInteractions();
	/* vtable[1] */ virtual IVehicleInteractions(IVehicleInteractions*, int, void);
	/* vtable[2] */ virtual void SetPhysicsPriority();
	/* vtable[3] */ virtual eVehicleControl GetPhysicsPriority();
	/* vtable[4] */ virtual void SetRenderingPriority();
	/* vtable[5] */ virtual eVehicleControl GetRenderingPriority();
	/* vtable[6] */ virtual void SetCollisionGroup();
	/* vtable[7] */ virtual uint32 GetCollisionGroup();
	/* vtable[8] */ virtual void SetCollisionLineCheckFlags();
	/* vtable[9] */ virtual uint32 GetCollisionLineCheckFlags();
	/* vtable[10] */ virtual void UseRecordedVehiclePhysics();
};

struct IVehicleInstanceSettings : IInterface {
	IVehicleInstanceSettings& operator=();
	IVehicleInstanceSettings();
	IVehicleInstanceSettings();
	/* vtable[1] */ virtual IVehicleInstanceSettings(IVehicleInstanceSettings*, int, void);
	/* vtable[2] */ virtual void SetTint();
	/* vtable[3] */ virtual uint32 GetTint();
	/* vtable[4] */ virtual void SetIValue();
	void SetISoftness();
	void SetESoftness();
	void SetWSoftness();
	void SetIFragility();
	/* vtable[5] */ virtual void InvincibleTyres();
};

enum eVehicleDeathState {
	eVDSAlive = 0,
	eVDSSunk = 1,
	eVDSBrokenDown = 2,
	eVDSBlownUp = 3
};

struct IVehicle : ISendVehicleManipulationPacket, IMovingObject, IVehicleInteractions, IPostCollisionCallBack, IVehicleInstanceSettings, ISaveCreationData, ILodHint, IObjectGetSFX, ISaveRestoreSnapshot, IAIHandlingOverride, IControlPhysicsObject {
	IVehicle& operator=();
	IVehicle();
	IVehicle();
	/* vtable[1] */ virtual IVehicle(IVehicle*, int, void);
	/* vtable[6] */ virtual void Initialise();
	/* vtable[7] */ virtual void Initialise();
	/* vtable[8] */ virtual void SetNetworkWrapper();
	/* vtable[9] */ virtual void SetNetworkHandle();
	/* vtable[10] */ virtual unsigned int GetNetworkHandle();
	/* vtable[11] */ virtual void SetCustomCarData();
	/* vtable[12] */ virtual sCustomCar* GetCustomCarData();
	/* vtable[13] */ virtual cVehicleProperties* GetVehicleProperties();
	/* vtable[14] */ virtual void RestoreDamage();
	/* vtable[15] */ virtual void ResetDamage();
	/* vtable[16] */ virtual void Step();
	/* vtable[17] */ virtual void PostPhysicsStep();
	/* vtable[18] */ virtual void Draw();
	/* vtable[19] */ virtual ELodType HowWereYouDrawn();
	/* vtable[20] */ virtual bool SetPhysicsState();
	/* vtable[21] */ virtual bool MakeStatic();
	/* vtable[22] */ virtual bool MakeDynamic();
	/* vtable[23] */ virtual bool MakeInfiniteMass();
	/* vtable[24] */ virtual void SendVehicleMessage();
	/* vtable[25] */ virtual CAutoPtr<const IVehicleSpecification,int> GetSpecification();
	/* vtable[26] */ virtual CAutoPtr<IHandling,int> GetHandling();
	/* vtable[27] */ virtual void GetSoundData();
	/* vtable[28] */ virtual void SetDriver();
	/* vtable[29] */ virtual CAutoPtr<ICharacter,int> GetDriver();
	/* vtable[30] */ virtual bool AddPassenger();
	/* vtable[31] */ virtual bool RemovePassenger();
	/* vtable[32] */ virtual uint GetPassengers();
	/* vtable[33] */ virtual CAutoPtr<ICharacter,int> GetPassenger(EVehicleDoor passengerDoor);
	/* vtable[34] */ virtual void ForcePark();
	/* vtable[35] */ virtual MAreal QueryVehicleDamage();
	/* vtable[36] */ virtual eVehicleDeathState QueryVehicleDeathState();
	/* vtable[37] */ virtual void ForceBreakdown();
	/* vtable[38] */ virtual IVehicleDamagePart* GetDamagePart();
	/* vtable[39] */ virtual IVehicleMovingPart* GetMovingPart();
	/* vtable[40] */ virtual bool IsWheelShot();
	/* vtable[41] */ virtual bool IsWheelDetached();
	/* vtable[42] */ virtual MAv4 GetWheelContactPosition();
	/* vtable[43] */ virtual MAv4 GetWheelCentrePosition();
	/* vtable[44] */ virtual MAv4 GetDamageWheelContactPosition();
	/* vtable[45] */ virtual void MoveAMovingPart();
	/* vtable[46] */ virtual void ForceDPStateChange();
	/* vtable[47] */ virtual void GetFlattenedPartTransform();
	/* vtable[48] */ virtual float GetDoorOpenPosition();
	/* vtable[49] */ virtual bool IsDoorBlocked();
	/* vtable[50] */ virtual uint ExpandedBoundingBoxCheck();
	/* vtable[51] */ virtual bool IsImmobilised();
	/* vtable[52] */ virtual bool IsDead();
	/* vtable[53] */ virtual bool RegisterBulletHit();
	/* vtable[54] */ virtual void Explode();
	/* vtable[55] */ virtual void Kaboom();
	/* vtable[56] */ virtual void ActivateLamp();
	/* vtable[57] */ virtual void DisableBrakeSound();
	/* vtable[58] */ virtual void SetEngineTweak();
	/* vtable[59] */ virtual void SetTractionTweak();
	/* vtable[60] */ virtual float GetVehicleWidth();
	/* vtable[61] */ virtual MAv3 GetVehicleSize();
	/* vtable[62] */ virtual float GetVehicleChassisBaseHeight();
	/* vtable[63] */ virtual bool IncPhysicalChildren();
	/* vtable[64] */ virtual void DecPhysicalChildren();
	/* vtable[65] */ virtual cMutableCollisionShape* GetDefaultMutableCollisionShape();
	/* vtable[66] */ virtual void SwapCollisionShape();
	/* vtable[67] */ virtual void ResetCollisionShape();
	/* vtable[68] */ virtual cMutableCollisionShape* GetCollisionShape();
	/* vtable[69] */ virtual bool ReleaseRTModel();
	/* vtable[70] */ virtual uint NumRTModelsHeld();
	/* vtable[71] */ virtual void* BulletHolder();
	/* vtable[72] */ virtual uint BulletsHeld();
	/* vtable[73] */ virtual void ReleaseBulletHolder();
	/* vtable[74] */ virtual bool ReleaseDamageSectionHolder();
	/* vtable[75] */ virtual bool ReleaseMovingPartHolder();
	/* vtable[76] */ virtual bool ReleaseAnimatingPanelManager();
	/* vtable[77] */ virtual bool ReleaseCollisionShape();
	/* vtable[78] */ virtual bool DissolveMulti(bool bkeepallparts);
	/* vtable[79] */ virtual PHmulti* GetMulti();
	/* vtable[80] */ virtual uint GetPhysicsObjects(PHbaseObj **list, uint maxreturn);
	/* vtable[81] */ virtual void SetOverrideIVehicle();
	/* vtable[82] */ virtual bool GetBoundingBoxHack(MAv4 &hack);
	/* vtable[83] */ virtual void SaveCreationDataInternal();
	/* vtable[84] */ virtual size_t GetCreationDataSize();
	/* vtable[85] */ virtual uint32 GetCreationDataVersion();
	/* vtable[86] */ virtual cNetworkVehicleTransmitterWrapper* GetNetworkWrapper();
	/* vtable[87] */ virtual void SendManipulationPacketInternal();
	/* vtable[88] */ virtual MAreal QueryVehicleDamageInternal();
	/* vtable[89] */ virtual bool VehicleIsInsideTrailer();
	/* vtable[90] */ virtual MAreal GetCargoBayDoorsOpenFraction();
	/* vtable[91] */ virtual MAreal GetSlidingDoorsOpenFraction();
	/* vtable[92] */ virtual void GetCargoCrateWorldMatrix();
	/* vtable[93] */ virtual void LoadCargoCrate();
	/* vtable[94] */ virtual void SetCargoCrateTint();
	/* vtable[95] */ virtual void TruckHookup();
	/* vtable[96] */ virtual void TruckUnHook();
	/* vtable[97] */ virtual void TruckSendVehicleManipulationPacket();
	/* vtable[98] */ virtual void TrailerVetManipulationPacket();
	/* vtable[99] */ virtual void TruckContact();
	/* vtable[100] */ virtual bool CanHook();
	/* vtable[101] */ virtual bool Hooked();
	/* vtable[102] */ virtual void TrailerHookup();
	/* vtable[103] */ virtual void TrailerUnHook();
	/* vtable[104] */ virtual MAv4 GetHookPos();
	/* vtable[105] */ virtual void RegisterCallback();
	/* vtable[106] */ virtual void UnregisterCallback();
	/* vtable[107] */ virtual void SendCraneManipulationPacket();
	/* vtable[108] */ virtual void SendTankManipulationPacket();
};

struct SVehicleManipulationPacket {
	MAreal fThrust;
	MAreal fSteerValue;
	MAreal fBurnout;
	MAreal fHornVolume;
	MAreal fLeanFB;
	bool bHandbrake;
	bool bNitro;
	bool bAction1;
	bool bBrakeIsPressed;
	
	SVehicleManipulationPacket& operator=();
	SVehicleManipulationPacket();
	SVehicleManipulationPacket();
	bool IsValid();
	bool operator==();
	bool operator!=();
};

enum eVehicleMessage {
	eMsgUnidentified = 0,
	eMsgAreYouATrailer = 1,
	eMsgAreYouATruckCab = 2,
	eMsgUnhook = 3,
	eMsgDisappearPanel = 4,
	eMsgReturnJoinedVehicle = 5,
	eMsgOpenCarDoor = 6,
	eMsgOpenCargoBayDoors = 7,
	eMsgShutCargoBayDoors = 8,
	eMsgOpenSwatDoors = 9,
	eMsgShutSwatDoors = 10,
	eMsgEvilHackForDemoMissionAIStart = 11,
	eMsgEvilHackForDemoMissionAIStop = 12,
	eMsgDriverEnterVehicle = 13,
	eMsgDriverExitVehicle = 14,
	eMsgDriverKilled = 15,
	eMsgNodeControlSwatDoorsBegin = 16,
	eMsgNodeControlSwatDoorsEnd = 17,
	eMsgNodeControlCargoBayDoorsBegin = 18,
	eMsgNodeControlCargoBayDoorsEnd = 19,
	eMsgNodeControlAllDoorsBegin = 20,
	eMsgNodeControlAllDoorsEnd = 21,
	eMsgAnimatePanel = 22,
	eMsgAreThoseYourForksOrAreYouJustPleasedToSeeMe = 23,
	eMsgBigRedArrowOn = 24,
	eMsgBigRedArrowOff = 25,
	eMsgPanelDamage = 26,
	eMsgVehicleDamage = 27,
	eMsgVehicleControl = 28,
	eMsgBulletHit = 29,
	eMsgDamageOccupants = 30,
	eMsgSheGonnaBlow = 31,
	eMsgWheelDamage = 32,
	eMsgCanYouBeTowed = 33,
	eMsgPanelNoDraw = 34,
	eMsgPanelNoLoose = 35,
	eMsgPanelNoDetach = 36,
	eMsgIsNitroOn = 37,
	eMsgSmashWindow = 38,
	eMsgBulletProofGlassOn = 39,
	eMsgBulletProofGlassOff = 40,
	eMsgQueryNitroState = 41,
	eMsgRefreshTintFromCustomData = 42,
	eMsgDisallowMulti = 43,
	eMsgAllowMulti = 44,
	eMsgSetPanelsOption = 45,
	eMsgGetPanelsOption = 46,
	eMsgReturnJoinedVehicleWithoutCrashingCamera = 47,
	eMsgSetVehicleDoesntBlowUpWhenShotUp = 48,
	eMsgSetVehicleDoesBlowUpWhenShotUp = 49,
	eMsgGetDamageStateDigest = 50,
	eMsgApplyDamageStateDigest = 51,
	eMsgGetCameraRotationOffset = 52,
	eMsgRollingStartEngine = 53,
	eMsgResetPanelRelativeTransforms = 54,
	eMsgReacquireMovingPartHolder = 55,
	eMsgResetDisconnectTimer = 56,
	eMsgResetWheels = 57,
	eMsgDrawVirtualShadowOn = 58,
	eMsgDrawVirtualShadowOff = 59
};

struct sVehicleMessage {
	eVehicleMessage msgid;
	
	sVehicleMessage& operator=();
	sVehicleMessage();
	sVehicleMessage();
	eVehicleMessage MessageType();
private:
	sVehicleMessage();
};

struct CAutoPtr<IHandling,int> {
	IHandling *m_pPointer;
	
	CAutoPtr<IHandling,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IHandling,int>& operator=();
	IHandling* operator->();
	IHandling* operator IHandling *();
	bool operator<();
};

enum eCheatSettings {
	eNone = 0,
	eD3Default = 1,
	eD4Default = 2,
	eTypeDefault = 3,
	eSuperCar = 4
};

struct sTempVSCTEntry {
	uint8 physicsClass;
	uint8 vehicleGroup;
	uint16 vehicleFlags;
	unsigned char textName[17];
	uint8 animClass;
};

typedef sTempVSCTEntry tVSCTEntry;

struct fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,1,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,1,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	CAutoPtr<IChunkDataModule,int>& front();
	CAutoPtr<IChunkDataModule,int>& front();
	CAutoPtr<IChunkDataModule,int>& back();
	CAutoPtr<IChunkDataModule,int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,1,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	void remove();
	void reverse();
	void splice();
private:
	fixed_list_node_pointers* get_front_ptr();
	void set_front_ptr();
	fixed_list_node_pointers* get_back_ptr();
	void set_back_ptr();
	fixed_list_node_pointers* get_end_ptr();
	fixed_list_node_pointers* get_end_ptr();
	void construct();
	static void validate_container_full(/* parameters unknown */);
};

struct VehicleDataManagerBase<IChunkDataManager,1,IChunkDataModule> : IChunkDataManager {
private:
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,1,ri::fuz_container_failure_policy> m_lModules;
	EFactoryType m_eModuleType;
	ESpoolType m_eSpoolType;
	
public:
	VehicleDataManagerBase<IChunkDataManager,1,IChunkDataModule>& operator=();
	VehicleDataManagerBase();
	/* vtable[1] */ virtual VehicleDataManagerBase(VehicleDataManagerBase<IChunkDataManager,1,IChunkDataModule>*, int, void);
	VehicleDataManagerBase();
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	ESpoolType GetSpoolType();
};

struct CVSCTManager : VehicleDataManagerBase<IChunkDataManager,1,IChunkDataModule> {
private:
	void *m_pData;
	
public:
	CVSCTManager& operator=();
	CVSCTManager();
	/* vtable[1] */ virtual CVSCTManager(CVSCTManager*, int, void);
	CVSCTManager();
	void AddVSCT(void *pData);
	void RemoveVSCT(void *pData);
	uint GetNumEntries();
	tVSCTEntry* GetVSCTEntry(tVehicleModelUID tvuidin);
};

struct SHamsterDelete {
};

typedef struct {
	PHv3 position;
	PHv3 normal;
	PHobject *collisionObject;
	Instance *collisionStatic;
} PHWorlCollisionResult;

enum eVehicleMainPhysicsState {
	eDynamic = 0,
	eStatic = 1,
	eInfiniteMass = 2,
	eSuspended = 3
};

struct sDoorAnimationState {
	float startangle;
	float endangle;
	float timeleft;
	float duration;
};

struct fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,12,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,12,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	CAutoPtr<IChunkDataModule,int>& front();
	CAutoPtr<IChunkDataModule,int>& front();
	CAutoPtr<IChunkDataModule,int>& back();
	CAutoPtr<IChunkDataModule,int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,12,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	void remove();
	void reverse();
	void splice();
private:
	fixed_list_node_pointers* get_front_ptr();
	void set_front_ptr();
	fixed_list_node_pointers* get_back_ptr();
	void set_back_ptr();
	fixed_list_node_pointers* get_end_ptr();
	fixed_list_node_pointers* get_end_ptr();
	void construct();
	static void validate_container_full(/* parameters unknown */);
};

struct VehicleDataManagerBase<IChunkDataManager,12,IChunkDataModule> : IChunkDataManager {
private:
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,12,ri::fuz_container_failure_policy> m_lModules;
	EFactoryType m_eModuleType;
	ESpoolType m_eSpoolType;
	
public:
	VehicleDataManagerBase<IChunkDataManager,12,IChunkDataModule>& operator=();
	VehicleDataManagerBase();
	/* vtable[1] */ virtual VehicleDataManagerBase(VehicleDataManagerBase<IChunkDataManager,12,IChunkDataModule>*, int, void);
	VehicleDataManagerBase();
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	ESpoolType GetSpoolType();
};

struct fixed_list<pair<const tVehicleModelUID,void *>,12,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<pair<const tVehicleModelUID,void *>,12,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	pair<const tVehicleModelUID,void *>& front();
	pair<const tVehicleModelUID,void *>& front();
	pair<const tVehicleModelUID,void *>& back();
	pair<const tVehicleModelUID,void *>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<pair<const tVehicleModelUID,void *>,12,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	void remove();
	void reverse();
	void splice();
private:
	fixed_list_node_pointers* get_front_ptr();
	void set_front_ptr();
	fixed_list_node_pointers* get_back_ptr();
	void set_back_ptr();
	fixed_list_node_pointers* get_end_ptr();
	fixed_list_node_pointers* get_end_ptr();
	void construct();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_map<tVehicleModelUID,void *,12,less<tVehicleModelUID>,ri::fuz_container_failure_policy> {
private:
	fixed_list<pair<const tVehicleModelUID,void *>,12,ri::fuz_container_failure_policy> m_list;
	less<tVehicleModelUID> m_compare;
	
public:
	fixed_map(fixed_map<tVehicleModelUID,void *,12,less<tVehicleModelUID>,ri::fuz_container_failure_policy>*, int, void);
	fixed_map();
	fixed_map();
	fixed_map();
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	fixed_map<tVehicleModelUID,void *,12,less<tVehicleModelUID>,ri::fuz_container_failure_policy>& operator=();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> insert();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void*& operator[]();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	size_t erase();
	size_t count();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	less<tVehicleModelUID> key_comp();
	value_compare value_comp();
};

struct CVO3Manager : VehicleDataManagerBase<IChunkDataManager,12,IChunkDataModule> {
private:
	fixed_map<tVehicleModelUID,void *,12,less<tVehicleModelUID>,ri::fuz_container_failure_policy> m_VO3Store;
	
public:
	CVO3Manager& operator=();
	CVO3Manager();
	/* vtable[1] */ virtual CVO3Manager(CVO3Manager*, int, void);
	CVO3Manager();
	void AddVO3(void *pData);
	void RemoveVO3(void *pData);
	void* GetVO3Data(tVehicleModelUID tuid);
};

struct fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	CAutoPtr<IChunkDataModule,int>& operator*();
	CAutoPtr<IChunkDataModule,int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule, int>, 1, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	CAutoPtr<IChunkDataModule,int>& operator*();
	CAutoPtr<IChunkDataModule,int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule, int>, 12, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	pair<const tVehicleModelUID,void *>& operator*();
	pair<const tVehicleModelUID,void *>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<tVehicleModelUID, void *>, 12, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	pair<const tVehicleModelUID,void *>& operator*();
	pair<const tVehicleModelUID,void *>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct CInputModifier_Scale<RemappedInput> {
private:
	RemappedInput m_input;
	float m_fScale;
	
public:
	CInputModifier_Scale<RemappedInput>& operator=();
	CInputModifier_Scale();
	CInputModifier_Scale();
	float GetValue();
	bool IsPressed();
	void Enable();
	void Step();
};

enum eIValue {
	eDamageMultiplier = 0,
	eExplosionDamageMultiplier = 1,
	eWheelDamageMultiplier = 2,
	eFragility = 3,
	eBulletDamageMultiplier = 4,
	eNumOverrides = 5
};

struct CInputModifier_AnalogueSteer<RemappedInput> {
private:
	RemappedInput m_steer;
	float m_fValue;
	float m_fPreviousValue;
	
public:
	CInputModifier_AnalogueSteer<RemappedInput>& operator=();
	CInputModifier_AnalogueSteer();
	CInputModifier_AnalogueSteer();
	float GetValue();
	void Enable();
	void Step();
};

struct CStickWrapper<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>,CInputModifier_DigitalSteer<RemappedInput,RemappedInput> > > : IStickInput {
private:
	CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>,CInputModifier_DigitalSteer<RemappedInput,RemappedInput> > m_input;
	
public:
	CStickWrapper<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>,CInputModifier_DigitalSteer<RemappedInput,RemappedInput> > >& operator=();
	CStickWrapper();
	/* vtable[1] */ virtual CStickWrapper(CStickWrapper<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>,CInputModifier_DigitalSteer<RemappedInput,RemappedInput> > >*, int, void);
	CStickWrapper();
	/* vtable[2] */ virtual float GetValue();
	/* vtable[3] */ virtual void Step();
	static void* operator new(/* parameters unknown */);
	static void operator delete(/* parameters unknown */);
};

struct CAutoPtr<const IInputMap,int> {
	IInputMap *m_pPointer;
	
	CAutoPtr<const IInputMap,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const IInputMap,int>& operator=();
	IInputMap* operator->();
	IInputMap* operator IInputMap *();
	bool operator<();
};

extern size_t sizeof_CTowTruck;
extern float g_tank_control_sensitivity;
extern float TURRET_DELTA;
extern float GUN_DELTA;
extern float TURRET_POS_CONST;
extern float GUN_POS_CONST;
extern size_t sizeof_CTank;
extern MAreal tank_pconst;
extern MAreal tank_nconst;
extern eVPropID KPPEtoVPID[10];
extern eVPropID TMtoVPID[6];
extern float tunable_limits[6][3];
extern eTuningPart TMRequiredPart[6];
extern sLookupToVO3GarageOptions PKPtoVO3[6];
extern sLookupToVO3GarageOptions TPtoVO3[6];
extern sLookupToVO3GarageOptions SPtoVO3[4];
extern float KPPEcoefficients[6][10];
extern typed_node<NHamsterInput::CAllocation> _Q32rit9singleton1ZQ213NHamsterInput11CAllocation63create_node__Q22rit9singleton1ZQ213NHamsterInput11CAllocation.0$t;
extern __vtbl_ptr_type CVSCTModule virtual table[8];
extern __vtbl_ptr_type CVO3Manager virtual table[7];
extern __vtbl_ptr_type CVO3Module virtual table[8];
extern __vtbl_ptr_type CTankBehaviour_InputMap virtual table[5];
extern __vtbl_ptr_type CInputMap_Tank virtual table[4];
extern __vtbl_ptr_type CTank::IControlPhysicsObject virtual table[6];
extern __vtbl_ptr_type CTank::IAIHandlingOverride virtual table[4];
extern __vtbl_ptr_type CTank::ISaveRestoreSnapshot virtual table[6];
extern __vtbl_ptr_type CTank::IObjectGetSFX virtual table[4];
extern __vtbl_ptr_type CTank::ILodHint virtual table[5];
extern __vtbl_ptr_type CTank::ISaveCreationData virtual table[5];
extern __vtbl_ptr_type CTank::IVehicleInstanceSettings virtual table[7];
extern __vtbl_ptr_type CTank::IPostCollisionCallBack virtual table[4];
extern __vtbl_ptr_type CTank::IVehicleInteractions virtual table[12];
extern __vtbl_ptr_type CTank::IMovingObject virtual table[15];
extern __vtbl_ptr_type CTank virtual table[110];
extern __vtbl_ptr_type CTowTruck::IControlPhysicsObject virtual table[6];
extern __vtbl_ptr_type CTowTruck::IAIHandlingOverride virtual table[4];
extern __vtbl_ptr_type CTowTruck::ISaveRestoreSnapshot virtual table[6];
extern __vtbl_ptr_type CTowTruck::IObjectGetSFX virtual table[4];
extern __vtbl_ptr_type CTowTruck::ILodHint virtual table[5];
extern __vtbl_ptr_type CTowTruck::ISaveCreationData virtual table[5];
extern __vtbl_ptr_type CTowTruck::IVehicleInstanceSettings virtual table[7];
extern __vtbl_ptr_type CTowTruck::IPostCollisionCallBack virtual table[4];
extern __vtbl_ptr_type CTowTruck::IVehicleInteractions virtual table[12];
extern __vtbl_ptr_type CTowTruck::IMovingObject virtual table[15];
extern __vtbl_ptr_type CTowTruck virtual table[110];
extern __vtbl_ptr_type sVehicleCallbackHandle virtual table[6];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CFactory<CTowTruck,EFactoryType_TowTruck,ECageType_End> factory_TowTruck;
extern float TURRET_NEG_CONST;
extern float GUN_NEG_CONST;
extern CFactory<CTank,EFactoryType_Tank,ECageType_End> factory_Tank;
extern CFactory<CInputMap_Tank,EFactoryType_InputMap_Tank,ECageType_InputMaps> factory_inputMap_Tank;
extern CFactory<CTankBehaviour_InputMap,EFactoryType_TankBehaviour_InputMap,ECageType_InputMaps> factory_TankBehaviour_InputMap;
extern CSingleton<CVO3Manager,ESingletonType_VO3Manager,ECageType_End> singleton_vo3Manager;
extern CFactory<CVO3Module,EFactoryType_VO3Module,ECageType_End> factory_vo3Module;
extern CSingleton<CVSCTManager,ESingletonType_VSCTManager,ECageType_End> singleton_VSCTManager;
extern CFactory<CVSCTModule,EFactoryType_VSCTModule,ECageType_End> factory_VSCTModule;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type CVSCTManager virtual table[7];
extern __vtbl_ptr_type NHamsterInput::CStickWrapper<CInputModifier_AnalogueSteer<RemappedInput> > virtual table[5];
extern __vtbl_ptr_type NHamsterInput::CButtonWrapper<CInputModifier_Scale<RemappedInput> > virtual table[6];
extern __vtbl_ptr_type NHamsterInput::CStickWrapper<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> > > virtual table[5];
extern __vtbl_ptr_type IVehicle::IControlPhysicsObject virtual table[6];
extern __vtbl_ptr_type IVehicle::IAIHandlingOverride virtual table[4];
extern __vtbl_ptr_type IVehicle::ISaveRestoreSnapshot virtual table[6];
extern __vtbl_ptr_type IVehicle::IObjectGetSFX virtual table[4];
extern __vtbl_ptr_type IVehicle::ILodHint virtual table[5];
extern __vtbl_ptr_type IVehicle::ISaveCreationData virtual table[5];
extern __vtbl_ptr_type IVehicle::IVehicleInstanceSettings virtual table[7];
extern __vtbl_ptr_type IVehicle::IPostCollisionCallBack virtual table[4];
extern __vtbl_ptr_type IVehicle::IVehicleInteractions virtual table[12];
extern __vtbl_ptr_type IVehicle::IMovingObject virtual table[15];
extern __vtbl_ptr_type IVehicle virtual table[110];
extern __vtbl_ptr_type IChunkDataModule virtual table[8];
extern CAllocation *_Q32rit9singleton1ZQ213NHamsterInput11CAllocation55get__Q22rit9singleton1ZQ213NHamsterInput11CAllocation.0$node;

void CreateInPlace_CTowTruck(void *pmemory);
void CTowTruck::~CTowTruck(int __in_chrg);
void CreateInPlace_CTank(void *pmemory);
void CTank::~CTank(int __in_chrg);
void CInputModifier_DigitalSteer<RemappedInput, RemappedInput>::Step();
CAllocation* ri::singleton<NHamsterInput::CAllocation>::create_node();
void CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput>::Step();
CAutoPtr<IChunkDataModule,int> VehicleDataManagerBase<IChunkDataManager, 12, IChunkDataModule>::CreateModule();
void VehicleDataManagerBase<IChunkDataManager, 12, IChunkDataModule>::DeleteModule(CAutoPtr<IChunkDataModule,int> &rpiModule);
CTowTruck* hamster::SHamsterNew<CTowTruck>::New();
CTank* hamster::SHamsterNew<CTank>::New();
void CInputMap_Tank::~CInputMap_Tank(int __in_chrg);
void CVO3Manager::~CVO3Manager(int __in_chrg);
deleter_node*& ri_detail::singleton::deleter_list_begin();
void IVehicle::~IVehicle(int __in_chrg);
void sVehicleCallbackHandle::~sVehicleCallbackHandle(int __in_chrg);
CAutoPtr<IStickInput,int> hamster::CAutoPtr<IStickInput, int> NHamsterInput::CGetInput_Stick::operator()<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> > >(CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>,CInputModifier_DigitalSteer<RemappedInput,RemappedInput> > &input);
CAutoPtr<IButtonInput,int> hamster::CAutoPtr<IButtonInput, int> NHamsterInput::CGetInput_Button::operator()<CInputModifier_Scale<RemappedInput> >(CInputModifier_Scale<RemappedInput> &input);
CAutoPtr<IStickInput,int> hamster::CAutoPtr<IStickInput, int> NHamsterInput::CGetInput_Stick::operator()<CInputModifier_AnalogueSteer<RemappedInput> >(CInputModifier_AnalogueSteer<RemappedInput> &input);
void CTankBehaviour_InputMap::~CTankBehaviour_InputMap(int __in_chrg);
void CVO3Module::~CVO3Module(int __in_chrg);
pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<tVehicleModelUID, void *, 12, less<tVehicleModelUID>, ri::fuz_container_failure_policy>::equal_range(tVehicleModelUID &key);
void*& fuz::fixed_map<tVehicleModelUID, void *, 12, less<tVehicleModelUID>, ri::fuz_container_failure_policy>::operator[](tVehicleModelUID &key);
pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<tVehicleModelUID, void *, 12, less<tVehicleModelUID>, ri::fuz_container_failure_policy>::equal_range(tVehicleModelUID &key);
void CVSCTModule::~CVSCTModule(int __in_chrg);
CInputModifier_AnalogueSteer<RemappedInput> CInputModifier_AnalogueSteer<RemappedInput> InputModifier_AnalogueSteer<RemappedInput>(RemappedInput &stick);
CInputModifier_DigitalSteer<RemappedInput,RemappedInput> CInputModifier_DigitalSteer<RemappedInput, RemappedInput> InputModifier_DigitalSteer<RemappedInput, RemappedInput>(RemappedInput &left, RemappedInput &right);
CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>,CInputModifier_DigitalSteer<RemappedInput,RemappedInput> > CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> > InputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> >(CInputModifier_AnalogueSteer<RemappedInput> &first, CInputModifier_DigitalSteer<RemappedInput,RemappedInput> &second);
void ri::singleton<NHamsterInput::CAllocation>::destroy_node();
CInputModifier_Scale<RemappedInput> CInputModifier_Scale<RemappedInput> InputModifier_Scale<RemappedInput>(RemappedInput &input, float fScale);
creator_function_return_type hamster::CHamsterObjectCreator<CTowTruck, IVehicle>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CTank, IVehicle>::Create();
creator_function_return_type hamster::CCagedObjectCreator<CInputMap_Tank, IDefineInputMap, 27>::Create();
creator_function_return_type hamster::CCagedObjectCreator<CTankBehaviour_InputMap, IVehicleBehaviour_InputMap, 27>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CVO3Manager, CVO3Manager>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CVO3Module, IChunkDataModule>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CVSCTManager, CVSCTManager>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CVSCTModule, IChunkDataModule>::Create();
CAutoPtr<IChunkDataModule,int> VehicleDataManagerBase<IChunkDataManager, 1, IChunkDataModule>::CreateModule();
void VehicleDataManagerBase<IChunkDataManager, 1, IChunkDataModule>::DeleteModule(CAutoPtr<IChunkDataModule,int> &rpiModule);
void CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> >::Step();
void ri_detail::singleton::delete_all();
void IChunkDataModule::~IChunkDataModule(int __in_chrg);
void NHamsterInput::CStickWrapper<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> > >::~CStickWrapper(int __in_chrg);
CAllocation& ri::singleton<NHamsterInput::CAllocation>::get();
void NHamsterInput::CButtonWrapper<CInputModifier_Scale<RemappedInput> >::~CButtonWrapper(int __in_chrg);
void NHamsterInput::CStickWrapper<CInputModifier_AnalogueSteer<RemappedInput> >::~CStickWrapper(int __in_chrg);
void CVSCTManager::~CVSCTManager(int __in_chrg);
void void hamster::SHamsterDelete::operator()<IVehicleBehaviour_InputMap>(IVehicleBehaviour_InputMap *pPointer);
float NHamsterInput::CStickWrapper<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> > >::GetValue();
void NHamsterInput::CStickWrapper<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> > >::Step();
bool in_range__H1ZUi_15fixed_allocatorRCX01N21_b(unsigned int &test, unsigned int &begin, unsigned int &end);
void _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Source_Vehicles.cppnLaaaa();

#endif // PROJECTS_VEHICLES_DEV_VEHICLES_SOURCE_VEHICLES_H
