// STATUS: NOT STARTED

#include "StaticInstanceManager.h"

struct InstRef {
	RegionId m_region_id;
	uint32_t m_index;
};

struct SHamsterObject_OnHeap<StaticInstanceManager,hamster::ESingletonType,ESingletonType_StaticInstanceManager,StaticInstanceManager> {
	SHamsterObject_OnHeap<StaticInstanceManager,hamster::ESingletonType,ESingletonType_StaticInstanceManager,StaticInstanceManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<StaticInstanceManager,hamster::ESingletonType,ESingletonType_StaticInstanceManager,StaticInstanceManager>,hamster::SHamsterObject_InCage<StaticInstanceManager,hamster::ESingletonType,ESingletonType_StaticInstanceManager,StaticInstanceManager,ECageType_End> > : SHamsterObject_OnHeap<StaticInstanceManager,hamster::ESingletonType,ESingletonType_StaticInstanceManager,StaticInstanceManager> {
};

struct CHamsterObject<StaticInstanceManager,hamster::ESingletonType,ESingletonType_StaticInstanceManager,StaticInstanceManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<StaticInstanceManager,hamster::ESingletonType,ESingletonType_StaticInstanceManager,StaticInstanceManager>,hamster::SHamsterObject_InCage<StaticInstanceManager,hamster::ESingletonType,ESingletonType_StaticInstanceManager,StaticInstanceManager,ECageType_End> > {
};

struct CSingleton<StaticInstanceManager,ESingletonType_StaticInstanceManager,ECageType_End> : CHamsterObject<StaticInstanceManager,hamster::ESingletonType,ESingletonType_StaticInstanceManager,StaticInstanceManager,ECageType_End> {
};

struct fixed_vector<static_inst::DrawOrder,11,ri::fuz_container_failure_policy> {
private:
	a4 m_array[22];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<static_inst::DrawOrder,11,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	DrawOrder& at();
	DrawOrder& at();
	DrawOrder& operator[]();
	DrawOrder& operator[]();
	DrawOrder* begin();
	DrawOrder* begin();
	DrawOrder* end();
	DrawOrder* end();
	reverse_iterator<static_inst::DrawOrder *> rbegin();
	reverse_iterator<const static_inst::DrawOrder *> rbegin();
	reverse_iterator<static_inst::DrawOrder *> rend();
	reverse_iterator<const static_inst::DrawOrder *> rend();
	DrawOrder& front();
	DrawOrder& front();
	DrawOrder& back();
	DrawOrder& back();
	void push_back();
	void pop_back();
	fixed_vector<static_inst::DrawOrder,11,ri::fuz_container_failure_policy>& operator=();
	void assign();
	DrawOrder* erase();
	DrawOrder* erase();
	void clear();
	DrawOrder* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	DrawOrder* typed_array();
	DrawOrder* typed_array();
	DrawOrder* indexed_pointer();
	DrawOrder* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

void *static_inst::g_batch_memory_storage = 0x70000000;
MAreal static_inst::g_light_props_max_distance = 40.f;
MAreal static_inst::g_light_props_fadeout_dist = 35.f;
MAreal static_inst::g_max_shadow_distance = 30.f;

__vtbl_ptr_type StaticInstanceManager virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &StaticInstanceManager::~StaticInstanceManager,
		/* .__delta2 = */ -4344
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &StaticInstanceManager::OnDataEvent,
		/* .__delta2 = */ -2480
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

SStaticInstance *static_inst::g_batch_memory;
FindInstancesData static_inst::g_find_instance_data;
CSingleton<StaticInstanceManager,ESingletonType_StaticInstanceManager,ECageType_End> singleton_StaticInstanceManager;
float static_inst::g_quadtree_cell_level_to_draw_distance[16];
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void StaticInstanceManager::~StaticInstanceManager(int __in_chrg) {
	StaticInstanceManager *pToCopy;
	StaticInstanceManager *from;
	StaticInstanceManager *p;
	IDataObserver *from;
	StaticInstanceManager *pToCopy;
	StaticInstanceManager *from;
	StaticInstanceManager *p;
	IDataObserver *from;
	StaticInstanceManager *pToCopy;
	StaticInstanceManager *from;
	StaticInstanceManager *p;
	IDataObserver *from;
	StaticInstanceManager *pToCopy;
	StaticInstanceManager *from;
	StaticInstanceManager *p;
	IDataObserver *from;
	fixed_list_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > to;
	fixed_list_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	IDataObserver *this;
	int __in_chrg;
}

void StaticInstanceManager::Initialise() {
	float cell_size;
	CAutoPtr<InstanceDataModule,int> *inst_first;
	CAutoPtr<SceneDataModule,int> *found_scene;
	CAutoPtr<RegionPhysicsDataModule,int> *found_physics;
	uint32_t level;
	StaticInstanceManager *pToCopy;
	StaticInstanceManager *from;
	StaticInstanceManager *p;
	IDataObserver *from;
	DataObservee<30> *this;
	SObserverData obs;
	SObserverData observer;
	DataObservee<30> *this;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	StaticInstanceManager *pToCopy;
	StaticInstanceManager *from;
	StaticInstanceManager *p;
	IDataObserver *from;
	SObserverData obs;
	SObserverData observer;
	size_t index;
	size_t index;
	StaticInstanceManager *pToCopy;
	StaticInstanceManager *from;
	StaticInstanceManager *p;
	IDataObserver *from;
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
	StaticInstanceManager *pToCopy;
	StaticInstanceManager *from;
	StaticInstanceManager *p;
	IDataObserver *from;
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
	size_t index;
	size_t index;
	size_t index;
	CAutoPtr<InstanceDataModule,int> *this;
	CAutoPtr<InstanceDataModule,int> *this;
	SpoolEvent event;
	CAutoPtr<InstanceDataModule,int> &rhs;
	CAutoPtr<InstanceDataModule,int> &from;
	InstanceDataModule *p;
	IChunkDataModule *from;
	CAutoPtr<RegionPhysicsDataModule,int> *this;
	CAutoPtr<RegionPhysicsDataModule,int> *this;
	RegionId id;
	SpoolEvent event;
	CAutoPtr<RegionPhysicsDataModule,int> &rhs;
	CAutoPtr<RegionPhysicsDataModule,int> &from;
	RegionPhysicsDataModule *p;
	IChunkDataModule *from;
	CAutoPtr<SceneDataModule,int> *this;
	CAutoPtr<SceneDataModule,int> *this;
	RegionId id;
	SpoolEvent event;
	CAutoPtr<SceneDataModule,int> &rhs;
	CAutoPtr<SceneDataModule,int> &from;
	SceneDataModule *p;
	IChunkDataModule *from;
	InteriorSceneDataModule *p;
	InteriorSceneDataModule *from;
	SpoolEvent event;
}

void StaticInstanceManager::Draw(MAm4ref camera_to_world, CAutoPtr<IViewport_Draw,int> viewport) {
	DrawScene draw_scene;
	fixed_vector<static_inst::DrawOrder,11,ri::fuz_container_failure_policy> region_draw_order;
	DrawOrder *r;
	size_t index;
	DrawOrder *r;
	size_t index;
	size_t size;
}

void StaticInstanceManager::OnDataEvent(void *event_data, void *observer_user_data) {
	IChunkDataModule *p;
	IChunkDataModule *p;
	RegionConfig *this;
	fixed_list_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > r;
	fixed_list_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	IChunkDataModule *p;
	IChunkDataModule *p;
	RegionId id;
	IChunkDataModule *p;
	IChunkDataModule *p;
	IChunkDataModule *p;
	IChunkDataModule *p;
	RegionId id;
	IChunkDataModule *p;
	IChunkDataModule *p;
	fixed_list_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > r;
	fixed_list_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	InstanceDataHeader *this;
	fixed_list_node_pointers *new_node;
	fixed_list_node_pointers *p;
}

void StaticInstanceManager::ReenableInstances(RegionId region_id) {
	fixed_list_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > r;
	fixed_list_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
}

void StaticInstanceManager::GetRegionDrawOrder(MAv4ref camera_position, fixed_vector<static_inst::DrawOrder,11,ri::fuz_container_failure_policy> &region_draw_order) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > r;
	fixed_list_const_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	DrawOrder draw_order;
	DrawOrder *i;
	MAreal result;
	fixed_vector<static_inst::DrawOrder,11,ri::fuz_container_failure_policy> *this;
	fixed_vector<static_inst::DrawOrder,11,ri::fuz_container_failure_policy> *this;
	fixed_vector<static_inst::DrawOrder,11,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<static_inst::DrawOrder,11,ri::fuz_container_failure_policy> *this;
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

void IDataObserver::~IDataObserver(int __in_chrg) {}

bool static_inst::Region::Intersects(MAv4ref where, MAreal radius) {
	QuadTree *this;
	MAreal radius;
	MAreal result;
	MAreal result;
	SInteriorHeader *this;
	MAreal radius;
	MAreal maxZ;
	MAreal minZ;
	MAreal maxX;
	MAreal minX;
	MAreal result;
	MAreal result;
}

MAv4 static_inst::Region::GetCentre() {
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
}

bool StaticInstanceManager::IsPointInInteriorForCamera(MAv4ref point) {}

uint32_t StaticInstanceManager::GetDrawnRoomMask() {}

Region* StaticInstanceManager::GetRegion(RegionId region_id) {
	fixed_list_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > r;
}

Region* StaticInstanceManager::GetRegion(RegionId region_id) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > r;
}

bool StaticInstanceManager::GetInstRef(Instance *instance, InstRef &inst_ref) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > r;
	Instance *instance;
	InstRef &inst_ref;
	uint32_t inst_index;
}

