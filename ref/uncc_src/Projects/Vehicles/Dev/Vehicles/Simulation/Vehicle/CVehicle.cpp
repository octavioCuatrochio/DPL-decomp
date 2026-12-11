// STATUS: NOT STARTED

#include "CVehicle.h"

enum eZone {
	eRight = 0,
	eLeft = 1,
	eNumZones = 2
};

enum eSnapshotFlags {
	eNone = 0,
	eUsePosition = 1,
	eUseOrientation = 2,
	eUseVelocity = 4,
	eUseAngVel = 8,
	eUseSteer = 16,
	eUseFWSpeed = 32,
	eUseRWSpeed = 64,
	eShortHop = 128,
	eDoNotUpdate = 256,
	eAll = -1
};

typedef IVehicle IVehicleInternal;

struct sAnimatePanel {
	ePartSubType partID;
	MAreal delay;
	MAreal time;
	MAm4 start;
	MAm4 end;
};

struct cVehicleHierarchyVLWalker {
private:
	SNewVehicleHierarchyPart *m_pParts;
	sVisitNode *m_pCur;
	
public:
	cVehicleHierarchyVLWalker& operator=();
	cVehicleHierarchyVLWalker();
	cVehicleHierarchyVLWalker();
	cVehicleHierarchyVLWalker();
	void Reset();
	SNewVehicleHierarchyPart& GetCurrentPart();
	uint32 GetPop();
	bool Finished();
	bool AdvanceDepthFirst();
	bool AdvanceDepthFirstRegardless();
	bool AdvanceSkippingChildren();
};

struct sCVehicleCreationDamage {
	uint32 version : 8;
	uint32 size : 8;
	uint32 pad16 : 16;
	float damage[2][2];
	uint32 detach;
	uint16 detachwheel;
	uint16 shotwheel;
	float cdamage;
	unsigned int window[2];
	
	sCVehicleCreationDamage& operator=();
	sCVehicleCreationDamage();
	sCVehicleCreationDamage();
	bool Fill(CVehicle *pVehicle);
};

struct sCVehicleCreationBullets {
	uint32 version : 8;
	uint32 size : 8;
	uint32 pad16 : 16;
	unsigned char holes[20];
	
	sCVehicleCreationBullets& operator=();
	sCVehicleCreationBullets();
	sCVehicleCreationBullets();
	bool Fill(CVehicle *pVehicle);
};

struct sCVehicleCreationData {
	uint32 version : 8;
	uint32 size : 8;
	uint32 hasdamage : 1;
	uint32 hasbullets : 1;
	uint32 tint : 4;
	uint32 useRGBtint : 1;
	uint32 isblownup : 1;
	uint32 pad16 : 8;
	float RGBtint[3];
	float isoft;
	float dbar;
	float bdbar;
	
	sCVehicleCreationData& operator=();
	sCVehicleCreationData();
	sCVehicleCreationData();
	void Fill(CVehicle *pVehicle, sCVehicleCreationDamage &dmg, sCVehicleCreationBullets &blt);
};

struct SWheelDrawData {
	MAreal fFrontWheelAngleY;
	MAreal fFrontWheelAngleX;
	MAreal fRearWheelAngleX;
	float fSuspensionCompression[8];
	
	SWheelDrawData& operator=();
	SWheelDrawData();
	SWheelDrawData();
	void Reset();
};

typedef eState eDSstate;

// warning: multiple differing types with the same name (enum constant not equal)
enum eState {
	eNormal = 0,
	eFrosty = 1,
	eSmashed = 2,
	eNumStates = 3
};

struct sDamageWindow {
	eState state;
	uint32 hits : 8;
	uint32 pad : 16;
	
	sDamageWindow& operator=();
	sDamageWindow();
	sDamageWindow();
	void Reset();
};

struct cDamageSection : IVehicleDamagePart {
private:
	float damage[2];
	eDSstate state;
	int16 flags;
	PHobject *pPhys;
	MAreal autoclosetimer;
	MAreal nocollidetimer;
	MAreal Cdamage;
	MAreal Bdamage;
	MAreal lastdamage;
	MAreal Cdamage3;
	sDamageWindow window;
	
public:
	cDamageSection& operator=();
	cDamageSection();
	/* vtable[1] */ virtual cDamageSection(cDamageSection*, int, void);
	cDamageSection();
	bool RequiresSaving();
	MAreal GetDamage(eZone z);
	MAreal GetCdamage();
	MAreal GetCdamage2();
	MAreal GetCdamage3();
	/* vtable[6] */ virtual MAreal GetTDamage();
	void SetDamage();
	void SetCDamage();
	eDSstate State();
	PHobject* Physics();
	MAreal NoCollide();
	void SetNoCollide();
	/* vtable[2] */ virtual eState GetState();
	/* vtable[4] */ virtual PHobject* GetPhysics();
	/* vtable[5] */ virtual MAreal GetDamage();
	bool GetFlag();
	void SetFlag();
	bool NoRenderPart();
	void Reset();
	void Shutdown(CVehicle *pOwner);
	void Revert(CVehicle *pOwner);
	void Step(CVehicle *pParent, float frac);
	MAreal Damage(cDamageSection *pDS, MAreal impulseL, MAreal CL, MAreal outerR, MAreal lr, MAreal sft, bool applytopanel, bool applytocar, float &IDBar, CVehicle *pOwner);
	void AddBulletDamage();
	/* vtable[7] */ virtual MAreal GetBulletDamage();
	PHobject* DSstatechange(eDSstate newstate, CVehicle *pOwner, MAm4 &partM, bool dochilddetach, PHobject *pLinkTo, bool suppressfragments);
	void DetachDamageVehicle(CVehicle *pOwner);
	void GracefulAutoRevert();
	void EmergencyGetOffMulti(CVehicle *pOwner, bool bnodrop);
	void ForceDetached();
	void CheckMoveHinge(CVehicle *pOwner);
	eState WindowState();
	/* vtable[3] */ virtual eWindowState GetWindowState();
	void HitWindow();
	void DamageWindow();
	void BulletsReset();
	void SetWindowState(eState newstate, CVehicle *pOwner, bool bNoBulletProof);
	void GlassShatter(CVehicle *pOwner);
private:
	void MakePhysical(MAm4 &partM, PHmodelList *pModels, PHobject *pparent, SNewVehicleHierarchyPart &part, SNewVehicleHierarchyDamagingPart &LPD, MAm4 &m4VehicleMatrix, CVehicle *pOwner);
	void MakePhysical();
	void MakeUnPhysical();
	void MultiUnlink(CVehicle *pOwner);
};

struct sPanelData {
	MAv4 m_pos;
	unsigned int m_nActive[2][8];
	float damage[2];
	unsigned int numbuckets[2];
	
	sPanelData& operator=();
	sPanelData();
	sPanelData();
	void Reset();
};

struct sBulletHolder {
	static eVehicleRTModel materials[2];
	uint m_nModels;
	unsigned char m_BulletHoleBkt[800];
	sPanelData m_PanelData[20];
	cQuadDecalBucket *m_pBulletModels[20][2][8];
	
	sBulletHolder& operator=();
	sBulletHolder();
	sBulletHolder();
	sBulletHolder(sBulletHolder*, int, void);
	uint NumModelsHeld();
	bool BulletHoleUsed();
	void Reset();
	void InitPanelPositions(SNewVehicleHierarchyDamagingPart *pDPs, uint numpanels);
	void FreeModels();
	void CheckRebuild(uint panel, cDamageSection &DSec, cBulletDataReader &bullets, eVehiclePriority pri, MAm4 &m4VehicleMatrix, CVehicle *pOwner);
	void Draw(int32 panelindex, CAutoPtr<IViewport_Draw,int> piViewport, MAm4 &transform, bool bDrawGlass, sPassLightsAround *pcopylight, bool dolight);
	void FreeBucket(CAutoPtr<const IVehicleSpecificationInternal,int> piSpec, int panel, int material, int bucket);
	bool ReleaseRTModel(CAutoPtr<const IVehicleSpecificationInternal,int> piSpec, MAv4 &refpos, MAm4 &m4VehicleMatrix);
	void AddBulletHole(int32 holeindex, int32 panelindex, cDamageSection *pDSec, cBulletDataReader &bullets, eVehiclePriority pri, CVSfxBulletImpact *pSFX, MAm4 &m4VehicleMatrix, CVehicle *pOwner);
	uint GetBulletMaterial();
	uint BulletsHeld();
};

struct CAutoPtr<const IVehicleSpecificationInternal,int> {
	IVehicleSpecificationInternal *m_pPointer;
	
	CAutoPtr<const IVehicleSpecificationInternal,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const IVehicleSpecificationInternal,int>& operator=();
	IVehicleSpecificationInternal* operator->();
	IVehicleSpecificationInternal* operator IVehicleSpecificationInternal *();
	bool operator<();
};

struct sData {
	MAm4 m_trans;
	MAm4 m_prtrans;
	bool m_bIdentity;
	bool m_bOverride;
	bool m_bLastIdentity;
	bool m_bLastOverride;
	bool m_bMiss1Store;
};

struct sMovingPart : IVehicleMovingPart {
	sData data;
	
	sMovingPart& operator=();
	sMovingPart();
	/* vtable[1] */ virtual sMovingPart(sMovingPart*, int, void);
	sMovingPart();
	void Reset();
	/* vtable[2] */ virtual MAm4 GetTransform();
	void SetTransform();
	bool CanInterpolate();
	bool NoNeedSave();
	bool Update();
};

struct sLampState {
	float alpha;
	int iFramesOn;
	bool bItsOn;
	bool bBroke;
	bool bExternal;
	bool bCanBlur;
	
	sLampState& operator=();
	sLampState();
	sLampState();
	void Reset();
	bool IsActive();
	bool IsOn();
	void ItsOn();
	void ItsBroke();
	void SmashIt(CVehicle *pOwner, ePartSubType type);
	void SetExternally();
	bool IsExternallySet();
	bool LampBlurs();
	int& BlurLampFrames();
	bool LampObscured();
};

struct cDamageSectionHolder {
private:
	cDamageSection m_DSecs[20];
	
public:
	cDamageSectionHolder& operator=();
	cDamageSectionHolder();
	cDamageSectionHolder();
	cDamageSectionHolder(cDamageSectionHolder*, int, void);
	cDamageSection& GetDSec(uint i);
	cDamageSection& GetDSec();
	void Shutdown();
	int32 GetMyDPID(cDamageSection *pDSec);
	void ResetDamage(CVehicle *pOwner, CAutoPtr<const IVehicleSpecification,int> piSpec);
	void DissolveMulti(CVehicle *pOwner, bool bkeepparts);
};

struct cMovingPartHolder {
private:
	sMovingPart m_MParts[20];
	MAm4 m_FlatHierarchy[20];
	
public:
	cMovingPartHolder& operator=();
	cMovingPartHolder();
	cMovingPartHolder();
	cMovingPartHolder(cMovingPartHolder*, int, void);
	sMovingPart& GetMPart(uint i);
	sMovingPart& GetMPart();
	void ResetMovingParts();
	bool Update();
	MAm4* GetFlatHierarchy();
};

struct sAnimatingPanel {
	sOpenTheDoor params;
	MAm4 from;
	MAm4 to;
	MAv4 vel;
	MAv4 avel;
	MAreal ootimefull;
	
	sAnimatingPanel& operator=();
	sAnimatingPanel();
	sAnimatingPanel();
	void Init(sOpenTheDoor *pParams, CAutoPtr<const IVehicleSpecificationInternal,int> piSpecification);
};

struct sAnimatingPanelManager {
	sAnimatingPanel doors[8];
	int32 ndoors;
	
	sAnimatingPanelManager& operator=();
	sAnimatingPanelManager();
	sAnimatingPanelManager();
	void Reset();
	sAnimatingPanel* AddDoor(sOpenTheDoor *pParams, CAutoPtr<const IVehicleSpecificationInternal,int> piSpec);
	int32 RemoveDelayedDoorOpening(ePartSubType part);
	int32 GetDoorOpening(ePartSubType part, sDoorAnimationState *pDoorState);
	void Step(float frac);
	bool Active();
};

struct sDamageWheel {
	float cdamage;
	float nocollide;
	bool bShot;
	bool bOff;
	
	sDamageWheel& operator=();
	sDamageWheel();
	sDamageWheel();
	void Reset();
	void Step();
	void SetWheelShot();
	void SetWheelDetached();
	bool TyreShot();
	bool WheelDetached();
};

struct sDamageWheelHolder {
	sDamageWheel damagewheel[8];
	bool bTouched;
	
	sDamageWheelHolder& operator=();
	sDamageWheelHolder();
	sDamageWheelHolder();
	void Reset();
	void Step();
	void SetWheelShot();
	void SetWheelDetached();
	bool TyreShot(uint i);
	bool WheelDetached(uint i);
	bool Touched();
};

struct sEngineDamage {
	CVSfxEngineSmoke *pEngineSmoke;
	float engineFireSound;
	float fuse;
	float nocollidetime;
	
	sEngineDamage& operator=();
	sEngineDamage();
	sEngineDamage();
	sEngineDamage(sEngineDamage*, int, void);
	void Reset();
	void Shutdown();
};

struct sSirenState {
	float debounce;
	bool state;
	
	sSirenState& operator=();
	sSirenState();
	sSirenState();
	void Reset();
	void Step();
	void Toggle();
	void Synch();
};

struct sPassenger {
	CAutoPtr<ICharacter,int> piChar;
	bool bCanBeDetached;
};

struct cFixedStack<CVehicle::sPassengers::sPassenger,6> {
private:
	sPassenger m_Stack[6];
	sPassenger *m_pNext;
	
public:
	cFixedStack();
	bool empty();
	int size();
	sPassenger& top();
	void push();
	void pop();
	void pop();
	sPassenger& operator[]();
	sPassenger& operator[]();
	void reset();
	void clear();
	sPassenger* raw();
private:
	cFixedStack();
	cFixedStack<CVehicle::sPassengers::sPassenger,6>& operator=();
};

struct sPassengers {
	cFixedStack<CVehicle::sPassengers::sPassenger,6> passengers;
	
	sPassengers& operator=();
	sPassengers();
	sPassengers();
	void Reset();
	int Find(EVehicleDoor eCharDoor);
	int Find();
	bool Add(sPassenger &addme);
	bool Remove(CAutoPtr<ICharacter,int> piChar);
	bool Remove();
	uint Get(CAutoPtr<ICharacter,int> *pCharacters, uint max);
	void SetLodHint(ELodHint lh);
	void BlowOut(CVehicle *pOwner);
	void ExitVehicleImmediate();
};

struct CVehicle : IVehicle {
	CAutoPtr<const IHandlingInternal,int> m_piQueryHandling;
	CAutoPtr<const IVehicleSpecificationInternal,int> m_piSpecification;
	CAutoPtr<IVehicleManager,int> m_piManager;
	CAutoPtr<ISFXServer,int> m_piSFXServer;
	CAutoPtr<IVehicle,int> m_piOverride;
	SNewVehicleHierarchyHeader *m_pHierarchy;
	SNewVehicleHierarchyPart *m_pParts;
	SNewVehicleHierarchyDamagingPart *m_pDParts;
	SNewVehicleHierarchyMovingPart *m_pHMParts;
	SNewVehicleHierarchyInstancePart *m_pIParts;
	SNewVehicleHierarchyMarkerPoint *m_pMarkers;
	sVisitNode *m_pPanelsVL;
	sVisitNode *m_pWheelsVL;
	sVisitNode *m_pLampsVL;
	sVisitNode *m_pMPVL;
	uint32 *m_pMPLUT;
	uint32 *m_pDPLUT;
	PHmodelList *m_pModels;
	int32 m_NumDS;
	int32 m_NumMP;
	cVehicleProperties *m_pParams;
	MAreal m_BR;
	uint32 *m_pBullets;
	ELodHint m_eLodHint;
	MAv4 m_Tint;
	eVehiclePriority m_RenderingPri;
	float m_fCrumple[2][2];
	sBulletHolder *m_pBulletHoleMgr;
	SWheelDrawData m_wheelDrawData;
	SWheelDrawData m_previousWheelDrawData;
	cDamageSectionHolder *m_pDSecs;
	cMovingPartHolder *m_pMParts;
	sLampState m_Lamps[20];
	cCameraSpaceInstanceTrail m_LampTrail;
	ELodType m_LodDrawn;
	float m_LightFlashTimer;
	int32 m_MChassisDPID;
	bool m_bExploded;
	bool m_bKaboomed;
	bool m_bChassisBroken;
	bool m_bIsBulletProof;
	bool m_bNitro;
	bool m_bDrawVirtualShadow;
	sDamageWheelHolder m_damagewheels;
	sEngineDamage m_EngineDamage;
	float m_60Hztimer;
	float m_30Hztimer;
	CAutoPtr<IHandlingInternal,int> m_piHandling;
	CAutoPtr<ICharacter,int> m_piDriver;
	bool m_bCanDetachDriver;
	float m_HornRand;
	MAreal m_HornVolume;
	float m_ISoft;
	float m_ESoft;
	float m_IFrag;
	float m_WSoft;
	float m_BSoft;
	float m_BonnetDetacher;
	float m_AcceleratorDisabler;
	float m_AcceleratorDisablerTime;
	sVehicleCallbackHandle m_CBHandle;
	int32 m_PhysicalPartCount;
	int32 m_bMultiAllowed;
	eVehiclePriority m_PhysicsPri;
	PHmulti *m_pMulti;
	cMutableCollisionShape *m_pLocalMCol;
	cMutableCollisionShape *m_pMCol;
	SVehicleManipulationPacket m_ForcedInputs;
	bool m_bForcedControl;
	bool m_bRecordedVehicle;
	bool m_bYoureOnCandidCamera;
	bool m_bDoesntBlowUpWhenShotUp;
	bool m_bInvincibleTyres;
	bool m_bStepHierarchyFlattened;
	bool m_bInitialised;
	bool m_bDead;
	bool m_bNoBrakeSound;
	bool m_bGlassShatterEvent;
	bool m_bGlassFrostEvent;
	bool m_bSoundHasSteppedFlag;
	bool m_bForcePark;
	int8 m_TintIdx;
	int8 m_variant;
	uint8 m_ubSpinDebrisCounter;
	uint8 m_LongBoxIndex;
	uint8 m_LongBoxZAxis;
	float m_CrumpleZoneL[2];
	ePartSubType m_LastPanelClosed;
	int m_bDamageFXEmbargo;
	float m_IDBar;
	float m_BDBar;
	MAv3 m_CacheVel;
	MAv3 m_CacheAV;
	cNetworkVehicleTransmitterWrapper *m_pNetworkWrapper;
	unsigned int m_NetworkHandle;
	sCustomCar *m_pChav;
	uint32 *m_pDamageBuffer;
	float m_Temp;
	float m_TempDelay;
	sSirenState m_SirenState;
	sAnimatingPanelManager *m_pDoorOpener;
	sPassengers m_Passengers;
	CAutoPtr<IVehicle,int> m_piPartner;
	MAreal m_DisconnectTimer;
	eVehicleMainPhysicsState m_PhysicsState;
	
