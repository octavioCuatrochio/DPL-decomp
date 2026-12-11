// STATUS: NOT STARTED

#include "CATruck.h"

struct sPanelOnOff {
	uint16 panelid;
	uint16 onoff;
};

struct sDisappearPanelInstruction : sVehicleMessage {
	sPanelOnOff data;
};

struct CATruck : IVehicle {
private:
	CAutoPtr<IVehicle,int> m_piVehicle;
	sVehicleCallbackHandle m_CBHandle;
	CAutoPtr<IVehicle,int> m_piPartner;
	PHobject *m_pBead[2];
	MAv4 m_vHookPos;
	
public:
	CATruck& operator=();
	CATruck();
	CATruck();
	/* vtable[1] */ virtual CATruck(CATruck*, int, void);
	/* vtable[2] */ virtual SSizeAndAlignment GetReplaySnapshotSizeAndAlignment();
	/* vtable[3] */ virtual void SaveReplaySnapshot(void *pBuffer, unsigned int nSize);
	/* vtable[4] */ virtual void RestoreReplaySnapshot(void *pData, void *pData2, float frac);
	/* vtable[6] */ virtual void Initialise(void *pData, CAutoPtr<IHandling,int> piHandling, CAutoPtr<const IVehicleSpecification,int> piSpecification);
	/* vtable[7] */ virtual void Initialise();
	/* vtable[8] */ virtual void SetNetworkWrapper(cNetworkVehicleTransmitterWrapper *pWrap);
	/* vtable[9] */ virtual void SetNetworkHandle(unsigned int handle);
	/* vtable[10] */ virtual unsigned int GetNetworkHandle();
	/* vtable[11] */ virtual void SetCustomCarData(sCustomCar *pChav, cVehicleProperties *pProps, void *pBuffer);
	/* vtable[12] */ virtual sCustomCar* GetCustomCarData();
	/* vtable[13] */ virtual cVehicleProperties* GetVehicleProperties();
	/* vtable[14] */ virtual void RestoreDamage(void *creationdata);
	/* vtable[15] */ virtual void ResetDamage();
	/* vtable[2] */ virtual void SetTint(uint32 colour);
	/* vtable[3] */ virtual uint32 GetTint();
	/* vtable[4] */ virtual void SetIValue(eIValue val, float f);
	/* vtable[3] */ virtual void ApplyImpulseAtCOG(MAv4ref impulse, MAv4ref torque);
	/* vtable[4] */ virtual void ApplyImpulseAtPoint(MAv4ref impulse, MAv4ref point);
	/* vtable[2] */ virtual void ApplyPhysicsState(cMaskedSnapshot *pState);
	/* vtable[2] */ virtual void SendManipulationPacket(SVehicleManipulationPacket &rPkt);
	/* vtable[3] */ virtual bool IsUnderForcedControls();
	/* vtable[4] */ virtual void ForceControls(bool onoff, SVehicleManipulationPacket *ppkt);
	/* vtable[5] */ virtual MAreal GetHornVolume();
	/* vtable[16] */ virtual void Step(uint i);
	/* vtable[17] */ virtual void PostPhysicsStep();
	/* vtable[18] */ virtual void Draw(CAutoPtr<IViewport_Draw,int> piViewport);
	/* vtable[3] */ virtual void SetLodHint(ELodHint eLodHint);
	/* vtable[2] */ virtual ELodHint GetLodHint();
	/* vtable[19] */ virtual ELodType HowWereYouDrawn();
	/* vtable[20] */ virtual bool SetPhysicsState(eVehicleMainPhysicsState in);
	/* vtable[21] */ virtual bool MakeStatic();
	/* vtable[22] */ virtual bool MakeDynamic();
	/* vtable[23] */ virtual bool MakeInfiniteMass();
	/* vtable[2] */ virtual SSizeAndAlignment GetCreationDataSizeAndAlignment(uint32 flags);
	/* vtable[3] */ virtual void SaveCreationData(void *pBuffer, unsigned int nSize, uint32 flags);
	/* vtable[83] */ virtual void SaveCreationDataInternal(void *ptr);
	/* vtable[84] */ virtual size_t GetCreationDataSize();
	/* vtable[85] */ virtual uint32 GetCreationDataVersion();
	/* vtable[35] */ virtual MAreal QueryVehicleDamage(bool undriveablefull);
	/* vtable[88] */ virtual MAreal QueryVehicleDamageInternal();
	/* vtable[36] */ virtual eVehicleDeathState QueryVehicleDeathState();
	/* vtable[37] */ virtual void ForceBreakdown();
	/* vtable[38] */ virtual IVehicleDamagePart* GetDamagePart(int32 index);
	/* vtable[39] */ virtual IVehicleMovingPart* GetMovingPart(int32 index);
	/* vtable[40] */ virtual bool IsWheelShot(eWheelIndex i);
	/* vtable[41] */ virtual bool IsWheelDetached(eWheelIndex i);
	/* vtable[42] */ virtual MAv4 GetWheelContactPosition(eWheelIndex i);
	/* vtable[43] */ virtual MAv4 GetWheelCentrePosition(eWheelIndex i);
	/* vtable[44] */ virtual MAv4 GetDamageWheelContactPosition(eWheelIndex i);
	/* vtable[45] */ virtual void MoveAMovingPart(int32 index, MAm4 &T, bool bOverride, bool bID);
	/* vtable[46] */ virtual void ForceDPStateChange(int32 dpid, eState newstate, PHobject *pLinkMeInstead, bool nofragments);
	/* vtable[47] */ virtual void GetFlattenedPartTransform(int32 partindex, MAm4 &out);
	/* vtable[48] */ virtual float GetDoorOpenPosition(int32 partID, ePartSubType partST, bool &isheoff, sDoorAnimationState *pDoorAnimationState);
	/* vtable[49] */ virtual bool IsDoorBlocked(ePartSubType stype, float atposition);
	/* vtable[50] */ virtual uint ExpandedBoundingBoxCheck(float scale, PHWorlCollisionResult *resultlist, MAint maxresults);
	/* vtable[51] */ virtual bool IsImmobilised();
	/* vtable[52] */ virtual bool IsDead();
	/* vtable[60] */ virtual float GetVehicleWidth();
	/* vtable[61] */ virtual MAv3 GetVehicleSize();
	/* vtable[62] */ virtual float GetVehicleChassisBaseHeight();
	/* vtable[24] */ virtual void SendVehicleMessage(IVehicleMessage &msg);
	/* vtable[53] */ virtual bool RegisterBulletHit(MAv4 &hitpoint, MAv4 &hitnorm, float distance, float d1, float d2, float d3);
	/* vtable[54] */ virtual void Explode();
	/* vtable[55] */ virtual void Kaboom();
	/* vtable[69] */ virtual bool ReleaseRTModel(MAv4 &refpos);
	/* vtable[70] */ virtual uint NumRTModelsHeld();
	/* vtable[71] */ virtual void* BulletHolder();
	/* vtable[72] */ virtual uint BulletsHeld();
	/* vtable[73] */ virtual void ReleaseBulletHolder();
	/* vtable[74] */ virtual bool ReleaseDamageSectionHolder();
	/* vtable[75] */ virtual bool ReleaseMovingPartHolder();
	/* vtable[76] */ virtual bool ReleaseAnimatingPanelManager();
	/* vtable[77] */ virtual bool ReleaseCollisionShape();
	/* vtable[56] */ virtual void ActivateLamp(ePartSubType type, bool b, bool o);
	/* vtable[57] */ virtual void DisableBrakeSound(bool b);
	/* vtable[58] */ virtual void SetEngineTweak(float f);
	/* vtable[59] */ virtual void SetTractionTweak(float f);
	/* vtable[26] */ virtual CAutoPtr<IHandling,int> GetHandling();
	/* vtable[27] */ virtual void GetSoundData(VEHICLE_SOUND_DATA2 &soundData);
	/* vtable[28] */ virtual void SetDriver(CAutoPtr<ICharacter,int> driver, bool bCanBeDetached);
	/* vtable[29] */ virtual CAutoPtr<ICharacter,int> GetDriver();
	/* vtable[30] */ virtual bool AddPassenger(CAutoPtr<ICharacter,int> piChar, bool bCanBeDetached);
	/* vtable[31] */ virtual bool RemovePassenger(CAutoPtr<ICharacter,int> piChar);
	/* vtable[32] */ virtual uint GetPassengers(CAutoPtr<ICharacter,int> *pCharacters, uint max);
	/* vtable[33] */ virtual CAutoPtr<ICharacter,int> GetPassenger(EVehicleDoor passengerDoor);
	/* vtable[34] */ virtual void ForcePark(bool b);
	/* vtable[25] */ virtual CAutoPtr<const IVehicleSpecification,int> GetSpecification();
	/* vtable[3] */ virtual eVehiclePriority GetPhysicsPriority();
	/* vtable[5] */ virtual eVehiclePriority GetRenderingPriority();
	/* vtable[2] */ virtual eVehiclePriority SFXRenderingPriority();
	/* vtable[78] */ virtual bool DissolveMulti(bool b);
	/* vtable[79] */ virtual PHmulti* GetMulti();
	/* vtable[80] */ virtual uint GetPhysicsObjects(PHbaseObj **list, uint maxreturn);
	/* vtable[81] */ virtual void SetOverrideIVehicle(CAutoPtr<IVehicle,int> piProxy);
	/* vtable[82] */ virtual bool GetBoundingBoxHack(MAv4 &hack);
	/* vtable[2] */ virtual void SetPhysicsPriority(eVehiclePriority pri);
	/* vtable[4] */ virtual void SetRenderingPriority(eVehiclePriority pri);
	/* vtable[6] */ virtual void SetCollisionGroup(uint32 grp);
	/* vtable[8] */ virtual void SetCollisionLineCheckFlags(uint32 flags);
	/* vtable[7] */ virtual uint32 GetCollisionGroup();
	/* vtable[9] */ virtual uint32 GetCollisionLineCheckFlags();
	/* vtable[2] */ virtual void UseAIOverrideHandling(eCheatSettings cheat);
	/* vtable[10] */ virtual void UseRecordedVehiclePhysics(bool onoff);
	/* vtable[5] */ virtual void InvincibleTyres(bool onoff);
	/* vtable[2] */ virtual void PostCollisionCallBack(PHbaseObj *object, PHbaseObj *collidedObject, PHcollisionFrameInfo *collisionFrameInfo, MAv3 *impulse);
	/* vtable[3] */ virtual MAv4 GetPosition();
	/* vtable[5] */ virtual MAreal GetHeading();
	/* vtable[7] */ virtual MAreal GetSpeed();
	/* vtable[8] */ virtual MAv4 GetVelocity();
	/* vtable[10] */ virtual MAreal GetBoundingRadius();
	/* vtable[9] */ virtual MAreal GetTopSpeed();
	/* vtable[4] */ virtual MAm4 GetMatrix();
	/* vtable[11] */ virtual float movingObjectWidth();
	/* vtable[12] */ virtual float movingObjectLength();
	/* vtable[13] */ virtual float movingObjectHeight();
	/* vtable[63] */ virtual bool IncPhysicalChildren();
	/* vtable[64] */ virtual void DecPhysicalChildren();
	/* vtable[65] */ virtual cMutableCollisionShape* GetDefaultMutableCollisionShape();
	/* vtable[66] */ virtual void SwapCollisionShape(cMutableCollisionShape *pShape);
	/* vtable[67] */ virtual void ResetCollisionShape();
	/* vtable[68] */ virtual cMutableCollisionShape* GetCollisionShape();
	/* vtable[95] */ virtual void TruckHookup(CAutoPtr<IVehicle,int> pTo);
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
private:
	void CoreInitialise(CAutoPtr<const IVehicleSpecification,int> piSpecification);
	void FindHookPoint(CAutoPtr<const IVehicleSpecification,int> piSpecification);
};

