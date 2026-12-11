// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_LIFESYSTEM_H
#define PROJECTS_DRIVER4_LIFE_LIFESYSTEM_H

struct IPlayer : IMovingObject {
	IPlayer& operator=();
	IPlayer();
	IPlayer();
	/* vtable[1] */ virtual IPlayer(IPlayer*, int, void);
	/* vtable[14] */ virtual void Step();
	/* vtable[15] */ virtual void OverrideShootingCoordinates();
	/* vtable[16] */ virtual CAutoPtr<const CCharacter,int> GetCharacter();
	/* vtable[17] */ virtual CAutoPtr<CCharacter,int> GetCharacter();
	/* vtable[18] */ virtual void SetPlayerPosition();
	/* vtable[19] */ virtual CAutoPtr<ILifeInstance_Character,int> GetPlayerInstance();
	/* vtable[20] */ virtual CAutoPtr<IPlayerDriverBehaviour,int> GetDriverBehaviour();
	/* vtable[21] */ virtual bool GetEnabled();
};

struct SPingRadii {
	float fIn;
	float fOut;
};

struct SDensity {
	MAreal m_overrideDensity;
	MAreal m_density;
};

struct CLifeSystem {
private:
	SpoolCentre *m_pSpoolCentre;
	CLifeEventDataManager *m_lifeEventDataManager;
	IPlayer *m_piPlayer;
	int m_iPlayerIsDeadTimer;
	SPingRadii m_radii;
	uint32 m_lifeTimeClicks;
	CAutoPtr<ILifeActor,int> m_pPlayerActor;
	LifeAcquirableVehicleManagerAutoPtrClass m_pLifeAcquirableVehicleManager;
	unsigned int m_characterManagerStepCounter;
	SDensity m_populationDensity[3];
	fixed_list<int,20,ri::fuz_container_failure_policy> m_vehicleExclusionList;
	VehicleSpecificationAutoPtrVectorClass m_AIManagerVehicleSpecificationAutoPtrVectorPrevious;
	
public:
	CLifeSystem& operator=();
	CLifeSystem();
	CLifeSystem();
	CLifeSystem(CLifeSystem*, int, void);
	void Initialise();
	void LoadLifeEvent();
	void Step();
	unsigned int GetNumberOfPlayers();
	IPlayer* GetPlayer();
	IPlayer* GetPlayer();
	IMovingObject* GetPlayerMovingObject();
	ICharacter* GetPlayerCharacter();
	IMovingObject* GetPlayerVehicle();
	MAv4 GetPlayerPosition();
	void RegisterPlayer(IPlayer *piPlayer);
	void UnregisterPlayer();
	void RegisterPlayerActor(CAutoPtr<ILifeActor,int> pActor);
	void UnregisterPlayerActor();
	CAutoPtr<ILifeActor,int> GetPlayerActor();
	SPingRadii GetPingRadii();
	void SetPingRadii(SPingRadii radii);
	void MovePlayer(MAv4ref playerPosition);
	unsigned int characterManagerStepCounter();
	void SetPopulationOverrideDensity(type type, MAreal value);
	void SetPopulationDensity(type type, MAreal value);
	void ExcludeCivilianVehicle(int assetID);
	void IncludeCivilianVehicle(int assetID);
	fixed_list<int,20,ri::fuz_container_failure_policy>& GetCivilianVehicleExclusionList();
	void generateAIManagerVehicleSpecificationAutoPtrVector(VehicleSpecificationAutoPtrVectorClass &AIManagerVehicleSpecificationAutoPtrVectorDriving, VehicleSpecificationAutoPtrVectorClass &AIManagerVehicleSpecificationAutoPtrVectorParked);
private:
	void ActivateDensityValue(type type);
};

extern bool g_bLifeSystemUp;
extern bool g_bLifePlayerInit;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern CSingleton<CLifeSystem,ESingletonType_LifeSystem,ECageType_End> singleton_lifeSystem;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern size_t boost::mpl::size_t<2>::value;
extern SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

void CLifeSystem::~CLifeSystem(int __in_chrg);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node();
FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
void void hamster::SHamsterDelete::operator()<CCollisionWatchList>(CCollisionWatchList *pPointer);
creator_function_return_type hamster::CHamsterObjectCreator<CLifeSystem, CLifeSystem>::Create();
deleter_node*& ri_detail::singleton::deleter_list_begin();
void ri::singleton<SLifeEventDebugging>::destroy_node();
void void hamster::DeleteSingletonObjectVar<CLifeSystem_AIChaseCoordinator>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CLifeVisuals>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CCollectableManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CLifeSystemCommentLog>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CCollisionWatchList>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CCountdownClock>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CTargetManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CLifeSystemRandom>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<ISimulation>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<ISFXServer>(ESingletonType eSingletonType);
void ri_detail::singleton::delete_all();
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();
void _GLOBAL_$I$z__Projects_Driver4_Life_LifeSystem.cpphHaaaa();

#endif // PROJECTS_DRIVER4_LIFE_LIFESYSTEM_H
