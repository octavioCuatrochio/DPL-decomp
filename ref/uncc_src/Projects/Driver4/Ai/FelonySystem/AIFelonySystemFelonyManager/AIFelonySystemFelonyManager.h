// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_FELONYSYSTEM_AIFELONYSYSTEMFELONYMANAGER_AIFELONYSYSTEMFELONYMANAGER_H
#define PROJECTS_DRIVER4_AI_FELONYSYSTEM_AIFELONYSYSTEMFELONYMANAGER_AIFELONYSYSTEMFELONYMANAGER_H

typedef uint16_t uint16;

struct AIVector2FloatClass {
private:
	float m_s;
	float m_t;
	
public:
	AIVector2FloatClass();
	AIVector2FloatClass();
	AIVector2FloatClass();
	AIVector2FloatClass();
	AIVector2FloatClass& operator=();
	float s();
	float t();
	void setS();
	void setT();
	AIVector2FloatClass operator+();
	AIVector2FloatClass& operator+=();
	AIVector2FloatClass operator-();
	AIVector2FloatClass& operator-=();
	AIVector2FloatClass operator-();
	AIVector2FloatClass operator*();
	AIVector2FloatClass& operator*=();
	bool operator==();
	bool operator!=();
	float dot();
	float norm();
	AIVector2FloatClass normalised();
	AIVector2FloatClass& normalise();
	void convertPointersFromOffsets();
	float length();
	float reciprocalLength();
};

struct CAutoPtr<const ICharacter,int> {
	ICharacter *m_pPointer;
	
	CAutoPtr<const ICharacter,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const ICharacter,int>& operator=();
	ICharacter* operator->();
	ICharacter* operator ICharacter *();
	bool operator<();
};

enum AIFelonySystemCopAlertStatusEnum {
	E_CAS_PASSIVE = 0,
	E_CAS_ACTIVE = 1,
	E_CAS_NUM_OF = 2
};