struct CAutoPtr<IHookupCallbackHandler,int> {
	IHookupCallbackHandler *m_pPointer;
	
	CAutoPtr<IHookupCallbackHandler,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IHookupCallbackHandler,int>& operator=();
	IHookupCallbackHandler* operator->();
	IHookupCallbackHandler* operator IHookupCallbackHandler *();
	bool operator<();
};

enum eKickStandState {
	eKSUp = 0,
	eKSDown = 1,
	eNumKSStates = 2
};

enum eCargoCrateState {
	eCCOn = 0,
	eCCOff = 1,
	eNumCCStates = 2
};

struct CATrailer : IVehicle {
private:
	CAutoPtr<IVehicle,int> m_piVehicle;
	sVehicleCallbackHandle m_CBHandle;
	CAutoPtr<IVehicle,int> m_piPartner;
	eKickStandState m_KSState;
	eCargoCrateState m_CCState;
	int m_FPDSID[2];
	PHcollisionModel *m_pAltCol[2][2];
	cMutableCollisionShape *m_pMAltCol[2][2];
	cMutableCollisionShape m_MAltCol3;
	MAv4 m_vHookPos;
	MAreal m_DisconnectTimer;
	CAutoPtr<IHookupCallbackHandler,int> m_piCallbackHandler;
	
public:
	CATrailer& operator=();
	CATrailer();
	CATrailer();
	/* vtable[1] */ virtual CATrailer(CATrailer*, int, void);
	/* vtable[2] */ virtual SSizeAndAlignment GetReplaySnapshotSizeAndAlignment();
	/* vtable[3] */ virtual void SaveReplaySnapshot(void *pBuffer, unsigned int nSize);
	/* vtable[4] */ virtual void RestoreReplaySnapshot(void *pData, void *pData2, float frac);
	/* vtable[6] */ virtual void Initialise(void *pData, CAutoPtr<IHandling,int> piHandling, CAutoPtr<const IVehicleSpecification,int> piSpecification);
	/* vtable[7] */ virtual void Initialise();
	/* vtable[8] */ virtual void SetNetworkWrapper(cNetworkVehicleTransmitterWrapper *pWrap);
	/* vtable[9] */ virtual void SetNetworkHandle(unsigned int handle);
	/* vtable[10] */ virtual unsigned int GetNetworkHandle();
	/* vtable[11] */ virtual void SetCustomCarData(sCustomCar *pChav, cVehicleProperties *pProps, void *pBuffer);
	/* vtable[12] */ virtual sCustomCar* GetCustomCarData();
	/* vtable[13] */ virtual cVehicleProperties* GetVehicleProperties();
	/* vtable[14] */ virtual void RestoreDamage(void *creationdata);
	/* vtable[15] */ virtual void ResetDamage();
	/* vtable[2] */ virtual void SetTint(uint32 colour);
	/* vtable[3] */ virtual uint32 GetTint();
	/* vtable[4] */ virtual void SetIValue(eIValue val, float f);
	/* vtable[3] */ virtual void ApplyImpulseAtCOG(MAv4ref impulse, MAv4ref torque);
	/* vtable[4] */ virtual void ApplyImpulseAtPoint(MAv4ref impulse, MAv4ref point);
	/* vtable[2] */ virtual void ApplyPhysicsState(cMaskedSnapshot *pState);
	/* vtable[2] */ virtual void SendManipulationPacket();
	/* vtable[3] */ virtual bool IsUnderForcedControls();
	/* vtable[4] */ virtual void ForceControls(bool onoff, SVehicleManipulationPacket *ppkt);
	/* vtable[5] */ virtual MAreal GetHornVolume();
	/* vtable[16] */ virtual void Step(uint i);
	/* vtable[17] */ virtual void PostPhysicsStep();
	/* vtable[18] */ virtual void Draw(CAutoPtr<IViewport_Draw,int> piViewport);
	/* vtable[3] */ virtual void SetLodHint(ELodHint eLodHint);
	/* vtable[2] */ virtual ELodHint GetLodHint();
	/* vtable[19] */ virtual ELodType HowWereYouDrawn();
	/* vtable[20] */ virtual bool SetPhysicsState(eVehicleMainPhysicsState in);
	/* vtable[21] */ virtual bool MakeStatic();
	/* vtable[22] */ virtual bool MakeDynamic();
	/* vtable[23] */ virtual bool MakeInfiniteMass();
	/* vtable[2] */ virtual SSizeAndAlignment GetCreationDataSizeAndAlignment(uint32 flags);
	/* vtable[3] */ virtual void SaveCreationData(void *pBuffer, unsigned int nSize, uint32 flags);
	/* vtable[83] */ virtual void SaveCreationDataInternal(void *ptr);
	/* vtable[84] */ virtual size_t GetCreationDataSize();
	/* vtable[85] */ virtual uint32 GetCreationDataVersion();
	/* vtable[35] */ virtual MAreal QueryVehicleDamage(bool undriveablefull);
	/* vtable[88] */ virtual MAreal QueryVehicleDamageInternal();
	/* vtable[36] */ virtual eVehicleDeathState QueryVehicleDeathState();
	/* vtable[37] */ virtual void ForceBreakdown();
	/* vtable[38] */ virtual IVehicleDamagePart* GetDamagePart(int32 index);
	/* vtable[39] */ virtual IVehicleMovingPart* GetMovingPart(int32 index);
	/* vtable[40] */ virtual bool IsWheelShot(eWheelIndex i);
	/* vtable[41] */ virtual bool IsWheelDetached(eWheelIndex i);
	/* vtable[42] */ virtual MAv4 GetWheelContactPosition(eWheelIndex i);
	/* vtable[43] */ virtual MAv4 GetWheelCentrePosition(eWheelIndex i);
	/* vtable[44] */ virtual MAv4 GetDamageWheelContactPosition(eWheelIndex i);
	/* vtable[45] */ virtual void MoveAMovingPart(int32 index, MAm4 &T, bool bOverride, bool bID);
	/* vtable[46] */ virtual void ForceDPStateChange(int32 dpid, eState newstate, PHobject *pLinkMeInstead, bool nofragments);
	/* vtable[47] */ virtual void GetFlattenedPartTransform(int32 partindex, MAm4 &out);
	/* vtable[48] */ virtual float GetDoorOpenPosition(int32 partID, ePartSubType partST, bool &isheoff, sDoorAnimationState *pDoorAnimationState);
	/* vtable[49] */ virtual bool IsDoorBlocked(ePartSubType stype, float atposition);
	/* vtable[50] */ virtual uint ExpandedBoundingBoxCheck(float scale, PHWorlCollisionResult *resultlist, MAint maxresults);
	/* vtable[51] */ virtual bool IsImmobilised();
	/* vtable[52] */ virtual bool IsDead();
	/* vtable[60] */ virtual float GetVehicleWidth();
	/* vtable[61] */ virtual MAv3 GetVehicleSize();
	/* vtable[62] */ virtual float GetVehicleChassisBaseHeight();
	/* vtable[24] */ virtual void SendVehicleMessage(IVehicleMessage &msg);
	/* vtable[53] */ virtual bool RegisterBulletHit(MAv4 &hitpoint, MAv4 &hitnorm, float distance, float d1, float d2, float d3);
	/* vtable[54] */ virtual void Explode();
	/* vtable[55] */ virtual void Kaboom();
	/* vtable[69] */ virtual bool ReleaseRTModel(MAv4 &refpos);
	/* vtable[70] */ virtual uint NumRTModelsHeld();
	/* vtable[71] */ virtual void* BulletHolder();
	/* vtable[72] */ virtual uint BulletsHeld();
	/* vtable[73] */ virtual void ReleaseBulletHolder();
	/* vtable[74] */ virtual bool ReleaseDamageSectionHolder();
	/* vtable[75] */ virtual bool ReleaseMovingPartHolder();
	/* vtable[76] */ virtual bool ReleaseAnimatingPanelManager();
	/* vtable[77] */ virtual bool ReleaseCollisionShape();
	/* vtable[56] */ virtual void ActivateLamp(ePartSubType type, bool b, bool o);
	/* vtable[57] */ virtual void DisableBrakeSound(bool b);
	/* vtable[58] */ virtual void SetEngineTweak(float f);
	/* vtable[59] */ virtual void SetTractionTweak(float f);
	/* vtable[26] */ virtual CAutoPtr<IHandling,int> GetHandling();
	/* vtable[27] */ virtual void GetSoundData(VEHICLE_SOUND_DATA2 &soundData);
	/* vtable[28] */ virtual void SetDriver(CAutoPtr<ICharacter,int> driver, bool bCanBeDetached);
	/* vtable[29] */ virtual CAutoPtr<ICharacter,int> GetDriver();
	/* vtable[30] */ virtual bool AddPassenger(CAutoPtr<ICharacter,int> piChar, bool bCanBeDetached);
	/* vtable[31] */ virtual bool RemovePassenger(CAutoPtr<ICharacter,int> piChar);
	/* vtable[32] */ virtual uint GetPassengers(CAutoPtr<ICharacter,int> *pCharacters, uint max);
	/* vtable[33] */ virtual CAutoPtr<ICharacter,int> GetPassenger(EVehicleDoor passengerDoor);
	/* vtable[34] */ virtual void ForcePark(bool b);
	/* vtable[25] */ virtual CAutoPtr<const IVehicleSpecification,int> GetSpecification();
	/* vtable[2] */ virtual void SetPhysicsPriority(eVehiclePriority pri);
	/* vtable[4] */ virtual void SetRenderingPriority(eVehiclePriority pri);
	/* vtable[6] */ virtual void SetCollisionGroup(uint32 grp);
	/* vtable[8] */ virtual void SetCollisionLineCheckFlags(uint32 flags);
	/* vtable[7] */ virtual uint32 GetCollisionGroup();
	/* vtable[9] */ virtual uint32 GetCollisionLineCheckFlags();
	/* vtable[2] */ virtual void UseAIOverrideHandling(eCheatSettings cheat);
	/* vtable[10] */ virtual void UseRecordedVehiclePhysics(bool onoff);
	/* vtable[5] */ virtual void InvincibleTyres(bool onoff);
	/* vtable[2] */ virtual void PostCollisionCallBack(PHbaseObj *object, PHbaseObj *collidedObject, PHcollisionFrameInfo *collisionFrameInfo, MAv3 *impulse);
	/* vtable[3] */ virtual MAv4 GetPosition();
	/* vtable[5] */ virtual MAreal GetHeading();
	/* vtable[7] */ virtual MAreal GetSpeed();
	/* vtable[8] */ virtual MAv4 GetVelocity();
	/* vtable[10] */ virtual MAreal GetBoundingRadius();
	/* vtable[9] */ virtual MAreal GetTopSpeed();
	/* vtable[4] */ virtual MAm4 GetMatrix();
	/* vtable[11] */ virtual float movingObjectWidth();
	/* vtable[12] */ virtual float movingObjectLength();
	/* vtable[13] */ virtual float movingObjectHeight();
	/* vtable[63] */ virtual bool IncPhysicalChildren();
	/* vtable[64] */ virtual void DecPhysicalChildren();
	/* vtable[65] */ virtual cMutableCollisionShape* GetDefaultMutableCollisionShape();
	/* vtable[66] */ virtual void SwapCollisionShape(cMutableCollisionShape *pShape);
	/* vtable[67] */ virtual void ResetCollisionShape();
	/* vtable[68] */ virtual cMutableCollisionShape* GetCollisionShape();
	/* vtable[3] */ virtual eVehiclePriority GetPhysicsPriority();
	/* vtable[5] */ virtual eVehiclePriority GetRenderingPriority();
	/* vtable[2] */ virtual eVehiclePriority SFXRenderingPriority();
	/* vtable[78] */ virtual bool DissolveMulti(bool b);
	/* vtable[79] */ virtual PHmulti* GetMulti();
	/* vtable[80] */ virtual uint GetPhysicsObjects(PHbaseObj **list, uint maxreturn);
	/* vtable[81] */ virtual void SetOverrideIVehicle(CAutoPtr<IVehicle,int> piProxy);
	/* vtable[82] */ virtual bool GetBoundingBoxHack(MAv4 &hack);
	/* vtable[105] */ virtual void RegisterCallback(CAutoPtr<IHookupCallbackHandler,int> pHandler);
	/* vtable[106] */ virtual void UnregisterCallback();
	/* vtable[97] */ virtual void TruckSendVehicleManipulationPacket(SVehicleManipulationPacket &pkt);
	/* vtable[98] */ virtual void TrailerVetManipulationPacket();
	/* vtable[89] */ virtual bool VehicleIsInsideTrailer(CAutoPtr<const IVehicle,int> piVehicle);
	/* vtable[90] */ virtual MAreal GetCargoBayDoorsOpenFraction();
	/* vtable[91] */ virtual MAreal GetSlidingDoorsOpenFraction();
	/* vtable[92] */ virtual void GetCargoCrateWorldMatrix(MAm4 &out);
	/* vtable[93] */ virtual void LoadCargoCrate(bool onoff);
	/* vtable[94] */ virtual void SetCargoCrateTint(MAv4 &rgba);
	/* vtable[99] */ virtual void TruckContact();
	/* vtable[100] */ virtual bool CanHook();
	/* vtable[101] */ virtual bool Hooked();
	/* vtable[102] */ virtual void TrailerHookup(CAutoPtr<IVehicle,int> pTo);
	/* vtable[103] */ virtual void TrailerUnHook();
	PHobject* GetPhysicsObject();
	/* vtable[104] */ virtual MAv4 GetHookPos();
private:
	void SetCollisionModel();
	void CoreInitialise(CAutoPtr<const IVehicleSpecification,int> piSpecification);
	void FindOddsAndSods(CAutoPtr<const IVehicleSpecification,int> piSpecification);
};