	CVehicle& operator=();
	/* vtable[1] */ virtual CVehicle();
private:
	CVehicle();
public:
	/* vtable[6] */ virtual void Initialise(void *pData, CAutoPtr<IHandling,int> piHandling, CAutoPtr<const IVehicleSpecification,int> piSpecification);
	/* vtable[7] */ virtual void Initialise();
	void RestoreState(void *pData);
	/* vtable[14] */ virtual void RestoreDamage(void *creationdata);
	/* vtable[15] */ virtual void ResetDamage();
	/* vtable[2] */ virtual void SetTint(uint32 colour);
	/* vtable[3] */ virtual uint32 GetTint();
	/* vtable[4] */ virtual void SetIValue(eIValue val, float f);
	/* vtable[3] */ virtual void ApplyImpulseAtCOG(MAv4ref impulse, MAv4ref torque);
	/* vtable[4] */ virtual void ApplyImpulseAtPoint(MAv4ref impulse, MAv4ref point);
	/* vtable[2] */ virtual void ApplyPhysicsState(cMaskedSnapshot *pState);
	/* vtable[2] */ virtual void SendManipulationPacket(SVehicleManipulationPacket &rPacket);
	/* vtable[3] */ virtual bool IsUnderForcedControls();
	/* vtable[4] */ virtual void ForceControls(bool onoff, SVehicleManipulationPacket *ppkt);
	/* vtable[86] */ virtual cNetworkVehicleTransmitterWrapper* GetNetworkWrapper();
	/* vtable[8] */ virtual void SetNetworkWrapper(cNetworkVehicleTransmitterWrapper *pWrap);
	/* vtable[9] */ virtual void SetNetworkHandle(unsigned int handle);
	/* vtable[10] */ virtual unsigned int GetNetworkHandle();
	/* vtable[11] */ virtual void SetCustomCarData(sCustomCar *pChav, cVehicleProperties *pProps, void *pBuffer);
	/* vtable[12] */ virtual sCustomCar* GetCustomCarData();
	/* vtable[13] */ virtual cVehicleProperties* GetVehicleProperties();
	/* vtable[87] */ virtual void SendManipulationPacketInternal(SVehicleManipulationPacket &rPacket);
	/* vtable[5] */ virtual MAreal GetHornVolume();
	/* vtable[4] */ virtual MAm4 GetMatrix();
	/* vtable[18] */ virtual void Draw(CAutoPtr<IViewport_Draw,int> piViewport);
	/* vtable[16] */ virtual void Step();
	/* vtable[17] */ virtual void PostPhysicsStep();
	/* vtable[3] */ virtual void SetLodHint(ELodHint eLodHint);
	/* vtable[2] */ virtual ELodHint GetLodHint();
	/* vtable[19] */ virtual ELodType HowWereYouDrawn();
	/* vtable[20] */ virtual bool SetPhysicsState(eVehicleMainPhysicsState in);
	eVehicleMainPhysicsState GetPhysicsState();
	bool MakeStaticInternal();
	bool MakeDynamicInternal();
	bool MakeInfiniteMassInternal();
	/* vtable[2] */ virtual SSizeAndAlignment GetCreationDataSizeAndAlignment(uint32 flags);
	/* vtable[3] */ virtual void SaveCreationData(void *pBuffer, unsigned int nSize, uint32 flags);
	/* vtable[83] */ virtual void SaveCreationDataInternal(void *pData);
	/* vtable[84] */ virtual size_t GetCreationDataSize();
	/* vtable[85] */ virtual uint32 GetCreationDataVersion();
	/* vtable[38] */ virtual IVehicleDamagePart* GetDamagePart(int32 index);
	IVehicleDamagePart* GetDamagePart();
	/* vtable[39] */ virtual IVehicleMovingPart* GetMovingPart(int32 index);
	IVehicleMovingPart* GetMovingPart();
	/* vtable[45] */ virtual void MoveAMovingPart(int32 index, MAm4 &Tin, bool bOverride, bool bIdentity);
	PHobject* ForceDPStateChangeInternal(int32 dpid, eState newstate, PHobject *pLinkMeInstead, bool nofragments);
	/* vtable[46] */ virtual void ForceDPStateChange(int32 dpid, eState newstate, PHobject *pLinkMeInstead, bool nofragments);
	/* vtable[47] */ virtual void GetFlattenedPartTransform(int32 pid, MAm4 &out);
	/* vtable[40] */ virtual bool IsWheelShot(eWheelIndex i);
	/* vtable[41] */ virtual bool IsWheelDetached(eWheelIndex i);
	/* vtable[42] */ virtual MAv4 GetWheelContactPosition(eWheelIndex i);
	/* vtable[43] */ virtual MAv4 GetWheelCentrePosition(eWheelIndex i);
	/* vtable[44] */ virtual MAv4 GetDamageWheelContactPosition(eWheelIndex i);
	/* vtable[48] */ virtual float GetDoorOpenPosition(int32 pid, ePartSubType pst, bool &bIsHeOff, sDoorAnimationState *pDoorState);
	/* vtable[49] */ virtual bool IsDoorBlocked(ePartSubType stype, float atposition);
	/* vtable[50] */ virtual uint ExpandedBoundingBoxCheck(float scale, PHWorlCollisionResult *resultlist, MAint maxresults);
	/* vtable[51] */ virtual bool IsImmobilised();
	/* vtable[52] */ virtual bool IsDead();
	/* vtable[60] */ virtual float GetVehicleWidth();
	/* vtable[61] */ virtual MAv3 GetVehicleSize();
	/* vtable[62] */ virtual float GetVehicleChassisBaseHeight();
	/* vtable[24] */ virtual void SendVehicleMessage(IVehicleMessage &msg);
	/* vtable[53] */ virtual bool RegisterBulletHit(MAv4 &contactpos, MAv4 &contactnorm, float hitdistance);
	/* vtable[56] */ virtual void ActivateLamp(ePartSubType type, bool onoff, bool over);
	/* vtable[57] */ virtual void DisableBrakeSound(bool onoff);
	/* vtable[58] */ virtual void SetEngineTweak(float f);
	/* vtable[59] */ virtual void SetTractionTweak(float f);
	/* vtable[69] */ virtual bool ReleaseRTModel(MAv4 &refpos);
	/* vtable[70] */ virtual uint NumRTModelsHeld();
	/* vtable[71] */ virtual void* BulletHolder();
	/* vtable[72] */ virtual uint BulletsHeld();
	/* vtable[73] */ virtual void ReleaseBulletHolder();
	CAutoPtr<IVehicleManager,int> GetManager();
	void RegenerateDoesNotExistFlags();
	void GetBulletHolder();
	bool GetBulletHolderIfNecessary();
	bool GetDamageSectionHolderIfNecessary();
	bool GetMovingPartHolderIfNecessary();
	bool GetAnimatingPanelManagerIfNecessary();
	bool GetMutableCollisionIfNecessary();
	/* vtable[74] */ virtual bool ReleaseDamageSectionHolder();
	/* vtable[75] */ virtual bool ReleaseMovingPartHolder();
	/* vtable[76] */ virtual bool ReleaseAnimatingPanelManager();
	/* vtable[77] */ virtual bool ReleaseCollisionShape();
	/* vtable[26] */ virtual CAutoPtr<IHandling,int> GetHandling();
	/* vtable[27] */ virtual void GetSoundData(VEHICLE_SOUND_DATA2 &soundData);
	/* vtable[28] */ virtual void SetDriver(CAutoPtr<ICharacter,int> driver, bool bCanBeDetached);
	bool CanDetachDriver();
	/* vtable[29] */ virtual CAutoPtr<ICharacter,int> GetDriver();
	/* vtable[30] */ virtual bool AddPassenger(CAutoPtr<ICharacter,int> piChar, bool bCanBeDetached);
	/* vtable[31] */ virtual bool RemovePassenger(CAutoPtr<ICharacter,int> piChar);
	/* vtable[32] */ virtual uint GetPassengers(CAutoPtr<ICharacter,int> *pCharacters, uint max);
	/* vtable[33] */ virtual CAutoPtr<ICharacter,int> GetPassenger(EVehicleDoor passengerDoor);
	bool AddEnterExitCharacter(CAutoPtr<ICharacter,int> piEnterExitChar);
	bool RemoveEnterExitCharacter(CAutoPtr<ICharacter,int> piEnterExitChar);
	uint GetEnterExitCharacters(CAutoPtr<ICharacter,int> *piEnterExitCharacters, uint max);
	CAutoPtr<ICharacter,int> GetEnterExitCharacter(EVehicleDoor enterExitDoor);
	/* vtable[34] */ virtual void ForcePark(bool b);
	bool IsParked();
	/* vtable[25] */ virtual CAutoPtr<const IVehicleSpecification,int> GetSpecification();
	/* vtable[3] */ virtual eVehiclePriority GetPhysicsPriority();
	/* vtable[5] */ virtual eVehiclePriority GetRenderingPriority();
	/* vtable[2] */ virtual eVehiclePriority SFXRenderingPriority();
	/* vtable[2] */ virtual void SetPhysicsPriority(eVehicleControl pri);
	/* vtable[4] */ virtual void SetRenderingPriority(eVehiclePriority pri);
	/* vtable[6] */ virtual void SetCollisionGroup(uint32 group);
	/* vtable[8] */ virtual void SetCollisionLineCheckFlags(uint32 flags);
	/* vtable[7] */ virtual uint32 GetCollisionGroup();
	/* vtable[9] */ virtual uint32 GetCollisionLineCheckFlags();
	/* vtable[2] */ virtual void UseAIOverrideHandling(eCheatSettings settings);
	/* vtable[10] */ virtual void UseRecordedVehiclePhysics(bool onoff);
	/* vtable[5] */ virtual void InvincibleTyres(bool onoff);
	/* vtable[35] */ virtual MAreal QueryVehicleDamage(bool undriveablefull);
	/* vtable[88] */ virtual MAreal QueryVehicleDamageInternal();
	/* vtable[36] */ virtual eVehicleDeathState QueryVehicleDeathState();
	/* vtable[37] */ virtual void ForceBreakdown();
	/* vtable[2] */ virtual void PostCollisionCallBack(PHbaseObj *object, PHbaseObj *collidedObject, PHcollisionFrameInfo *collisionFrameInfo, MAv3 *impulse);
	void PostCollisionCallBackInternal(PHbaseObj *object, PHbaseObj *collidedObject, PHcollisionFrameInfo *collisionFrameInfo, MAv3 *impulse);
	/* vtable[2] */ virtual SSizeAndAlignment GetReplaySnapshotSizeAndAlignment();
	/* vtable[3] */ virtual void SaveReplaySnapshot(void *pBuffer, unsigned int nSize);
	/* vtable[4] */ virtual void RestoreReplaySnapshot(void *pData, void *pData2, float frac);
	/* vtable[3] */ virtual MAv4 GetPosition();
	/* vtable[5] */ virtual MAreal GetHeading();
	/* vtable[7] */ virtual MAreal GetSpeed();
	/* vtable[8] */ virtual MAv4 GetVelocity();
	/* vtable[10] */ virtual MAreal GetBoundingRadius();
	/* vtable[9] */ virtual MAreal GetTopSpeed();
	/* vtable[11] */ virtual float movingObjectWidth();
	/* vtable[12] */ virtual float movingObjectLength();
	/* vtable[13] */ virtual float movingObjectHeight();
	/* vtable[97] */ virtual void TruckSendVehicleManipulationPacket();
	/* vtable[98] */ virtual void TrailerVetManipulationPacket();
	/* vtable[99] */ virtual void TruckContact();
	/* vtable[100] */ virtual bool CanHook();
	/* vtable[101] */ virtual bool Hooked();
	/* vtable[102] */ virtual void TrailerHookup(CAutoPtr<IVehicle,int> pTo);
	/* vtable[103] */ virtual void TrailerUnHook();
	/* vtable[104] */ virtual MAv4 GetHookPos();
	/* vtable[105] */ virtual void RegisterCallback();
	/* vtable[106] */ virtual void UnregisterCallback();
	void CoreInitialise(CAutoPtr<IHandling,int> piHandling, CAutoPtr<const IVehicleSpecification,int> piSpecification);
	void UpdateState();
	void UpdateSFX();
	void UpdateMovingParts();
	void UpdateMovingPartsTransforms(MAm4 &m4VehicleMatrix, bool changingtransforms);
	void UpdateLamps();
	void InitLamps();
	void StepEngineDamage(float frac);
	void ResetDamageSections();
	void ResetMovingParts();
	void ForceOutOfGround();
	/* vtable[65] */ virtual cMutableCollisionShape* GetDefaultMutableCollisionShape();
	/* vtable[66] */ virtual void SwapCollisionShape(cMutableCollisionShape *pShape);
	/* vtable[67] */ virtual void ResetCollisionShape();
	/* vtable[68] */ virtual cMutableCollisionShape* GetCollisionShape();
	/* vtable[63] */ virtual bool IncPhysicalChildren();
	/* vtable[64] */ virtual void DecPhysicalChildren();
	/* vtable[79] */ virtual PHmulti* GetMulti();
	/* vtable[80] */ virtual uint GetPhysicsObjects(PHbaseObj **list, uint maxreturn);
	/* vtable[78] */ virtual bool DissolveMulti(bool bkeepparts);
	/* vtable[81] */ virtual void SetOverrideIVehicle(CAutoPtr<IVehicle,int> piProxy);
	/* vtable[82] */ virtual bool GetBoundingBoxHack(MAv4 &hack);
	ePartSubType GetMyPartSubType(cDamageSection *pDSec);
	uint GetMyLPID(sLampState *pLS);
	void GlassShatter(int32 dpid);
	void SmashIt(ePartSubType type, uint lpid);
	MAv3 GetHingeCrumpleOffset(int32 dpid, MAv3 &pos);
	bool HingeIsInCrumpleZone(int32 dpid);
	bool PositionIsInFrontCrumpleZone(MAv3 &pos);
	bool PositionIsInRearCrumpleZone(MAv3 &pos);
	void InitialiseDamageSections(sCVehicleCreationDamage &nVDmg);
	bool Touched();
	void DrawVehicleHierarchy(MAm4 &m4VehicleMatrix, ELodType carlod, MAreal fStepFraction, CAutoPtr<IViewport_Draw,int> piViewport, MAreal LodMeasure);
	void DrawVehicleHierarchyLite(MAm4 &m4VehicleMatrix, ELodType carlod, MAreal fStepFraction, CAutoPtr<IViewport_Draw,int> piViewport, MAreal LodMeasure);
	bool AnyLampsOn();
	void CorrectVehicleOrigin(MAv4 &pos);
	void CorrectVehicleOrigin();
	void GetDrawBaseMatrix();
	void UpdateCrumpleZones(bool updatecollision);
	void DoDecalMorphing(MAm4 &m4VehicleMatrix);
	void BeginRelocatedDataSection();
	void EndRelocatedDataSection();
	void RetrieveHierarchyData();
	void StepFlattenHierarchy();
	void CopyCollisionModel(PHobject *pPhys);
	void MakeMulti();
	void UnMakeMulti();
	MAv3 GetCachedAV();
	MAv3 GetCachedVel();
	void GetVehicleMatrix(MAm4 &m4VehicleMatrix, MAm4 &inverse);
	MAreal GetLRPosition(MAv3 &colpoint);
	bool GetCollisionValues(PHbaseObj *object, PHcollisionFrameInfo *collisionFrameInfo, MAv3 *impulse, bool noearlyexit, MAreal &impulseL, MAv3 &impulseN, MAv3 &colpoint, bool &collidedmaincar);
	void ChildDetach(cDamageSection *pDSec, SNewVehicleHierarchyPart &currentPart, MAm4 &currenttransform, bool nofragments);
	void DetachLinkedPhysicalChildren(cDamageSection *pDSec, SNewVehicleHierarchyPart &currentPart, MAm4 &currenttransform, bool nofragments);
	void PanelCollide(SNewVehicleHierarchyPart &currentPart, cDamageSection *pDSec, SNewVehicleHierarchyDamagingPart *pLPD, MAreal impulseL, MAv3 &impulseN, MAreal lr, MAm4 &trans, MAv3 colpoint, bool maincarcollision);
	void WheelDetachFromImpact(MAm4 &m4VehicleMatrix, MAv4 colpoint, MAreal impulseL);
	void PopTheLot();
	void CriticalStrike(bool bullet);
	/* vtable[55] */ virtual void Kaboom();
	/* vtable[54] */ virtual void Explode();
	void DetachWheel(SNewVehicleHierarchyPart &wpart, MAm4 &m4VehicleMatrix);
	void Overheat();
	void DoSpinningDebris();
	bool HasBulletproofGlass();
	bool IsMultiAllowed();
	sVehicleCallbackHandle& GetCBHandle();
	CVehicle();
	bool Query60HzEdge();
	bool Query30HzEdge();
	static float GetFlashingFade(/* parameters unknown */);
	bool GetInvincible();
	bool GetIndestructible();
};

