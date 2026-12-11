// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_PROP_RUNTIMEPROP_H
#define PROJECTS_DRIVER4_SIMULATION_PROP_RUNTIMEPROP_H

struct EffectRef {
	SAttractorParticleEffect *m_attractor;
	PARTICLE_EFFECT_HANDLE m_handle;
};

struct CPropData {
private:
	MAm4 m_inertial_frame_to_model;
	SDataHeader *m_header;
	SPropData *m_prop;
	Overrides m_overrides;
	uint8_t *m_flags;
	uint8_t *m_fragment;
	float *m_mass;
	float *m_break;
	float *m_destroy;
	
public:
	CPropData& operator=();
	CPropData();
	CPropData();
private:
	void Set(SDataHeader *header, SPropData *prop);
public:
	void SetOverrides(Overrides &overrides);
	PI_MODEL_HANDLE GetModelHandle();
	uint32_t GetFlags();
	uint32_t GetDensity();
	uint32_t GetStrength();
	uint32_t GetFractureType();
	uint32_t GetBreakBehaviour();
	float GetBreakThreshold();
	float GetDestroyThreshold();
	bool HasPhysics();
	uint32_t GetPhysicsModelIndex();
	float GetMass();
	MAv3 GetMassMomentsOfInertia();
	MAm4ref GetModelSpaceToInertialFrame();
	MAm4ref GetInertialFrameToModelSpace();
	uint32_t GetNumFragments();
	void GetFragment();
	SBreakBehaviourData& GetBreakData();
	SPhysicsObjectData GetPhysicsObjectData();
	Overrides& GetOverrides();
};

struct fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> {
private:
	a4 m_array[6];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	EffectRef& at();
	EffectRef& at();
	EffectRef& operator[]();
	EffectRef& operator[]();
	EffectRef* begin();
	EffectRef* begin();
	EffectRef* end();
	EffectRef* end();
	reverse_iterator<ParticleEffectData::EffectRef *> rbegin();
	reverse_iterator<const ParticleEffectData::EffectRef *> rbegin();
	reverse_iterator<ParticleEffectData::EffectRef *> rend();
	reverse_iterator<const ParticleEffectData::EffectRef *> rend();
	EffectRef& front();
	EffectRef& front();
	EffectRef& back();
	EffectRef& back();
	void push_back();
	void pop_back();
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy>& operator=();
	void assign();
	EffectRef* erase();
	EffectRef* erase();
	void clear();
	EffectRef* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	EffectRef* typed_array();
	EffectRef* typed_array();
	EffectRef* indexed_pointer();
	EffectRef* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct RuntimeProp : link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> {
private:
	MAm4 m_prop_to_world;
	MAm4 m_prev_prop_to_world;
	MAm4 m_update_prop_to_world;
	MAv4 m_velocity;
	MAv4 m_ang_velocity;
	CPropData m_prop_data;
	ICallbackReceiver *m_callback;
	void *m_user_data;
	PHobject *m_physics_object;
	MAreal m_bounding_radius;
	MAreal m_draw_distance;
	RegionId m_region_id;
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> m_effects;
	uint8_t m_state;
	uint8_t m_collision_group;
	unsigned char pad[2];
	uint32_t m_steps_since_last_update;
	uint32_t m_issue_number;
	
public:
	RuntimeProp& operator=();
	RuntimeProp();
	RuntimeProp(RuntimeProp*, int, void);
private:
	RuntimeProp();
	Handle Create(MAm4ref prop_to_world, CreationData &creation_data, CPropData &prop_data, PHobject *physics_object);
	void Clear(bool call_callback);
	void Step(MAv2ref spool_centre, float spool_radiusSq);
	void Draw(SDrawHelper &draw_helper);
	MAm4ref GetPropToWorld();
	MAv4 GetVelocity();
	MAv4 GetAngularVelocity();
	PI_MODEL_HANDLE GetModelHandle();
	CPropData& GetPropData();
	RegionId GetRegionId();
	uint32_t GetStepsSinceLastUpdate();
	bool IsResident();
	bool IsLowPriority();
	void UpdatePosition(MAm4ref prop_to_world);
	void UpdateVelocity(MAv4 velocity, MAv4 ang_velocity);
	void ModifyOverrides(Overrides &overrides);
	void SetDrawDistance(MAreal draw_distance);
	void StepNonSmashable();
	void StepSmashable();
	void DeletePhysicsObject();
	void LeaveResidentArea();
	void EnterResidentArea();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void void ParticleEffectData::CreateParticleEffects<fuz::fixed_vector<ParticleEffectData::EffectRef, 2, ri::fuz_container_failure_policy> >(PI_MODEL_HANDLE model_handle, MAm4ref instance_to_world, uint32_t effect_property_mask, fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> &effects_out);
void void ParticleEffectData::UpdateParticleEffects<fuz::fixed_vector<ParticleEffectData::EffectRef, 2, ri::fuz_container_failure_policy> >(fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> &effects, MAm4ref instance_to_world);
MAm4 maSimpleBlend(MAm4ref from, MAm4ref to, float fraction);
uint32_t unsigned int attractor::impl::GetSize<void>(uint32_t type);
void void ParticleEffectData::DeletedParticleEffects<fuz::fixed_vector<ParticleEffectData::EffectRef, 2, ri::fuz_container_failure_policy> >(fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> &effects);

#endif // PROJECTS_DRIVER4_SIMULATION_PROP_RUNTIMEPROP_H