struct IFelonyManager : AcquirableVehicleManagerInterface {
	IFelonyManager& operator=();
	IFelonyManager();
	IFelonyManager();
	/* vtable[1] */ virtual IFelonyManager(IFelonyManager*, int, void);
	/* vtable[9] */ virtual void Step();
	/* vtable[10] */ virtual void Notify_VehiclePingOut();
	/* vtable[11] */ virtual void Notify_PlayerIsDead();
	/* vtable[12] */ virtual void Notify_PlayerIsArrested();
	/* vtable[13] */ virtual bool AddFelonySuspect();
	/* vtable[14] */ virtual bool RemoveFelonySuspect();
	/* vtable[15] */ virtual bool RemoveAllFelonySuspects();
	/* vtable[16] */ virtual bool IsCharacterRegistered();
	/* vtable[17] */ virtual int32 GetFelonIndex();
	/* vtable[18] */ virtual uint32 GetNumFelons();
	/* vtable[19] */ virtual CAutoPtr<const ICharacter,int> GetFelonCharacterPointer();
	/* vtable[20] */ virtual CAutoPtr<const IVehicle,int> GetFelonVehicle();
	/* vtable[21] */ virtual bool IsFelonBeingChased();
	/* vtable[22] */ virtual MAreal GetCopFelonyLevel();
	/* vtable[23] */ virtual MAreal GetGoonFelonyLevel();
	/* vtable[24] */ virtual MAreal GetFelonyLevel();
	/* vtable[25] */ virtual void SetFelonyLevel();
	/* vtable[26] */ virtual MAreal GetFelonsVehicleFelonyLevel();
	/* vtable[27] */ virtual void SetFelonsVehicleFelonyLevel();
	/* vtable[28] */ virtual MAreal GetVehicleFelonyLevel();
	/* vtable[29] */ virtual void SetVehicleFelonyLevel();
	/* vtable[30] */ virtual MAreal GetSuspicionLevel();
	/* vtable[31] */ virtual void SetSuspicionLevel();
	/* vtable[32] */ virtual bool GetRelevantFelonyLevelIsVehicles();
	/* vtable[33] */ virtual uint16 GetCopTimeAtLarge();
	/* vtable[34] */ virtual void SetCopTimeAtLarge();
	/* vtable[35] */ virtual uint16 GetGoonTimeAtLarge();
	/* vtable[36] */ virtual void SetGoonTimeAtLarge();
	/* vtable[37] */ virtual bool GetChaseCarBehaviourFlag();
	/* vtable[38] */ virtual void SetChaseCarBehaviourFlag();
	/* vtable[39] */ virtual bool GetFelonIsImmune();
	/* vtable[40] */ virtual void SetFelonIsImmune();
	/* vtable[41] */ virtual void CreatePatrolCharacterOnFoot();
	/* vtable[42] */ virtual void CreatePatrolVehicleUnit();
	/* vtable[43] */ virtual void CreatePatrolHelicopterUnit();
	/* vtable[44] */ virtual void DeletePatrolCharacter();
	/* vtable[45] */ virtual void DeletePatrolVehicle();
	/* vtable[46] */ virtual void DeleteAllChaseEntities();
	/* vtable[47] */ virtual uint32 GetNumChaseHelicopters();
	/* vtable[48] */ virtual CAutoPtr<AIHelicopterClass,int> GetChaseHelicopter();
	/* vtable[49] */ virtual bool DeleteChaseHelicopter();
	/* vtable[50] */ virtual uint32 GetNumPatrolCharacters();
	/* vtable[51] */ virtual CAutoPtr<AIFelonySystemPatrolCharacterClass,int> GetPatrolCharacter();
	/* vtable[52] */ virtual uint32 GetNumPatrolVehicles();
	/* vtable[53] */ virtual CAutoPtr<AIFelonySystemPatrolVehicleClass,int> GetPatrolVehicle();
	/* vtable[54] */ virtual uint32 GetNumPatrolCharactersInVolume();
	/* vtable[55] */ virtual uint32 GetNumPatrolVehiclesInVolume();
	/* vtable[56] */ virtual MAreal GetChaseCarPatrolDensity();
	/* vtable[57] */ virtual void SetChaseCarPatrolDensity();
	/* vtable[58] */ virtual uint8 GetChaseCarMaxChasers();
	/* vtable[59] */ virtual void SetChaseCarMaxChasers();
	/* vtable[60] */ virtual MAreal GetChaseCarArmourLevel();
	/* vtable[61] */ virtual void SetChaseCarArmourLevel();
	/* vtable[62] */ virtual void AddChaseCarVehicleType();
	/* vtable[63] */ virtual void RemoveChaseCarVehicleType();
	/* vtable[64] */ virtual void RemoveAllChaseCarVehicleTypes();
	/* vtable[65] */ virtual void AddChaseCarCharacterType();
	/* vtable[66] */ virtual void RemoveChaseCarCharacterType();
	/* vtable[67] */ virtual void RemoveAllChaseCarCharacterTypes();
	/* vtable[68] */ virtual void AddChaseCarVehicleTint();
	/* vtable[69] */ virtual void RemoveChaseCarVehicleTint();
	/* vtable[70] */ virtual void RemoveAllChaseCarVehicleTints();
	/* vtable[71] */ virtual void AddChaseCarWeaponType();
	/* vtable[72] */ virtual void RemoveChaseCarWeaponType();
	/* vtable[73] */ virtual void RemoveAllChaseCarWeaponTypes();
	/* vtable[74] */ virtual AIFelonySystemCopAlertStatusEnum GetCopAlertStatus();
	/* vtable[75] */ virtual void AddPatrolCharactersToMinimap();
	/* vtable[76] */ virtual void EnableCops();
	/* vtable[77] */ virtual void SetMissionHelicopterInUse();
	/* vtable[78] */ virtual int GetMissionHelicopterInUseCount();
	/* vtable[79] */ virtual void SetMissionHelicopterInUseCount(IFelonyManager*, int, void);
	/* vtable[80] */ virtual void VehicleVehicleCollisionCallback();
	/* vtable[81] */ virtual void VehicleObjectCollisionCallback();
	/* vtable[82] */ virtual void VehiclePedestrianCollisionCallback();
	/* vtable[83] */ virtual void ShootWeaponCallback();
	/* vtable[84] */ virtual void ShootSceneryCallback();
	/* vtable[85] */ virtual void ShootVehicleCallback();
	/* vtable[86] */ virtual void ShootPedCallback();
	/* vtable[87] */ virtual void MeleePedCallback();
	/* vtable[88] */ virtual void ShootGrenadeCallback();
	/* vtable[89] */ virtual void JumpOnCarCallBack();
	/* vtable[90] */ virtual void ScarePedsWithVehicleCallback();
};

enum AIFelonySystemPatrolCarTypeEnum {
	E_PATROLCARTYPE_COP = 0,
	E_PATROLCARTYPE_GOON = 1,
	E_PATROLCARTYPE_NUM_OF = 2,
	E_PATROLCARTYPE_NONE = 3
};

