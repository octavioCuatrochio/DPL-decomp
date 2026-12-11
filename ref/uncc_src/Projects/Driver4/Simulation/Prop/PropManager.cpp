// STATUS: NOT STARTED

#include "PropManager.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb10045;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct FragmentInstSmashData : SmashBase {
	Physical *m_fragment;
};

enum ESmashEvent {
	ESmashEvent_SmashStaticInstance = 0,
	ESmashEvent_SmashFragmentInstance = 1,
	ESmashEvent_SmashRuntimeProp = 2
};

struct SmashEvent {
	ESmashEvent m_type;
	union {
		StaticInstSmashData *m_static;
		FragmentInstSmashData *m_frag;
		RuntimeInstSmashData *m_rt_prop;
	} m_smash_data;
};

struct SHamsterObject_OnHeap<PropManager,hamster::ESingletonType,ESingletonType_PropManager,PropManager> {
	SHamsterObject_OnHeap<PropManager,hamster::ESingletonType,ESingletonType_PropManager,PropManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<PropManager,hamster::ESingletonType,ESingletonType_PropManager,PropManager>,hamster::SHamsterObject_InCage<PropManager,hamster::ESingletonType,ESingletonType_PropManager,PropManager,ECageType_End> > : SHamsterObject_OnHeap<PropManager,hamster::ESingletonType,ESingletonType_PropManager,PropManager> {
};

struct CHamsterObject<PropManager,hamster::ESingletonType,ESingletonType_PropManager,PropManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<PropManager,hamster::ESingletonType,ESingletonType_PropManager,PropManager>,hamster::SHamsterObject_InCage<PropManager,hamster::ESingletonType,ESingletonType_PropManager,PropManager,ECageType_End> > {
};

struct CSingleton<PropManager,ESingletonType_PropManager,ECageType_End> : CHamsterObject<PropManager,hamster::ESingletonType,ESingletonType_PropManager,PropManager,ECageType_End> {
};

struct iterator_common<prop::RuntimeProp,prop::RuntimeProp,ri::chain::link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> > {
	link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> *m_elem;
	
	iterator_common<prop::RuntimeProp,prop::RuntimeProp,ri::chain::link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> >& operator=();
	iterator_common();
	iterator_common();
	iterator_common();
	RuntimeProp* operator->();
	RuntimeProp& operator*();
	iterator_common<prop::RuntimeProp,prop::RuntimeProp,ri::chain::link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> >& operator++();
	iterator_common<prop::RuntimeProp,prop::RuntimeProp,ri::chain::link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> >& operator--();
	iterator_common<prop::RuntimeProp,prop::RuntimeProp,ri::chain::link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> > operator++();
	iterator_common<prop::RuntimeProp,prop::RuntimeProp,ri::chain::link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> > operator--();
};

struct iterator<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> : iterator_common<prop::RuntimeProp,prop::RuntimeProp,ri::chain::link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> > {
	iterator<prop::RuntimeProp,ri::chain::impl::DefaultGroupId>& operator=();
	iterator();
	iterator();
	iterator();
	const_iterator<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> operator ri::chain::impl::const_iterator<prop::RuntimeProp, ri::chain::impl::DefaultGroupId>();
};

struct iterator_common<prop::RuntimeProp,const prop::RuntimeProp,const ri::chain::link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> > {
	link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> *m_elem;
	
