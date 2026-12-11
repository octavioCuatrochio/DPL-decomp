// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_INSTANCES_CLIFEINSTANCE_CHARACTER_H
#define PROJECTS_DRIVER4_LIFE_INSTANCES_CLIFEINSTANCE_CHARACTER_H

struct CAutoPtr<ILifeInstance_Vehicle,int> {
	ILifeInstance_Vehicle *m_pPointer;
	
	CAutoPtr<ILifeInstance_Vehicle,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ILifeInstance_Vehicle,int>& operator=();
	ILifeInstance_Vehicle* operator->();
	ILifeInstance_Vehicle* operator ILifeInstance_Vehicle *();
	bool operator<();
};

struct SDependentObjectReference {
	CDependencyList *list;
	TObjectIterator i;
};

struct CSpoolableMissionObject : IMovingObject {
private:
	SDependentObjectReference m_ref;
	bool m_bStrongLinkWithDependent;
	
public:
	CSpoolableMissionObject& operator=();
	CSpoolableMissionObject();
	CSpoolableMissionObject();
	/* vtable[1] */ virtual CSpoolableMissionObject(CSpoolableMissionObject*, int, void);
private:
	static void Transfer(/* parameters unknown */);
public:
	void Unregister();
	/* vtable[3] */ virtual MAv4 GetPosition();
	/* vtable[5] */ virtual MAreal GetHeading();
	/* vtable[6] */ virtual MAv4 GetHeadingVector();
	/* vtable[8] */ virtual MAv4 GetVelocity();
	/* vtable[4] */ virtual MAm4 GetMatrix();
	/* vtable[7] */ virtual MAreal GetSpeed();
	/* vtable[10] */ virtual MAreal GetBoundingRadius();
	/* vtable[11] */ virtual float movingObjectWidth();
	/* vtable[12] */ virtual float movingObjectLength();
	/* vtable[13] */ virtual float movingObjectHeight();
	void Initialise(CAutoPtr<ISpoolableMissionObject,int> piCreationObject, CAutoPtr<const IMovingObject,int> piMovingObject, CAutoPtr<ISpoolableMissionObject,int> piDependee, CAutoPtr<IVirtualObject,int> piVirtualObject, bool bEnableSpooling);
	void Initialise();
	void Uninitialise(bool bDeleteAll);
	void SetDependent(CSpoolableMissionObject *pDependentObject);
	void UnsetDependent();
	void Transfer();
	void Refresh();
	bool DeletionCheck(bool removeResident);
	bool CreateObjects();
	MAv4 GetObjectPosition();
};

// warning: multiple differing types with the same name (type name not equal)
typedef CAutoPtr<CLifeActor_AIChaseTarget,int> TTargetPointer;
typedef CAutoPtr<const IPathParameter,int> TPathParameterPointer;
typedef CAutoPtr<CRecording,int> TRecordingPointer;

struct CharacterInstanceActorInterfaces : QueryGameInterface<IGetPosition>, QueryGameInterface<IMovingObject>, QueryGameInterface<IFelonyRegisteredObject>, QueryGameInterface<IGetPhysicsObject> {
};