enum AIFelonySystemVehicleFelonyTypeEnum {
	E_FEL_COLLISION_CIV_VEHICLE_MEDIUM = 0,
	E_FEL_COLLISION_CIV_VEHICLE_HARD = 1,
	E_FEL_COLLISION_CIV_PED_WOUNDED = 2,
	E_FEL_COLLISION_CIV_PED_KILLED = 3,
	E_FEL_COLLISION_COP_PED_WOUNDED = 4,
	E_FEL_COLLISION_COP_PED_KILLED = 5,
	E_FEL_COLLISION_SCENERY_MEDIUM = 6,
	E_FEL_COLLISION_SCENERY_HARD = 7,
	E_FEL_COLLISION_SMASHABLE = 8,
	E_FEL_OFFROAD = 9,
	E_FEL_TRAFFIC_SPEEDING = 10,
	E_FEL_TRAFFIC_REDLIGHT = 11,
	E_FEL_TRAFFIC_SKIDDING = 12,
	E_FEL_TRAFFIC_SCARING_PEDS = 13,
	E_FEL_TRAFFIC_SPEEDING_DANGEROUS = 14,
	E_FEL_TRAFFIC_WRONGWAY = 15,
	E_FEL_TRAFFIC_EVADING_ARREST = 16,
	E_FEL_VEHICLE_NUM_OF = 17,
	E_FEL_VEHICLE_NONE = 18
};

enum AIFelonySystemWeaponFelonyTypeEnum {
	E_FEL_WEAPON_DRAW = 0,
	E_FEL_WEAPON_FIRE = 1,
	E_FEL_WEAPON_DAMAGE = 2,
	E_FEL_WEAPON_DAMAGE_VEHICLE = 3,
	E_FEL_WEAPON_DAMAGE_VEHICLE_COP = 4,
	E_FEL_WEAPON_CIV_WOUND = 5,
	E_FEL_WEAPON_COP_WOUND = 6,
	E_FEL_WEAPON_CIV_KILL = 7,
	E_FEL_WEAPON_COP_KILL = 8,
	E_FEL_WEAPON_GRENADE = 9,
	E_FEL_WEAPON_STANDONCOPVEHICLE = 10,
	E_FEL_MELEE_CIV_WOUND = 11,
	E_FEL_MELEE_COP_WOUND = 12,
	E_FEL_MELEE_CIV_KILL = 13,
	E_FEL_MELEE_COP_KILL = 14,
	E_FEL_GTA_OCCUPIED_CIV = 15,
	E_FEL_GTA_UNOCCUPIED_COP = 16,
	E_FEL_GTA_OCCUPIED_COP = 17,
	E_FEL_WEAPON_NUM_OF = 18,
	E_FEL_WEAPON_NONE = 19
};

enum AIFelonySystemInCarWeaponFelonyTypeEnum {
	E_FEL_INCAR_WEAPON_DRAW = 0,
	E_FEL_INCAR_WEAPON_FIRE = 1,
	E_FEL_INCAR_WEAPON_DAMAGE = 2,
	E_FEL_INCAR_WEAPON_DAMAGE_VEHICLE = 3,
	E_FEL_INCAR_WEAPON_DAMAGE_VEHICLE_COP = 4,
	E_FEL_INCAR_WEAPON_CIV_WOUND = 5,
	E_FEL_INCAR_WEAPON_COP_WOUND = 6,
	E_FEL_INCAR_WEAPON_CIV_KILL = 7,
	E_FEL_INCAR_WEAPON_COP_KILL = 8,
	E_FEL_INCAR_WEAPON_GRENADE = 9,
	E_FEL_INCAR_WEAPON_NUM_OF = 10,
	E_FEL_INCAR_WEAPON_NONE = 11
};

enum ENotification {
	ENotification_Bad = -3,
	ENotification_Undef = -2,
	ENotification_None = -1,
	ENotification_StartedAttemptingToGetIn = 0,
	ENotification_StartedGettingIn = 1,
	ENotification_StartedAttemptingToGetOut = 2,
	ENotification_StartedGettingOut = 3,
	ENotification_InVehicle = 4,
	ENotification_OutOfVehicle = 5,
	ENotification_GettingOnBoat = 6,
	ENotification_OnBoat = 7
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,fuz::fixed_list_node_pointers> *data;
};

