// STATUS: NOT STARTED

#include "DependencyList.h"

struct CoreCreate {
	CoreCreate& operator=();
	CoreCreate();
	CoreCreate();
	void operator()();
};

struct SHamsterObject_InCage<CDependencyList,hamster::EFactoryType,EFactoryType_DependencyList,CDependencyList,ECageType_DependencyList> {
	SHamsterObject_InCage<CDependencyList,hamster::EFactoryType,EFactoryType_DependencyList,CDependencyList,ECageType_DependencyList>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CDependencyList,hamster::EFactoryType,EFactoryType_DependencyList,CDependencyList>,hamster::SHamsterObject_InCage<CDependencyList,hamster::EFactoryType,EFactoryType_DependencyList,CDependencyList,ECageType_DependencyList> > : SHamsterObject_InCage<CDependencyList,hamster::EFactoryType,EFactoryType_DependencyList,CDependencyList,ECageType_DependencyList> {
};

struct CHamsterObject<CDependencyList,hamster::EFactoryType,EFactoryType_DependencyList,CDependencyList,ECageType_DependencyList> : iif_c<false,hamster::SHamsterObject_OnHeap<CDependencyList,hamster::EFactoryType,EFactoryType_DependencyList,CDependencyList>,hamster::SHamsterObject_InCage<CDependencyList,hamster::EFactoryType,EFactoryType_DependencyList,CDependencyList,ECageType_DependencyList> > {
};

struct CFactory<CDependencyList,EFactoryType_DependencyList,ECageType_DependencyList> : CHamsterObject<CDependencyList,hamster::EFactoryType,EFactoryType_DependencyList,CDependencyList,ECageType_DependencyList> {
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	SObject& operator*();
	SObject* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

__vtbl_ptr_type CDependencyList::ResidentAreaDependantInterface virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CDependencyList::~CDependencyList,
		/* .__delta2 = */ 13216
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CDependencyList::residentAreaDependantPosition,
		/* .__delta2 = */ 15968
	},
	/* [3] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CDependencyList::residentAreaDependantRadius,
		/* .__delta2 = */ 16064
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CDependencyList virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDependencyList::~CDependencyList,
		/* .__delta2 = */ 13216
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDependencyList::residentAreaDependantEventLeftResidentArea,
		/* .__delta2 = */ 15904
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDependencyList::residentAreaDependantEventEnteredResidentArea,
		/* .__delta2 = */ 15936
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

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

CFactory<CDependencyList,EFactoryType_DependencyList,ECageType_DependencyList> factory_dependencyList;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

CDependencyList* CDependencyList::Initialise(ISpoolableMissionObject *piObject, IMovingObject *piMovingObject, MAv4ref v4LastKnownPosition, MAreal lastKnownHeading) {
	bool bWantCreation;
	SObject object;
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<mission_dependencies::SObject,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<mission_dependencies::SObject,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<mission_dependencies::SObject,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
	ResidentAreaAutoPtrClass Resi;
	MAv2 temp;
	SPingRadii radii;
	MAreal result;
	MAreal result;
	MAv2 result;
}

void CDependencyList::~CDependencyList(int __in_chrg) {
	fixed_list_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	ResidentAreaDependantEventInterface *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

TObjectIterator CDependencyList::Insert(ISpoolableMissionObject *piDependentObject, IMovingObject *piMovingObject, TObjectIterator iImmediateDependee, CAutoPtr<IVirtualObject,int> piVirtualObject, bool bEnableSpooling) {
	SObject object;
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list_node_pointers *at_prev;
	fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<mission_dependencies::SObject,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<mission_dependencies::SObject,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<mission_dependencies::SObject,fuz::fixed_list_node_pointers> *to;
	void *place;
	ISpoolableMissionObject *piVirtualObjectSupplier;
}

void CDependencyList::Erase(TObjectIterator i) {
	bool bInhibit;
	IMovingObject *pi;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
}

TObjectIterator CDependencyList::Transfer(CDependencyList *list, TObjectIterator begin, TObjectIterator end, TObjectIterator pos) {
	TObjectIterator i;
	fixed_list_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	ptrdiff_t __n;
	TObjectIterator &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	int __n;
	fixed_list_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
}

void CDependencyList::DeleteAll() {
	TObjectList objects;
	TObjectIterator i;
	fixed_list_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
}

MAv4 CDependencyList::GetObjectPosition() {}

bool CDependencyList::DeletionCheck(bool removeResident) {
	bool canDelete;
	TObjectIterator i;
	TObjectIterator i;
}

bool CDependencyList::CreateObjects() {}

void CDependencyList::TransferElement(CDependencyList *list, TObjectIterator i, TObjectIterator pos) {
	bool bFromInhibit;
	bool bToEmpty;
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *at_prev;
	fixed_node<mission_dependencies::SObject,fuz::fixed_list_node_pointers> *new_node;
	fixed_list_node_pointers *next_next_free;
	fixed_list_node_pointers *ptr;
	fixed_node<mission_dependencies::SObject,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<mission_dependencies::SObject,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	CDependencyList *this;
	ISpoolableMissionObject *piPingInhibitor;
	CDependencyList *this;
	bool bInhibit;
	CDependencyList *this;
}

void CDependencyList::PingOut() {
	IMovingObject *pi;
	TObjectIterator i;
}

creator_function_return_type hamster::CCagedObjectCreator<CDependencyList, CDependencyList, 42>::Create() {
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

SPositionalStuff& CDependencyList::GetPositionalStuff() {}

TObjectIterator CDependencyList::Begin() {}

TObjectIterator CDependencyList::End() {}

unsigned int CDependencyList::Size() {}

CDependencyList* CDependencyList::Initialise() {}

CDependencyList* CDependencyList::CDependencyList() {
	ResidentAreaDependantEventInterface *this;
	IInterface *this;
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
}

void CDependencyList::DisablePingingOut(ISpoolableMissionObject *piPingInhibitor) {}

fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy>* fuz::fixed_list<mission_dependencies::SObject, 8, ri::fuz_container_failure_policy>::fixed_list(fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> &rhs) {
	fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<mission_dependencies::SObject,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<mission_dependencies::SObject,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<mission_dependencies::SObject,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> *this;
}

void CDependencyList::Refresh() {}

void CDependencyList::residentAreaDependantEventLeftResidentArea() {}

void CDependencyList::residentAreaDependantEventEnteredResidentArea() {}

MAv2 CDependencyList::residentAreaDependantPosition() {
	MAv4 pos;
	MAv2 *this;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
}

float CDependencyList::residentAreaDependantRadius() {}

void CDependencyList::AllowPing() {}

void CDependencyList::InhibitPing(ISpoolableMissionObject *piPingInhibitor) {}

void CDependencyList::OnElementRemoved(bool bVirtual, bool bInhibit) {
	CDependencyList *this;
}

void CDependencyList::Register() {
	ResidentAreaAutoPtrClass resi;
	SPingRadii radii;
}

void CDependencyList::Unregister() {}

void CDependencyList::PingIn() {}

void CDependencyList::CreateVirtualObject() {}

void CDependencyList::DeleteVirtualObject() {}

bool CDependencyList::IsCreationPossible() {
	bool bAbleToCreate;
	fixed_list_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iterCurrent;
}

CoreCreate mission_dependencies::CoreCreate for_each<fuz::fixed_list_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject, 8, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >, mission_dependencies::CoreCreate>(fixed_list_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first, fixed_list_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __last, CoreCreate __f) {}

void _GLOBAL_$I$z__Projects_Driver4_Life_DependencyList.cppdNaaaa() {}
