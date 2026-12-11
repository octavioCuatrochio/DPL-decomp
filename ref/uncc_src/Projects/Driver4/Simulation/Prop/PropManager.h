// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_PROP_PROPMANAGER_H
#define PROJECTS_DRIVER4_SIMULATION_PROP_PROPMANAGER_H

typedef MAm4 &MAm4ref;

// warning: multiple differing types with the same name (name not equal)
struct Handle {
private:
	RuntimeProp *m_runtime_prop;
	uint32_t m_issue_number;
};

struct SPhysicsObjectData {
	PI_MODEL_HANDLE m_model_handle;
	uint32_t m_physics_model_index;
	float m_mass;
	MAv3 m_mass_moments_of_inertia;
};

// warning: multiple differing types with the same name (enum constant not equal)
enum EType {
	EType_Unknown = 0,
	EType_StaticInstMgrInst = 1,
	EType_FragMgrInst = 2,
	EType_RuntimePropInst = 3,
	EType_VehicleInst = 4
};

struct link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> {
private:
	link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> *m_next;
	link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> *m_prev;
};

struct SmashBase {
	MAv4 m_collider_velocity;
	MAv4 m_impact_point;
	float m_collision_strength;
	PHobject *m_colliding_object;
	RegionId m_region_id;
	bool m_always_break;
	bool m_always_break_dislodgeables;
	bool m_bullet_hit;
	bool m_triggered;
	ESmashResult m_smash_result;
	float m_threshold;
	bool m_collide;
};

struct SmashData : SmashBase {
	MAm4 *m_instance_to_world;
	Physical *m_fragment;
	uint32_t m_unique_instance_id;
	PI_MODEL_HANDLE m_model_handle;
};

struct DamageValue {
	unsigned int m_index;
	float m_value;
};

struct DamageAccumulator {
private:
	DamageValue m_values[8];
	DamageValue *m_begin;
	DamageValue *m_end;
	DamageValue *m_buffer_end;
	
public:
	DamageAccumulator& operator=();
	DamageAccumulator();
	DamageAccumulator();
	float AccumulateDamage();
private:
	void Inc(DamageValue *&ptr);
	void Dec(DamageValue *&ptr);
};

struct head<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> : link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> {
	head(head<prop::RuntimeProp,ri::chain::impl::DefaultGroupId>*, int, void);
	head();
	const_iterator<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> begin();
	iterator<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> begin();
	const_iterator<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> end();
	iterator<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> end();
	RuntimeProp& front();
	RuntimeProp& front();
	RuntimeProp& back();
	RuntimeProp& back();
	bool empty();
	void clear();
	iterator<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> insert();
	iterator<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> insert();
	iterator<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> erase();
	iterator<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> erase();
	size_t size();
	void push_front();
	void push_back();
	void splice();
	void splice();
private:
	head();
	head<prop::RuntimeProp,ri::chain::impl::DefaultGroupId>& operator=();
};