struct SHamsterObject_OnHeap<CVehicle,hamster::EFactoryType,EFactoryType_Vehicle,IVehicle> {
	SHamsterObject_OnHeap<CVehicle,hamster::EFactoryType,EFactoryType_Vehicle,IVehicle>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CVehicle,hamster::EFactoryType,EFactoryType_Vehicle,IVehicle>,hamster::SHamsterObject_InCage<CVehicle,hamster::EFactoryType,EFactoryType_Vehicle,IVehicle,ECageType_End> > : SHamsterObject_OnHeap<CVehicle,hamster::EFactoryType,EFactoryType_Vehicle,IVehicle> {
};

struct CHamsterObject<CVehicle,hamster::EFactoryType,EFactoryType_Vehicle,IVehicle,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CVehicle,hamster::EFactoryType,EFactoryType_Vehicle,IVehicle>,hamster::SHamsterObject_InCage<CVehicle,hamster::EFactoryType,EFactoryType_Vehicle,IVehicle,ECageType_End> > {
};

struct CFactory<CVehicle,EFactoryType_Vehicle,ECageType_End> : CHamsterObject<CVehicle,hamster::EFactoryType,EFactoryType_Vehicle,IVehicle,ECageType_End> {
};

typedef cInitLightingSettings InitLightingSettings;
typedef cBatchLinearMorphInstance BatchLinearMorphInstance;

struct cFixedStack<MAm4 *,8> {
private:
	MAm4 *m_Stack[8];
	MAm4 **m_pNext;
	
public:
	cFixedStack();
	bool empty();
	int size();
	MAm4*& top();
	void push();
	void pop();
	void pop();
	MAm4*& operator[]();
	MAm4*& operator[]();
	void reset();
	void clear();
	MAm4** raw();
private:
	cFixedStack();
	cFixedStack<MAm4 *,8>& operator=();
};

struct DrawLoopBranchProceed {
	DrawLoopBranchProceed& operator=();
	DrawLoopBranchProceed();
	DrawLoopBranchProceed();
	bool operator()(cVehicleHierarchyVLWalker &walker, cFixedStack<MAm4 *,8> &pmatstack, MAm4 **pmidtrans, cDamageSectionHolder *pDSecs);
};

static float headlightConeAngle_g = 0.8f;
static float headlightConeLength_g = 20.f;
static CVehicle *gpBulletedVehicle = NULL;
uint nCVehicleDebug::gMaxHigh = 30;

unsigned int nVehiclePhysicsGroups::VehicleCollisionGroups[12] = {
	/* [0] = */ 7,
	/* [1] = */ 1,
	/* [2] = */ 7,
	/* [3] = */ 7,
	/* [4] = */ 7,
	/* [5] = */ 7,
	/* [6] = */ 7,
	/* [7] = */ 5,
	/* [8] = */ 5,
	/* [9] = */ 4,
	/* [10] = */ 6,
	/* [11] = */ 1
};

unsigned int nVehiclePhysicsGroups::VehicleLineCheckFlags[12] = {
	/* [0] = */ 207,
	/* [1] = */ 207,
	/* [2] = */ 207,
	/* [3] = */ 207,
	/* [4] = */ 207,
	/* [5] = */ 207,
	/* [6] = */ 207,
	/* [7] = */ 207,
	/* [8] = */ 207,
	/* [9] = */ 207,
	/* [10] = */ 207,
	/* [11] = */ 207
};

eVehicleRTModel sBulletHolder::materials[2] = {
	/* [0] = */ eVRTMBulletHoles,
	/* [1] = */ eVRTMBulletHolesGlass
};

size_t sizeof_sbulletholder = 4016;
size_t sizeof_cdamagesectionholder = 960;
size_t sizeof_cmovingpartholder = 4480;
size_t sizeof_cmutablecollisionshape = 1840;
size_t sizeof_canimatingpanelmanager = 1680;
size_t sizeof_clampstateholder;
size_t sizeof_cvehicle = 1552;
void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type CVehicle::IControlPhysicsObject virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::~CVehicle,
		/* .__delta2 = */ 30552
	},
	/* [2] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::ApplyPhysicsState,
		/* .__delta2 = */ -31944
	},
	/* [3] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::ApplyImpulseAtCOG,
		/* .__delta2 = */ -32184
	},
	/* [4] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::ApplyImpulseAtPoint,
		/* .__delta2 = */ -32064
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CVehicle::IAIHandlingOverride virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::~CVehicle,
		/* .__delta2 = */ 30552
	},
	/* [2] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::UseAIOverrideHandling,
		/* .__delta2 = */ 28784
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CVehicle::ISaveRestoreSnapshot virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::~CVehicle,
		/* .__delta2 = */ 30552
	},
	/* [2] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetReplaySnapshotSizeAndAlignment,
		/* .__delta2 = */ 29136
	},
	/* [3] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::SaveReplaySnapshot,
		/* .__delta2 = */ 29200
	},
	/* [4] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::RestoreReplaySnapshot,
		/* .__delta2 = */ 29248
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CVehicle::IObjectGetSFX virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::~CVehicle,
		/* .__delta2 = */ 30552
	},
	/* [2] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::SFXRenderingPriority,
		/* .__delta2 = */ 28008
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CVehicle::ILodHint virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::~CVehicle,
		/* .__delta2 = */ 30552
	},
	/* [2] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetLodHint,
		/* .__delta2 = */ 24960
	},
	/* [3] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::SetLodHint,
		/* .__delta2 = */ 24776
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CVehicle::ISaveCreationData virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::~CVehicle,
		/* .__delta2 = */ 30552
	},
	/* [2] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetCreationDataSizeAndAlignment,
		/* .__delta2 = */ 31024
	},
	/* [3] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::SaveCreationData,
		/* .__delta2 = */ -6184
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CVehicle::IVehicleInstanceSettings virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::~CVehicle,
		/* .__delta2 = */ 30552
	},
	/* [2] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::SetTint,
		/* .__delta2 = */ 21808
	},
	/* [3] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetTint,
		/* .__delta2 = */ -32312
	},
	/* [4] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::SetIValue,
		/* .__delta2 = */ 24296
	},
	/* [5] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::InvincibleTyres,
		/* .__delta2 = */ 28976
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CVehicle::IPostCollisionCallBack virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::~CVehicle,
		/* .__delta2 = */ 30552
	},
	/* [2] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::PostCollisionCallBack,
		/* .__delta2 = */ 31792
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CVehicle::IVehicleInteractions virtual table[12] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::~CVehicle,
		/* .__delta2 = */ 30552
	},
	/* [2] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::SetPhysicsPriority,
		/* .__delta2 = */ 28016
	},
	/* [3] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetPhysicsPriority,
		/* .__delta2 = */ 27992
	},
	/* [4] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::SetRenderingPriority,
		/* .__delta2 = */ 28248
	},
	/* [5] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetRenderingPriority,
		/* .__delta2 = */ 28000
	},
	/* [6] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::SetCollisionGroup,
		/* .__delta2 = */ 28256
	},
	/* [7] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetCollisionGroup,
		/* .__delta2 = */ 28672
	},
	/* [8] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::SetCollisionLineCheckFlags,
		/* .__delta2 = */ 28464
	},
	/* [9] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetCollisionLineCheckFlags,
		/* .__delta2 = */ 28728
	},
	/* [10] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::UseRecordedVehiclePhysics,
		/* .__delta2 = */ 28904
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CVehicle::IMovingObject virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::~CVehicle,
		/* .__delta2 = */ 30552
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IGetPosition::GetPosition,
		/* .__delta2 = */ -18576
	},
	/* [3] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetPosition,
		/* .__delta2 = */ 31168
	},
	/* [4] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetMatrix,
		/* .__delta2 = */ 30784
	},
	/* [5] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetHeading,
		/* .__delta2 = */ 31288
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IMovingObject::GetHeadingVector,
		/* .__delta2 = */ 30088
	},
	/* [7] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetSpeed,
		/* .__delta2 = */ 31336
	},
	/* [8] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetVelocity,
		/* .__delta2 = */ 31384
	},
	/* [9] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetTopSpeed,
		/* .__delta2 = */ 31440
	},
	/* [10] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetBoundingRadius,
		/* .__delta2 = */ 31432
	},
	/* [11] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::movingObjectWidth,
		/* .__delta2 = */ 31472
	},
	/* [12] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::movingObjectLength,
		/* .__delta2 = */ 31488
	},
	/* [13] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::movingObjectHeight,
		/* .__delta2 = */ 31504
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CVehicle virtual table[110] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::~CVehicle,
		/* .__delta2 = */ 30552
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::SendManipulationPacket,
		/* .__delta2 = */ 30680
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::IsUnderForcedControls,
		/* .__delta2 = */ 24440
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::ForceControls,
		/* .__delta2 = */ 24448
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetHornVolume,
		/* .__delta2 = */ 24768
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::Initialise,
		/* .__delta2 = */ 30536
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::Initialise,
		/* .__delta2 = */ 30592
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::SetNetworkWrapper,
		/* .__delta2 = */ 24568
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::SetNetworkHandle,
		/* .__delta2 = */ 24576
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetNetworkHandle,
		/* .__delta2 = */ 24584
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::SetCustomCarData,
		/* .__delta2 = */ 24592
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetCustomCarData,
		/* .__delta2 = */ 24752
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetVehicleProperties,
		/* .__delta2 = */ 24760
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::RestoreDamage,
		/* .__delta2 = */ 24264
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::ResetDamage,
		/* .__delta2 = */ -32320
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::Step,
		/* .__delta2 = */ -30824
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::PostPhysicsStep,
		/* .__delta2 = */ 31760
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::Draw,
		/* .__delta2 = */ -11344
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::HowWereYouDrawn,
		/* .__delta2 = */ 24968
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::SetPhysicsState,
		/* .__delta2 = */ 24976
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::MakeStatic,
		/* .__delta2 = */ -1616
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::MakeDynamic,
		/* .__delta2 = */ -1568
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::MakeInfiniteMass,
		/* .__delta2 = */ -1520
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::SendVehicleMessage,
		/* .__delta2 = */ 27000
	},
	/* [25] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetSpecification,
		/* .__delta2 = */ 27984
	},
	/* [26] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetHandling,
		/* .__delta2 = */ 27096
	},
	/* [27] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetSoundData,
		/* .__delta2 = */ 27104
	},
	/* [28] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::SetDriver,
		/* .__delta2 = */ 27592
	},
	/* [29] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetDriver,
		/* .__delta2 = */ 27640
	},
	/* [30] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::AddPassenger,
		/* .__delta2 = */ 27648
	},
	/* [31] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::RemovePassenger,
		/* .__delta2 = */ 27704
	},
	/* [32] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetPassengers,
		/* .__delta2 = */ 27736
	},
	/* [33] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetPassenger,
		/* .__delta2 = */ 27768
	},
	/* [34] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::ForcePark,
		/* .__delta2 = */ 27856
	},
	/* [35] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::QueryVehicleDamage,
		/* .__delta2 = */ 32656
	},
	/* [36] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::QueryVehicleDeathState,
		/* .__delta2 = */ 28984
	},
	/* [37] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::ForceBreakdown,
		/* .__delta2 = */ 29120
	},
	/* [38] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetDamagePart,
		/* .__delta2 = */ 25296
	},
	/* [39] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetMovingPart,
		/* .__delta2 = */ 25336
	},
	/* [40] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::IsWheelShot,
		/* .__delta2 = */ 25584
	},
	/* [41] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::IsWheelDetached,
		/* .__delta2 = */ 25616
	},
	/* [42] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetWheelContactPosition,
		/* .__delta2 = */ 25648
	},
	/* [43] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetWheelCentrePosition,
		/* .__delta2 = */ 25840
	},
	/* [44] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetDamageWheelContactPosition,
		/* .__delta2 = */ 25944
	},
	/* [45] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::MoveAMovingPart,
		/* .__delta2 = */ 32464
	},
	/* [46] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::ForceDPStateChange,
		/* .__delta2 = */ 25376
	},
	/* [47] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetFlattenedPartTransform,
		/* .__delta2 = */ 3232
	},
	/* [48] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetDoorOpenPosition,
		/* .__delta2 = */ 19424
	},
	/* [49] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::IsDoorBlocked,
		/* .__delta2 = */ 20216
	},
	/* [50] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::ExpandedBoundingBoxCheck,
		/* .__delta2 = */ 21368
	},
	/* [51] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::IsImmobilised,
		/* .__delta2 = */ 26080
	},
	/* [52] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::IsDead,
		/* .__delta2 = */ 26160
	},
	/* [53] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::RegisterBulletHit,
		/* .__delta2 = */ 10472
	},
	/* [54] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::Explode,
		/* .__delta2 = */ 5160
	},
	/* [55] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::Kaboom,
		/* .__delta2 = */ 4736
	},
	/* [56] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::ActivateLamp,
		/* .__delta2 = */ 26400
	},
	/* [57] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::DisableBrakeSound,
		/* .__delta2 = */ 26624
	},
	/* [58] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::SetEngineTweak,
		/* .__delta2 = */ 26632
	},
	/* [59] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::SetTractionTweak,
		/* .__delta2 = */ 26680
	},
	/* [60] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetVehicleWidth,
		/* .__delta2 = */ 26232
	},
	/* [61] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetVehicleSize,
		/* .__delta2 = */ 26264
	},
	/* [62] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetVehicleChassisBaseHeight,
		/* .__delta2 = */ 26368
	},
	/* [63] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::IncPhysicalChildren,
		/* .__delta2 = */ 15488
	},
	/* [64] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::DecPhysicalChildren,
		/* .__delta2 = */ 29896
	},
	/* [65] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetDefaultMutableCollisionShape,
		/* .__delta2 = */ 29768
	},
	/* [66] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::SwapCollisionShape,
		/* .__delta2 = */ 29776
	},
	/* [67] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::ResetCollisionShape,
		/* .__delta2 = */ 29952
	},
	/* [68] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetCollisionShape,
		/* .__delta2 = */ 30088
	},
	/* [69] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::ReleaseRTModel,
		/* .__delta2 = */ 26728
	},
	/* [70] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::NumRTModelsHeld,
		/* .__delta2 = */ 26824
	},
	/* [71] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::BulletHolder,
		/* .__delta2 = */ 26856
	},
	/* [72] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::BulletsHeld,
		/* .__delta2 = */ 26888
	},
	/* [73] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::ReleaseBulletHolder,
		/* .__delta2 = */ 27024
	},
	/* [74] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::ReleaseDamageSectionHolder,
		/* .__delta2 = */ 16912
	},
	/* [75] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::ReleaseMovingPartHolder,
		/* .__delta2 = */ 30296
	},
	/* [76] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::ReleaseAnimatingPanelManager,
		/* .__delta2 = */ 30456
	},
	/* [77] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::ReleaseCollisionShape,
		/* .__delta2 = */ 17136
	},
	/* [78] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::DissolveMulti,
		/* .__delta2 = */ 29968
	},
	/* [79] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetMulti,
		/* .__delta2 = */ 30096
	},
	/* [80] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetPhysicsObjects,
		/* .__delta2 = */ -32720
	},
	/* [81] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::SetOverrideIVehicle,
		/* .__delta2 = */ 30104
	},
	/* [82] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetBoundingBoxHack,
		/* .__delta2 = */ 30112
	},
	/* [83] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::SaveCreationDataInternal,
		/* .__delta2 = */ -5872
	},
	/* [84] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetCreationDataSize,
		/* .__delta2 = */ 30232
	},
	/* [85] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetCreationDataVersion,
		/* .__delta2 = */ 30528
	},
	/* [86] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetNetworkWrapper,
		/* .__delta2 = */ 24560
	},
	/* [87] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::SendManipulationPacketInternal,
		/* .__delta2 = */ -31800
	},
	/* [88] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::QueryVehicleDamageInternal,
		/* .__delta2 = */ 16408
	},
	/* [89] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::VehicleIsInsideTrailer,
		/* .__delta2 = */ -15384
	},
	/* [90] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::GetCargoBayDoorsOpenFraction,
		/* .__delta2 = */ -15376
	},
	/* [91] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::GetSlidingDoorsOpenFraction,
		/* .__delta2 = */ -15360
	},
	/* [92] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::GetCargoCrateWorldMatrix,
		/* .__delta2 = */ -15344
	},
	/* [93] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::LoadCargoCrate,
		/* .__delta2 = */ -15336
	},
	/* [94] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::SetCargoCrateTint,
		/* .__delta2 = */ -15328
	},
	/* [95] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::TruckHookup,
		/* .__delta2 = */ -15320
	},
	/* [96] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::TruckUnHook,
		/* .__delta2 = */ -15312
	},
	/* [97] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::TruckSendVehicleManipulationPacket,
		/* .__delta2 = */ 29296
	},
	/* [98] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::TrailerVetManipulationPacket,
		/* .__delta2 = */ 29304
	},
	/* [99] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::TruckContact,
		/* .__delta2 = */ 29312
	},
	/* [100] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::CanHook,
		/* .__delta2 = */ 29360
	},
	/* [101] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::Hooked,
		/* .__delta2 = */ 29480
	},
	/* [102] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::TrailerHookup,
		/* .__delta2 = */ 29496
	},
	/* [103] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::TrailerUnHook,
		/* .__delta2 = */ 29608
	},
	/* [104] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::GetHookPos,
		/* .__delta2 = */ 29736
	},
	/* [105] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::RegisterCallback,
		/* .__delta2 = */ 29752
	},
	/* [106] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicle::UnregisterCallback,
		/* .__delta2 = */ 29760
	},
	/* [107] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::SendCraneManipulationPacket,
		/* .__delta2 = */ -15304
	},
	/* [108] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::SendTankManipulationPacket,
		/* .__delta2 = */ -15296
	},
	/* [109] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type sMovingPart virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &sMovingPart::~sMovingPart,
		/* .__delta2 = */ 24064
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &sMovingPart::GetTransform,
		/* .__delta2 = */ 24224
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type cDamageSection virtual table[9] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &cDamageSection::~cDamageSection,
		/* .__delta2 = */ 23464
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &cDamageSection::GetState,
		/* .__delta2 = */ 23536
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &cDamageSection::GetWindowState,
		/* .__delta2 = */ 23640
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &cDamageSection::GetPhysics,
		/* .__delta2 = */ 23544
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &cDamageSection::GetDamage,
		/* .__delta2 = */ 23552
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &cDamageSection::GetTDamage,
		/* .__delta2 = */ 23512
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &cDamageSection::GetBulletDamage,
		/* .__delta2 = */ 23632
	},
	/* [8] = */ {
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

static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
CFactory<CVehicle,EFactoryType_Vehicle,ECageType_End> factory_Vehicle;
MAv3 colpoint_ori;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

__vtbl_ptr_type sVehicleCallbackHandle virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &sVehicleCallbackHandle::~sVehicleCallbackHandle,
		/* .__delta2 = */ -15288
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &sVehicleCallbackHandle::HandleObject,
		/* .__delta2 = */ -15240
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &sVehicleCallbackHandle::postCollisionCallbackHandleVehicleCallbackHandlePtr,
		/* .__delta2 = */ -15232
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &sVehicleCallbackHandle::postCollisionCallbackHandleVehicleAutoPtr,
		/* .__delta2 = */ -15224
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IVehicle::IControlPhysicsObject virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::~IVehicle,
		/* .__delta2 = */ -15632
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IVehicle::IAIHandlingOverride virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::~IVehicle,
		/* .__delta2 = */ -15632
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IVehicle::ISaveRestoreSnapshot virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::~IVehicle,
		/* .__delta2 = */ -15632
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IVehicle::IObjectGetSFX virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::~IVehicle,
		/* .__delta2 = */ -15632
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IVehicle::ILodHint virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::~IVehicle,
		/* .__delta2 = */ -15632
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IVehicle::ISaveCreationData virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::~IVehicle,
		/* .__delta2 = */ -15632
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IVehicle::IVehicleInstanceSettings virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::~IVehicle,
		/* .__delta2 = */ -15632
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IVehicle::IPostCollisionCallBack virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::~IVehicle,
		/* .__delta2 = */ -15632
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IVehicle::IVehicleInteractions virtual table[12] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::~IVehicle,
		/* .__delta2 = */ -15632
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IVehicle::IMovingObject virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::~IVehicle,
		/* .__delta2 = */ -15632
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IGetPosition::GetPosition,
		/* .__delta2 = */ -18576
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IMovingObject::GetHeading,
		/* .__delta2 = */ 30032
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IMovingObject::GetHeadingVector,
		/* .__delta2 = */ 30088
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IMovingObject::GetTopSpeed,
		/* .__delta2 = */ -18536
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IMovingObject::GetBoundingRadius,
		/* .__delta2 = */ 30176
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IVehicle virtual table[110] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::~IVehicle,
		/* .__delta2 = */ -15632
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::MakeStatic,
		/* .__delta2 = */ -1616
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::MakeDynamic,
		/* .__delta2 = */ -1568
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::MakeInfiniteMass,
		/* .__delta2 = */ -1520
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [25] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [26] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [27] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [28] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [29] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [30] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [31] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [32] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [33] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::GetPassenger,
		/* .__delta2 = */ -1472
	},
	/* [34] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [35] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [36] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [37] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [38] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [39] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [40] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [41] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [42] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [43] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [44] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [45] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [46] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [47] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [48] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [49] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [50] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [51] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [52] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [53] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [54] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [55] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [56] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [57] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [58] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [59] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [60] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [61] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [62] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [63] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::IncPhysicalChildren,
		/* .__delta2 = */ -1464
	},
	/* [64] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::DecPhysicalChildren,
		/* .__delta2 = */ -1456
	},
	/* [65] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::GetDefaultMutableCollisionShape,
		/* .__delta2 = */ -1448
	},
	/* [66] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::SwapCollisionShape,
		/* .__delta2 = */ -1440
	},
	/* [67] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::ResetCollisionShape,
		/* .__delta2 = */ -1432
	},
	/* [68] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::GetCollisionShape,
		/* .__delta2 = */ -1424
	},
	/* [69] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::ReleaseRTModel,
		/* .__delta2 = */ -1416
	},
	/* [70] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::NumRTModelsHeld,
		/* .__delta2 = */ -1408
	},
	/* [71] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::BulletHolder,
		/* .__delta2 = */ -1400
	},
	/* [72] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::BulletsHeld,
		/* .__delta2 = */ -1392
	},
	/* [73] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::ReleaseBulletHolder,
		/* .__delta2 = */ -1384
	},
	/* [74] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::ReleaseDamageSectionHolder,
		/* .__delta2 = */ -1376
	},
	/* [75] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::ReleaseMovingPartHolder,
		/* .__delta2 = */ -1368
	},
	/* [76] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::ReleaseAnimatingPanelManager,
		/* .__delta2 = */ -1360
	},
	/* [77] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::ReleaseCollisionShape,
		/* .__delta2 = */ -1352
	},
	/* [78] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::DissolveMulti,
		/* .__delta2 = */ -1344
	},
	/* [79] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::GetMulti,
		/* .__delta2 = */ -1336
	},
	/* [80] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::GetPhysicsObjects,
		/* .__delta2 = */ -1328
	},
	/* [81] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::SetOverrideIVehicle,
		/* .__delta2 = */ -1320
	},
	/* [82] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::GetBoundingBoxHack,
		/* .__delta2 = */ -1312
	},
	/* [83] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::SaveCreationDataInternal,
		/* .__delta2 = */ -1304
	},
	/* [84] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::GetCreationDataSize,
		/* .__delta2 = */ -1296
	},
	/* [85] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::GetCreationDataVersion,
		/* .__delta2 = */ -1288
	},
	/* [86] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::GetNetworkWrapper,
		/* .__delta2 = */ -15400
	},
	/* [87] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::SendManipulationPacketInternal,
		/* .__delta2 = */ -15392
	},
	/* [88] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::QueryVehicleDamageInternal,
		/* .__delta2 = */ -1280
	},
	/* [89] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::VehicleIsInsideTrailer,
		/* .__delta2 = */ -15384
	},
	/* [90] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::GetCargoBayDoorsOpenFraction,
		/* .__delta2 = */ -15376
	},
	/* [91] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::GetSlidingDoorsOpenFraction,
		/* .__delta2 = */ -15360
	},
	/* [92] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::GetCargoCrateWorldMatrix,
		/* .__delta2 = */ -15344
	},
	/* [93] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::LoadCargoCrate,
		/* .__delta2 = */ -15336
	},
	/* [94] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::SetCargoCrateTint,
		/* .__delta2 = */ -15328
	},
	/* [95] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::TruckHookup,
		/* .__delta2 = */ -15320
	},
	/* [96] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::TruckUnHook,
		/* .__delta2 = */ -15312
	},
	/* [97] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [98] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [99] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [100] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [101] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [102] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [103] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [104] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [105] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [106] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [107] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::SendCraneManipulationPacket,
		/* .__delta2 = */ -15304
	},
	/* [108] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicle::SendTankManipulationPacket,
		/* .__delta2 = */ -15296
	},
	/* [109] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

MAm4 DrawLinearInterpolate(MAm4 &from, MAm4 &to, float frac) {
	MAm4 m4out;
	MAm4 *this;
	MAm4 *this;
	MAint dummy;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void sBulletHolder::FreeModels() {
	int32 i;
	int32 j;
	int32 k;
}

void sBulletHolder::CheckRebuild(uint panel, cDamageSection &DSec, cBulletDataReader &bullets, eVehiclePriority pri, MAm4 &m4VehicleMatrix, CVehicle *pOwner) {
	cDamageSection *this;
	cDamageSection *this;
	cDamageSection *this;
	cDamageSection *this;
	cDamageSection *this;
	uint i;
	int32 j;
	uint i;
	int32 j;
	uint stop;
	cBulletDataReader *this;
	uint32 forpanel;
	cBulletDataReader *this;
	uint32 forpanel;
	cBulletDataReader *this;
	cBulletDataReader *this;
	uint k;
	cBulletDataReader *this;
	uint32 forpanel;
}

void sBulletHolder::FreeBucket(CAutoPtr<const IVehicleSpecificationInternal,int> piSpec, int panel, int material, int bucket) {
	cBulletDataReader bullets;
	int bs;
	SBullet *pBullets;
	uint32 forpanel;
	int i;
	uint32 forpanel;
	sBulletHolder *this;
}

bool sBulletHolder::ReleaseRTModel(CAutoPtr<const IVehicleSpecificationInternal,int> piSpec, MAv4 &refpos, MAm4 &m4VehicleMatrix) {
	MAreal maxLsq;
	int32 mini;
	int32 minj;
	uint8 freeme;
	uint8 count;
	int32 i;
	int32 j;
	MAm4 *this;
	MAv4 &v0;
	MAv4 &rhs;
	MAv4 &rhs;
	MAreal result;
}

void cDamageSection::EmergencyGetOffMulti(CVehicle *pOwner, bool bnodrop) {
	cDamageSection *this;
	int32 mydpid;
	SNewVehicleHierarchyPart &mypart;
	cDamageSectionHolder *this;
	cDamageSection *pDSec;
	CVehicle *this;
	int32 dpid;
	int32 dpid;
	CVehicle *this;
	MAm4 matt;
	bool idontcare;
	sOpenCarDoorInstruction inst;
}

void CVehicle::ResetMovingParts() {
	int i;
}

bool CVehicle::IncPhysicalChildren() {
	CVehicle *this;
	eVehicleControl pri;
}

void CVehicle::GetBulletHolder() {
	CVehicle *this;
	uint128_t t1;
	uint128_t t2;
	sBulletHolder *this;
	SNewVehicleHierarchyDamagingPart *pDPs;
	uint i;
	MAm4 DPTI;
}

bool CVehicle::GetDamageSectionHolderIfNecessary() {
	CVehicle *this;
	CVehicle *pToCopy;
	CVehicle *from;
	CVehicle *p;
	IVehicle *from;
	CVehicle *this;
	int option;
	uint i;
	uint i;
	cDamageSectionHolder *this;
}

bool CVehicle::GetMovingPartHolderIfNecessary() {
	CVehicle *this;
	CVehicle *pToCopy;
	CVehicle *from;
	CVehicle *p;
	IVehicle *from;
}

bool CVehicle::GetAnimatingPanelManagerIfNecessary() {
	CVehicle *this;
	CVehicle *pToCopy;
	CVehicle *from;
	CVehicle *p;
	IVehicle *from;
}

bool CVehicle::GetMutableCollisionIfNecessary() {
	CVehicle *this;
	CVehicle *pToCopy;
	CVehicle *from;
	CVehicle *p;
	IVehicle *from;
	PHobject *pPhys;
}

bool CVehicle::ReleaseDamageSectionHolder() {
	CVehicle *pOwner;
	int i;
	CVehicle *pOwner;
	cDamageSectionHolder *this;
	CVehicle *this;
}

bool CVehicle::ReleaseCollisionShape() {
	bool override;
	PHobject *pPhys;
	CVehicle *this;
}

void CVehicle::UpdateMovingPartsTransforms(MAm4 &m4VehicleMatrix, bool changingtransforms) {
	SNewVehicleHierarchyPart *&pParts;
	uint32 *&pDPLUT;
	uint32 i;
	SNewVehicleHierarchyDamagingPart *pLPD;
	cDamageSectionHolder *this;
	uint i;
	cMovingPartHolder *this;
	uint32 i;
	SNewVehicleHierarchyPart &currentPart;
	int32 index;
	cMovingPartHolder *this;
	uint i;
	sAnimatingPanelManager *this;
	int32 i;
	MAreal frac;
	MAreal jpos;
	uint32 i;
	SNewVehicleHierarchyPart &currentPart;
	cMovingPartHolder *this;
	uint i;
	MAm4 *this;
	MAreal result;
	bool havedonereset;
	uint32 i;
	SNewVehicleHierarchyPart &part;
	MAv4 rvel;
	MAv4 ravel;
	PHcollisionModel *pCol;
	cMovingPartHolder *this;
	uint i;
	uint128_t t1;
	uint128_t t2;
	int32 index;
	int32 i;
	uint count;
	MAm4 phystrans;
	MAm4 partM;
	uint j;
	PHprimitive *pPrim;
}

void cDamageSection::MakePhysical(MAm4 &partM, PHmodelList *pModels, PHobject *pparent, SNewVehicleHierarchyPart &part, SNewVehicleHierarchyDamagingPart &LPD, MAm4 &m4VehicleMatrix, CVehicle *pOwner) {
	MAm4 m4VehicleMatrixNoTranslation;
	PHcollisionModel *pCol;
	uint128_t t1;
	uint128_t t2;
	MAm4 phystransI;
	MAm4 ctrans;
	MAq tempq;
	MAv3 tempv;
	MAq *this;
	MAv3 MOI;
	MAv3 CAV;
	MAv3 TV;
	MAm4 m4VehicleMatrixI;
	MAv3 *this;
	CVehicle *this;
	MAv3 dummy;
	MAreal result;
	MAv3 dummy;
	MAreal result;
	MAreal dummy;
	CVehicle *this;
	cMovingPartHolder *this;
	cMovingPartHolder *this;
	cMovingPartHolder *this;
}

void cDamageSection::DetachDamageVehicle(CVehicle *pOwner) {
	CVehicle *this;
	CVehicle *this;
	CVehicle *this;
	CVehicle *this;
}

PHobject* cDamageSection::DSstatechange(eDSstate newstate, CVehicle *pOwner, MAm4 &partM, bool dochilddetach, PHobject *pLinkTo, bool suppressfragments) {
	PHmodelList *pModels;
	PHobject *pparent;
	SNewVehicleHierarchyPart &part;
	SNewVehicleHierarchyDamagingPart &LPD;
	PHobject *pReturnPhys;
	SNewVehicleHierarchyDamagingPart *pparLPD;
	MAm4 *pparpartM;
	cDamageSectionHolder *this;
	cDamageSection *pDSec;
	cDamageSection *this;
	CVehicle *this;
	eVehicleControl pri;
	cDamageSection *this;
	cDamageSection *this;
	cDamageSection *this;
	CNewVehicleHierarchyWalker walker;
	SNewVehicleHierarchyPart *pppart;
	SNewVehicleHierarchyHeader *pHeader;
	SNewVehicleHierarchyPart &ofpart;
	int tskip;
	SNewVehicleHierarchyPart *tpPart;
	cDamageSectionHolder *this;
	cMovingPartHolder *this;
	int tskip;
	SNewVehicleHierarchyPart *tpPart;
	int32 mpid;
	uint i;
	PHmulti *pMulti;
	bool badness;
	CVehicle *pToCopy;
	CVehicle *from;
	CVehicle *p;
	IVehicle *from;
	CVehicle *pToCopy;
	CVehicle *from;
	CVehicle *p;
	IVehicle *from;
	CVehicle *pToCopy;
	CVehicle *from;
	CVehicle *p;
	IVehicle *from;
	CVehicle *pToCopy;
	CVehicle *from;
	CVehicle *p;
	IVehicle *from;
	SNewVehicleHierarchyMovingPart &MoveData;
	MAv3 rotP;
	MAv3 rotA;
	MAm4 DSPT;
	MAm4 DSPTR;
	MAv3 axis;
	MAv3 parz;
	MAv3 localjp;
	MAv3 localz;
	MAv3 localaxis;
	MAv3 parjp;
	MAreal lowlimit;
	MAreal highlimit;
	MAreal restpos;
	MAreal spring;
	MAreal damping;
	MAreal airresist;
	MAreal restit;
	MAv4 &rhs;
	MAv4 &rhs;
	MAv4 &rhs;
	float lr;
	float temp;
	cDamageSection *this;
	MAreal s;
	MAreal s;
	MAreal dummy;
	CVehicle *this;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAv3 &zero;
	float fzero[3];
	MAreal z;
	MAreal y;
	MAreal x;
	MAreal x;
	MAreal y;
	MAreal z;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t2;
	CVehicle *pToCopy;
	CVehicle *from;
	CVehicle *p;
	IVehicle *from;
	MAm4 parDSPT;
	MAm4 parDSPTR;
	uint128_t t1;
	uint128_t t2;
	MAm4 midzero;
	MAreal halfTheta;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
	MAm4 result;
	CVehicle *pToCopy;
	CVehicle *from;
	CVehicle *p;
	IVehicle *from;
	MAreal &low;
	MAreal &high;
	MAreal &start;
	MAreal &spring;
	MAreal &damping;
	MAreal &airresist;
	MAreal &restit;
	CVehicle *this;
	cDamageSection *this;
	MAv3 vel;
	MAv3 avel;
	MAv3 cvel;
	MAv3 cavel;
	MAreal VL;
	MAreal AL;
	CVehicle *this;
	MAreal dummy;
	CVehicle *this;
	MAv3 dummy;
	MAreal result;
	MAreal result;
	MAv3 dummy;
	MAv3 dummy;
	MAreal result;
	MAreal result;
	MAv3 dummy;
	uint bugout;
	MAv3 dummy;
	MAreal result;
	MAreal result;
	MAv3 dummy;
	MAreal dummy;
	MAv3 dummy;
	MAreal result;
	MAreal result;
	MAv3 dummy;
	MAreal dummy;
	bool bMorphable;
	unsigned int wind_matts[3];
	SCreateVehiclePanel1 panel_frag;
	MAv3 MOI;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	uint128_t t1;
	uint128_t t2;
	uint32 flags;
	uint128_t t2;
	uint128_t t1;
	uint base;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	cDamageSection *this;
	sRGBtint roygbv;
	uint128_t t1;
	uint128_t t2;
	sCustomCar *this;
	CVehicle *this;
	sPanelDamage msg;
	float fdamage1;
	float fdamage2;
	CVehicle *this;
}

void cDamageSection::Revert(CVehicle *pOwner) {
	MAm4 id;
	cDamageSection *this;
	cDamageSectionHolder *this;
	cDamageSection *pDSec;
}

int32 FindDPIDFromSubType(ePartSubType stype, SNewVehicleHierarchyHeader *pHierarchy) {
	CNewVehicleHierarchyWalker walker;
	SNewVehicleHierarchyHeader *pHeader;
	CNewVehicleHierarchyWalker *this;
	ePartSubType stype;
	CNewVehicleHierarchyWalker *this;
	CNewVehicleHierarchyWalker *this;
	uint skip;
	CNewVehicleHierarchyWalker *this;
}

void CVehicle::SendVehicleMessage(IVehicleMessage &msg) {
	sFlagOnOff *pParam;
	int32 dsid;
	cDamageSectionHolder *this;
	uint i;
	sFlagOnOff *pParam;
	int32 dsid;
	cDamageSectionHolder *this;
	uint i;
	sFlagOnOff *pParam;
	int32 dsid;
	cDamageSectionHolder *this;
	uint i;
	sOpenTheDoor *pParam;
	int32 idx;
	sAnimatingPanelManager *this;
	ePartSubType part;
	int32 i;
	sAnimatingPanelManager *this;
	sOpenTheDoor *pParams;
	int32 i;
	sAnimatingPanel *pDoor;
	sOpenTheDoor *pParams;
	int32 i;
	sAnimatingPanel *pDoor;
	ePartSubType part;
	int32 i;
	int32 idx;
	sAnimatingPanelManager *this;
	sOpenTheDoor *pParams;
	int32 i;
	sAnimatingPanel *pDoor;
	sAnimatePanel *pParams;
	sOpenCarDoorInstruction dummy;
	sAnimatingPanel *pDoor;
	ePartSubType ipid;
	MAreal idelay;
	MAreal itime;
	sAnimatingPanelManager *this;
	int32 i;
	sAnimatingPanel *pDoor;
	cDamageSectionHolder *this;
	uint i;
	MAreal dmg;
	MAreal dmg;
	CVehicle *this;
	IVehicleSpecificationInternal *p;
	IVehicleSpecification *from;
	MAreal y;
	int32 dpid;
	CVehicle *this;
	eState target;
	cDamageSectionHolder *this;
	uint i;
	uint128_t t1;
	uint128_t t2;
	CVehicle *this;
	IVehicleSpecificationInternal *p;
	IVehicleSpecification *from;
	CVehicle *this;
	float RSC;
	sVehicleMessage *this;
}

size_t CVehicle::GetCreationDataSize() {
	sCVehicleCreationData base;
	sCVehicleCreationDamage damage;
	sCVehicleCreationBullets bullets;
	int i;
}

void CVehicle::~CVehicle(int __in_chrg) {
	sEngineDamage *this;
	CParticlesEmitter *this;
	CSfxEngineSmoke *this;
	CParticlesEmitter *this;
	CVehicle *this;
	sBulletHolder *ptemp;
	CVehicle *this;
	CVehicle *this;
	CVehicle *this;
	CVehicle *this;
}

void CVehicle::InitialiseDamageSections(sCVehicleCreationDamage &nVDmg) {
	float cdpp;
	float fcdd[2][2];
	float ft1;
	float ft2;
	int idp;
	SNewVehicleHierarchyDamagingPart &dpart;
	MAm4 DPTI;
	MAv4 pos;
	float midZ;
	float midX;
	float tdl;
	float tdr;
	cDamageSectionHolder *this;
	uint i;
	cDamageSectionHolder *this;
	uint i;
	cDamageSectionHolder *this;
	uint i;
	MAv4 *this;
	CVehicle *this;
	IVehicleSpecificationInternal *p;
	IVehicleSpecification *from;
	MAreal y;
	cDamageSectionHolder *this;
	uint i;
	cDamageSectionHolder *this;
	uint i;
	CVehicle *this;
	IVehicleSpecificationInternal *p;
	IVehicleSpecification *from;
	cDamageSectionHolder *this;
	uint i;
}

void CVehicle::RestoreState(void *pData) {
	sCVehicleCreationDamage *pVDData;
	sCVehicleCreationBullets *pVBData;
	sCVehicleCreationData nVData;
	sCVehicleCreationDamage nVDData;
	sCVehicleCreationBullets nVBData;
	MAm4 dummy;
	int i;
	CVehicle *this;
	cBulletDataReader reader;
	uint32 *pData;
	uint32 i;
	uint32 k;
	uint32 j;
	SBullet *pBullet;
	uint32 forpanel;
	uint32 forpanel;
	uint32 forpanel;
	uint32 forpanel;
	SBullet *this;
	uint32 forpanel;
	cDamageSectionHolder *this;
	uint i;
	uint i;
	uint i;
	uint i;
}

void CVehicle::ResetDamage() {
	CVehicle *this;
	sDamageWheelHolder *this;
	int i;
	int i;
	uint i;
	CParticlesEmitter *this;
	CSfxEngineSmoke *this;
	CParticlesEmitter *this;
}

void CVehicle::SendManipulationPacketInternal(SVehicleManipulationPacket &rPacket) {
	SVehicleManipulationPacket pkt;
	CVehicle *this;
	CVehicle *this;
	CVehicle *this;
	CVehicle *this;
	SVehicleManipulationPacket deadpkt;
	CVehicle *pOwner;
}

void CVehicle::Step() {
	CVehicle *this;
	int nds;
	cDamageSectionHolder *this;
	uint i;
	cDamageSection *pDSec;
	cDamageSectionHolder *this;
	uint i;
	cDamageSection *this;
	cDamageSection *this;
	cDamageSection *this;
	cDamageSection *this;
	MAm4 m4VehicleInverse;
	MAv3 zero;
	MAv3 cv;
	cDamageSection *this;
	cDamageSection *this;
	MAv3 *this;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	MAreal dummy;
	CVehicle *this;
	CVehicle *this;
	CNewVehicleHierarchyWalker walker;
	SNewVehicleHierarchyPart *pFirstPart;
	CNewVehicleHierarchyWalker *this;
	CNewVehicleHierarchyWalker *this;
	CNewVehicleHierarchyWalker *this;
	uint skip;
	CNewVehicleHierarchyWalker *this;
	int32 i;
	sOpenTheDoor &params;
	sAnimatingPanelManager *this;
	CVehicle *this;
}

void CVehicle::StepEngineDamage(float frac) {
	CVehicle *this;
	CVehicle *this;
	CVehicle *this;
	CVehicle *this;
}

void CVehicle::UpdateSFX() {
	CVehicle *this;
	CVehicle *this;
	CSfxEngineSmoke *this;
	CParticlesEmitter *this;
	CSfxEngineSmoke *this;
	CParticlesEmitter *this;
	CParticlesEmitter *this;
	CSfxEngineSmoke *this;
	CParticlesEmitter *this;
	MAreal x;
	MAreal y;
	MAreal result;
	CParticlesEmitter *this;
	CSfxEngineSmoke *this;
	CParticlesEmitter *this;
	bool bEngineSmoke;
	bool bEngineFire;
	float enginesmokefirealpha;
	cDamageSection *pDSec;
	MAreal dmg;
	MAreal x;
	MAreal y;
	uint i;
	MAreal y;
	CVehicle *pToCopy;
	CVehicle *from;
	CVehicle *p;
	CParticlesEmitter *this;
	CSfxEngineSmoke *this;
	CParticlesEmitter *this;
	MAm4 m4VehicleMatrix;
	CSfxEngineSmoke *this;
	CSfxEngineSmoke *this;
	CSfxEngineSmoke *this;
	float fRatio;
	CSfxEngineSmoke *this;
	CParticlesEmitter *this;
	CSfxEngineSmoke *this;
	CParticlesEmitter *this;
}

void CVehicle::UpdateLamps() {
	float mchassisdamage;
	bool bHasSidelights;
	bool bCanChangeLights;
	float frontbreak;
	float rearbreak;
	float flcrumple;
	float frcrumple;
	float blcrumple;
	float brcrumple;
	cVehicleHierarchyVLWalker walker;
	sLampState *pLS;
	CVehicle *this;
	CVehicle *this;
	CVehicle *this;
	CVehicle *this;
	CVehicle *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	SNewVehicleHierarchyPart &part;
	sVisitNode *pVL;
	sLampState *this;
	sLampState *this;
	CVehicle *pOwner;
	sLampState *this;
	sLampState *this;
	sLampState *this;
	sLampState *this;
	sLampState *this;
	sLampState *this;
	CVehicle *pOwner;
	sLampState *this;
	CVehicle *pOwner;
	sLampState *this;
	CVehicle *this;
	sLampState *this;
	sLampState *this;
	CVehicle *pOwner;
	sLampState *this;
	CVehicle *pOwner;
	sLampState *this;
	sLampState *this;
	sLampState *this;
	sLampState *this;
	CVehicle *pOwner;
	sLampState *this;
	CVehicle *pOwner;
	sLampState *this;
	sLampState *this;
	CVehicle *this;
	sLampState *this;
	sLampState *this;
	CVehicle *pOwner;
	sLampState *this;
	CVehicle *pOwner;
	sLampState *this;
	CVehicle *pOwner;
	sLampState *this;
	CVehicle *pOwner;
	sLampState *this;
	CVehicle *pOwner;
	sLampState *this;
	CVehicle *pOwner;
}

void CVehicle::UpdateMovingParts() {
	MAm4 m4VehicleMatrix;
	bool canlosemovingpartholder;
	cMovingPartHolder *this;
	bool changingtransforms;
	int32 i;
	int i;
	uint i;
}

void CVehicle::UpdateCrumpleZones(bool updatecollision) {
	cDamageSection *pDSec;
	int nds;
	float fmax[2];
	float bmax[2];
	uint32 *&pDLUT;
	SNewVehicleHierarchyPart *&pParts;
	SNewVehicleHierarchyPart &part;
	cDamageSectionHolder *this;
	uint i;
	uint32 flags;
	cDamageSection *this;
	MAreal x;
	cDamageSection *this;
	MAreal x;
	uint32 flags;
	cDamageSection *this;
	MAreal x;
	cDamageSection *this;
	MAreal x;
	SNewVehicleHierarchyPart &part;
	cDamageSectionHolder *this;
	uint i;
	uint32 flags;
	cDamageSection *this;
	MAreal dmg;
	cDamageSection *this;
	MAreal dmg;
	uint32 flags;
	cDamageSection *this;
	MAreal dmg;
	cDamageSection *this;
	MAreal dmg;
	PHprimitive *pPrim;
	MAv3 vec;
	PHprimitive *pPrimori;
	MAv3 vecori;
	MAv4 pos;
	MAreal fc;
	MAreal bc;
	MAv4 *this;
}

bool CVehicle::HingeIsInCrumpleZone(int32 dpid) {
	SNewVehicleHierarchyPart &part;
}

void nDrawVehicleHierarchy::GetWheelTransform(CVehicle &drawdata, SWheelDrawData &wheeldrawdata, SNewVehicleHierarchyPart &CPart, MAm4 &m4out, MAm4 &m4in, MAm4 &m1, MAm4 &m2) {
	eWheelIndex nWheelIndex;
	ePartSubType pst;
	MAreal cx;
	MAreal cy;
	MAreal sx;
	MAreal sy;
	MAreal &sine1;
	MAreal &cosine1;
	MAreal &sine2;
	MAreal &cosine2;
	MAreal in2;
	long128 dummyVec;
	MAreal dummy;
	long128 vec1;
	MAreal &out4;
	MAreal &out3;
	MAreal &out2;
	MAreal &out1;
	long128 vec1;
	MAm4 *this;
	MAreal x;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
	MAreal y;
	MAreal y;
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void CVehicle::DrawVehicleHierarchyLite(MAm4 &m4VehicleMatrix, ELodType carlod, MAreal fStepFraction, CAutoPtr<IViewport_Draw,int> piViewport, MAreal LodMeasure) {
	int option;
	InitLightingSettings InitLightingSettings;
	BatchLinearMorphInstance &BatchLinearMorphInstance;
	SNewVehicleHierarchyInstancePart *&pIParts;
	SWheelDrawData wheeldrawdata;
	uint blurF;
	uint blurB;
	bool bNoDrawPanelShadows;
	MAm4 wheelmatrix;
	int wheelbranch;
	CNewVehicleHierarchyWalker walker;
	CVehicle *pToCopy;
	CVehicle *from;
	CVehicle *p;
	IVehicle *from;
	SWheelDrawData interpolatedWheelDrawData;
	cVehicleProperties *pParams;
	float fblur;
	uint blur;
	static eVPropID wblur_set[4] = {
		/* [0] = */ eVProp_WBlur1,
		/* [1] = */ eVProp_WBlur2,
		/* [2] = */ eVProp_WBlur3,
		/* [3] = */ eVProp_WBlur3
	};
	static unsigned int wblur_matts[4] = {
		/* [0] = */ 0,
		/* [1] = */ 1,
		/* [2] = */ 2,
		/* [3] = */ 3
	};
	cVehicleProperties *this;
	cVehicleProperties *pParams;
	float fblur;
	uint blur;
	static eVPropID wblur_set[4] = {
		/* [0] = */ eVProp_WBlur1,
		/* [1] = */ eVProp_WBlur2,
		/* [2] = */ eVProp_WBlur3,
		/* [3] = */ eVProp_WBlur3
	};
	static unsigned int wblur_matts[4] = {
		/* [0] = */ 0,
		/* [1] = */ 1,
		/* [2] = */ 2,
		/* [3] = */ 3
	};
	cVehicleProperties *this;
	ELodType lhs;
	SNewVehicleHierarchyPart *pFirstPart;
	SBatchedLinearMorphInstance &instance;
	ELodType lhs;
	uint32 model;
	uint base;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	ELodType lhs;
	SBatchedLinearMorphInstance &instance;
	MAm4 m1;
	MAm4 m2;
	ELodType lhs;
	uint32 model;
	uint base;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	ePartSubType pst;
	uint skip;
	CVehicle *this;
	int i;
	uint numghosts;
	MAm4 Mcam;
	MAv4 lampcam;
	MAm4 m4VehicleMatrixI;
	uint i;
	cVehicleHierarchyVLWalker walker;
	sLampState *pLS;
	SNewVehicleHierarchyHeader &hdr;
	sVisitNode *pVL;
	sLampState *this;
	SBatchedLinearMorphInstance &instance;
	uint base;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	float timer;
	sLampState *this;
	sLampState *this;
	MAreal result;
	MAreal result;
	SBatchedLinearMorphInstance instance2;
	sLampState *this;
	BatchLinearMorphInstance &Dispatch;
	SBatchedLinearMorphInstance instance;
	int numframes;
	uint numghosts;
	float alpha;
	float fade;
	int numdraw;
	int numkeys;
	uint i;
	uint i;
	sLampState *this;
	sLampState *this;
}

