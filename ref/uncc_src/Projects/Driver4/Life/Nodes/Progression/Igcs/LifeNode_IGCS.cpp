// STATUS: NOT STARTED

#include "LifeNode_IGCS.h"

struct CLifeNode_IGCS : BaseLifeNode {
private:
	int m_activity;
	
public:
	CLifeNode_IGCS& operator=();
	CLifeNode_IGCS();
	CLifeNode_IGCS();
	/* vtable[1] */ virtual CLifeNode_IGCS(CLifeNode_IGCS*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate(bool &enabled, eNodeFireWire &wireToFire);
private:
	void Activate();
	void DeActivate();
};

struct SHamsterObject_InCage<CLifeNode_IGCS,hamster::EFactoryType,EFactoryType_LifeNode_IGCS,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CLifeNode_IGCS,hamster::EFactoryType,EFactoryType_LifeNode_IGCS,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_IGCS,hamster::EFactoryType,EFactoryType_LifeNode_IGCS,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_IGCS,hamster::EFactoryType,EFactoryType_LifeNode_IGCS,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CLifeNode_IGCS,hamster::EFactoryType,EFactoryType_LifeNode_IGCS,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CLifeNode_IGCS,hamster::EFactoryType,EFactoryType_LifeNode_IGCS,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_IGCS,hamster::EFactoryType,EFactoryType_LifeNode_IGCS,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_IGCS,hamster::EFactoryType,EFactoryType_LifeNode_IGCS,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CLifeNode_IGCS,EFactoryType_LifeNode_IGCS,ECageType_MissionNodes_Small> : CHamsterObject<CLifeNode_IGCS,hamster::EFactoryType,EFactoryType_LifeNode_IGCS,ILifeNode,ECageType_MissionNodes_Small> {
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type CLifeNode_IGCS virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_IGCS::~CLifeNode_IGCS,
		/* .__delta2 = */ 18672
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::Update,
		/* .__delta2 = */ -31008
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::Render,
		/* .__delta2 = */ -31016
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::Enable,
		/* .__delta2 = */ -32024
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::Disable,
		/* .__delta2 = */ -31592
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::IsEnabled,
		/* .__delta2 = */ -31048
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::Initialise,
		/* .__delta2 = */ -31216
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::SetNodeName,
		/* .__delta2 = */ -30832
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::GetNodeName,
		/* .__delta2 = */ -30824
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::GetOwnerID,
		/* .__delta2 = */ -30808
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::GetUID,
		/* .__delta2 = */ -30768
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_IGCS::OnInitialise,
		/* .__delta2 = */ 18760
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_IGCS::OnEnable,
		/* .__delta2 = */ 18800
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::OnEnable,
		/* .__delta2 = */ 19968
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_IGCS::OnDisable,
		/* .__delta2 = */ 18992
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_IGCS::OnUpdate,
		/* .__delta2 = */ 19000
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::OnUpdate,
		/* .__delta2 = */ 19992
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
CFactory<CLifeNode_IGCS,EFactoryType_LifeNode_IGCS,ECageType_MissionNodes_Small> factorytype_lifenode_IGCS;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

void CLifeNode_IGCS::Activate() {
	CAutoPtr<IVehicle,int> pVehicle;
	SVehicleManipulationPacket packet;
}

void CLifeNode_IGCS::DeActivate() {}

Physical* fragment::Physical::Physical(Physical &_ctor_arg) {
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> &rhs;
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> *this;
	size_t size;
}

void fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>::push_front(Physical &val) {
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Physical &val;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Physical &from;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *to;
	void *place;
	Physical &val;
	Physical &from;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *to;
	void *place;
	Physical &val;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical1>(SCreatePhysical1 &create_parameters, TPhysical &container, Physical **fragment) {
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical2>(SCreatePhysical2 &create_parameters, TPhysical &container, Physical **fragment) {
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical3>(SCreatePhysical3 &create_parameters, TPhysical &container, Physical **fragment) {
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
}

NonPhysical* fragment::NonPhysical::NonPhysical(NonPhysical &_ctor_arg) {
	size_t size;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::NonPhysical, fuz::fixed_list<fragment::NonPhysical, 60, ri::fuz_container_failure_policy>, fragment::SCreateNonPhysical>(SCreateNonPhysical &create_parameters, TNonPhysical &container, NonPhysical **fragment) {
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::NonPhysical,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::NonPhysical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<fragment::NonPhysical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
}

StaticNonPhysical* fragment::StaticNonPhysical::StaticNonPhysical(StaticNonPhysical &_ctor_arg) {
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> &rhs;
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> *this;
	size_t size;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::StaticNonPhysical, fuz::fixed_list<fragment::StaticNonPhysical, 20, ri::fuz_container_failure_policy>, fragment::SCreateStaticNonPhysical>(SCreateStaticNonPhysical &create_parameters, TStaticNonPhysical &container, StaticNonPhysical **fragment) {
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::StaticNonPhysical,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::StaticNonPhysical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<fragment::StaticNonPhysical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
}

fixed_list_node_pointers* fuz::fixed_node_allocator<fragment::VehiclePanel, 20, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(VehiclePanel &val) {
	fixed_node<fragment::VehiclePanel,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::VehiclePanel,fuz::fixed_list_node_pointers> *to;
	VehiclePanel &from;
	void *place;
	VehiclePanel &val;
	VehiclePanel &_ctor_arg;
	fixed_node<fragment::VehiclePanel,fuz::fixed_list_node_pointers> *to;
	VehiclePanel &from;
	void *place;
	VehiclePanel &val;
	VehiclePanel &_ctor_arg;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::VehiclePanel, fuz::fixed_list<fragment::VehiclePanel, 20, ri::fuz_container_failure_policy>, fragment::SCreateVehiclePanel1>(SCreateVehiclePanel1 &create_parameters, TVehiclePanel &container, VehiclePanel **fragment) {
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_node;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy>::push_front(Grenade &val) {
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Grenade &val;
	fixed_node<fragment::Grenade,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Grenade &from;
	fixed_node<fragment::Grenade,fuz::fixed_list_node_pointers> *to;
	void *place;
	Grenade &val;
	Grenade &_ctor_arg;
	Grenade &from;
	fixed_node<fragment::Grenade,fuz::fixed_list_node_pointers> *to;
	void *place;
	Grenade &val;
	Grenade &_ctor_arg;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Grenade, fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy>, fragment::SCreateGrenade>(SCreateGrenade &create_parameters, TGrenade &container, Grenade **fragment) {
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy>::push_front(Flash &val) {
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Flash &val;
	fixed_node<fragment::Flash,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Flash &from;
	fixed_node<fragment::Flash,fuz::fixed_list_node_pointers> *to;
	void *place;
	Flash &val;
	Flash &from;
	fixed_node<fragment::Flash,fuz::fixed_list_node_pointers> *to;
	void *place;
	Flash &val;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Flash, fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy>, fragment::SCreateFlash>(SCreateFlash &create_parameters, TFlash &container, Flash **fragment) {
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy>::push_front(Rocket &val) {
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Rocket &val;
	fixed_node<fragment::Rocket,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Rocket &from;
	fixed_node<fragment::Rocket,fuz::fixed_list_node_pointers> *to;
	void *place;
	Rocket &val;
	Rocket &from;
	fixed_node<fragment::Rocket,fuz::fixed_list_node_pointers> *to;
	void *place;
	Rocket &val;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Rocket, fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy>, fragment::SCreateRocket>(SCreateRocket &create_parameters, TRocket &container, Rocket **fragment) {
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy> >(Physical *frag, TPhysical &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::NonPhysical, fuz::fixed_list<fragment::NonPhysical, 60, ri::fuz_container_failure_policy> >(NonPhysical *frag, TNonPhysical &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::StaticNonPhysical, fuz::fixed_list<fragment::StaticNonPhysical, 20, ri::fuz_container_failure_policy> >(StaticNonPhysical *frag, TStaticNonPhysical &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::VehiclePanel, fuz::fixed_list<fragment::VehiclePanel, 20, ri::fuz_container_failure_policy> >(VehiclePanel *frag, TVehiclePanel &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::Grenade, fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy> >(Grenade *frag, TGrenade &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::Flash, fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy> >(Flash *frag, TFlash &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::Rocket, fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy> >(Rocket *frag, TRocket &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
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

void CLifeNode_IGCS::~CLifeNode_IGCS(int __in_chrg) {}

void CLifeNode_IGCS::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream) {}

void CLifeNode_IGCS::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {}

void CLifeNode_IGCS::OnDisable() {}

int CLifeNode_IGCS::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_IGCS, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Progression_Igcs_LifeNode_IGCS.cppVpaaaa() {}
