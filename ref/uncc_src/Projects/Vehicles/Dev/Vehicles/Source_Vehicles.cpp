// STATUS: NOT STARTED

#include "Source_Vehicles.h"

struct CTowTruck : IVehicle {
private:
	CAutoPtr<IVehicle,int> m_piVehicle;
	CAutoPtr<IVehicle,int> m_piPartner;
	sVehicleCallbackHandle m_CBHandle;
	PHobject *m_pBead[2];
	
public:
	CTowTruck& operator=();
	CTowTruck();
	CTowTruck();
	/* vtable[1] */ virtual CTowTruck(CTowTruck*, int, void);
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
	/* vtable[2] */ virtual void SendManipulationPacket(SVehicleManipulationPacket &pkt);
	/* vtable[3] */ virtual bool IsUnderForcedControls();
	/* vtable[4] */ virtual void ForceControls(bool onoff, SVehicleManipulationPacket *ppkt);
	/* vtable[5] */ virtual MAreal GetHornVolume();
	/* vtable[16] */ virtual void Step(uint i);
	/* vtable[17] */ virtual void PostPhysicsStep();
	/* vtable[18] */ virtual void Draw(CAutoPtr<IViewport_Draw,int> piVP);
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
};

struct sSimpleYesNoQuestion<eMsgCanYouBeTowed,false> : sVehicleMessage {
	bool ret;
};

struct SHamsterObject_OnHeap<CTowTruck,hamster::EFactoryType,EFactoryType_TowTruck,IVehicle> {
	SHamsterObject_OnHeap<CTowTruck,hamster::EFactoryType,EFactoryType_TowTruck,IVehicle>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CTowTruck,hamster::EFactoryType,EFactoryType_TowTruck,IVehicle>,hamster::SHamsterObject_InCage<CTowTruck,hamster::EFactoryType,EFactoryType_TowTruck,IVehicle,ECageType_End> > : SHamsterObject_OnHeap<CTowTruck,hamster::EFactoryType,EFactoryType_TowTruck,IVehicle> {
};

struct CHamsterObject<CTowTruck,hamster::EFactoryType,EFactoryType_TowTruck,IVehicle,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CTowTruck,hamster::EFactoryType,EFactoryType_TowTruck,IVehicle>,hamster::SHamsterObject_InCage<CTowTruck,hamster::EFactoryType,EFactoryType_TowTruck,IVehicle,ECageType_End> > {
};

struct CFactory<CTowTruck,EFactoryType_TowTruck,ECageType_End> : CHamsterObject<CTowTruck,hamster::EFactoryType,EFactoryType_TowTruck,IVehicle,ECageType_End> {
};

struct STankManipulationPacket {
	MAreal rotateturret;
	MAreal liftgun;
	bool fire;
	
