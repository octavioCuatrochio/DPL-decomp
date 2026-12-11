// STATUS: NOT STARTED

#include "AICopCarAIManagerChaseManager.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb10984;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >& operator*();
	pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<hamster::CAutoPtr<AIChasePursuerClass, int>, hamster::CAutoPtr<AICopCarAIClass, int> >, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >& operator*();
	pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<hamster::CAutoPtr<AIChaseTargetClass, int>, hamster::CAutoPtr<AICopCarCoordinatorClass, int> >, 6, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
static PI_HANDLE GadgetLookup::PI_HANDLE_INVALID;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

AIChaseManagerClass* AIChaseManagerClass::AIChaseManagerClass() {
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_map<hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int>,6,less<hamster::CAutoPtr<AIChaseTargetClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,ri::fuz_container_failure_policy> *this;
}

void AIChaseManagerClass::~AIChaseManagerClass(int __in_chrg) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > chaseCarCoordinatorMapIterator;
	SHamsterDelete d;
	fixed_map<hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int>,6,less<hamster::CAutoPtr<AIChaseTargetClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > chaseCarAIMapIterator;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	SHamsterDelete d;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
}

uint8 AIChaseManagerClass::UpdateAllCoordinators() {
	uint8 numDeletions;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > chaseCarCoordinatorMapIterator;
	SHamsterDelete d;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
}

void AIChaseManagerClass::Cleanup() {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > chaseCarCoordinatorMapIterator;
	SHamsterDelete d;
	fixed_map<hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int>,6,less<hamster::CAutoPtr<AIChaseTargetClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > chaseCarAIMapIterator;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IVehicle,int> pVehicle;
	SHamsterDelete d;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
}

CAutoPtr<AIChasePursuerClass,int> AIChaseManagerClass::GetChasePursuerPtr(CAutoPtr<CCharacter,int> pCharacter) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
}

CAutoPtr<AICopCarAIClass,int> AIChaseManagerClass::GetChaseCarAIPtr(CAutoPtr<AIChasePursuerClass,int> piPursuer) {
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
}

CAutoPtr<const AIChasePursuerClass,int> AIChaseManagerClass::GetNearestChasePursuer(MAv3 &positionToCheck, MAreal &outDistanceSquared) {
	CAutoPtr<const AIChasePursuerClass,int> currentClosestChasePursuer;
	MAreal currentClosestDistSquared;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > chaseCarAIMapIterator;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	AIChasePursuerClass *p;
	AIChasePursuerClass *from;
	MAv3 &rhs;
	MAv3 &rhs;
	MAv3 dummy;
	MAreal result;
}

void AIChaseManagerClass::StartChaseAI(CAutoPtr<AIChasePursuerClass,int> piPursuer) {
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
}

void AIChaseManagerClass::StopChaseAI(CAutoPtr<AIChasePursuerClass,int> piPursuer) {
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
}

CAutoPtr<AICopCarCoordinatorClass,int> AIChaseManagerClass::GetChaseCoordinatorPtr(CAutoPtr<AIChaseTargetClass,int> chaseTargetPtr) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
}

void AIChaseManagerClass::RegisterChaseAntiTarget(CAutoPtr<AIChaseAntiTargetClass,int> inChaseAntiTargetPtr) {
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,ri::fuz_container_failure_policy> *this;
}

void AIChaseManagerClass::ReassignChaseAIToNewCoordinator(CAutoPtr<AIChasePursuerClass,int> piPursuer, CAutoPtr<AIChaseTargetClass,int> newChaseTarget) {
	AIChaseManagerClass *this;
	CAutoPtr<AICopCarAIClass,int> chaseCarAIPtr;
	AIChaseManagerClass *this;
	CAutoPtr<AICopCarAIClass,int> chaseCarAIPtr;
}

void AIChaseManagerClass::AddChaseCarsToMinimap(AIFelonySystemChaseCarTypeEnum chaseCarType) {
	bool copAlertStatus;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	SMapItem item;
}

void AIChaseManagerClass::Notify_PursuerBecomingVirtualVehicle(CAutoPtr<AIChasePursuerClass,int> inChasePursuer) {
	CAutoPtr<AICopCarAIClass,int> piCopCarAI;
	CAutoPtr<IVehicle,int> piVehicle;
}