bool StaticInstanceManager::GetRuntimeInstRef(Instance *instance, RuntimeInstRef &inst_ref) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > r;
	Instance *instance;
	RuntimeInstRef &inst_ref;
	uint32_t inst_index;
}

bool StaticInstanceManager::IsPointInInterior(MAv4ref point) {
	InteriorSceneDataModule *p;
	InteriorSceneDataModule *from;
}

uint32_t BatchAddInstances::SendBatch() {
	uint32_t num_instances;
	CAutoPtr<IViewport_Draw,int> *this;
}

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

void DataObservee<30>::UnregisterObserver(CAutoPtr<IDataObserver,int> observer) {
	SObserverData obs;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	SObserverData *from;
	size_t size;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
}

void StaticInstanceManager::Step() {}

fixed_list_node_pointers* fuz::fixed_node_allocator<static_inst::Region, 11, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(Region &val) {
	fixed_node<static_inst::Region,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<static_inst::Region,fuz::fixed_list_node_pointers> *to;
	Region &from;
	void *place;
	Region &val;
	fixed_node<static_inst::Region,fuz::fixed_list_node_pointers> *to;
	Region &from;
	void *place;
	Region &val;
}

bool StaticInstanceManager::FindInstances(MAv4ref where, MAreal radius, IFindInstances &find_results) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > r;
	fixed_list_const_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
}

