// STATUS: NOT STARTED

#include "LifeSystem_AIChaseCoordinator.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb11061;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct SHamsterObject_OnHeap<CLifeSystem_AIChaseCoordinator,hamster::ESingletonType,ESingletonType_LifeSystem_AIChaseCoordinator,CLifeSystem_AIChaseCoordinator> {
	SHamsterObject_OnHeap<CLifeSystem_AIChaseCoordinator,hamster::ESingletonType,ESingletonType_LifeSystem_AIChaseCoordinator,CLifeSystem_AIChaseCoordinator>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CLifeSystem_AIChaseCoordinator,hamster::ESingletonType,ESingletonType_LifeSystem_AIChaseCoordinator,CLifeSystem_AIChaseCoordinator>,hamster::SHamsterObject_InCage<CLifeSystem_AIChaseCoordinator,hamster::ESingletonType,ESingletonType_LifeSystem_AIChaseCoordinator,CLifeSystem_AIChaseCoordinator,ECageType_End> > : SHamsterObject_OnHeap<CLifeSystem_AIChaseCoordinator,hamster::ESingletonType,ESingletonType_LifeSystem_AIChaseCoordinator,CLifeSystem_AIChaseCoordinator> {
};

struct CHamsterObject<CLifeSystem_AIChaseCoordinator,hamster::ESingletonType,ESingletonType_LifeSystem_AIChaseCoordinator,CLifeSystem_AIChaseCoordinator,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CLifeSystem_AIChaseCoordinator,hamster::ESingletonType,ESingletonType_LifeSystem_AIChaseCoordinator,CLifeSystem_AIChaseCoordinator>,hamster::SHamsterObject_InCage<CLifeSystem_AIChaseCoordinator,hamster::ESingletonType,ESingletonType_LifeSystem_AIChaseCoordinator,CLifeSystem_AIChaseCoordinator,ECageType_End> > {
};

struct CSingleton<CLifeSystem_AIChaseCoordinator,ESingletonType_LifeSystem_AIChaseCoordinator,ECageType_End> : CHamsterObject<CLifeSystem_AIChaseCoordinator,hamster::ESingletonType,ESingletonType_LifeSystem_AIChaseCoordinator,CLifeSystem_AIChaseCoordinator,ECageType_End> {
};

struct fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	TPursuerPointer& operator*();
	TPursuerPointer* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer, int>, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	TPursuerPointer& operator*();
	TPursuerPointer* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	TTargetPointer& operator*();
	TTargetPointer* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget, int>, 6, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	TTargetPointer& operator*();
	TTargetPointer* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	TAntiTargetPointer& operator*();
	TAntiTargetPointer* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget, int>, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	TAntiTargetPointer& operator*();
	TAntiTargetPointer* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t = {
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
			}
		}
	}
};

static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
static PI_HANDLE GadgetLookup::PI_HANDLE_INVALID;
CSingleton<CLifeSystem_AIChaseCoordinator,ESingletonType_LifeSystem_AIChaseCoordinator,ECageType_End> g_lifeSystem_ChaseCoordinator;
deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;
SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

CLifeSystem_AIChaseCoordinator* CLifeSystem_AIChaseCoordinator::CLifeSystem_AIChaseCoordinator() {
	fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AITarget,int>,6,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AITarget,int>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AITarget,int>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AITarget,int>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AITarget,int>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AITarget,int>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,ri::fuz_container_failure_policy> *this;
}

void CLifeSystem_AIChaseCoordinator::~CLifeSystem_AIChaseCoordinator(int __in_chrg) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
}

TPursuerPointer CLifeSystem_AIChaseCoordinator::GetPursuer(CAutoPtr<ILifeActor,int> pActor) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > itCurrent;
	TPursuerPointer pursuerObject;
	fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy> *this;
	creator_function_return_type p;
	fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<CLife_AIPursuer,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<CLife_AIPursuer,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<CLife_AIPursuer,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy> *this;
}

TTargetPointer CLifeSystem_AIChaseCoordinator::GetTargetCharacter(CAutoPtr<ILifeActor,int> pActor) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > itCurrent;
	TTargetPointer targetObject;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	creator_function_return_type p;
	fixed_list<hamster::CAutoPtr<CLife_AITarget,int>,6,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<CLife_AITarget,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<CLife_AITarget,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<CLife_AITarget,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::CAutoPtr<CLife_AITarget,int>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AITarget,int>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AITarget,int>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AITarget,int>,6,ri::fuz_container_failure_policy> *this;
}

TAntiTargetPointer CLifeSystem_AIChaseCoordinator::GetAntiTarget(CAutoPtr<ILifeActor,int> pActor) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > itCurrent;
	TAntiTargetPointer targetObject;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	creator_function_return_type p;
	fixed_list<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<CLife_AIAntiTarget,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<CLife_AIAntiTarget,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<CLife_AIAntiTarget,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,ri::fuz_container_failure_policy> *this;
}