extern int copDiff;
extern float AIFelonySystemFelonyManagerClass::m_rVisibilityRangeSquaredArray[2];
extern float AIFelonySystemFelonyManagerClass::m_rVisibilityHorizontalAngleCosineArray[2];
extern float AIFelonySystemFelonyManagerClass::m_rVisibilityVerticalAngleCosineArray[2];
extern float AIFelonySystemFelonyManagerClass::m_rAudibilityRangeSquaredArray[2];
extern float AIFelonySystemFelonyManagerClass::chaseCarParameterContributorObstructionScaleFactorArray[5];
extern float AIFelonySystemFelonyManagerClass::chaseCarParameterContributorAggressionScaleFactorArray[5];
extern float AIFelonySystemFelonyManagerClass::chaseCarParameterContributorPowerScaleFactorArray[5];
extern float AIFelonySystemFelonyManagerClass::chaseCarParameterContributorRiskScaleFactorArray[5];
extern tVehicleModelUID AIFelonySystemFelonyManagerClass::AIFelonySystemVehicleTypeArray[2];
extern tVehicleModelUID AIFelonySystemFelonyManagerClass::AIFelonySystemSecondaryVehicleTypeArray[2];
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type AIFelonySystemFelonyManagerClass::ICharacterObserver virtual table[4];
extern __vtbl_ptr_type AIFelonySystemFelonyManagerClass virtual table[92];
extern __vtbl_ptr_type IInterface virtual table[3];
extern AIFelonySystemFelonyDataClass AIFelonySystemFelonyManagerClass::AIFelonySystemVehicleFelonyDataClassArray[17];
extern AIFelonySystemFelonyDataClass AIFelonySystemFelonyManagerClass::AIFelonySystemWeaponFelonyDataClassArray[18];
extern AIFelonySystemFelonyDataClass AIFelonySystemFelonyManagerClass::AIFelonySystemInCarWeaponFelonyDataClassArray[10];
extern AIFelonySystemPursuitDifficultyParameterPacket AIFelonySystemFelonyManagerClass::AIFelonySystemPursuitDifficultyParameterPacketArray[4];
extern CSingleton<AIFelonySystemFelonyManagerClass,ESingletonType_FelonyManager,ECageType_FelonyManager> singletonAIFelonySystemFelonyManager;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern size_t boost::mpl::size_t<8>::value;

void AIFelonySystemFelonyManagerClass::~AIFelonySystemFelonyManagerClass(int __in_chrg);
collidedVehicleData* IFelonyManager::VehicleVehicleCollisionCallback__32AIFelonySystemFelonyManagerClassGQ27hamstert8CAutoPtr2Z8IVehicleZiT1P4MAv3.0::collidedVehicleData::collidedVehicleData();
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void fuz::fixed_list<EWeapons, 5, ri::fuz_container_failure_policy>::remove(EWeapons &val);
pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<hamster::CAutoPtr<IVehicle, int>, float, 20, less<hamster::CAutoPtr<IVehicle, int> >, ri::fuz_container_failure_policy>::equal_range(CAutoPtr<const IVehicle,int> &key);
pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<hamster::CAutoPtr<ICharacter, int>, AIFelonySystemFelonySuspectClass, 5, less<hamster::CAutoPtr<ICharacter, int> >, ri::fuz_container_failure_policy>::equal_range(CAutoPtr<const ICharacter,int> &key);
MAreal& fuz::fixed_map<hamster::CAutoPtr<IVehicle, int>, float, 20, less<hamster::CAutoPtr<IVehicle, int> >, ri::fuz_container_failure_policy>::operator[](CAutoPtr<const IVehicle,int> &key);
fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > fuz::fixed_list<pair<hamster::CAutoPtr<ICharacter, int>, AIFelonySystemFelonySuspectClass>, 5, ri::fuz_container_failure_policy>::insert(fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > at, pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass> &val);
creator_function_return_type hamster::CCagedObjectCreator<AIFelonySystemFelonyManagerClass, IFelonyManager, 12>::Create();
void fuz::fixed_list<d4::assets::character::type, 5, ri::fuz_container_failure_policy>::remove(ECharacterType &val);
void fuz::fixed_list<int, 5, ri::fuz_container_failure_policy>::remove(int32 &val);
void fuz::fixed_list<tVehicleModelUID, 5, ri::fuz_container_failure_policy>::remove(tVehicleModelUID &val);
pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<hamster::CAutoPtr<ICharacter, int>, AIFelonySystemFelonySuspectClass, 5, less<hamster::CAutoPtr<ICharacter, int> >, ri::fuz_container_failure_policy>::equal_range(CAutoPtr<const ICharacter,int> &key);
void _GLOBAL_$I$z__Projects_Driver4_Ai_FelonySystem_AIFelonySystemFelonyManager_AIFelonySystemFelonyManager.cppuEaaaa();

#endif // PROJECTS_DRIVER4_AI_FELONYSYSTEM_AIFELONYSYSTEMFELONYMANAGER_AIFELONYSYSTEMFELONYMANAGER_H