struct helper<const CATrailer *> {
	helper<const CATrailer *>& operator=();
	helper();
	helper();
	static CATrailer* make(/* parameters unknown */);
	static yes f(/* parameters unknown */);
	static char f(/* parameters unknown */);
};

struct sSimpleInstruction<eMsgDisallowMulti> : sVehicleMessage {
};

struct sSimpleInstruction<eMsgAllowMulti> : sVehicleMessage {
};

struct SHamsterObject_OnHeap<CATruck,hamster::EFactoryType,EFactoryType_ATruck,IVehicle> {
	SHamsterObject_OnHeap<CATruck,hamster::EFactoryType,EFactoryType_ATruck,IVehicle>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CATruck,hamster::EFactoryType,EFactoryType_ATruck,IVehicle>,hamster::SHamsterObject_InCage<CATruck,hamster::EFactoryType,EFactoryType_ATruck,IVehicle,ECageType_End> > : SHamsterObject_OnHeap<CATruck,hamster::EFactoryType,EFactoryType_ATruck,IVehicle> {
};

struct CHamsterObject<CATruck,hamster::EFactoryType,EFactoryType_ATruck,IVehicle,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CATruck,hamster::EFactoryType,EFactoryType_ATruck,IVehicle>,hamster::SHamsterObject_InCage<CATruck,hamster::EFactoryType,EFactoryType_ATruck,IVehicle,ECageType_End> > {
};

struct CFactory<CATruck,EFactoryType_ATruck,ECageType_End> : CHamsterObject<CATruck,hamster::EFactoryType,EFactoryType_ATruck,IVehicle,ECageType_End> {
};

struct SHamsterObject_OnHeap<CATrailer,hamster::EFactoryType,EFactoryType_ATrailer,IVehicle> {
	SHamsterObject_OnHeap<CATrailer,hamster::EFactoryType,EFactoryType_ATrailer,IVehicle>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CATrailer,hamster::EFactoryType,EFactoryType_ATrailer,IVehicle>,hamster::SHamsterObject_InCage<CATrailer,hamster::EFactoryType,EFactoryType_ATrailer,IVehicle,ECageType_End> > : SHamsterObject_OnHeap<CATrailer,hamster::EFactoryType,EFactoryType_ATrailer,IVehicle> {
};

struct CHamsterObject<CATrailer,hamster::EFactoryType,EFactoryType_ATrailer,IVehicle,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CATrailer,hamster::EFactoryType,EFactoryType_ATrailer,IVehicle>,hamster::SHamsterObject_InCage<CATrailer,hamster::EFactoryType,EFactoryType_ATrailer,IVehicle,ECageType_End> > {
};

struct CFactory<CATrailer,EFactoryType_ATrailer,ECageType_End> : CHamsterObject<CATrailer,hamster::EFactoryType,EFactoryType_ATrailer,IVehicle,ECageType_End> {
};

size_t sizeof_catruck = 96;
size_t sizeof_catrailer = 1984;

__vtbl_ptr_type CATrailer::IControlPhysicsObject virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::~CATrailer,
		/* .__delta2 = */ 6128
	},
	/* [2] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::ApplyPhysicsState,
		/* .__delta2 = */ 17016
	},
	/* [3] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::ApplyImpulseAtCOG,
		/* .__delta2 = */ 16920
	},
	/* [4] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::ApplyImpulseAtPoint,
		/* .__delta2 = */ 16968
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CATrailer::IAIHandlingOverride virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::~CATrailer,
		/* .__delta2 = */ 6128
	},
	/* [2] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::UseAIOverrideHandling,
		/* .__delta2 = */ 20440
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CATrailer::ISaveRestoreSnapshot virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::~CATrailer,
		/* .__delta2 = */ 6128
	},
	/* [2] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetReplaySnapshotSizeAndAlignment,
		/* .__delta2 = */ 16312
	},
	/* [3] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::SaveReplaySnapshot,
		/* .__delta2 = */ 16376
	},
	/* [4] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::RestoreReplaySnapshot,
		/* .__delta2 = */ 16424
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CATrailer::IObjectGetSFX virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::~CATrailer,
		/* .__delta2 = */ 6128
	},
	/* [2] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::SFXRenderingPriority,
		/* .__delta2 = */ 21160
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CATrailer::ILodHint virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::~CATrailer,
		/* .__delta2 = */ 6128
	},
	/* [2] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetLodHint,
		/* .__delta2 = */ 17272
	},
	/* [3] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::SetLodHint,
		/* .__delta2 = */ 17224
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CATrailer::ISaveCreationData virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::~CATrailer,
		/* .__delta2 = */ 6128
	},
	/* [2] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetCreationDataSizeAndAlignment,
		/* .__delta2 = */ 17560
	},
	/* [3] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::SaveCreationData,
		/* .__delta2 = */ 17624
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CATrailer::IVehicleInstanceSettings virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::~CATrailer,
		/* .__delta2 = */ 6128
	},
	/* [2] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::SetTint,
		/* .__delta2 = */ 16776
	},
	/* [3] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetTint,
		/* .__delta2 = */ 16824
	},
	/* [4] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::SetIValue,
		/* .__delta2 = */ 16872
	},
	/* [5] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::InvincibleTyres,
		/* .__delta2 = */ 20536
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CATrailer::IPostCollisionCallBack virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::~CATrailer,
		/* .__delta2 = */ 6128
	},
	/* [2] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::PostCollisionCallBack,
		/* .__delta2 = */ 11008
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CATrailer::IVehicleInteractions virtual table[12] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::~CATrailer,
		/* .__delta2 = */ 6128
	},
	/* [2] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::SetPhysicsPriority,
		/* .__delta2 = */ 20152
	},
	/* [3] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetPhysicsPriority,
		/* .__delta2 = */ 21064
	},
	/* [4] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::SetRenderingPriority,
		/* .__delta2 = */ 20200
	},
	/* [5] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetRenderingPriority,
		/* .__delta2 = */ 21112
	},
	/* [6] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::SetCollisionGroup,
		/* .__delta2 = */ 20248
	},
	/* [7] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetCollisionGroup,
		/* .__delta2 = */ 20344
	},
	/* [8] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::SetCollisionLineCheckFlags,
		/* .__delta2 = */ 20296
	},
	/* [9] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetCollisionLineCheckFlags,
		/* .__delta2 = */ 20392
	},
	/* [10] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::UseRecordedVehiclePhysics,
		/* .__delta2 = */ 20488
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CATrailer::IMovingObject virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::~CATrailer,
		/* .__delta2 = */ 6128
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
		/* .__pfn = */ &CATrailer::GetPosition,
		/* .__delta2 = */ 20584
	},
	/* [4] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetMatrix,
		/* .__delta2 = */ 10824
	},
	/* [5] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetHeading,
		/* .__delta2 = */ 10584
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
		/* .__pfn = */ &CATrailer::GetSpeed,
		/* .__delta2 = */ 10632
	},
	/* [8] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetVelocity,
		/* .__delta2 = */ 10680
	},
	/* [9] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetTopSpeed,
		/* .__delta2 = */ 10776
	},
	/* [10] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetBoundingRadius,
		/* .__delta2 = */ 10728
	},
	/* [11] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::movingObjectWidth,
		/* .__delta2 = */ 20632
	},
	/* [12] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::movingObjectLength,
		/* .__delta2 = */ 20680
	},
	/* [13] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::movingObjectHeight,
		/* .__delta2 = */ 20728
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CATrailer virtual table[110] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::~CATrailer,
		/* .__delta2 = */ 6128
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::SendManipulationPacket,
		/* .__delta2 = */ 17064
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::IsUnderForcedControls,
		/* .__delta2 = */ 17072
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::ForceControls,
		/* .__delta2 = */ 17080
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetHornVolume,
		/* .__delta2 = */ 17128
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::Initialise,
		/* .__delta2 = */ 10280
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::Initialise,
		/* .__delta2 = */ 10392
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::SetNetworkWrapper,
		/* .__delta2 = */ 16472
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::SetNetworkHandle,
		/* .__delta2 = */ 16520
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetNetworkHandle,
		/* .__delta2 = */ 16528
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::SetCustomCarData,
		/* .__delta2 = */ 16536
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetCustomCarData,
		/* .__delta2 = */ 16584
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetVehicleProperties,
		/* .__delta2 = */ 16632
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::RestoreDamage,
		/* .__delta2 = */ 16680
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::ResetDamage,
		/* .__delta2 = */ 16728
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::Step,
		/* .__delta2 = */ 10888
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::PostPhysicsStep,
		/* .__delta2 = */ 17176
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::Draw,
		/* .__delta2 = */ 6408
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::HowWereYouDrawn,
		/* .__delta2 = */ 17320
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::SetPhysicsState,
		/* .__delta2 = */ 17368
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::MakeStatic,
		/* .__delta2 = */ 17416
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::MakeDynamic,
		/* .__delta2 = */ 17464
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::MakeInfiniteMass,
		/* .__delta2 = */ 17512
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::SendVehicleMessage,
		/* .__delta2 = */ 11056
	},
	/* [25] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetSpecification,
		/* .__delta2 = */ 20104
	},
	/* [26] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetHandling,
		/* .__delta2 = */ 19672
	},
	/* [27] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetSoundData,
		/* .__delta2 = */ 19720
	},
	/* [28] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::SetDriver,
		/* .__delta2 = */ 19768
	},
	/* [29] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetDriver,
		/* .__delta2 = */ 19816
	},
	/* [30] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::AddPassenger,
		/* .__delta2 = */ 19864
	},
	/* [31] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::RemovePassenger,
		/* .__delta2 = */ 19912
	},
	/* [32] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetPassengers,
		/* .__delta2 = */ 19960
	},
	/* [33] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetPassenger,
		/* .__delta2 = */ 20008
	},
	/* [34] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::ForcePark,
		/* .__delta2 = */ 20056
	},
	/* [35] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::QueryVehicleDamage,
		/* .__delta2 = */ 17768
	},
	/* [36] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::QueryVehicleDeathState,
		/* .__delta2 = */ 17864
	},
	/* [37] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::ForceBreakdown,
		/* .__delta2 = */ 17912
	},
	/* [38] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetDamagePart,
		/* .__delta2 = */ 17960
	},
	/* [39] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetMovingPart,
		/* .__delta2 = */ 18008
	},
	/* [40] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::IsWheelShot,
		/* .__delta2 = */ 18056
	},
	/* [41] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::IsWheelDetached,
		/* .__delta2 = */ 18104
	},
	/* [42] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetWheelContactPosition,
		/* .__delta2 = */ 18152
	},
	/* [43] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetWheelCentrePosition,
		/* .__delta2 = */ 18200
	},
	/* [44] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetDamageWheelContactPosition,
		/* .__delta2 = */ 18248
	},
	/* [45] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::MoveAMovingPart,
		/* .__delta2 = */ 18296
	},
	/* [46] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::ForceDPStateChange,
		/* .__delta2 = */ 18344
	},
	/* [47] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetFlattenedPartTransform,
		/* .__delta2 = */ 18392
	},
	/* [48] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetDoorOpenPosition,
		/* .__delta2 = */ 18440
	},
	/* [49] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::IsDoorBlocked,
		/* .__delta2 = */ 18488
	},
	/* [50] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::ExpandedBoundingBoxCheck,
		/* .__delta2 = */ 18536
	},
	/* [51] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::IsImmobilised,
		/* .__delta2 = */ 18584
	},
	/* [52] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::IsDead,
		/* .__delta2 = */ 18632
	},
	/* [53] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::RegisterBulletHit,
		/* .__delta2 = */ 18824
	},
	/* [54] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::Explode,
		/* .__delta2 = */ 18872
	},
	/* [55] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::Kaboom,
		/* .__delta2 = */ 18960
	},
	/* [56] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::ActivateLamp,
		/* .__delta2 = */ 19480
	},
	/* [57] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::DisableBrakeSound,
		/* .__delta2 = */ 19528
	},
	/* [58] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::SetEngineTweak,
		/* .__delta2 = */ 19576
	},
	/* [59] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::SetTractionTweak,
		/* .__delta2 = */ 19624
	},
	/* [60] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetVehicleWidth,
		/* .__delta2 = */ 18680
	},
	/* [61] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetVehicleSize,
		/* .__delta2 = */ 18728
	},
	/* [62] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetVehicleChassisBaseHeight,
		/* .__delta2 = */ 18776
	},
	/* [63] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::IncPhysicalChildren,
		/* .__delta2 = */ 20776
	},
	/* [64] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::DecPhysicalChildren,
		/* .__delta2 = */ 20824
	},
	/* [65] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetDefaultMutableCollisionShape,
		/* .__delta2 = */ 20872
	},
	/* [66] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::SwapCollisionShape,
		/* .__delta2 = */ 20920
	},
	/* [67] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::ResetCollisionShape,
		/* .__delta2 = */ 20968
	},
	/* [68] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetCollisionShape,
		/* .__delta2 = */ 21016
	},
	/* [69] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::ReleaseRTModel,
		/* .__delta2 = */ 19048
	},
	/* [70] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::NumRTModelsHeld,
		/* .__delta2 = */ 19096
	},
	/* [71] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::BulletHolder,
		/* .__delta2 = */ 19144
	},
	/* [72] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::BulletsHeld,
		/* .__delta2 = */ 19192
	},
	/* [73] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::ReleaseBulletHolder,
		/* .__delta2 = */ 19240
	},
	/* [74] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::ReleaseDamageSectionHolder,
		/* .__delta2 = */ 19288
	},
	/* [75] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::ReleaseMovingPartHolder,
		/* .__delta2 = */ 19336
	},
	/* [76] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::ReleaseAnimatingPanelManager,
		/* .__delta2 = */ 19384
	},
	/* [77] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::ReleaseCollisionShape,
		/* .__delta2 = */ 19432
	},
	/* [78] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::DissolveMulti,
		/* .__delta2 = */ 21208
	},
	/* [79] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetMulti,
		/* .__delta2 = */ 21312
	},
	/* [80] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetPhysicsObjects,
		/* .__delta2 = */ 21360
	},
	/* [81] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::SetOverrideIVehicle,
		/* .__delta2 = */ 21408
	},
	/* [82] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetBoundingBoxHack,
		/* .__delta2 = */ 21456
	},
	/* [83] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::SaveCreationDataInternal,
		/* .__delta2 = */ 10536
	},
	/* [84] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetCreationDataSize,
		/* .__delta2 = */ 17672
	},
	/* [85] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetCreationDataVersion,
		/* .__delta2 = */ 17720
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
		/* .__pfn = */ &CATrailer::QueryVehicleDamageInternal,
		/* .__delta2 = */ 17816
	},
	/* [89] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::VehicleIsInsideTrailer,
		/* .__delta2 = */ 21600
	},
	/* [90] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetCargoBayDoorsOpenFraction,
		/* .__delta2 = */ 21736
	},
	/* [91] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetSlidingDoorsOpenFraction,
		/* .__delta2 = */ 21752
	},
	/* [92] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetCargoCrateWorldMatrix,
		/* .__delta2 = */ 7576
	},
	/* [93] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::LoadCargoCrate,
		/* .__delta2 = */ 7800
	},
	/* [94] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::SetCargoCrateTint,
		/* .__delta2 = */ 11000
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
		/* .__pfn = */ &CATrailer::TruckSendVehicleManipulationPacket,
		/* .__delta2 = */ 21488
	},
	/* [98] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::TrailerVetManipulationPacket,
		/* .__delta2 = */ 21592
	},
	/* [99] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::TruckContact,
		/* .__delta2 = */ 21768
	},
	/* [100] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::CanHook,
		/* .__delta2 = */ 21816
	},
	/* [101] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::Hooked,
		/* .__delta2 = */ 21864
	},
	/* [102] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::TrailerHookup,
		/* .__delta2 = */ 21880
	},
	/* [103] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::TrailerUnHook,
		/* .__delta2 = */ 22352
	},
	/* [104] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::GetHookPos,
		/* .__delta2 = */ 22800
	},
	/* [105] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::RegisterCallback,
		/* .__delta2 = */ 10520
	},
	/* [106] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATrailer::UnregisterCallback,
		/* .__delta2 = */ 10528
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