struct ILifeInstance_Character : ISpoolableMissionObject, ILifeAtom_HasCreationData, CharacterInstanceActorInterfaces {
	ILifeInstance_Character& operator=();
	ILifeInstance_Character();
	ILifeInstance_Character();
	/* vtable[1] */ virtual ILifeInstance_Character(ILifeInstance_Character*, int, void);
	/* vtable[14] */ virtual CAutoPtr<ILifeInstance_Character,int> Initialise();
	/* vtable[15] */ virtual TTargetPointer GetCurrentChaseTarget();
	/* vtable[16] */ virtual void SetCurrentChaseTarget();
	/* vtable[17] */ virtual TPathParameterPointer GetPathParameter();
	/* vtable[18] */ virtual void SetPathParameter();
	/* vtable[19] */ virtual TRecordingPointer GetCurrentRecording();
	/* vtable[20] */ virtual void SetCurrentRecording();
	/* vtable[21] */ virtual CCharacter* GetCharacter();
	/* vtable[22] */ virtual CCharacter* GetCharacter();
	/* vtable[23] */ virtual void Touch();
	/* vtable[24] */ virtual void SetUID();
	/* vtable[25] */ virtual uint64 GetUID();
	/* vtable[26] */ virtual void SoftSave();
	/* vtable[27] */ virtual bool ApplySoftSave();
	/* vtable[28] */ virtual void DoNotUseIdleAnims();
	/* vtable[29] */ virtual void SetArmour();
	/* vtable[30] */ virtual bool PlayMissionSpecificAnimation();
	/* vtable[31] */ virtual void KillMissionAnimations();
	/* vtable[32] */ virtual eMissionAnimationPlayingState IsPlayMissionSpecificAnimation();
	/* vtable[33] */ virtual bool CreateAtSafePositionNearPoint();
	/* vtable[34] */ virtual MAv4 GetTargettablePosition();
	/* vtable[35] */ virtual CAutoPtr<CTarget,int> GetActualTarget();
	/* vtable[36] */ virtual EDriverEmbarkationState GetEmbarkationState();
	/* vtable[37] */ virtual bool IsExitingMissionTruck();
	/* vtable[38] */ virtual void step();
	/* vtable[39] */ virtual unsigned int initialGameStepIndex();
	/* vtable[40] */ virtual MAv4& initialPosition();
	/* vtable[41] */ virtual MAv4& positionChangePerGameStep();
	/* vtable[42] */ virtual bool constrainPositionChange();
	/* vtable[43] */ virtual MAv4 position();
	/* vtable[44] */ virtual float initialHeading();
	/* vtable[45] */ virtual float headingChangePerGameStep();
	/* vtable[46] */ virtual float heading();
	/* vtable[47] */ virtual bool crouch();
	/* vtable[48] */ virtual bool cowerIfCrouched();
	/* vtable[49] */ virtual bool strafeAndWeaponDrawn();
	/* vtable[50] */ virtual CWeapon weapon();
	/* vtable[51] */ virtual bool shootIfWeaponDrawn();
	/* vtable[52] */ virtual bool melee();
	/* vtable[53] */ virtual bool weaponDrawn();
	/* vtable[54] */ virtual float inaccuracy();
	/* vtable[55] */ virtual bool isReloading();
	/* vtable[56] */ virtual PHobject* floorPHObjectPtr();
	/* vtable[57] */ virtual bool standingOnMissionTruck();
	/* vtable[58] */ virtual CAutoPtr<CLifeActor_Character,int> syncVehicleInfoPlayerActorPtr();
	/* vtable[59] */ virtual bool inVehicle();
	/* vtable[60] */ virtual CAutoPtr<IVehicle,int> IVehiclePtr();
	/* vtable[61] */ virtual CAutoPtr<ILifeInstance_Vehicle,int> instanceVehiclePtr();
	/* vtable[62] */ virtual CAutoPtr<const IVehicle,int> enteringIVehiclePtr();
	/* vtable[63] */ virtual EVehicleDoor vehicleDoor();
	/* vtable[64] */ virtual MAv4 targetPosition();
	/* vtable[65] */ virtual bool arrested();
	/* vtable[66] */ virtual float health();
	/* vtable[67] */ virtual void setHealth();
	/* vtable[68] */ virtual float speed();
	/* vtable[69] */ virtual float walkSpeed();
	/* vtable[70] */ virtual float runSpeed();
	/* vtable[71] */ virtual float dashSpeed();
	/* vtable[72] */ virtual float strafeSpeed();
};

struct CAutoPtr<CLifeActor_Character,int> {
	CLifeActor_Character *m_pPointer;
	
	CAutoPtr<CLifeActor_Character,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CLifeActor_Character,int>& operator=();
	CLifeActor_Character* operator->();
	CLifeActor_Character* operator CLifeActor_Character *();
	bool operator<();
};

