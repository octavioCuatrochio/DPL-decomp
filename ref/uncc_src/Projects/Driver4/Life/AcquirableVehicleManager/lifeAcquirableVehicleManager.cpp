// STATUS: NOT STARTED

#include "lifeAcquirableVehicleManager.h"

// warning: multiple differing types with the same name (size not equal)
struct SVehicle {
	CAutoPtr<IVehicle,int> piVehicle;
	CAutoPtr<ILifeInstance_Vehicle,int> piInstance;
};

struct LifeAcquirableVehicleManagerFindIfSameVehicleClass {
private:
	CAutoPtr<const IVehicle,int> m_vehicleAutoPtr;
	
public:
	LifeAcquirableVehicleManagerFindIfSameVehicleClass& operator=();
	LifeAcquirableVehicleManagerFindIfSameVehicleClass();
	LifeAcquirableVehicleManagerFindIfSameVehicleClass();
	bool operator()();
};

struct fixed_node<life_vehicle_acquisition::SVehicle,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	SVehicle value;
};

struct fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[128];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static SVehicle& get_node_value(/* parameters unknown */);
	static SVehicle& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<life_vehicle_acquisition::SVehicle,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<life_vehicle_acquisition::SVehicle,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<life_vehicle_acquisition::SVehicle,32,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<life_vehicle_acquisition::SVehicle,32,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	SVehicle& front();
	SVehicle& front();
	SVehicle& back();
	SVehicle& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<life_vehicle_acquisition::SVehicle,32,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct LifeAcquirableVehicleManagerClass : ILifeAcquirableVehicleManager {
private:
	fixed_list<life_vehicle_acquisition::SVehicle,32,ri::fuz_container_failure_policy> m_lVehicles;
	
public:
	LifeAcquirableVehicleManagerClass& operator=();
	LifeAcquirableVehicleManagerClass();
	LifeAcquirableVehicleManagerClass();
	/* vtable[1] */ virtual LifeAcquirableVehicleManagerClass(LifeAcquirableVehicleManagerClass*, int, void);
	/* vtable[11] */ virtual void lifeAcquirableVehicleManagerAddVehicle(CAutoPtr<IVehicle,int> vehicleAutoPtr, CAutoPtr<ILifeInstance_Vehicle,int> instanceAutoPtr);
	/* vtable[12] */ virtual void lifeAcquirableVehicleManagerRemoveVehicle(CAutoPtr<IVehicle,int> vehicleAutoPtr);
	/* vtable[4] */ virtual unsigned int acquirableVehicleManagerNumberOfVehicles();
	/* vtable[5] */ virtual CAutoPtr<IVehicle,int> acquirableVehicleManagerVehicle(unsigned int index);
	/* vtable[2] */ virtual float acquirableVehicleManagerMaximumHeight();
	/* vtable[3] */ virtual float acquirableVehicleManagerMaximumDistance();
	/* vtable[6] */ virtual CAutoPtr<IVehicle,int> acquirableVehicleManagerClosestVehicle(CAutoPtr<const ICharacter,int> piCharacter, float maximumDistance, float maximumSpeed);
	/* vtable[7] */ virtual void acquirableVehicleManagerBorrowVehicle(CAutoPtr<IVehicle,int> vehicleAutoPtr);
	/* vtable[8] */ virtual void acquirableVehicleManagerReturnVehicle();
	/* vtable[9] */ virtual CAutoPtr<ILifeInstance_Vehicle,int> GetMissionVehicle(CAutoPtr<const IVehicle,int> piVehicle);
	/* vtable[10] */ virtual CAutoPtr<ILifeInstance_Vehicle,int> GetMissionVehicle();
	/* vtable[13] */ virtual void clearVehicleList();
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<life_vehicle_acquisition::SVehicle,fuz::fixed_list_node_pointers> *data;
};