void AIChaseManagerClass::Notify_PursuerBecomingCharacter(CAutoPtr<AIChasePursuerClass,int> inChasePursuer) {
	CAutoPtr<IVehicle,int> piVehicle;
	CAutoPtr<AICopCarAIClass,int> piCopCarAI;
	Class tempJourney;
	CAutoPtr<IVehicle,int> piVehicle;
	AICivilianCarAutoPtrClass civilianCar;
	AICivilianCarAutoPtrClass inCivilianCarPointer;
	AICivilianCarClass *this;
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

MAv4 AIChasePursuerClass::GetPursuerPosition() {
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	uint128_t t1;
	uint128_t t2;
}

MAreal AIChasePursuerClass::GetPursuerHeading() {
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
}

void AI::Civilian::Journey::Class::~Class(int __in_chrg) {
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
}

Class* AI::Civilian::Journey::Class::Class() {
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentClass *,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentClass *,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentClass *,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentClass *,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentClass *,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentClass *,32,ri::fuz_container_failure_policy> *this;
}

void AIChaseManagerClass::UpdateAllChaseCarAIs(uint8 &iterateCount, int8 chaseAIToFlagSafeDevirt, int8 chaseAIToMacroUpdate, int8 chaseAIToMicroUpdate, int8 chaseAIToDriveUpdate) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > copCarAIMapIterator;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
}

pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<hamster::CAutoPtr<AIChasePursuerClass, int>, hamster::CAutoPtr<AICopCarAIClass, int>, 5, less<hamster::CAutoPtr<AIChasePursuerClass, int> >, ri::fuz_container_failure_policy>::equal_range(CAutoPtr<AIChasePursuerClass,int> &key) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	CAutoPtr<AIChasePursuerClass,int> &__y;
	CAutoPtr<AIChasePursuerClass,int> &rhs;
	CAutoPtr<AIChasePursuerClass,int> &__x;
	CAutoPtr<AIChasePursuerClass,int> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

void AIChaseManagerClass::RegisterChasePursuer(CAutoPtr<AIChasePursuerClass,int> piPursuer) {}

void AIChaseManagerClass::UnregisterChasePursuer(CAutoPtr<AIChasePursuerClass,int> piPursuer) {
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
	fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void AIChaseManagerClass::AddChaseAIBehaviour(CAutoPtr<AIChasePursuerClass,int> piPursuer, CAutoPtr<AICopCarAIClass,int> inBehaviour) {}

void AIChaseManagerClass::RemoveChaseAIBehaviour(CAutoPtr<AIChasePursuerClass,int> piPursuer) {
	SHamsterDelete d;
}

CAutoPtr<AIChasePursuerClass,int> AIChaseManagerClass::GetChasePursuerPtr(uint32 chasePursuerIndex) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
}

CAutoPtr<AICopCarAIClass,int> AIChaseManagerClass::GetChaseCarAIPtr(uint32 chasePursuerIndex) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
}

pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<hamster::CAutoPtr<AIChaseTargetClass, int>, hamster::CAutoPtr<AICopCarCoordinatorClass, int>, 6, less<hamster::CAutoPtr<AIChaseTargetClass, int> >, ri::fuz_container_failure_policy>::equal_range(CAutoPtr<AIChaseTargetClass,int> &key) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int>,6,less<hamster::CAutoPtr<AIChaseTargetClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy> *this;
	fixed_map<hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int>,6,less<hamster::CAutoPtr<AIChaseTargetClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy> *this;
	CAutoPtr<AIChaseTargetClass,int> &__y;
	CAutoPtr<AIChaseTargetClass,int> &rhs;
	CAutoPtr<AIChaseTargetClass,int> &__x;
	CAutoPtr<AIChaseTargetClass,int> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

void AIChaseManagerClass::RegisterChaseTarget(CAutoPtr<AIChaseTargetClass,int> inChaseTarget) {}

void AIChaseManagerClass::UnregisterChaseTarget(CAutoPtr<AIChaseTargetClass,int> inChaseTargetPtr) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
}

