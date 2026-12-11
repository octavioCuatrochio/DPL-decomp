// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARAIMANAGER_AICOPCARAIMANAGER_H
#define PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARAIMANAGER_AICOPCARAIMANAGER_H

enum AIFelonySystemChaseCarTypeEnum {
	E_CHASECARTYPE_COP = 0,
	E_CHASECARTYPE_GOON = 1,
	E_CHASECARTYPE_MISSION = 2,
	E_CHASECARTYPE_NUM_OF = 3,
	E_CHASECARTYPE_NONE = 4
};

enum AIFelonySystemPursuitTypeEnum {
	E_PURSUITTYPE_UNALLOCATED = 0,
	E_PURSUITTYPE_RANDOM = 1,
	E_PURSUITTYPE_TARGET = 2,
	E_PURSUITTYPE_NUM_OF = 3,
	E_PURSUITTYPE_NONE = 4
};

struct ICopCarAIManager : IVehicleBehaviourManager {
	ICopCarAIManager& operator=();
	ICopCarAIManager();
	ICopCarAIManager();
	/* vtable[1] */ virtual ICopCarAIManager(ICopCarAIManager*, int, void);
	/* vtable[2] */ virtual void Initialise();
	/* vtable[3] */ virtual void UpdateCellMapData();
	/* vtable[4] */ virtual void Step();
	/* vtable[5] */ virtual void CleanupAllChaseManagers();
	/* vtable[6] */ virtual bool RegisterChaseTarget();
	/* vtable[7] */ virtual void UnregisterChaseTarget();
	/* vtable[8] */ virtual bool CreateChaseCoordinator();
	/* vtable[9] */ virtual void DeleteChaseCoordinator();
	/* vtable[10] */ virtual CAutoPtr<AICopCarCoordinatorClass,int> GetChaseCoordinator();
	/* vtable[11] */ virtual bool RegisterChasePursuer();
	/* vtable[12] */ virtual void UnregisterChasePursuer();
	/* vtable[13] */ virtual bool CreateChaseAIBehaviour();
	/* vtable[14] */ virtual void DeleteChaseAIBehaviour();
	/* vtable[15] */ virtual void StartChaseAI();
	/* vtable[16] */ virtual void StopChaseAI();
	/* vtable[17] */ virtual uint32 GetNumChasePursuers();
	/* vtable[18] */ virtual uint32 GetNumChasePursuers();
	/* vtable[19] */ virtual CAutoPtr<AIChasePursuerClass,int> GetChasePursuerPtr();
	/* vtable[20] */ virtual CAutoPtr<const AIChasePursuerClass,int> GetNearestChasePursuer();
	/* vtable[21] */ virtual CAutoPtr<AICopCarCoordinatorClass,int> GetChaseCarCoordinator();
	/* vtable[22] */ virtual bool RegisterChaseAntiTarget();
	/* vtable[23] */ virtual void UnregisterChaseAntiTarget();
	/* vtable[24] */ virtual AIFelonySystemPursuitTypeEnum GetPursuitType();
	/* vtable[25] */ virtual CAutoPtr<AICopCarCoordinatorClass,int> SetVehicleInPursuit();
	/* vtable[26] */ virtual bool SetVehicleRandomRouteFinding();
	/* vtable[27] */ virtual bool SetPursuerAvoidingAntiTarget();
	/* vtable[28] */ virtual bool StopPursuerAvoidingAntiTarget();
	/* vtable[29] */ virtual bool RemoveVehicleFromPursuit();
	/* vtable[30] */ virtual void AddChaseCarsToMinimap();
	/* vtable[31] */ virtual void Notify_PursuerBecomingVirtualVehicle();
	/* vtable[32] */ virtual void Notify_PursuerBecomingCharacter();
	/* vtable[33] */ virtual AIChaseManagerClass* AIChaseManagerPtr();
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<AISearchPathFinderCellMapPortalClass,fuz::fixed_list_node_pointers> *data;
};

struct fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	AISearchPathFinderCellMapPortalClass& operator*();
	AISearchPathFinderCellMapPortalClass* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass, 16, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

struct pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

struct CAutoPtr<const AIChasePursuerClass,int> {
	AIChasePursuerClass *m_pPointer;
	
	CAutoPtr<const AIChasePursuerClass,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const AIChasePursuerClass,int>& operator=();
	AIChasePursuerClass* operator->();
	AIChasePursuerClass* operator AIChasePursuerClass *();
	bool operator<();
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type AICopCarAIManagerClass virtual table[37];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<AICopCarAIManagerClass,ESingletonType_CopCarAIManager,ECageType_CopCarAIManager> singletonAICopCarAIManager;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

void AICopCarAIManagerClass::~AICopCarAIManagerClass(int __in_chrg);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void void fuz::memory_op::resolve_trivial<false>::destruct_iterator_range<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass, 16, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> > >(fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from, fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > to);
pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<hamster::CAutoPtr<AIChasePursuerClass, int>, hamster::CAutoPtr<AICopCarAIClass, int>, 5, less<hamster::CAutoPtr<AIChasePursuerClass, int> >, ri::fuz_container_failure_policy>::equal_range(CAutoPtr<AIChasePursuerClass,int> &key);
pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<hamster::CAutoPtr<AIChaseTargetClass, int>, hamster::CAutoPtr<AICopCarCoordinatorClass, int>, 6, less<hamster::CAutoPtr<AIChaseTargetClass, int> >, ri::fuz_container_failure_policy>::equal_range(CAutoPtr<AIChaseTargetClass,int> &key);
creator_function_return_type hamster::CCagedObjectCreator<AICopCarAIManagerClass, ICopCarAIManager, 11>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AICopCarAIManager_AICopCarAIManager.cppsQaaaa();

#endif // PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARAIMANAGER_AICOPCARAIMANAGER_H