struct ILifePlayer : IPlayer {
	ILifePlayer& operator=();
	ILifePlayer();
	ILifePlayer();
	/* vtable[1] */ virtual ILifePlayer(ILifePlayer*, int, void);
	/* vtable[22] */ virtual CAutoPtr<ILifePlayer,int> Initialise();
	/* vtable[23] */ virtual void Enable();
	/* vtable[24] */ virtual void Disable();
	/* vtable[21] */ virtual bool GetEnabled();
	/* vtable[25] */ virtual float GetMaxHealth();
};

// warning: multiple differing types with the same name (enum constant not equal)
enum ECreationMethod {
	ECreationMethod_ExportedCreationData = 0,
	ECreationMethod_ForceOnFoot = 1,
	ECreationMethod_UseSpoolHandler = 2,
	ECreationMethod_DoNotCreate = 3,
	ECreationMethod_SoftSave = 4
};

struct CAutoPtr<CLifeActor_AIChaseTarget,int> {
	CLifeActor_AIChaseTarget *m_pPointer;
	
	CAutoPtr<CLifeActor_AIChaseTarget,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CLifeActor_AIChaseTarget,int>& operator=();
	CLifeActor_AIChaseTarget* operator->();
	CLifeActor_AIChaseTarget* operator CLifeActor_AIChaseTarget *();
	bool operator<();
};

struct CAutoPtr<const IPathParameter,int> {
	IPathParameter *m_pPointer;
	
	CAutoPtr<const IPathParameter,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const IPathParameter,int>& operator=();
	IPathParameter* operator->();
	IPathParameter* operator IPathParameter *();
	bool operator<();
};

struct CAutoPtr<CRecording,int> {
	CRecording *m_pPointer;
	
	CAutoPtr<CRecording,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CRecording,int>& operator=();
	CRecording* operator->();
	CRecording* operator CRecording *();
	bool operator<();
};

// warning: multiple differing types with the same name (size not equal)
struct State {
	MAm4 m_matrix;
	MAv4 m_position;
	float m_fFelony;
	float m_fGoonFelony;
	float m_fVulnerability;
	bool m_bAddToFelonyManager;
	bool m_bDoNotUseIdleAnims;
	bool m_bImmune[2];
	
	State& operator=();
	State();
	State();
	void SetState(CAutoPtr<CLifeInstance_Vehicle,int> pMIVehicle);
	void SaveState(CAutoPtr<CLifeInstance_Vehicle,int> pMIVehicle);
};

