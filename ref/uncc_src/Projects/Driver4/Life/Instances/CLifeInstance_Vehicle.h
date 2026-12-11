// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_INSTANCES_CLIFEINSTANCE_VEHICLE_H
#define PROJECTS_DRIVER4_LIFE_INSTANCES_CLIFEINSTANCE_VEHICLE_H

// warning: multiple differing types with the same name (size not equal)
typedef struct {
	short int __delta;
	short int __index;
	void *__pfn;
	short int __delta2;
} __vtbl_ptr_type;

struct ISaveCreationData : IInterface {
	ISaveCreationData& operator=();
	ISaveCreationData();
	ISaveCreationData();
	/* vtable[1] */ virtual ISaveCreationData(ISaveCreationData*, int, void);
	/* vtable[2] */ virtual SSizeAndAlignment GetCreationDataSizeAndAlignment();
	/* vtable[3] */ virtual void SaveCreationData();
};

struct ILifeAtom_HasCreationData : ILifeInstance, ISaveCreationData {
};

struct ISpoolableMissionObject : IInterface {
	ISpoolableMissionObject& operator=();
	ISpoolableMissionObject();
	ISpoolableMissionObject();
	/* vtable[1] */ virtual ISpoolableMissionObject(ISpoolableMissionObject*, int, void);
	/* vtable[2] */ virtual bool Create();
	/* vtable[3] */ virtual void Delete();
	/* vtable[4] */ virtual bool IsCoreCreatePossible();
	/* vtable[5] */ virtual void CoreCreate();
	/* vtable[6] */ virtual void CoreDelete();
	/* vtable[7] */ virtual void SetUnowned();
	/* vtable[8] */ virtual bool IsOwned();
	/* vtable[9] */ virtual int GetOwnerLifeEventID();
	/* vtable[10] */ virtual void SetOwnerLifeEventID();
	/* vtable[11] */ virtual bool IsWorldObjectCreated();
	/* vtable[12] */ virtual bool IsCreated();
	/* vtable[13] */ virtual CSpoolableMissionObject* GetSpoolHandler();
};

struct QueryGameInterface<IGetDamage> : IGetDamage, IQueryActorInterface {
};

struct QueryGameInterface<IVehicleStats> : IVehicleStats, IQueryActorInterface {
};

struct QueryGameInterface<ILightable> : ILightable, IQueryActorInterface {
};

struct QueryGameInterface<ISetMatrix> : ISetMatrix, IQueryActorInterface {
};

struct QueryGameInterface<IGetUID> : IGetUID, IQueryActorInterface {
};

struct VehicleInstanceActorInterfaces : QueryGameInterface<IGetPosition>, QueryGameInterface<IMovingObject>, QueryGameInterface<IGetDamage>, QueryGameInterface<IVehicleStats>, QueryGameInterface<ILightable>, QueryGameInterface<IGetPhysicsObject>, QueryGameInterface<ISetMatrix>, QueryGameInterface<IGetUID>, QueryGameInterface<IFelonyRegisteredObject> {
};