__vtbl_ptr_type CATruck::IControlPhysicsObject virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::~CATruck,
		/* .__delta2 = */ 3592
	},
	/* [2] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::ApplyPhysicsState,
		/* .__delta2 = */ 11416
	},
	/* [3] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::ApplyImpulseAtCOG,
		/* .__delta2 = */ 11320
	},
	/* [4] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::ApplyImpulseAtPoint,
		/* .__delta2 = */ 11368
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CATruck::IAIHandlingOverride virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::~CATruck,
		/* .__delta2 = */ 3592
	},
	/* [2] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::UseAIOverrideHandling,
		/* .__delta2 = */ 15256
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CATruck::ISaveRestoreSnapshot virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::~CATruck,
		/* .__delta2 = */ 3592
	},
	/* [2] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetReplaySnapshotSizeAndAlignment,
		/* .__delta2 = */ 10712
	},
	/* [3] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::SaveReplaySnapshot,
		/* .__delta2 = */ 10776
	},
	/* [4] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::RestoreReplaySnapshot,
		/* .__delta2 = */ 10824
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CATruck::IObjectGetSFX virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::~CATruck,
		/* .__delta2 = */ 3592
	},
	/* [2] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::SFXRenderingPriority,
		/* .__delta2 = */ 14640
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CATruck::ILodHint virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::~CATruck,
		/* .__delta2 = */ 3592
	},
	/* [2] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetLodHint,
		/* .__delta2 = */ 11664
	},
	/* [3] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::SetLodHint,
		/* .__delta2 = */ 11616
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CATruck::ISaveCreationData virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::~CATruck,
		/* .__delta2 = */ 3592
	},
	/* [2] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetCreationDataSizeAndAlignment,
		/* .__delta2 = */ 11952
	},
	/* [3] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::SaveCreationData,
		/* .__delta2 = */ 12016
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CATruck::IVehicleInstanceSettings virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::~CATruck,
		/* .__delta2 = */ 3592
	},
	/* [2] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::SetTint,
		/* .__delta2 = */ 11176
	},
	/* [3] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetTint,
		/* .__delta2 = */ 11224
	},
	/* [4] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::SetIValue,
		/* .__delta2 = */ 11272
	},
	/* [5] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::InvincibleTyres,
		/* .__delta2 = */ 15416
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CATruck::IPostCollisionCallBack virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::~CATruck,
		/* .__delta2 = */ 3592
	},
	/* [2] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::PostCollisionCallBack,
		/* .__delta2 = */ 5200
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CATruck::IVehicleInteractions virtual table[12] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::~CATruck,
		/* .__delta2 = */ 3592
	},
	/* [2] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::SetPhysicsPriority,
		/* .__delta2 = */ 14968
	},
	/* [3] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetPhysicsPriority,
		/* .__delta2 = */ 14544
	},
	/* [4] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::SetRenderingPriority,
		/* .__delta2 = */ 15016
	},
	/* [5] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetRenderingPriority,
		/* .__delta2 = */ 14592
	},
	/* [6] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::SetCollisionGroup,
		/* .__delta2 = */ 15064
	},
	/* [7] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetCollisionGroup,
		/* .__delta2 = */ 15160
	},
	/* [8] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::SetCollisionLineCheckFlags,
		/* .__delta2 = */ 15112
	},
	/* [9] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetCollisionLineCheckFlags,
		/* .__delta2 = */ 15208
	},
	/* [10] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::UseRecordedVehiclePhysics,
		/* .__delta2 = */ 15368
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CATruck::IMovingObject virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::~CATruck,
		/* .__delta2 = */ 3592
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
		/* .__pfn = */ &CATruck::GetPosition,
		/* .__delta2 = */ 15464
	},
	/* [4] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetMatrix,
		/* .__delta2 = */ 9952
	},
	/* [5] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetHeading,
		/* .__delta2 = */ 9712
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
		/* .__pfn = */ &CATruck::GetSpeed,
		/* .__delta2 = */ 9760
	},
	/* [8] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetVelocity,
		/* .__delta2 = */ 9808
	},
	/* [9] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetTopSpeed,
		/* .__delta2 = */ 9904
	},
	/* [10] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetBoundingRadius,
		/* .__delta2 = */ 9856
	},
	/* [11] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::movingObjectWidth,
		/* .__delta2 = */ 15512
	},
	/* [12] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::movingObjectLength,
		/* .__delta2 = */ 15560
	},
	/* [13] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::movingObjectHeight,
		/* .__delta2 = */ 15608
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CATruck virtual table[110] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::~CATruck,
		/* .__delta2 = */ 3592
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::SendManipulationPacket,
		/* .__delta2 = */ 3848
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::IsUnderForcedControls,
		/* .__delta2 = */ 11464
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::ForceControls,
		/* .__delta2 = */ 11472
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetHornVolume,
		/* .__delta2 = */ 11520
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::Initialise,
		/* .__delta2 = */ 9424
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::Initialise,
		/* .__delta2 = */ 9536
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::SetNetworkWrapper,
		/* .__delta2 = */ 10872
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::SetNetworkHandle,
		/* .__delta2 = */ 10920
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetNetworkHandle,
		/* .__delta2 = */ 10928
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::SetCustomCarData,
		/* .__delta2 = */ 10936
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetCustomCarData,
		/* .__delta2 = */ 10984
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetVehicleProperties,
		/* .__delta2 = */ 11032
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::RestoreDamage,
		/* .__delta2 = */ 11080
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::ResetDamage,
		/* .__delta2 = */ 11128
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::Step,
		/* .__delta2 = */ 10016
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::PostPhysicsStep,
		/* .__delta2 = */ 11568
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::Draw,
		/* .__delta2 = */ 10064
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::HowWereYouDrawn,
		/* .__delta2 = */ 11712
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::SetPhysicsState,
		/* .__delta2 = */ 11760
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::MakeStatic,
		/* .__delta2 = */ 11808
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::MakeDynamic,
		/* .__delta2 = */ 11856
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::MakeInfiniteMass,
		/* .__delta2 = */ 11904
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::SendVehicleMessage,
		/* .__delta2 = */ 10112
	},
	/* [25] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetSpecification,
		/* .__delta2 = */ 14496
	},
	/* [26] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetHandling,
		/* .__delta2 = */ 14064
	},
	/* [27] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetSoundData,
		/* .__delta2 = */ 14112
	},
	/* [28] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::SetDriver,
		/* .__delta2 = */ 14160
	},
	/* [29] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetDriver,
		/* .__delta2 = */ 14208
	},
	/* [30] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::AddPassenger,
		/* .__delta2 = */ 14256
	},
	/* [31] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::RemovePassenger,
		/* .__delta2 = */ 14304
	},
	/* [32] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetPassengers,
		/* .__delta2 = */ 14352
	},
	/* [33] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetPassenger,
		/* .__delta2 = */ 14400
	},
	/* [34] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::ForcePark,
		/* .__delta2 = */ 14448
	},
	/* [35] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::QueryVehicleDamage,
		/* .__delta2 = */ 12160
	},
	/* [36] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::QueryVehicleDeathState,
		/* .__delta2 = */ 12256
	},
	/* [37] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::ForceBreakdown,
		/* .__delta2 = */ 12304
	},
	/* [38] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetDamagePart,
		/* .__delta2 = */ 12352
	},
	/* [39] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetMovingPart,
		/* .__delta2 = */ 12400
	},
	/* [40] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::IsWheelShot,
		/* .__delta2 = */ 12448
	},
	/* [41] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::IsWheelDetached,
		/* .__delta2 = */ 12496
	},
	/* [42] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetWheelContactPosition,
		/* .__delta2 = */ 12544
	},
	/* [43] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetWheelCentrePosition,
		/* .__delta2 = */ 12592
	},
	/* [44] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetDamageWheelContactPosition,
		/* .__delta2 = */ 12640
	},
	/* [45] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::MoveAMovingPart,
		/* .__delta2 = */ 12688
	},
	/* [46] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::ForceDPStateChange,
		/* .__delta2 = */ 12736
	},
	/* [47] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetFlattenedPartTransform,
		/* .__delta2 = */ 12784
	},
	/* [48] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetDoorOpenPosition,
		/* .__delta2 = */ 12832
	},
	/* [49] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::IsDoorBlocked,
		/* .__delta2 = */ 12880
	},
	/* [50] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::ExpandedBoundingBoxCheck,
		/* .__delta2 = */ 12928
	},
	/* [51] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::IsImmobilised,
		/* .__delta2 = */ 12976
	},
	/* [52] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::IsDead,
		/* .__delta2 = */ 13024
	},
	/* [53] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::RegisterBulletHit,
		/* .__delta2 = */ 13216
	},
	/* [54] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::Explode,
		/* .__delta2 = */ 13264
	},
	/* [55] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::Kaboom,
		/* .__delta2 = */ 13352
	},
	/* [56] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::ActivateLamp,
		/* .__delta2 = */ 13872
	},
	/* [57] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::DisableBrakeSound,
		/* .__delta2 = */ 13920
	},
	/* [58] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::SetEngineTweak,
		/* .__delta2 = */ 13968
	},
	/* [59] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::SetTractionTweak,
		/* .__delta2 = */ 14016
	},
	/* [60] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetVehicleWidth,
		/* .__delta2 = */ 13072
	},
	/* [61] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetVehicleSize,
		/* .__delta2 = */ 13120
	},
	/* [62] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetVehicleChassisBaseHeight,
		/* .__delta2 = */ 13168
	},
	/* [63] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::IncPhysicalChildren,
		/* .__delta2 = */ 15656
	},
	/* [64] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::DecPhysicalChildren,
		/* .__delta2 = */ 15704
	},
	/* [65] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetDefaultMutableCollisionShape,
		/* .__delta2 = */ 15752
	},
	/* [66] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::SwapCollisionShape,
		/* .__delta2 = */ 15800
	},
	/* [67] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::ResetCollisionShape,
		/* .__delta2 = */ 15848
	},
	/* [68] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetCollisionShape,
		/* .__delta2 = */ 15896
	},
	/* [69] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::ReleaseRTModel,
		/* .__delta2 = */ 13440
	},
	/* [70] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::NumRTModelsHeld,
		/* .__delta2 = */ 13488
	},
	/* [71] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::BulletHolder,
		/* .__delta2 = */ 13536
	},
	/* [72] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::BulletsHeld,
		/* .__delta2 = */ 13584
	},
	/* [73] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::ReleaseBulletHolder,
		/* .__delta2 = */ 13632
	},
	/* [74] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::ReleaseDamageSectionHolder,
		/* .__delta2 = */ 13680
	},
	/* [75] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::ReleaseMovingPartHolder,
		/* .__delta2 = */ 13728
	},
	/* [76] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::ReleaseAnimatingPanelManager,
		/* .__delta2 = */ 13776
	},
	/* [77] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::ReleaseCollisionShape,
		/* .__delta2 = */ 13824
	},
	/* [78] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::DissolveMulti,
		/* .__delta2 = */ 14688
	},
	/* [79] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetMulti,
		/* .__delta2 = */ 14792
	},
	/* [80] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetPhysicsObjects,
		/* .__delta2 = */ 14840
	},
	/* [81] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::SetOverrideIVehicle,
		/* .__delta2 = */ 14888
	},
	/* [82] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetBoundingBoxHack,
		/* .__delta2 = */ 14936
	},
	/* [83] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::SaveCreationDataInternal,
		/* .__delta2 = */ 9664
	},
	/* [84] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetCreationDataSize,
		/* .__delta2 = */ 12064
	},
	/* [85] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetCreationDataVersion,
		/* .__delta2 = */ 12112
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
		/* .__pfn = */ &CATruck::QueryVehicleDamageInternal,
		/* .__delta2 = */ 12208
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
		/* .__pfn = */ &CATruck::TruckHookup,
		/* .__delta2 = */ 8048
	},
	/* [96] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::TruckUnHook,
		/* .__delta2 = */ 9080
	},
	/* [97] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::TruckSendVehicleManipulationPacket,
		/* .__delta2 = */ 15944
	},
	/* [98] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::TrailerVetManipulationPacket,
		/* .__delta2 = */ 15952
	},
	/* [99] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::TruckContact,
		/* .__delta2 = */ 15960
	},
	/* [100] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::CanHook,
		/* .__delta2 = */ 15968
	},
	/* [101] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::Hooked,
		/* .__delta2 = */ 15976
	},
	/* [102] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::TrailerHookup,
		/* .__delta2 = */ 15992
	},
	/* [103] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::TrailerUnHook,
		/* .__delta2 = */ 16000
	},
	/* [104] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::GetHookPos,
		/* .__delta2 = */ 16008
	},
	/* [105] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::RegisterCallback,
		/* .__delta2 = */ 16048
	},
	/* [106] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CATruck::UnregisterCallback,
		/* .__delta2 = */ 16056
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