struct fixed_list_iterator<fuz::fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	SVehicle& operator*();
	SVehicle* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<life_vehicle_acquisition::SVehicle, 32, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct SHamsterObject_OnHeap<LifeAcquirableVehicleManagerClass,hamster::ESingletonType,ESingletonType_lifeAcquirableVehicleManager,LifeAcquirableVehicleManagerClass> {
	SHamsterObject_OnHeap<LifeAcquirableVehicleManagerClass,hamster::ESingletonType,ESingletonType_lifeAcquirableVehicleManager,LifeAcquirableVehicleManagerClass>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<LifeAcquirableVehicleManagerClass,hamster::ESingletonType,ESingletonType_lifeAcquirableVehicleManager,LifeAcquirableVehicleManagerClass>,hamster::SHamsterObject_InCage<LifeAcquirableVehicleManagerClass,hamster::ESingletonType,ESingletonType_lifeAcquirableVehicleManager,LifeAcquirableVehicleManagerClass,ECageType_End> > : SHamsterObject_OnHeap<LifeAcquirableVehicleManagerClass,hamster::ESingletonType,ESingletonType_lifeAcquirableVehicleManager,LifeAcquirableVehicleManagerClass> {
};

struct CHamsterObject<LifeAcquirableVehicleManagerClass,hamster::ESingletonType,ESingletonType_lifeAcquirableVehicleManager,LifeAcquirableVehicleManagerClass,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<LifeAcquirableVehicleManagerClass,hamster::ESingletonType,ESingletonType_lifeAcquirableVehicleManager,LifeAcquirableVehicleManagerClass>,hamster::SHamsterObject_InCage<LifeAcquirableVehicleManagerClass,hamster::ESingletonType,ESingletonType_lifeAcquirableVehicleManager,LifeAcquirableVehicleManagerClass,ECageType_End> > {
};

struct CSingleton<LifeAcquirableVehicleManagerClass,ESingletonType_lifeAcquirableVehicleManager,ECageType_End> : CHamsterObject<LifeAcquirableVehicleManagerClass,hamster::ESingletonType,ESingletonType_lifeAcquirableVehicleManager,LifeAcquirableVehicleManagerClass,ECageType_End> {
};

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

CSingleton<LifeAcquirableVehicleManagerClass,ESingletonType_lifeAcquirableVehicleManager,ECageType_End> LifeAcquirableVehicleManagerSingleton;
deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type LifeAcquirableVehicleManagerClass virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeAcquirableVehicleManagerClass::~LifeAcquirableVehicleManagerClass,
		/* .__delta2 = */ -30888
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeAcquirableVehicleManagerClass::acquirableVehicleManagerMaximumHeight,
		/* .__delta2 = */ -30520
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeAcquirableVehicleManagerClass::acquirableVehicleManagerMaximumDistance,
		/* .__delta2 = */ -30488
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeAcquirableVehicleManagerClass::acquirableVehicleManagerNumberOfVehicles,
		/* .__delta2 = */ -30600
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeAcquirableVehicleManagerClass::acquirableVehicleManagerVehicle,
		/* .__delta2 = */ -30592
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeAcquirableVehicleManagerClass::acquirableVehicleManagerClosestVehicle,
		/* .__delta2 = */ -30456
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeAcquirableVehicleManagerClass::acquirableVehicleManagerBorrowVehicle,
		/* .__delta2 = */ -30344
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeAcquirableVehicleManagerClass::acquirableVehicleManagerReturnVehicle,
		/* .__delta2 = */ -30336
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeAcquirableVehicleManagerClass::GetMissionVehicle,
		/* .__delta2 = */ -30328
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeAcquirableVehicleManagerClass::GetMissionVehicle,
		/* .__delta2 = */ -30256
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeAcquirableVehicleManagerClass::lifeAcquirableVehicleManagerAddVehicle,
		/* .__delta2 = */ -30792
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeAcquirableVehicleManagerClass::lifeAcquirableVehicleManagerRemoveVehicle,
		/* .__delta2 = */ -30632
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeAcquirableVehicleManagerClass::clearVehicleList,
		/* .__delta2 = */ -30184
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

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

SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node() {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

deleter_node*& ri_detail::singleton::deleter_list_begin() {}

void SLifeEventDebugging::Reset() {}

LifeAcquirableVehicleManagerAutoPtrClass lifeAcquirableVehicleManagerGetSingleton() {}

LifeAcquirableVehicleManagerAutoPtrClass lifeAcquirableVehicleManagerNew() {
	creator_function_return_type p;
}

void lifeAcquirableVehicleManagerDelete(LifeAcquirableVehicleManagerAutoPtrClass &lifeAcquirableVehicleManagerAutoPtr) {}

void ri::singleton<SLifeEventDebugging>::destroy_node() {}

creator_function_return_type hamster::CHamsterObjectCreator<LifeAcquirableVehicleManagerClass, LifeAcquirableVehicleManagerClass>::Create() {
	fixed_list<life_vehicle_acquisition::SVehicle,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<life_vehicle_acquisition::SVehicle,32,ri::fuz_container_failure_policy> *this;
	fixed_list<life_vehicle_acquisition::SVehicle,32,ri::fuz_container_failure_policy> *this;
	fixed_list<life_vehicle_acquisition::SVehicle,32,ri::fuz_container_failure_policy> *this;
	fixed_list<life_vehicle_acquisition::SVehicle,32,ri::fuz_container_failure_policy> *this;
	fixed_list<life_vehicle_acquisition::SVehicle,32,ri::fuz_container_failure_policy> *this;
}

void ri_detail::singleton::delete_all() {
	deleter_node *p;
	deleter_type del;
}

SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get() {}

void LifeAcquirableVehicleManagerClass::~LifeAcquirableVehicleManagerClass(int __in_chrg) {
	fixed_list_iterator<fuz::fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	ILifeAcquirableVehicleManager *this;
	int __in_chrg;
	int __in_chrg;
	AcquirableVehicleManagerInterface *this;
	IInterface *this;
	int __in_chrg;
}

void LifeAcquirableVehicleManagerClass::lifeAcquirableVehicleManagerAddVehicle(CAutoPtr<IVehicle,int> vehicleAutoPtr, CAutoPtr<ILifeInstance_Vehicle,int> instanceAutoPtr) {
	fixed_list<life_vehicle_acquisition::SVehicle,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<life_vehicle_acquisition::SVehicle,fuz::fixed_list_node_pointers> *new_node;
	fixed_list_node_pointers *next_next_free;
	fixed_list_node_pointers *ptr;
	fixed_node<life_vehicle_acquisition::SVehicle,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<life_vehicle_acquisition::SVehicle,fuz::fixed_list_node_pointers> *to;
	void *place;
}

void LifeAcquirableVehicleManagerClass::lifeAcquirableVehicleManagerRemoveVehicle(CAutoPtr<IVehicle,int> vehicleAutoPtr) {}

unsigned int LifeAcquirableVehicleManagerClass::acquirableVehicleManagerNumberOfVehicles() {}

CAutoPtr<IVehicle,int> LifeAcquirableVehicleManagerClass::acquirableVehicleManagerVehicle(unsigned int index) {
	fixed_list_iterator<fuz::fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > vehicleAutoPtrAndDriverAutoPtrPairListIterator;
	fixed_list_iterator<fuz::fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_iterator<fuz::fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_iterator<fuz::fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
}

float LifeAcquirableVehicleManagerClass::acquirableVehicleManagerMaximumHeight() {}

float LifeAcquirableVehicleManagerClass::acquirableVehicleManagerMaximumDistance() {}

CAutoPtr<IVehicle,int> LifeAcquirableVehicleManagerClass::acquirableVehicleManagerClosestVehicle(CAutoPtr<const ICharacter,int> piCharacter, float maximumDistance, float maximumSpeed) {}

void LifeAcquirableVehicleManagerClass::acquirableVehicleManagerBorrowVehicle(CAutoPtr<IVehicle,int> vehicleAutoPtr) {}

void LifeAcquirableVehicleManagerClass::acquirableVehicleManagerReturnVehicle() {}

CAutoPtr<ILifeInstance_Vehicle,int> LifeAcquirableVehicleManagerClass::GetMissionVehicle(CAutoPtr<IVehicle,int> piVehicle) {
	fixed_list_iterator<fuz::fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
}

CAutoPtr<ILifeInstance_Vehicle,int> LifeAcquirableVehicleManagerClass::GetMissionVehicle(CAutoPtr<const IVehicle,int> piVehicle) {
	fixed_list_iterator<fuz::fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
}

void LifeAcquirableVehicleManagerClass::clearVehicleList() {
	fixed_list<life_vehicle_acquisition::SVehicle,32,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<life_vehicle_acquisition::SVehicle,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<life_vehicle_acquisition::SVehicle,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<life_vehicle_acquisition::SVehicle,32,ri::fuz_container_failure_policy> *this;
	fixed_list<life_vehicle_acquisition::SVehicle,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<life_vehicle_acquisition::SVehicle,32,ri::fuz_container_failure_policy> *this;
	fixed_list<life_vehicle_acquisition::SVehicle,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
}

void void hamster::DeleteSingletonObjectVar<LifeAcquirableVehicleManagerClass>(ESingletonType eSingletonType) {
	void *&r;
	LifeAcquirableVehicleManagerClass *p;
	LifeAcquirableVehicleManagerClass *pPointer;
	ECageType eCage;
	LifeAcquirableVehicleManagerClass *ptr;
	ECageType eCage;
}

void void fuz::fixed_list<life_vehicle_acquisition::SVehicle, 32, ri::fuz_container_failure_policy>::remove_if<LifeAcquirableVehicleManagerFindIfSameVehicleClass>(LifeAcquirableVehicleManagerFindIfSameVehicleClass pred) {
	fixed_list_iterator<fuz::fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<life_vehicle_acquisition::SVehicle,32,ri::fuz_container_failure_policy> *this;
	fixed_list<life_vehicle_acquisition::SVehicle,32,ri::fuz_container_failure_policy> *this;
	fixed_list<life_vehicle_acquisition::SVehicle,32,ri::fuz_container_failure_policy> *this;
	fixed_list<life_vehicle_acquisition::SVehicle,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	fixed_list<life_vehicle_acquisition::SVehicle,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void _GLOBAL_$I$create_node__Q22rit9singleton1Z19SLifeEventDebuggingz__Projects_Driver4_Life_AcquirableVehicleManager_lifeAcquirableVehicleManager.cppqDaaaa() {}