	iterator_common<prop::RuntimeProp,const prop::RuntimeProp,const ri::chain::link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> >& operator=();
	iterator_common();
	iterator_common();
	iterator_common();
	RuntimeProp* operator->();
	RuntimeProp& operator*();
	iterator_common<prop::RuntimeProp,const prop::RuntimeProp,const ri::chain::link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> >& operator++();
	iterator_common<prop::RuntimeProp,const prop::RuntimeProp,const ri::chain::link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> >& operator--();
	iterator_common<prop::RuntimeProp,const prop::RuntimeProp,const ri::chain::link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> > operator++();
	iterator_common<prop::RuntimeProp,const prop::RuntimeProp,const ri::chain::link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> > operator--();
};

struct const_iterator<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> : iterator_common<prop::RuntimeProp,const prop::RuntimeProp,const ri::chain::link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> > {
};

struct buffer<ri_detail::type_traits::type_with_alignment::impl<16>::type,32> {
	type x[2];
};

__vtbl_ptr_type PropManager virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &PropManager::~PropManager,
		/* .__delta2 = */ 30952
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &PropManager::OnDataEvent,
		/* .__delta2 = */ 31816
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IDataObserver virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IDataObserver::~IDataObserver,
		/* .__delta2 = */ 9600
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<PropManager,ESingletonType_PropManager,ECageType_End> singleton_PropManager;
Handle prop::InvalidHandle;
float prop::g_break_threshold_weak;
float prop::g_break_threshold_tough;
float prop::g_destroy_threshold_weak;
float prop::g_destroy_threshold_tough;
float prop::g_mass_light;
float prop::g_mass_medium;
float prop::g_mass_heavy;
float prop::g_collision_strength_scale;
float prop::g_fake_collider_mass;
float prop::g_collision_response_scale;
float prop::g_fragment_velocity_scale;
float prop::g_fragment_velocity_randomiser;
float prop::g_fragment_ang_velocity_randomiser;
float prop::g_fragment_velocity_upward;
float prop::g_dislodge_max_angle;
float prop::g_dislodge_strength_to_movement_scale;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

PropManager* PropManager::PropManager() {
	IDataObserver *this;
	head<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> *this;
	link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> *this;
	head<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> *this;
	link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> *this;
	RuntimeProp *p;
	link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> &what;
}

void PropManager::~PropManager(int __in_chrg) {
	PropManager *pToCopy;
	PropManager *from;
	PropManager *p;
	IDataObserver *from;
	head<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> *this;
	link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> *this;
	RuntimeProp *this;
	size_t size;
	link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> *this;
	size_t size;
	IDataObserver *this;
	int __in_chrg;
}

void PropManager::Initialise() {
	PropManager *pToCopy;
	PropManager *from;
	PropManager *p;
	IDataObserver *from;
}

void PropManager::Step() {
	MAv2 spool_centre;
	float spool_radiusSq;
	iterator<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> p;
}

void PropManager::OnDataEvent(void *event_data) {
	IChunkDataModule *p;
	IChunkDataModule *p;
	uint32_t container_id;
	iterator<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> p;
	link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> *elem;
	unsigned int nContainerID;
	uint32_t issue_number;
	PropManager *this;
	Handle prop_handle;
}

PHstatus PropManager::PreCollisionCallback_Prop(PHbaseObj *object1, PHbaseObj *object2, PHcollisionFrameInfo *collision_frame_info) {
	CollisionInstance inst[2];
	buffer<ri_detail::type_traits::type_with_alignment::impl<16>::type,32> obj_velocity_buffer;
	buffer<ri_detail::type_traits::type_with_alignment::impl<16>::type,32> obj_impact_point_buffer;
	PHbaseObj *object[2];
	PHobject *obj_physics[2];
	MAv3 *obj_velocity;
	MAv3 *obj_impact_point;
	float collision_strength;
	bool force_break;
	bool obj_collide[2];
	PropManager *this;
	EType type;
	PropManager *this;
	EType type;
	PHobject *obj;
	MAreal bash;
	PHuint pccbdat;
	MAreal result;
	MAv3 dummy;
	CAutoPtr<IVehicle,int> piVehicle;
	PropManager *this;
	EType type;
	SmashBase base_smash_data;
	uint128_t t2;
	uint128_t t1;
	MAv4 *this;
}

void PropManager::SmashCollisionInstance(CollisionInstance &instance, SmashBase &base_smash_data) {
	StaticInstSmashData smash_data;
	uint128_t t1;
	uint128_t t2;
	FragmentInstSmashData smash_data;
	RuntimeInstSmashData smash_data;
	uint32_t issue_number;
}

void PropManager::SmashStaticInstance(StaticInstSmashData &static_inst_smash_data) {
	RuntimeInstRef &inst_ref;
	MAm4 instance_to_world;
	CPropData prop_data;
	SmashData smash_data;
	SmashEvent smash_event;
	uint32_t original_inst_index;
	uint32_t stack_inst_index;
	uint32_t instance_index;
	unsigned int bit;
	InstanceDataHeader *this;
	uint16_t handle;
	unsigned int nContainerID;
	unsigned int nId;
	PropManager *this;
	CAutoPtr<PropDataModule,int> *iter;
	size_t index;
	CAutoPtr<PropDataModule,int> *this;
	CAutoPtr<PropDataModule,int> *this;
	unsigned int nContainerID;
	CAutoPtr<PropDataModule,int> *this;
	uint16_t handle;
	unsigned int nContainerID;
	unsigned int nId;
	SObserverData *iter;
	size_t index;
	CAutoPtr<IDataObserver,int> *this;
	Region *this;
	uint32_t instance_index;
	unsigned int bit;
	Flags<4096> *this;
	StaticInstSmashData stack_inst_smash_data;
	uint128_t t1;
	uint128_t t2;
	CPropData prop_data;
	uint32_t instance_index;
	uint32_t index;
	InstanceDataHeader *this;
	Region *this;
	uint32_t instance_index;
	unsigned int bit;
	uint16_t handle;
	unsigned int nContainerID;
	unsigned int nId;
	PropManager *this;
	CAutoPtr<PropDataModule,int> *iter;
	size_t index;
	CAutoPtr<PropDataModule,int> *this;
	CAutoPtr<PropDataModule,int> *this;
	unsigned int nContainerID;
	CAutoPtr<PropDataModule,int> *this;
	uint16_t handle;
	unsigned int nContainerID;
	unsigned int nId;
	SmashEvent smash_event;
	SObserverData *iter;
	size_t index;
	CAutoPtr<IDataObserver,int> *this;
	Region *this;
	uint32_t instance_index;
	unsigned int bit;
	Flags<4096> *this;
}

void PropManager::SmashFragment(FragmentInstSmashData &frag_smash_data) {
	Physical &fragment;
	CPropData prop_data;
	MAm4 instance_to_world;
	SmashData smash_data;
	Physical *this;
	PropManager *this;
	CPropData &prop_data;
	CAutoPtr<PropDataModule,int> *iter;
	size_t index;
	CAutoPtr<PropDataModule,int> *this;
	CAutoPtr<PropDataModule,int> *this;
	unsigned int nContainerID;
	CAutoPtr<PropDataModule,int> *this;
	Physical *this;
	Physical *this;
	Physical *this;
	SmashEvent smash_event;
	SObserverData *iter;
	size_t index;
	CAutoPtr<IDataObserver,int> *this;
}

void PropManager::SmashRuntimeProp(RuntimeInstSmashData &rtprop_smash_data) {
	RuntimeProp &rtprop;
	MAm4 instance_to_world;
	SmashData smash_data;
	RuntimeProp *this;
	RuntimeProp *this;
	unsigned int nContainerID;
	unsigned int nId;
	RuntimeProp *this;
	SmashEvent smash_event;
	void *event;
	SObserverData *iter;
	size_t index;
	CAutoPtr<IDataObserver,int> *this;
	PropManager *this;
	Handle prop_handle;
	RuntimeProp *this;
}

void PropManager::SmashMain(SmashData &smash_data, CPropData &prop_data) {
	uint32_t prop_flags;
	const_iterator_var begin;
	const_iterator_var end;
	CPropData *this;
	DamageAccumulator *this;
	unsigned int index;
	float damage_amount;
	DamageValue *value;
	CPropData *this;
	CPropData *this;
	CPropData *this;
	CPropData *this;
	CPropData *this;
	CPropData *this;
}

void PropManager::SmashDestroy(SmashData &smash_data, CPropData &prop_data) {
	MAv4 initial_vel;
	MAm4 inertial_prop_to_world;
	uint32_t num_fragments;
	uint128_t t1;
	uint128_t t2;
	CPropData *this;
	MAv4 result;
	CPropData *this;
	uint32_t f;
	CFragmentData fragment_data;
	MAm4 frag_to_world;
	const_iterator_var begin;
	const_iterator_var end;
	CPropData *this;
	uint32_t fragment_number;
	unsigned int nContainerID;
	unsigned int nId;
	PHobject *physics_object;
	uint128_t t1;
	uint128_t t2;
	PHuint line_check_mask;
	SCreatePhysical1 frag;
	MAv3 impulse;
	MAv3 where;
	MAreal dummy;
	unsigned int nContainerID;
	unsigned int nId;
	CPropData *this;
	MAv4 frag_vel;
	MAv4 frag_ang_vel;
	uint128_t t1;
	uint128_t t2;
	SCreateStaticNonPhysical frag;
	unsigned int nContainerID;
	unsigned int nId;
	SCreateNonPhysical frag;
	unsigned int nContainerID;
	unsigned int nId;
}

void PropManager::SmashBreak(SmashData &smash_data, CPropData &prop_data) {
	CPropData *this;
	CPropData *this;
	MAm4 prop_to_world;
	CPropData *this;
	CPropData *this;
}

void PropManager::SmashBreakMove(SmashData &smash_data, CPropData &prop_data) {
	MAm4 prop_to_world;
	PHobject *physics_object;
	SCreatePhysical1 frag;
	CPropData *this;
	uint128_t t1;
	uint128_t t2;
	MAv3 impulse;
	MAv3 where;
	MAreal dummy;
	CPropData *this;
	unsigned int nContainerID;
	unsigned int nId;
	CPropData *this;
	CPropData *this;
	CPropData *this;
}

void PropManager::SmashBreakDislodge(SmashData &smash_data, CPropData &prop_data) {
	MAm4 initial_prop_to_world;
	PHobject *physics_object;
	PHobject *physics_object;
	SCreatePhysical1 frag;
	CPropData *this;
	uint128_t t1;
	uint128_t t2;
	CPropData *this;
	unsigned int nContainerID;
	unsigned int nId;
	CPropData *this;
	CPropData *this;
	MAm4 result;
	Physical *this;
	CPropData *this;
	MAreal z;
	MAreal y;
	MAreal x;
	MAreal x;
	MAreal y;
	MAreal z;
	uint128_t t2;
	uint128_t t1;
	MAv4 &rhs;
	MAreal result;
	MAreal max;
	MAreal x;
	MAq original;
	MAq orientation;
	MAq orientation_diff;
	float dislodge_angle;
	MAq new_orientation;
	MAv3 new_position;
	MAreal dummy;
	MAreal halfTheta;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal result;
	MAreal dummy;
	MAreal cosine;
	MAreal cosine;
	MAreal fResult;
	MAreal cosine;
	MAreal fResult;
}

void PropManager::SmashBreakHinge(SmashData &smash_data, CPropData &prop_data) {
	MAm4 prop_to_world;
	PHobject *physics_object;
	MAv4 ms_hinge_axis;
	MAv4 ms_zero;
	MAv4 ws_zero;
	SCreatePhysical3 frag;
	CPropData *this;
	uint128_t t1;
	uint128_t t2;
	MAv3 impulse;
	MAv3 where;
	MAreal dummy;
	CPropData *this;
	MAreal z;
	MAreal y;
	MAreal x;
	MAreal x;
	MAreal y;
	MAreal z;
	uint128_t t2;
	uint128_t t1;
	MAreal z;
	MAreal y;
	MAreal x;
	MAreal x;
	MAreal y;
	MAreal z;
	uint128_t t2;
	uint128_t t1;
	MAv4 result;
	MAv4 result;
	MAreal x;
	MAreal x;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	CPropData *this;
	CPropData *this;
}

void PropManager::CreateOneShotParticleEffects(MAm4ref instance_to_world, const_iterator_var begin, const_iterator_var end) {
	const_iterator_var attractor;
	CParticleEffectData *effect_data;
	MAm4 effect_to_world;
	MAm4 *this;
}

void PropManager::RandomiseFragmentVelocities(MAv4 &frag_vel, MAv4 &frag_ang_vel, MAv4ref ws_frag_pos, MAv4ref collider_velocity) {
	float scatter_vel;
	float ang_scatter_vel;
	PHLineCollisionParameters in;
	PHLineCollisionResult out;
	MAreal result;
	MAreal dummy;
	float mx;
	float mx;
	float mx;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAv4 *this;
	float mx;
	float mx;
	float mx;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAv4 *this;
	MAv4 &rhs;
	MAv4 &rhs;
	MAv4 &rhs;
}

Handle PropManager::CreateRuntimeProp(CreationData &creation_data) {
	bool low_priority;
	CPropData prop_data;
	MAm4 prop_to_world;
	PHobject *physics_object;
	RuntimeProp *rtprop;
	head<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> *this;
	PropManager *this;
	CPropData &prop_data;
	CAutoPtr<PropDataModule,int> *iter;
	size_t index;
	CAutoPtr<PropDataModule,int> *this;
	CAutoPtr<PropDataModule,int> *this;
	unsigned int nContainerID;
	CAutoPtr<PropDataModule,int> *this;
}

Handle PropManager::CreateRuntimeProp(RuntimeInstRef instance_ref, CreationData &creation_data) {
	MAm4 identity;
	CreationData create_rtprop;
	Handle prop_handle;
	MAm4 result;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	Region *this;
	uint32_t instance_index;
	uint32_t index;
	InstanceDataHeader *this;
	uint16_t handle;
	unsigned int nContainerID;
	unsigned int nId;
	Region *this;
	uint32_t instance_index;
	unsigned int bit;
	Flags<4096> *this;
}

void PropManager::UpdateRuntimeProp(Handle prop_handle, MAm4ref prop_to_world) {
	RuntimeProp &rtprop;
	PropManager *this;
	Handle prop_handle;
	MAm4 *this;
	MAv4 result;
	MAreal dummy;
	MAreal dummy;
}

bool PropManager::FindRuntimeProps(MAv4ref where, MAreal radius, IFindRuntimeProps &find_results) {
	MAreal radiusSq;
	const_iterator<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> rtp;
	MAreal result;
	uint32_t issue_number;
}

MAv4 PropManager::DetermineAngularVelocity(MAm4ref inst2_to_world, MAm4ref inst1_to_world) {
	MAm4 cpm_x_i2wR;
	MAm4 i2wR;
	MAm4 w2iR;
	MAm4 cpm;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	uint128_t t2;
	uint128_t t1;
}

void PropManager::DeleteRuntimeProps(RegionId region_id) {
	iterator<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> p;
	link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> *elem;
	uint32_t issue_number;
	PropManager *this;
	Handle prop_handle;
}

PHobject* prop::CreatePhysicsObject(SPhysicsObjectData &physics_object_data, MAm4ref inst_to_world, MAv4ref vel, MAv4ref ang_vel) {
	PHobject *physics_object;
	PHmodelList *physics_model_list;
	PHcollisionModel *collision_model;
	MAv3 position;
	MAq orientation;
	MAv3 v3velocity;
	MAv3 v3ang_velocity;
	MAv3 moments_of_inertia;
	PI_MATERIAL_HANDLE *this;
	unsigned int nContainerID;
	CAutoPtr<SuperRegionPhysicsDataModule,int> *i;
	size_t index;
	CAutoPtr<SuperRegionPhysicsDataModule,int> *this;
	CAutoPtr<SuperRegionPhysicsDataModule,int> *this;
	CAutoPtr<SuperRegionPhysicsDataModule,int> *this;
	MAm4 *this;
	MAm4 &m;
}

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

SObserverData* SObserverData * find<SObserverData *, SObserverData>(SObserverData *__first, SObserverData *__last, SObserverData &__val) {
	ptrdiff_t __trip_count;
	SObserverData &lhs;
	SObserverData &rhs;
	CAutoPtr<IDataObserver,int> &rhs;
	CAutoPtr<IDataObserver,int> &lhs;
	SObserverData &lhs;
	SObserverData &rhs;
	CAutoPtr<IDataObserver,int> &rhs;
	CAutoPtr<IDataObserver,int> &lhs;
	SObserverData &lhs;
	SObserverData &rhs;
	CAutoPtr<IDataObserver,int> &rhs;
	CAutoPtr<IDataObserver,int> &lhs;
	SObserverData &lhs;
	SObserverData &rhs;
	CAutoPtr<IDataObserver,int> &rhs;
	CAutoPtr<IDataObserver,int> &lhs;
	SObserverData &lhs;
	SObserverData &rhs;
	CAutoPtr<IDataObserver,int> &rhs;
	CAutoPtr<IDataObserver,int> &lhs;
	SObserverData &lhs;
	SObserverData &rhs;
	CAutoPtr<IDataObserver,int> &rhs;
	CAutoPtr<IDataObserver,int> &lhs;
	SObserverData &lhs;
	SObserverData &rhs;
	CAutoPtr<IDataObserver,int> &rhs;
	CAutoPtr<IDataObserver,int> &lhs;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

MAv3 MAv3::rotate(MAq &q) {}

MAq MAq::slerp(MAq &end, MAreal t) {
	MAq to1;
	MAq result;
	MAreal omega;
	MAreal cosom;
	MAreal sinom;
	MAreal scale0;
	MAreal scale1;
	MAreal dummy;
	MAreal &out1;
	MAreal &out2;
	MAreal &out3;
	MAreal &out4;
	MAreal in1;
	long128 vec1;
	MAreal in1;
	MAreal dummy;
	long128 dummyVec;
	long128 result;
	MAreal &out4;
	MAreal &out3;
	MAreal &out2;
	MAreal &out1;
	long128 vec1;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	MAq *this;
	MAreal t;
	MAreal dummy;
	MAreal result;
	MAreal dummy;
}

bool MAm4::approxEqual(MAm4 &rhs) {
	MAm4 *this;
	MAm4 *this;
	uint64_t result64;
	uint128_t resultI;
	MAm4 *this;
	MAm4 *this;
	uint64_t result64;
	uint128_t resultI;
	MAm4 *this;
	MAm4 *this;
	uint64_t result64;
	uint128_t resultI;
	MAm4 *this;
	MAm4 *this;
	uint64_t result64;
	uint128_t resultI;
}

MAm4 MAm4::operator*(MAm4 &rhs) {
	MAm4 *result;
	MAm4 *this;
	uint128_t m0;
	uint128_t m1;
	uint128_t m2;
	uint128_t m3;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void MAm4::getTranspose(MAm4 &rhs) {
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void MAm4::initFromQandV3(MAq &q, MAv3 v) {
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

MAq MAq::construct(MAm4 &m) {
	MAq result;
	MAreal trace;
	MAreal s;
	MAq dummy;
	MAreal m_00;
	MAreal m_11;
	MAreal m_22;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

MAm4 static_inst::Instance::GetRotationOnlyTransform() {
	float cos_a;
	float sin_a;
	MAv4 position;
	Instance *this;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAreal col0_0;
	MAreal col0_2;
	MAreal col2_2;
	MAm4 result;
	MAreal z;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAreal z;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
}

void IDataObserver::~IDataObserver(int __in_chrg) {}

SPhysicsObjectData prop::CPropData::GetPhysicsObjectData() {
	SPhysicsObjectData data;
	CPropData *this;
	unsigned int nContainerID;
	unsigned int nId;
	CPropData *this;
	CPropData *this;
	CPropData *this;
	CPropData *this;
	CPropData *this;
	CPropData *this;
	uint128_t t2;
	uint128_t t1;
}

SPhysicsObjectData prop::CFragmentData::GetPhysicsObjectData() {
	SPhysicsObjectData data;
	CFragmentData *this;
	unsigned int nContainerID;
	unsigned int nId;
	CFragmentData *this;
	CFragmentData *this;
	CFragmentData *this;
	CFragmentData *this;
	CFragmentData *this;
	CFragmentData *this;
	CFragmentData *this;
	uint128_t t2;
	uint128_t t1;
}

void DamageAccumulator::Inc(DamageValue *&ptr) {}

void DamageAccumulator::Dec(DamageValue *&ptr) {}

float PropManager::FRand(float mn, float mx) {}

void PropManager::DeleteRuntimeProp(Handle prop_handle) {}

bool PropManager::IsRuntimePropPointer(void *pointer) {
	size_t offset;
}

bool PropManager::IsValidRuntimePropHandle(Handle prop_handle) {}

CPropData PropManager::GetPropData(Handle prop_handle) {
	RuntimeProp *this;
}

MAm4 PropManager::ConvertToInertialFrame(MAm4ref instance_to_world, Handle prop_handle) {
	RuntimeProp *this;
}

MAm4ref PropManager::GetPropToWorldTransform(Handle prop_handle) {}

MAm4 PropManager::GetInstanceToWorldTransform(Handle prop_handle) {
	RuntimeProp *this;
}

uint32_t PropManager::GetNumStepsSinceLastUpdate(Handle prop_handle) {
	RuntimeProp *this;
}

PI_MODEL_HANDLE PropManager::GetPropModelHandle(Handle prop_handle) {
	unsigned int nContainerID;
	unsigned int nId;
}

PHobject* PropManager::GetPropPhysicsObject(Handle prop_handle) {}

void DataObservee<1>::UnregisterObserver(CAutoPtr<IDataObserver,int> observer) {
	SObserverData obs;
	fixed_vector<SObserverData,1,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SObserverData,1,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,1,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,1,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,1,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SObserverData,1,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,1,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,1,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,1,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,1,ri::fuz_container_failure_policy> *this;
	SObserverData *from;
	size_t size;
	fixed_vector<SObserverData,1,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,1,ri::fuz_container_failure_policy> *this;
}

void DataObservee<1>::RegisterObserver(CAutoPtr<IDataObserver,int> observer) {
	DataObservee<1> *this;
	SObserverData obs;
	SObserverData observer;
	DataObservee<1> *this;
	fixed_vector<SObserverData,1,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SObserverData,1,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,1,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,1,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,1,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SObserverData,1,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,1,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,1,ri::fuz_container_failure_policy> *this;
}

void PropManager::Draw(MAm4 &camera_to_world, CAutoPtr<IViewport_Draw,int> viewport) {
	SDrawHelper draw_helper;
	const_iterator<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> p;
}

bool PropManager::FindPropData(PI_MODEL_HANDLE model_handle, CPropData &prop_data) {
	CAutoPtr<PropDataModule,int> *iter;
	size_t index;
	CAutoPtr<PropDataModule,int> *this;
	CAutoPtr<PropDataModule,int> *this;
	unsigned int nContainerID;
	CAutoPtr<PropDataModule,int> *this;
}

bool PropManager::IsSmashableInstanceType(EType type) {}

void PropManager::UpdateRuntimeProp(Handle prop_handle, MAm4ref prop_to_world, MAv4ref velocity, MAv4ref ang_velocity) {
	Handle prop_handle;
	MAreal s;
	MAreal dummy;
}

void PropManager::DeleteRuntimeProp(Handle prop_handle, bool call_callback) {
	PropManager *this;
	Handle prop_handle;
}

void PropManager::ChangeRuntimePropBehaviour(Handle prop_handle, Overrides &prop_overrides) {
	Handle prop_handle;
}

void PropManager::SetPropDrawDistance(Handle prop_handle, MAreal draw_distance) {
	Handle prop_handle;
}

void PropManager::DeleteRuntimeProp(RuntimeProp &rtprop, bool call_callback) {
	link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> &what;
}

void PropManager::ClearRuntimeProps() {
	head<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> *this;
	PropManager *this;
}

uint32_t unsigned int attractor::impl::GetSize<void>(uint32_t type) {}

void void ri::chain::unlink<prop::RuntimeProp, ri::chain::impl::DefaultGroupId>(link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> &what) {}

void void ri::chain::insert<prop::RuntimeProp, ri::chain::impl::DefaultGroupId>(link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> &where, link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> &what) {}

creator_function_return_type hamster::CHamsterObjectCreator<PropManager, PropManager>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Prop_PropManager.cppcBaaaa() {}