MAv4 nIATrailer::g_DummyVector;
CFactory<CATruck,EFactoryType_ATruck,ECageType_End> factory_ATruck;
CFactory<CATrailer,EFactoryType_ATrailer,ECageType_End> factory_ATrailer;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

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

bool nTrailerMissionSpecial::VehicleBIsInsideVehicleA2(PHobject *pObjT, PHcollisionModel *pColT, CAutoPtr<const IVehicle,int> piVehicleB) {
	PHobject *pObjV;
	PHprimitive *pPrimT;
	MAm4 toTlocal;
	MAm4 toTBBlocal;
	MAv3 szT;
	MAv4 posV;
	MAv4 *this;
}

void CATruck::~CATruck(int __in_chrg) {}

void CATruck::SendManipulationPacket(SVehicleManipulationPacket &rPkt) {
	SVehicleManipulationPacket rPacket;
	bool unhookenable;
	bool unhook;
	SVehicleManipulationPacket pkt;
	SVehicleManipulationPacket pkt;
	MAm4 vmat;
	MAv3 vvel;
	MAreal result;
}

void CATruck::FindHookPoint(CAutoPtr<const IVehicleSpecification,int> piSpecification) {
	CNewVehicleHierarchyWalker walker;
	uint128_t t1;
	uint128_t t2;
	SNewVehicleHierarchyMarkerPoint *pMarkers;
	uint skip;
}