bool StaticInstanceManager::IsModelVisible(CAutoPtr<IViewport_Draw,int> viewport, SInstanceBase *instance) {}

DrawOrder* fuz::fixed_vector<static_inst::DrawOrder, 11, ri::fuz_container_failure_policy>::insert(DrawOrder *at, DrawOrder &val) {
	fixed_vector<static_inst::DrawOrder,11,ri::fuz_container_failure_policy> *this;
	fixed_vector<static_inst::DrawOrder,11,ri::fuz_container_failure_policy> *this;
	fixed_vector<static_inst::DrawOrder,11,ri::fuz_container_failure_policy> *this;
	DrawOrder &val;
	fixed_vector<static_inst::DrawOrder,11,ri::fuz_container_failure_policy> *this;
	DrawOrder &from;
	DrawOrder *at_ptr;
	size_t num_to_move;
	fixed_vector<static_inst::DrawOrder,11,ri::fuz_container_failure_policy> *this;
	fixed_vector<static_inst::DrawOrder,11,ri::fuz_container_failure_policy> *this;
	DrawOrder *from;
	size_t size;
	DrawOrder *from;
	DrawOrder *to_iterator;
	DrawOrder *from_iterator;
}

creator_function_return_type hamster::CHamsterObjectCreator<StaticInstanceManager, StaticInstanceManager>::Create() {
	fixed_list<static_inst::Region,11,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<static_inst::Region,11,ri::fuz_container_failure_policy> *this;
	fixed_list<static_inst::Region,11,ri::fuz_container_failure_policy> *this;
	fixed_list<static_inst::Region,11,ri::fuz_container_failure_policy> *this;
	fixed_list<static_inst::Region,11,ri::fuz_container_failure_policy> *this;
	fixed_list<static_inst::Region,11,ri::fuz_container_failure_policy> *this;
}

uint32 SInteriorHeader::GetNextRoomPointIsIn(MAv4 &point, uint32 current_room) {
	MAv4 radius;
	uint32 room_index;
	uint32 c;
	MAm4 toCameraBoxSpace;
	MAv4 &v0;
	uint128_t t1;
	uint128_t t2;
	uint64_t x80000000twice;
	uint64_t tmp64;
	uint128_t tmp;
}

void static_inst::RegionConfig::Clear() {}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_StaticInstances_StaticInstanceManager.cppRPaaaa() {}