struct CLifeInstance_Character : ILifeInstance_Character, ICharacterObserver, ILifeEntity {
private:
	ECreationMethod m_eCreationMethod;
	bool m_haveSoftSave;
	uint64 m_UID;
	CAutoPtr<ILifeEventCreationData,int> m_piData;
	TTargetPointer m_pChaseTarget;
	TPathParameterPointer m_piPathParameter;
	TRecordingPointer m_pRecording;
	CAutoPtr<CCharacter,int> m_piCharacter;
	CAutoPtr<ILifePlayer,int> m_piPlayer;
	ECharacterType m_eCharacterType;
	EPlayer m_ePlayerNumber;
	MAv4 m_v4LastKnownPosition;
	int m_seatingPosition;
	State m_State;
public:
	int m_ownerLifeEventID;
private:
	CSpoolableMissionObject m_SpoolHandler;
	bool m_bCreated;
	bool m_bOwned;
	unsigned int m_initialGameStepIndex;
	MAv2 m_requestPosition;
	MAv4 m_initialPosition;
	MAv4 m_positionChangePerGameStep;
	bool m_constrainPositionChange;
	float m_initialHeading;
	float m_headingChangePerGameStep;
	bool m_crouch;
	bool m_cowerIfCrouched;
	bool m_strafeAndWeaponDrawn;
	CWeapon m_weapon;
	bool m_shootIfWeaponDrawn;
	bool m_melee;
	bool m_weaponDrawn;
	float m_inaccuracy;
	CAutoPtr<ILifeInstance_Vehicle,int> m_vehiclePtr;
	EVehicleDoor m_vehicleDoor;
	CAutoPtr<CLifeActor_Character,int> m_syncVehicleInfoPlayerActorPtr;
	MAv4 m_targetPosition;
	bool m_arrested;
	float m_health;
	SpooledEntryID m_skin;
	HamsterRandomClass m_hamsterRandom;
	time m_time;
	unsigned int m_numberOfStepsUntilAngrySound;
	unsigned int m_possiblyStuckStepCount;
	unsigned int m_stuckStepCount;
	MAv4 m_stuckDirectionUnit;
	
public:
	CLifeInstance_Character& operator=();
	CLifeInstance_Character();
	CLifeInstance_Character();
	/* vtable[1] */ virtual CLifeInstance_Character(CLifeInstance_Character*, int, void);
	/* vtable[2] */ virtual bool Create();
	/* vtable[3] */ virtual void Delete();
	/* vtable[2] */ virtual MAv4 GetPosition();
	/* vtable[3] */ virtual MAv4 GetPosition();
	/* vtable[6] */ virtual MAv4 GetHeadingVector();
	/* vtable[8] */ virtual MAv4 GetVelocity();
	/* vtable[4] */ virtual MAm4 GetMatrix();
	/* vtable[7] */ virtual MAreal GetSpeed();
	/* vtable[11] */ virtual float movingObjectWidth();
	/* vtable[12] */ virtual float movingObjectLength();
	/* vtable[13] */ virtual float movingObjectHeight();
	/* vtable[6] */ virtual void AddToFelonyManager();
	/* vtable[7] */ virtual void RemoveFromFelonyManager();
	/* vtable[8] */ virtual void SetImmune(bool isImmune, AIFelonySystemPatrolCarTypeEnum eFelonyType);
	/* vtable[2] */ virtual float GetFelony(AIFelonySystemPatrolCarTypeEnum eFelonyType);
	/* vtable[3] */ virtual void SetFelony(float fFelony, AIFelonySystemPatrolCarTypeEnum eFelonyType);
	/* vtable[5] */ virtual void AdjustFelony(float fAmount, AIFelonySystemPatrolCarTypeEnum eFelonyType);
	/* vtable[4] */ virtual bool HasATail(AIFelonySystemPatrolCarTypeEnum ePatrolCarType);
	float GetDamage();
	void SetDamage();
	void AdjustDamage();
	float GetArmour();
	/* vtable[29] */ virtual void SetArmour(float fArmour);
	bool IsDriving();
	bool IsOnFoot();
	/* vtable[24] */ virtual void SetUID(uint64 uid);
	/* vtable[25] */ virtual uint64 GetUID();
	/* vtable[2] */ virtual PHbaseObj* GetPhysicsObject();
	/* vtable[14] */ virtual CAutoPtr<ILifeInstance_Character,int> Initialise();
	/* vtable[15] */ virtual TTargetPointer GetCurrentChaseTarget();
	/* vtable[16] */ virtual void SetCurrentChaseTarget(TTargetPointer target);
	/* vtable[17] */ virtual TPathParameterPointer GetPathParameter();
	/* vtable[18] */ virtual void SetPathParameter(TPathParameterPointer pi);
	/* vtable[19] */ virtual TRecordingPointer GetCurrentRecording();
	/* vtable[20] */ virtual void SetCurrentRecording(TRecordingPointer pi);
	/* vtable[21] */ virtual CCharacter* GetCharacter();
	/* vtable[22] */ virtual CCharacter* GetCharacter();
	/* vtable[23] */ virtual void Touch();
	/* vtable[26] */ virtual void SoftSave(SSoftSave &softSave);
	/* vtable[27] */ virtual bool ApplySoftSave(SSoftSave &softSave);
	void MoveCharacter(MAv4ref position);
	/* vtable[28] */ virtual void DoNotUseIdleAnims(bool bYesNo);
	/* vtable[30] */ virtual bool PlayMissionSpecificAnimation(unsigned int hashName, unsigned int slot, bool startnow);
	/* vtable[31] */ virtual void KillMissionAnimations();
	/* vtable[32] */ virtual eMissionAnimationPlayingState IsPlayMissionSpecificAnimation(unsigned int hashName, unsigned int slot);
	/* vtable[34] */ virtual MAv4 GetTargettablePosition();
	/* vtable[2] */ virtual SSizeAndAlignment GetCreationDataSizeAndAlignment();
	/* vtable[3] */ virtual void SaveCreationData(void *pBuffer, unsigned int nSize);
	/* vtable[2] */ virtual void Notify(ENotification eNotification, CAutoPtr<ICharacter,int> characterPtr);
protected:
	void CoreInitialise(CAutoPtr<ILifeEventCreationData,int> piData, ECharacterType eCharacterType, CAutoPtr<ILifeInstance_Vehicle,int> piVehicleInstance);
private:
	bool Created();
	bool IsPlayer();
	void CreatePlayer();
	void CreateCharacterAndDriver();
public:
	/* vtable[4] */ virtual bool IsCoreCreatePossible();
	/* vtable[5] */ virtual void CoreCreate();
	/* vtable[6] */ virtual void CoreDelete();
	/* vtable[13] */ virtual CSpoolableMissionObject* GetSpoolHandler();
	/* vtable[7] */ virtual void SetUnowned();
	/* vtable[8] */ virtual bool IsOwned();
	/* vtable[11] */ virtual bool IsWorldObjectCreated();
	/* vtable[33] */ virtual bool CreateAtSafePositionNearPoint(MAv4 point, float heading);
	/* vtable[12] */ virtual bool IsCreated();
	/* vtable[35] */ virtual CAutoPtr<CTarget,int> GetActualTarget();
	/* vtable[36] */ virtual EDriverEmbarkationState GetEmbarkationState();
	/* vtable[37] */ virtual bool IsExitingMissionTruck();
	/* vtable[10] */ virtual void SetOwnerLifeEventID(int eID);
	/* vtable[9] */ virtual int GetOwnerLifeEventID();
	/* vtable[38] */ virtual void step(unsigned int initialGameStepIndex, MAv4 &initialPosition, MAv4 &positionChangePerGameStep, bool constrainPositionChange, EPhysicsObjectTypes physicsObjectTypes, ECollisionType collisionType, float initialHeading, float headingChangePerGameStep, bool crouch, bool cowerIfCrouched, bool strafeAndWeaponDrawn, bool shootIfWeaponDrawn, bool melee, bool weaponDrawn, float inaccuracy, CAutoPtr<ILifeInstance_Vehicle,int> vehiclePtr, EVehicleDoor vehicleDoor, MAv4 &targetPosition, bool arrested, CWeapon &returnWeapon, unsigned int AIColliderArraySize, Class *AIColliderArray);
	/* vtable[2] */ virtual int Update();
	/* vtable[3] */ virtual void Render();
	/* vtable[39] */ virtual unsigned int initialGameStepIndex();
	/* vtable[40] */ virtual MAv4& initialPosition();
	/* vtable[41] */ virtual MAv4& positionChangePerGameStep();
	/* vtable[42] */ virtual bool constrainPositionChange();
	/* vtable[43] */ virtual MAv4 position(unsigned int gameStepIndex);
	/* vtable[44] */ virtual float initialHeading();
	/* vtable[45] */ virtual float headingChangePerGameStep();
	/* vtable[46] */ virtual float heading(unsigned int gameStepIndex);
	/* vtable[47] */ virtual bool crouch();
	/* vtable[48] */ virtual bool cowerIfCrouched();
	/* vtable[49] */ virtual bool strafeAndWeaponDrawn();
	/* vtable[50] */ virtual CWeapon weapon();
	/* vtable[51] */ virtual bool shootIfWeaponDrawn();
	/* vtable[52] */ virtual bool melee();
	/* vtable[53] */ virtual bool weaponDrawn();
	/* vtable[54] */ virtual float inaccuracy();
	/* vtable[55] */ virtual bool isReloading();
	/* vtable[56] */ virtual PHobject* floorPHObjectPtr();
	/* vtable[57] */ virtual bool standingOnMissionTruck();
	/* vtable[58] */ virtual CAutoPtr<CLifeActor_Character,int> syncVehicleInfoPlayerActorPtr();
	/* vtable[59] */ virtual bool inVehicle();
	/* vtable[60] */ virtual CAutoPtr<IVehicle,int> IVehiclePtr();
	/* vtable[61] */ virtual CAutoPtr<ILifeInstance_Vehicle,int> instanceVehiclePtr();
	/* vtable[62] */ virtual CAutoPtr<const IVehicle,int> enteringIVehiclePtr();
	/* vtable[63] */ virtual EVehicleDoor vehicleDoor();
	/* vtable[64] */ virtual MAv4 targetPosition();
	/* vtable[65] */ virtual bool arrested();
	/* vtable[66] */ virtual float health();
	/* vtable[67] */ virtual void setHealth(float health);
	/* vtable[68] */ virtual float speed(Enum AICharacterSpeed);
	/* vtable[69] */ virtual float walkSpeed();
	/* vtable[70] */ virtual float runSpeed();
	/* vtable[71] */ virtual float dashSpeed();
	/* vtable[72] */ virtual float strafeSpeed();
};