void CLifeSystem_AIChaseCoordinator::LinkPursuerToTarget(TPursuerPointer pursuerObject, TTargetPointer targetObject) {}

void CLifeSystem_AIChaseCoordinator::LinkPursuerToAntiTarget(TPursuerPointer &pursuerObject, TAntiTargetPointer &targetObject) {
	CAutoPtr<CLife_AIPursuer,int> *this;
	CAutoPtr<CLife_AIAntiTarget,int> *this;
	CAutoPtr<CLife_AIPursuer,int> *this;
	CAutoPtr<CLife_AIAntiTarget,int> *this;
}

void CLifeSystem_AIChaseCoordinator::DeletePursuer(TPursuerPointer &pursuerObject) {
	CAutoPtr<CLife_AIPursuer,int> *this;
	CAutoPtr<CLife_AIPursuer,int> *this;
	CAutoPtr<CLife_AIPursuer,int> *this;
	CAutoPtr<CLife_AIPursuer,int> *this;
}

void CLifeSystem_AIChaseCoordinator::DeleteTarget(TTargetPointer &targetObject) {
	CAutoPtr<CLife_AITarget,int> *this;
	CAutoPtr<CLife_AITarget,int> *this;
	CAutoPtr<CLife_AITarget,int> *this;
	CAutoPtr<CLife_AITarget,int> *this;
}

void CLifeSystem_AIChaseCoordinator::StartRandomWander(TPursuerPointer pursuerObject) {}

void CLifeSystem_AIChaseCoordinator::StopRandomWander(TPursuerPointer &pursuerObject) {
	CAutoPtr<CLife_AIPursuer,int> *this;
	CAutoPtr<CLife_AIPursuer,int> *this;
	CAutoPtr<CLife_AIPursuer,int> *this;
}

bool CLifeSystem_AIChaseCoordinator::Stop(CAutoPtr<ILifeActor,int> pActor) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > itCurrent;
	fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy> *this;
}

void CLifeSystem_AIChaseCoordinator::RemovePursuer(TPursuerPointer &pursuerObject) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > itCurrent;
	fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy> *this;
	CAutoPtr<CLife_AIPursuer,int> &rhs;
	fixed_list<hamster::CAutoPtr<CLife_AIPursuer,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	CAutoPtr<CLife_AIPursuer,int> &rpiObject;
	SHamsterDelete d;
	CAutoPtr<CLife_AIPursuer,int> &r;
}

void CLifeSystem_AIChaseCoordinator::RemoveTarget(TTargetPointer &targetObject) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > itCurrent;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	CAutoPtr<CLife_AITarget,int> &rhs;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	CAutoPtr<CLife_AITarget,int> &rpiObject;
	SHamsterDelete d;
	CAutoPtr<CLife_AITarget,int> &r;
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

SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node() {}

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData) {
	CFileChunker chunky;
	int nNumberOfTastyNutritiousChunks;
	int nCurrentTastyNutritiousChunk;
	int nChunkIndex;
	SLifeDataObjects *pCreatedData;
}

FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData) {
	CFileChunker chunky;
	int nNumberOfTastyNutritiousChunks;
	int nCurrentTastyNutritiousChunk;
	int nChunkIndex;
	SLifeDataObjects *pCreatedData;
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

deleter_node*& ri_detail::singleton::deleter_list_begin() {}

void SLifeEventDebugging::Reset() {}

void CLifeSystem_AIChaseCoordinator::UnlinkPursuerFromTarget(TPursuerPointer &pursuerObject, TTargetPointer &targetObject) {
	CAutoPtr<CLife_AIPursuer,int> *this;
	CAutoPtr<CLife_AITarget,int> *this;
}

void CLifeSystem_AIChaseCoordinator::UnlinkPursuerFromAntiTarget(TPursuerPointer &pursuerObject, TAntiTargetPointer &targetObject) {
	CAutoPtr<CLife_AIPursuer,int> *this;
	CAutoPtr<CLife_AIPursuer,int> *this;
	CAutoPtr<CLife_AIAntiTarget,int> *this;
}

void ri::singleton<SLifeEventDebugging>::destroy_node() {}

void void hamster::SHamsterDelete::operator()<CLife_AIPursuer>(CLife_AIPursuer *pPointer) {
	ECageType eCage;
	CLife_AIPursuer *ptr;
	ECageType eCage;
}

void void hamster::SHamsterDelete::operator()<CLife_AITarget>(CLife_AITarget *pPointer) {
	ECageType eCage;
	CLife_AITarget *ptr;
	ECageType eCage;
}

creator_function_return_type hamster::CHamsterObjectCreator<CLifeSystem_AIChaseCoordinator, CLifeSystem_AIChaseCoordinator>::Create() {}

void ri_detail::singleton::delete_all() {
	deleter_node *p;
	deleter_type del;
}

SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Ai_Vehicle_LifeSystem_AIChaseCoordinator.cppALaaaa() {}