void CATruck::CoreInitialise(CAutoPtr<const IVehicleSpecification,int> piSpecification) {
	PHobject *pPhys;
	CATruck *rhs;
	CATruck *from;
	CATruck *p;
}

void CATruck::PostCollisionCallBack(PHbaseObj *object, PHbaseObj *collidedObject, PHcollisionFrameInfo *collisionFrameInfo, MAv3 *impulse) {
	MAint ud;
	CAutoPtr<IVehicle,int> piVehicle;
	sSimpleYesNoQuestion<eMsgAreYouATrailer,false> msg;
	MAreal result;
	MAreal result;
	MAm4 mymat;
	MAm4 yourmat;
	MAreal result;
	MAreal result;
	MAreal result;
}

void CATrailer::~CATrailer(int __in_chrg) {}

void CATrailer::Draw(CAutoPtr<IViewport_Draw,int> piViewport) {
	ELodHint lodhint;
}

void CATrailer::FindOddsAndSods(CAutoPtr<const IVehicleSpecification,int> piSpecification) {
	uint32 *pDSLUT;
	SNewVehicleHierarchyPart *pParts;
	int32 attach1;
	int32 attach2;
	int32 attach3;
	uint128_t t1;
	uint128_t t2;
}

void CATrailer::CoreInitialise(CAutoPtr<const IVehicleSpecification,int> piSpecification) {
	PHobject *pPhys;
	CATrailer *rhs;
	CATrailer *from;
	CATrailer *p;
	uint i;
	uint j;
	CATrailer *this;
	CATrailer *pToCopy;
	CATrailer *from;
	CATrailer *p;
	IVehicle *from;
}

void CATrailer::GetCargoCrateWorldMatrix(MAm4 &out) {
	MAm4 phystransI;
}

void CATrailer::LoadCargoCrate(bool onoff) {
	eCargoCrateState newstate;
	sDisappearPanelInstruction msg;
	bool ion;
	CATrailer *this;
}

void CATruck::TruckHookup(CAutoPtr<IVehicle,int> pTo) {
	MAm4 myM;
	PHobject *myphys;
	PHobject *trphys;
	MAv3 ljp;
	MAv3 laxis;
	MAv3 lzero;
	MAv3 pjp;
	MAv3 paxis1;
	MAv3 paxis3;
	MAv3 pzero1;
	MAv3 pzero2;
	MAm4 trMI;
	MAm4 parentchild;
	MAv3 tempv;
	MAq tempq;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	MAv3 *this;
	MAq *this;
	CATruck *pToCopy;
	CATruck *from;
	CATruck *p;
	IVehicle *from;
}