static __Q38CVehicle92DrawVehicleHierarchy__C8CVehicleR4MAm48ELodTypefGQ27hamstert8CAutoPtr2Z14IViewport_DrawZif.0_21DrawLoopBranchProceed.12678() {}

DrawLoopBranchProceed* CVehicle::DrawVehicleHierarchy__C8CVehicleR4MAm48ELodTypefGQ27hamstert8CAutoPtr2Z14IViewport_DrawZif.0::DrawLoopBranchProceed::DrawLoopBranchProceed() {}

static __cl__Q38CVehicle92DrawVehicleHierarchy__C8CVehicleR4MAm48ELodTypefGQ27hamstert8CAutoPtr2Z14IViewport_DrawZif.0_21DrawLoopBranchProceedR25cVehicleHierarchyVLWalkerRt11cFixedStack2ZP4MAm4i8PP4MAm4PCQ28CVehicle20cDamageSectionHolder.12679() {}

bool CVehicle::DrawVehicleHierarchy__C8CVehicleR4MAm48ELodTypefGQ27hamstert8CAutoPtr2Z14IViewport_DrawZif.0::DrawLoopBranchProceed::operator()(cVehicleHierarchyVLWalker &walker, cFixedStack<MAm4 *,8> &pmatstack, MAm4 **pmidtrans, cDamageSectionHolder *pDSecs) {}