struct SSoftSave {
	MAm4 m_restartPoint;
	bool m_bRestartPointSet;
	MAreal m_time;
	SCharacterSoftSaveState characterStateData;
	SVehicleSoftSaveState vehicleStateData;
	EMS_MissionID missionID;
	bool bActive;
	bool bHaveVehicle;
	tVehicleModelUID vehicleType;
	bool bHaveLifeEventVehicle;
	uint64 lifeEventVehicle_UID;
	char civVehicleStateData[4096];
	
	SSoftSave& operator=();
	SSoftSave();
	SSoftSave();
	void SetRestartPoint();
	void ClearSoftSave();
};

extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type CLifeInstance_Character::ILifeEntity virtual table[5];
extern __vtbl_ptr_type CLifeInstance_Character::ICharacterObserver virtual table[4];
extern __vtbl_ptr_type CLifeInstance_Character::QueryGameInterface<IGetPhysicsObject>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type CLifeInstance_Character::QueryGameInterface<IGetPhysicsObject> virtual table[4];
extern __vtbl_ptr_type CLifeInstance_Character::QueryGameInterface<IFelonyRegisteredObject>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type CLifeInstance_Character::QueryGameInterface<IFelonyRegisteredObject> virtual table[10];
extern __vtbl_ptr_type CLifeInstance_Character::QueryGameInterface<IMovingObject>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type CLifeInstance_Character::QueryGameInterface<IMovingObject> virtual table[15];
extern __vtbl_ptr_type CLifeInstance_Character::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type CLifeInstance_Character::CharacterInstanceActorInterfaces virtual table[5];
extern __vtbl_ptr_type CLifeInstance_Character::ISaveCreationData virtual table[5];
extern __vtbl_ptr_type CLifeInstance_Character::ILifeAtom_HasCreationData virtual table[3];
extern __vtbl_ptr_type CLifeInstance_Character virtual table[74];
extern __vtbl_ptr_type CSpoolableMissionObject virtual table[15];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CFactory<CLifeInstance_Character,EFactoryType_LifeInstance_Character,ECageType_LifeSystem_CharacterInstances> factory_lifeInstance_Character;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern size_t boost::mpl::size_t<8>::value;
extern __vtbl_ptr_type ILifeInstance_Character::QueryGameInterface<IGetPhysicsObject>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type ILifeInstance_Character::QueryGameInterface<IGetPhysicsObject> virtual table[4];
extern __vtbl_ptr_type ILifeInstance_Character::QueryGameInterface<IFelonyRegisteredObject>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type ILifeInstance_Character::QueryGameInterface<IFelonyRegisteredObject> virtual table[10];
extern __vtbl_ptr_type ILifeInstance_Character::QueryGameInterface<IMovingObject>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type ILifeInstance_Character::QueryGameInterface<IMovingObject> virtual table[15];
extern __vtbl_ptr_type ILifeInstance_Character::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type ILifeInstance_Character::CharacterInstanceActorInterfaces virtual table[5];
extern __vtbl_ptr_type ILifeInstance_Character::ISaveCreationData virtual table[5];
extern __vtbl_ptr_type ILifeInstance_Character::ILifeAtom_HasCreationData virtual table[3];
extern __vtbl_ptr_type ILifeInstance_Character virtual table[74];
extern __vtbl_ptr_type ISpoolableMissionObject virtual table[15];
extern __vtbl_ptr_type ILifeAtom_HasCreationData::ISaveCreationData virtual table[5];
extern __vtbl_ptr_type ILifeAtom_HasCreationData virtual table[3];
extern SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;
extern __vtbl_ptr_type CharacterInstanceActorInterfaces::QueryGameInterface<IGetPhysicsObject>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type CharacterInstanceActorInterfaces::QueryGameInterface<IGetPhysicsObject> virtual table[4];
extern __vtbl_ptr_type CharacterInstanceActorInterfaces::QueryGameInterface<IFelonyRegisteredObject>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type CharacterInstanceActorInterfaces::QueryGameInterface<IFelonyRegisteredObject> virtual table[10];
extern __vtbl_ptr_type CharacterInstanceActorInterfaces::QueryGameInterface<IMovingObject>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type CharacterInstanceActorInterfaces::QueryGameInterface<IMovingObject> virtual table[15];
extern __vtbl_ptr_type CharacterInstanceActorInterfaces::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type CharacterInstanceActorInterfaces virtual table[5];