struct ILifeInstance_Vehicle : ISpoolableMissionObject, ILifeAtom_HasCreationData, VehicleInstanceActorInterfaces {
	ILifeInstance_Vehicle& operator=();
	ILifeInstance_Vehicle();
	ILifeInstance_Vehicle();
	/* vtable[1] */ virtual ILifeInstance_Vehicle(ILifeInstance_Vehicle*, int, void);
	/* vtable[14] */ virtual CAutoPtr<ILifeInstance_Vehicle,int> Initialise();
	/* vtable[15] */ virtual CAutoPtr<IVehicle,int> IVehiclePtr();
	/* vtable[16] */ virtual void Touch();
	/* vtable[17] */ virtual void Untouch();
	/* vtable[18] */ virtual void SetCreationDataForCreate();
	/* vtable[19] */ virtual eVehicleControl GetPhysicsPriority();
	/* vtable[20] */ virtual void SetPhysicsPriority();
	/* vtable[21] */ virtual void SetPhysicsState();
	/* vtable[22] */ virtual void SetMustangHandling();
	/* vtable[23] */ virtual bool GetSmashStuff();
	/* vtable[24] */ virtual void SetSmashStuff();
	/* vtable[25] */ virtual void SetDoesExplode();
	/* vtable[26] */ virtual void SoftSave();
	/* vtable[27] */ virtual void ApplySoftSave();
	/* vtable[28] */ virtual void MoveVehicle();
	/* vtable[29] */ virtual bool CreateAtSafePositionNearPoint();
	/* vtable[30] */ virtual void UpdateSpoolingPosition();
	/* vtable[31] */ virtual int GetVehicleType();
	/* vtable[32] */ virtual void SetResourceRequested();
	/* vtable[33] */ virtual void SetResourceUnrequested();
	/* vtable[34] */ virtual bool OwnedByAMission();
	/* vtable[35] */ virtual void AnimateVehiclePart();
	/* vtable[36] */ virtual void step();
	/* vtable[37] */ virtual unsigned int initialGameStepIndex();
	/* vtable[38] */ virtual MAv4& initialPosition();
	/* vtable[39] */ virtual MAv4& positionChangePerGameStep();
	/* vtable[40] */ virtual MAv4 position();
	/* vtable[41] */ virtual MAq orientation();
	/* vtable[42] */ virtual MAm4 matrix();
	/* vtable[43] */ virtual MAv4 doorAnimStartVehicleSpacePosition();
	/* vtable[44] */ virtual MAv4 doorAnimStartWorldSpacePosition();
	/* vtable[45] */ virtual float doorAnimStartVehicleSpaceHeading();
	/* vtable[46] */ virtual float doorAnimStartWorldSpaceHeading();
	/* vtable[47] */ virtual CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationPtr();
	/* vtable[48] */ virtual CAutoPtr<const IHandlingInternal,int> handlingInternalPtr();
	/* vtable[49] */ virtual float width();
	/* vtable[50] */ virtual float height();
	/* vtable[51] */ virtual float length();
};

struct CAutoPtr<CLifeInstance_Vehicle,int> {
	CLifeInstance_Vehicle *m_pPointer;
	
	CAutoPtr<CLifeInstance_Vehicle,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CLifeInstance_Vehicle,int>& operator=();
	CLifeInstance_Vehicle* operator->();
	CLifeInstance_Vehicle* operator CLifeInstance_Vehicle *();
	bool operator<();
};

struct CAutoPtr<ILifeEventCreationData,int> {
	ILifeEventCreationData *m_pPointer;
	
	CAutoPtr<ILifeEventCreationData,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ILifeEventCreationData,int>& operator=();
	ILifeEventCreationData* operator->();
	ILifeEventCreationData* operator ILifeEventCreationData *();
	bool operator<();
};

struct IHookupCallbackHandler : IInterface {
	IHookupCallbackHandler& operator=();
	IHookupCallbackHandler();
	IHookupCallbackHandler();
	/* vtable[1] */ virtual IHookupCallbackHandler(IHookupCallbackHandler*, int, void);
	/* vtable[2] */ virtual void HookupCallback();
};

// warning: multiple differing types with the same name (enum constant not equal)
enum ECreationMethod {
	ECreationMethod_UseCreationData = 0,
	ECreationMethod_UseSpoolHandler = 1,
	ECreationMethod_DoNotCreate = 2,
	ECreationMethod_SoftSave = 3
};

enum EMaintainDamageState {
	EMaintainDamageState_Never = 0,
	EMaintainDamageState_BufferUngrabbed = 1,
	EMaintainDamageState_BufferGrabbed = 2
};