void CATruck::TruckUnHook() {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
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

cNetworkVehicleTransmitterWrapper* IVehicle::GetNetworkWrapper() {}

void IVehicle::SendManipulationPacketInternal() {}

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

bool nTrailerMissionSpecial::VehicleBIsInsideVehicleA(CAutoPtr<const IVehicle,int> piVehicleA, CAutoPtr<const IVehicle,int> piVehicleB) {
	PHobject *pObjT;
	PHcollisionModel *pColT;
}

CATruck* CATruck::CATruck() {
	uint128_t t1;
	uint128_t t2;
}

SSizeAndAlignment CATruck::GetReplaySnapshotSizeAndAlignment() {}

void CATruck::SaveReplaySnapshot(void *pBuffer, unsigned int nSize) {}

void CATruck::RestoreReplaySnapshot(void *pData, void *pData2, float frac) {}

void CATruck::SetNetworkWrapper(cNetworkVehicleTransmitterWrapper *pWrap) {}

void CATruck::SetNetworkHandle(unsigned int handle) {}

unsigned int CATruck::GetNetworkHandle() {}

void CATruck::SetCustomCarData(sCustomCar *pChav, cVehicleProperties *pProps, void *pBuffer) {}

sCustomCar* CATruck::GetCustomCarData() {}

cVehicleProperties* CATruck::GetVehicleProperties() {}

void CATruck::RestoreDamage(void *creationdata) {}

void CATruck::ResetDamage() {}

void CATruck::SetTint(uint32 colour) {}

uint32 CATruck::GetTint() {}

void CATruck::SetIValue(eIValue val, float f) {}

void CATruck::ApplyImpulseAtCOG(MAv4ref impulse, MAv4ref torque) {}

void CATruck::ApplyImpulseAtPoint(MAv4ref impulse, MAv4ref point) {}

void CATruck::ApplyPhysicsState(cMaskedSnapshot *pState) {}

bool CATruck::IsUnderForcedControls() {}

void CATruck::ForceControls(bool onoff, SVehicleManipulationPacket *ppkt) {}

MAreal CATruck::GetHornVolume() {}

void CATruck::PostPhysicsStep() {}

void CATruck::SetLodHint(ELodHint eLodHint) {}

ELodHint CATruck::GetLodHint() {}

ELodType CATruck::HowWereYouDrawn() {}

bool CATruck::SetPhysicsState(eVehicleMainPhysicsState in) {}

bool CATruck::MakeStatic() {}

bool CATruck::MakeDynamic() {}

bool CATruck::MakeInfiniteMass() {}

SSizeAndAlignment CATruck::GetCreationDataSizeAndAlignment(uint32 flags) {}

void CATruck::SaveCreationData(void *pBuffer, unsigned int nSize, uint32 flags) {}

size_t CATruck::GetCreationDataSize() {}

uint32 CATruck::GetCreationDataVersion() {}

MAreal CATruck::QueryVehicleDamage(bool undriveablefull) {}

MAreal CATruck::QueryVehicleDamageInternal() {}

eVehicleDeathState CATruck::QueryVehicleDeathState() {}

void CATruck::ForceBreakdown() {}

IVehicleDamagePart* CATruck::GetDamagePart(int32 index) {}

IVehicleMovingPart* CATruck::GetMovingPart(int32 index) {}

bool CATruck::IsWheelShot(eWheelIndex i) {}

bool CATruck::IsWheelDetached(eWheelIndex i) {}

MAv4 CATruck::GetWheelContactPosition(eWheelIndex i) {}

MAv4 CATruck::GetWheelCentrePosition(eWheelIndex i) {}

MAv4 CATruck::GetDamageWheelContactPosition(eWheelIndex i) {}

void CATruck::MoveAMovingPart(int32 index, MAm4 &T, bool bOverride, bool bID) {}

void CATruck::ForceDPStateChange(int32 dpid, eState newstate, PHobject *pLinkMeInstead, bool nofragments) {}

void CATruck::GetFlattenedPartTransform(int32 partindex, MAm4 &out) {}

float CATruck::GetDoorOpenPosition(int32 partID, ePartSubType partST, bool &isheoff, sDoorAnimationState *pDoorAnimationState) {}

bool CATruck::IsDoorBlocked(ePartSubType stype, float atposition) {}

uint CATruck::ExpandedBoundingBoxCheck(float scale, PHWorlCollisionResult *resultlist, MAint maxresults) {}

bool CATruck::IsImmobilised() {}

bool CATruck::IsDead() {}

float CATruck::GetVehicleWidth() {}

MAv3 CATruck::GetVehicleSize() {}

float CATruck::GetVehicleChassisBaseHeight() {}

bool CATruck::RegisterBulletHit(MAv4 &hitpoint, MAv4 &hitnorm, float distance, float d1, float d2, float d3) {}

void CATruck::Explode() {}

void CATruck::Kaboom() {}

bool CATruck::ReleaseRTModel(MAv4 &refpos) {}

uint CATruck::NumRTModelsHeld() {}

void* CATruck::BulletHolder() {}

uint CATruck::BulletsHeld() {}

void CATruck::ReleaseBulletHolder() {}

bool CATruck::ReleaseDamageSectionHolder() {}

bool CATruck::ReleaseMovingPartHolder() {}

bool CATruck::ReleaseAnimatingPanelManager() {}

bool CATruck::ReleaseCollisionShape() {}

void CATruck::ActivateLamp(ePartSubType type, bool b, bool o) {}

void CATruck::DisableBrakeSound(bool b) {}

void CATruck::SetEngineTweak(float f) {}

void CATruck::SetTractionTweak(float f) {}

CAutoPtr<IHandling,int> CATruck::GetHandling() {}

void CATruck::GetSoundData(VEHICLE_SOUND_DATA2 &soundData) {}

void CATruck::SetDriver(CAutoPtr<ICharacter,int> driver, bool bCanBeDetached) {}

CAutoPtr<ICharacter,int> CATruck::GetDriver() {}

bool CATruck::AddPassenger(CAutoPtr<ICharacter,int> piChar, bool bCanBeDetached) {}

bool CATruck::RemovePassenger(CAutoPtr<ICharacter,int> piChar) {}

uint CATruck::GetPassengers(CAutoPtr<ICharacter,int> *pCharacters, uint max) {}

CAutoPtr<ICharacter,int> CATruck::GetPassenger(EVehicleDoor passengerDoor) {}

void CATruck::ForcePark(bool b) {}

CAutoPtr<const IVehicleSpecification,int> CATruck::GetSpecification() {}

eVehiclePriority CATruck::GetPhysicsPriority() {}

eVehiclePriority CATruck::GetRenderingPriority() {}

eVehiclePriority CATruck::SFXRenderingPriority() {}

bool CATruck::DissolveMulti(bool b) {}

PHmulti* CATruck::GetMulti() {}

uint CATruck::GetPhysicsObjects(PHbaseObj **list, uint maxreturn) {}

void CATruck::SetOverrideIVehicle(CAutoPtr<IVehicle,int> piProxy) {}

bool CATruck::GetBoundingBoxHack(MAv4 &hack) {
	uint128_t t1;
	uint128_t t2;
}

void CATruck::SetPhysicsPriority(eVehiclePriority pri) {}

void CATruck::SetRenderingPriority(eVehiclePriority pri) {}

void CATruck::SetCollisionGroup(uint32 grp) {}

void CATruck::SetCollisionLineCheckFlags(uint32 flags) {}

uint32 CATruck::GetCollisionGroup() {}

uint32 CATruck::GetCollisionLineCheckFlags() {}

void CATruck::UseAIOverrideHandling(eCheatSettings cheat) {}

void CATruck::UseRecordedVehiclePhysics(bool onoff) {}

void CATruck::InvincibleTyres(bool onoff) {}

MAv4 CATruck::GetPosition() {}

float CATruck::movingObjectWidth() {}

float CATruck::movingObjectLength() {}

float CATruck::movingObjectHeight() {}

bool CATruck::IncPhysicalChildren() {}

void CATruck::DecPhysicalChildren() {}

cMutableCollisionShape* CATruck::GetDefaultMutableCollisionShape() {}

void CATruck::SwapCollisionShape(cMutableCollisionShape *pShape) {}

void CATruck::ResetCollisionShape() {}

cMutableCollisionShape* CATruck::GetCollisionShape() {}

void CATruck::TruckSendVehicleManipulationPacket() {}

void CATruck::TrailerVetManipulationPacket() {}

void CATruck::TruckContact() {}

bool CATruck::CanHook() {}

bool CATruck::Hooked() {}

void CATruck::TrailerHookup() {}

void CATruck::TrailerUnHook() {}

MAv4 CATruck::GetHookPos() {
	uint128_t t1;
	uint128_t t2;
}

void CATruck::RegisterCallback() {}

void CATruck::UnregisterCallback() {}

CATrailer* CATrailer::CATrailer() {
	uint128_t t1;
	uint128_t t2;
}

SSizeAndAlignment CATrailer::GetReplaySnapshotSizeAndAlignment() {}

void CATrailer::SaveReplaySnapshot(void *pBuffer, unsigned int nSize) {}

void CATrailer::RestoreReplaySnapshot(void *pData, void *pData2, float frac) {}

void CATrailer::SetNetworkWrapper(cNetworkVehicleTransmitterWrapper *pWrap) {}

void CATrailer::SetNetworkHandle(unsigned int handle) {}

unsigned int CATrailer::GetNetworkHandle() {}

void CATrailer::SetCustomCarData(sCustomCar *pChav, cVehicleProperties *pProps, void *pBuffer) {}

sCustomCar* CATrailer::GetCustomCarData() {}

cVehicleProperties* CATrailer::GetVehicleProperties() {}

void CATrailer::RestoreDamage(void *creationdata) {}

void CATrailer::ResetDamage() {}

void CATrailer::SetTint(uint32 colour) {}

uint32 CATrailer::GetTint() {}

void CATrailer::SetIValue(eIValue val, float f) {}

void CATrailer::ApplyImpulseAtCOG(MAv4ref impulse, MAv4ref torque) {}

void CATrailer::ApplyImpulseAtPoint(MAv4ref impulse, MAv4ref point) {}

void CATrailer::ApplyPhysicsState(cMaskedSnapshot *pState) {}

void CATrailer::SendManipulationPacket() {}

bool CATrailer::IsUnderForcedControls() {}

void CATrailer::ForceControls(bool onoff, SVehicleManipulationPacket *ppkt) {}

MAreal CATrailer::GetHornVolume() {}

void CATrailer::PostPhysicsStep() {}

void CATrailer::SetLodHint(ELodHint eLodHint) {}

ELodHint CATrailer::GetLodHint() {}

ELodType CATrailer::HowWereYouDrawn() {}

bool CATrailer::SetPhysicsState(eVehicleMainPhysicsState in) {}

bool CATrailer::MakeStatic() {}

bool CATrailer::MakeDynamic() {}

bool CATrailer::MakeInfiniteMass() {}

SSizeAndAlignment CATrailer::GetCreationDataSizeAndAlignment(uint32 flags) {}

void CATrailer::SaveCreationData(void *pBuffer, unsigned int nSize, uint32 flags) {}

size_t CATrailer::GetCreationDataSize() {}

uint32 CATrailer::GetCreationDataVersion() {}

MAreal CATrailer::QueryVehicleDamage(bool undriveablefull) {}

MAreal CATrailer::QueryVehicleDamageInternal() {}

eVehicleDeathState CATrailer::QueryVehicleDeathState() {}

void CATrailer::ForceBreakdown() {}

IVehicleDamagePart* CATrailer::GetDamagePart(int32 index) {}

IVehicleMovingPart* CATrailer::GetMovingPart(int32 index) {}

bool CATrailer::IsWheelShot(eWheelIndex i) {}

bool CATrailer::IsWheelDetached(eWheelIndex i) {}

MAv4 CATrailer::GetWheelContactPosition(eWheelIndex i) {}

MAv4 CATrailer::GetWheelCentrePosition(eWheelIndex i) {}

MAv4 CATrailer::GetDamageWheelContactPosition(eWheelIndex i) {}

void CATrailer::MoveAMovingPart(int32 index, MAm4 &T, bool bOverride, bool bID) {}

void CATrailer::ForceDPStateChange(int32 dpid, eState newstate, PHobject *pLinkMeInstead, bool nofragments) {}

void CATrailer::GetFlattenedPartTransform(int32 partindex, MAm4 &out) {}

float CATrailer::GetDoorOpenPosition(int32 partID, ePartSubType partST, bool &isheoff, sDoorAnimationState *pDoorAnimationState) {}

bool CATrailer::IsDoorBlocked(ePartSubType stype, float atposition) {}

uint CATrailer::ExpandedBoundingBoxCheck(float scale, PHWorlCollisionResult *resultlist, MAint maxresults) {}

bool CATrailer::IsImmobilised() {}

bool CATrailer::IsDead() {}

float CATrailer::GetVehicleWidth() {}

MAv3 CATrailer::GetVehicleSize() {}

float CATrailer::GetVehicleChassisBaseHeight() {}

bool CATrailer::RegisterBulletHit(MAv4 &hitpoint, MAv4 &hitnorm, float distance, float d1, float d2, float d3) {}

void CATrailer::Explode() {}

void CATrailer::Kaboom() {}

bool CATrailer::ReleaseRTModel(MAv4 &refpos) {}

uint CATrailer::NumRTModelsHeld() {}

void* CATrailer::BulletHolder() {}

uint CATrailer::BulletsHeld() {}

void CATrailer::ReleaseBulletHolder() {}

bool CATrailer::ReleaseDamageSectionHolder() {}

bool CATrailer::ReleaseMovingPartHolder() {}

bool CATrailer::ReleaseAnimatingPanelManager() {}

bool CATrailer::ReleaseCollisionShape() {}

void CATrailer::ActivateLamp(ePartSubType type, bool b, bool o) {}

void CATrailer::DisableBrakeSound(bool b) {}

void CATrailer::SetEngineTweak(float f) {}

void CATrailer::SetTractionTweak(float f) {}

CAutoPtr<IHandling,int> CATrailer::GetHandling() {}

void CATrailer::GetSoundData(VEHICLE_SOUND_DATA2 &soundData) {}

void CATrailer::SetDriver(CAutoPtr<ICharacter,int> driver, bool bCanBeDetached) {}

CAutoPtr<ICharacter,int> CATrailer::GetDriver() {}

bool CATrailer::AddPassenger(CAutoPtr<ICharacter,int> piChar, bool bCanBeDetached) {}

bool CATrailer::RemovePassenger(CAutoPtr<ICharacter,int> piChar) {}

uint CATrailer::GetPassengers(CAutoPtr<ICharacter,int> *pCharacters, uint max) {}

CAutoPtr<ICharacter,int> CATrailer::GetPassenger(EVehicleDoor passengerDoor) {}

void CATrailer::ForcePark(bool b) {}

CAutoPtr<const IVehicleSpecification,int> CATrailer::GetSpecification() {}

void CATrailer::SetPhysicsPriority(eVehiclePriority pri) {}

void CATrailer::SetRenderingPriority(eVehiclePriority pri) {}

void CATrailer::SetCollisionGroup(uint32 grp) {}

void CATrailer::SetCollisionLineCheckFlags(uint32 flags) {}

uint32 CATrailer::GetCollisionGroup() {}

uint32 CATrailer::GetCollisionLineCheckFlags() {}

void CATrailer::UseAIOverrideHandling(eCheatSettings cheat) {}

void CATrailer::UseRecordedVehiclePhysics(bool onoff) {}

void CATrailer::InvincibleTyres(bool onoff) {}

MAv4 CATrailer::GetPosition() {}

float CATrailer::movingObjectWidth() {}

float CATrailer::movingObjectLength() {}

float CATrailer::movingObjectHeight() {}

bool CATrailer::IncPhysicalChildren() {}

void CATrailer::DecPhysicalChildren() {}

cMutableCollisionShape* CATrailer::GetDefaultMutableCollisionShape() {}

void CATrailer::SwapCollisionShape(cMutableCollisionShape *pShape) {}

void CATrailer::ResetCollisionShape() {}

cMutableCollisionShape* CATrailer::GetCollisionShape() {}

eVehiclePriority CATrailer::GetPhysicsPriority() {}

eVehiclePriority CATrailer::GetRenderingPriority() {}

eVehiclePriority CATrailer::SFXRenderingPriority() {}

bool CATrailer::DissolveMulti(bool b) {}

PHmulti* CATrailer::GetMulti() {}

uint CATrailer::GetPhysicsObjects(PHbaseObj **list, uint maxreturn) {}

void CATrailer::SetOverrideIVehicle(CAutoPtr<IVehicle,int> piProxy) {}

bool CATrailer::GetBoundingBoxHack(MAv4 &hack) {
	uint128_t t1;
	uint128_t t2;
}

void CATrailer::TruckSendVehicleManipulationPacket(SVehicleManipulationPacket &pkt) {
	SVehicleManipulationPacket pkt2;
}

void CATrailer::TrailerVetManipulationPacket() {}

bool CATrailer::VehicleIsInsideTrailer(CAutoPtr<const IVehicle,int> piVehicle) {
	CATrailer *pToCopy;
	CATrailer *from;
	CATrailer *p;
	IVehicle *from;
	PHobject *pObjT;
	PHcollisionModel *pColT;
}

MAreal CATrailer::GetCargoBayDoorsOpenFraction() {}

MAreal CATrailer::GetSlidingDoorsOpenFraction() {}

void CATrailer::TruckContact() {}

bool CATrailer::CanHook() {}

bool CATrailer::Hooked() {}

void CATrailer::TrailerHookup(CAutoPtr<IVehicle,int> pTo) {
	PHobject *pObj;
	cVehicleProperties *pParams;
	sSimpleInstruction<eMsgDisallowMulti> msg;
	sPanelFlagInstruction<eMsgPanelNoLoose> msg2;
	sPanelFlagInstruction<eMsgPanelNoDetach> msg3;
	sDisappearPanelInstruction msg;
	MAv3 newMOI;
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
	uint128_t t1;
	uint128_t t2;
	CATrailer *pToCopy;
	CATrailer *from;
	CATrailer *p;
	IVehicle *from;
}

void CATrailer::TrailerUnHook() {
	PHobject *pObj;
	MAv3 trvel;
	cVehicleProperties *pParams;
	sSimpleInstruction<eMsgAllowMulti> msg;
	MAv3 dummy;
	MAreal result;
	sDisappearPanelInstruction msg;
	MAv3 newMOI;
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
	uint128_t t1;
	uint128_t t2;
	CATrailer *pToCopy;
	CATrailer *from;
	CATrailer *p;
	IVehicle *from;
}

PHobject* CATrailer::GetPhysicsObject() {}

MAv4 CATrailer::GetHookPos() {}

void CATrailer::SetCollisionModel() {}

void CreateInPlace_CATruck(void *pmemory) {}

void CreateInPlace_CATrailer(void *pmemory) {}

void CATruck::Initialise(CAutoPtr<IHandling,int> piHandling, CAutoPtr<const IVehicleSpecification,int> piSpecification) {}

void CATruck::Initialise(void *pData, CAutoPtr<IHandling,int> piHandling, CAutoPtr<const IVehicleSpecification,int> piSpecification) {}

void CATruck::SaveCreationDataInternal(void *ptr) {}

MAreal CATruck::GetHeading() {}

MAreal CATruck::GetSpeed() {}

MAv4 CATruck::GetVelocity() {}

MAreal CATruck::GetBoundingRadius() {}

MAreal CATruck::GetTopSpeed() {}

MAm4 CATruck::GetMatrix() {}

void CATruck::Step(uint i) {}

void CATruck::Draw(CAutoPtr<IViewport_Draw,int> piViewport) {}

void CATruck::SendVehicleMessage(IVehicleMessage &msg) {
	sVehicleMessage *this;
}

void CATrailer::Initialise(CAutoPtr<IHandling,int> piHandling, CAutoPtr<const IVehicleSpecification,int> piSpecification) {}

void CATrailer::Initialise(void *pData, CAutoPtr<IHandling,int> piHandling, CAutoPtr<const IVehicleSpecification,int> piSpecification) {}

void CATrailer::RegisterCallback(CAutoPtr<IHookupCallbackHandler,int> pHandler) {}

void CATrailer::UnregisterCallback() {}

void CATrailer::SaveCreationDataInternal(void *ptr) {}

MAreal CATrailer::GetHeading() {}

MAreal CATrailer::GetSpeed() {}

MAv4 CATrailer::GetVelocity() {}

MAreal CATrailer::GetBoundingRadius() {}

MAreal CATrailer::GetTopSpeed() {}

MAm4 CATrailer::GetMatrix() {}

void CATrailer::Step(uint i) {}

void CATrailer::SetCargoCrateTint(MAv4 &rgba) {}

void CATrailer::PostCollisionCallBack(PHbaseObj *object, PHbaseObj *collidedObject, PHcollisionFrameInfo *collisionFrameInfo, MAv3 *impulse) {}

void CATrailer::SendVehicleMessage(IVehicleMessage &msg) {
	sVehicleMessage *this;
}

creator_function_return_type hamster::CHamsterObjectCreator<CATruck, IVehicle>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<CATrailer, IVehicle>::Create() {}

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

MAreal IMovingObject::GetHeading() {
	MAv4 fHeadingVector;
}

MAreal IMovingObject::GetTopSpeed() {}

MAreal IMovingObject::GetBoundingRadius() {}

bool IVehicle::MakeStatic() {}

bool IVehicle::MakeDynamic() {}

bool IVehicle::MakeInfiniteMass() {}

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

MAreal IVehicle::QueryVehicleDamageInternal() {}

void _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Simulation_Specials_CATruck.cppVHaaaa() {}