void CLifeInstance_Character::~CLifeInstance_Character(int __in_chrg);
SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node();
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
deleter_node*& ri_detail::singleton::deleter_list_begin();
void CSpoolableMissionObject::~CSpoolableMissionObject(int __in_chrg);
void ILifeInstance_Character::~ILifeInstance_Character(int __in_chrg);
unsigned int getNumberOfStepsUntilAngrySound(HamsterRandomClass &hamsterRandom);
CAutoPtr<ILifeInstance_Character,int> Initialise__23CLifeInstance_Character7EPlayerUsRC4MAm4GQ27hamstert8CAutoPtr2Z21ILifeInstance_VehicleZiiUiRC4MAv2RC4MAv4T8bffT10_N210_RC7CWeaponT10_N210_f12EVehicleDoorGQ27hamstert8CAutoPtr2Z20CLifeActor_CharacterZiT8T10_f(EPlayer ePlayer, SpooledEntryID skin, MAm4ref creationMatrix, CAutoPtr<ILifeInstance_Vehicle,int> pVehicleInstance, int seatingPosition, unsigned int initialGameStepIndex, MAv2 &requestPosition, MAv4 &initialPosition, MAv4 &positionChangePerGameStep, bool constrainPositionChange, float initialHeading, float headingChangePerGameStep, bool crouch, bool cowerIfCrouched, bool strafeAndWeaponDrawn, CWeapon &weapon, bool shootIfWeaponDrawn, bool melee, bool weaponDrawn, float inaccuracy, EVehicleDoor vehicleDoor, CAutoPtr<CLifeActor_Character,int> syncVehicleInfoPlayerActorPtr, MAv4 &targetPosition, bool arrested, float health);
void ri::singleton<SLifeEventDebugging>::destroy_node();
void void hamster::SHamsterDelete::operator()<ILifePlayer>(ILifePlayer *pPointer);
creator_function_return_type hamster::CCagedObjectCreator<CLifeInstance_Character, ILifeInstance, 33>::Create();
void ri_detail::singleton::delete_all();
void ILifeAtom_HasCreationData::~ILifeAtom_HasCreationData(int __in_chrg);
void ISpoolableMissionObject::~ISpoolableMissionObject(int __in_chrg);
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();
void CharacterInstanceActorInterfaces::~CharacterInstanceActorInterfaces(int __in_chrg);
CharacterInstanceActorInterfaces* CharacterInstanceActorInterfaces::CharacterInstanceActorInterfaces();
void _GLOBAL_$I$z__Projects_Driver4_Life_Instances_CLifeInstance_Character.cppGEaaaa();

#endif // PROJECTS_DRIVER4_LIFE_INSTANCES_CLIFEINSTANCE_CHARACTER_H