// warning: multiple differing types with the same name (size not equal)
struct State {
	MAm4 m_matrix;
	MAv4 m_position;
	char m_creationData[256];
	float m_fISoftness;
	float m_fESoftness;
	float m_fBulletSofness;
	float m_fIFragility;
	int m_iTintValue;
	bool m_bInvincibleTyres;
	bool m_bMustangHandling;
	bool m_bCanSmashStuff;
	bool m_bBulletProofTyres;
	eVehicleControl m_ePhysicsPriority;
	eVehicleMainPhysicsState m_ePhysicsState;
	bool m_animatedPart[2];
	
	State& operator=();
	State();
	State();
	void SetState();
	void SaveState();
};

struct CLifeInstance_Vehicle : ILifeInstance_Vehicle, IHookupCallbackHandler {
	int m_ownerLifeEventID;
	CSpoolableMissionObject m_SpoolHandler;
	bool m_bCreated;
	CAutoPtr<IVehicle,int> m_piVehicle;
	bool m_bOwned;
	HamsterRandomClass m_hamsterRandom;
	time m_time;
private:
	CAutoPtr<ILifeInstance_Vehicle,int> m_piHookedTo;
	void *m_pData;
	ECreationMethod m_eCreationMethod;
	EMaintainDamageState m_eMaintainDamage;
	State m_State;
	MAv2 m_spoolPosition;
	bool m_haveSoftSave;
	MAreal m_fFelonyLevel;
	MAreal m_fGoonFelonyLevel;
	MAreal m_fInitialSpeed;
	MAreal m_damage;
	tVehicleModelUID m_eVehicleType;
	MAv4 m_v4LastKnownPosition;
	MAreal m_lastKnownHeading;
	MAreal m_initialHeading;
	uint64 m_UID;
	bool m_createDamaged;
	bool m_bCanExplode;
	bool m_bResourceRequested;
	unsigned int m_initialGameStepIndex;
	MAv4 m_initialPosition;
	MAv4 m_positionChangePerGameStep;
	MAq m_orientation;
	
public:
	CLifeInstance_Vehicle& operator=();
	CLifeInstance_Vehicle();
	/* vtable[1] */ virtual CLifeInstance_Vehicle(CLifeInstance_Vehicle*, int, void);
	CLifeInstance_Vehicle();
	CAutoPtr<ILifeInstance,int> Initialise(MAm4ref initialMatrix, uint32 vehicleType, unsigned int initialGameStepIndex, MAv4 &initialPosition, MAv4 &positionChangePerGameStep, MAq &orientation, MAreal initialSpeed, MAv2ref spoolPosition);
	/* vtable[14] */ virtual CAutoPtr<ILifeInstance_Vehicle,int> Initialise();
	/* vtable[15] */ virtual CAutoPtr<IVehicle,int> IVehiclePtr();
	/* vtable[16] */ virtual void Touch();
	/* vtable[17] */ virtual void Untouch();
	/* vtable[19] */ virtual eVehicleControl GetPhysicsPriority();
	/* vtable[20] */ virtual void SetPhysicsPriority(eVehicleControl eControl);
	/* vtable[21] */ virtual void SetPhysicsState(eVehicleMainPhysicsState physicsState);
	/* vtable[22] */ virtual void SetMustangHandling(bool bOn);
	/* vtable[26] */ virtual void SoftSave(SSoftSave &softSave);
	/* vtable[27] */ virtual void ApplySoftSave(SSoftSave &softSave);
	/* vtable[28] */ virtual void MoveVehicle(MAv4ref position);
	/* vtable[31] */ virtual int GetVehicleType();
	/* vtable[34] */ virtual bool OwnedByAMission();
	/* vtable[10] */ virtual void SetOwnerLifeEventID(int eID);
	/* vtable[9] */ virtual int GetOwnerLifeEventID();
	/* vtable[2] */ virtual float GetFelony(AIFelonySystemPatrolCarTypeEnum eFelonyType);
	/* vtable[3] */ virtual void SetFelony(float fFelony, AIFelonySystemPatrolCarTypeEnum eFelonyType);
	/* vtable[4] */ virtual bool HasATail(AIFelonySystemPatrolCarTypeEnum ePatrolCarType);
	/* vtable[5] */ virtual void AdjustFelony(float fAmount, AIFelonySystemPatrolCarTypeEnum eFelonyType);
	/* vtable[6] */ virtual void AddToFelonyManager();
	/* vtable[7] */ virtual void RemoveFromFelonyManager();
	/* vtable[8] */ virtual void SetImmune(bool isImmune, AIFelonySystemPatrolCarTypeEnum eFelonyType);
	/* vtable[2] */ virtual SSizeAndAlignment GetCreationDataSizeAndAlignment(uint32 flags);
	/* vtable[3] */ virtual void SaveCreationData(void *pBuffer, unsigned int nSize, uint32 flags);
	/* vtable[6] */ virtual MAv4 GetHeadingVector();
	/* vtable[3] */ virtual MAv4 GetPosition();
	/* vtable[8] */ virtual MAv4 GetVelocity();
	/* vtable[4] */ virtual MAm4 GetMatrix();
	/* vtable[2] */ virtual void SetMatrix(MAm4 &m4Matrix);
	/* vtable[7] */ virtual MAreal GetSpeed();
	/* vtable[11] */ virtual float movingObjectWidth();
	/* vtable[12] */ virtual float movingObjectLength();
	/* vtable[13] */ virtual float movingObjectHeight();
	float GetBoundingRadius();
	/* vtable[2] */ virtual float GetDamage();
	/* vtable[18] */ virtual void SetCreationDataForCreate(void *pData, uint32 iSize);
	/* vtable[2] */ virtual bool IsImmobilised();
	/* vtable[5] */ virtual void SendVehicleMessage(IVehicleMessage &msg);
	/* vtable[6] */ virtual void Explode();
	/* vtable[7] */ virtual void SetISoftness(float fISoftness);
	/* vtable[8] */ virtual void SetESoftness(float fESoftness);
	/* vtable[9] */ virtual void SetBulletSoftness(float fBulletSoftness);
	/* vtable[10] */ virtual void SetIFragility(float fIFragility);
	/* vtable[11] */ virtual void SetTintValue(int iTintValue);
	/* vtable[12] */ virtual void SetInvincibleTyres(bool bInvincibleTyres);
	/* vtable[24] */ virtual void SetSmashStuff(bool bSmashStuff);
	/* vtable[23] */ virtual bool GetSmashStuff();
	/* vtable[13] */ virtual void CreateDamaged(bool damaged);
	/* vtable[25] */ virtual void SetDoesExplode(bool bExplodes);
	/* vtable[35] */ virtual void AnimateVehiclePart(ePartSubType part, MAreal time, MAreal start, MAreal end);
	void SetNeverLosen();
	void SetNeverDetach();
	/* vtable[2] */ virtual void SetLights(bool bLights);
	/* vtable[2] */ virtual PHbaseObj* GetPhysicsObject();
	/* vtable[2] */ virtual bool Create();
	/* vtable[3] */ virtual void Delete();
	/* vtable[2] */ virtual uint64 GetUID();
	/* vtable[3] */ virtual void SetUID(uint64 uid);
	/* vtable[4] */ virtual bool IsCoreCreatePossible();
	/* vtable[12] */ virtual bool IsCreated();
	/* vtable[5] */ virtual void CoreCreate();
	/* vtable[6] */ virtual void CoreDelete();
	/* vtable[13] */ virtual CSpoolableMissionObject* GetSpoolHandler();
	/* vtable[7] */ virtual void SetUnowned();
	/* vtable[8] */ virtual bool IsOwned();
	/* vtable[32] */ virtual void SetResourceRequested();
	/* vtable[33] */ virtual void SetResourceUnrequested();
	/* vtable[11] */ virtual bool IsWorldObjectCreated();
	/* vtable[29] */ virtual bool CreateAtSafePositionNearPoint(MAv4 point, float direction);
	/* vtable[30] */ virtual void UpdateSpoolingPosition(MAv2ref spoolingPosition);
	/* vtable[2] */ virtual void HookupCallback(CAutoPtr<IVehicle,int> pVehicle);
protected:
	void CoreInitialise(CAutoPtr<ILifeEventCreationData,int> piData, tVehicleModelUID tVehicleModelUID);
private:
	CAutoPtr<IVehicle,int> CreateVehicle();
	bool IsTrailer();
public:
	/* vtable[36] */ virtual void step(unsigned int initialGameStepIndex, MAv4 &initialPosition, MAv4 &positionChangePerGameStep, MAq &orientation);
	/* vtable[37] */ virtual unsigned int initialGameStepIndex();
	/* vtable[38] */ virtual MAv4& initialPosition();
	/* vtable[39] */ virtual MAv4& positionChangePerGameStep();
	/* vtable[40] */ virtual MAv4 position(unsigned int gameStepIndex);
	/* vtable[41] */ virtual MAq orientation();
	/* vtable[42] */ virtual MAm4 matrix(unsigned int gameStepIndex);
	/* vtable[43] */ virtual MAv4 doorAnimStartVehicleSpacePosition(EVehicleDoor vehicleDoor);
	/* vtable[44] */ virtual MAv4 doorAnimStartWorldSpacePosition(unsigned int gameStepIndex, EVehicleDoor vehicleDoor);
	/* vtable[46] */ virtual float doorAnimStartWorldSpaceHeading(unsigned int gameStepIndex, EVehicleDoor vehicleDoor);
	/* vtable[45] */ virtual float doorAnimStartVehicleSpaceHeading(EVehicleDoor vehicleDoor);
	/* vtable[47] */ virtual CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationPtr();
	/* vtable[48] */ virtual CAutoPtr<const IHandlingInternal,int> handlingInternalPtr();
	/* vtable[49] */ virtual float width();
	/* vtable[50] */ virtual float height();
	/* vtable[51] */ virtual float length();
};

extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type CLifeInstance_Vehicle::IHookupCallbackHandler virtual table[4];
extern __vtbl_ptr_type CLifeInstance_Vehicle::QueryGameInterface<IFelonyRegisteredObject>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type CLifeInstance_Vehicle::QueryGameInterface<IFelonyRegisteredObject> virtual table[10];
extern __vtbl_ptr_type CLifeInstance_Vehicle::QueryGameInterface<IGetUID>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type CLifeInstance_Vehicle::QueryGameInterface<IGetUID> virtual table[5];
extern __vtbl_ptr_type CLifeInstance_Vehicle::QueryGameInterface<ISetMatrix>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type CLifeInstance_Vehicle::QueryGameInterface<ISetMatrix> virtual table[4];
extern __vtbl_ptr_type CLifeInstance_Vehicle::QueryGameInterface<IGetPhysicsObject>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type CLifeInstance_Vehicle::QueryGameInterface<IGetPhysicsObject> virtual table[4];
extern __vtbl_ptr_type CLifeInstance_Vehicle::QueryGameInterface<ILightable>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type CLifeInstance_Vehicle::QueryGameInterface<ILightable> virtual table[4];
extern __vtbl_ptr_type CLifeInstance_Vehicle::QueryGameInterface<IVehicleStats>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type CLifeInstance_Vehicle::QueryGameInterface<IVehicleStats> virtual table[15];
extern __vtbl_ptr_type CLifeInstance_Vehicle::QueryGameInterface<IGetDamage>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type CLifeInstance_Vehicle::QueryGameInterface<IGetDamage> virtual table[4];
extern __vtbl_ptr_type CLifeInstance_Vehicle::QueryGameInterface<IMovingObject>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type CLifeInstance_Vehicle::QueryGameInterface<IMovingObject> virtual table[15];
extern __vtbl_ptr_type CLifeInstance_Vehicle::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type CLifeInstance_Vehicle::VehicleInstanceActorInterfaces virtual table[5];
extern __vtbl_ptr_type CLifeInstance_Vehicle::ISaveCreationData virtual table[5];
extern __vtbl_ptr_type CLifeInstance_Vehicle::ILifeAtom_HasCreationData virtual table[3];
extern __vtbl_ptr_type CLifeInstance_Vehicle virtual table[53];
extern __vtbl_ptr_type CSpoolableMissionObject virtual table[15];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CFactory<LifeInstance_Vehicle::PossiblyStealable,EFactoryType_LifeInstance_Vehicle,ECageType_LifeSystem_VehicleInstances> LifeInstance_Vehicle::factory_missionInstance_vehicle;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern size_t boost::mpl::size_t<8>::value;
extern __vtbl_ptr_type ILifeInstance_Vehicle::QueryGameInterface<IFelonyRegisteredObject>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type ILifeInstance_Vehicle::QueryGameInterface<IFelonyRegisteredObject> virtual table[10];
extern __vtbl_ptr_type ILifeInstance_Vehicle::QueryGameInterface<IGetUID>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type ILifeInstance_Vehicle::QueryGameInterface<IGetUID> virtual table[5];
extern __vtbl_ptr_type ILifeInstance_Vehicle::QueryGameInterface<ISetMatrix>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type ILifeInstance_Vehicle::QueryGameInterface<ISetMatrix> virtual table[4];
extern __vtbl_ptr_type ILifeInstance_Vehicle::QueryGameInterface<IGetPhysicsObject>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type ILifeInstance_Vehicle::QueryGameInterface<IGetPhysicsObject> virtual table[4];
extern __vtbl_ptr_type ILifeInstance_Vehicle::QueryGameInterface<ILightable>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type ILifeInstance_Vehicle::QueryGameInterface<ILightable> virtual table[4];
extern __vtbl_ptr_type ILifeInstance_Vehicle::QueryGameInterface<IVehicleStats>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type ILifeInstance_Vehicle::QueryGameInterface<IVehicleStats> virtual table[15];
extern __vtbl_ptr_type ILifeInstance_Vehicle::QueryGameInterface<IGetDamage>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type ILifeInstance_Vehicle::QueryGameInterface<IGetDamage> virtual table[4];
extern __vtbl_ptr_type ILifeInstance_Vehicle::QueryGameInterface<IMovingObject>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type ILifeInstance_Vehicle::QueryGameInterface<IMovingObject> virtual table[15];
extern __vtbl_ptr_type ILifeInstance_Vehicle::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type ILifeInstance_Vehicle::VehicleInstanceActorInterfaces virtual table[5];
extern __vtbl_ptr_type ILifeInstance_Vehicle::ISaveCreationData virtual table[5];
extern __vtbl_ptr_type ILifeInstance_Vehicle::ILifeAtom_HasCreationData virtual table[3];
extern __vtbl_ptr_type ILifeInstance_Vehicle virtual table[53];
extern __vtbl_ptr_type ISpoolableMissionObject virtual table[15];
extern __vtbl_ptr_type ILifeAtom_HasCreationData::ISaveCreationData virtual table[5];
extern __vtbl_ptr_type ILifeAtom_HasCreationData virtual table[3];
extern SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;
extern __vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::IHookupCallbackHandler virtual table[4];
extern __vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::QueryGameInterface<IFelonyRegisteredObject>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::QueryGameInterface<IFelonyRegisteredObject> virtual table[10];
extern __vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::QueryGameInterface<IGetUID>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::QueryGameInterface<IGetUID> virtual table[5];
extern __vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::QueryGameInterface<ISetMatrix>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::QueryGameInterface<ISetMatrix> virtual table[4];
extern __vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::QueryGameInterface<IGetPhysicsObject>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::QueryGameInterface<IGetPhysicsObject> virtual table[4];
extern __vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::QueryGameInterface<ILightable>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::QueryGameInterface<ILightable> virtual table[4];
extern __vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::QueryGameInterface<IVehicleStats>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::QueryGameInterface<IVehicleStats> virtual table[15];
extern __vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::QueryGameInterface<IGetDamage>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::QueryGameInterface<IGetDamage> virtual table[4];
extern __vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::QueryGameInterface<IMovingObject>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::QueryGameInterface<IMovingObject> virtual table[15];
extern __vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::VehicleInstanceActorInterfaces virtual table[5];
extern __vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::ISaveCreationData virtual table[5];
extern __vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::ILifeAtom_HasCreationData virtual table[3];
extern __vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable virtual table[53];
extern __vtbl_ptr_type VehicleInstanceActorInterfaces::QueryGameInterface<IFelonyRegisteredObject>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type VehicleInstanceActorInterfaces::QueryGameInterface<IFelonyRegisteredObject> virtual table[10];
extern __vtbl_ptr_type VehicleInstanceActorInterfaces::QueryGameInterface<IGetUID>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type VehicleInstanceActorInterfaces::QueryGameInterface<IGetUID> virtual table[5];
extern __vtbl_ptr_type VehicleInstanceActorInterfaces::QueryGameInterface<ISetMatrix>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type VehicleInstanceActorInterfaces::QueryGameInterface<ISetMatrix> virtual table[4];
extern __vtbl_ptr_type VehicleInstanceActorInterfaces::QueryGameInterface<IGetPhysicsObject>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type VehicleInstanceActorInterfaces::QueryGameInterface<IGetPhysicsObject> virtual table[4];
extern __vtbl_ptr_type VehicleInstanceActorInterfaces::QueryGameInterface<ILightable>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type VehicleInstanceActorInterfaces::QueryGameInterface<ILightable> virtual table[4];
extern __vtbl_ptr_type VehicleInstanceActorInterfaces::QueryGameInterface<IVehicleStats>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type VehicleInstanceActorInterfaces::QueryGameInterface<IVehicleStats> virtual table[15];
extern __vtbl_ptr_type VehicleInstanceActorInterfaces::QueryGameInterface<IGetDamage>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type VehicleInstanceActorInterfaces::QueryGameInterface<IGetDamage> virtual table[4];
extern __vtbl_ptr_type VehicleInstanceActorInterfaces::QueryGameInterface<IMovingObject>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type VehicleInstanceActorInterfaces::QueryGameInterface<IMovingObject> virtual table[15];
extern __vtbl_ptr_type VehicleInstanceActorInterfaces::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type VehicleInstanceActorInterfaces virtual table[5];