void AIChaseManagerClass::AddChaseCoordinator(CAutoPtr<AIChaseTargetClass,int> inChaseTargetPtr, CAutoPtr<AICopCarCoordinatorClass,int> inCoordinator) {}

void AIChaseManagerClass::RemoveChaseCoordinator(CAutoPtr<AIChaseTargetClass,int> inChaseTargetPtr) {
	SHamsterDelete d;
}

CAutoPtr<AIChaseTargetClass,int> AIChaseManagerClass::GetChaseTargetPtr(uint32 chaseTargetIndex) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
}

CAutoPtr<AICopCarCoordinatorClass,int> AIChaseManagerClass::GetChaseCoordinatorPtr(uint32 chaseTargetIndex) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
}

void AIChaseManagerClass::UnregisterChaseAntiTarget(CAutoPtr<AIChaseAntiTargetClass,int> inChaseAntiTargetPtr) {}

CAutoPtr<AIChaseAntiTargetClass,int> AIChaseManagerClass::GetChaseAntiTargetPtr(uint32 chaseAntiTargetIndex) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
}

CAutoPtr<AICopCarCoordinatorClass,int> AIChaseManagerClass::AssignChaseAIToCoordinator(CAutoPtr<AIChasePursuerClass,int> piPursuer, CAutoPtr<AIChaseTargetClass,int> chaseTargetPtr) {
	CAutoPtr<AICopCarAIClass,int> chaseCarAIPtr;
	CAutoPtr<AICopCarCoordinatorClass,int> chaseCarCoordinatorPtr;
}

bool AIChaseManagerClass::UnassignChaseAIFromCoordinator(CAutoPtr<AIChasePursuerClass,int> piPursuer, bool resetRequired) {
	CAutoPtr<AICopCarAIClass,int> chaseCarAIPtr;
}

void AIChaseManagerClass::AssignAntiTargetToChaseAI(CAutoPtr<AIChaseAntiTargetClass,int> pAntiTargetPtr, CAutoPtr<AIChasePursuerClass,int> pPursuer) {}

void AIChaseManagerClass::UnassignAntiTargetFromChaseAI(CAutoPtr<AIChaseAntiTargetClass,int> pAntiTargetPtr, CAutoPtr<AIChasePursuerClass,int> pPursuer) {}

void void hamster::SHamsterDelete::operator()<AICopCarCoordinatorClass>(AICopCarCoordinatorClass *pPointer) {
	ECageType eCage;
	AICopCarCoordinatorClass *ptr;
	ECageType eCage;
}

void void hamster::SHamsterDelete::operator()<AICopCarAIClass>(AICopCarAIClass *pPointer) {
	ECageType eCage;
	AICopCarAIClass *ptr;
	ECageType eCage;
}

CAutoPtr<AICopCarAIClass,int>& fuz::fixed_map<hamster::CAutoPtr<AIChasePursuerClass, int>, hamster::CAutoPtr<AICopCarAIClass, int>, 5, less<hamster::CAutoPtr<AIChasePursuerClass, int> >, ri::fuz_container_failure_policy>::operator[](CAutoPtr<AIChasePursuerClass,int> &key) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	CAutoPtr<AIChasePursuerClass,int> &__a;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *at_prev;
	fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,fuz::fixed_list_node_pointers> *to;
	void *place;
}

CAutoPtr<AICopCarCoordinatorClass,int>& fuz::fixed_map<hamster::CAutoPtr<AIChaseTargetClass, int>, hamster::CAutoPtr<AICopCarCoordinatorClass, int>, 6, less<hamster::CAutoPtr<AIChaseTargetClass, int> >, ri::fuz_container_failure_policy>::operator[](CAutoPtr<AIChaseTargetClass,int> &key) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	CAutoPtr<AIChaseTargetClass,int> &__a;
	fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *at_prev;
	fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,fuz::fixed_list_node_pointers> *to;
	void *place;
}

void fuz::fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass, int>, 6, ri::fuz_container_failure_policy>::remove(CAutoPtr<AIChaseAntiTargetClass,int> &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	CAutoPtr<AIChaseAntiTargetClass,int> &rhs;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AICopCarAIManager_AICopCarAIManagerChaseManager_AICopCarAIManagerChaseManager.cppdCaaaa() {}
