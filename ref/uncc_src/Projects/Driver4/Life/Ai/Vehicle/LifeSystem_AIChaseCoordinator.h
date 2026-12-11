// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_AI_VEHICLE_LIFESYSTEM_AICHASECOORDINATOR_H
#define PROJECTS_DRIVER4_LIFE_AI_VEHICLE_LIFESYSTEM_AICHASECOORDINATOR_H

typedef CAutoPtr<CLife_AIPursuer,int> TPursuerPointer;
// warning: multiple differing types with the same name (type name not equal)
typedef CAutoPtr<CLife_AITarget,int> TTargetPointer;
typedef CAutoPtr<CLife_AIAntiTarget,int> TAntiTargetPointer;

struct CAutoPtr<CLife_AIPursuer,int> {
	CLife_AIPursuer *m_pPointer;
	
	CAutoPtr<CLife_AIPursuer,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CLife_AIPursuer,int>& operator=();
	CLife_AIPursuer* operator->();
	CLife_AIPursuer* operator CLife_AIPursuer *();
	bool operator<();
};

struct fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	TPursuerPointer& front();
	TPursuerPointer& front();
	TPursuerPointer& back();
	TPursuerPointer& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct CAutoPtr<CLife_AITarget,int> {
	CLife_AITarget *m_pPointer;
	
	CAutoPtr<CLife_AITarget,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CLife_AITarget,int>& operator=();
	CLife_AITarget* operator->();
	CLife_AITarget* operator CLife_AITarget *();
	bool operator<();
};

struct fixed_list<hamster::CAutoPtr<CLife_AITarget,int>,6,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<hamster::CAutoPtr<CLife_AITarget,int>,6,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	TTargetPointer& front();
	TTargetPointer& front();
	TTargetPointer& back();
	TTargetPointer& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<hamster::CAutoPtr<CLife_AITarget,int>,6,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct CAutoPtr<CLife_AIAntiTarget,int> {
	CLife_AIAntiTarget *m_pPointer;
	
	CAutoPtr<CLife_AIAntiTarget,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CLife_AIAntiTarget,int>& operator=();
	CLife_AIAntiTarget* operator->();
	CLife_AIAntiTarget* operator CLife_AIAntiTarget *();
	bool operator<();
};

struct fixed_list<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	TAntiTargetPointer& front();
	TAntiTargetPointer& front();
	TAntiTargetPointer& back();
	TAntiTargetPointer& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct CLifeSystem_AIChaseCoordinator {
private:
	fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy> m_pursuers;
	fixed_list<hamster::CAutoPtr<CLife_AITarget,int>,6,ri::fuz_container_failure_policy> m_targets;
	fixed_list<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,ri::fuz_container_failure_policy> m_antiTargets;
	
public:
	CLifeSystem_AIChaseCoordinator& operator=();
	CLifeSystem_AIChaseCoordinator();
	CLifeSystem_AIChaseCoordinator();
	CLifeSystem_AIChaseCoordinator(CLifeSystem_AIChaseCoordinator*, int, void);
	TPursuerPointer GetPursuer(CAutoPtr<ILifeActor,int> pActor);
	TTargetPointer GetTargetCharacter(CAutoPtr<ILifeActor,int> pActor);
	TAntiTargetPointer GetAntiTarget(CAutoPtr<ILifeActor,int> pActor);
	void LinkPursuerToTarget(TPursuerPointer pursuerObject, TTargetPointer targetObject);
	void UnlinkPursuerFromTarget(TPursuerPointer &pursuerObject, TTargetPointer &targetObject);
	void DeletePursuer(TPursuerPointer &pursuerObject);
	void DeleteTarget(TTargetPointer &targetObject);
	void StartRandomWander(TPursuerPointer pursuerObject);
	void StopRandomWander(TPursuerPointer &pursuerObject);
	void LinkPursuerToAntiTarget(TPursuerPointer &pursuerObject, TAntiTargetPointer &targetObject);
	void UnlinkPursuerFromAntiTarget(TPursuerPointer &pursuerObject, TAntiTargetPointer &targetObject);
	bool Stop(CAutoPtr<ILifeActor,int> pActor);
private:
	void RemovePursuer(TPursuerPointer &pursuerObject);
	void RemoveTarget(TTargetPointer &targetObject);
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<CLife_AIPursuer,int>,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<CLife_AITarget,int>,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<CLife_AIAntiTarget,int>,fuz::fixed_list_node_pointers> *data;
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern CSingleton<CLifeSystem_AIChaseCoordinator,ESingletonType_LifeSystem_AIChaseCoordinator,ECageType_End> g_lifeSystem_ChaseCoordinator;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

void CLifeSystem_AIChaseCoordinator::~CLifeSystem_AIChaseCoordinator(int __in_chrg);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node();
FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
deleter_node*& ri_detail::singleton::deleter_list_begin();
void ri::singleton<SLifeEventDebugging>::destroy_node();
void void hamster::SHamsterDelete::operator()<CLife_AIPursuer>(CLife_AIPursuer *pPointer);
void void hamster::SHamsterDelete::operator()<CLife_AITarget>(CLife_AITarget *pPointer);
creator_function_return_type hamster::CHamsterObjectCreator<CLifeSystem_AIChaseCoordinator, CLifeSystem_AIChaseCoordinator>::Create();
void ri_detail::singleton::delete_all();
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();
void _GLOBAL_$I$z__Projects_Driver4_Life_Ai_Vehicle_LifeSystem_AIChaseCoordinator.cppALaaaa();

#endif // PROJECTS_DRIVER4_LIFE_AI_VEHICLE_LIFESYSTEM_AICHASECOORDINATOR_H