void CLifeInstance_Vehicle::~CLifeInstance_Vehicle(int __in_chrg);
SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node();
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
deleter_node*& ri_detail::singleton::deleter_list_begin();
void CSpoolableMissionObject::~CSpoolableMissionObject(int __in_chrg);
void ILifeInstance_Vehicle::~ILifeInstance_Vehicle(int __in_chrg);
void ri::singleton<SLifeEventDebugging>::destroy_node();
creator_function_return_type hamster::CCagedObjectCreator<LifeInstance_Vehicle::PossiblyStealable, ILifeInstance, 34>::Create();
void ri_detail::singleton::delete_all();
void ILifeAtom_HasCreationData::~ILifeAtom_HasCreationData(int __in_chrg);
void ISpoolableMissionObject::~ISpoolableMissionObject(int __in_chrg);
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();
void VehicleInstanceActorInterfaces::~VehicleInstanceActorInterfaces(int __in_chrg);
VehicleInstanceActorInterfaces* VehicleInstanceActorInterfaces::VehicleInstanceActorInterfaces();
void LifeInstance_Vehicle::PossiblyStealable::~PossiblyStealable(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Life_Instances_CLifeInstance_Vehicle.cppcRaaaa();

#endif // PROJECTS_DRIVER4_LIFE_INSTANCES_CLIFEINSTANCE_VEHICLE_H