struct PropManager : IDataObserver, DataObservee<33> {
private:
	DamageAccumulator m_bullet_damage;
	RuntimeProp m_runtime_props[50];
	head<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> m_free_runtime_props;
	head<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> m_used_runtime_props;
	
public:
	PropManager& operator=();
	PropManager();
	PropManager();
	/* vtable[1] */ virtual PropManager(PropManager*, int, void);
	void Initialise();
	void Step();
	void Draw(MAm4 &camera_to_world, CAutoPtr<IViewport_Draw,int> viewport);
	/* vtable[2] */ virtual void OnDataEvent(void *event_data);
	bool FindPropData(PI_MODEL_HANDLE model_handle, CPropData &prop_data);
	bool IsSmashableInstanceType(EType type);
	PHstatus PreCollisionCallback_Prop(PHbaseObj *object1, PHbaseObj *object2, PHcollisionFrameInfo *collision_frame_info);
	void SmashCollisionInstance(CollisionInstance &instance, SmashBase &base_smash_data);
	void SmashStaticInstance(StaticInstSmashData &static_inst_smash_data);
	void SmashFragment(FragmentInstSmashData &frag_smash_data);
	void SmashRuntimeProp(RuntimeInstSmashData &rtprop_smash_data);
	bool IsRuntimePropPointer(void *pointer);
private:
	void SmashMain(SmashData &smash_data, CPropData &prop_data);
	void SmashDestroy(SmashData &smash_data, CPropData &prop_data);
	void SmashBreak(SmashData &smash_data, CPropData &prop_data);
	void SmashBreakMove(SmashData &smash_data, CPropData &prop_data);
	void SmashBreakDislodge(SmashData &smash_data, CPropData &prop_data);
	void SmashBreakHinge(SmashData &smash_data, CPropData &prop_data);
	void CreateOneShotParticleEffects(MAm4ref instance_to_world, const_iterator_var begin, const_iterator_var end);
	void RandomiseFragmentVelocities(MAv4 &frag_vel, MAv4 &frag_ang_vel, MAv4ref ws_frag_pos, MAv4ref collider_velocity);
	float FRand(float mn, float mx);
public:
	Handle CreateRuntimeProp(RuntimeInstRef instance_ref, CreationData &creation_data);
	Handle CreateRuntimeProp();
	void UpdateRuntimeProp(Handle prop_handle, MAm4ref prop_to_world, MAv4ref velocity, MAv4ref ang_velocity);
	void UpdateRuntimeProp();
	void DeleteRuntimeProp(RuntimeProp &rtprop, bool call_callback);
	void DeleteRuntimeProp();
	void DeleteRuntimeProps(RegionId region_id);
	void ChangeRuntimePropBehaviour(Handle prop_handle, Overrides &prop_overrides);
	bool IsValidRuntimePropHandle(Handle prop_handle);
	CPropData GetPropData(Handle prop_handle);
	MAm4 ConvertToInertialFrame(MAm4ref instance_to_world, Handle prop_handle);
	MAm4ref GetPropToWorldTransform(Handle prop_handle);
	MAm4 GetInstanceToWorldTransform(Handle prop_handle);
	uint32_t GetNumStepsSinceLastUpdate(Handle prop_handle);
	PI_MODEL_HANDLE GetPropModelHandle(Handle prop_handle);
	PHobject* GetPropPhysicsObject(Handle prop_handle);
	void SetPropDrawDistance(Handle prop_handle, MAreal draw_distance);
	bool FindRuntimeProps(MAv4ref where, MAreal radius, IFindRuntimeProps &find_results);
private:
	MAv4 DetermineAngularVelocity(MAm4ref inst2_to_world, MAm4ref inst1_to_world);
	void DeleteRuntimeProp();
	void ClearRuntimeProps();
};

struct StaticInstSmashData : SmashBase {
	RuntimeInstRef m_instance_ref;
};

struct CFragmentData {
private:
	SDataHeader *m_header;
	SFragmentData *m_fragment;
	float *m_mass;
	
public:
	CFragmentData& operator=();
	CFragmentData();
	CFragmentData();
private:
	void Set(SDataHeader *header, SFragmentData *fragment);
public:
	PI_MODEL_HANDLE GetModelHandle();
	MAm4ref FragmentToPropTransform();
	uint32_t GetFlags();
	uint32_t GetCollisionType();
	bool HasPhysics();
	uint32_t GetPhysicsModelIndex();
	float GetMass();
	MAv3 GetMassMomentsOfInertia();
	SMassProperties& GetMassProperties();
	SPhysicsObjectData GetPhysicsObjectData();
};

