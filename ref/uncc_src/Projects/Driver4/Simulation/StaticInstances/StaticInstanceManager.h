// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_STATICINSTANCES_STATICINSTANCEMANAGER_H
#define PROJECTS_DRIVER4_SIMULATION_STATICINSTANCES_STATICINSTANCEMANAGER_H

struct SInstanceBase {
	MAm4 mtxWorldTransform;
	MAv4 colour;
	int whichSubstance;
	PI_MODEL_HANDLE hModel;
	uint32 roomMask;
	float distanceFromCamera;
};

struct SInteriorCameraBox {
	MAm4 m_camerabox_to_unitcell;
};

struct SInteriorRoom {
	uint32 m_num_instance_indices;
	uint32 m_instance_index_offset;
	uint32 m_num_portals;
	uint32 m_portal_offset;
	uint32 m_num_camera_boxes;
	uint32 m_camera_box_offset;
};

struct SInteriorHeader {
	RegionId m_region_id;
	MAreal m_worldX;
	MAreal m_worldZ;
	MAreal m_region_size;
	uint32 m_num_rooms;
	SInteriorRoom *m_room;
	uint32 m_num_instance_indices;
	uint16 *m_instance_indices;
	uint32 m_num_portals;
	SInteriorPortal *m_portal;
	uint32 m_num_camera_boxes;
	SInteriorCameraBox *m_camera_box;
	
	SInteriorHeader& operator=();
	SInteriorHeader();
	SInteriorHeader();
	void ConvertCameraBoxen();
	void Resolve();
	RegionId GetRegionId();
	MAv4 GetCentre();
	bool Intersects();
	MAv3 GetRelativePosition();
	MAv4 GetRelativePosition();
	uint32 GetRoomPointIsIn();
	uint32 GetRoomPointIsIn();
	uint32 GetVolumePointIsIn();
	uint32 GetNextRoomPointIsIn(MAv4 &point, uint32 current_room);
	uint16 GetRoomInstanceLightingMode();
	void GetRoomPortals();
	uint32 GetRoomNumInstanceIndices();
	uint16 GetRoomInstanceIndex();
	bool volumeSearch();
};

union SceneDataPtr {
	QuadTree *m_quad_tree;
	SInteriorHeader *m_interior;
};

struct DrawOrder {
	MAreal m_dist_sq;
	Region *m_region;
};

struct RegionConfig {
	RegionId m_region_id;
	InstanceDataHeader *m_instance_data;
	BPstatics *m_physics_broadphase;
	SceneDataPtr m_scene_data;
	
	RegionConfig& operator=();
	RegionConfig();
	RegionConfig();
	bool IsComplete();
	void Clear();
	void Set();
	void Set();
	void Set();
	void Set();
};

struct fixed_node<static_inst::Region,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	Region value;
};

struct fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[1518];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static Region& get_node_value(/* parameters unknown */);
	static Region& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<static_inst::Region,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<static_inst::Region,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<static_inst::Region,11,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<static_inst::Region,11,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	Region& front();
	Region& front();
	Region& back();
	Region& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<static_inst::Region,11,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_list_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	Region& operator*();
	Region* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<static_inst::Region, 11, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	Region& operator*();
	Region* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct StaticInstanceManager : IDataObserver {
private:
	fixed_list<static_inst::Region,11,ri::fuz_container_failure_policy> m_region;
	Region *m_interior;
	RegionConfig m_spooling_config;
	uint32_t m_room_drawn_mask;
	
public:
	StaticInstanceManager& operator=();
	StaticInstanceManager();
	StaticInstanceManager();
	/* vtable[1] */ virtual StaticInstanceManager(StaticInstanceManager*, int, void);
	void Initialise();
	void Draw(MAm4ref camera_to_world, CAutoPtr<IViewport_Draw,int> viewport);
	void Step();
	Region* GetRegion(RegionId region_id);
	Region* GetRegion();
	bool GetInstRef(Instance *instance, InstRef &inst_ref);
	bool GetRuntimeInstRef(Instance *instance, RuntimeInstRef &inst_ref);
	/* vtable[2] */ virtual void OnDataEvent(void *event_data, void *observer_user_data);
	bool FindInstances(MAv4ref where, MAreal radius, IFindInstances &find_results);
	void ReenableInstances(RegionId region_id);
	bool IsPointInInterior(MAv4ref point);
	bool IsPointInInteriorForCamera(MAv4ref point);
	uint32_t GetDrawnRoomMask();
	bool IsModelVisible(CAutoPtr<IViewport_Draw,int> viewport, SInstanceBase *instance);
private:
	void GetRegionDrawOrder(MAv4ref camera_position, fixed_vector<static_inst::DrawOrder,11,ri::fuz_container_failure_policy> &region_draw_order);
};

struct FindInstancesData {
	MAv4 m_position;
	MAreal m_radius;
	MAreal m_radius_sq;
	IFindInstances *m_results;
};

extern void *static_inst::g_batch_memory_storage;
extern MAreal static_inst::g_light_props_max_distance;
extern MAreal static_inst::g_light_props_fadeout_dist;
extern MAreal static_inst::g_max_shadow_distance;
extern __vtbl_ptr_type StaticInstanceManager virtual table[4];
extern __vtbl_ptr_type IDataObserver virtual table[4];
extern SStaticInstance *static_inst::g_batch_memory;
extern FindInstancesData static_inst::g_find_instance_data;
extern CSingleton<StaticInstanceManager,ESingletonType_StaticInstanceManager,ECageType_End> singleton_StaticInstanceManager;
extern float static_inst::g_quadtree_cell_level_to_draw_distance[16];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void StaticInstanceManager::~StaticInstanceManager(int __in_chrg);
SObserverData* SObserverData * find<SObserverData *, SObserverData>(SObserverData *__first, SObserverData *__last, SObserverData &__val);
void IDataObserver::~IDataObserver(int __in_chrg);
fixed_list_node_pointers* fuz::fixed_node_allocator<static_inst::Region, 11, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(Region &val);
DrawOrder* fuz::fixed_vector<static_inst::DrawOrder, 11, ri::fuz_container_failure_policy>::insert(DrawOrder *at, DrawOrder &val);
creator_function_return_type hamster::CHamsterObjectCreator<StaticInstanceManager, StaticInstanceManager>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Simulation_StaticInstances_StaticInstanceManager.cppRPaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_STATICINSTANCES_STATICINSTANCEMANAGER_H