void CVehicle::DrawVehicleHierarchy(MAm4 &m4VehicleMatrix, ELodType carlod, MAreal fStepFraction, CAutoPtr<IViewport_Draw,int> piViewport, MAreal LodMeasure) {
	int option;
	InitLightingSettings InitLightingSettings;
	MAm4 *pmidtrans_array[21];
	cFixedStack<MAm4 *,8> pmatstack;
	BatchLinearMorphInstance &BatchLinearMorphInstance;
	SNewVehicleHierarchyInstancePart *&pIParts;
	SNewVehicleHierarchyMovingPart *&pMParts;
	SWheelDrawData wheeldrawdata;
	MAm4 *midtrans;
	MAm4 m1;
	MAm4 m2;
	cVehicleHierarchyVLWalker walker;
	uint blurF;
	uint blurB;
	unsigned int wind_matts[3];
	CVehicle *pToCopy;
	CVehicle *from;
	CVehicle *p;
	IVehicle *from;
	SWheelDrawData interpolatedWheelDrawData;
	SNewVehicleHierarchyHeader &hdr;
	sVisitNode *pVL;
	MAm4 *pmidtrans;
	float frac;
	MAm4 *this;
	MAm4 *this;
	cVehicleProperties *pParams;
	float fblur;
	uint blur;
	static eVPropID wblur_set[4] = {
		/* [0] = */ eVProp_WBlur1,
		/* [1] = */ eVProp_WBlur2,
		/* [2] = */ eVProp_WBlur3,
		/* [3] = */ eVProp_WBlur3
	};
	static unsigned int wblur_matts[4] = {
		/* [0] = */ 0,
		/* [1] = */ 1,
		/* [2] = */ 2,
		/* [3] = */ 3
	};
	cVehicleProperties *this;
	cVehicleProperties *pParams;
	float fblur;
	uint blur;
	static eVPropID wblur_set[4] = {
		/* [0] = */ eVProp_WBlur1,
		/* [1] = */ eVProp_WBlur2,
		/* [2] = */ eVProp_WBlur3,
		/* [3] = */ eVProp_WBlur3
	};
	static unsigned int wblur_matts[4] = {
		/* [0] = */ 0,
		/* [1] = */ 1,
		/* [2] = */ 2,
		/* [3] = */ 3
	};
	cVehicleProperties *this;
	sVisitNode *pVL;
	cDamageSectionHolder *pDSecs;
	MAm4 *&_Val;
	cDamageSectionHolder *this;
	ePartSubType pst;
	SBatchedLinearMorphInstance &instance;
	ELodType lhs;
	ePartSubType pst;
	uint32 model;
	uint base;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	CVehicle *this;
	CVehicle *this;
	sVisitNode *pVL;
	cDamageSectionHolder *pDSecs;
	MAm4 *&_Val;
	cDamageSectionHolder *this;
	bool bGlassInWindow;
	SBatchedLinearMorphInstance &instance;
	MAreal avdmg;
	ELodType lhs;
	uint32 flags;
	sRGBtint roygbv;
	uint128_t t1;
	uint128_t t2;
	sCustomCar *this;
	uint32 model;
	uint base;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	sPassLightsAround pass;
	sBulletHolder *this;
	int i;
	int i;
	CVehicle *this;
	int i;
	uint numghosts;
	MAm4 Mcam;
	MAv4 lampcam;
	sLampState *pLS;
	MAm4 m4VehicleMatrixI;
	uint i;
	sVisitNode *pVL;
	cDamageSectionHolder *pDSecs;
	MAm4 *&_Val;
	cDamageSectionHolder *this;
	sLampState *this;
	SBatchedLinearMorphInstance &instance;
	uint base;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	float timer;
	sLampState *this;
	sLampState *this;
	MAreal result;
	MAreal result;
	SBatchedLinearMorphInstance instance2;
	sLampState *this;
	BatchLinearMorphInstance &Dispatch;
	SBatchedLinearMorphInstance instance;
	int numframes;
	uint numghosts;
	float alpha;
	float fade;
	int numdraw;
	int numkeys;
	uint i;
	uint i;
	sLampState *this;
	sLampState *this;
}

static DrawShadowOnly__Q38IVehicle59Draw__C8CVehicleGQ27hamstert8CAutoPtr2Z14IViewport_DrawZi.0_15sDrawShadowOnlyPC8CVehicleRC4MAm4GQ27hamstert8CAutoPtr2Z14IViewport_DrawZi.12715() {}

void IVehicle::Draw__C8CVehicleGQ27hamstert8CAutoPtr2Z14IViewport_DrawZi.0::sDrawShadowOnly::DrawShadowOnly(CVehicle *pthis, MAm4 &m4VehicleMatrix, CAutoPtr<IViewport_Draw,int> piViewport) {
	SLinearMorphInstance instance;
	cVehicleHierarchyVLWalker walker;
	SNewVehicleHierarchyHeader &hdr;
	sVisitNode *pVL;
	uint32 model;
	uint base;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
}

static GetCarShadowPlane__Q38IVehicle59Draw__C8CVehicleGQ27hamstert8CAutoPtr2Z14IViewport_DrawZi.1_18sGetCarShadowPlaneGQ27hamstert8CAutoPtr2ZC14IQueryHandlingZiR4MAm4T2bffT4.12731() {}

bool IVehicle::Draw__C8CVehicleGQ27hamstert8CAutoPtr2Z14IViewport_DrawZi.1::sGetCarShadowPlane::GetCarShadowPlane(CAutoPtr<const IQueryHandling,int> piHandling, MAm4 &m4VehicleMatrix, MAm4 &frameout, bool isbike, float vwidth, float ffrac, bool isplayer) {
	MAm4 frames[8];
	bool valid[8];
	MAm4 *this;
	MAreal dummy;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAreal result;
	MAv4 diff;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAreal result;
	MAreal dummy;
	MAreal dummy;
	MAm4 *this;
	MAm4 *this;
	MAreal dummy;
}

void CVehicle::Draw(CAutoPtr<IViewport_Draw,int> piViewport) {
	float fStepFraction;
	MAm4 m4VehicleMatrix;
	MAm4 &mcam;
	MAreal fova;
	MAreal mflsq;
	MAreal BR;
	bool bMustDrawShadow;
	ELodType carlod;
	MAreal LodMeasure;
	cVehicleProperties *pProps;
	eVPropID vehicle_lod_dists[4];
	int32 tr;
	ELodType vehicle_lods[4];
	CAutoPtr<IFlareManager,int> piFlares;
	ELodType lhs;
	cCameraSpaceInstanceTrail *this;
	cFixedQueue<cCameraSpaceInstanceTrail::sCameraSpaceInstanceState,8> *this;
	cFixedQueue<cCameraSpaceInstanceTrail::sCameraSpaceInstanceState,8> *this;
	int HLLS[2];
	sLampInfo *pLampInfo;
	CVehicle *this;
	MAm4 hlrot;
	SAntiShadowConeInstance inst;
	sLampState *this;
	MAv4 &v0;
	sLampState *this;
	MAv4 &v0;
	CVehicle *this;
	IVehicleSpecificationInternal *p;
	IVehicleSpecification *from;
	sLampState *this;
	sLampState *this;
	IVehicleSpecificationInternal *p;
	IVehicleSpecification *from;
	sLampState *this;
	sLampState *this;
	MAm4 *this;
	MAm4 *this;
	MAreal result;
	float result;
	int128_t vec1;
	MAreal prl;
	MAreal cR;
	MAreal prd;
	MAm4 *this;
	MAreal result;
	MAv4 bbox[8];
	MAv4 v4hack;
	bool hakt;
	int i;
	CVehicle *this;
	IVehicleSpecificationInternal *p;
	IVehicleSpecification *from;
	uint i;
	MAv4 *this;
	CVehicle *pToCopy;
	CVehicle *from;
	CVehicle *p;
	IVehicle *from;
	MAreal x;
	CVehicle *this;
	cVehicleProperties *this;
	MAv4 hlfcol;
	int HLLS[2];
	sLampInfo *pLampInfo;
	sLampState *this;
	MAv4 &v0;
	sLampState *this;
	MAv4 &v0;
	cVehicleHierarchyVLWalker walker;
	sLampState *pLS;
	SNewVehicleHierarchyHeader &hdr;
	sVisitNode *pVL;
	sLampState *this;
	MAv4 colour;
	float fade;
	float fsize1;
	float fsize2;
	float fsize3;
	float f3bright;
	MAv4 &v0;
	MAv4 result;
	ePartSubType type;
	float timer;
	CVehicle *this;
	MAv4 pos2;
	MAv4 *this;
	MAv4 pos2;
	MAv4 colour2;
	MAm4 frame;
	IHandlingInternal *p;
	IQueryHandling *from;
	float dot;
	sBlobShadow blobbo;
	MAreal s;
	MAreal dummy;
	CVehicle *this;
	IVehicleSpecificationInternal *p;
	IVehicleSpecification *from;
	CVehicle *this;
	SLitLinearMorphInstance instance;
	bool blitinstances;
	SDirLight *this;
	MAv4 *this;
	ELodType lhs;
	CVehicle *pToCopy;
	CVehicle *from;
	CVehicle *p;
	IVehicle *from;
	cVehicleHierarchyVLWalker walker;
	SNewVehicleHierarchyHeader &hdr;
	sVisitNode *pVL;
	uint32 model;
	uint base;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	cVehicleHierarchyVLWalker walker;
	sLampState *pLS;
	SNewVehicleHierarchyHeader &hdr;
	sVisitNode *pVL;
	sLampState *this;
	uint32 model;
	uint base;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	float timer;
	MAm4 camI;
	CVehicle *this;
}

void CVehicle::SaveCreationData(void *pBuffer, unsigned int nSize, uint32 flags) {
	bool includehandling;
	int8 *tpData;
	sVehicleDataHeader &hdr;
	void *place;
}

void CVehicle::SaveCreationDataInternal(void *pData) {
	sCVehicleCreationData base;
	sCVehicleCreationDamage damage;
	sCVehicleCreationBullets bullets;
	int i;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
}

void CVehicle::RetrieveHierarchyData() {}

void CVehicle::CoreInitialise(CAutoPtr<IHandling,int> piHandling, CAutoPtr<const IVehicleSpecification,int> piSpecification) {
	PHobject *pPhys;
	CVehicle *rhs;
	CVehicle *from;
	CVehicle *p;
	IVehicle *from;
	cCameraSpaceInstanceTrail *this;
	cFixedQueue<cCameraSpaceInstanceTrail::sCameraSpaceInstanceState,8> *this;
	cFixedQueue<cCameraSpaceInstanceTrail::sCameraSpaceInstanceState,8> *this;
	sDamageWheelHolder *this;
	int i;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	CVehicle *rhs;
	CVehicle *from;
	CVehicle *p;
	sPassenger &yt;
	CVehicle *this;
	int i;
	CVehicle *this;
	eVehiclePriority pri;
	CVehicle *this;
	uint i;
}

void CVehicle::UpdateState() {
	PHobject *pObj;
	CVehicle *this;
}

void CVehicle::ChildDetach(cDamageSection *pDSec, SNewVehicleHierarchyPart &currentPart, MAm4 &currenttransform, bool nofragments) {
	cDamageSection *this;
	SNewVehicleHierarchyPart *tpPart;
	int count;
	sLampState *pLS;
	cVehicleHierarchyVLWalker findlamp;
	SNewVehicleHierarchyPart &part;
	sVisitNode *pVL;
	sLampState *this;
	CVehicle *pOwner;
	cDamageSection *this;
	cDamageSection *tpDSec;
	cDamageSectionHolder *this;
}

void CVehicle::PostCollisionCallBackInternal(PHbaseObj *object, PHbaseObj *collidedObject, PHcollisionFrameInfo *collisionFrameInfo, MAv3 *impulse) {
	bool bAllowDamage;
	MAm4 m4VehicleMatrix;
	MAm4 m4VehicleInverse;
	MAv3 worldcol;
	MAv3 worldimpN;
	MAv3 colpoint;
	MAv3 impulseN;
	MAreal impulseL;
	bool collidedmaincar;
	bool doparticles;
	MAreal restoreIDBar;
	MAreal lr;
	MAm4 translationfree;
	float temp[4];
	float fL;
	CNewVehicleHierarchyWalker walker;
	MAm4 currenttransform;
	CVehicle *this;
	CVehicle *this;
	CVehicle *this;
	float deltaVelocity;
	CVehicle *this;
	MAv3 *this;
	MAv3 &v;
	MAv3 *this;
	MAreal result;
	MAv3 dummy;
	float damage;
	CVehicle *pToCopy;
	CVehicle *from;
	CVehicle *p;
	IVehicle *from;
	int i;
	int index;
	int index;
	int index;
	CVehicle *pToCopy;
	CVehicle *from;
	CVehicle *p;
	IVehicle *from;
	MAv3 dummy;
	MAreal result;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal fx;
	MAreal fy;
	MAreal fz;
	MAv3 dummy;
	MAreal result;
	CVehicle *this;
	IVehicleSpecificationInternal *p;
	IVehicleSpecification *from;
	CVehicle *this;
	CVehicle *this;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	CVehicle *this;
	CVehicle *this;
	CVehicle *this;
	CVehicle *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal y;
	uint128_t t1;
	uint128_t t2;
	CVehicle *this;
	IVehicleSpecificationInternal *p;
	IVehicleSpecification *from;
	MAreal y;
	SNewVehicleHierarchyHeader *pHeader;
	SNewVehicleHierarchyPart &currentPart;
	cDamageSection *pDSec;
	cDamageSectionHolder *this;
	cDamageSection *this;
	cDamageSection *this;
	cDamageSection *this;
	cDamageSection *this;
	cDamageSection *this;
	float timpulseL;
	MAreal frag;
	cDamageSection *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cDamageSection *this;
	cDamageSection *this;
	uint skip;
	SNewVehicleHierarchyPart &currentPart;
	cDamageSection *pDSec;
	SNewVehicleHierarchyDamagingPart *pLPD;
	cDamageSectionHolder *this;
	cDamageSection *this;
	bool bskip;
	cDamageSection *this;
	cDamageSection *this;
	cDamageSection *this;
	MAm4 PTI;
	uint skip;
	MAv4 colour;
	PHobject *pObj;
	MAv3 cv;
	MAv3 cav;
	CVSfxDebris *pSfxDebris;
	CVSfxDebrisSmoke *pSfxDebrisSmoke;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	MAv3 dummy;
	MAreal result;
	MAv3 kick;
	float KL;
	MAv3 dummy;
	MAreal result;
	MAreal result;
	MAv3 dummy;
	MAreal s;
	MAreal dummy;
	MAv4 *this;
	MAv3 *this;
	CSfx3dDebris *p3ddebris;
	MAv3 dv;
	float fImpulse;
	MAv4 *this;
	CSfx3dDebris *this;
	float fColorR;
	float fColorG;
	float fColorB;
	MAv3 dummy;
	MAreal result;
	uint128_t t2;
	uint128_t t1;
	MAv3 *this;
	CSfx3dDebris *this;
	float fPosX;
	float fPosY;
	float fPosZ;
	float fDirX;
	float fDirY;
	float fDirZ;
	float fImpactFactor;
	MAv3 dummy;
	MAreal result;
	MAreal result;
	MAv3 dummy;
	MAreal dummy;
	MAv3 dummy;
	MAreal result;
	MAv3 kick;
	MAv3 *this;
	MAreal dummy;
	CSfx3dDebris *this;
	float fDirY;
	float fDirZ;
}

void CVehicle::DoDecalMorphing(MAm4 &m4VehicleMatrix) {
	CNewVehicleHierarchyWalker walker;
	cBulletDataReader bullets;
	uint nDS;
	SNewVehicleHierarchyHeader *pHeader;
	cDamageSectionHolder *this;
	uint skip;
}

bool CVehicle::GetCollisionValues(PHbaseObj *object, PHcollisionFrameInfo *collisionFrameInfo, MAv3 *impulse, bool noearlyexit, MAreal &impulseL, MAv3 &impulseN, MAv3 &colpoint, bool &collidedmaincar) {
	MAv3 &colpoint;
	bool &collidedmaincar;
	int ourpoint;
	float misformass;
	MAreal s;
	MAreal s;
	MAreal dummy;
	MAv3 dummy;
	MAreal result;
	MAreal result;
	MAv3 dummy;
	MAreal s2;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	MAv3 &v0;
	MAv3 *this;
	MAv3 *this;
}

void CVehicle::DoSpinningDebris() {
	float wheels[8];
	uint check;
	CSfx3dDebris *p3ddebris;
	PHobject *pObj;
	MAv3 cv;
	MAv3 cav;
	MAreal avMagnitude;
	MAv3 dummy;
	MAreal result;
	MAreal result;
	MAv3 dummy;
	MAv3 cpos;
	MAv3 randRot;
	uint128_t t1;
	uint128_t t2;
	MAv3 dummy;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAv3 *this;
	MAreal dummy;
	MAreal dummy;
	MAv3 *this;
	CSfx3dDebris *this;
	float fPosY;
	float fPosZ;
	float fDirY;
	float fDirZ;
}

void CVehicle::GetFlattenedPartTransform(int32 pid, MAm4 &out) {
	SNewVehicleHierarchyPart *pdaddy;
	CNewVehicleHierarchyWalker walker;
	MAm4 *this;
	MAm4 *this;
	CNewVehicleHierarchyWalker *this;
	int tskip;
	SNewVehicleHierarchyPart *tpPart;
	cMovingPartHolder *this;
}

