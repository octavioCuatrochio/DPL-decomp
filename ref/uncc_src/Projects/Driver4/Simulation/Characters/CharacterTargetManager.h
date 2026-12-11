// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_CHARACTERS_CHARACTERTARGETMANAGER_H
#define PROJECTS_DRIVER4_SIMULATION_CHARACTERS_CHARACTERTARGETMANAGER_H

enum ETargetType {
	ETarget_Invalid = -1,
	ETarget_Position = 0,
	ETarget_Character = 1,
	ETarget_AIVehicle = 2,
	ETarget_AICharacter = 3,
	ETarget_NetVehicle = 4,
	ETarget_NetCharacter = 5,
	ETarget_Pedestrian = 6,
	ETarget_FelonyCharacter = 7,
	ETarget_FelonyVehicle = 8,
	ETarget_LifeSystemCharacter = 9,
	ETarget_LifeSystemVehicle = 10,
	ETarget_LifeSystemProp = 11,
	ETarget_LifeSystemHelicopter = 12,
	ETarget_FelonyHelicopter = 13
};

struct CCharacterTargetManager {
private:
	CAutoPtr<CTarget,int> m_p_targetHead;
	uint32 m_uiNumTargets;
	uint32 m_uiTargetArrayCount;
	CTarget m_a_targetArray[32];
	
public:
	CCharacterTargetManager& operator=();
	CCharacterTargetManager();
	CCharacterTargetManager();
	CCharacterTargetManager(CCharacterTargetManager*, int, void);
	CAutoPtr<CTarget,int> CreateTarget();
	void DeleteTarget(CAutoPtr<CTarget,int> &target);
	void Notify_Deletion(void *p_vDeleted, ETargetType eType);
	uint32 AcquireTargets(MAv4 vecCentre, float fRadius);
	CTarget& GetAcquiredTarget(uint32 uiTarget);
	CAutoPtr<CTarget,int> GetAcquiredTargetPtr(uint32 uiTarget);
	void CharacterHasLeftVehicle(CAutoPtr<ICharacter,int> piCharacter, CAutoPtr<IVehicle,int> piVehicle);
	void AssignParentCharacter(CAutoPtr<ICharacter,int> piCharacter, CAutoPtr<CTarget,int> p_target);
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern CSingleton<CCharacterTargetManager,ESingletonType_CharacterTargetManager,ECageType_End> singleton_CharacterTargetManager;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern size_t boost::mpl::size_t<8>::value;
extern SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node();
FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
deleter_node*& ri_detail::singleton::deleter_list_begin();
void CCharacterTargetManager::~CCharacterTargetManager(int __in_chrg);
void ri::singleton<SLifeEventDebugging>::destroy_node();
void void hamster::SHamsterDelete::operator()<CTarget>(CTarget *pPointer);
creator_function_return_type hamster::CHamsterObjectCreator<CCharacterTargetManager, CCharacterTargetManager>::Create();
void ri_detail::singleton::delete_all();
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_CharacterTargetManager.cpp4Haaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_CHARACTERS_CHARACTERTARGETMANAGER_H