extern __vtbl_ptr_type PropManager virtual table[4];
extern __vtbl_ptr_type IDataObserver virtual table[4];
extern CSingleton<PropManager,ESingletonType_PropManager,ECageType_End> singleton_PropManager;
extern Handle prop::InvalidHandle;
extern float prop::g_break_threshold_weak;
extern float prop::g_break_threshold_tough;
extern float prop::g_destroy_threshold_weak;
extern float prop::g_destroy_threshold_tough;
extern float prop::g_mass_light;
extern float prop::g_mass_medium;
extern float prop::g_mass_heavy;
extern float prop::g_collision_strength_scale;
extern float prop::g_fake_collider_mass;
extern float prop::g_collision_response_scale;
extern float prop::g_fragment_velocity_scale;
extern float prop::g_fragment_velocity_randomiser;
extern float prop::g_fragment_ang_velocity_randomiser;
extern float prop::g_fragment_velocity_upward;
extern float prop::g_dislodge_max_angle;
extern float prop::g_dislodge_strength_to_movement_scale;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void PropManager::~PropManager(int __in_chrg);
PHobject* prop::CreatePhysicsObject(SPhysicsObjectData &physics_object_data, MAm4ref inst_to_world, MAv4ref vel, MAv4ref ang_vel);
void fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>::push_front(Physical &val);
bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical1>(SCreatePhysical1 &create_parameters, TPhysical &container, Physical **fragment);
bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical2>(SCreatePhysical2 &create_parameters, TPhysical &container, Physical **fragment);
bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical3>(SCreatePhysical3 &create_parameters, TPhysical &container, Physical **fragment);
bool bool FragmentManager::CreateFragmentImpl<fragment::NonPhysical, fuz::fixed_list<fragment::NonPhysical, 60, ri::fuz_container_failure_policy>, fragment::SCreateNonPhysical>(SCreateNonPhysical &create_parameters, TNonPhysical &container, NonPhysical **fragment);
bool bool FragmentManager::CreateFragmentImpl<fragment::StaticNonPhysical, fuz::fixed_list<fragment::StaticNonPhysical, 20, ri::fuz_container_failure_policy>, fragment::SCreateStaticNonPhysical>(SCreateStaticNonPhysical &create_parameters, TStaticNonPhysical &container, StaticNonPhysical **fragment);
fixed_list_node_pointers* fuz::fixed_node_allocator<fragment::VehiclePanel, 20, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(VehiclePanel &val);
bool bool FragmentManager::CreateFragmentImpl<fragment::VehiclePanel, fuz::fixed_list<fragment::VehiclePanel, 20, ri::fuz_container_failure_policy>, fragment::SCreateVehiclePanel1>(SCreateVehiclePanel1 &create_parameters, TVehiclePanel &container, VehiclePanel **fragment);
void fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy>::push_front(Grenade &val);
bool bool FragmentManager::CreateFragmentImpl<fragment::Grenade, fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy>, fragment::SCreateGrenade>(SCreateGrenade &create_parameters, TGrenade &container, Grenade **fragment);
void fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy>::push_front(Flash &val);
bool bool FragmentManager::CreateFragmentImpl<fragment::Flash, fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy>, fragment::SCreateFlash>(SCreateFlash &create_parameters, TFlash &container, Flash **fragment);
void fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy>::push_front(Rocket &val);
bool bool FragmentManager::CreateFragmentImpl<fragment::Rocket, fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy>, fragment::SCreateRocket>(SCreateRocket &create_parameters, TRocket &container, Rocket **fragment);
void void FragmentManager::RemoveFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy> >(Physical *frag, TPhysical &container);
void void FragmentManager::RemoveFragmentImpl<fragment::NonPhysical, fuz::fixed_list<fragment::NonPhysical, 60, ri::fuz_container_failure_policy> >(NonPhysical *frag, TNonPhysical &container);
void void FragmentManager::RemoveFragmentImpl<fragment::StaticNonPhysical, fuz::fixed_list<fragment::StaticNonPhysical, 20, ri::fuz_container_failure_policy> >(StaticNonPhysical *frag, TStaticNonPhysical &container);
void void FragmentManager::RemoveFragmentImpl<fragment::VehiclePanel, fuz::fixed_list<fragment::VehiclePanel, 20, ri::fuz_container_failure_policy> >(VehiclePanel *frag, TVehiclePanel &container);
void void FragmentManager::RemoveFragmentImpl<fragment::Grenade, fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy> >(Grenade *frag, TGrenade &container);
void void FragmentManager::RemoveFragmentImpl<fragment::Flash, fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy> >(Flash *frag, TFlash &container);
void void FragmentManager::RemoveFragmentImpl<fragment::Rocket, fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy> >(Rocket *frag, TRocket &container);
SObserverData* SObserverData * find<SObserverData *, SObserverData>(SObserverData *__first, SObserverData *__last, SObserverData &__val);
void IDataObserver::~IDataObserver(int __in_chrg);
uint32_t unsigned int attractor::impl::GetSize<void>(uint32_t type);
void void ri::chain::unlink<prop::RuntimeProp, ri::chain::impl::DefaultGroupId>(link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> &what);
void void ri::chain::insert<prop::RuntimeProp, ri::chain::impl::DefaultGroupId>(link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> &where, link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> &what);
creator_function_return_type hamster::CHamsterObjectCreator<PropManager, PropManager>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Prop_PropManager.cppcBaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_PROP_PROPMANAGER_H