void CVehicle::StepFlattenHierarchy() {
	MAm4 m4VehicleMatrixI;
	bool bhaveinverse;
	MAm4 *midtrans;
	MAm4 m1;
	MAm4 m2;
	MAm4 mid;
	cFixedStack<MAm4 *,8> pmatstack;
	SNewVehicleHierarchyMovingPart *&pMParts;
	cVehicleHierarchyVLWalker walker;
	SNewVehicleHierarchyHeader &hdr;
	sVisitNode *pVL;
	MAm4 &amidtrans;
}

void CVehicle::CriticalStrike(bool bullet) {
	CVehicle *this;
	CVehicle *this;
	CVehicle *this;
	CVehicle *this;
	CVehicle *this;
	CVehicle *this;
}

void CVehicle::Kaboom() {
	MAv4 pos;
	MAv4 rand;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
}

void CVehicle::Explode() {
	bool bDisintegrate;
	ePhysicsState phstate;
	bool bBreakChassis;
	cVehicleHierarchyVLWalker walker;
	sLampState *pLS;
	MAm4 m4VehicleMatrix;
	PHcollisionModel *pChassisCol;
	cFixedStack<MAm4 *,8> pmatstack;
	PHobject *pObj;
	CVehicle *this;
	CVehicle *this;
	CVehicle *this;
	CVehicle *this;
	uint128_t t1;
	uint128_t t2;
	SNewVehicleHierarchyPart &part;
	sVisitNode *pVL;
	sLampState *this;
	CVehicle *pOwner;
	int i;
	cDamageSectionHolder *this;
	uint i;
	cVehicleHierarchyVLWalker walker;
	SNewVehicleHierarchyHeader &hdr;
	sVisitNode *pVL;
	ePartType part;
	MAm4 matt;
	cDamageSectionHolder *this;
	uint32 flags;
	cVehicleHierarchyVLWalker walker;
	SNewVehicleHierarchyHeader &hdr;
	sVisitNode *pVL;
	eWheelIndex wi;
	ePartSubType pst;
	sDamageWheelHolder *this;
	uint i;
	sDamageWheel *this;
	uint i;
	sDamageWheel *this;
	MAv3 torquemada;
	uint128_t t1;
	uint128_t t2;
	CVehicle *this;
	CVehicle *this;
	CVehicle *this;
	CVehicle *this;
	CVehicle *pToCopy;
	CVehicle *from;
	CVehicle *p;
	IVehicle *from;
}

void CVehicle::DetachWheel(SNewVehicleHierarchyPart &wpart, MAm4 &m4VehicleMatrix) {
	MAm4 m4VehicleMatrixNoTranslation;
	PHmodelList *pModels;
	PHobject *pparent;
	MAm4 *partM;
	PHobject *pPhys;
	MAm4 phystrans;
	uint128_t t1;
	uint128_t t2;
	CVehicle *this;
	IVehicleSpecificationInternal *p;
	IVehicleSpecification *from;
	ePartSubType pst;
	sDamageWheelHolder *this;
	sDamageWheel *this;
	PHcollisionModel *pCol;
	CVehicle *this;
	IVehicleSpecificationInternal *p;
	IVehicleSpecification *from;
	MAm4 ctrans;
	MAq tempq;
	MAv3 tempv;
	MAq *this;
	MAv3 MOI;
	MAv3 CAV;
	MAv3 TV;
	MAv3 *this;
	uint128_t t1;
	uint128_t t2;
	MAv3 dummy;
	MAreal result;
	MAv3 dummy;
	MAreal result;
	MAreal dummy;
	ePartSubType pst;
	MAm4 *this;
	MAreal dummy;
	MAm4 *this;
	MAreal dummy;
	ePartSubType pst;
	MAm4 *this;
	MAreal dummy;
	MAm4 *this;
	MAreal dummy;
	MAm4 temp;
	SCreateVehiclePanel1 panel_frag;
	uint base;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	ePartSubType pst;
	sDamageWheel *this;
}

void CVehicle::WheelDetachFromImpact(MAm4 &m4VehicleMatrix, MAv4 colpoint, MAreal impulseL) {
	MAreal slap;
	MAreal punch;
	MAreal minLsq;
	eWheelIndex hitindex;
	SNewVehicleHierarchyPart *phitPart;
	cVehicleHierarchyVLWalker walker;
	CVehicle *this;
	CVehicle *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal y;
	SNewVehicleHierarchyHeader &hdr;
	sVisitNode *pVL;
	eWheelIndex index;
	ePartSubType pst;
	CVehicle *this;
	eWheelIndex i;
	eWheelIndex i;
	MAv4 *this;
	MAreal result;
	sDamageWheelHolder *this;
	uint i;
	sDamageWheel *this;
	CVehicle *this;
}

bool CVehicle::RegisterBulletHit(MAv4 &contactpos, MAv4 &contactnorm, float hitdistance) {
	bool bOnGlass;
	bool bFoundAny;
	MAm4 *midtrans;
	cFixedStack<MAm4 *,8> pmatstack;
	MAm4 m4VehicleMatrixNoTranslate;
	MAm4 m4VehicleMatrix;
	MAm4 m4VehicleInverse;
	bool bwheelshot;
	bool bHitEngine;
	cVehicleHierarchyVLWalker walker;
	uint32 *pLUT;
	cBulletDataReader reader;
	MAreal minL;
	uint32 minI;
	uint32 minP;
	cDamageSection *pminDSec;
	MAreal minL2;
	uint32 minI2;
	cDamageSection *pminDSec2;
	CVSfxBulletImpact *pBulletImpacts;
	CVSfxSparks *pSparks;
	CVehicle *this;
	CVehicle *this;
	CVehicle *this;
	MAm4 matt;
	uint128_t t1;
	uint128_t t2;
	MAv4 &rhs;
	MAv4 &rhs;
	MAv4 &rhs;
	CVehicle *this;
	IVehicleSpecificationInternal *p;
	IVehicleSpecification *from;
	uint i;
	eWheelIndex i;
	sDamageWheelHolder *this;
	uint i;
	sDamageWheel *this;
	uint i;
	sDamageWheel *this;
	CVehicle *this;
	eWheelIndex i;
	eWheelIndex i;
	MAv4 *this;
	eWheelIndex i;
	MAv4 &rhs;
	MAv4 &rhs;
	MAreal result;
	uint i;
	sDamageWheel *this;
	CVehicle *this;
	CVehicle *this;
	SNewVehicleHierarchyHeader &hdr;
	sVisitNode *pVL;
	uint32 *pData;
	cDamageSection *pDSec;
	SNewVehicleHierarchyDamagingPart *pLPD;
	MAv3 colpoint;
	bool bDetached;
	cDamageSection *this;
	MAm4 MPI;
	PHcollisionModel *pCol;
	PHprimitive *pPrim;
	MAv3 panelpos;
	MAv3 vec;
	MAreal R;
	cDamageSection *this;
	MAm4 PTI;
	cDamageSection *this;
	MAreal result;
	MAv3 dummy;
	MAv3 dummy;
	MAreal result;
	MAv3 dummy;
	MAreal result;
	uint32 bpindex;
	uint32 bpstart;
	uint32 forpanel;
	uint32 forpanel;
	SBullet *pBull;
	uint32 forpanel;
	uint32 forpanel;
	uint32 i;
	uint32 forpanel;
	MAreal L;
	MAv3 dummy;
	sBulletHolder *this;
	uint index;
	SBullet *this;
	MAv3 dummy;
	MAreal result;
	cDamageSectionHolder *this;
	uint i;
	CVehicle *this;
	CVehicle *this;
	CVehicle *this;
	CVehicle *this;
	MAreal bmod;
	SBullet *pBull;
	SBullet *this;
	cDamageSection *this;
	MAv3 dummy;
	MAreal result;
	CVehicle *pOwner;
	ePartSubType type;
	SBullet *pBull;
	cDamageSection *this;
	SBullet *this;
	cDamageSection *this;
	CVehicle *pOwner;
	cDamageSection *this;
	cDamageSection *this;
	bool bImpact;
	bool bsparks;
	SBullet *pBull;
	SBullet *this;
	cDamageSection *this;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	cDamageSection *pDSec;
	int32 dpid;
	cDamageSectionHolder *this;
	cDamageSection *pDSec;
	cDamageSection *this;
	cDamageSection *this;
	cDamageSection *this;
	cDamageSection *this;
	cDamageSection *this;
	CVehicle *this;
	int32 dpid;
	int32 dpid;
	CVehicle *this;
	MAm4 matt;
	cDamageSection *this;
	cDamageSection *this;
	CVehicle *this;
	int32 dpid;
	int32 dpid;
	CVehicle *this;
	MAm4 matt;
	CVehicle *this;
}

void CVehicle::sAnimatingPanel::Init(sOpenTheDoor *pParams, CAutoPtr<const IVehicleSpecificationInternal,int> piSpecification) {
	MAv3 axis;
	SNewVehicleHierarchyPart *pPart;
	MAreal mdot;
	uint j;
	MAreal s1;
	uint128_t t1;
	uint128_t t2;
	int32 i;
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
	MAreal halfTheta;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
	MAm4 result;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	uint i;
	MAreal tdot;
	MAreal cosine;
	MAreal cosine;
	MAreal fResult;
	MAreal cosine;
	MAreal fResult;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
}

MAreal CVehicle::QueryVehicleDamageInternal() {
	MAreal dmg;
	CVehicle *this;
	CVehicle *this;
	CVehicle *this;
	CVehicle *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
}

void CVehicle::PanelCollide(SNewVehicleHierarchyPart &currentPart, cDamageSection *pDSec, SNewVehicleHierarchyDamagingPart *pLPD, MAreal impulseL, MAv3 &impulseN, MAreal lr, MAm4 &trans, MAv3 colpoint, bool maincarcollision) {
	bool maincarcollision;
	PHcollisionModel *pCol;
	PHprimitive *pPrim;
	MAv3 panelpos;
	MAv3 vec;
	MAreal R;
	CVehicle *this;
	CVehicle *this;
	cDamageSection *this;
	cDamageSection *this;
	MAm4 PTI;
	MAm4 *this;
	MAreal x;
	CVehicle *this;
	IVehicleSpecificationInternal *p;
	IVehicleSpecification *from;
	MAreal x;
	CVehicle *this;
	MAv3 *this;
	MAv3 *this;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	uint128_t t1;
	uint128_t t2;
	MAv3 *this;
	MAv3 *this;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAv3 dummy;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAv3 dummy;
	MAreal result;
	MAreal punch;
	MAreal frag;
	cDamageSection *this;
	CVehicle *this;
	IVehicleSpecificationInternal *p;
	IVehicleSpecification *from;
	CVehicle *this;
	cDamageSectionHolder *this;
	CVehicle *this;
	IVehicleSpecificationInternal *p;
	IVehicleSpecification *from;
	cDamageSectionHolder *this;
	MAreal result;
	MAv3 dummy;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal result;
	MAv3 dummy;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cDamageSection *this;
	CVehicle *pOwner;
	cDamageSection *this;
	cDamageSection *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cDamageSection *this;
	uint32 flags;
	uint32 flags;
}

MAreal cDamageSection::Damage(cDamageSection *pDS, MAreal impulseL, MAreal CL, MAreal outerR, MAreal lr, MAreal sft, bool applytopanel, bool applytocar, float &IDBar, CVehicle *pOwner) {
	MAreal slap;
	MAreal punch;
	MAreal Lf;
	MAreal scale;
	CVehicle *this;
	CVehicle *this;
	CVehicle *this;
	CVehicle *this;
	MAreal y;
	MAreal y;
	MAreal y;
	MAreal y;
	CVehicle *this;
	sPanelDamage msg;
	cDamageSectionHolder *this;
	cDamageSection *pDSec;
	float fdamage1;
	float fdamage2;
	CVehicle *this;
	MAreal x;
	MAreal y;
}

float CVehicle::GetDoorOpenPosition(int32 pid, ePartSubType pst, bool &bIsHeOff, sDoorAnimationState *pDoorState) {
	cDamageSection *pDSec;
	uint i;
	int32 index;
	ePartSubType part;
	sDoorAnimationState *pDoorState;
	int32 i;
	sAnimatingPanel &openanim;
	bool bPhysicsOverride;
	float fromposition;
	float vfrom;
	float vto;
	float frac;
	cDamageSection *this;
	cDamageSection *this;
	cDamageSection *this;
	cDamageSection *this;
	cDamageSection *this;
	cDamageSection *this;
}

bool CVehicle::IsDoorBlocked(ePartSubType stype, float atposition) {
	MAm4 m4VehicleMatrix;
	cVehicleHierarchyVLWalker walker;
	SNewVehicleHierarchyHeader &hdr;
	sVisitNode *pVL;
	PHcollisionModel *pCol;
	PHprimitive *pPrim;
	MAm4 phystrans;
	MAm4 partM;
	MAm4 m1;
	MAm4 m2;
	PHbaseObj *ignoreme[21];
	PHWorlCollisionResult result;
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
	CVehicle *this;
	uint maxreturn;
	PHbaseObj **pList;
	int i;
	PHbaseObj *pPhys;
	uint i;
	cDamageSectionHolder *this;
}

uint CVehicle::ExpandedBoundingBoxCheck(float scale, PHWorlCollisionResult *resultlist, MAint maxresults) {
	MAv3 exbox;
	MAm4 m4VehicleMatrix;
	PHbaseObj *ignoreme[21];
	CVehicle *this;
	IVehicleSpecificationInternal *p;
	IVehicleSpecification *from;
	CVehicle *this;
	CVehicle *this;
	uint128_t t1;
	uint128_t t2;
	CVehicle *this;
	MAm4 matt;
	CVehicle *this;
	uint maxreturn;
	PHbaseObj **pList;
	int i;
	PHbaseObj *pPhys;
	uint i;
	cDamageSectionHolder *this;
}

void CVehicle::SetTint(uint32 colour) {
	uint option;
	static eVPropID colourlist[16] = {
		/* [0] = */ eVProp_Colour1RGBA,
		/* [1] = */ eVProp_Colour2RGBA,
		/* [2] = */ eVProp_Colour3RGBA,
		/* [3] = */ eVProp_Colour4RGBA,
		/* [4] = */ eVProp_Colour5RGBA,
		/* [5] = */ eVProp_Colour6RGBA,
		/* [6] = */ eVProp_Colour7RGBA,
		/* [7] = */ eVProp_Colour8RGBA,
		/* [8] = */ eVProp_Colour9RGBA,
		/* [9] = */ eVProp_Colour10RGBA,
		/* [10] = */ eVProp_Colour11RGBA,
		/* [11] = */ eVProp_Colour12RGBA,
		/* [12] = */ eVProp_Colour13RGBA,
		/* [13] = */ eVProp_Colour14RGBA,
		/* [14] = */ eVProp_Colour15RGBA,
		/* [15] = */ eVProp_Colour16RGBA
	};
	CVehicle *this;
	uint128_t t1;
	uint128_t t2;
	CVehicle *this;
	IVehicleSpecificationInternal *p;
	IVehicleSpecification *from;
	CVehicle *this;
	CVehicle *this;
	int option;
	uint i;
	uint i;
	cDamageSectionHolder *this;
}

void CVehicle::SmashIt(ePartSubType type, uint lpid) {
	CVSfxGlassSmash *pSmash;
	MAv4 pos;
	MAm4 m4VehicleMatrix;
	MAv4 kick;
	MAv4 vert1;
	MAv4 vert2;
	MAv4 vert3;
	MAv4 vert4;
	MAreal result;
	MAreal dummy;
	MAv4 *this;
	MAreal dummy;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
}

void CVehicle::GlassShatter(int32 dpid) {
	MAm4 subrotation;
	MAm4 m4VehicleMatrix;
	PHobject *pObj;
	MAv3 cv;
	MAv3 cav;
	bool bIsWindscreen;
	unsigned int quadrant[2][2];
	cBulletDataReader reader;
	SBullet *pBullet;
	uint32 *pData;
	int nbullet;
	MAv4 pos;
	MAv4 norm;
	CVSfxGlassSmash *pGlass;
	MAv4 axis;
	MAv4 vert1;
	MAv4 vert2;
	MAv4 vert3;
	MAv4 vert4;
	MAv3 kick;
	float KL;
	SBullet *this;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal dummy;
	MAreal dummy;
	MAv3 dummy;
	MAreal result;
	MAreal result;
	MAv3 dummy;
	MAreal s;
	MAreal dummy;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	MAv3 *this;
}

void CVehicle::ForceOutOfGround() {
	MAv4 point;
	MAreal fixup;
	STerrainInformation *pResult;
	PHobject *pObj;
	MAm4 m4VehicleMatrix;
	uint i;
	MAreal fixit;
	CVehicle *this;
	IVehicleSpecificationInternal *p;
	IVehicleSpecification *from;
	uint i;
	MAv4 *this;
	CVehicle *this;
	MAv3 dummy;
}

void sBulletHolder::AddBulletHole(int32 holeindex, int32 panelindex, cDamageSection *pDSec, cBulletDataReader &bullets, eVehiclePriority pri, CVSfxBulletImpact *pSFX, MAm4 &m4VehicleMatrix, CVehicle *pOwner) {
	CVehicle *pOwner;
	SBullet &bullet;
	uint32 matt;
	uint8 nbucket;
	cQuadDecalBucket *pBucket;
	MAreal lerp;
	MAv4 pos;
	MAv4 norm;
	MAv4 axis;
	MAv4 axis2;
	MAv4 colour;
	cBulletDataReader *this;
	sBulletHolder *this;
	SBullet &bullet;
	SBullet *this;
	float maxLsq;
	MAv4 bpos;
	int bs;
	SBullet *pBullets;
	cBulletDataReader *this;
	uint32 forpanel;
	cBulletDataReader *this;
	uint32 forpanel;
	uint32 forpanel;
	cBulletDataReader *this;
	int i;
	cBulletDataReader *this;
	uint32 forpanel;
	cBulletDataReader *this;
	cBulletDataReader *this;
	sBulletHolder *this;
	sBulletHolder *this;
	MAreal result;
	MAv4 tpos;
	MAm4 *this;
	MAv4 &v0;
	IVehicleInternal *pToCopy;
	IVehicleInternal *from;
	IVehicleInternal *p;
	IVehicle *from;
	cDamageSection *this;
	CVehicle *pOwner;
	cDamageSection *this;
	cDamageSection *this;
	SBullet *this;
	cDamageSection *this;
	cDamageSection *this;
	MAreal dummy;
	MAreal s;
	MAreal dummy;
	MAreal s;
	MAreal result;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAv4 *this;
	MAreal dummy;
	MAreal dummy;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	SBullet *this;
	cDamageSection *this;
	MAm4 subrotation;
	MAv4 wpos;
	MAv4 wnorm;
	cDamageSectionHolder *this;
	cDamageSection *pDSec;
	MAm4 *this;
	MAm4 *this;
	MAv4 *this;
	MAv4 *this;
	SBullet *this;
	CVSfxSparks *pSFX2;
	MAv4 *this;
	MAv4 *this;
}

void FillDamageDigest(CVehicle *pVehicle, sDamageDigest &digest) {
	int i;
	cDamageSectionHolder *this;
	uint i;
	uint i;
	CVehicle *this;
	eWheelIndex i;
	CVehicle *this;
	eWheelIndex i;
	int ids;
	sPanelData &panel;
	int bkt;
	int mat;
	uint32 num;
}

bool sCVehicleCreationDamage::Fill(CVehicle *pVehicle) {
	float tot[2];
	MAreal ctot;
	int i;
	cDamageSectionHolder *this;
	uint i;
	MAreal x;
	MAreal x;
	MAreal x;
	MAreal x;
	uint i;
	uint i;
	uint i;
}

bool sCVehicleCreationBullets::Fill(CVehicle *pVehicle) {
	uint32 totalbullets;
	int ids;
	sPanelData &panel;
	uint32 ptot;
	int bkt;
	int mat;
	uint32 num;
}

void IOverridePhysics::cMaskedSnapshot::SetFromVehicle(CAutoPtr<const IVehicle,int> piVehicle, eSnapshotFlags mask) {
	cMaskedSnapshot *this;
	PHobject *pObj;
	eSnapshotFlags mask;
	MAv3 avel3;
	MAv3 vel3;
	MAv4 *this;
}

void IOverridePhysics::cMaskedSnapshot::Apply(PHobject *pObj) {
	cMaskedSnapshot *this;
	cMaskedSnapshot *this;
	MAv3 pos3;
	MAv3 *this;
	MAv4 &rhs;
	MAv4 &rhs;
	MAv4 &rhs;
	cMaskedSnapshot *this;
	cMaskedSnapshot *this;
	cMaskedSnapshot *this;
	cMaskedSnapshot *this;
	cMaskedSnapshot *this;
	cMaskedSnapshot *this;
	MAv3 vel3;
	cMaskedSnapshot *this;
	cMaskedSnapshot *this;
	MAv3 avel3;
}