	STankManipulationPacket& operator=();
	STankManipulationPacket();
	STankManipulationPacket();
	bool IsValid();
	bool operator==();
	bool operator!=();
};

enum eFancyParts {
	eTurret = 0,
	eGun = 1,
	eNumFancyParts = 2
};

struct CTank : IVehicle {
private:
	CAutoPtr<IVehicle,int> m_piVehicle;
	sVehicleCallbackHandle m_CBHandle;
	int m_DPIDs[2];
	int m_MPIDs[2];
	MAreal m_turretangle;
	MAreal m_gunangle;
	MAreal m_guncooldown;
	MAv4 m_LAPoffset;
	STankManipulationPacket m_lastpkt;
	
public:
	CTank& operator=();
	CTank();
	CTank();
	/* vtable[1] */ virtual CTank(CTank*, int, void);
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
	/* vtable[2] */ virtual void SendManipulationPacket(SVehicleManipulationPacket &pkt);
	/* vtable[3] */ virtual bool IsUnderForcedControls();
	/* vtable[4] */ virtual void ForceControls(bool onoff, SVehicleManipulationPacket *ppkt);
	/* vtable[5] */ virtual MAreal GetHornVolume();
	/* vtable[108] */ virtual void SendTankManipulationPacket(STankManipulationPacket &pkt);
	/* vtable[16] */ virtual void Step(uint i);
	/* vtable[17] */ virtual void PostPhysicsStep();
	/* vtable[18] */ virtual void Draw(CAutoPtr<IViewport_Draw,int> piVP);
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
	void CoreInitialise1(CAutoPtr<const IVehicleSpecification,int> piSpecification);
	void CoreInitialise2(CAutoPtr<const IVehicleSpecification,int> piSpecification);
	void UpdatePoweredJoints();
	float LimitSetPoint(float max, float min, float actualpos, float alloweddifference, float desiredpos);
	void UpdateSetPoint(eFancyParts part, float max, float min, float alloweddifference, float &desiredpos);
	void FireGun();
};

struct SHamsterObject_OnHeap<CTank,hamster::EFactoryType,EFactoryType_Tank,IVehicle> {
	SHamsterObject_OnHeap<CTank,hamster::EFactoryType,EFactoryType_Tank,IVehicle>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CTank,hamster::EFactoryType,EFactoryType_Tank,IVehicle>,hamster::SHamsterObject_InCage<CTank,hamster::EFactoryType,EFactoryType_Tank,IVehicle,ECageType_End> > : SHamsterObject_OnHeap<CTank,hamster::EFactoryType,EFactoryType_Tank,IVehicle> {
};

struct CHamsterObject<CTank,hamster::EFactoryType,EFactoryType_Tank,IVehicle,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CTank,hamster::EFactoryType,EFactoryType_Tank,IVehicle>,hamster::SHamsterObject_InCage<CTank,hamster::EFactoryType,EFactoryType_Tank,IVehicle,ECageType_End> > {
};

struct CFactory<CTank,EFactoryType_Tank,ECageType_End> : CHamsterObject<CTank,hamster::EFactoryType,EFactoryType_Tank,IVehicle,ECageType_End> {
};

struct CInputMap_Tank : IDefineInputMap {
private:
	CGetInput_Button m_getButton;
	CGetInput_Stick m_getStick;
	
public:
	CInputMap_Tank& operator=();
	CInputMap_Tank();
	CInputMap_Tank();
	/* vtable[1] */ virtual CInputMap_Tank(CInputMap_Tank*, int, void);
	/* vtable[2] */ virtual void DefineInputMap(CAutoPtr<IRegisterInputMap,int> piInputMap, GAMEPAD_ID ePadID);
};

struct SHamsterObject_InCage<CInputMap_Tank,hamster::EFactoryType,EFactoryType_InputMap_Tank,IDefineInputMap,ECageType_InputMaps> {
	SHamsterObject_InCage<CInputMap_Tank,hamster::EFactoryType,EFactoryType_InputMap_Tank,IDefineInputMap,ECageType_InputMaps>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CInputMap_Tank,hamster::EFactoryType,EFactoryType_InputMap_Tank,IDefineInputMap>,hamster::SHamsterObject_InCage<CInputMap_Tank,hamster::EFactoryType,EFactoryType_InputMap_Tank,IDefineInputMap,ECageType_InputMaps> > : SHamsterObject_InCage<CInputMap_Tank,hamster::EFactoryType,EFactoryType_InputMap_Tank,IDefineInputMap,ECageType_InputMaps> {
};

struct CHamsterObject<CInputMap_Tank,hamster::EFactoryType,EFactoryType_InputMap_Tank,IDefineInputMap,ECageType_InputMaps> : iif_c<false,hamster::SHamsterObject_OnHeap<CInputMap_Tank,hamster::EFactoryType,EFactoryType_InputMap_Tank,IDefineInputMap>,hamster::SHamsterObject_InCage<CInputMap_Tank,hamster::EFactoryType,EFactoryType_InputMap_Tank,IDefineInputMap,ECageType_InputMaps> > {
};

struct CFactory<CInputMap_Tank,EFactoryType_InputMap_Tank,ECageType_InputMaps> : CHamsterObject<CInputMap_Tank,hamster::EFactoryType,EFactoryType_InputMap_Tank,IDefineInputMap,ECageType_InputMaps> {
};

struct helper<NHamsterInput::CButtonWrapper<CInputModifier_Scale<RemappedInput> > *> {
	helper<NHamsterInput::CButtonWrapper<CInputModifier_Scale<RemappedInput> > *>& operator=();
	helper();
	helper();
	static CButtonWrapper<CInputModifier_Scale<RemappedInput> >* make(/* parameters unknown */);
	static yes f(/* parameters unknown */);
	static char f(/* parameters unknown */);
};

struct CButtonWrapper<CInputModifier_Scale<RemappedInput> > : IButtonInput {
private:
	CInputModifier_Scale<RemappedInput> m_input;
	
public:
	CButtonWrapper<CInputModifier_Scale<RemappedInput> >& operator=();
	CButtonWrapper();
	/* vtable[1] */ virtual CButtonWrapper(CButtonWrapper<CInputModifier_Scale<RemappedInput> >*, int, void);
	CButtonWrapper();
	/* vtable[4] */ virtual bool IsPressed();
	bool WasPressed();
	/* vtable[2] */ virtual float GetValue();
	/* vtable[3] */ virtual void Step();
	static void* operator new(/* parameters unknown */);
	static void operator delete(/* parameters unknown */);
};

struct helper<NHamsterInput::CStickWrapper<CInputModifier_AnalogueSteer<RemappedInput> > *> {
	helper<NHamsterInput::CStickWrapper<CInputModifier_AnalogueSteer<RemappedInput> > *>& operator=();
	helper();
	helper();
	static CStickWrapper<CInputModifier_AnalogueSteer<RemappedInput> >* make(/* parameters unknown */);
	static yes f(/* parameters unknown */);
	static char f(/* parameters unknown */);
};

struct CStickWrapper<CInputModifier_AnalogueSteer<RemappedInput> > : IStickInput {
private:
	CInputModifier_AnalogueSteer<RemappedInput> m_input;
	
public:
	CStickWrapper<CInputModifier_AnalogueSteer<RemappedInput> >& operator=();
	CStickWrapper();
	/* vtable[1] */ virtual CStickWrapper(CStickWrapper<CInputModifier_AnalogueSteer<RemappedInput> >*, int, void);
	CStickWrapper();
	/* vtable[2] */ virtual float GetValue();
	/* vtable[3] */ virtual void Step();
	static void* operator new(/* parameters unknown */);
	static void operator delete(/* parameters unknown */);
};

struct sLookupToVO3GarageOptions {
	eVPropID set1;
	eVPropID set2;
	eGarageOptionFlags GOF;
};

struct CTankBehaviour_InputMap : IVehicleBehaviour_InputMap {
private:
	CAutoPtr<IVehicleBehaviour_InputMap,int> m_piBase;
	CVehicleManipulator m_piVehicle;
	CAutoPtr<const IInputMap,int> m_piInputMap;
	bool m_fire;
	
public:
	CTankBehaviour_InputMap& operator=();
	CTankBehaviour_InputMap();
	CTankBehaviour_InputMap();
	/* vtable[1] */ virtual CTankBehaviour_InputMap(CTankBehaviour_InputMap*, int, void);
	/* vtable[3] */ virtual void Initialise(CVehicleManipulator piVehicle, CAutoPtr<const IInputMap,int> piInputMap);
	/* vtable[2] */ virtual void Step();
};

struct SHamsterObject_InCage<CTankBehaviour_InputMap,hamster::EFactoryType,EFactoryType_TankBehaviour_InputMap,IVehicleBehaviour_InputMap,ECageType_InputMaps> {
	SHamsterObject_InCage<CTankBehaviour_InputMap,hamster::EFactoryType,EFactoryType_TankBehaviour_InputMap,IVehicleBehaviour_InputMap,ECageType_InputMaps>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CTankBehaviour_InputMap,hamster::EFactoryType,EFactoryType_TankBehaviour_InputMap,IVehicleBehaviour_InputMap>,hamster::SHamsterObject_InCage<CTankBehaviour_InputMap,hamster::EFactoryType,EFactoryType_TankBehaviour_InputMap,IVehicleBehaviour_InputMap,ECageType_InputMaps> > : SHamsterObject_InCage<CTankBehaviour_InputMap,hamster::EFactoryType,EFactoryType_TankBehaviour_InputMap,IVehicleBehaviour_InputMap,ECageType_InputMaps> {
};

struct CHamsterObject<CTankBehaviour_InputMap,hamster::EFactoryType,EFactoryType_TankBehaviour_InputMap,IVehicleBehaviour_InputMap,ECageType_InputMaps> : iif_c<false,hamster::SHamsterObject_OnHeap<CTankBehaviour_InputMap,hamster::EFactoryType,EFactoryType_TankBehaviour_InputMap,IVehicleBehaviour_InputMap>,hamster::SHamsterObject_InCage<CTankBehaviour_InputMap,hamster::EFactoryType,EFactoryType_TankBehaviour_InputMap,IVehicleBehaviour_InputMap,ECageType_InputMaps> > {
};

struct CFactory<CTankBehaviour_InputMap,EFactoryType_TankBehaviour_InputMap,ECageType_InputMaps> : CHamsterObject<CTankBehaviour_InputMap,hamster::EFactoryType,EFactoryType_TankBehaviour_InputMap,IVehicleBehaviour_InputMap,ECageType_InputMaps> {
};

struct CVO3Module : IChunkDataModule {
private:
	void *m_pData;
	
public:
	CVO3Module& operator=();
	CVO3Module();
	/* vtable[6] */ virtual CVO3Module(CVO3Module*, int, void);
	CVO3Module();
	/* vtable[1] */ virtual void RegisterData(CFileChunker *pFileChunker, uint32 nChunk);
	/* vtable[2] */ virtual void RegisterData();
	/* vtable[3] */ virtual void UnRegisterData();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct SHamsterObject_OnHeap<CVO3Manager,hamster::ESingletonType,ESingletonType_VO3Manager,CVO3Manager> {
	SHamsterObject_OnHeap<CVO3Manager,hamster::ESingletonType,ESingletonType_VO3Manager,CVO3Manager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CVO3Manager,hamster::ESingletonType,ESingletonType_VO3Manager,CVO3Manager>,hamster::SHamsterObject_InCage<CVO3Manager,hamster::ESingletonType,ESingletonType_VO3Manager,CVO3Manager,ECageType_End> > : SHamsterObject_OnHeap<CVO3Manager,hamster::ESingletonType,ESingletonType_VO3Manager,CVO3Manager> {
};

struct CHamsterObject<CVO3Manager,hamster::ESingletonType,ESingletonType_VO3Manager,CVO3Manager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CVO3Manager,hamster::ESingletonType,ESingletonType_VO3Manager,CVO3Manager>,hamster::SHamsterObject_InCage<CVO3Manager,hamster::ESingletonType,ESingletonType_VO3Manager,CVO3Manager,ECageType_End> > {
};

struct CSingleton<CVO3Manager,ESingletonType_VO3Manager,ECageType_End> : CHamsterObject<CVO3Manager,hamster::ESingletonType,ESingletonType_VO3Manager,CVO3Manager,ECageType_End> {
};

struct SHamsterObject_OnHeap<CVO3Module,hamster::EFactoryType,EFactoryType_VO3Module,IChunkDataModule> {
	SHamsterObject_OnHeap<CVO3Module,hamster::EFactoryType,EFactoryType_VO3Module,IChunkDataModule>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CVO3Module,hamster::EFactoryType,EFactoryType_VO3Module,IChunkDataModule>,hamster::SHamsterObject_InCage<CVO3Module,hamster::EFactoryType,EFactoryType_VO3Module,IChunkDataModule,ECageType_End> > : SHamsterObject_OnHeap<CVO3Module,hamster::EFactoryType,EFactoryType_VO3Module,IChunkDataModule> {
};

struct CHamsterObject<CVO3Module,hamster::EFactoryType,EFactoryType_VO3Module,IChunkDataModule,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CVO3Module,hamster::EFactoryType,EFactoryType_VO3Module,IChunkDataModule>,hamster::SHamsterObject_InCage<CVO3Module,hamster::EFactoryType,EFactoryType_VO3Module,IChunkDataModule,ECageType_End> > {
};

struct CFactory<CVO3Module,EFactoryType_VO3Module,ECageType_End> : CHamsterObject<CVO3Module,hamster::EFactoryType,EFactoryType_VO3Module,IChunkDataModule,ECageType_End> {
};

struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

struct pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

struct CVSCTModule : IChunkDataModule {
private:
	void *m_pData;
	
public:
	CVSCTModule& operator=();
	CVSCTModule();
	/* vtable[6] */ virtual CVSCTModule(CVSCTModule*, int, void);
	CVSCTModule();
	/* vtable[1] */ virtual void RegisterData(CFileChunker *pFileChunker, uint32 nChunk);
	/* vtable[2] */ virtual void RegisterData();
	/* vtable[3] */ virtual void UnRegisterData();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct SHamsterObject_OnHeap<CVSCTManager,hamster::ESingletonType,ESingletonType_VSCTManager,CVSCTManager> {
	SHamsterObject_OnHeap<CVSCTManager,hamster::ESingletonType,ESingletonType_VSCTManager,CVSCTManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CVSCTManager,hamster::ESingletonType,ESingletonType_VSCTManager,CVSCTManager>,hamster::SHamsterObject_InCage<CVSCTManager,hamster::ESingletonType,ESingletonType_VSCTManager,CVSCTManager,ECageType_End> > : SHamsterObject_OnHeap<CVSCTManager,hamster::ESingletonType,ESingletonType_VSCTManager,CVSCTManager> {
};

struct CHamsterObject<CVSCTManager,hamster::ESingletonType,ESingletonType_VSCTManager,CVSCTManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CVSCTManager,hamster::ESingletonType,ESingletonType_VSCTManager,CVSCTManager>,hamster::SHamsterObject_InCage<CVSCTManager,hamster::ESingletonType,ESingletonType_VSCTManager,CVSCTManager,ECageType_End> > {
};

struct CSingleton<CVSCTManager,ESingletonType_VSCTManager,ECageType_End> : CHamsterObject<CVSCTManager,hamster::ESingletonType,ESingletonType_VSCTManager,CVSCTManager,ECageType_End> {
};

struct SHamsterObject_OnHeap<CVSCTModule,hamster::EFactoryType,EFactoryType_VSCTModule,IChunkDataModule> {
	SHamsterObject_OnHeap<CVSCTModule,hamster::EFactoryType,EFactoryType_VSCTModule,IChunkDataModule>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CVSCTModule,hamster::EFactoryType,EFactoryType_VSCTModule,IChunkDataModule>,hamster::SHamsterObject_InCage<CVSCTModule,hamster::EFactoryType,EFactoryType_VSCTModule,IChunkDataModule,ECageType_End> > : SHamsterObject_OnHeap<CVSCTModule,hamster::EFactoryType,EFactoryType_VSCTModule,IChunkDataModule> {
};

struct CHamsterObject<CVSCTModule,hamster::EFactoryType,EFactoryType_VSCTModule,IChunkDataModule,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CVSCTModule,hamster::EFactoryType,EFactoryType_VSCTModule,IChunkDataModule>,hamster::SHamsterObject_InCage<CVSCTModule,hamster::EFactoryType,EFactoryType_VSCTModule,IChunkDataModule,ECageType_End> > {
};

struct CFactory<CVSCTModule,EFactoryType_VSCTModule,ECageType_End> : CHamsterObject<CVSCTModule,hamster::EFactoryType,EFactoryType_VSCTModule,IChunkDataModule,ECageType_End> {
};

size_t sizeof_CTowTruck = 72;
float g_tank_control_sensitivity = 1.5f;
float TURRET_DELTA = 0.05f;
float GUN_DELTA = 0.05f;
float TURRET_POS_CONST = 20.f;
float GUN_POS_CONST = 20.f;
size_t sizeof_CTank = 128;
MAreal tank_pconst = 0.f;
MAreal tank_nconst = 0.f;

eVPropID KPPEtoVPID[10] = {
	/* [0] = */ eVProp_thrust_fwd,
	/* [1] = */ eVProp_thrust_rvs,
	/* [2] = */ eVProp_COGh,
	/* [3] = */ eVProp_TopSpeed,
	/* [4] = */ eVProp_EngineHeat,
	/* [5] = */ eVProp_EngineCool,
	/* [6] = */ eVProp_Flfriction,
	/* [7] = */ eVProp_Rlfriction,
	/* [8] = */ eVProp_Softness,
	/* [9] = */ eVProp_AggressiveBrakingPressure
};

eVPropID TMtoVPID[6] = {
	/* [0] = */ eVPropVersion,
	/* [1] = */ eVProp_sus_damp,
	/* [2] = */ eVProp_rideheight,
	/* [3] = */ eVProp_BrakingFactor,
	/* [4] = */ eVProp_Flfriction,
	/* [5] = */ eVProp_Rlfriction
};

float tunable_limits[6][3] = {
	/* [0] = */ {
		/* [0] = */ 0.8f,
		/* [1] = */ 1.2f,
		/* [2] = */ 1.f
	},
	/* [1] = */ {
		/* [0] = */ 0.8f,
		/* [1] = */ 1.2f,
		/* [2] = */ 1.f
	},
	/* [2] = */ {
		/* [0] = */ 0.8f,
		/* [1] = */ 1.2f,
		/* [2] = */ 1.f
	},
	/* [3] = */ {
		/* [0] = */ 1.f,
		/* [1] = */ 1.2f,
		/* [2] = */ 1.1f
	},
	/* [4] = */ {
		/* [0] = */ 0.8f,
		/* [1] = */ 1.2f,
		/* [2] = */ 1.1f
	},
	/* [5] = */ {
		/* [0] = */ 0.8f,
		/* [1] = */ 1.2f,
		/* [2] = */ 1.1f
	}
};

eTuningPart TMRequiredPart[6] = {
	/* [0] = */ eSprings,
	/* [1] = */ eDampers,
	/* [2] = */ eRideHeight,
	/* [3] = */ eBrakes,
	/* [4] = */ eFrontSpoiler,
	/* [5] = */ eRearSpoiler
};

sLookupToVO3GarageOptions PKPtoVO3[6] = {
	/* [0] = */ {
		/* .set1 = */ eVProp_PerformancePartsAvailable,
		/* .set2 = */ eVProp_PerformancePartsFitted,
		/* .GOF = */ eGOF_PerformanceSkirts
	},
	/* [1] = */ {
		/* .set1 = */ eVProp_PerformancePartsAvailable,
		/* .set2 = */ eVProp_PerformancePartsFitted,
		/* .GOF = */ eGOF_PerformanceEngine1
	},
	/* [2] = */ {
		/* .set1 = */ eVProp_PerformancePartsAvailable,
		/* .set2 = */ eVProp_PerformancePartsFitted,
		/* .GOF = */ eGOF_PerformanceEngine2
	},
	/* [3] = */ {
		/* .set1 = */ eVProp_PerformancePartsAvailable,
		/* .set2 = */ eVProp_PerformancePartsFitted,
		/* .GOF = */ eGOF_PerformanceEngine3
	},
	/* [4] = */ {
		/* .set1 = */ eVProp_MiscOptionsAvailable,
		/* .set2 = */ eVProp_MiscOptionsFitted,
		/* .GOF = */ eGOF_BullBar
	},
	/* [5] = */ {
		/* .set1 = */ eVProp_PerformancePartsAvailable,
		/* .set2 = */ eVProp_PerformancePartsFitted,
		/* .GOF = */ eGOF_PerformanceVentedBonnet
	}
};

sLookupToVO3GarageOptions TPtoVO3[6];
sLookupToVO3GarageOptions SPtoVO3[4];

float KPPEcoefficients[6][10] = {
	/* [0] = */ {
		/* [0] = */ 1.f,
		/* [1] = */ 1.f,
		/* [2] = */ 1.f,
		/* [3] = */ 1.f,
		/* [4] = */ 1.f,
		/* [5] = */ 1.f,
		/* [6] = */ 1.1f,
		/* [7] = */ 1.1f,
		/* [8] = */ 1.f,
		/* [9] = */ 1.f
	},
	/* [1] = */ {
		/* [0] = */ 1.1f,
		/* [1] = */ 1.f,
		/* [2] = */ 0.9f,
		/* [3] = */ 1.f,
		/* [4] = */ 1.4f,
		/* [5] = */ 0.743589759f,
		/* [6] = */ 1.f,
		/* [7] = */ 1.f,
		/* [8] = */ 1.f,
		/* [9] = */ 1.f
	},
	/* [2] = */ {
		/* [0] = */ 1.1f,
		/* [1] = */ 1.f,
		/* [2] = */ 0.9f,
		/* [3] = */ 1.f,
		/* [4] = */ 1.42857146f,
		/* [5] = */ 0.633333385f,
		/* [6] = */ 1.f,
		/* [7] = */ 1.f,
		/* [8] = */ 1.f,
		/* [9] = */ 1.f
	},
	/* [3] = */ {
		/* [0] = */ 1.05f,
		/* [1] = */ 1.f,
		/* [2] = */ 0.95f,
		/* [3] = */ 1.f,
		/* [4] = */ 1.2f,
		/* [5] = */ 0.650000036f,
		/* [6] = */ 1.f,
		/* [7] = */ 1.f,
		/* [8] = */ 1.f,
		/* [9] = */ 1.f
	},
	/* [4] = */ {
		/* [0] = */ 1.f,
		/* [1] = */ 1.f,
		/* [2] = */ 1.f,
		/* [3] = */ 1.f,
		/* [4] = */ 1.f,
		/* [5] = */ 1.f,
		/* [6] = */ 1.f,
		/* [7] = */ 1.f,
		/* [8] = */ 0.8f,
		/* [9] = */ 1.f
	},
	/* [5] = */ {
		/* [0] = */ 1.f,
		/* [1] = */ 1.f,
		/* [2] = */ 1.f,
		/* [3] = */ 1.f,
		/* [4] = */ 1.4f,
		/* [5] = */ 0.897435904f,
		/* [6] = */ 1.f,
		/* [7] = */ 1.f,
		/* [8] = */ 1.f,
		/* [9] = */ 1.f
	}
};

typed_node<NHamsterInput::CAllocation> _Q32rit9singleton1ZQ213NHamsterInput11CAllocation63create_node__Q22rit9singleton1ZQ213NHamsterInput11CAllocation.0$t = {
	/* .node = */ {
		/* .del = */ NULL,
		/* .next = */ NULL
	},
	/* .type = */ {
		/* .x = */ {
			/* [0] = */ {
				/* .a = */ 0
			},
			/* [1] = */ {
				/* .a = */ 0
			},
			/* [2] = */ {
				/* .a = */ 0
			},
			/* [3] = */ {
				/* .a = */ 0
			},
			/* [4] = */ {
				/* .a = */ 0
			},
			/* [5] = */ {
				/* .a = */ 0
			},
			/* [6] = */ {
				/* .a = */ 0
			},
			/* [7] = */ {
				/* .a = */ 0
			},
			/* [8] = */ {
				/* .a = */ 0
			},
			/* [9] = */ {
				/* .a = */ 0
			},
			/* [10] = */ {
				/* .a = */ 0
			},
			/* [11] = */ {
				/* .a = */ 0
			},
			/* [12] = */ {
				/* .a = */ 0
			},
			/* [13] = */ {
				/* .a = */ 0
			},
			/* [14] = */ {
				/* .a = */ 0
			},
			/* [15] = */ {
				/* .a = */ 0
			},
			/* [16] = */ {
				/* .a = */ 0
			},
			/* [17] = */ {
				/* .a = */ 0
			},
			/* [18] = */ {
				/* .a = */ 0
			},
			/* [19] = */ {
				/* .a = */ 0
			},
			/* [20] = */ {
				/* .a = */ 0
			},
			/* [21] = */ {
				/* .a = */ 0
			},
			/* [22] = */ {
				/* .a = */ 0
			},
			/* [23] = */ {
				/* .a = */ 0
			},
			/* [24] = */ {
				/* .a = */ 0
			},
			/* [25] = */ {
				/* .a = */ 0
			},
			/* [26] = */ {
				/* .a = */ 0
			},
			/* [27] = */ {
				/* .a = */ 0
			},
			/* [28] = */ {
				/* .a = */ 0
			},
			/* [29] = */ {
				/* .a = */ 0
			},
			/* [30] = */ {
				/* .a = */ 0
			},
			/* [31] = */ {
				/* .a = */ 0
			},
			/* [32] = */ {
				/* .a = */ 0
			},
			/* [33] = */ {
				/* .a = */ 0
			},
			/* [34] = */ {
				/* .a = */ 0
			},
			/* [35] = */ {
				/* .a = */ 0
			},
			/* [36] = */ {
				/* .a = */ 0
			},
			/* [37] = */ {
				/* .a = */ 0
			},
			/* [38] = */ {
				/* .a = */ 0
			},
			/* [39] = */ {
				/* .a = */ 0
			},
			/* [40] = */ {
				/* .a = */ 0
			},
			/* [41] = */ {
				/* .a = */ 0
			},
			/* [42] = */ {
				/* .a = */ 0
			},
			/* [43] = */ {
				/* .a = */ 0
			},
			/* [44] = */ {
				/* .a = */ 0
			},
			/* [45] = */ {
				/* .a = */ 0
			},
			/* [46] = */ {
				/* .a = */ 0
			},
			/* [47] = */ {
				/* .a = */ 0
			},
			/* [48] = */ {
				/* .a = */ 0
			},
			/* [49] = */ {
				/* .a = */ 0
			},
			/* [50] = */ {
				/* .a = */ 0
			},
			/* [51] = */ {
				/* .a = */ 0
			},
			/* [52] = */ {
				/* .a = */ 0
			},
			/* [53] = */ {
				/* .a = */ 0
			},
			/* [54] = */ {
				/* .a = */ 0
			},
			/* [55] = */ {
				/* .a = */ 0
			},
			/* [56] = */ {
				/* .a = */ 0
			},
			/* [57] = */ {
				/* .a = */ 0
			},
			/* [58] = */ {
				/* .a = */ 0
			},
			/* [59] = */ {
				/* .a = */ 0
			},
			/* [60] = */ {
				/* .a = */ 0
			},
			/* [61] = */ {
				/* .a = */ 0
			},
			/* [62] = */ {
				/* .a = */ 0
			},
			/* [63] = */ {
				/* .a = */ 0
			},
			/* [64] = */ {
				/* .a = */ 0
			},
			/* [65] = */ {
				/* .a = */ 0
			},
			/* [66] = */ {
				/* .a = */ 0
			},
			/* [67] = */ {
				/* .a = */ 0
			},
			/* [68] = */ {
				/* .a = */ 0
			},
			/* [69] = */ {
				/* .a = */ 0
			},
			/* [70] = */ {
				/* .a = */ 0
			},
			/* [71] = */ {
				/* .a = */ 0
			},
			/* [72] = */ {
				/* .a = */ 0
			},
			/* [73] = */ {
				/* .a = */ 0
			},
			/* [74] = */ {
				/* .a = */ 0
			},
			/* [75] = */ {
				/* .a = */ 0
			},
			/* [76] = */ {
				/* .a = */ 0
			},
			/* [77] = */ {
				/* .a = */ 0
			},
			/* [78] = */ {
				/* .a = */ 0
			},
			/* [79] = */ {
				/* .a = */ 0
			},
			/* [80] = */ {
				/* .a = */ 0
			},
			/* [81] = */ {
				/* .a = */ 0
			},
			/* [82] = */ {
				/* .a = */ 0
			},
			/* [83] = */ {
				/* .a = */ 0
			},
			/* [84] = */ {
				/* .a = */ 0
			},
			/* [85] = */ {
				/* .a = */ 0
			},
			/* [86] = */ {
				/* .a = */ 0
			},
			/* [87] = */ {
				/* .a = */ 0
			},
			/* [88] = */ {
				/* .a = */ 0
			},
			/* [89] = */ {
				/* .a = */ 0
			},
			/* [90] = */ {
				/* .a = */ 0
			},
			/* [91] = */ {
				/* .a = */ 0
			},
			/* [92] = */ {
				/* .a = */ 0
			},
			/* [93] = */ {
				/* .a = */ 0
			},
			/* [94] = */ {
				/* .a = */ 0
			},
			/* [95] = */ {
				/* .a = */ 0
			},
			/* [96] = */ {
				/* .a = */ 0
			},
			/* [97] = */ {
				/* .a = */ 0
			},
			/* [98] = */ {
				/* .a = */ 0
			},
			/* [99] = */ {
				/* .a = */ 0
			},
			/* [100] = */ {
				/* .a = */ 0
			},
			/* [101] = */ {
				/* .a = */ 0
			},
			/* [102] = */ {
				/* .a = */ 0
			},
			/* [103] = */ {
				/* .a = */ 0
			},
			/* [104] = */ {
				/* .a = */ 0
			},
			/* [105] = */ {
				/* .a = */ 0
			},
			/* [106] = */ {
				/* .a = */ 0
			},
			/* [107] = */ {
				/* .a = */ 0
			},
			/* [108] = */ {
				/* .a = */ 0
			},
			/* [109] = */ {
				/* .a = */ 0
			},
			/* [110] = */ {
				/* .a = */ 0
			},
			/* [111] = */ {
				/* .a = */ 0
			},
			/* [112] = */ {
				/* .a = */ 0
			},
			/* [113] = */ {
				/* .a = */ 0
			},
			/* [114] = */ {
				/* .a = */ 0
			},
			/* [115] = */ {
				/* .a = */ 0
			},
			/* [116] = */ {
				/* .a = */ 0
			},
			/* [117] = */ {
				/* .a = */ 0
			},
			/* [118] = */ {
				/* .a = */ 0
			},
			/* [119] = */ {
				/* .a = */ 0
			},
			/* [120] = */ {
				/* .a = */ 0
			},
			/* [121] = */ {
				/* .a = */ 0
			},
			/* [122] = */ {
				/* .a = */ 0
			},
			/* [123] = */ {
				/* .a = */ 0
			},
			/* [124] = */ {
				/* .a = */ 0
			},
			/* [125] = */ {
				/* .a = */ 0
			},
			/* [126] = */ {
				/* .a = */ 0
			},
			/* [127] = */ {
				/* .a = */ 0
			},
			/* [128] = */ {
				/* .a = */ 0
			},
			/* [129] = */ {
				/* .a = */ 0
			},
			/* [130] = */ {
				/* .a = */ 0
			},
			/* [131] = */ {
				/* .a = */ 0
			},
			/* [132] = */ {
				/* .a = */ 0
			},
			/* [133] = */ {
				/* .a = */ 0
			},
			/* [134] = */ {
				/* .a = */ 0
			},
			/* [135] = */ {
				/* .a = */ 0
			},
			/* [136] = */ {
				/* .a = */ 0
			},
			/* [137] = */ {
				/* .a = */ 0
			},
			/* [138] = */ {
				/* .a = */ 0
			},
			/* [139] = */ {
				/* .a = */ 0
			},
			/* [140] = */ {
				/* .a = */ 0
			},
			/* [141] = */ {
				/* .a = */ 0
			},
			/* [142] = */ {
				/* .a = */ 0
			},
			/* [143] = */ {
				/* .a = */ 0
			},
			/* [144] = */ {
				/* .a = */ 0
			},
			/* [145] = */ {
				/* .a = */ 0
			},
			/* [146] = */ {
				/* .a = */ 0
			},
			/* [147] = */ {
				/* .a = */ 0
			},
			/* [148] = */ {
				/* .a = */ 0
			},
			/* [149] = */ {
				/* .a = */ 0
			},
			/* [150] = */ {
				/* .a = */ 0
			},
			/* [151] = */ {
				/* .a = */ 0
			},
			/* [152] = */ {
				/* .a = */ 0
			},
			/* [153] = */ {
				/* .a = */ 0
			},
			/* [154] = */ {
				/* .a = */ 0
			},
			/* [155] = */ {
				/* .a = */ 0
			},
			/* [156] = */ {
				/* .a = */ 0
			},
			/* [157] = */ {
				/* .a = */ 0
			},
			/* [158] = */ {
				/* .a = */ 0
			},
			/* [159] = */ {
				/* .a = */ 0
			},
			/* [160] = */ {
				/* .a = */ 0
			},
			/* [161] = */ {
				/* .a = */ 0
			},
			/* [162] = */ {
				/* .a = */ 0
			},
			/* [163] = */ {
				/* .a = */ 0
			},
			/* [164] = */ {
				/* .a = */ 0
			},
			/* [165] = */ {
				/* .a = */ 0
			},
			/* [166] = */ {
				/* .a = */ 0
			},
			/* [167] = */ {
				/* .a = */ 0
			},
			/* [168] = */ {
				/* .a = */ 0
			},
			/* [169] = */ {
				/* .a = */ 0
			},
			/* [170] = */ {
				/* .a = */ 0
			},
			/* [171] = */ {
				/* .a = */ 0
			},
			/* [172] = */ {
				/* .a = */ 0
			},
			/* [173] = */ {
				/* .a = */ 0
			},
			/* [174] = */ {
				/* .a = */ 0
			},
			/* [175] = */ {
				/* .a = */ 0
			},
			/* [176] = */ {
				/* .a = */ 0
			},
			/* [177] = */ {
				/* .a = */ 0
			},
			/* [178] = */ {
				/* .a = */ 0
			},
			/* [179] = */ {
				/* .a = */ 0
			},
			/* [180] = */ {
				/* .a = */ 0
			},
			/* [181] = */ {
				/* .a = */ 0
			},
			/* [182] = */ {
				/* .a = */ 0
			},
			/* [183] = */ {
				/* .a = */ 0
			},
			/* [184] = */ {
				/* .a = */ 0
			},
			/* [185] = */ {
				/* .a = */ 0
			},
			/* [186] = */ {
				/* .a = */ 0
			},
			/* [187] = */ {
				/* .a = */ 0
			},
			/* [188] = */ {
				/* .a = */ 0
			},
			/* [189] = */ {
				/* .a = */ 0
			},
			/* [190] = */ {
				/* .a = */ 0
			},
			/* [191] = */ {
				/* .a = */ 0
			},
			/* [192] = */ {
				/* .a = */ 0
			},
			/* [193] = */ {
				/* .a = */ 0
			},
			/* [194] = */ {
				/* .a = */ 0
			},
			/* [195] = */ {
				/* .a = */ 0
			},
			/* [196] = */ {
				/* .a = */ 0
			},
			/* [197] = */ {
				/* .a = */ 0
			},
			/* [198] = */ {
				/* .a = */ 0
			},
			/* [199] = */ {
				/* .a = */ 0
			},
			/* [200] = */ {
				/* .a = */ 0
			},
			/* [201] = */ {
				/* .a = */ 0
			},
			/* [202] = */ {
				/* .a = */ 0
			},
			/* [203] = */ {
				/* .a = */ 0
			},
			/* [204] = */ {
				/* .a = */ 0
			},
			/* [205] = */ {
				/* .a = */ 0
			},
			/* [206] = */ {
				/* .a = */ 0
			},
			/* [207] = */ {
				/* .a = */ 0
			},
			/* [208] = */ {
				/* .a = */ 0
			},
			/* [209] = */ {
				/* .a = */ 0
			},
			/* [210] = */ {
				/* .a = */ 0
			},
			/* [211] = */ {
				/* .a = */ 0
			},
			/* [212] = */ {
				/* .a = */ 0
			},
			/* [213] = */ {
				/* .a = */ 0
			},
			/* [214] = */ {
				/* .a = */ 0
			},
			/* [215] = */ {
				/* .a = */ 0
			},
			/* [216] = */ {
				/* .a = */ 0
			},
			/* [217] = */ {
				/* .a = */ 0
			},
			/* [218] = */ {
				/* .a = */ 0
			},
			/* [219] = */ {
				/* .a = */ 0
			},
			/* [220] = */ {
				/* .a = */ 0
			},
			/* [221] = */ {
				/* .a = */ 0
			},
			/* [222] = */ {
				/* .a = */ 0
			},
			/* [223] = */ {
				/* .a = */ 0
			},
			/* [224] = */ {
				/* .a = */ 0
			},
			/* [225] = */ {
				/* .a = */ 0
			},
			/* [226] = */ {
				/* .a = */ 0
			},
			/* [227] = */ {
				/* .a = */ 0
			},
			/* [228] = */ {
				/* .a = */ 0
			},
			/* [229] = */ {
				/* .a = */ 0
			},
			/* [230] = */ {
				/* .a = */ 0
			},
			/* [231] = */ {
				/* .a = */ 0
			},
			/* [232] = */ {
				/* .a = */ 0
			},
			/* [233] = */ {
				/* .a = */ 0
			},
			/* [234] = */ {
				/* .a = */ 0
			},
			/* [235] = */ {
				/* .a = */ 0
			},
			/* [236] = */ {
				/* .a = */ 0
			},
			/* [237] = */ {
				/* .a = */ 0
			},
			/* [238] = */ {
				/* .a = */ 0
			},
			/* [239] = */ {
				/* .a = */ 0
			},
			/* [240] = */ {
				/* .a = */ 0
			},
			/* [241] = */ {
				/* .a = */ 0
			},
			/* [242] = */ {
				/* .a = */ 0
			},
			/* [243] = */ {
				/* .a = */ 0
			},
			/* [244] = */ {
				/* .a = */ 0
			},
			/* [245] = */ {
				/* .a = */ 0
			},
			/* [246] = */ {
				/* .a = */ 0
			},
			/* [247] = */ {
				/* .a = */ 0
			},
			/* [248] = */ {
				/* .a = */ 0
			},
			/* [249] = */ {
				/* .a = */ 0
			},
			/* [250] = */ {
				/* .a = */ 0
			},
			/* [251] = */ {
				/* .a = */ 0
			},
			/* [252] = */ {
				/* .a = */ 0
			},
			/* [253] = */ {
				/* .a = */ 0
			},
			/* [254] = */ {
				/* .a = */ 0
			},
			/* [255] = */ {
				/* .a = */ 0
			},
			/* [256] = */ {
				/* .a = */ 0
			},
			/* [257] = */ {
				/* .a = */ 0
			},
			/* [258] = */ {
				/* .a = */ 0
			},
			/* [259] = */ {
				/* .a = */ 0
			},
			/* [260] = */ {
				/* .a = */ 0
			},
			/* [261] = */ {
				/* .a = */ 0
			},
			/* [262] = */ {
				/* .a = */ 0
			},
			/* [263] = */ {
				/* .a = */ 0
			},
			/* [264] = */ {
				/* .a = */ 0
			},
			/* [265] = */ {
				/* .a = */ 0
			},
			/* [266] = */ {
				/* .a = */ 0
			},
			/* [267] = */ {
				/* .a = */ 0
			},
			/* [268] = */ {
				/* .a = */ 0
			},
			/* [269] = */ {
				/* .a = */ 0
			},
			/* [270] = */ {
				/* .a = */ 0
			},
			/* [271] = */ {
				/* .a = */ 0
			},
			/* [272] = */ {
				/* .a = */ 0
			},
			/* [273] = */ {
				/* .a = */ 0
			},
			/* [274] = */ {
				/* .a = */ 0
			},
			/* [275] = */ {
				/* .a = */ 0
			},
			/* [276] = */ {
				/* .a = */ 0
			},
			/* [277] = */ {
				/* .a = */ 0
			},
			/* [278] = */ {
				/* .a = */ 0
			},
			/* [279] = */ {
				/* .a = */ 0
			},
			/* [280] = */ {
				/* .a = */ 0
			},
			/* [281] = */ {
				/* .a = */ 0
			},
			/* [282] = */ {
				/* .a = */ 0
			},
			/* [283] = */ {
				/* .a = */ 0
			},
			/* [284] = */ {
				/* .a = */ 0
			},
			/* [285] = */ {
				/* .a = */ 0
			},
			/* [286] = */ {
				/* .a = */ 0
			},
			/* [287] = */ {
				/* .a = */ 0
			},
			/* [288] = */ {
				/* .a = */ 0
			},
			/* [289] = */ {
				/* .a = */ 0
			},
			/* [290] = */ {
				/* .a = */ 0
			},
			/* [291] = */ {
				/* .a = */ 0
			},
			/* [292] = */ {
				/* .a = */ 0
			},
			/* [293] = */ {
				/* .a = */ 0
			},
			/* [294] = */ {
				/* .a = */ 0
			},
			/* [295] = */ {
				/* .a = */ 0
			},
			/* [296] = */ {
				/* .a = */ 0
			},
			/* [297] = */ {
				/* .a = */ 0
			},
			/* [298] = */ {
				/* .a = */ 0
			},
			/* [299] = */ {
				/* .a = */ 0
			},
			/* [300] = */ {
				/* .a = */ 0
			},
			/* [301] = */ {
				/* .a = */ 0
			},
			/* [302] = */ {
				/* .a = */ 0
			},
			/* [303] = */ {
				/* .a = */ 0
			},
			/* [304] = */ {
				/* .a = */ 0
			},
			/* [305] = */ {
				/* .a = */ 0
			},
			/* [306] = */ {
				/* .a = */ 0
			},
			/* [307] = */ {
				/* .a = */ 0
			},
			/* [308] = */ {
				/* .a = */ 0
			},
			/* [309] = */ {
				/* .a = */ 0
			},
			/* [310] = */ {
				/* .a = */ 0
			},
			/* [311] = */ {
				/* .a = */ 0
			},
			/* [312] = */ {
				/* .a = */ 0
			},
			/* [313] = */ {
				/* .a = */ 0
			},
			/* [314] = */ {
				/* .a = */ 0
			},
			/* [315] = */ {
				/* .a = */ 0
			},
			/* [316] = */ {
				/* .a = */ 0
			},
			/* [317] = */ {
				/* .a = */ 0
			},
			/* [318] = */ {
				/* .a = */ 0
			},
			/* [319] = */ {
				/* .a = */ 0
			},
			/* [320] = */ {
				/* .a = */ 0
			},
			/* [321] = */ {
				/* .a = */ 0
			},
			/* [322] = */ {
				/* .a = */ 0
			},
			/* [323] = */ {
				/* .a = */ 0
			},
			/* [324] = */ {
				/* .a = */ 0
			},
			/* [325] = */ {
				/* .a = */ 0
			},
			/* [326] = */ {
				/* .a = */ 0
			},
			/* [327] = */ {
				/* .a = */ 0
			},
			/* [328] = */ {
				/* .a = */ 0
			},
			/* [329] = */ {
				/* .a = */ 0
			},
			/* [330] = */ {
				/* .a = */ 0
			},
			/* [331] = */ {
				/* .a = */ 0
			},
			/* [332] = */ {
				/* .a = */ 0
			},
			/* [333] = */ {
				/* .a = */ 0
			},
			/* [334] = */ {
				/* .a = */ 0
			},
			/* [335] = */ {
				/* .a = */ 0
			},
			/* [336] = */ {
				/* .a = */ 0
			},
			/* [337] = */ {
				/* .a = */ 0
			},
			/* [338] = */ {
				/* .a = */ 0
			},
			/* [339] = */ {
				/* .a = */ 0
			},
			/* [340] = */ {
				/* .a = */ 0
			},
			/* [341] = */ {
				/* .a = */ 0
			},
			/* [342] = */ {
				/* .a = */ 0
			},
			/* [343] = */ {
				/* .a = */ 0
			},
			/* [344] = */ {
				/* .a = */ 0
			},
			/* [345] = */ {
				/* .a = */ 0
			},
			/* [346] = */ {
				/* .a = */ 0
			},
			/* [347] = */ {
				/* .a = */ 0
			},
			/* [348] = */ {
				/* .a = */ 0
			},
			/* [349] = */ {
				/* .a = */ 0
			},
			/* [350] = */ {
				/* .a = */ 0
			},
			/* [351] = */ {
				/* .a = */ 0
			},
			/* [352] = */ {
				/* .a = */ 0
			},
			/* [353] = */ {
				/* .a = */ 0
			},
			/* [354] = */ {
				/* .a = */ 0
			},
			/* [355] = */ {
				/* .a = */ 0
			},
			/* [356] = */ {
				/* .a = */ 0
			},
			/* [357] = */ {
				/* .a = */ 0
			},
			/* [358] = */ {
				/* .a = */ 0
			},
			/* [359] = */ {
				/* .a = */ 0
			},
			/* [360] = */ {
				/* .a = */ 0
			},
			/* [361] = */ {
				/* .a = */ 0
			},
			/* [362] = */ {
				/* .a = */ 0
			},
			/* [363] = */ {
				/* .a = */ 0
			},
			/* [364] = */ {
				/* .a = */ 0
			},
			/* [365] = */ {
				/* .a = */ 0
			},
			/* [366] = */ {
				/* .a = */ 0
			},
			/* [367] = */ {
				/* .a = */ 0
			},
			/* [368] = */ {
				/* .a = */ 0
			},
			/* [369] = */ {
				/* .a = */ 0
			},
			/* [370] = */ {
				/* .a = */ 0
			},
			/* [371] = */ {
				/* .a = */ 0
			},
			/* [372] = */ {
				/* .a = */ 0
			},
			/* [373] = */ {
				/* .a = */ 0
			},
			/* [374] = */ {
				/* .a = */ 0
			},
			/* [375] = */ {
				/* .a = */ 0
			},
			/* [376] = */ {
				/* .a = */ 0
			},
			/* [377] = */ {
				/* .a = */ 0
			},
			/* [378] = */ {
				/* .a = */ 0
			},
			/* [379] = */ {
				/* .a = */ 0
			},
			/* [380] = */ {
				/* .a = */ 0
			},
			/* [381] = */ {
				/* .a = */ 0
			},
			/* [382] = */ {
				/* .a = */ 0
			},
			/* [383] = */ {
				/* .a = */ 0
			},
			/* [384] = */ {
				/* .a = */ 0
			},
			/* [385] = */ {
				/* .a = */ 0
			},
			/* [386] = */ {
				/* .a = */ 0
			},
			/* [387] = */ {
				/* .a = */ 0
			},
			/* [388] = */ {
				/* .a = */ 0
			},
			/* [389] = */ {
				/* .a = */ 0
			},
			/* [390] = */ {
				/* .a = */ 0
			},
			/* [391] = */ {
				/* .a = */ 0
			},
			/* [392] = */ {
				/* .a = */ 0
			},
			/* [393] = */ {
				/* .a = */ 0
			},
			/* [394] = */ {
				/* .a = */ 0
			},
			/* [395] = */ {
				/* .a = */ 0
			},
			/* [396] = */ {
				/* .a = */ 0
			},
			/* [397] = */ {
				/* .a = */ 0
			},
			/* [398] = */ {
				/* .a = */ 0
			},
			/* [399] = */ {
				/* .a = */ 0
			},
			/* [400] = */ {
				/* .a = */ 0
			},
			/* [401] = */ {
				/* .a = */ 0
			},
			/* [402] = */ {
				/* .a = */ 0
			},
			/* [403] = */ {
				/* .a = */ 0
			},
			/* [404] = */ {
				/* .a = */ 0
			},
			/* [405] = */ {
				/* .a = */ 0
			},
			/* [406] = */ {
				/* .a = */ 0
			},
			/* [407] = */ {
				/* .a = */ 0
			},
			/* [408] = */ {
				/* .a = */ 0
			},
			/* [409] = */ {
				/* .a = */ 0
			},
			/* [410] = */ {
				/* .a = */ 0
			},
			/* [411] = */ {
				/* .a = */ 0
			},
			/* [412] = */ {
				/* .a = */ 0
			},
			/* [413] = */ {
				/* .a = */ 0
			},
			/* [414] = */ {
				/* .a = */ 0
			},
			/* [415] = */ {
				/* .a = */ 0
			},
			/* [416] = */ {
				/* .a = */ 0
			},
			/* [417] = */ {
				/* .a = */ 0
			},
			/* [418] = */ {
				/* .a = */ 0
			},
			/* [419] = */ {
				/* .a = */ 0
			},
			/* [420] = */ {
				/* .a = */ 0
			},
			/* [421] = */ {
				/* .a = */ 0
			},
			/* [422] = */ {
				/* .a = */ 0
			},
			/* [423] = */ {
				/* .a = */ 0
			},
			/* [424] = */ {
				/* .a = */ 0
			},
			/* [425] = */ {
				/* .a = */ 0
			},
			/* [426] = */ {
				/* .a = */ 0
			},
			/* [427] = */ {
				/* .a = */ 0
			},
			/* [428] = */ {
				/* .a = */ 0
			},
			/* [429] = */ {
				/* .a = */ 0
			},
			/* [430] = */ {
				/* .a = */ 0
			},
			/* [431] = */ {
				/* .a = */ 0
			},
			/* [432] = */ {
				/* .a = */ 0
			},
			/* [433] = */ {
				/* .a = */ 0
			},
			/* [434] = */ {
				/* .a = */ 0
			},
			/* [435] = */ {
				/* .a = */ 0
			},
			/* [436] = */ {
				/* .a = */ 0
			},
			/* [437] = */ {
				/* .a = */ 0
			},
			/* [438] = */ {
				/* .a = */ 0
			},
			/* [439] = */ {
				/* .a = */ 0
			},
			/* [440] = */ {
				/* .a = */ 0
			},
			/* [441] = */ {
				/* .a = */ 0
			},
			/* [442] = */ {
				/* .a = */ 0
			},
			/* [443] = */ {
				/* .a = */ 0
			},
			/* [444] = */ {
				/* .a = */ 0
			},
			/* [445] = */ {
				/* .a = */ 0
			},
			/* [446] = */ {
				/* .a = */ 0
			},
			/* [447] = */ {
				/* .a = */ 0
			},
			/* [448] = */ {
				/* .a = */ 0
			},
			/* [449] = */ {
				/* .a = */ 0
			},
			/* [450] = */ {
				/* .a = */ 0
			},
			/* [451] = */ {
				/* .a = */ 0
			},
			/* [452] = */ {
				/* .a = */ 0
			},
			/* [453] = */ {
				/* .a = */ 0
			},
			/* [454] = */ {
				/* .a = */ 0
			},
			/* [455] = */ {
				/* .a = */ 0
			},
			/* [456] = */ {
				/* .a = */ 0
			},
			/* [457] = */ {
				/* .a = */ 0
			},
			/* [458] = */ {
				/* .a = */ 0
			},
			/* [459] = */ {
				/* .a = */ 0
			},
			/* [460] = */ {
				/* .a = */ 0
			},
			/* [461] = */ {
				/* .a = */ 0
			},
			/* [462] = */ {
				/* .a = */ 0
			},
			/* [463] = */ {
				/* .a = */ 0
			},
			/* [464] = */ {
				/* .a = */ 0
			},
			/* [465] = */ {
				/* .a = */ 0
			},
			/* [466] = */ {
				/* .a = */ 0
			},
			/* [467] = */ {
				/* .a = */ 0
			},
			/* [468] = */ {
				/* .a = */ 0
			},
			/* [469] = */ {
				/* .a = */ 0
			},
			/* [470] = */ {
				/* .a = */ 0
			},
			/* [471] = */ {
				/* .a = */ 0
			},
			/* [472] = */ {
				/* .a = */ 0
			},
			/* [473] = */ {
				/* .a = */ 0
			},
			/* [474] = */ {
				/* .a = */ 0
			},
			/* [475] = */ {
				/* .a = */ 0
			},
			/* [476] = */ {
				/* .a = */ 0
			},
			/* [477] = */ {
				/* .a = */ 0
			},
			/* [478] = */ {
				/* .a = */ 0
			},
			/* [479] = */ {
				/* .a = */ 0
			},
			/* [480] = */ {
				/* .a = */ 0
			},
			/* [481] = */ {
				/* .a = */ 0
			},
			/* [482] = */ {
				/* .a = */ 0
			},
			/* [483] = */ {
				/* .a = */ 0
			},
			/* [484] = */ {
				/* .a = */ 0
			},
			/* [485] = */ {
				/* .a = */ 0
			},
			/* [486] = */ {
				/* .a = */ 0
			},
			/* [487] = */ {
				/* .a = */ 0
			},
			/* [488] = */ {
				/* .a = */ 0
			},
			/* [489] = */ {
				/* .a = */ 0
			},
			/* [490] = */ {
				/* .a = */ 0
			},
			/* [491] = */ {
				/* .a = */ 0
			},
			/* [492] = */ {
				/* .a = */ 0
			},
			/* [493] = */ {
				/* .a = */ 0
			},
			/* [494] = */ {
				/* .a = */ 0
			},
			/* [495] = */ {
				/* .a = */ 0
			},
			/* [496] = */ {
				/* .a = */ 0
			},
			/* [497] = */ {
				/* .a = */ 0
			},
			/* [498] = */ {
				/* .a = */ 0
			},
			/* [499] = */ {
				/* .a = */ 0
			},
			/* [500] = */ {
				/* .a = */ 0
			},
			/* [501] = */ {
				/* .a = */ 0
			},
			/* [502] = */ {
				/* .a = */ 0
			},
			/* [503] = */ {
				/* .a = */ 0
			},
			/* [504] = */ {
				/* .a = */ 0
			},
			/* [505] = */ {
				/* .a = */ 0
			},
			/* [506] = */ {
				/* .a = */ 0
			},
			/* [507] = */ {
				/* .a = */ 0
			},
			/* [508] = */ {
				/* .a = */ 0
			},
			/* [509] = */ {
				/* .a = */ 0
			},
			/* [510] = */ {
				/* .a = */ 0
			},
			/* [511] = */ {
				/* .a = */ 0
			},
			/* [512] = */ {
				/* .a = */ 0
			},
			/* [513] = */ {
				/* .a = */ 0
			},
			/* [514] = */ {
				/* .a = */ 0
			},
			/* [515] = */ {
				/* .a = */ 0
			},
			/* [516] = */ {
				/* .a = */ 0
			},
			/* [517] = */ {
				/* .a = */ 0
			},
			/* [518] = */ {
				/* .a = */ 0
			},
			/* [519] = */ {
				/* .a = */ 0
			},
			/* [520] = */ {
				/* .a = */ 0
			},
			/* [521] = */ {
				/* .a = */ 0
			},
			/* [522] = */ {
				/* .a = */ 0
			},
			/* [523] = */ {
				/* .a = */ 0
			},
			/* [524] = */ {
				/* .a = */ 0
			},
			/* [525] = */ {
				/* .a = */ 0
			},
			/* [526] = */ {
				/* .a = */ 0
			},
			/* [527] = */ {
				/* .a = */ 0
			},
			/* [528] = */ {
				/* .a = */ 0
			},
			/* [529] = */ {
				/* .a = */ 0
			},
			/* [530] = */ {
				/* .a = */ 0
			},
			/* [531] = */ {
				/* .a = */ 0
			},
			/* [532] = */ {
				/* .a = */ 0
			},
			/* [533] = */ {
				/* .a = */ 0
			},
			/* [534] = */ {
				/* .a = */ 0
			},
			/* [535] = */ {
				/* .a = */ 0
			},
			/* [536] = */ {
				/* .a = */ 0
			},
			/* [537] = */ {
				/* .a = */ 0
			},
			/* [538] = */ {
				/* .a = */ 0
			},
			/* [539] = */ {
				/* .a = */ 0
			},
			/* [540] = */ {
				/* .a = */ 0
			},
			/* [541] = */ {
				/* .a = */ 0
			},
			/* [542] = */ {
				/* .a = */ 0
			},
			/* [543] = */ {
				/* .a = */ 0
			},
			/* [544] = */ {
				/* .a = */ 0
			},
			/* [545] = */ {
				/* .a = */ 0
			},
			/* [546] = */ {
				/* .a = */ 0
			},
			/* [547] = */ {
				/* .a = */ 0
			},
			/* [548] = */ {
				/* .a = */ 0
			},
			/* [549] = */ {
				/* .a = */ 0
			},
			/* [550] = */ {
				/* .a = */ 0
			},
			/* [551] = */ {
				/* .a = */ 0
			},
			/* [552] = */ {
				/* .a = */ 0
			},
			/* [553] = */ {
				/* .a = */ 0
			},
			/* [554] = */ {
				/* .a = */ 0
			},
			/* [555] = */ {
				/* .a = */ 0
			},
			/* [556] = */ {
				/* .a = */ 0
			},
			/* [557] = */ {
				/* .a = */ 0
			},
			/* [558] = */ {
				/* .a = */ 0
			},
			/* [559] = */ {
				/* .a = */ 0
			},
			/* [560] = */ {
				/* .a = */ 0
			},
			/* [561] = */ {
				/* .a = */ 0
			},
			/* [562] = */ {
				/* .a = */ 0
			},
			/* [563] = */ {
				/* .a = */ 0
			},
			/* [564] = */ {
				/* .a = */ 0
			},
			/* [565] = */ {
				/* .a = */ 0
			},
			/* [566] = */ {
				/* .a = */ 0
			},
			/* [567] = */ {
				/* .a = */ 0
			},
			/* [568] = */ {
				/* .a = */ 0
			},
			/* [569] = */ {
				/* .a = */ 0
			},
			/* [570] = */ {
				/* .a = */ 0
			},
			/* [571] = */ {
				/* .a = */ 0
			},
			/* [572] = */ {
				/* .a = */ 0
			},
			/* [573] = */ {
				/* .a = */ 0
			},
			/* [574] = */ {
				/* .a = */ 0
			},
			/* [575] = */ {
				/* .a = */ 0
			},
			/* [576] = */ {
				/* .a = */ 0
			},
			/* [577] = */ {
				/* .a = */ 0
			},
			/* [578] = */ {
				/* .a = */ 0
			},
			/* [579] = */ {
				/* .a = */ 0
			},
			/* [580] = */ {
				/* .a = */ 0
			},
			/* [581] = */ {
				/* .a = */ 0
			},
			/* [582] = */ {
				/* .a = */ 0
			},
			/* [583] = */ {
				/* .a = */ 0
			},
			/* [584] = */ {
				/* .a = */ 0
			},
			/* [585] = */ {
				/* .a = */ 0
			},
			/* [586] = */ {
				/* .a = */ 0
			},
			/* [587] = */ {
				/* .a = */ 0
			},
			/* [588] = */ {
				/* .a = */ 0
			},
			/* [589] = */ {
				/* .a = */ 0
			},
			/* [590] = */ {
				/* .a = */ 0
			},
			/* [591] = */ {
				/* .a = */ 0
			},
			/* [592] = */ {
				/* .a = */ 0
			},
			/* [593] = */ {
				/* .a = */ 0
			},
			/* [594] = */ {
				/* .a = */ 0
			},
			/* [595] = */ {
				/* .a = */ 0
			},
			/* [596] = */ {
				/* .a = */ 0
			},
			/* [597] = */ {
				/* .a = */ 0
			},
			/* [598] = */ {
				/* .a = */ 0
			},
			/* [599] = */ {
				/* .a = */ 0
			},
			/* [600] = */ {
				/* .a = */ 0
			},
			/* [601] = */ {
				/* .a = */ 0
			},
			/* [602] = */ {
				/* .a = */ 0
			},
			/* [603] = */ {
				/* .a = */ 0
			},
			/* [604] = */ {
				/* .a = */ 0
			},
			/* [605] = */ {
				/* .a = */ 0
			},
			/* [606] = */ {
				/* .a = */ 0
			},
			/* [607] = */ {
				/* .a = */ 0
			},
			/* [608] = */ {
				/* .a = */ 0
			},
			/* [609] = */ {
				/* .a = */ 0
			},
			/* [610] = */ {
				/* .a = */ 0
			},
			/* [611] = */ {
				/* .a = */ 0
			},
			/* [612] = */ {
				/* .a = */ 0
			},
			/* [613] = */ {
				/* .a = */ 0
			},
			/* [614] = */ {
				/* .a = */ 0
			},
			/* [615] = */ {
				/* .a = */ 0
			},
			/* [616] = */ {
				/* .a = */ 0
			},
			/* [617] = */ {
				/* .a = */ 0
			},
			/* [618] = */ {
				/* .a = */ 0
			},
			/* [619] = */ {
				/* .a = */ 0
			},
			/* [620] = */ {
				/* .a = */ 0
			},
			/* [621] = */ {
				/* .a = */ 0
			},
			/* [622] = */ {
				/* .a = */ 0
			},
			/* [623] = */ {
				/* .a = */ 0
			},
			/* [624] = */ {
				/* .a = */ 0
			},
			/* [625] = */ {
				/* .a = */ 0
			},
			/* [626] = */ {
				/* .a = */ 0
			},
			/* [627] = */ {
				/* .a = */ 0
			},
			/* [628] = */ {
				/* .a = */ 0
			},
			/* [629] = */ {
				/* .a = */ 0
			},
			/* [630] = */ {
				/* .a = */ 0
			},
			/* [631] = */ {
				/* .a = */ 0
			},
			/* [632] = */ {
				/* .a = */ 0
			},
			/* [633] = */ {
				/* .a = */ 0
			},
			/* [634] = */ {
				/* .a = */ 0
			},
			/* [635] = */ {
				/* .a = */ 0
			},
			/* [636] = */ {
				/* .a = */ 0
			},
			/* [637] = */ {
				/* .a = */ 0
			},
			/* [638] = */ {
				/* .a = */ 0
			},
			/* [639] = */ {
				/* .a = */ 0
			},
			/* [640] = */ {
				/* .a = */ 0
			},
			/* [641] = */ {
				/* .a = */ 0
			},
			/* [642] = */ {
				/* .a = */ 0
			},
			/* [643] = */ {
				/* .a = */ 0
			},
			/* [644] = */ {
				/* .a = */ 0
			},
			/* [645] = */ {
				/* .a = */ 0
			},
			/* [646] = */ {
				/* .a = */ 0
			},
			/* [647] = */ {
				/* .a = */ 0
			},
			/* [648] = */ {
				/* .a = */ 0
			},
			/* [649] = */ {
				/* .a = */ 0
			},
			/* [650] = */ {
				/* .a = */ 0
			},
			/* [651] = */ {
				/* .a = */ 0
			},
			/* [652] = */ {
				/* .a = */ 0
			},
			/* [653] = */ {
				/* .a = */ 0
			},
			/* [654] = */ {
				/* .a = */ 0
			},
			/* [655] = */ {
				/* .a = */ 0
			},
			/* [656] = */ {
				/* .a = */ 0
			},
			/* [657] = */ {
				/* .a = */ 0
			},
			/* [658] = */ {
				/* .a = */ 0
			},
			/* [659] = */ {
				/* .a = */ 0
			},
			/* [660] = */ {
				/* .a = */ 0
			},
			/* [661] = */ {
				/* .a = */ 0
			},
			/* [662] = */ {
				/* .a = */ 0
			},
			/* [663] = */ {
				/* .a = */ 0
			},
			/* [664] = */ {
				/* .a = */ 0
			},
			/* [665] = */ {
				/* .a = */ 0
			},
			/* [666] = */ {
				/* .a = */ 0
			},
			/* [667] = */ {
				/* .a = */ 0
			},
			/* [668] = */ {
				/* .a = */ 0
			},
			/* [669] = */ {
				/* .a = */ 0
			},
			/* [670] = */ {
				/* .a = */ 0
			},
			/* [671] = */ {
				/* .a = */ 0
			},
			/* [672] = */ {
				/* .a = */ 0
			},
			/* [673] = */ {
				/* .a = */ 0
			},
			/* [674] = */ {
				/* .a = */ 0
			},
			/* [675] = */ {
				/* .a = */ 0
			},
			/* [676] = */ {
				/* .a = */ 0
			},
			/* [677] = */ {
				/* .a = */ 0
			},
			/* [678] = */ {
				/* .a = */ 0
			},
			/* [679] = */ {
				/* .a = */ 0
			},
			/* [680] = */ {
				/* .a = */ 0
			},
			/* [681] = */ {
				/* .a = */ 0
			},
			/* [682] = */ {
				/* .a = */ 0
			},
			/* [683] = */ {
				/* .a = */ 0
			},
			/* [684] = */ {
				/* .a = */ 0
			},
			/* [685] = */ {
				/* .a = */ 0
			},
			/* [686] = */ {
				/* .a = */ 0
			},
			/* [687] = */ {
				/* .a = */ 0
			},
			/* [688] = */ {
				/* .a = */ 0
			},
			/* [689] = */ {
				/* .a = */ 0
			},
			/* [690] = */ {
				/* .a = */ 0
			},
			/* [691] = */ {
				/* .a = */ 0
			},
			/* [692] = */ {
				/* .a = */ 0
			},
			/* [693] = */ {
				/* .a = */ 0
			},
			/* [694] = */ {
				/* .a = */ 0
			},
			/* [695] = */ {
				/* .a = */ 0
			},
			/* [696] = */ {
				/* .a = */ 0
			},
			/* [697] = */ {
				/* .a = */ 0
			},
			/* [698] = */ {
				/* .a = */ 0
			},
			/* [699] = */ {
				/* .a = */ 0
			},
			/* [700] = */ {
				/* .a = */ 0
			},
			/* [701] = */ {
				/* .a = */ 0
			},
			/* [702] = */ {
				/* .a = */ 0
			},
			/* [703] = */ {
				/* .a = */ 0
			},
			/* [704] = */ {
				/* .a = */ 0
			},
			/* [705] = */ {
				/* .a = */ 0
			},
			/* [706] = */ {
				/* .a = */ 0
			},
			/* [707] = */ {
				/* .a = */ 0
			},
			/* [708] = */ {
				/* .a = */ 0
			},
			/* [709] = */ {
				/* .a = */ 0
			},
			/* [710] = */ {
				/* .a = */ 0
			},
			/* [711] = */ {
				/* .a = */ 0
			},
			/* [712] = */ {
				/* .a = */ 0
			},
			/* [713] = */ {
				/* .a = */ 0
			},
			/* [714] = */ {
				/* .a = */ 0
			},
			/* [715] = */ {
				/* .a = */ 0
			},
			/* [716] = */ {
				/* .a = */ 0
			},
			/* [717] = */ {
				/* .a = */ 0
			},
			/* [718] = */ {
				/* .a = */ 0
			},
			/* [719] = */ {
				/* .a = */ 0
			},
			/* [720] = */ {
				/* .a = */ 0
			},
			/* [721] = */ {
				/* .a = */ 0
			},
			/* [722] = */ {
				/* .a = */ 0
			},
			/* [723] = */ {
				/* .a = */ 0
			},
			/* [724] = */ {
				/* .a = */ 0
			},
			/* [725] = */ {
				/* .a = */ 0
			},
			/* [726] = */ {
				/* .a = */ 0
			},
			/* [727] = */ {
				/* .a = */ 0
			},
			/* [728] = */ {
				/* .a = */ 0
			},
			/* [729] = */ {
				/* .a = */ 0
			},
			/* [730] = */ {
				/* .a = */ 0
			},
			/* [731] = */ {
				/* .a = */ 0
			},
			/* [732] = */ {
				/* .a = */ 0
			},
			/* [733] = */ {
				/* .a = */ 0
			},
			/* [734] = */ {
				/* .a = */ 0
			},
			/* [735] = */ {
				/* .a = */ 0
			},
			/* [736] = */ {
				/* .a = */ 0
			},
			/* [737] = */ {
				/* .a = */ 0
			},
			/* [738] = */ {
				/* .a = */ 0
			},
			/* [739] = */ {
				/* .a = */ 0
			},
			/* [740] = */ {
				/* .a = */ 0
			},
			/* [741] = */ {
				/* .a = */ 0
			},
			/* [742] = */ {
				/* .a = */ 0
			},
			/* [743] = */ {
				/* .a = */ 0
			},
			/* [744] = */ {
				/* .a = */ 0
			},
			/* [745] = */ {
				/* .a = */ 0
			},
			/* [746] = */ {
				/* .a = */ 0
			},
			/* [747] = */ {
				/* .a = */ 0
			},
			/* [748] = */ {
				/* .a = */ 0
			},
			/* [749] = */ {
				/* .a = */ 0
			},
			/* [750] = */ {
				/* .a = */ 0
			},
			/* [751] = */ {
				/* .a = */ 0
			},
			/* [752] = */ {
				/* .a = */ 0
			},
			/* [753] = */ {
				/* .a = */ 0
			},
			/* [754] = */ {
				/* .a = */ 0
			},
			/* [755] = */ {
				/* .a = */ 0
			},
			/* [756] = */ {
				/* .a = */ 0
			},
			/* [757] = */ {
				/* .a = */ 0
			},
			/* [758] = */ {
				/* .a = */ 0
			},
			/* [759] = */ {
				/* .a = */ 0
			},
			/* [760] = */ {
				/* .a = */ 0
			},
			/* [761] = */ {
				/* .a = */ 0
			},
			/* [762] = */ {
				/* .a = */ 0
			},
			/* [763] = */ {
				/* .a = */ 0
			},
			/* [764] = */ {
				/* .a = */ 0
			},
			/* [765] = */ {
				/* .a = */ 0
			},
			/* [766] = */ {
				/* .a = */ 0
			},
			/* [767] = */ {
				/* .a = */ 0
			},
			/* [768] = */ {
				/* .a = */ 0
			},
			/* [769] = */ {
				/* .a = */ 0
			},
			/* [770] = */ {
				/* .a = */ 0
			},
			/* [771] = */ {
				/* .a = */ 0
			},
			/* [772] = */ {
				/* .a = */ 0
			},
			/* [773] = */ {
				/* .a = */ 0
			},
			/* [774] = */ {
				/* .a = */ 0
			},
			/* [775] = */ {
				/* .a = */ 0
			},
			/* [776] = */ {
				/* .a = */ 0
			},
			/* [777] = */ {
				/* .a = */ 0
			},
			/* [778] = */ {
				/* .a = */ 0
			},
			/* [779] = */ {
				/* .a = */ 0
			},
			/* [780] = */ {
				/* .a = */ 0
			},
			/* [781] = */ {
				/* .a = */ 0
			},
			/* [782] = */ {
				/* .a = */ 0
			},
			/* [783] = */ {
				/* .a = */ 0
			},
			/* [784] = */ {
				/* .a = */ 0
			},
			/* [785] = */ {
				/* .a = */ 0
			},
			/* [786] = */ {
				/* .a = */ 0
			},
			/* [787] = */ {
				/* .a = */ 0
			},
			/* [788] = */ {
				/* .a = */ 0
			},
			/* [789] = */ {
				/* .a = */ 0
			},
			/* [790] = */ {
				/* .a = */ 0
			},
			/* [791] = */ {
				/* .a = */ 0
			},
			/* [792] = */ {
				/* .a = */ 0
			},
			/* [793] = */ {
				/* .a = */ 0
			},
			/* [794] = */ {
				/* .a = */ 0
			},
			/* [795] = */ {
				/* .a = */ 0
			},
			/* [796] = */ {
				/* .a = */ 0
			},
			/* [797] = */ {
				/* .a = */ 0
			},
			/* [798] = */ {
				/* .a = */ 0
			},
			/* [799] = */ {
				/* .a = */ 0
			},
			/* [800] = */ {
				/* .a = */ 0
			},
			/* [801] = */ {
				/* .a = */ 0
			},
			/* [802] = */ {
				/* .a = */ 0
			},
			/* [803] = */ {
				/* .a = */ 0
			},
			/* [804] = */ {
				/* .a = */ 0
			},
			/* [805] = */ {
				/* .a = */ 0
			},
			/* [806] = */ {
				/* .a = */ 0
			},
			/* [807] = */ {
				/* .a = */ 0
			},
			/* [808] = */ {
				/* .a = */ 0
			},
			/* [809] = */ {
				/* .a = */ 0
			},
			/* [810] = */ {
				/* .a = */ 0
			},
			/* [811] = */ {
				/* .a = */ 0
			},
			/* [812] = */ {
				/* .a = */ 0
			},
			/* [813] = */ {
				/* .a = */ 0
			},
			/* [814] = */ {
				/* .a = */ 0
			},
			/* [815] = */ {
				/* .a = */ 0
			},
			/* [816] = */ {
				/* .a = */ 0
			},
			/* [817] = */ {
				/* .a = */ 0
			},
			/* [818] = */ {
				/* .a = */ 0
			},
			/* [819] = */ {
				/* .a = */ 0
			},
			/* [820] = */ {
				/* .a = */ 0
			},
			/* [821] = */ {
				/* .a = */ 0
			},
			/* [822] = */ {
				/* .a = */ 0
			},
			/* [823] = */ {
				/* .a = */ 0
			},
			/* [824] = */ {
				/* .a = */ 0
			},
			/* [825] = */ {
				/* .a = */ 0
			},
			/* [826] = */ {
				/* .a = */ 0
			},
			/* [827] = */ {
				/* .a = */ 0
			},
			/* [828] = */ {
				/* .a = */ 0
			},
			/* [829] = */ {
				/* .a = */ 0
			},
			/* [830] = */ {
				/* .a = */ 0
			},
			/* [831] = */ {
				/* .a = */ 0
			},
			/* [832] = */ {
				/* .a = */ 0
			},
			/* [833] = */ {
				/* .a = */ 0
			},
			/* [834] = */ {
				/* .a = */ 0
			},
			/* [835] = */ {
				/* .a = */ 0
			},
			/* [836] = */ {
				/* .a = */ 0
			},
			/* [837] = */ {
				/* .a = */ 0
			},
			/* [838] = */ {
				/* .a = */ 0
			},
			/* [839] = */ {
				/* .a = */ 0
			},
			/* [840] = */ {
				/* .a = */ 0
			},
			/* [841] = */ {
				/* .a = */ 0
			},
			/* [842] = */ {
				/* .a = */ 0
			},
			/* [843] = */ {
				/* .a = */ 0
			},
			/* [844] = */ {
				/* .a = */ 0
			},
			/* [845] = */ {
				/* .a = */ 0
			},
			/* [846] = */ {
				/* .a = */ 0
			},
			/* [847] = */ {
				/* .a = */ 0
			},
			/* [848] = */ {
				/* .a = */ 0
			},
			/* [849] = */ {
				/* .a = */ 0
			},
			/* [850] = */ {
				/* .a = */ 0
			},
			/* [851] = */ {
				/* .a = */ 0
			},
			/* [852] = */ {
				/* .a = */ 0
			},
			/* [853] = */ {
				/* .a = */ 0
			},
			/* [854] = */ {
				/* .a = */ 0
			},
			/* [855] = */ {
				/* .a = */ 0
			},
			/* [856] = */ {
				/* .a = */ 0
			},
			/* [857] = */ {
				/* .a = */ 0
			},
			/* [858] = */ {
				/* .a = */ 0
			},
			/* [859] = */ {
				/* .a = */ 0
			},
			/* [860] = */ {
				/* .a = */ 0
			},
			/* [861] = */ {
				/* .a = */ 0
			},
			/* [862] = */ {
				/* .a = */ 0
			},
			/* [863] = */ {
				/* .a = */ 0
			},
			/* [864] = */ {
				/* .a = */ 0
			},
			/* [865] = */ {
				/* .a = */ 0
			},
			/* [866] = */ {
				/* .a = */ 0
			},
			/* [867] = */ {
				/* .a = */ 0
			},
			/* [868] = */ {
				/* .a = */ 0
			},
			/* [869] = */ {
				/* .a = */ 0
			},
			/* [870] = */ {
				/* .a = */ 0
			},
			/* [871] = */ {
				/* .a = */ 0
			},
			/* [872] = */ {
				/* .a = */ 0
			},
			/* [873] = */ {
				/* .a = */ 0
			},
			/* [874] = */ {
				/* .a = */ 0
			},
			/* [875] = */ {
				/* .a = */ 0
			},
			/* [876] = */ {
				/* .a = */ 0
			},
			/* [877] = */ {
				/* .a = */ 0
			},
			/* [878] = */ {
				/* .a = */ 0
			},
			/* [879] = */ {
				/* .a = */ 0
			},
			/* [880] = */ {
				/* .a = */ 0
			},
			/* [881] = */ {
				/* .a = */ 0
			},
			/* [882] = */ {
				/* .a = */ 0
			},
			/* [883] = */ {
				/* .a = */ 0
			},
			/* [884] = */ {
				/* .a = */ 0
			},
			/* [885] = */ {
				/* .a = */ 0
			},
			/* [886] = */ {
				/* .a = */ 0
			},
			/* [887] = */ {
				/* .a = */ 0
			},
			/* [888] = */ {
				/* .a = */ 0
			},
			/* [889] = */ {
				/* .a = */ 0
			},
			/* [890] = */ {
				/* .a = */ 0
			},
			/* [891] = */ {
				/* .a = */ 0
			},
			/* [892] = */ {
				/* .a = */ 0
			},
			/* [893] = */ {
				/* .a = */ 0
			},
			/* [894] = */ {
				/* .a = */ 0
			},
			/* [895] = */ {
				/* .a = */ 0
			},
			/* [896] = */ {
				/* .a = */ 0
			},
			/* [897] = */ {
				/* .a = */ 0
			},
			/* [898] = */ {
				/* .a = */ 0
			},
			/* [899] = */ {
				/* .a = */ 0
			},
			/* [900] = */ {
				/* .a = */ 0
			},
			/* [901] = */ {
				/* .a = */ 0
			},
			/* [902] = */ {
				/* .a = */ 0
			},
			/* [903] = */ {
				/* .a = */ 0
			},
			/* [904] = */ {
				/* .a = */ 0
			},
			/* [905] = */ {
				/* .a = */ 0
			},
			/* [906] = */ {
				/* .a = */ 0
			},
			/* [907] = */ {
				/* .a = */ 0
			},
			/* [908] = */ {
				/* .a = */ 0
			},
			/* [909] = */ {
				/* .a = */ 0
			},
			/* [910] = */ {
				/* .a = */ 0
			},
			/* [911] = */ {
				/* .a = */ 0
			},
			/* [912] = */ {
				/* .a = */ 0
			},
			/* [913] = */ {
				/* .a = */ 0
			},
			/* [914] = */ {
				/* .a = */ 0
			},
			/* [915] = */ {
				/* .a = */ 0
			},
			/* [916] = */ {
				/* .a = */ 0
			},
			/* [917] = */ {
				/* .a = */ 0
			},
			/* [918] = */ {
				/* .a = */ 0
			},
			/* [919] = */ {
				/* .a = */ 0
			},
			/* [920] = */ {
				/* .a = */ 0
			},
			/* [921] = */ {
				/* .a = */ 0
			},
			/* [922] = */ {
				/* .a = */ 0
			},
			/* [923] = */ {
				/* .a = */ 0
			},
			/* [924] = */ {
				/* .a = */ 0
			},
			/* [925] = */ {
				/* .a = */ 0
			},
			/* [926] = */ {
				/* .a = */ 0
			},
			/* [927] = */ {
				/* .a = */ 0
			},
			/* [928] = */ {
				/* .a = */ 0
			},
			/* [929] = */ {
				/* .a = */ 0
			},
			/* [930] = */ {
				/* .a = */ 0
			},
			/* [931] = */ {
				/* .a = */ 0
			},
			/* [932] = */ {
				/* .a = */ 0
			},
			/* [933] = */ {
				/* .a = */ 0
			},
			/* [934] = */ {
				/* .a = */ 0
			},
			/* [935] = */ {
				/* .a = */ 0
			},
			/* [936] = */ {
				/* .a = */ 0
			},
			/* [937] = */ {
				/* .a = */ 0
			},
			/* [938] = */ {
				/* .a = */ 0
			},
			/* [939] = */ {
				/* .a = */ 0
			},
			/* [940] = */ {
				/* .a = */ 0
			},
			/* [941] = */ {
				/* .a = */ 0
			},
			/* [942] = */ {
				/* .a = */ 0
			},
			/* [943] = */ {
				/* .a = */ 0
			},
			/* [944] = */ {
				/* .a = */ 0
			},
			/* [945] = */ {
				/* .a = */ 0
			},
			/* [946] = */ {
				/* .a = */ 0
			},
			/* [947] = */ {
				/* .a = */ 0
			},
			/* [948] = */ {
				/* .a = */ 0
			},
			/* [949] = */ {
				/* .a = */ 0
			},
			/* [950] = */ {
				/* .a = */ 0
			},
			/* [951] = */ {
				/* .a = */ 0
			},
			/* [952] = */ {
				/* .a = */ 0
			},
			/* [953] = */ {
				/* .a = */ 0
			},
			/* [954] = */ {
				/* .a = */ 0
			},
			/* [955] = */ {
				/* .a = */ 0
			},
			/* [956] = */ {
				/* .a = */ 0
			},
			/* [957] = */ {
				/* .a = */ 0
			},
			/* [958] = */ {
				/* .a = */ 0
			},
			/* [959] = */ {
				/* .a = */ 0
			},
			/* [960] = */ {
				/* .a = */ 0
			},
			/* [961] = */ {
				/* .a = */ 0
			},
			/* [962] = */ {
				/* .a = */ 0
			},
			/* [963] = */ {
				/* .a = */ 0
			},
			/* [964] = */ {
				/* .a = */ 0
			},
			/* [965] = */ {
				/* .a = */ 0
			},
			/* [966] = */ {
				/* .a = */ 0
			},
			/* [967] = */ {
				/* .a = */ 0
			},
			/* [968] = */ {
				/* .a = */ 0
			},
			/* [969] = */ {
				/* .a = */ 0
			},
			/* [970] = */ {
				/* .a = */ 0
			},
			/* [971] = */ {
				/* .a = */ 0
			},
			/* [972] = */ {
				/* .a = */ 0
			},
			/* [973] = */ {
				/* .a = */ 0
			},
			/* [974] = */ {
				/* .a = */ 0
			},
			/* [975] = */ {
				/* .a = */ 0
			},
			/* [976] = */ {
				/* .a = */ 0
			},
			/* [977] = */ {
				/* .a = */ 0
			},
			/* [978] = */ {
				/* .a = */ 0
			},
			/* [979] = */ {
				/* .a = */ 0
			},
			/* [980] = */ {
				/* .a = */ 0
			},
			/* [981] = */ {
				/* .a = */ 0
			},
			/* [982] = */ {
				/* .a = */ 0
			},
			/* [983] = */ {
				/* .a = */ 0
			},
			/* [984] = */ {
				/* .a = */ 0
			},
			/* [985] = */ {
				/* .a = */ 0
			},
			/* [986] = */ {
				/* .a = */ 0
			},
			/* [987] = */ {
				/* .a = */ 0
			},
			/* [988] = */ {
				/* .a = */ 0
			},
			/* [989] = */ {
				/* .a = */ 0
			},
			/* [990] = */ {
				/* .a = */ 0
			},
			/* [991] = */ {
				/* .a = */ 0
			},
			/* [992] = */ {
				/* .a = */ 0
			},
			/* [993] = */ {
				/* .a = */ 0
			},
			/* [994] = */ {
				/* .a = */ 0
			},
			/* [995] = */ {
				/* .a = */ 0
			},
			/* [996] = */ {
				/* .a = */ 0
			},
			/* [997] = */ {
				/* .a = */ 0
			},
			/* [998] = */ {
				/* .a = */ 0
			},
			/* [999] = */ {
				/* .a = */ 0
			},
			/* [1000] = */ {
				/* .a = */ 0
			},
			/* [1001] = */ {
				/* .a = */ 0
			},
			/* [1002] = */ {
				/* .a = */ 0
			},
			/* [1003] = */ {
				/* .a = */ 0
			},
			/* [1004] = */ {
				/* .a = */ 0
			},
			/* [1005] = */ {
				/* .a = */ 0
			},
			/* [1006] = */ {
				/* .a = */ 0
			},
			/* [1007] = */ {
				/* .a = */ 0
			},
			/* [1008] = */ {
				/* .a = */ 0
			},
			/* [1009] = */ {
				/* .a = */ 0
			},
			/* [1010] = */ {
				/* .a = */ 0
			},
			/* [1011] = */ {
				/* .a = */ 0
			},
			/* [1012] = */ {
				/* .a = */ 0
			},
			/* [1013] = */ {
				/* .a = */ 0
			},
			/* [1014] = */ {
				/* .a = */ 0
			},
			/* [1015] = */ {
				/* .a = */ 0
			},
			/* [1016] = */ {
				/* .a = */ 0
			},
			/* [1017] = */ {
				/* .a = */ 0
			},
			/* [1018] = */ {
				/* .a = */ 0
			},
			/* [1019] = */ {
				/* .a = */ 0
			},
			/* [1020] = */ {
				/* .a = */ 0
			},
			/* [1021] = */ {
				/* .a = */ 0
			},
			/* [1022] = */ {
				/* .a = */ 0
			},
			/* [1023] = */ {
				/* .a = */ 0
			},
			/* [1024] = */ {
				/* .a = */ 0
			},
			/* [1025] = */ {
				/* .a = */ 0
			},
			/* [1026] = */ {
				/* .a = */ 0
			},
			/* [1027] = */ {
				/* .a = */ 0
			},
			/* [1028] = */ {
				/* .a = */ 0
			},
			/* [1029] = */ {
				/* .a = */ 0
			},
			/* [1030] = */ {
				/* .a = */ 0
			},
			/* [1031] = */ {
				/* .a = */ 0
			},
			/* [1032] = */ {
				/* .a = */ 0
			},
			/* [1033] = */ {
				/* .a = */ 0
			},
			/* [1034] = */ {
				/* .a = */ 0
			},
			/* [1035] = */ {
				/* .a = */ 0
			},
			/* [1036] = */ {
				/* .a = */ 0
			},
			/* [1037] = */ {
				/* .a = */ 0
			},
			/* [1038] = */ {
				/* .a = */ 0
			},
			/* [1039] = */ {
				/* .a = */ 0
			},
			/* [1040] = */ {
				/* .a = */ 0
			},
			/* [1041] = */ {
				/* .a = */ 0
			},
			/* [1042] = */ {
				/* .a = */ 0
			},
			/* [1043] = */ {
				/* .a = */ 0
			},
			/* [1044] = */ {
				/* .a = */ 0
			},
			/* [1045] = */ {
				/* .a = */ 0
			},
			/* [1046] = */ {
				/* .a = */ 0
			},
			/* [1047] = */ {
				/* .a = */ 0
			},
			/* [1048] = */ {
				/* .a = */ 0
			},
			/* [1049] = */ {
				/* .a = */ 0
			},
			/* [1050] = */ {
				/* .a = */ 0
			},
			/* [1051] = */ {
				/* .a = */ 0
			},
			/* [1052] = */ {
				/* .a = */ 0
			},
			/* [1053] = */ {
				/* .a = */ 0
			},
			/* [1054] = */ {
				/* .a = */ 0
			},
			/* [1055] = */ {
				/* .a = */ 0
			},
			/* [1056] = */ {
				/* .a = */ 0
			},
			/* [1057] = */ {
				/* .a = */ 0
			},
			/* [1058] = */ {
				/* .a = */ 0
			},
			/* [1059] = */ {
				/* .a = */ 0
			},
			/* [1060] = */ {
				/* .a = */ 0
			},
			/* [1061] = */ {
				/* .a = */ 0
			},
			/* [1062] = */ {
				/* .a = */ 0
			},
			/* [1063] = */ {
				/* .a = */ 0
			},
			/* [1064] = */ {
				/* .a = */ 0
			},
			/* [1065] = */ {
				/* .a = */ 0
			},
			/* [1066] = */ {
				/* .a = */ 0
			},
			/* [1067] = */ {
				/* .a = */ 0
			},
			/* [1068] = */ {
				/* .a = */ 0
			},
			/* [1069] = */ {
				/* .a = */ 0
			},
			/* [1070] = */ {
				/* .a = */ 0
			},
			/* [1071] = */ {
				/* .a = */ 0
			},
			/* [1072] = */ {
				/* .a = */ 0
			},
			/* [1073] = */ {
				/* .a = */ 0
			},
			/* [1074] = */ {
				/* .a = */ 0
			},
			/* [1075] = */ {
				/* .a = */ 0
			},
			/* [1076] = */ {
				/* .a = */ 0
			},
			/* [1077] = */ {
				/* .a = */ 0
			},
			/* [1078] = */ {
				/* .a = */ 0
			},
			/* [1079] = */ {
				/* .a = */ 0
			},
			/* [1080] = */ {
				/* .a = */ 0
			},
			/* [1081] = */ {
				/* .a = */ 0
			},
			/* [1082] = */ {
				/* .a = */ 0
			},
			/* [1083] = */ {
				/* .a = */ 0
			},
			/* [1084] = */ {
				/* .a = */ 0
			},
			/* [1085] = */ {
				/* .a = */ 0
			},
			/* [1086] = */ {
				/* .a = */ 0
			},
			/* [1087] = */ {
				/* .a = */ 0
			},
			/* [1088] = */ {
				/* .a = */ 0
			},
			/* [1089] = */ {
				/* .a = */ 0
			},
			/* [1090] = */ {
				/* .a = */ 0
			},
			/* [1091] = */ {
				/* .a = */ 0
			},
			/* [1092] = */ {
				/* .a = */ 0
			},
			/* [1093] = */ {
				/* .a = */ 0
			},
			/* [1094] = */ {
				/* .a = */ 0
			},
			/* [1095] = */ {
				/* .a = */ 0
			},
			/* [1096] = */ {
				/* .a = */ 0
			},
			/* [1097] = */ {
				/* .a = */ 0
			},
			/* [1098] = */ {
				/* .a = */ 0
			},
			/* [1099] = */ {
				/* .a = */ 0
			},
			/* [1100] = */ {
				/* .a = */ 0
			},
			/* [1101] = */ {
				/* .a = */ 0
			},
			/* [1102] = */ {
				/* .a = */ 0
			},
			/* [1103] = */ {
				/* .a = */ 0
			},
			/* [1104] = */ {
				/* .a = */ 0
			},
			/* [1105] = */ {
				/* .a = */ 0
			},
			/* [1106] = */ {
				/* .a = */ 0
			},
			/* [1107] = */ {
				/* .a = */ 0
			},
			/* [1108] = */ {
				/* .a = */ 0
			},
			/* [1109] = */ {
				/* .a = */ 0
			},
			/* [1110] = */ {
				/* .a = */ 0
			},
			/* [1111] = */ {
				/* .a = */ 0
			},
			/* [1112] = */ {
				/* .a = */ 0
			},
			/* [1113] = */ {
				/* .a = */ 0
			},
			/* [1114] = */ {
				/* .a = */ 0
			},
			/* [1115] = */ {
				/* .a = */ 0
			},
			/* [1116] = */ {
				/* .a = */ 0
			},
			/* [1117] = */ {
				/* .a = */ 0
			},
			/* [1118] = */ {
				/* .a = */ 0
			},
			/* [1119] = */ {
				/* .a = */ 0
			},
			/* [1120] = */ {
				/* .a = */ 0
			},
			/* [1121] = */ {
				/* .a = */ 0
			},
			/* [1122] = */ {
				/* .a = */ 0
			},
			/* [1123] = */ {
				/* .a = */ 0
			},
			/* [1124] = */ {
				/* .a = */ 0
			},
			/* [1125] = */ {
				/* .a = */ 0
			},
			/* [1126] = */ {
				/* .a = */ 0
			},
			/* [1127] = */ {
				/* .a = */ 0
			},
			/* [1128] = */ {
				/* .a = */ 0
			},
			/* [1129] = */ {
				/* .a = */ 0
			},
			/* [1130] = */ {
				/* .a = */ 0
			},
			/* [1131] = */ {
				/* .a = */ 0
			},
			/* [1132] = */ {
				/* .a = */ 0
			},
			/* [1133] = */ {
				/* .a = */ 0
			},
			/* [1134] = */ {
				/* .a = */ 0
			},
			/* [1135] = */ {
				/* .a = */ 0
			},
			/* [1136] = */ {
				/* .a = */ 0
			},
			/* [1137] = */ {
				/* .a = */ 0
			},
			/* [1138] = */ {
				/* .a = */ 0
			},
			/* [1139] = */ {
				/* .a = */ 0
			},
			/* [1140] = */ {
				/* .a = */ 0
			},
			/* [1141] = */ {
				/* .a = */ 0
			},
			/* [1142] = */ {
				/* .a = */ 0
			},
			/* [1143] = */ {
				/* .a = */ 0
			},
			/* [1144] = */ {
				/* .a = */ 0
			},
			/* [1145] = */ {
				/* .a = */ 0
			},
			/* [1146] = */ {
				/* .a = */ 0
			},
			/* [1147] = */ {
				/* .a = */ 0
			},
			/* [1148] = */ {
				/* .a = */ 0
			},
			/* [1149] = */ {
				/* .a = */ 0
			},
			/* [1150] = */ {
				/* .a = */ 0
			},
			/* [1151] = */ {
				/* .a = */ 0
			},
			/* [1152] = */ {
				/* .a = */ 0
			},
			/* [1153] = */ {
				/* .a = */ 0
			},
			/* [1154] = */ {
				/* .a = */ 0
			},
			/* [1155] = */ {
				/* .a = */ 0
			},
			/* [1156] = */ {
				/* .a = */ 0
			},
			/* [1157] = */ {
				/* .a = */ 0
			},
			/* [1158] = */ {
				/* .a = */ 0
			},
			/* [1159] = */ {
				/* .a = */ 0
			},
			/* [1160] = */ {
				/* .a = */ 0
			},
			/* [1161] = */ {
				/* .a = */ 0
			},
			/* [1162] = */ {
				/* .a = */ 0
			},
			/* [1163] = */ {
				/* .a = */ 0
			},
			/* [1164] = */ {
				/* .a = */ 0
			},
			/* [1165] = */ {
				/* .a = */ 0
			},
			/* [1166] = */ {
				/* .a = */ 0
			},
			/* [1167] = */ {
				/* .a = */ 0
			},
			/* [1168] = */ {
				/* .a = */ 0
			},
			/* [1169] = */ {
				/* .a = */ 0
			},
			/* [1170] = */ {
				/* .a = */ 0
			},
			/* [1171] = */ {
				/* .a = */ 0
			},
			/* [1172] = */ {
				/* .a = */ 0
			},
			/* [1173] = */ {
				/* .a = */ 0
			},
			/* [1174] = */ {
				/* .a = */ 0
			},
			/* [1175] = */ {
				/* .a = */ 0
			},
			/* [1176] = */ {
				/* .a = */ 0
			},
			/* [1177] = */ {
				/* .a = */ 0
			},
			/* [1178] = */ {
				/* .a = */ 0
			},
			/* [1179] = */ {
				/* .a = */ 0
			},
			/* [1180] = */ {
				/* .a = */ 0
			},
			/* [1181] = */ {
				/* .a = */ 0
			},
			/* [1182] = */ {
				/* .a = */ 0
			},
			/* [1183] = */ {
				/* .a = */ 0
			},
			/* [1184] = */ {
				/* .a = */ 0
			},
			/* [1185] = */ {
				/* .a = */ 0
			},
			/* [1186] = */ {
				/* .a = */ 0
			},
			/* [1187] = */ {
				/* .a = */ 0
			},
			/* [1188] = */ {
				/* .a = */ 0
			},
			/* [1189] = */ {
				/* .a = */ 0
			},
			/* [1190] = */ {
				/* .a = */ 0
			},
			/* [1191] = */ {
				/* .a = */ 0
			},
			/* [1192] = */ {
				/* .a = */ 0
			},
			/* [1193] = */ {
				/* .a = */ 0
			},
			/* [1194] = */ {
				/* .a = */ 0
			},
			/* [1195] = */ {
				/* .a = */ 0
			},
			/* [1196] = */ {
				/* .a = */ 0
			},
			/* [1197] = */ {
				/* .a = */ 0
			},
			/* [1198] = */ {
				/* .a = */ 0
			},
			/* [1199] = */ {
				/* .a = */ 0
			},
			/* [1200] = */ {
				/* .a = */ 0
			},
			/* [1201] = */ {
				/* .a = */ 0
			},
			/* [1202] = */ {
				/* .a = */ 0
			},
			/* [1203] = */ {
				/* .a = */ 0
			},
			/* [1204] = */ {
				/* .a = */ 0
			},
			/* [1205] = */ {
				/* .a = */ 0
			},
			/* [1206] = */ {
				/* .a = */ 0
			},
			/* [1207] = */ {
				/* .a = */ 0
			},
			/* [1208] = */ {
				/* .a = */ 0
			},
			/* [1209] = */ {
				/* .a = */ 0
			},
			/* [1210] = */ {
				/* .a = */ 0
			},
			/* [1211] = */ {
				/* .a = */ 0
			},
			/* [1212] = */ {
				/* .a = */ 0
			},
			/* [1213] = */ {
				/* .a = */ 0
			},
			/* [1214] = */ {
				/* .a = */ 0
			},
			/* [1215] = */ {
				/* .a = */ 0
			},
			/* [1216] = */ {
				/* .a = */ 0
			},
			/* [1217] = */ {
				/* .a = */ 0
			},
			/* [1218] = */ {
				/* .a = */ 0
			},
			/* [1219] = */ {
				/* .a = */ 0
			},
			/* [1220] = */ {
				/* .a = */ 0
			},
			/* [1221] = */ {
				/* .a = */ 0
			},
			/* [1222] = */ {
				/* .a = */ 0
			},
			/* [1223] = */ {
				/* .a = */ 0
			},
			/* [1224] = */ {
				/* .a = */ 0
			},
			/* [1225] = */ {
				/* .a = */ 0
			},
			/* [1226] = */ {
				/* .a = */ 0
			},
			/* [1227] = */ {
				/* .a = */ 0
			},
			/* [1228] = */ {
				/* .a = */ 0
			},
			/* [1229] = */ {
				/* .a = */ 0
			},
			/* [1230] = */ {
				/* .a = */ 0
			},
			/* [1231] = */ {
				/* .a = */ 0
			},
			/* [1232] = */ {
				/* .a = */ 0
			},
			/* [1233] = */ {
				/* .a = */ 0
			},
			/* [1234] = */ {
				/* .a = */ 0
			},
			/* [1235] = */ {
				/* .a = */ 0
			},
			/* [1236] = */ {
				/* .a = */ 0
			},
			/* [1237] = */ {
				/* .a = */ 0
			},
			/* [1238] = */ {
				/* .a = */ 0
			},
			/* [1239] = */ {
				/* .a = */ 0
			},
			/* [1240] = */ {
				/* .a = */ 0
			},
			/* [1241] = */ {
				/* .a = */ 0
			},
			/* [1242] = */ {
				/* .a = */ 0
			},
			/* [1243] = */ {
				/* .a = */ 0
			},
			/* [1244] = */ {
				/* .a = */ 0
			},
			/* [1245] = */ {
				/* .a = */ 0
			},
			/* [1246] = */ {
				/* .a = */ 0
			},
			/* [1247] = */ {
				/* .a = */ 0
			},
			/* [1248] = */ {
				/* .a = */ 0
			},
			/* [1249] = */ {
				/* .a = */ 0
			},
			/* [1250] = */ {
				/* .a = */ 0
			},
			/* [1251] = */ {
				/* .a = */ 0
			},
			/* [1252] = */ {
				/* .a = */ 0
			},
			/* [1253] = */ {
				/* .a = */ 0
			},
			/* [1254] = */ {
				/* .a = */ 0
			},
			/* [1255] = */ {
				/* .a = */ 0
			},
			/* [1256] = */ {
				/* .a = */ 0
			},
			/* [1257] = */ {
				/* .a = */ 0
			},
			/* [1258] = */ {
				/* .a = */ 0
			},
			/* [1259] = */ {
				/* .a = */ 0
			},
			/* [1260] = */ {
				/* .a = */ 0
			},
			/* [1261] = */ {
				/* .a = */ 0
			},
			/* [1262] = */ {
				/* .a = */ 0
			},
			/* [1263] = */ {
				/* .a = */ 0
			},
			/* [1264] = */ {
				/* .a = */ 0
			},
			/* [1265] = */ {
				/* .a = */ 0
			},
			/* [1266] = */ {
				/* .a = */ 0
			},
			/* [1267] = */ {
				/* .a = */ 0
			},
			/* [1268] = */ {
				/* .a = */ 0
			},
			/* [1269] = */ {
				/* .a = */ 0
			},
			/* [1270] = */ {
				/* .a = */ 0
			},
			/* [1271] = */ {
				/* .a = */ 0
			},
			/* [1272] = */ {
				/* .a = */ 0
			},
			/* [1273] = */ {
				/* .a = */ 0
			},
			/* [1274] = */ {
				/* .a = */ 0
			},
			/* [1275] = */ {
				/* .a = */ 0
			},
			/* [1276] = */ {
				/* .a = */ 0
			},
			/* [1277] = */ {
				/* .a = */ 0
			},
			/* [1278] = */ {
				/* .a = */ 0
			},
			/* [1279] = */ {
				/* .a = */ 0
			},
			/* [1280] = */ {
				/* .a = */ 0
			},
			/* [1281] = */ {
				/* .a = */ 0
			},
			/* [1282] = */ {
				/* .a = */ 0
			},
			/* [1283] = */ {
				/* .a = */ 0
			},
			/* [1284] = */ {
				/* .a = */ 0
			},
			/* [1285] = */ {
				/* .a = */ 0
			},
			/* [1286] = */ {
				/* .a = */ 0
			},
			/* [1287] = */ {
				/* .a = */ 0
			},
			/* [1288] = */ {
				/* .a = */ 0
			},
			/* [1289] = */ {
				/* .a = */ 0
			},
			/* [1290] = */ {
				/* .a = */ 0
			},
			/* [1291] = */ {
				/* .a = */ 0
			},
			/* [1292] = */ {
				/* .a = */ 0
			},
			/* [1293] = */ {
				/* .a = */ 0
			},
			/* [1294] = */ {
				/* .a = */ 0
			},
			/* [1295] = */ {
				/* .a = */ 0
			},
			/* [1296] = */ {
				/* .a = */ 0
			},
			/* [1297] = */ {
				/* .a = */ 0
			},
			/* [1298] = */ {
				/* .a = */ 0
			},
			/* [1299] = */ {
				/* .a = */ 0
			},
			/* [1300] = */ {
				/* .a = */ 0
			},
			/* [1301] = */ {
				/* .a = */ 0
			},
			/* [1302] = */ {
				/* .a = */ 0
			},
			/* [1303] = */ {
				/* .a = */ 0
			},
			/* [1304] = */ {
				/* .a = */ 0
			},
			/* [1305] = */ {
				/* .a = */ 0
			},
			/* [1306] = */ {
				/* .a = */ 0
			},
			/* [1307] = */ {
				/* .a = */ 0
			},
			/* [1308] = */ {
				/* .a = */ 0
			},
			/* [1309] = */ {
				/* .a = */ 0
			},
			/* [1310] = */ {
				/* .a = */ 0
			},
			/* [1311] = */ {
				/* .a = */ 0
			},
			/* [1312] = */ {
				/* .a = */ 0
			},
			/* [1313] = */ {
				/* .a = */ 0
			},
			/* [1314] = */ {
				/* .a = */ 0
			},
			/* [1315] = */ {
				/* .a = */ 0
			},
			/* [1316] = */ {
				/* .a = */ 0
			},
			/* [1317] = */ {
				/* .a = */ 0
			},
			/* [1318] = */ {
				/* .a = */ 0
			},
			/* [1319] = */ {
				/* .a = */ 0
			},
			/* [1320] = */ {
				/* .a = */ 0
			},
			/* [1321] = */ {
				/* .a = */ 0
			},
			/* [1322] = */ {
				/* .a = */ 0
			},
			/* [1323] = */ {
				/* .a = */ 0
			},
			/* [1324] = */ {
				/* .a = */ 0
			},
			/* [1325] = */ {
				/* .a = */ 0
			},
			/* [1326] = */ {
				/* .a = */ 0
			},
			/* [1327] = */ {
				/* .a = */ 0
			},
			/* [1328] = */ {
				/* .a = */ 0
			},
			/* [1329] = */ {
				/* .a = */ 0
			},
			/* [1330] = */ {
				/* .a = */ 0
			},
			/* [1331] = */ {
				/* .a = */ 0
			},
			/* [1332] = */ {
				/* .a = */ 0
			},
			/* [1333] = */ {
				/* .a = */ 0
			},
			/* [1334] = */ {
				/* .a = */ 0
			},
			/* [1335] = */ {
				/* .a = */ 0
			},
			/* [1336] = */ {
				/* .a = */ 0
			},
			/* [1337] = */ {
				/* .a = */ 0
			},
			/* [1338] = */ {
				/* .a = */ 0
			},
			/* [1339] = */ {
				/* .a = */ 0
			},
			/* [1340] = */ {
				/* .a = */ 0
			},
			/* [1341] = */ {
				/* .a = */ 0
			},
			/* [1342] = */ {
				/* .a = */ 0
			},
			/* [1343] = */ {
				/* .a = */ 0
			},
			/* [1344] = */ {
				/* .a = */ 0
			},
			/* [1345] = */ {
				/* .a = */ 0
			},
			/* [1346] = */ {
				/* .a = */ 0
			},
			/* [1347] = */ {
				/* .a = */ 0
			},
			/* [1348] = */ {
				/* .a = */ 0
			},
			/* [1349] = */ {
				/* .a = */ 0
			},
			/* [1350] = */ {
				/* .a = */ 0
			},
			/* [1351] = */ {
				/* .a = */ 0
			},
			/* [1352] = */ {
				/* .a = */ 0
			},
			/* [1353] = */ {
				/* .a = */ 0
			},
			/* [1354] = */ {
				/* .a = */ 0
			},
			/* [1355] = */ {
				/* .a = */ 0
			},
			/* [1356] = */ {
				/* .a = */ 0
			},
			/* [1357] = */ {
				/* .a = */ 0
			},
			/* [1358] = */ {
				/* .a = */ 0
			},
			/* [1359] = */ {
				/* .a = */ 0
			},
			/* [1360] = */ {
				/* .a = */ 0
			},
			/* [1361] = */ {
				/* .a = */ 0
			},
			/* [1362] = */ {
				/* .a = */ 0
			},
			/* [1363] = */ {
				/* .a = */ 0
			},
			/* [1364] = */ {
				/* .a = */ 0
			},
			/* [1365] = */ {
				/* .a = */ 0
			},
			/* [1366] = */ {
				/* .a = */ 0
			},
			/* [1367] = */ {
				/* .a = */ 0
			},
			/* [1368] = */ {
				/* .a = */ 0
			},
			/* [1369] = */ {
				/* .a = */ 0
			},
			/* [1370] = */ {
				/* .a = */ 0
			},
			/* [1371] = */ {
				/* .a = */ 0
			},
			/* [1372] = */ {
				/* .a = */ 0
			},
			/* [1373] = */ {
				/* .a = */ 0
			},
			/* [1374] = */ {
				/* .a = */ 0
			},
			/* [1375] = */ {
				/* .a = */ 0
			},
			/* [1376] = */ {
				/* .a = */ 0
			},
			/* [1377] = */ {
				/* .a = */ 0
			},
			/* [1378] = */ {
				/* .a = */ 0
			},
			/* [1379] = */ {
				/* .a = */ 0
			},
			/* [1380] = */ {
				/* .a = */ 0
			},
			/* [1381] = */ {
				/* .a = */ 0
			},
			/* [1382] = */ {
				/* .a = */ 0
			},
			/* [1383] = */ {
				/* .a = */ 0
			},
			/* [1384] = */ {
				/* .a = */ 0
			},
			/* [1385] = */ {
				/* .a = */ 0
			},
			/* [1386] = */ {
				/* .a = */ 0
			},
			/* [1387] = */ {
				/* .a = */ 0
			},
			/* [1388] = */ {
				/* .a = */ 0
			},
			/* [1389] = */ {
				/* .a = */ 0
			},
			/* [1390] = */ {
				/* .a = */ 0
			},
			/* [1391] = */ {
				/* .a = */ 0
			},
			/* [1392] = */ {
				/* .a = */ 0
			},
			/* [1393] = */ {
				/* .a = */ 0
			},
			/* [1394] = */ {
				/* .a = */ 0
			},
			/* [1395] = */ {
				/* .a = */ 0
			},
			/* [1396] = */ {
				/* .a = */ 0
			},
			/* [1397] = */ {
				/* .a = */ 0
			},
			/* [1398] = */ {
				/* .a = */ 0
			},
			/* [1399] = */ {
				/* .a = */ 0
			},
			/* [1400] = */ {
				/* .a = */ 0
			},
			/* [1401] = */ {
				/* .a = */ 0
			},
			/* [1402] = */ {
				/* .a = */ 0
			},
			/* [1403] = */ {
				/* .a = */ 0
			},
			/* [1404] = */ {
				/* .a = */ 0
			},
			/* [1405] = */ {
				/* .a = */ 0
			},
			/* [1406] = */ {
				/* .a = */ 0
			},
			/* [1407] = */ {
				/* .a = */ 0
			},
			/* [1408] = */ {
				/* .a = */ 0
			},
			/* [1409] = */ {
				/* .a = */ 0
			},
			/* [1410] = */ {
				/* .a = */ 0
			},
			/* [1411] = */ {
				/* .a = */ 0
			},
			/* [1412] = */ {
				/* .a = */ 0
			},
			/* [1413] = */ {
				/* .a = */ 0
			},
			/* [1414] = */ {
				/* .a = */ 0
			},
			/* [1415] = */ {
				/* .a = */ 0
			},
			/* [1416] = */ {
				/* .a = */ 0
			},
			/* [1417] = */ {
				/* .a = */ 0
			},
			/* [1418] = */ {
				/* .a = */ 0
			},
			/* [1419] = */ {
				/* .a = */ 0
			},
			/* [1420] = */ {
				/* .a = */ 0
			},
			/* [1421] = */ {
				/* .a = */ 0
			},
			/* [1422] = */ {
				/* .a = */ 0
			},
			/* [1423] = */ {
				/* .a = */ 0
			},
			/* [1424] = */ {
				/* .a = */ 0
			},
			/* [1425] = */ {
				/* .a = */ 0
			},
			/* [1426] = */ {
				/* .a = */ 0
			},
			/* [1427] = */ {
				/* .a = */ 0
			},
			/* [1428] = */ {
				/* .a = */ 0
			},
			/* [1429] = */ {
				/* .a = */ 0
			},
			/* [1430] = */ {
				/* .a = */ 0
			},
			/* [1431] = */ {
				/* .a = */ 0
			},
			/* [1432] = */ {
				/* .a = */ 0
			},
			/* [1433] = */ {
				/* .a = */ 0
			},
			/* [1434] = */ {
				/* .a = */ 0
			},
			/* [1435] = */ {
				/* .a = */ 0
			},
			/* [1436] = */ {
				/* .a = */ 0
			},
			/* [1437] = */ {
				/* .a = */ 0
			},
			/* [1438] = */ {
				/* .a = */ 0
			},
			/* [1439] = */ {
				/* .a = */ 0
			},
			/* [1440] = */ {
				/* .a = */ 0
			},
			/* [1441] = */ {
				/* .a = */ 0
			},
			/* [1442] = */ {
				/* .a = */ 0
			},
			/* [1443] = */ {
				/* .a = */ 0
			},
			/* [1444] = */ {
				/* .a = */ 0
			},
			/* [1445] = */ {
				/* .a = */ 0
			},
			/* [1446] = */ {
				/* .a = */ 0
			},
			/* [1447] = */ {
				/* .a = */ 0
			},
			/* [1448] = */ {
				/* .a = */ 0
			},
			/* [1449] = */ {
				/* .a = */ 0
			},
			/* [1450] = */ {
				/* .a = */ 0
			},
			/* [1451] = */ {
				/* .a = */ 0
			},
			/* [1452] = */ {
				/* .a = */ 0
			},
			/* [1453] = */ {
				/* .a = */ 0
			},
			/* [1454] = */ {
				/* .a = */ 0
			},
			/* [1455] = */ {
				/* .a = */ 0
			},
			/* [1456] = */ {
				/* .a = */ 0
			},
			/* [1457] = */ {
				/* .a = */ 0
			},
			/* [1458] = */ {
				/* .a = */ 0
			},
			/* [1459] = */ {
				/* .a = */ 0
			},
			/* [1460] = */ {
				/* .a = */ 0
			},
			/* [1461] = */ {
				/* .a = */ 0
			},
			/* [1462] = */ {
				/* .a = */ 0
			},
			/* [1463] = */ {
				/* .a = */ 0
			},
			/* [1464] = */ {
				/* .a = */ 0
			},
			/* [1465] = */ {
				/* .a = */ 0
			},
			/* [1466] = */ {
				/* .a = */ 0
			},
			/* [1467] = */ {
				/* .a = */ 0
			},
			/* [1468] = */ {
				/* .a = */ 0
			},
			/* [1469] = */ {
				/* .a = */ 0
			},
			/* [1470] = */ {
				/* .a = */ 0
			},
			/* [1471] = */ {
				/* .a = */ 0
			},
			/* [1472] = */ {
				/* .a = */ 0
			},
			/* [1473] = */ {
				/* .a = */ 0
			},
			/* [1474] = */ {
				/* .a = */ 0
			},
			/* [1475] = */ {
				/* .a = */ 0
			},
			/* [1476] = */ {
				/* .a = */ 0
			},
			/* [1477] = */ {
				/* .a = */ 0
			},
			/* [1478] = */ {
				/* .a = */ 0
			},
			/* [1479] = */ {
				/* .a = */ 0
			},
			/* [1480] = */ {
				/* .a = */ 0
			},
			/* [1481] = */ {
				/* .a = */ 0
			},
			/* [1482] = */ {
				/* .a = */ 0
			},
			/* [1483] = */ {
				/* .a = */ 0
			},
			/* [1484] = */ {
				/* .a = */ 0
			},
			/* [1485] = */ {
				/* .a = */ 0
			},
			/* [1486] = */ {
				/* .a = */ 0
			},
			/* [1487] = */ {
				/* .a = */ 0
			},
			/* [1488] = */ {
				/* .a = */ 0
			},
			/* [1489] = */ {
				/* .a = */ 0
			},
			/* [1490] = */ {
				/* .a = */ 0
			},
			/* [1491] = */ {
				/* .a = */ 0
			},
			/* [1492] = */ {
				/* .a = */ 0
			},
			/* [1493] = */ {
				/* .a = */ 0
			},
			/* [1494] = */ {
				/* .a = */ 0
			},
			/* [1495] = */ {
				/* .a = */ 0
			},
			/* [1496] = */ {
				/* .a = */ 0
			},
			/* [1497] = */ {
				/* .a = */ 0
			},
			/* [1498] = */ {
				/* .a = */ 0
			},
			/* [1499] = */ {
				/* .a = */ 0
			},
			/* [1500] = */ {
				/* .a = */ 0
			},
			/* [1501] = */ {
				/* .a = */ 0
			},
			/* [1502] = */ {
				/* .a = */ 0
			},
			/* [1503] = */ {
				/* .a = */ 0
			},
			/* [1504] = */ {
				/* .a = */ 0
			},
			/* [1505] = */ {
				/* .a = */ 0
			},
			/* [1506] = */ {
				/* .a = */ 0
			},
			/* [1507] = */ {
				/* .a = */ 0
			},
			/* [1508] = */ {
				/* .a = */ 0
			},
			/* [1509] = */ {
				/* .a = */ 0
			},
			/* [1510] = */ {
				/* .a = */ 0
			},
			/* [1511] = */ {
				/* .a = */ 0
			},
			/* [1512] = */ {
				/* .a = */ 0
			},
			/* [1513] = */ {
				/* .a = */ 0
			},
			/* [1514] = */ {
				/* .a = */ 0
			},
			/* [1515] = */ {
				/* .a = */ 0
			},
			/* [1516] = */ {
				/* .a = */ 0
			},
			/* [1517] = */ {
				/* .a = */ 0
			},
			/* [1518] = */ {
				/* .a = */ 0
			},
			/* [1519] = */ {
				/* .a = */ 0
			},
			/* [1520] = */ {
				/* .a = */ 0
			},
			/* [1521] = */ {
				/* .a = */ 0
			},
			/* [1522] = */ {
				/* .a = */ 0
			},
			/* [1523] = */ {
				/* .a = */ 0
			},
			/* [1524] = */ {
				/* .a = */ 0
			},
			/* [1525] = */ {
				/* .a = */ 0
			},
			/* [1526] = */ {
				/* .a = */ 0
			},
			/* [1527] = */ {
				/* .a = */ 0
			},
			/* [1528] = */ {
				/* .a = */ 0
			},
			/* [1529] = */ {
				/* .a = */ 0
			},
			/* [1530] = */ {
				/* .a = */ 0
			},
			/* [1531] = */ {
				/* .a = */ 0
			},
			/* [1532] = */ {
				/* .a = */ 0
			},
			/* [1533] = */ {
				/* .a = */ 0
			},
			/* [1534] = */ {
				/* .a = */ 0
			},
			/* [1535] = */ {
				/* .a = */ 0
			},
			/* [1536] = */ {
				/* .a = */ 0
			},
			/* [1537] = */ {
				/* .a = */ 0
			},
			/* [1538] = */ {
				/* .a = */ 0
			},
			/* [1539] = */ {
				/* .a = */ 0
			},
			/* [1540] = */ {
				/* .a = */ 0
			},
			/* [1541] = */ {
				/* .a = */ 0
			},
			/* [1542] = */ {
				/* .a = */ 0
			},
			/* [1543] = */ {
				/* .a = */ 0
			},
			/* [1544] = */ {
				/* .a = */ 0
			},
			/* [1545] = */ {
				/* .a = */ 0
			},
			/* [1546] = */ {
				/* .a = */ 0
			},
			/* [1547] = */ {
				/* .a = */ 0
			},
			/* [1548] = */ {
				/* .a = */ 0
			},
			/* [1549] = */ {
				/* .a = */ 0
			},
			/* [1550] = */ {
				/* .a = */ 0
			},
			/* [1551] = */ {
				/* .a = */ 0
			},
			/* [1552] = */ {
				/* .a = */ 0
			},
			/* [1553] = */ {
				/* .a = */ 0
			},
			/* [1554] = */ {
				/* .a = */ 0
			},
			/* [1555] = */ {
				/* .a = */ 0
			},
			/* [1556] = */ {
				/* .a = */ 0
			},
			/* [1557] = */ {
				/* .a = */ 0
			},
			/* [1558] = */ {
				/* .a = */ 0
			},
			/* [1559] = */ {
				/* .a = */ 0
			},
			/* [1560] = */ {
				/* .a = */ 0
			},
			/* [1561] = */ {
				/* .a = */ 0
			},
			/* [1562] = */ {
				/* .a = */ 0
			},
			/* [1563] = */ {
				/* .a = */ 0
			},
			/* [1564] = */ {
				/* .a = */ 0
			},
			/* [1565] = */ {
				/* .a = */ 0
			},
			/* [1566] = */ {
				/* .a = */ 0
			},
			/* [1567] = */ {
				/* .a = */ 0
			},
			/* [1568] = */ {
				/* .a = */ 0
			},
			/* [1569] = */ {
				/* .a = */ 0
			},
			/* [1570] = */ {
				/* .a = */ 0
			},
			/* [1571] = */ {
				/* .a = */ 0
			},
			/* [1572] = */ {
				/* .a = */ 0
			},
			/* [1573] = */ {
				/* .a = */ 0
			},
			/* [1574] = */ {
				/* .a = */ 0
			},
			/* [1575] = */ {
				/* .a = */ 0
			},
			/* [1576] = */ {
				/* .a = */ 0
			},
			/* [1577] = */ {
				/* .a = */ 0
			},
			/* [1578] = */ {
				/* .a = */ 0
			},
			/* [1579] = */ {
				/* .a = */ 0
			},
			/* [1580] = */ {
				/* .a = */ 0
			},
			/* [1581] = */ {
				/* .a = */ 0
			},
			/* [1582] = */ {
				/* .a = */ 0
			},
			/* [1583] = */ {
				/* .a = */ 0
			},
			/* [1584] = */ {
				/* .a = */ 0
			},
			/* [1585] = */ {
				/* .a = */ 0
			},
			/* [1586] = */ {
				/* .a = */ 0
			},
			/* [1587] = */ {
				/* .a = */ 0
			},
			/* [1588] = */ {
				/* .a = */ 0
			},
			/* [1589] = */ {
				/* .a = */ 0
			},
			/* [1590] = */ {
				/* .a = */ 0
			},
			/* [1591] = */ {
				/* .a = */ 0
			},
			/* [1592] = */ {
				/* .a = */ 0
			},
			/* [1593] = */ {
				/* .a = */ 0
			},
			/* [1594] = */ {
				/* .a = */ 0
			},
			/* [1595] = */ {
				/* .a = */ 0
			},
			/* [1596] = */ {
				/* .a = */ 0
			},
			/* [1597] = */ {
				/* .a = */ 0
			},
			/* [1598] = */ {
				/* .a = */ 0
			},
			/* [1599] = */ {
				/* .a = */ 0
			},
			/* [1600] = */ {
				/* .a = */ 0
			},
			/* [1601] = */ {
				/* .a = */ 0
			},
			/* [1602] = */ {
				/* .a = */ 0
			},
			/* [1603] = */ {
				/* .a = */ 0
			}
		}
	}
};

__vtbl_ptr_type CVSCTModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVSCTModule::RegisterData,
		/* .__delta2 = */ -16416
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVSCTModule::RegisterData,
		/* .__delta2 = */ -16352
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVSCTModule::UnRegisterData,
		/* .__delta2 = */ -16304
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVSCTModule::AreYouDoneYet,
		/* .__delta2 = */ -16264
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVSCTModule::GetChunkID,
		/* .__delta2 = */ -16256
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVSCTModule::~CVSCTModule,
		/* .__delta2 = */ -2992
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CVO3Manager virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVO3Manager::~CVO3Manager,
		/* .__delta2 = */ -15776
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleDataManagerBase<IChunkDataManager, 12, IChunkDataModule>::CreateModule,
		/* .__delta2 = */ -17000
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleDataManagerBase<IChunkDataManager, 12, IChunkDataModule>::DeleteModule,
		/* .__delta2 = */ -16824
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataManager::ModuleActive,
		/* .__delta2 = */ -31024
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataManager::ModuleInactive,
		/* .__delta2 = */ -31016
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CVO3Module virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVO3Module::RegisterData,
		/* .__delta2 = */ -16760
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVO3Module::RegisterData,
		/* .__delta2 = */ -16696
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVO3Module::UnRegisterData,
		/* .__delta2 = */ -16648
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVO3Module::AreYouDoneYet,
		/* .__delta2 = */ -16608
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVO3Module::GetChunkID,
		/* .__delta2 = */ -16600
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVO3Module::~CVO3Module,
		/* .__delta2 = */ -3528
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CTankBehaviour_InputMap virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTankBehaviour_InputMap::~CTankBehaviour_InputMap,
		/* .__delta2 = */ -17000
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTankBehaviour_InputMap::Step,
		/* .__delta2 = */ -19200
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTankBehaviour_InputMap::Initialise,
		/* .__delta2 = */ -16888
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CInputMap_Tank virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInputMap_Tank::~CInputMap_Tank,
		/* .__delta2 = */ -16160
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInputMap_Tank::DefineInputMap,
		/* .__delta2 = */ -22368
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CTank::IControlPhysicsObject virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::~CTank,
		/* .__delta2 = */ -25704
	},
	/* [2] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::ApplyPhysicsState,
		/* .__delta2 = */ -8704
	},
	/* [3] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::ApplyImpulseAtCOG,
		/* .__delta2 = */ -8800
	},
	/* [4] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::ApplyImpulseAtPoint,
		/* .__delta2 = */ -8752
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CTank::IAIHandlingOverride virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::~CTank,
		/* .__delta2 = */ -25704
	},
	/* [2] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::UseAIOverrideHandling,
		/* .__delta2 = */ -4992
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CTank::ISaveRestoreSnapshot virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::~CTank,
		/* .__delta2 = */ -25704
	},
	/* [2] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetReplaySnapshotSizeAndAlignment,
		/* .__delta2 = */ -9408
	},
	/* [3] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::SaveReplaySnapshot,
		/* .__delta2 = */ -9344
	},
	/* [4] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::RestoreReplaySnapshot,
		/* .__delta2 = */ -9296
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CTank::IObjectGetSFX virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::~CTank,
		/* .__delta2 = */ -25704
	},
	/* [2] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::SFXRenderingPriority,
		/* .__delta2 = */ -5464
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CTank::ILodHint virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::~CTank,
		/* .__delta2 = */ -25704
	},
	/* [2] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetLodHint,
		/* .__delta2 = */ -8320
	},
	/* [3] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::SetLodHint,
		/* .__delta2 = */ -8368
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CTank::ISaveCreationData virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::~CTank,
		/* .__delta2 = */ -25704
	},
	/* [2] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetCreationDataSizeAndAlignment,
		/* .__delta2 = */ -8032
	},
	/* [3] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::SaveCreationData,
		/* .__delta2 = */ -7960
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CTank::IVehicleInstanceSettings virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::~CTank,
		/* .__delta2 = */ -25704
	},
	/* [2] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::SetTint,
		/* .__delta2 = */ -8944
	},
	/* [3] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetTint,
		/* .__delta2 = */ -8896
	},
	/* [4] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::SetIValue,
		/* .__delta2 = */ -8848
	},
	/* [5] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::InvincibleTyres,
		/* .__delta2 = */ -4896
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CTank::IPostCollisionCallBack virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::~CTank,
		/* .__delta2 = */ -25704
	},
	/* [2] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::PostCollisionCallBack,
		/* .__delta2 = */ -17192
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CTank::IVehicleInteractions virtual table[12] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::~CTank,
		/* .__delta2 = */ -25704
	},
	/* [2] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::SetPhysicsPriority,
		/* .__delta2 = */ -5280
	},
	/* [3] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetPhysicsPriority,
		/* .__delta2 = */ -5560
	},
	/* [4] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::SetRenderingPriority,
		/* .__delta2 = */ -5232
	},
	/* [5] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetRenderingPriority,
		/* .__delta2 = */ -5512
	},
	/* [6] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::SetCollisionGroup,
		/* .__delta2 = */ -5184
	},
	/* [7] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetCollisionGroup,
		/* .__delta2 = */ -5088
	},
	/* [8] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::SetCollisionLineCheckFlags,
		/* .__delta2 = */ -5136
	},
	/* [9] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetCollisionLineCheckFlags,
		/* .__delta2 = */ -5040
	},
	/* [10] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::UseRecordedVehiclePhysics,
		/* .__delta2 = */ -4944
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CTank::IMovingObject virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::~CTank,
		/* .__delta2 = */ -25704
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
		/* .__pfn = */ &CTank::GetPosition,
		/* .__delta2 = */ -4848
	},
	/* [4] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetMatrix,
		/* .__delta2 = */ -4560
	},
	/* [5] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetHeading,
		/* .__delta2 = */ -4800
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
		/* .__pfn = */ &CTank::GetSpeed,
		/* .__delta2 = */ -4752
	},
	/* [8] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetVelocity,
		/* .__delta2 = */ -4704
	},
	/* [9] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetTopSpeed,
		/* .__delta2 = */ -4608
	},
	/* [10] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetBoundingRadius,
		/* .__delta2 = */ -4656
	},
	/* [11] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::movingObjectWidth,
		/* .__delta2 = */ -4496
	},
	/* [12] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::movingObjectLength,
		/* .__delta2 = */ -4448
	},
	/* [13] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::movingObjectHeight,
		/* .__delta2 = */ -4400
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CTank virtual table[110] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::~CTank,
		/* .__delta2 = */ -25704
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::SendManipulationPacket,
		/* .__delta2 = */ -8656
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::IsUnderForcedControls,
		/* .__delta2 = */ -8608
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::ForceControls,
		/* .__delta2 = */ -8560
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetHornVolume,
		/* .__delta2 = */ -8512
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::Initialise,
		/* .__delta2 = */ -17904
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::Initialise,
		/* .__delta2 = */ -17784
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::SetNetworkWrapper,
		/* .__delta2 = */ -9248
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::SetNetworkHandle,
		/* .__delta2 = */ -9200
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetNetworkHandle,
		/* .__delta2 = */ -9192
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::SetCustomCarData,
		/* .__delta2 = */ -9184
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetCustomCarData,
		/* .__delta2 = */ -9136
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetVehicleProperties,
		/* .__delta2 = */ -9088
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::RestoreDamage,
		/* .__delta2 = */ -9040
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::ResetDamage,
		/* .__delta2 = */ -8992
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::Step,
		/* .__delta2 = */ -17440
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::PostPhysicsStep,
		/* .__delta2 = */ -8464
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::Draw,
		/* .__delta2 = */ -8416
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::HowWereYouDrawn,
		/* .__delta2 = */ -8272
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::SetPhysicsState,
		/* .__delta2 = */ -8224
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::MakeStatic,
		/* .__delta2 = */ -8176
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::MakeDynamic,
		/* .__delta2 = */ -8128
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::MakeInfiniteMass,
		/* .__delta2 = */ -8080
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::SendVehicleMessage,
		/* .__delta2 = */ -23336
	},
	/* [25] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetSpecification,
		/* .__delta2 = */ -5608
	},
	/* [26] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetHandling,
		/* .__delta2 = */ -6040
	},
	/* [27] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetSoundData,
		/* .__delta2 = */ -5992
	},
	/* [28] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::SetDriver,
		/* .__delta2 = */ -5944
	},
	/* [29] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetDriver,
		/* .__delta2 = */ -5896
	},
	/* [30] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::AddPassenger,
		/* .__delta2 = */ -5848
	},
	/* [31] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::RemovePassenger,
		/* .__delta2 = */ -5800
	},
	/* [32] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetPassengers,
		/* .__delta2 = */ -5752
	},
	/* [33] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetPassenger,
		/* .__delta2 = */ -5704
	},
	/* [34] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::ForcePark,
		/* .__delta2 = */ -5656
	},
	/* [35] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::QueryVehicleDamage,
		/* .__delta2 = */ -7816
	},
	/* [36] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::QueryVehicleDeathState,
		/* .__delta2 = */ -7720
	},
	/* [37] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::ForceBreakdown,
		/* .__delta2 = */ -7672
	},
	/* [38] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetDamagePart,
		/* .__delta2 = */ -7624
	},
	/* [39] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetMovingPart,
		/* .__delta2 = */ -7576
	},
	/* [40] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::IsWheelShot,
		/* .__delta2 = */ -7528
	},
	/* [41] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::IsWheelDetached,
		/* .__delta2 = */ -7480
	},
	/* [42] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetWheelContactPosition,
		/* .__delta2 = */ -7432
	},
	/* [43] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetWheelCentrePosition,
		/* .__delta2 = */ -7384
	},
	/* [44] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetDamageWheelContactPosition,
		/* .__delta2 = */ -7336
	},
	/* [45] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::MoveAMovingPart,
		/* .__delta2 = */ -7288
	},
	/* [46] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::ForceDPStateChange,
		/* .__delta2 = */ -7240
	},
	/* [47] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetFlattenedPartTransform,
		/* .__delta2 = */ -7192
	},
	/* [48] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetDoorOpenPosition,
		/* .__delta2 = */ -7144
	},
	/* [49] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::IsDoorBlocked,
		/* .__delta2 = */ -7096
	},
	/* [50] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::ExpandedBoundingBoxCheck,
		/* .__delta2 = */ -7048
	},
	/* [51] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::IsImmobilised,
		/* .__delta2 = */ -7000
	},
	/* [52] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::IsDead,
		/* .__delta2 = */ -6952
	},
	/* [53] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::RegisterBulletHit,
		/* .__delta2 = */ -6760
	},
	/* [54] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::Explode,
		/* .__delta2 = */ -17248
	},
	/* [55] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::Kaboom,
		/* .__delta2 = */ -6712
	},
	/* [56] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::ActivateLamp,
		/* .__delta2 = */ -6232
	},
	/* [57] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::DisableBrakeSound,
		/* .__delta2 = */ -6184
	},
	/* [58] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::SetEngineTweak,
		/* .__delta2 = */ -6136
	},
	/* [59] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::SetTractionTweak,
		/* .__delta2 = */ -6088
	},
	/* [60] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetVehicleWidth,
		/* .__delta2 = */ -6904
	},
	/* [61] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetVehicleSize,
		/* .__delta2 = */ -6856
	},
	/* [62] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetVehicleChassisBaseHeight,
		/* .__delta2 = */ -6808
	},
	/* [63] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::IncPhysicalChildren,
		/* .__delta2 = */ -4352
	},
	/* [64] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::DecPhysicalChildren,
		/* .__delta2 = */ -4304
	},
	/* [65] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetDefaultMutableCollisionShape,
		/* .__delta2 = */ -4256
	},
	/* [66] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::SwapCollisionShape,
		/* .__delta2 = */ -4208
	},
	/* [67] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::ResetCollisionShape,
		/* .__delta2 = */ -4160
	},
	/* [68] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetCollisionShape,
		/* .__delta2 = */ -4112
	},
	/* [69] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::ReleaseRTModel,
		/* .__delta2 = */ -6664
	},
	/* [70] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::NumRTModelsHeld,
		/* .__delta2 = */ -6616
	},
	/* [71] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::BulletHolder,
		/* .__delta2 = */ -6568
	},
	/* [72] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::BulletsHeld,
		/* .__delta2 = */ -6520
	},
	/* [73] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::ReleaseBulletHolder,
		/* .__delta2 = */ -6472
	},
	/* [74] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::ReleaseDamageSectionHolder,
		/* .__delta2 = */ -6424
	},
	/* [75] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::ReleaseMovingPartHolder,
		/* .__delta2 = */ -6376
	},
	/* [76] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::ReleaseAnimatingPanelManager,
		/* .__delta2 = */ -6328
	},
	/* [77] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::ReleaseCollisionShape,
		/* .__delta2 = */ -6280
	},
	/* [78] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::DissolveMulti,
		/* .__delta2 = */ -5416
	},
	/* [79] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetMulti,
		/* .__delta2 = */ -5408
	},
	/* [80] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetPhysicsObjects,
		/* .__delta2 = */ -17240
	},
	/* [81] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::SetOverrideIVehicle,
		/* .__delta2 = */ -5360
	},
	/* [82] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetBoundingBoxHack,
		/* .__delta2 = */ -5312
	},
	/* [83] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::SaveCreationDataInternal,
		/* .__delta2 = */ -17296
	},
	/* [84] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetCreationDataSize,
		/* .__delta2 = */ -7912
	},
	/* [85] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetCreationDataVersion,
		/* .__delta2 = */ -7864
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
		/* .__pfn = */ &CTank::QueryVehicleDamageInternal,
		/* .__delta2 = */ -7768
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
		/* .__pfn = */ &CTank::TruckSendVehicleManipulationPacket,
		/* .__delta2 = */ -4064
	},
	/* [98] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::TrailerVetManipulationPacket,
		/* .__delta2 = */ -4056
	},
	/* [99] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::TruckContact,
		/* .__delta2 = */ -4048
	},
	/* [100] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::CanHook,
		/* .__delta2 = */ -4040
	},
	/* [101] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::Hooked,
		/* .__delta2 = */ -4032
	},
	/* [102] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::TrailerHookup,
		/* .__delta2 = */ -4024
	},
	/* [103] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::TrailerUnHook,
		/* .__delta2 = */ -4016
	},
	/* [104] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::GetHookPos,
		/* .__delta2 = */ -4008
	},
	/* [105] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::RegisterCallback,
		/* .__delta2 = */ -3968
	},
	/* [106] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTank::UnregisterCallback,
		/* .__delta2 = */ -3960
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
		/* .__pfn = */ &CTank::SendTankManipulationPacket,
		/* .__delta2 = */ -17648
	},
	/* [109] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CTowTruck::IControlPhysicsObject virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::~CTowTruck,
		/* .__delta2 = */ -29392
	},
	/* [2] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::ApplyPhysicsState,
		/* .__delta2 = */ -14480
	},
	/* [3] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::ApplyImpulseAtCOG,
		/* .__delta2 = */ -14576
	},
	/* [4] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::ApplyImpulseAtPoint,
		/* .__delta2 = */ -14528
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CTowTruck::IAIHandlingOverride virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::~CTowTruck,
		/* .__delta2 = */ -29392
	},
	/* [2] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::UseAIOverrideHandling,
		/* .__delta2 = */ -10528
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CTowTruck::ISaveRestoreSnapshot virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::~CTowTruck,
		/* .__delta2 = */ -29392
	},
	/* [2] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetReplaySnapshotSizeAndAlignment,
		/* .__delta2 = */ -15184
	},
	/* [3] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::SaveReplaySnapshot,
		/* .__delta2 = */ -15120
	},
	/* [4] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::RestoreReplaySnapshot,
		/* .__delta2 = */ -15072
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CTowTruck::IObjectGetSFX virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::~CTowTruck,
		/* .__delta2 = */ -29392
	},
	/* [2] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::SFXRenderingPriority,
		/* .__delta2 = */ -11096
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CTowTruck::ILodHint virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::~CTowTruck,
		/* .__delta2 = */ -29392
	},
	/* [2] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetLodHint,
		/* .__delta2 = */ -14144
	},
	/* [3] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::SetLodHint,
		/* .__delta2 = */ -14192
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CTowTruck::ISaveCreationData virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::~CTowTruck,
		/* .__delta2 = */ -29392
	},
	/* [2] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetCreationDataSizeAndAlignment,
		/* .__delta2 = */ -13856
	},
	/* [3] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::SaveCreationData,
		/* .__delta2 = */ -13792
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CTowTruck::IVehicleInstanceSettings virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::~CTowTruck,
		/* .__delta2 = */ -29392
	},
	/* [2] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::SetTint,
		/* .__delta2 = */ -14720
	},
	/* [3] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetTint,
		/* .__delta2 = */ -14672
	},
	/* [4] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::SetIValue,
		/* .__delta2 = */ -14624
	},
	/* [5] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::InvincibleTyres,
		/* .__delta2 = */ -10368
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CTowTruck::IPostCollisionCallBack virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::~CTowTruck,
		/* .__delta2 = */ -29392
	},
	/* [2] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::PostCollisionCallBack,
		/* .__delta2 = */ -26904
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CTowTruck::IVehicleInteractions virtual table[12] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::~CTowTruck,
		/* .__delta2 = */ -29392
	},
	/* [2] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::SetPhysicsPriority,
		/* .__delta2 = */ -10816
	},
	/* [3] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetPhysicsPriority,
		/* .__delta2 = */ -11192
	},
	/* [4] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::SetRenderingPriority,
		/* .__delta2 = */ -10768
	},
	/* [5] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetRenderingPriority,
		/* .__delta2 = */ -11144
	},
	/* [6] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::SetCollisionGroup,
		/* .__delta2 = */ -10720
	},
	/* [7] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetCollisionGroup,
		/* .__delta2 = */ -10624
	},
	/* [8] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::SetCollisionLineCheckFlags,
		/* .__delta2 = */ -10672
	},
	/* [9] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetCollisionLineCheckFlags,
		/* .__delta2 = */ -10576
	},
	/* [10] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::UseRecordedVehiclePhysics,
		/* .__delta2 = */ -10416
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CTowTruck::IMovingObject virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::~CTowTruck,
		/* .__delta2 = */ -29392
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
		/* .__pfn = */ &CTowTruck::GetPosition,
		/* .__delta2 = */ -10320
	},
	/* [4] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetMatrix,
		/* .__delta2 = */ -10032
	},
	/* [5] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetHeading,
		/* .__delta2 = */ -10272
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
		/* .__pfn = */ &CTowTruck::GetSpeed,
		/* .__delta2 = */ -10224
	},
	/* [8] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetVelocity,
		/* .__delta2 = */ -10176
	},
	/* [9] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetTopSpeed,
		/* .__delta2 = */ -10080
	},
	/* [10] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetBoundingRadius,
		/* .__delta2 = */ -10128
	},
	/* [11] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::movingObjectWidth,
		/* .__delta2 = */ -9968
	},
	/* [12] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::movingObjectLength,
		/* .__delta2 = */ -9920
	},
	/* [13] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::movingObjectHeight,
		/* .__delta2 = */ -9872
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CTowTruck virtual table[110] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::~CTowTruck,
		/* .__delta2 = */ -29392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::SendManipulationPacket,
		/* .__delta2 = */ -29136
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::IsUnderForcedControls,
		/* .__delta2 = */ -14432
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::ForceControls,
		/* .__delta2 = */ -14384
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetHornVolume,
		/* .__delta2 = */ -14336
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::Initialise,
		/* .__delta2 = */ -18376
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::Initialise,
		/* .__delta2 = */ -18264
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::SetNetworkWrapper,
		/* .__delta2 = */ -15024
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::SetNetworkHandle,
		/* .__delta2 = */ -14976
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetNetworkHandle,
		/* .__delta2 = */ -14968
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::SetCustomCarData,
		/* .__delta2 = */ -14960
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetCustomCarData,
		/* .__delta2 = */ -14912
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetVehicleProperties,
		/* .__delta2 = */ -14864
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::RestoreDamage,
		/* .__delta2 = */ -14816
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::ResetDamage,
		/* .__delta2 = */ -14768
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::Step,
		/* .__delta2 = */ -18136
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::PostPhysicsStep,
		/* .__delta2 = */ -14288
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::Draw,
		/* .__delta2 = */ -14240
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::HowWereYouDrawn,
		/* .__delta2 = */ -14096
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::SetPhysicsState,
		/* .__delta2 = */ -14048
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::MakeStatic,
		/* .__delta2 = */ -14000
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::MakeDynamic,
		/* .__delta2 = */ -13952
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::MakeInfiniteMass,
		/* .__delta2 = */ -13904
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::SendVehicleMessage,
		/* .__delta2 = */ -12592
	},
	/* [25] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetSpecification,
		/* .__delta2 = */ -11240
	},
	/* [26] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetHandling,
		/* .__delta2 = */ -11672
	},
	/* [27] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetSoundData,
		/* .__delta2 = */ -11624
	},
	/* [28] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::SetDriver,
		/* .__delta2 = */ -11576
	},
	/* [29] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetDriver,
		/* .__delta2 = */ -11528
	},
	/* [30] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::AddPassenger,
		/* .__delta2 = */ -11480
	},
	/* [31] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::RemovePassenger,
		/* .__delta2 = */ -11432
	},
	/* [32] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetPassengers,
		/* .__delta2 = */ -11384
	},
	/* [33] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetPassenger,
		/* .__delta2 = */ -11336
	},
	/* [34] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::ForcePark,
		/* .__delta2 = */ -11288
	},
	/* [35] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::QueryVehicleDamage,
		/* .__delta2 = */ -13648
	},
	/* [36] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::QueryVehicleDeathState,
		/* .__delta2 = */ -13552
	},
	/* [37] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::ForceBreakdown,
		/* .__delta2 = */ -13504
	},
	/* [38] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetDamagePart,
		/* .__delta2 = */ -13456
	},
	/* [39] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetMovingPart,
		/* .__delta2 = */ -13408
	},
	/* [40] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::IsWheelShot,
		/* .__delta2 = */ -13360
	},
	/* [41] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::IsWheelDetached,
		/* .__delta2 = */ -13312
	},
	/* [42] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetWheelContactPosition,
		/* .__delta2 = */ -13264
	},
	/* [43] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetWheelCentrePosition,
		/* .__delta2 = */ -13216
	},
	/* [44] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetDamageWheelContactPosition,
		/* .__delta2 = */ -13168
	},
	/* [45] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::MoveAMovingPart,
		/* .__delta2 = */ -13120
	},
	/* [46] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::ForceDPStateChange,
		/* .__delta2 = */ -13072
	},
	/* [47] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetFlattenedPartTransform,
		/* .__delta2 = */ -13024
	},
	/* [48] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetDoorOpenPosition,
		/* .__delta2 = */ -12976
	},
	/* [49] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::IsDoorBlocked,
		/* .__delta2 = */ -12928
	},
	/* [50] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::ExpandedBoundingBoxCheck,
		/* .__delta2 = */ -12880
	},
	/* [51] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::IsImmobilised,
		/* .__delta2 = */ -12832
	},
	/* [52] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::IsDead,
		/* .__delta2 = */ -12784
	},
	/* [53] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::RegisterBulletHit,
		/* .__delta2 = */ -12432
	},
	/* [54] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::Explode,
		/* .__delta2 = */ -18040
	},
	/* [55] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::Kaboom,
		/* .__delta2 = */ -12384
	},
	/* [56] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::ActivateLamp,
		/* .__delta2 = */ -11864
	},
	/* [57] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::DisableBrakeSound,
		/* .__delta2 = */ -11816
	},
	/* [58] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::SetEngineTweak,
		/* .__delta2 = */ -11768
	},
	/* [59] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::SetTractionTweak,
		/* .__delta2 = */ -11720
	},
	/* [60] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetVehicleWidth,
		/* .__delta2 = */ -12736
	},
	/* [61] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetVehicleSize,
		/* .__delta2 = */ -12688
	},
	/* [62] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetVehicleChassisBaseHeight,
		/* .__delta2 = */ -12640
	},
	/* [63] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::IncPhysicalChildren,
		/* .__delta2 = */ -9824
	},
	/* [64] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::DecPhysicalChildren,
		/* .__delta2 = */ -9776
	},
	/* [65] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetDefaultMutableCollisionShape,
		/* .__delta2 = */ -9728
	},
	/* [66] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::SwapCollisionShape,
		/* .__delta2 = */ -9680
	},
	/* [67] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::ResetCollisionShape,
		/* .__delta2 = */ -9632
	},
	/* [68] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetCollisionShape,
		/* .__delta2 = */ -9584
	},
	/* [69] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::ReleaseRTModel,
		/* .__delta2 = */ -12296
	},
	/* [70] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::NumRTModelsHeld,
		/* .__delta2 = */ -12248
	},
	/* [71] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::BulletHolder,
		/* .__delta2 = */ -12200
	},
	/* [72] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::BulletsHeld,
		/* .__delta2 = */ -12152
	},
	/* [73] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::ReleaseBulletHolder,
		/* .__delta2 = */ -12104
	},
	/* [74] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::ReleaseDamageSectionHolder,
		/* .__delta2 = */ -12056
	},
	/* [75] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::ReleaseMovingPartHolder,
		/* .__delta2 = */ -12008
	},
	/* [76] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::ReleaseAnimatingPanelManager,
		/* .__delta2 = */ -11960
	},
	/* [77] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::ReleaseCollisionShape,
		/* .__delta2 = */ -11912
	},
	/* [78] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::DissolveMulti,
		/* .__delta2 = */ -11048
	},
	/* [79] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetMulti,
		/* .__delta2 = */ -10944
	},
	/* [80] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetPhysicsObjects,
		/* .__delta2 = */ -17952
	},
	/* [81] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::SetOverrideIVehicle,
		/* .__delta2 = */ -10896
	},
	/* [82] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetBoundingBoxHack,
		/* .__delta2 = */ -10848
	},
	/* [83] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::SaveCreationDataInternal,
		/* .__delta2 = */ -18088
	},
	/* [84] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetCreationDataSize,
		/* .__delta2 = */ -13744
	},
	/* [85] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetCreationDataVersion,
		/* .__delta2 = */ -13696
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
		/* .__pfn = */ &CTowTruck::QueryVehicleDamageInternal,
		/* .__delta2 = */ -13600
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
		/* .__pfn = */ &CTowTruck::TruckHookup,
		/* .__delta2 = */ -28752
	},
	/* [96] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::TruckUnHook,
		/* .__delta2 = */ -27072
	},
	/* [97] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::TruckSendVehicleManipulationPacket,
		/* .__delta2 = */ -9536
	},
	/* [98] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::TrailerVetManipulationPacket,
		/* .__delta2 = */ -9528
	},
	/* [99] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::TruckContact,
		/* .__delta2 = */ -9520
	},
	/* [100] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::CanHook,
		/* .__delta2 = */ -9512
	},
	/* [101] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::Hooked,
		/* .__delta2 = */ -9504
	},
	/* [102] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::TrailerHookup,
		/* .__delta2 = */ -9488
	},
	/* [103] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::TrailerUnHook,
		/* .__delta2 = */ -9480
	},
	/* [104] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::GetHookPos,
		/* .__delta2 = */ -9472
	},
	/* [105] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::RegisterCallback,
		/* .__delta2 = */ -9424
	},
	/* [106] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTowTruck::UnregisterCallback,
		/* .__delta2 = */ -9416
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