Physical* fragment::Physical::Physical(Physical &_ctor_arg) {
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> &rhs;
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> *this;
	size_t size;
}

void fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>::push_front(Physical &val) {
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Physical &val;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Physical &from;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *to;
	void *place;
	Physical &val;
	Physical &from;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *to;
	void *place;
	Physical &val;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical1>(SCreatePhysical1 &create_parameters, TPhysical &container, Physical **fragment) {
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical2>(SCreatePhysical2 &create_parameters, TPhysical &container, Physical **fragment) {
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical3>(SCreatePhysical3 &create_parameters, TPhysical &container, Physical **fragment) {
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
}

NonPhysical* fragment::NonPhysical::NonPhysical(NonPhysical &_ctor_arg) {
	size_t size;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::NonPhysical, fuz::fixed_list<fragment::NonPhysical, 60, ri::fuz_container_failure_policy>, fragment::SCreateNonPhysical>(SCreateNonPhysical &create_parameters, TNonPhysical &container, NonPhysical **fragment) {
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::NonPhysical,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::NonPhysical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<fragment::NonPhysical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
}

StaticNonPhysical* fragment::StaticNonPhysical::StaticNonPhysical(StaticNonPhysical &_ctor_arg) {
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> &rhs;
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> *this;
	size_t size;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::StaticNonPhysical, fuz::fixed_list<fragment::StaticNonPhysical, 20, ri::fuz_container_failure_policy>, fragment::SCreateStaticNonPhysical>(SCreateStaticNonPhysical &create_parameters, TStaticNonPhysical &container, StaticNonPhysical **fragment) {
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::StaticNonPhysical,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::StaticNonPhysical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<fragment::StaticNonPhysical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
}

fixed_list_node_pointers* fuz::fixed_node_allocator<fragment::VehiclePanel, 20, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(VehiclePanel &val) {
	fixed_node<fragment::VehiclePanel,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::VehiclePanel,fuz::fixed_list_node_pointers> *to;
	VehiclePanel &from;
	void *place;
	VehiclePanel &val;
	VehiclePanel &_ctor_arg;
	fixed_node<fragment::VehiclePanel,fuz::fixed_list_node_pointers> *to;
	VehiclePanel &from;
	void *place;
	VehiclePanel &val;
	VehiclePanel &_ctor_arg;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::VehiclePanel, fuz::fixed_list<fragment::VehiclePanel, 20, ri::fuz_container_failure_policy>, fragment::SCreateVehiclePanel1>(SCreateVehiclePanel1 &create_parameters, TVehiclePanel &container, VehiclePanel **fragment) {
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_node;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy>::push_front(Grenade &val) {
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Grenade &val;
	fixed_node<fragment::Grenade,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Grenade &from;
	fixed_node<fragment::Grenade,fuz::fixed_list_node_pointers> *to;
	void *place;
	Grenade &val;
	Grenade &_ctor_arg;
	Grenade &from;
	fixed_node<fragment::Grenade,fuz::fixed_list_node_pointers> *to;
	void *place;
	Grenade &val;
	Grenade &_ctor_arg;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Grenade, fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy>, fragment::SCreateGrenade>(SCreateGrenade &create_parameters, TGrenade &container, Grenade **fragment) {
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy>::push_front(Flash &val) {
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Flash &val;
	fixed_node<fragment::Flash,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Flash &from;
	fixed_node<fragment::Flash,fuz::fixed_list_node_pointers> *to;
	void *place;
	Flash &val;
	Flash &from;
	fixed_node<fragment::Flash,fuz::fixed_list_node_pointers> *to;
	void *place;
	Flash &val;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Flash, fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy>, fragment::SCreateFlash>(SCreateFlash &create_parameters, TFlash &container, Flash **fragment) {
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy>::push_front(Rocket &val) {
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Rocket &val;
	fixed_node<fragment::Rocket,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Rocket &from;
	fixed_node<fragment::Rocket,fuz::fixed_list_node_pointers> *to;
	void *place;
	Rocket &val;
	Rocket &from;
	fixed_node<fragment::Rocket,fuz::fixed_list_node_pointers> *to;
	void *place;
	Rocket &val;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Rocket, fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy>, fragment::SCreateRocket>(SCreateRocket &create_parameters, TRocket &container, Rocket **fragment) {
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy> >(Physical *frag, TPhysical &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::NonPhysical, fuz::fixed_list<fragment::NonPhysical, 60, ri::fuz_container_failure_policy> >(NonPhysical *frag, TNonPhysical &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::StaticNonPhysical, fuz::fixed_list<fragment::StaticNonPhysical, 20, ri::fuz_container_failure_policy> >(StaticNonPhysical *frag, TStaticNonPhysical &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::VehiclePanel, fuz::fixed_list<fragment::VehiclePanel, 20, ri::fuz_container_failure_policy> >(VehiclePanel *frag, TVehiclePanel &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::Grenade, fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy> >(Grenade *frag, TGrenade &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::Flash, fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy> >(Flash *frag, TFlash &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::Rocket, fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy> >(Rocket *frag, TRocket &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs) {
	char *__result;
	size_t __total_bytes;
	size_t __bytes_left;
	size_t __bytes_to_get;
	_Obj **__my_free_list;
	size_t __bytes;
	size_t __i;
	_Obj **__my_free_list;
	_Obj *__p;
	size_t __bytes;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
}

void* __default_alloc_template<false, 0>::allocate(size_t __n) {
	_Obj **__my_free_list;
	_Obj *__result;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
	size_t __bytes;
	size_t __bytes;
	int __i;
	_Obj *__next_obj;
	_Obj *__current_obj;
	_Obj **__my_free_list;
	char *__chunk;
	int __nobjs;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
}

MAreal maSin(MAreal x) {
	int128_t vec1;
}

MAreal maCos(MAreal x) {
	int128_t vec1;
}

bool MAv3::approxEqual(MAv3 &rhs) {
	MAv3 *this;
	MAv3 *this;
	MAv3 *this;
	MAv3 *this;
	MAv3 *this;
	MAv3 *this;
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

MAm4 MAm4::operator*(MAm4 &rhs) {
	MAm4 *result;
	MAm4 *this;
	uint128_t m0;
	uint128_t m1;
	uint128_t m2;
	uint128_t m3;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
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

void MAm4::invertRotateTranslate(MAm4 &rhs) {
	MAm4 *this;
	MAm4 *this;
	MAm4 &rhs;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAreal dummy;
	MAm4 *this;
}

void nRICarPartCharacteristics::GetPartHingeZero(ePartSubType part, float *zero) {}

MAv4 IGetPosition::GetPosition() {}

MAv4 IMovingObject::GetHeadingVector() {
	MAreal fHeading;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	uint128_t t1;
	uint128_t t2;
}

void IVehicle::~IVehicle(int __in_chrg) {
	ISendVehicleManipulationPacket *this;
	IInterface *this;
}

bool IVehicle::MakeStatic() {}

bool IVehicle::MakeDynamic() {}

bool IVehicle::MakeInfiniteMass() {}

bool IVehicle::VehicleIsInsideTrailer() {}

MAreal IVehicle::GetCargoBayDoorsOpenFraction() {}

MAreal IVehicle::GetSlidingDoorsOpenFraction() {}

void IVehicle::GetCargoCrateWorldMatrix() {}

void IVehicle::LoadCargoCrate() {}

void IVehicle::SetCargoCrateTint() {}

void IVehicle::TruckHookup() {}

void IVehicle::TruckUnHook() {}

void IVehicle::SendCraneManipulationPacket() {}

void IVehicle::SendTankManipulationPacket() {}

static MAv4 $_220::CleanNorm() {
	uint128_t t1;
	uint128_t t2;
}

static MAv4 $_220::DamageNorm() {
	uint128_t t1;
	uint128_t t2;
}

static MAv4 $_220::CleanPos() {
	uint128_t t1;
	uint128_t t2;
}

static MAv4 $_220::DamagePos() {
	uint128_t t1;
	uint128_t t2;
}

void cBulletDataReader::FindBullets() {
	size_t pad;
	cBulletDataReader *this;
	cBulletDataReader *this;
}

void nCVehicleDebug::UpdateVehicleDebug() {}

void vehicle_debug_render::ExternDrawDebugBox() {}

void vehicle_debug_render::ExternDrawDebugBoxDraw() {}

void vehicle_debug_render::ExternDrawCollisionModel() {}

void nVehicleCollisionRecords::ResetCollisionRecords() {}

void cDamageSection::~cDamageSection(int __in_chrg) {
	IVehicleDamagePart *this;
	IInterface *this;
}

MAreal cDamageSection::GetTDamage() {}

eState cDamageSection::GetState() {}

PHobject* cDamageSection::GetPhysics() {}

MAreal cDamageSection::GetDamage(eZone z) {}

void cDamageSection::Reset() {}

MAreal cDamageSection::GetBulletDamage() {}

eWindowState cDamageSection::GetWindowState() {}

void cDamageSection::SetWindowState(eState newstate, CVehicle *pOwner, bool bNoBulletProof) {
	bool bHasGlass;
	cDamageSection *this;
	cDamageSection *this;
	cDamageSection *this;
}

void cDamageSection::Shutdown(CVehicle *pOwner) {}

void sBulletHolder::sPanelData::Reset() {}

void sBulletHolder::Reset() {
	int32 i;
}

uint sBulletHolder::BulletsHeld() {
	uint tot;
	int32 i;
	int32 j;
	int32 k;
}

void sBulletHolder::InitPanelPositions(SNewVehicleHierarchyDamagingPart *pDPs, uint numpanels) {
	uint i;
	MAm4 DPTI;
}

void sBulletHolder::Draw(int32 panelindex, CAutoPtr<IViewport_Draw,int> piViewport, MAm4 &transform, bool bDrawGlass, sPassLightsAround *pcopylight, bool dolight) {
	int i;
	int i;
}

void sMovingPart::~sMovingPart(int __in_chrg) {
	IVehicleMovingPart *this;
	IInterface *this;
}

void sMovingPart::Reset() {}

MAm4 sMovingPart::GetTransform() {}

void CVehicle::RestoreDamage(void *creationdata) {}

void CVehicle::SetIValue(eIValue val, float f) {
	MAreal y;
	MAreal y;
	MAreal y;
	MAreal y;
	MAreal y;
}

bool CVehicle::IsUnderForcedControls() {}

void CVehicle::ForceControls(bool onoff, SVehicleManipulationPacket *ppkt) {}

cNetworkVehicleTransmitterWrapper* CVehicle::GetNetworkWrapper() {}

void CVehicle::SetNetworkWrapper(cNetworkVehicleTransmitterWrapper *pWrap) {}

void CVehicle::SetNetworkHandle(unsigned int handle) {}

unsigned int CVehicle::GetNetworkHandle() {}

void CVehicle::SetCustomCarData(sCustomCar *pChav, cVehicleProperties *pProps, void *pBuffer) {
	uint128_t t1;
	uint128_t t2;
}

sCustomCar* CVehicle::GetCustomCarData() {}

cVehicleProperties* CVehicle::GetVehicleProperties() {}

MAreal CVehicle::GetHornVolume() {}

void CVehicle::SetLodHint(ELodHint eLodHint) {
	CAutoPtr<ICharacter,int> piChar;
}

ELodHint CVehicle::GetLodHint() {}

ELodType CVehicle::HowWereYouDrawn() {}

bool CVehicle::SetPhysicsState(eVehicleMainPhysicsState in) {
	bool ret;
	PHobject *pObj;
	MAv3 gravity;
	uint128_t t1;
	uint128_t t2;
}

eVehicleMainPhysicsState CVehicle::GetPhysicsState() {}

IVehicleDamagePart* CVehicle::GetDamagePart(int32 index) {}

IVehicleDamagePart* CVehicle::GetDamagePart(int32 index) {}

IVehicleMovingPart* CVehicle::GetMovingPart(int32 index) {}

IVehicleMovingPart* CVehicle::GetMovingPart(int32 index) {}

PHobject* CVehicle::ForceDPStateChangeInternal(int32 dpid, eState newstate, PHobject *pLinkMeInstead, bool nofragments) {
	MAm4 matt;
}

void CVehicle::ForceDPStateChange(int32 dpid, eState newstate, PHobject *pLinkMeInstead, bool nofragments) {
	CVehicle *this;
	int32 dpid;
	PHobject *pLinkMeInstead;
	bool nofragments;
	MAm4 matt;
}

bool CVehicle::IsWheelShot(eWheelIndex i) {}

bool CVehicle::IsWheelDetached(eWheelIndex i) {}

MAv4 CVehicle::GetWheelContactPosition(eWheelIndex i) {
	MAv4 pos;
	CVehicle *this;
	eWheelIndex i;
	eWheelIndex i;
	eWheelIndex i;
	MAreal y;
	MAreal y;
	uint128_t t2;
	uint128_t t1;
	eWheelIndex i;
	MAreal y;
	MAreal y;
	uint128_t t2;
	uint128_t t1;
}

MAv4 CVehicle::GetWheelCentrePosition(eWheelIndex i) {
	eWheelIndex i;
	MAv4 *this;
}

MAv4 CVehicle::GetDamageWheelContactPosition(eWheelIndex i) {
	eWheelIndex i;
	eWheelIndex i;
	MAv4 *this;
	MAreal y;
	MAreal y;
	uint128_t t2;
	uint128_t t1;
}

bool CVehicle::IsImmobilised() {}

bool CVehicle::IsDead() {}

float CVehicle::GetVehicleWidth() {}

MAv3 CVehicle::GetVehicleSize() {
	uint128_t t1;
	uint128_t t2;
}

float CVehicle::GetVehicleChassisBaseHeight() {}

void CVehicle::ActivateLamp(ePartSubType type, bool onoff, bool over) {
	cVehicleHierarchyVLWalker walker;
	sLampState *pLS;
	SNewVehicleHierarchyPart &part;
	sVisitNode *pVL;
	sLampState *this;
	bool bisit;
	sLampState *this;
}

void CVehicle::DisableBrakeSound(bool onoff) {}

void CVehicle::SetEngineTweak(float f) {}

void CVehicle::SetTractionTweak(float f) {}

bool CVehicle::ReleaseRTModel(MAv4 &refpos) {
	MAm4 m4VehicleMatrix;
}

uint CVehicle::NumRTModelsHeld() {}

void* CVehicle::BulletHolder() {}

uint CVehicle::BulletsHeld() {
	uint tot;
	int32 i;
	int32 j;
	int32 k;
}

void CVehicle::ReleaseBulletHolder() {
	sBulletHolder *ptemp;
}

CAutoPtr<IVehicleManager,int> CVehicle::GetManager() {}

CAutoPtr<IHandling,int> CVehicle::GetHandling() {}

void CVehicle::GetSoundData(VEHICLE_SOUND_DATA2 &soundData) {
	bool bSunk;
	MAv4 *this;
	uint i;
	CVehicle *this;
	eWheelIndex i;
	CVehicle *this;
	eWheelIndex i;
}

void CVehicle::SetDriver(CAutoPtr<ICharacter,int> driver, bool bCanBeDetached) {}

bool CVehicle::CanDetachDriver() {}

CAutoPtr<ICharacter,int> CVehicle::GetDriver() {}

bool CVehicle::AddPassenger(CAutoPtr<ICharacter,int> piChar, bool bCanBeDetached) {}

bool CVehicle::RemovePassenger(CAutoPtr<ICharacter,int> piChar) {}

uint CVehicle::GetPassengers(CAutoPtr<ICharacter,int> *pCharacters, uint max) {}

CAutoPtr<ICharacter,int> CVehicle::GetPassenger(EVehicleDoor passengerDoor) {
	int idx;
	int index;
}

bool CVehicle::AddEnterExitCharacter(CAutoPtr<ICharacter,int> piEnterExitChar) {}

bool CVehicle::RemoveEnterExitCharacter(CAutoPtr<ICharacter,int> piEnterExitChar) {}

uint CVehicle::GetEnterExitCharacters(CAutoPtr<ICharacter,int> *piEnterExitCharacters, uint max) {}

CAutoPtr<ICharacter,int> CVehicle::GetEnterExitCharacter(EVehicleDoor enterExitDoor) {}

void CVehicle::ForcePark(bool b) {}

bool CVehicle::IsParked() {}

CAutoPtr<const IVehicleSpecification,int> CVehicle::GetSpecification() {}

eVehiclePriority CVehicle::GetPhysicsPriority() {}

eVehiclePriority CVehicle::GetRenderingPriority() {}

eVehiclePriority CVehicle::SFXRenderingPriority() {}

void CVehicle::SetPhysicsPriority(eVehicleControl pri) {}

void CVehicle::SetRenderingPriority(eVehiclePriority pri) {}

void CVehicle::SetCollisionGroup(uint32 group) {
	int i;
}

void CVehicle::SetCollisionLineCheckFlags(uint32 flags) {
	int i;
}

uint32 CVehicle::GetCollisionGroup() {}

uint32 CVehicle::GetCollisionLineCheckFlags() {}

void CVehicle::UseAIOverrideHandling(eCheatSettings settings) {
	ePhysicsState state;
}

void CVehicle::UseRecordedVehiclePhysics(bool onoff) {}

void CVehicle::InvincibleTyres(bool onoff) {}

eVehicleDeathState CVehicle::QueryVehicleDeathState() {}

void CVehicle::ForceBreakdown() {}

SSizeAndAlignment CVehicle::GetReplaySnapshotSizeAndAlignment() {}

void CVehicle::SaveReplaySnapshot(void *pBuffer, unsigned int nSize) {}

void CVehicle::RestoreReplaySnapshot(void *pData, void *pData2, float frac) {}

void CVehicle::TruckSendVehicleManipulationPacket() {}

void CVehicle::TrailerVetManipulationPacket() {}

void CVehicle::TruckContact() {}

bool CVehicle::CanHook() {
	CVehicle *this;
	IVehicleSpecificationInternal *p;
	IVehicleSpecification *from;
}

bool CVehicle::Hooked() {}

void CVehicle::TrailerHookup(CAutoPtr<IVehicle,int> pTo) {
	SVehicleManipulationPacket pkt;
	CVehicle *pToCopy;
	CVehicle *from;
	CVehicle *p;
	IVehicle *from;
}

void CVehicle::TrailerUnHook() {
	SVehicleManipulationPacket pkt;
	CVehicle *pToCopy;
	CVehicle *from;
	CVehicle *p;
	IVehicle *from;
}

MAv4 CVehicle::GetHookPos() {
	IVehicleSpecificationInternal *p;
	IVehicleSpecification *from;
}

void CVehicle::RegisterCallback() {}

void CVehicle::UnregisterCallback() {}

cMutableCollisionShape* CVehicle::GetDefaultMutableCollisionShape() {}

void CVehicle::SwapCollisionShape(cMutableCollisionShape *pShape) {}

void CVehicle::ResetCollisionShape() {}

cMutableCollisionShape* CVehicle::GetCollisionShape() {}

PHmulti* CVehicle::GetMulti() {}

void CVehicle::SetOverrideIVehicle(CAutoPtr<IVehicle,int> piProxy) {}

bool CVehicle::GetBoundingBoxHack(MAv4 &hack) {
	uint128_t t1;
	uint128_t t2;
}

ePartSubType CVehicle::GetMyPartSubType(cDamageSection *pDSec) {}

uint CVehicle::GetMyLPID(sLampState *pLS) {}

bool CVehicle::Touched() {}

MAv3 CVehicle::GetCachedAV() {}

MAv3 CVehicle::GetCachedVel() {}

bool CVehicle::HasBulletproofGlass() {}

bool CVehicle::IsMultiAllowed() {
	eVehicleControl pri;
}

sVehicleCallbackHandle& CVehicle::GetCBHandle() {}

cDamageSection& CVehicle::cDamageSectionHolder::GetDSec(uint i) {}

void CVehicle::sAnimatingPanelManager::Reset() {}

bool CVehicle::sDamageWheelHolder::TyreShot(uint i) {
	sDamageWheel *this;
}

bool CVehicle::sDamageWheelHolder::WheelDetached(uint i) {
	sDamageWheel *this;
}

bool CVehicle::sDamageWheelHolder::Touched() {}

void CVehicle::sEngineDamage::Shutdown() {
	CParticlesEmitter *this;
	CSfxEngineSmoke *this;
	CParticlesEmitter *this;
}

CVehicle* CVehicle::CVehicle() {
	cCameraSpaceInstanceTrail *this;
	cFixedQueue<cCameraSpaceInstanceTrail::sCameraSpaceInstanceState,8> *this;
}

bool CVehicle::Query60HzEdge() {}

bool CVehicle::Query30HzEdge() {}

void CVehicle::sPassengers::BlowOut(CVehicle *pOwner) {
	int i;
	cFixedStack<CVehicle::sPassengers::sPassenger,6> *this;
	cFixedStack<CVehicle::sPassengers::sPassenger,6> *this;
	int index;
	cFixedStack<CVehicle::sPassengers::sPassenger,6> *this;
	int index;
	cFixedStack<CVehicle::sPassengers::sPassenger,6> *this;
	int index;
	cFixedStack<CVehicle::sPassengers::sPassenger,6> *this;
	int index;
	CVehicle *pToCopy;
	CVehicle *from;
	CVehicle *p;
	IVehicle *from;
}

float CVehicle::GetFlashingFade(ePartSubType type, float timer) {}

bool CVehicle::GetInvincible() {}

bool CVehicle::GetIndestructible() {}

void CreateInPlace_CVehicle(void *pmemory) {}

sAnimatingPanel* CVehicle::sAnimatingPanelManager::AddDoor(sOpenTheDoor *pParams, CAutoPtr<const IVehicleSpecificationInternal,int> piSpec) {
	int32 i;
	sAnimatingPanel *pDoor;
}

int32 CVehicle::sAnimatingPanelManager::RemoveDelayedDoorOpening(ePartSubType part) {
	int32 idx;
	int32 i;
}

int32 CVehicle::sAnimatingPanelManager::GetDoorOpening(ePartSubType part, sDoorAnimationState *pDoorState) {
	int32 i;
}

void CVehicle::sAnimatingPanelManager::Step(float frac) {
	int32 i;
	sOpenTheDoor &params;
}

void CVehicle::ResetDamageSections() {}

void CVehicle::cDamageSectionHolder::ResetDamage(CVehicle *pOwner, CAutoPtr<const IVehicleSpecification,int> piSpec) {
	CVehicle *pOwner;
}

void CVehicle::DecPhysicalChildren() {}

void CVehicle::cDamageSectionHolder::DissolveMulti(CVehicle *pOwner, bool bkeepparts) {
	int i;
}

bool CVehicle::DissolveMulti(bool bkeepparts) {
	CVehicle *pOwner;
	bool bkeepparts;
	int i;
}

void CVehicle::MakeMulti() {
	CVehicle *pToCopy;
	CVehicle *from;
	CVehicle *p;
	IVehicle *from;
}

void CVehicle::UnMakeMulti() {
	CVehicle *pToCopy;
	CVehicle *from;
	CVehicle *p;
	IVehicle *from;
}

SWheelDrawData LinearInterpolate(SWheelDrawData &lhs, SWheelDrawData &rhs, MAreal t) {
	SWheelDrawData interpolatedWheelDrawData;
}

bool CVehicle::GetBulletHolderIfNecessary() {}

void CVehicle::RegenerateDoesNotExistFlags() {
	int option;
	uint i;
	cDamageSectionHolder *this;
	uint i;
}

bool CVehicle::ReleaseMovingPartHolder() {
	CVehicle *this;
}

bool CVehicle::ReleaseAnimatingPanelManager() {
	CVehicle *this;
}

uint32 CVehicle::GetCreationDataVersion() {}

void CVehicle::Initialise(CAutoPtr<IHandling,int> piHandling, CAutoPtr<const IVehicleSpecification,int> piSpecification) {}

void CVehicle::Initialise(void *pData, CAutoPtr<IHandling,int> piHandling, CAutoPtr<const IVehicleSpecification,int> piSpecification) {}

void CVehicle::PopTheLot() {}

void CVehicle::SendManipulationPacket(SVehicleManipulationPacket &rPacket) {
	CVehicle *this;
	CVehicle *this;
}

void CVehicle::Overheat() {}

void CVehicle::InitLamps() {
	uint i;
}

bool CVehicle::PositionIsInFrontCrumpleZone(MAv3 &pos) {
	CVehicle *this;
	IVehicleSpecificationInternal *p;
	IVehicleSpecification *from;
	cVehicleProperties *this;
	cVehicleProperties *this;
}

bool CVehicle::PositionIsInRearCrumpleZone(MAv3 &pos) {
	CVehicle *this;
	IVehicleSpecificationInternal *p;
	IVehicleSpecification *from;
	cVehicleProperties *this;
	cVehicleProperties *this;
}

MAv3 CVehicle::GetHingeCrumpleOffset(int32 dpid, MAv3 &pos) {
	uint128_t t1;
	uint128_t t2;
}

MAm4 CVehicle::GetMatrix() {
	MAm4 matt;
}

uint nDrawVehicleHierarchy::GetWheelBlur(float speed, float bodge, cVehicleProperties *pParams) {
	static unsigned int wblur_matts[4] = {
		/* [0] = */ 0,
		/* [1] = */ 1,
		/* [2] = */ 2,
		/* [3] = */ 3
	};
	static eVPropID wblur_set[4] = {
		/* [0] = */ eVProp_WBlur1,
		/* [1] = */ eVProp_WBlur2,
		/* [2] = */ eVProp_WBlur3,
		/* [3] = */ eVProp_WBlur3
	};
	uint blur;
	float fblur;
	cVehicleProperties *this;
}

bool CVehicle::AnyLampsOn() {
	int i;
}

void CVehicle::GetDrawBaseMatrix() {}

void CVehicle::CorrectVehicleOrigin(MAm4 &matrix) {}

void CVehicle::CorrectVehicleOrigin(MAv4 &pos) {
	MAm4 *this;
	MAv4 *this;
	MAv4 *this;
}

SSizeAndAlignment CVehicle::GetCreationDataSizeAndAlignment(uint32 flags) {
	uint32 datasize;
	SSizeAndAlignment *this;
	unsigned int nSizeIn;
}

MAv4 CVehicle::GetPosition() {
	MAv4 pos;
	CVehicle *this;
	MAm4 *this;
}

MAreal CVehicle::GetHeading() {}

MAreal CVehicle::GetSpeed() {}

MAv4 CVehicle::GetVelocity() {}

MAreal CVehicle::GetBoundingRadius() {}

MAreal CVehicle::GetTopSpeed() {}

float CVehicle::movingObjectWidth() {
	IVehicleSpecificationInternal *p;
	IVehicleSpecification *from;
}

float CVehicle::movingObjectLength() {
	IVehicleSpecificationInternal *p;
	IVehicleSpecification *from;
}

float CVehicle::movingObjectHeight() {
	IVehicleSpecificationInternal *p;
	IVehicleSpecification *from;
}

void CVehicle::BeginRelocatedDataSection() {}

void CVehicle::EndRelocatedDataSection() {}

void CVehicle::DetachLinkedPhysicalChildren(cDamageSection *pDSec, SNewVehicleHierarchyPart &currentPart, MAm4 &currenttransform, bool nofragments) {
	int count;
	cDamageSection *tpDSec;
	cDamageSectionHolder *this;
	cDamageSection *this;
	cDamageSection *this;
}

void CVehicle::PostPhysicsStep() {}

void CVehicle::PostCollisionCallBack(PHbaseObj *object, PHbaseObj *collidedObject, PHcollisionFrameInfo *collisionFrameInfo, MAv3 *impulse) {}

void CVehicle::GetVehicleMatrix(MAm4 &m4VehicleMatrix, MAm4 &inverse) {
	CVehicle *this;
	MAm4 matt;
}

void cDamageSection::Step(CVehicle *pParent, float frac) {
	MAm4 id;
}

void cDamageSection::MakeUnPhysical() {}

void cDamageSection::MultiUnlink(CVehicle *pOwner) {
	CVehicle *pToCopy;
	CVehicle *from;
	CVehicle *p;
	IVehicle *from;
}

void cDamageSection::CheckMoveHinge(CVehicle *pOwner) {}

void CVehicle::CopyCollisionModel(PHobject *pPhys) {
	CVehicle *this;
	CVehicle *this;
}

void CVehicle::MoveAMovingPart(int32 index, MAm4 &Tin, bool bOverride, bool bIdentity) {
	cMovingPartHolder *this;
	uint i;
}

MAreal CVehicle::QueryVehicleDamage(bool undriveablefull) {}

MAreal CVehicle::GetLRPosition(MAv3 &colpoint) {
	MAreal lr;
	MAreal tlr;
	IVehicleSpecificationInternal *p;
	IVehicleSpecification *from;
	MAreal x;
}

uint CVehicle::GetPhysicsObjects(PHbaseObj **list, uint maxreturn) {
	PHbaseObj **pList;
	int i;
	PHbaseObj *pPhys;
	cDamageSectionHolder *this;
	uint i;
}

bool CVehicle::MakeStaticInternal() {}

bool CVehicle::MakeDynamicInternal() {}

bool CVehicle::MakeInfiniteMassInternal() {}

uint32 CVehicle::GetTint() {}

void cDamageSection::GlassShatter(CVehicle *pOwner) {
	cDamageSectionHolder *this;
}

void sLampState::SmashIt(CVehicle *pOwner, ePartSubType type) {
	CVehicle *this;
}

void CVehicle::ApplyImpulseAtCOG(MAv4ref impulse, MAv4ref torque) {
	MAv3 imp;
	MAv3 torquemada;
}

void CVehicle::ApplyImpulseAtPoint(MAv4ref impulse, MAv4ref point) {
	MAv3 imp;
	MAv3 where;
}

void CVehicle::ApplyPhysicsState(cMaskedSnapshot *pState) {}

void ApplyDamageDigest(CVehicle *pVehicle, sDamageDigest &digest) {}

void sCVehicleCreationData::Fill(CVehicle *pVehicle, sCVehicleCreationDamage &dmg, sCVehicleCreationBullets &blt) {}

void nVehicleHackyWorkAroundAnnoyances::WindowFrostEvent(CVehicle *pVehicle) {}

bool nVehicleHackyWorkAroundAnnoyances::HasBulletproofGlass(CVehicle *pVehicle) {
	CVehicle *this;
}

bool nVehicleHackyWorkAroundAnnoyances::IsIndestructible(CVehicle *pVehicle) {}

bool nVehicleHackyWorkAroundAnnoyances::HasWindow(CVehicle *pVehicle, cDamageSection *pDSec) {
	cDamageSectionHolder *this;
}

void IOverridePhysics::cMaskedSnapshot::SetFlag(eSnapshotFlags flag) {}

void IOverridePhysics::cMaskedSnapshot::UnSetFlag(eSnapshotFlags flag) {}

void IOverridePhysics::cMaskedSnapshot::SetFlag(eSnapshotFlags flag, bool b) {
	cMaskedSnapshot *this;
	eSnapshotFlags flag;
	cMaskedSnapshot *this;
	eSnapshotFlags flag;
}

bool IOverridePhysics::cMaskedSnapshot::GetFlag(eSnapshotFlags flag) {}

void IOverridePhysics::cMaskedSnapshot::SetPosition(MAv4ref vin) {
	cMaskedSnapshot *this;
}

void IOverridePhysics::cMaskedSnapshot::SetOrientation(MAqref qin) {
	cMaskedSnapshot *this;
}

void IOverridePhysics::cMaskedSnapshot::SetVelocity(MAv4ref vin) {
	cMaskedSnapshot *this;
}

void IOverridePhysics::cMaskedSnapshot::SetAngularVelocity(MAv4ref vin) {
	cMaskedSnapshot *this;
}

void IOverridePhysics::cMaskedSnapshot::SetSteer(float fin) {
	cMaskedSnapshot *this;
}

void IOverridePhysics::cMaskedSnapshot::SetFWSpeed(float fin) {
	cMaskedSnapshot *this;
}

void IOverridePhysics::cMaskedSnapshot::SetRWSpeed(float fin) {
	cMaskedSnapshot *this;
}

void IOverridePhysics::cMaskedSnapshot::SetShortHop(bool yn) {
	cMaskedSnapshot *this;
	cMaskedSnapshot *this;
	cMaskedSnapshot *this;
}

void IOverridePhysics::cMaskedSnapshot::SetDoNotUpdate(bool yn) {
	cMaskedSnapshot *this;
	cMaskedSnapshot *this;
	cMaskedSnapshot *this;
}

bool IOverridePhysics::cMaskedSnapshot::UsePosition() {}

bool IOverridePhysics::cMaskedSnapshot::UseOrientation() {}

bool IOverridePhysics::cMaskedSnapshot::UseVelocity() {}

bool IOverridePhysics::cMaskedSnapshot::UseAngularVelocity() {}

bool IOverridePhysics::cMaskedSnapshot::UseSteer() {}

bool IOverridePhysics::cMaskedSnapshot::UseFWSpeed() {}

bool IOverridePhysics::cMaskedSnapshot::UseRWSpeed() {}

bool IOverridePhysics::cMaskedSnapshot::ShortHop() {}

bool IOverridePhysics::cMaskedSnapshot::DoNotUpdate() {}

void IOverridePhysics::cMaskedSnapshot::UsePosition(bool yn) {
	cMaskedSnapshot *this;
	cMaskedSnapshot *this;
	cMaskedSnapshot *this;
}

void IOverridePhysics::cMaskedSnapshot::UseOrientation(bool yn) {
	cMaskedSnapshot *this;
	cMaskedSnapshot *this;
	cMaskedSnapshot *this;
}

void IOverridePhysics::cMaskedSnapshot::UseVelocity(bool yn) {
	cMaskedSnapshot *this;
	cMaskedSnapshot *this;
	cMaskedSnapshot *this;
}

void IOverridePhysics::cMaskedSnapshot::UseAngularVelocity(bool yn) {
	cMaskedSnapshot *this;
	cMaskedSnapshot *this;
	cMaskedSnapshot *this;
}

void IOverridePhysics::cMaskedSnapshot::UseSteer(bool yn) {
	cMaskedSnapshot *this;
	cMaskedSnapshot *this;
	cMaskedSnapshot *this;
}

void IOverridePhysics::cMaskedSnapshot::UseFWSpeed(bool yn) {
	cMaskedSnapshot *this;
	cMaskedSnapshot *this;
	cMaskedSnapshot *this;
}

void IOverridePhysics::cMaskedSnapshot::UseRWSpeed(bool yn) {
	cMaskedSnapshot *this;
	cMaskedSnapshot *this;
	cMaskedSnapshot *this;
}

MAv4 IOverridePhysics::cMaskedSnapshot::GetPosition() {}

MAq IOverridePhysics::cMaskedSnapshot::GetOrientation() {}

MAv4 IOverridePhysics::cMaskedSnapshot::GetVelocity() {}

MAv4 IOverridePhysics::cMaskedSnapshot::GetAngularVelocity() {}

float IOverridePhysics::cMaskedSnapshot::GetSteer() {}

float IOverridePhysics::cMaskedSnapshot::GetFWSpeed() {}

float IOverridePhysics::cMaskedSnapshot::GetRWSpeed() {}

void IOverridePhysics::cMaskedSnapshot::SetFromPhysicsObject(PHobject *pObj, eSnapshotFlags mask) {
	MAv3 vel3;
	MAv3 avel3;
	MAv4 *this;
}

creator_function_return_type hamster::CHamsterObjectCreator<CVehicle, IVehicle>::Create() {}

IVehicle* IVehicle::IVehicle() {
	ISendVehicleManipulationPacket *this;
	IInterface *this;
}

void sVehicleCallbackHandle::~sVehicleCallbackHandle(int __in_chrg) {
	IPostCollisionCallbackHandle *this;
	IInterface *this;
}

CAutoPtr<IPostCollisionCallBack,int> sVehicleCallbackHandle::HandleObject() {}

sVehicleCallbackHandle* sVehicleCallbackHandle::postCollisionCallbackHandleVehicleCallbackHandlePtr() {}

CAutoPtr<IVehicle,int> sVehicleCallbackHandle::postCollisionCallbackHandleVehicleAutoPtr() {
	IPostCollisionCallBack *p;
	IPostCollisionCallBack *p;
	IVehicle *result;
}

void cCameraSpaceInstanceTrail::Reset() {
	cFixedQueue<cCameraSpaceInstanceTrail::sCameraSpaceInstanceState,8> *this;
	cFixedQueue<cCameraSpaceInstanceTrail::sCameraSpaceInstanceState,8> *this;
}

void sLampState::Reset() {}

int32 CVehicle::cDamageSectionHolder::GetMyDPID(cDamageSection *pDSec) {}

sMovingPart& CVehicle::cMovingPartHolder::GetMPart(uint i) {}

void CVehicle::sDamageWheelHolder::sDamageWheel::Reset() {}

void CVehicle::sDamageWheelHolder::Reset() {}

void CVehicle::sEngineDamage::Reset() {}

sSirenState* CVehicle::sSirenState::sSirenState() {}

sPassenger* CVehicle::sPassengers::sPassenger::sPassenger(CAutoPtr<ICharacter,int> charin, bool bCBDin) {
	CAutoPtr<ICharacter,int> *this;
}

sPassengers* CVehicle::sPassengers::sPassengers() {
	cFixedStack<CVehicle::sPassengers::sPassenger,6> *this;
}

int CVehicle::sPassengers::Find(EVehicleDoor eCharDoor) {
	int i;
	cFixedStack<CVehicle::sPassengers::sPassenger,6> *this;
	cFixedStack<CVehicle::sPassengers::sPassenger,6> *this;
	int index;
	cFixedStack<CVehicle::sPassengers::sPassenger,6> *this;
	int index;
}

bool CVehicle::sPassengers::Add(sPassenger &addme) {
	CAutoPtr<ICharacter,int> *this;
	cFixedStack<CVehicle::sPassengers::sPassenger,6> *this;
	sPassengers *this;
	int i;
	cFixedStack<CVehicle::sPassengers::sPassenger,6> *this;
	int index;
	cFixedStack<CVehicle::sPassengers::sPassenger,6> *this;
	cFixedStack<CVehicle::sPassengers::sPassenger,6> *this;
	sPassenger &_Val;
}

bool CVehicle::sPassengers::Remove(CAutoPtr<ICharacter,int> piChar) {
	sPassengers *this;
	int i;
	cFixedStack<CVehicle::sPassengers::sPassenger,6> *this;
	int index;
	cFixedStack<CVehicle::sPassengers::sPassenger,6> *this;
	sPassengers *this;
	cFixedStack<CVehicle::sPassengers::sPassenger,6> *this;
	cFixedStack<CVehicle::sPassengers::sPassenger,6> *this;
	cFixedStack<CVehicle::sPassengers::sPassenger,6> *this;
	cFixedStack<CVehicle::sPassengers::sPassenger,6> *this;
	cFixedStack<CVehicle::sPassengers::sPassenger,6> *this;
}

uint CVehicle::sPassengers::Get(CAutoPtr<ICharacter,int> *pCharacters, uint max) {
	int i;
	cFixedStack<CVehicle::sPassengers::sPassenger,6> *this;
	cFixedStack<CVehicle::sPassengers::sPassenger,6> *this;
	int index;
	cFixedStack<CVehicle::sPassengers::sPassenger,6> *this;
}

void CVehicle::sPassengers::SetLodHint(ELodHint lh) {
	int i;
	cFixedStack<CVehicle::sPassengers::sPassenger,6> *this;
	cFixedStack<CVehicle::sPassengers::sPassenger,6> *this;
	int index;
	cFixedStack<CVehicle::sPassengers::sPassenger,6> *this;
	int index;
	cFixedStack<CVehicle::sPassengers::sPassenger,6> *this;
	int index;
}

MAreal IMovingObject::GetHeading() {
	MAv4 fHeadingVector;
}

MAreal IMovingObject::GetTopSpeed() {}

MAreal IMovingObject::GetBoundingRadius() {}

CAutoPtr<ICharacter,int> IVehicle::GetPassenger(EVehicleDoor passengerDoor) {}

bool IVehicle::IncPhysicalChildren() {}

void IVehicle::DecPhysicalChildren() {}

cMutableCollisionShape* IVehicle::GetDefaultMutableCollisionShape() {}

void IVehicle::SwapCollisionShape() {}

void IVehicle::ResetCollisionShape() {}

cMutableCollisionShape* IVehicle::GetCollisionShape() {}

bool IVehicle::ReleaseRTModel() {}

uint IVehicle::NumRTModelsHeld() {}

void* IVehicle::BulletHolder() {}

uint IVehicle::BulletsHeld() {}

void IVehicle::ReleaseBulletHolder() {}

bool IVehicle::ReleaseDamageSectionHolder() {}

bool IVehicle::ReleaseMovingPartHolder() {}

bool IVehicle::ReleaseAnimatingPanelManager() {}

bool IVehicle::ReleaseCollisionShape() {}

bool IVehicle::DissolveMulti(bool bkeepallparts) {}

PHmulti* IVehicle::GetMulti() {}

uint IVehicle::GetPhysicsObjects(PHbaseObj **list, uint maxreturn) {}

void IVehicle::SetOverrideIVehicle() {}

bool IVehicle::GetBoundingBoxHack(MAv4 &hack) {}

void IVehicle::SaveCreationDataInternal() {}

size_t IVehicle::GetCreationDataSize() {}

uint32 IVehicle::GetCreationDataVersion() {}

cNetworkVehicleTransmitterWrapper* IVehicle::GetNetworkWrapper() {}

void IVehicle::SendManipulationPacketInternal() {}

MAreal IVehicle::QueryVehicleDamageInternal() {}

void CVehicle::sSirenState::Reset() {}

void CVehicle::sPassengers::Reset() {
	cFixedStack<CVehicle::sPassengers::sPassenger,6> *this;
	sPassenger &yt;
	cFixedStack<CVehicle::sPassengers::sPassenger,6> *this;
}

void _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Simulation_Vehicle_CVehicle.cppFNaaaa() {}