CFactory<CTowTruck,EFactoryType_TowTruck,ECageType_End> factory_TowTruck;
float TURRET_NEG_CONST;
float GUN_NEG_CONST;
CFactory<CTank,EFactoryType_Tank,ECageType_End> factory_Tank;
CFactory<CInputMap_Tank,EFactoryType_InputMap_Tank,ECageType_InputMaps> factory_inputMap_Tank;
CFactory<CTankBehaviour_InputMap,EFactoryType_TankBehaviour_InputMap,ECageType_InputMaps> factory_TankBehaviour_InputMap;
CSingleton<CVO3Manager,ESingletonType_VO3Manager,ECageType_End> singleton_vo3Manager;
CFactory<CVO3Module,EFactoryType_VO3Module,ECageType_End> factory_vo3Module;
CSingleton<CVSCTManager,ESingletonType_VSCTManager,ECageType_End> singleton_VSCTManager;
CFactory<CVSCTModule,EFactoryType_VSCTModule,ECageType_End> factory_VSCTModule;
deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type CVSCTManager virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVSCTManager::~CVSCTManager,
		/* .__delta2 = */ -1048
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleDataManagerBase<IChunkDataManager, 1, IChunkDataModule>::CreateModule,
		/* .__delta2 = */ -2232
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleDataManagerBase<IChunkDataManager, 1, IChunkDataModule>::DeleteModule,
		/* .__delta2 = */ -2056
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataManager::ModuleActive,
		/* .__delta2 = */ -31024
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataManager::ModuleInactive,
		/* .__delta2 = */ -31016
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type NHamsterInput::CStickWrapper<CInputModifier_AnalogueSteer<RemappedInput> > virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &NHamsterInput::CStickWrapper<CInputModifier_AnalogueSteer<RemappedInput> >::~CStickWrapper,
		/* .__delta2 = */ -1120
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &NHamsterInput::CStickWrapper<CInputModifier_AnalogueSteer<RemappedInput> >::GetValue,
		/* .__delta2 = */ -952
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &NHamsterInput::CStickWrapper<CInputModifier_AnalogueSteer<RemappedInput> >::Step,
		/* .__delta2 = */ -928
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type NHamsterInput::CButtonWrapper<CInputModifier_Scale<RemappedInput> > virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &NHamsterInput::CButtonWrapper<CInputModifier_Scale<RemappedInput> >::~CButtonWrapper,
		/* .__delta2 = */ -1192
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &NHamsterInput::CButtonWrapper<CInputModifier_Scale<RemappedInput> >::GetValue,
		/* .__delta2 = */ -760
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &NHamsterInput::CButtonWrapper<CInputModifier_Scale<RemappedInput> >::Step,
		/* .__delta2 = */ -672
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &NHamsterInput::CButtonWrapper<CInputModifier_Scale<RemappedInput> >::IsPressed,
		/* .__delta2 = */ -664
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type NHamsterInput::CStickWrapper<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> > > virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &NHamsterInput::CStickWrapper<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> > >::~CStickWrapper,
		/* .__delta2 = */ -1264
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &NHamsterInput::CStickWrapper<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> > >::GetValue,
		/* .__delta2 = */ -632
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &NHamsterInput::CStickWrapper<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> > >::Step,
		/* .__delta2 = */ -464
	},
	/* [4] = */ {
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

__vtbl_ptr_type IChunkDataModule virtual table[8] = {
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
		/* .__pfn = */ &IChunkDataModule::RegisterData,
		/* .__delta2 = */ -28840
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
		/* .__pfn = */ &IChunkDataModule::~IChunkDataModule,
		/* .__delta2 = */ -28008
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CAllocation *_Q32rit9singleton1ZQ213NHamsterInput11CAllocation55get__Q22rit9singleton1ZQ213NHamsterInput11CAllocation.0$node;

void CreateInPlace_CTowTruck(void *pmemory) {
	void *place;
}

void CTowTruck::~CTowTruck(int __in_chrg) {}

void CTowTruck::SendManipulationPacket(SVehicleManipulationPacket &pkt) {
	SVehicleManipulationPacket npkt;
}

void CTowTruck::CoreInitialise(CAutoPtr<const IVehicleSpecification,int> piSpecification) {
	PHobject *pPhys;
	CTowTruck *rhs;
	CTowTruck *from;
	CTowTruck *p;
}

void CTowTruck::TruckHookup(CAutoPtr<IVehicle,int> pTo) {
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
	MAv3 tempv;
	MAq tempq;
	MAv4 bwp;
	MAv4 pljp;
	MAreal bwpy;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	MAv3 *this;
	MAq *this;
	MAv4 *this;
	MAv4 *this;
	MAreal dummy;
	MAv4 *this;
	MAm4 parent;
	MAm4 child;
	MAreal result;
	MAreal sine;
	MAreal fResult;
	MAreal cosine;
	MAreal fResult;
	CTowTruck *pToCopy;
	CTowTruck *from;
	CTowTruck *p;
	IVehicle *from;
}

void CTowTruck::TruckUnHook() {}

void CTowTruck::PostCollisionCallBack(PHbaseObj *object, PHbaseObj *collidedObject, PHcollisionFrameInfo *collisionFrameInfo, MAv3 *impulse) {
	MAint ud;
	CAutoPtr<IVehicle,int> piVehicle;
	sSimpleYesNoQuestion<eMsgCanYouBeTowed,false> msg;
	MAreal result;
	MAv4 vel;
	MAreal result;
	MAreal result;
	MAm4 mymat;
	MAm4 yourmat;
	MAreal result;
	MAreal result;
	MAreal result;
}

void CreateInPlace_CTank(void *pmemory) {
	void *place;
}

void CTank::~CTank(int __in_chrg) {}

void CTank::UpdatePoweredJoints() {
	CTank *this;
	float alloweddifference;
	float &desiredpos;
	IVehicleDamagePart *pDP;
	PHmulti *pMulti;
	PHobject *pObj;
	MAreal jpos;
	float desiredpos;
	float alloweddifference;
	float actualpos;
	CTank *this;
	float dif;
	CTank *this;
	float alloweddifference;
	float &desiredpos;
	IVehicleDamagePart *pDP;
	PHmulti *pMulti;
	PHobject *pObj;
	MAreal jpos;
	float desiredpos;
	float alloweddifference;
	float actualpos;
	CTank *this;
	float dif;
}

void CTank::CoreInitialise1(CAutoPtr<const IVehicleSpecification,int> piSpecification) {
	CNewVehicleHierarchyWalker walker;
	uint128_t t1;
	uint128_t t2;
	CNewVehicleHierarchyWalker *this;
	CNewVehicleHierarchyWalker *this;
	CNewVehicleHierarchyWalker *this;
	uint skip;
	CNewVehicleHierarchyWalker *this;
	SNewVehicleHierarchyMovingPart *pDParts;
	uint128_t t1;
	uint128_t t2;
	CNewVehicleHierarchyWalker *this;
	CNewVehicleHierarchyWalker *this;
	CNewVehicleHierarchyWalker *this;
	uint skip;
	CNewVehicleHierarchyWalker *this;
	SNewVehicleHierarchyMovingPart *pDParts;
	uint128_t t1;
	uint128_t t2;
}

void CTank::CoreInitialise2(CAutoPtr<const IVehicleSpecification,int> piSpecification) {
	eVehicleControl pri;
	CTank *rhs;
	CTank *from;
	CTank *p;
	CTank *pToCopy;
	CTank *from;
	CTank *p;
	IVehicle *from;
	MAv4 *this;
	IVehicleDamagePart *pDP;
	PHobject *pObj;
	IVehicleDamagePart *pDP;
	PHobject *pObj;
}

void CTank::SendVehicleMessage(IVehicleMessage &msg) {
	PHobject *pObj;
	sVehicleMessage *this;
}

void CTank::FireGun() {
	CAutoPtr<const IVehicleSpecification,int> piSpec;
	MAm4 guntrans;
	PHobject *pGunObj;
	uint128_t t1;
	uint128_t t2;
	PHobject *pObj;
	MAv3 recoilpos;
	MAv3 recoil;
	MAv3 *this;
	MAv3 *this;
	MAreal dummy;
}

void CInputMap_Tank::DefineInputMap(CAutoPtr<IRegisterInputMap,int> piInputMap, GAMEPAD_ID ePadID) {}

void sCustomCar::Apply(cVehicleProperties *pProps, cVehicleProperties *pBase, bool ispremodded) {
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	uint i;
	uint32 bit;
	uint i;
	sCustomCar *this;
	ePhysicalKitPart part;
	cVehicleProperties *this;
	float factor;
	cVehicleProperties *this;
	sCustomCar *this;
	eTuningPart part;
	cVehicleProperties *this;
}

bool sCustomCar::HasPart(eVPropID group, eGarageOptionFlags part) {
	sCustomCar *this;
	sCustomCar *this;
	sCustomCar *this;
	sCustomCar *this;
	sCustomCar *this;
	sCustomCar *this;
	sCustomCar *this;
	sCustomCar *this;
	sCustomCar *this;
	sCustomCar *this;
	sCustomCar *this;
	sCustomCar *this;
}

void sCustomCar::AddPart(eVPropID group, eGarageOptionFlags part) {
	sCustomCar *this;
	sCustomCar *this;
	sCustomCar *this;
	sCustomCar *this;
	sCustomCar *this;
	sCustomCar *this;
	sCustomCar *this;
	sCustomCar *this;
	sCustomCar *this;
	sCustomCar *this;
	sCustomCar *this;
	sCustomCar *this;
	sCustomCar *this;
	sCustomCar *this;
	sCustomCar *this;
	sCustomCar *this;
	sCustomCar *this;
	sCustomCar *this;
	sCustomCar *this;
	sCustomCar *this;
}

void CTankBehaviour_InputMap::Step() {
	STankManipulationPacket pkt;
}

CVO3Manager* CVO3Manager::CVO3Manager() {
	VehicleDataManagerBase<IChunkDataManager,12,IChunkDataModule> *this;
	IChunkDataManager *this;
	IInterface *this;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_map<tVehicleModelUID,void *,12,less<tVehicleModelUID>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,void *>,12,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,void *>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,void *>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,void *>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,void *>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,void *>,12,ri::fuz_container_failure_policy> *this;
}

void CVO3Manager::RemoveVO3(void *pData) {
	tVehicleModelUID tuid;
	fixed_map<tVehicleModelUID,void *,12,less<tVehicleModelUID>,ri::fuz_container_failure_policy> *this;
	tVehicleModelUID &key;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
}

void CInputModifier_DigitalSteer<RemappedInput, RemappedInput>::Step() {
	float maxSlew;
	CInputModifier_Scale<CInputModifier_TwoButtonsToStick<RemappedInput,RemappedInput> > *this;
	CInputModifier_TwoButtonsToStick<RemappedInput,RemappedInput> *this;
	RemappedInput *this;
	RemappedInput *this;
	CAutoPtr<const Input_impl,int> *this;
	CInputModifier_Scale<CInputModifier_TwoButtonsToStick<RemappedInput,RemappedInput> > *this;
	float fValue;
	CInputModifier_TwoButtonsToStick<RemappedInput,RemappedInput> *this;
}

CAllocation* NHamsterInput::CAllocation::CAllocation() {}

CAllocation* ri::singleton<NHamsterInput::CAllocation>::create_node() {
	CAllocation *result;
}

void CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput>::Step() {
	float maxSlew;
	CInputModifier_Scale<CInputModifier_TwoButtonsToStick<RemappedInput,RemappedInput> > *this;
	CInputModifier_TwoButtonsToStick<RemappedInput,RemappedInput> *this;
	RemappedInput *this;
	RemappedInput *this;
	CAutoPtr<const Input_impl,int> *this;
	CInputModifier_Scale<CInputModifier_TwoButtonsToStick<RemappedInput,RemappedInput> > *this;
	float fValue;
	CInputModifier_TwoButtonsToStick<RemappedInput,RemappedInput> *this;
}

CAutoPtr<IChunkDataModule,int> VehicleDataManagerBase<IChunkDataManager, 12, IChunkDataModule>::CreateModule() {
	EFactoryType eFactoryType;
	creator_function_return_type p;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<IChunkDataModule,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<IChunkDataModule,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<IChunkDataModule,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,12,ri::fuz_container_failure_policy> *this;
}

void VehicleDataManagerBase<IChunkDataManager, 12, IChunkDataModule>::DeleteModule(CAutoPtr<IChunkDataModule,int> &rpiModule) {
	CAutoPtr<IChunkDataModule,int> &__val;
	CAutoPtr<IChunkDataModule,int> &__val;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	CAutoPtr<IChunkDataModule,int> &rhs;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	CAutoPtr<IChunkDataModule,int> &rpiObject;
	CAutoPtr<IChunkDataModule,int> &r;
	IChunkDataModule *pPointer;
	ECageType eCage;
	ECageType eCage;
	IChunkDataModule *ptr;
}

CTowTruck* hamster::SHamsterNew<CTowTruck>::New() {}

CTank* hamster::SHamsterNew<CTank>::New() {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CInputMap_Tank::~CInputMap_Tank(int __in_chrg) {
	CGetInput_Stick *this;
	TValueType *i;
	fixed_vector<hamster::CAutoPtr<IInput,int>,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<IInput,int>,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<IInput,int>,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<IInput,int>,16,ri::fuz_container_failure_policy> *this;
	size_t index;
	CAutoPtr<IInput,int> &r;
	fixed_vector<hamster::CAutoPtr<IInput,int>,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<IInput,int>,16,ri::fuz_container_failure_policy> *this;
	size_t size;
	TValueType *i;
	size_t index;
	CAutoPtr<IInput,int> &r;
	size_t size;
	IDefineInputMap *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void CVO3Manager::~CVO3Manager(int __in_chrg) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	VehicleDataManagerBase<IChunkDataManager,12,IChunkDataModule> *this;
	int __in_chrg;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	int __in_chrg;
	IChunkDataManager *this;
	IInterface *this;
	int __in_chrg;
}

deleter_node*& ri_detail::singleton::deleter_list_begin() {}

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

void IChunkDataManager::ModuleActive() {}

void IChunkDataManager::ModuleInactive() {}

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

IVehicle* IVehicle::IVehicle() {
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

CTowTruck* CTowTruck::CTowTruck() {}

SSizeAndAlignment CTowTruck::GetReplaySnapshotSizeAndAlignment() {}

void CTowTruck::SaveReplaySnapshot(void *pBuffer, unsigned int nSize) {}

void CTowTruck::RestoreReplaySnapshot(void *pData, void *pData2, float frac) {}

void CTowTruck::SetNetworkWrapper(cNetworkVehicleTransmitterWrapper *pWrap) {}

void CTowTruck::SetNetworkHandle(unsigned int handle) {}

unsigned int CTowTruck::GetNetworkHandle() {}

void CTowTruck::SetCustomCarData(sCustomCar *pChav, cVehicleProperties *pProps, void *pBuffer) {}

sCustomCar* CTowTruck::GetCustomCarData() {}

cVehicleProperties* CTowTruck::GetVehicleProperties() {}

void CTowTruck::RestoreDamage(void *creationdata) {}

void CTowTruck::ResetDamage() {}

void CTowTruck::SetTint(uint32 colour) {}

uint32 CTowTruck::GetTint() {}

void CTowTruck::SetIValue(eIValue val, float f) {}

void CTowTruck::ApplyImpulseAtCOG(MAv4ref impulse, MAv4ref torque) {}

void CTowTruck::ApplyImpulseAtPoint(MAv4ref impulse, MAv4ref point) {}

void CTowTruck::ApplyPhysicsState(cMaskedSnapshot *pState) {}

bool CTowTruck::IsUnderForcedControls() {}

void CTowTruck::ForceControls(bool onoff, SVehicleManipulationPacket *ppkt) {}

MAreal CTowTruck::GetHornVolume() {}

void CTowTruck::PostPhysicsStep() {}

void CTowTruck::Draw(CAutoPtr<IViewport_Draw,int> piVP) {}

void CTowTruck::SetLodHint(ELodHint eLodHint) {}

ELodHint CTowTruck::GetLodHint() {}

ELodType CTowTruck::HowWereYouDrawn() {}

bool CTowTruck::SetPhysicsState(eVehicleMainPhysicsState in) {}

bool CTowTruck::MakeStatic() {}

bool CTowTruck::MakeDynamic() {}

bool CTowTruck::MakeInfiniteMass() {}

SSizeAndAlignment CTowTruck::GetCreationDataSizeAndAlignment(uint32 flags) {}

void CTowTruck::SaveCreationData(void *pBuffer, unsigned int nSize, uint32 flags) {}

size_t CTowTruck::GetCreationDataSize() {}

uint32 CTowTruck::GetCreationDataVersion() {}

MAreal CTowTruck::QueryVehicleDamage(bool undriveablefull) {}

MAreal CTowTruck::QueryVehicleDamageInternal() {}

eVehicleDeathState CTowTruck::QueryVehicleDeathState() {}

void CTowTruck::ForceBreakdown() {}

IVehicleDamagePart* CTowTruck::GetDamagePart(int32 index) {}

IVehicleMovingPart* CTowTruck::GetMovingPart(int32 index) {}

bool CTowTruck::IsWheelShot(eWheelIndex i) {}

bool CTowTruck::IsWheelDetached(eWheelIndex i) {}

MAv4 CTowTruck::GetWheelContactPosition(eWheelIndex i) {}

MAv4 CTowTruck::GetWheelCentrePosition(eWheelIndex i) {}

MAv4 CTowTruck::GetDamageWheelContactPosition(eWheelIndex i) {}

void CTowTruck::MoveAMovingPart(int32 index, MAm4 &T, bool bOverride, bool bID) {}

void CTowTruck::ForceDPStateChange(int32 dpid, eState newstate, PHobject *pLinkMeInstead, bool nofragments) {}

void CTowTruck::GetFlattenedPartTransform(int32 partindex, MAm4 &out) {}

float CTowTruck::GetDoorOpenPosition(int32 partID, ePartSubType partST, bool &isheoff, sDoorAnimationState *pDoorAnimationState) {}

bool CTowTruck::IsDoorBlocked(ePartSubType stype, float atposition) {}

uint CTowTruck::ExpandedBoundingBoxCheck(float scale, PHWorlCollisionResult *resultlist, MAint maxresults) {}

bool CTowTruck::IsImmobilised() {}

bool CTowTruck::IsDead() {}

float CTowTruck::GetVehicleWidth() {}

MAv3 CTowTruck::GetVehicleSize() {}

float CTowTruck::GetVehicleChassisBaseHeight() {}

void CTowTruck::SendVehicleMessage(IVehicleMessage &msg) {
	sVehicleMessage *this;
}

bool CTowTruck::RegisterBulletHit(MAv4 &hitpoint, MAv4 &hitnorm, float distance, float d1, float d2, float d3) {}

void CTowTruck::Kaboom() {}

bool CTowTruck::ReleaseRTModel(MAv4 &refpos) {}

uint CTowTruck::NumRTModelsHeld() {}

void* CTowTruck::BulletHolder() {}

uint CTowTruck::BulletsHeld() {}

void CTowTruck::ReleaseBulletHolder() {}

bool CTowTruck::ReleaseDamageSectionHolder() {}

bool CTowTruck::ReleaseMovingPartHolder() {}

bool CTowTruck::ReleaseAnimatingPanelManager() {}

bool CTowTruck::ReleaseCollisionShape() {}

void CTowTruck::ActivateLamp(ePartSubType type, bool b, bool o) {}

void CTowTruck::DisableBrakeSound(bool b) {}

void CTowTruck::SetEngineTweak(float f) {}

void CTowTruck::SetTractionTweak(float f) {}

CAutoPtr<IHandling,int> CTowTruck::GetHandling() {}

void CTowTruck::GetSoundData(VEHICLE_SOUND_DATA2 &soundData) {}

void CTowTruck::SetDriver(CAutoPtr<ICharacter,int> driver, bool bCanBeDetached) {}

CAutoPtr<ICharacter,int> CTowTruck::GetDriver() {}

bool CTowTruck::AddPassenger(CAutoPtr<ICharacter,int> piChar, bool bCanBeDetached) {}

bool CTowTruck::RemovePassenger(CAutoPtr<ICharacter,int> piChar) {}

uint CTowTruck::GetPassengers(CAutoPtr<ICharacter,int> *pCharacters, uint max) {}

CAutoPtr<ICharacter,int> CTowTruck::GetPassenger(EVehicleDoor passengerDoor) {}

void CTowTruck::ForcePark(bool b) {}

CAutoPtr<const IVehicleSpecification,int> CTowTruck::GetSpecification() {}

eVehiclePriority CTowTruck::GetPhysicsPriority() {}

eVehiclePriority CTowTruck::GetRenderingPriority() {}

eVehiclePriority CTowTruck::SFXRenderingPriority() {}

bool CTowTruck::DissolveMulti(bool b) {}

PHmulti* CTowTruck::GetMulti() {}

void CTowTruck::SetOverrideIVehicle(CAutoPtr<IVehicle,int> piProxy) {}

bool CTowTruck::GetBoundingBoxHack(MAv4 &hack) {
	uint128_t t1;
	uint128_t t2;
}

void CTowTruck::SetPhysicsPriority(eVehiclePriority pri) {}

void CTowTruck::SetRenderingPriority(eVehiclePriority pri) {}

void CTowTruck::SetCollisionGroup(uint32 grp) {}

void CTowTruck::SetCollisionLineCheckFlags(uint32 flags) {}

uint32 CTowTruck::GetCollisionGroup() {}

uint32 CTowTruck::GetCollisionLineCheckFlags() {}

void CTowTruck::UseAIOverrideHandling(eCheatSettings cheat) {}

void CTowTruck::UseRecordedVehiclePhysics(bool onoff) {}

void CTowTruck::InvincibleTyres(bool onoff) {}

MAv4 CTowTruck::GetPosition() {}

MAreal CTowTruck::GetHeading() {}

MAreal CTowTruck::GetSpeed() {}

MAv4 CTowTruck::GetVelocity() {}

MAreal CTowTruck::GetBoundingRadius() {}

MAreal CTowTruck::GetTopSpeed() {}

MAm4 CTowTruck::GetMatrix() {}

float CTowTruck::movingObjectWidth() {}

float CTowTruck::movingObjectLength() {}

float CTowTruck::movingObjectHeight() {}

bool CTowTruck::IncPhysicalChildren() {}

void CTowTruck::DecPhysicalChildren() {}

cMutableCollisionShape* CTowTruck::GetDefaultMutableCollisionShape() {}

void CTowTruck::SwapCollisionShape(cMutableCollisionShape *pShape) {}

void CTowTruck::ResetCollisionShape() {}

cMutableCollisionShape* CTowTruck::GetCollisionShape() {}

void CTowTruck::TruckSendVehicleManipulationPacket() {}

void CTowTruck::TrailerVetManipulationPacket() {}

void CTowTruck::TruckContact() {}

bool CTowTruck::CanHook() {}

bool CTowTruck::Hooked() {}

void CTowTruck::TrailerHookup() {}

void CTowTruck::TrailerUnHook() {}

MAv4 CTowTruck::GetHookPos() {}

void CTowTruck::RegisterCallback() {}

void CTowTruck::UnregisterCallback() {}

void CTowTruck::Initialise(CAutoPtr<IHandling,int> piHandling, CAutoPtr<const IVehicleSpecification,int> piSpecification) {}

void CTowTruck::Initialise(void *pData, CAutoPtr<IHandling,int> piHandling, CAutoPtr<const IVehicleSpecification,int> piSpecification) {}

void CTowTruck::Step(uint i) {}

void CTowTruck::SaveCreationDataInternal(void *ptr) {}

void CTowTruck::Explode() {}

uint CTowTruck::GetPhysicsObjects(PHbaseObj **list, uint maxreturn) {}

CTank* CTank::CTank() {}

SSizeAndAlignment CTank::GetReplaySnapshotSizeAndAlignment() {}

void CTank::SaveReplaySnapshot(void *pBuffer, unsigned int nSize) {}

void CTank::RestoreReplaySnapshot(void *pData, void *pData2, float frac) {}

void CTank::SetNetworkWrapper(cNetworkVehicleTransmitterWrapper *pWrap) {}

void CTank::SetNetworkHandle(unsigned int handle) {}

unsigned int CTank::GetNetworkHandle() {}

void CTank::SetCustomCarData(sCustomCar *pChav, cVehicleProperties *pProps, void *pBuffer) {}

sCustomCar* CTank::GetCustomCarData() {}

cVehicleProperties* CTank::GetVehicleProperties() {}

void CTank::RestoreDamage(void *creationdata) {}

void CTank::ResetDamage() {}

void CTank::SetTint(uint32 colour) {}

uint32 CTank::GetTint() {}

void CTank::SetIValue(eIValue val, float f) {}

void CTank::ApplyImpulseAtCOG(MAv4ref impulse, MAv4ref torque) {}

void CTank::ApplyImpulseAtPoint(MAv4ref impulse, MAv4ref point) {}

void CTank::ApplyPhysicsState(cMaskedSnapshot *pState) {}

void CTank::SendManipulationPacket(SVehicleManipulationPacket &pkt) {}

bool CTank::IsUnderForcedControls() {}

void CTank::ForceControls(bool onoff, SVehicleManipulationPacket *ppkt) {}

MAreal CTank::GetHornVolume() {}

void CTank::PostPhysicsStep() {}

void CTank::Draw(CAutoPtr<IViewport_Draw,int> piVP) {}

void CTank::SetLodHint(ELodHint eLodHint) {}

ELodHint CTank::GetLodHint() {}

ELodType CTank::HowWereYouDrawn() {}

bool CTank::SetPhysicsState(eVehicleMainPhysicsState in) {}

bool CTank::MakeStatic() {}

bool CTank::MakeDynamic() {}

bool CTank::MakeInfiniteMass() {}

SSizeAndAlignment CTank::GetCreationDataSizeAndAlignment(uint32 flags) {}

void CTank::SaveCreationData(void *pBuffer, unsigned int nSize, uint32 flags) {}

size_t CTank::GetCreationDataSize() {}

uint32 CTank::GetCreationDataVersion() {}

MAreal CTank::QueryVehicleDamage(bool undriveablefull) {}

MAreal CTank::QueryVehicleDamageInternal() {}

eVehicleDeathState CTank::QueryVehicleDeathState() {}

void CTank::ForceBreakdown() {}

IVehicleDamagePart* CTank::GetDamagePart(int32 index) {}

IVehicleMovingPart* CTank::GetMovingPart(int32 index) {}

bool CTank::IsWheelShot(eWheelIndex i) {}

bool CTank::IsWheelDetached(eWheelIndex i) {}

MAv4 CTank::GetWheelContactPosition(eWheelIndex i) {}

MAv4 CTank::GetWheelCentrePosition(eWheelIndex i) {}

MAv4 CTank::GetDamageWheelContactPosition(eWheelIndex i) {}

void CTank::MoveAMovingPart(int32 index, MAm4 &T, bool bOverride, bool bID) {}

void CTank::ForceDPStateChange(int32 dpid, eState newstate, PHobject *pLinkMeInstead, bool nofragments) {}

void CTank::GetFlattenedPartTransform(int32 partindex, MAm4 &out) {}

float CTank::GetDoorOpenPosition(int32 partID, ePartSubType partST, bool &isheoff, sDoorAnimationState *pDoorAnimationState) {}

bool CTank::IsDoorBlocked(ePartSubType stype, float atposition) {}

uint CTank::ExpandedBoundingBoxCheck(float scale, PHWorlCollisionResult *resultlist, MAint maxresults) {}

bool CTank::IsImmobilised() {}

bool CTank::IsDead() {}

float CTank::GetVehicleWidth() {}

MAv3 CTank::GetVehicleSize() {}

float CTank::GetVehicleChassisBaseHeight() {}

bool CTank::RegisterBulletHit(MAv4 &hitpoint, MAv4 &hitnorm, float distance, float d1, float d2, float d3) {}

void CTank::Kaboom() {}

bool CTank::ReleaseRTModel(MAv4 &refpos) {}

uint CTank::NumRTModelsHeld() {}

void* CTank::BulletHolder() {}

uint CTank::BulletsHeld() {}

void CTank::ReleaseBulletHolder() {}

bool CTank::ReleaseDamageSectionHolder() {}

bool CTank::ReleaseMovingPartHolder() {}

bool CTank::ReleaseAnimatingPanelManager() {}

bool CTank::ReleaseCollisionShape() {}

void CTank::ActivateLamp(ePartSubType type, bool b, bool o) {}

void CTank::DisableBrakeSound(bool b) {}

void CTank::SetEngineTweak(float f) {}

void CTank::SetTractionTweak(float f) {}

CAutoPtr<IHandling,int> CTank::GetHandling() {}

void CTank::GetSoundData(VEHICLE_SOUND_DATA2 &soundData) {}

void CTank::SetDriver(CAutoPtr<ICharacter,int> driver, bool bCanBeDetached) {}

CAutoPtr<ICharacter,int> CTank::GetDriver() {}

bool CTank::AddPassenger(CAutoPtr<ICharacter,int> piChar, bool bCanBeDetached) {}

bool CTank::RemovePassenger(CAutoPtr<ICharacter,int> piChar) {}

uint CTank::GetPassengers(CAutoPtr<ICharacter,int> *pCharacters, uint max) {}

CAutoPtr<ICharacter,int> CTank::GetPassenger(EVehicleDoor passengerDoor) {}

void CTank::ForcePark(bool b) {}

CAutoPtr<const IVehicleSpecification,int> CTank::GetSpecification() {}

eVehiclePriority CTank::GetPhysicsPriority() {}

eVehiclePriority CTank::GetRenderingPriority() {}

eVehiclePriority CTank::SFXRenderingPriority() {}

bool CTank::DissolveMulti(bool b) {}

PHmulti* CTank::GetMulti() {}

void CTank::SetOverrideIVehicle(CAutoPtr<IVehicle,int> piProxy) {}

bool CTank::GetBoundingBoxHack(MAv4 &hack) {
	uint128_t t1;
	uint128_t t2;
}

void CTank::SetPhysicsPriority(eVehiclePriority pri) {}

void CTank::SetRenderingPriority(eVehiclePriority pri) {}

void CTank::SetCollisionGroup(uint32 grp) {}

void CTank::SetCollisionLineCheckFlags(uint32 flags) {}

uint32 CTank::GetCollisionGroup() {}

uint32 CTank::GetCollisionLineCheckFlags() {}

void CTank::UseAIOverrideHandling(eCheatSettings cheat) {}

void CTank::UseRecordedVehiclePhysics(bool onoff) {}

void CTank::InvincibleTyres(bool onoff) {}

MAv4 CTank::GetPosition() {}

MAreal CTank::GetHeading() {}

MAreal CTank::GetSpeed() {}

MAv4 CTank::GetVelocity() {}

MAreal CTank::GetBoundingRadius() {}

MAreal CTank::GetTopSpeed() {}

MAm4 CTank::GetMatrix() {}

float CTank::movingObjectWidth() {}

float CTank::movingObjectLength() {}

float CTank::movingObjectHeight() {}

bool CTank::IncPhysicalChildren() {}

void CTank::DecPhysicalChildren() {}

cMutableCollisionShape* CTank::GetDefaultMutableCollisionShape() {}

void CTank::SwapCollisionShape(cMutableCollisionShape *pShape) {}

void CTank::ResetCollisionShape() {}

cMutableCollisionShape* CTank::GetCollisionShape() {}

void CTank::TruckSendVehicleManipulationPacket() {}

void CTank::TrailerVetManipulationPacket() {}

void CTank::TruckContact() {}

bool CTank::CanHook() {}

bool CTank::Hooked() {}

void CTank::TrailerHookup() {}

void CTank::TrailerUnHook() {}

MAv4 CTank::GetHookPos() {
	uint128_t t1;
	uint128_t t2;
}

void CTank::RegisterCallback() {}

void CTank::UnregisterCallback() {}

void CTank::Initialise(CAutoPtr<IHandling,int> piHandling, CAutoPtr<const IVehicleSpecification,int> piSpecification) {}

void CTank::Initialise(void *pData, CAutoPtr<IHandling,int> piHandling, CAutoPtr<const IVehicleSpecification,int> piSpecification) {}

void CTank::SendTankManipulationPacket(STankManipulationPacket &pkt) {}

float CTank::LimitSetPoint(float max, float min, float actualpos, float alloweddifference, float desiredpos) {
	float dif;
}

void CTank::UpdateSetPoint(eFancyParts part, float max, float min, float alloweddifference, float &desiredpos) {
	IVehicleDamagePart *pDP;
	PHobject *pObj;
	PHmulti *pMulti;
	MAreal jpos;
	CTank *this;
	float max;
	float min;
	float actualpos;
	float alloweddifference;
	float desiredpos;
	float dif;
}

void CTank::Step(uint i) {}

void CTank::SaveCreationDataInternal(void *ptr) {}

void CTank::Explode() {}

uint CTank::GetPhysicsObjects(PHbaseObj **list, uint maxreturn) {}

void CTank::PostCollisionCallBack(PHbaseObj *object, PHbaseObj *collidedObject, PHcollisionFrameInfo *collisionFrameInfo, MAv3 *impulse) {}

CAutoPtr<IStickInput,int> hamster::CAutoPtr<IStickInput, int> NHamsterInput::CGetInput_Stick::operator()<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> > >(CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>,CInputModifier_DigitalSteer<RemappedInput,RemappedInput> > &input) {
	CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>,CInputModifier_DigitalSteer<RemappedInput,RemappedInput> > &input;
	fixed_vector<hamster::CAutoPtr<IInput,int>,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<IInput,int>,16,ri::fuz_container_failure_policy> *this;
}

CAutoPtr<IButtonInput,int> hamster::CAutoPtr<IButtonInput, int> NHamsterInput::CGetInput_Button::operator()<CInputModifier_Scale<RemappedInput> >(CInputModifier_Scale<RemappedInput> &input) {
	CInputModifier_Scale<RemappedInput> &input;
	fixed_vector<hamster::CAutoPtr<IInput,int>,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<IInput,int>,16,ri::fuz_container_failure_policy> *this;
}

CAutoPtr<IStickInput,int> hamster::CAutoPtr<IStickInput, int> NHamsterInput::CGetInput_Stick::operator()<CInputModifier_AnalogueSteer<RemappedInput> >(CInputModifier_AnalogueSteer<RemappedInput> &input) {
	CInputModifier_AnalogueSteer<RemappedInput> &input;
	fixed_vector<hamster::CAutoPtr<IInput,int>,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<IInput,int>,16,ri::fuz_container_failure_policy> *this;
}

void sCustomCar::Reset() {
	uint i;
}

void sCustomCar::Enforce() {}

CTankBehaviour_InputMap* CTankBehaviour_InputMap::CTankBehaviour_InputMap() {
	IVehicleBehaviour_InputMap *this;
	IInterface *this;
}

void CTankBehaviour_InputMap::~CTankBehaviour_InputMap(int __in_chrg) {
	SHamsterDelete d;
	IVehicleBehaviour_InputMap *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void CTankBehaviour_InputMap::Initialise(CVehicleManipulator piVehicle, CAutoPtr<const IInputMap,int> piInputMap) {
	creator_function_return_type p;
}

void CVO3Module::~CVO3Module(int __in_chrg) {
	IChunkDataModule *this;
	SDataModule *this;
}

CVO3Module* CVO3Module::CVO3Module() {
	IChunkDataModule *this;
}

void CVO3Module::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {}

void CVO3Module::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {}

void CVO3Module::UnRegisterData() {}

bool CVO3Module::AreYouDoneYet() {}

uint32 CVO3Module::GetChunkID() {}

pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<tVehicleModelUID, void *, 12, less<tVehicleModelUID>, ri::fuz_container_failure_policy>::equal_range(tVehicleModelUID &key) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<tVehicleModelUID,void *,12,less<tVehicleModelUID>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,void *>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,void *>,12,ri::fuz_container_failure_policy> *this;
	fixed_map<tVehicleModelUID,void *,12,less<tVehicleModelUID>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,void *>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,void *>,12,ri::fuz_container_failure_policy> *this;
	tVehicleModelUID &__y;
	tVehicleModelUID &__x;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

void*& fuz::fixed_map<tVehicleModelUID, void *, 12, less<tVehicleModelUID>, ri::fuz_container_failure_policy>::operator[](tVehicleModelUID &key) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	tVehicleModelUID &__a;
	fixed_list<pair<const tVehicleModelUID,void *>,12,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *at_prev;
	fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const tVehicleModelUID,void *>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const tVehicleModelUID,void *>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<pair<const tVehicleModelUID,void *>,fuz::fixed_list_node_pointers> *to;
	void *place;
}

void CVO3Manager::AddVO3(void *pData) {
	tVehicleModelUID tuid;
}

pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<tVehicleModelUID, void *, 12, less<tVehicleModelUID>, ri::fuz_container_failure_policy>::equal_range(tVehicleModelUID &key) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<tVehicleModelUID,void *,12,less<tVehicleModelUID>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,void *>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,void *>,12,ri::fuz_container_failure_policy> *this;
	fixed_map<tVehicleModelUID,void *,12,less<tVehicleModelUID>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,void *>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,void *>,12,ri::fuz_container_failure_policy> *this;
	tVehicleModelUID &__y;
	tVehicleModelUID &__x;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

void* CVO3Manager::GetVO3Data(tVehicleModelUID tuid) {
	tVehicleModelUID *temp;
	fixed_map<tVehicleModelUID,void *,12,less<tVehicleModelUID>,ri::fuz_container_failure_policy> *this;
	tVehicleModelUID &key;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
}

void CVSCTModule::~CVSCTModule(int __in_chrg) {
	IChunkDataModule *this;
	SDataModule *this;
}

CVSCTModule* CVSCTModule::CVSCTModule() {
	IChunkDataModule *this;
}

void CVSCTModule::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {}

void CVSCTModule::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {}

void CVSCTModule::UnRegisterData() {}

bool CVSCTModule::AreYouDoneYet() {}

uint32 CVSCTModule::GetChunkID() {}

CVSCTManager* CVSCTManager::CVSCTManager() {
	VehicleDataManagerBase<IChunkDataManager,1,IChunkDataModule> *this;
	IChunkDataManager *this;
	IInterface *this;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,1,ri::fuz_container_failure_policy> *this;
}

void CVSCTManager::AddVSCT(void *pData) {}

void CVSCTManager::RemoveVSCT(void *pData) {}

uint CVSCTManager::GetNumEntries() {}

tVSCTEntry* CVSCTManager::GetVSCTEntry(tVehicleModelUID tvuidin) {
	tVehicleModelUID tvuid;
}

CInputModifier_AnalogueSteer<RemappedInput> CInputModifier_AnalogueSteer<RemappedInput> InputModifier_AnalogueSteer<RemappedInput>(RemappedInput &stick) {
	CInputModifier_AnalogueSteer<RemappedInput> *this;
	RemappedInput &steer;
	RemappedInput *this;
	CAutoPtr<const Input_impl,int> *this;
}

CInputModifier_DigitalSteer<RemappedInput,RemappedInput> CInputModifier_DigitalSteer<RemappedInput, RemappedInput> InputModifier_DigitalSteer<RemappedInput, RemappedInput>(RemappedInput &left, RemappedInput &right) {
	CInputModifier_DigitalSteer<RemappedInput,RemappedInput> *this;
	CInputModifier_Scale<CInputModifier_TwoButtonsToStick<RemappedInput,RemappedInput> > *this;
	CInputModifier_Scale<CInputModifier_TwoButtonsToStick<RemappedInput,RemappedInput> > *this;
	float fValue;
	CInputModifier_TwoButtonsToStick<RemappedInput,RemappedInput> *this;
}

CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>,CInputModifier_DigitalSteer<RemappedInput,RemappedInput> > CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> > InputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> >(CInputModifier_AnalogueSteer<RemappedInput> &first, CInputModifier_DigitalSteer<RemappedInput,RemappedInput> &second) {
	CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>,CInputModifier_DigitalSteer<RemappedInput,RemappedInput> > *this;
}

void ri::singleton<NHamsterInput::CAllocation>::destroy_node() {}

CInputModifier_Scale<RemappedInput> CInputModifier_Scale<RemappedInput> InputModifier_Scale<RemappedInput>(RemappedInput &input, float fScale) {
	CInputModifier_Scale<RemappedInput> *this;
}

creator_function_return_type hamster::CHamsterObjectCreator<CTowTruck, IVehicle>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<CTank, IVehicle>::Create() {}

creator_function_return_type hamster::CCagedObjectCreator<CInputMap_Tank, IDefineInputMap, 27>::Create() {}

creator_function_return_type hamster::CCagedObjectCreator<CTankBehaviour_InputMap, IVehicleBehaviour_InputMap, 27>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<CVO3Manager, CVO3Manager>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<CVO3Module, IChunkDataModule>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<CVSCTManager, CVSCTManager>::Create() {
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,1,ri::fuz_container_failure_policy> *this;
}

creator_function_return_type hamster::CHamsterObjectCreator<CVSCTModule, IChunkDataModule>::Create() {}

CAutoPtr<IChunkDataModule,int> VehicleDataManagerBase<IChunkDataManager, 1, IChunkDataModule>::CreateModule() {
	EFactoryType eFactoryType;
	creator_function_return_type p;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<IChunkDataModule,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<IChunkDataModule,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<IChunkDataModule,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,1,ri::fuz_container_failure_policy> *this;
}

void VehicleDataManagerBase<IChunkDataManager, 1, IChunkDataModule>::DeleteModule(CAutoPtr<IChunkDataModule,int> &rpiModule) {
	CAutoPtr<IChunkDataModule,int> &__val;
	CAutoPtr<IChunkDataModule,int> &__val;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	CAutoPtr<IChunkDataModule,int> &rhs;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	CAutoPtr<IChunkDataModule,int> &rpiObject;
	CAutoPtr<IChunkDataModule,int> &r;
	IChunkDataModule *pPointer;
	ECageType eCage;
	ECageType eCage;
	IChunkDataModule *ptr;
}

void CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> >::Step() {
	CInputModifier_AnalogueSteer<RemappedInput> *this;
	float maxSlew;
	RemappedInput *this;
	RemappedInput *this;
	CAutoPtr<const Input_impl,int> *this;
}

void ri_detail::singleton::delete_all() {
	deleter_node *p;
	deleter_type del;
}

void* NHamsterInput::CAllocation::Allocate(unsigned int n) {
	void *pAddress;
	Allocator<16,80,4> *this;
	Allocator<16,80,4> *this;
	MemoryBlocks<16,80,4> *this;
	MemoryBlocks<16,80,4> *this;
	MemoryBlocks<16,80,4> *this;
	MemoryBlocks<16,80,4> *this;
	Allocator<32,32,4> *this;
	Allocator<32,32,4> *this;
	MemoryBlocks<32,32,4> *this;
	MemoryBlocks<32,32,4> *this;
	MemoryBlocks<32,32,4> *this;
	MemoryBlocks<32,32,4> *this;
	Allocator<64,64,4> *this;
	Allocator<64,64,4> *this;
	MemoryBlocks<64,64,4> *this;
	MemoryBlocks<64,64,4> *this;
	MemoryBlocks<64,64,4> *this;
	MemoryBlocks<64,64,4> *this;
}

void IChunkDataModule::RegisterData() {}

void IChunkDataModule::~IChunkDataModule(int __in_chrg) {
	SDataModule *this;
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

void NHamsterInput::CStickWrapper<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> > >::~CStickWrapper(int __in_chrg) {
	IStickInput *this;
	IInput *this;
	IInterface *this;
	void *address;
}

CAllocation& ri::singleton<NHamsterInput::CAllocation>::get() {}

void NHamsterInput::CButtonWrapper<CInputModifier_Scale<RemappedInput> >::~CButtonWrapper(int __in_chrg) {
	IButtonInput *this;
	IInput *this;
	IInterface *this;
	void *address;
}

void NHamsterInput::CStickWrapper<CInputModifier_AnalogueSteer<RemappedInput> >::~CStickWrapper(int __in_chrg) {
	IStickInput *this;
	IInput *this;
	IInterface *this;
	void *address;
}

void CVSCTManager::~CVSCTManager(int __in_chrg) {
	VehicleDataManagerBase<IChunkDataManager,1,IChunkDataModule> *this;
	int __in_chrg;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	int __in_chrg;
	IChunkDataManager *this;
	IInterface *this;
	int __in_chrg;
}

void void hamster::SHamsterDelete::operator()<IVehicleBehaviour_InputMap>(IVehicleBehaviour_InputMap *pPointer) {
	ECageType eCage;
	IVehicleBehaviour_InputMap *ptr;
	ECageType eCage;
}

float NHamsterInput::CStickWrapper<CInputModifier_AnalogueSteer<RemappedInput> >::GetValue() {}

void NHamsterInput::CStickWrapper<CInputModifier_AnalogueSteer<RemappedInput> >::Step() {
	CInputModifier_AnalogueSteer<RemappedInput> *this;
	float maxSlew;
	RemappedInput *this;
	RemappedInput *this;
	CAutoPtr<const Input_impl,int> *this;
}

float NHamsterInput::CButtonWrapper<CInputModifier_Scale<RemappedInput> >::GetValue() {
	float fValue;
}

void NHamsterInput::CButtonWrapper<CInputModifier_Scale<RemappedInput> >::Step() {}

bool NHamsterInput::CButtonWrapper<CInputModifier_Scale<RemappedInput> >::IsPressed() {}

float NHamsterInput::CStickWrapper<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> > >::GetValue() {
	float fSecond;
	float fFirst;
	float &__b;
	float &__b;
}

void NHamsterInput::CStickWrapper<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> > >::Step() {}

void NHamsterInput::CAllocation::Deallocate(void *address) {
	bool deallocated;
	Allocator<16,80,4> *this;
	void *address;
	void *address;
	Allocator<16,80,4> *this;
	MemoryBlocks<16,80,4> *this;
	void *pointer;
	unsigned int end;
	unsigned int begin;
	unsigned int address;
	MemoryBlocks<16,80,4> *this;
	MemoryBlocks<16,80,4> *this;
	MemoryBlocks<16,80,4> *this;
	void *address;
	MemoryBlocks<16,80,4> *this;
	MemoryBlocks<16,80,4> *this;
	MemoryBlocks<16,80,4> *this;
	MemoryBlocks<16,80,4> *this;
	Allocator<32,32,4> *this;
	void *address;
	void *address;
	Allocator<32,32,4> *this;
	MemoryBlocks<32,32,4> *this;
	void *pointer;
	unsigned int end;
	unsigned int begin;
	unsigned int address;
	MemoryBlocks<32,32,4> *this;
	MemoryBlocks<32,32,4> *this;
	MemoryBlocks<32,32,4> *this;
	void *address;
	MemoryBlocks<32,32,4> *this;
	MemoryBlocks<32,32,4> *this;
	MemoryBlocks<32,32,4> *this;
	MemoryBlocks<32,32,4> *this;
	Allocator<64,64,4> *this;
	void *address;
	void *address;
	Allocator<64,64,4> *this;
	MemoryBlocks<64,64,4> *this;
	void *pointer;
	unsigned int end;
	unsigned int begin;
	unsigned int address;
	MemoryBlocks<64,64,4> *this;
	MemoryBlocks<64,64,4> *this;
	MemoryBlocks<64,64,4> *this;
	void *address;
	MemoryBlocks<64,64,4> *this;
	MemoryBlocks<64,64,4> *this;
	MemoryBlocks<64,64,4> *this;
	MemoryBlocks<64,64,4> *this;
}

bool in_range__H1ZUi_15fixed_allocatorRCX01N21_b(unsigned int &test, unsigned int &begin, unsigned int &end) {}

void _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Source_Vehicles.cppnLaaaa() {}
