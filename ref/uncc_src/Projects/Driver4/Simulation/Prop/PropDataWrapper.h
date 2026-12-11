// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_PROP_PROPDATAWRAPPER_H
#define PROJECTS_DRIVER4_SIMULATION_PROP_PROPDATAWRAPPER_H

struct Overrides {
	uint8_t m_overrides;
	uint8_t m_prop_flags;
	uint8_t m_fragment_type;
	uint8_t pad;
	float m_mass;
	float m_break_strength;
	float m_destroy_strength;
};

struct SMassProperties {
	float m_moments_of_inertia[3];
	MAreal m_mass;
};

struct SBreakBehaviourData {
	float m_float_data[6];
	unsigned int m_uint_data[1];
	uint32_t pad;
	
	SBreakBehaviourData& operator=();
	SBreakBehaviourData();
	SBreakBehaviourData();
	MAv4 GetPivotPoint();
	MAv4 GetHingeOrigin();
	MAv4 GetHingeAxis();
	bool IsHingeUnlimited();
	MAreal GetHingeMinLimit();
	MAreal GetHingeMaxLimit();
	void SetPivotPoint();
	void SetHingePoint();
	void SetHingeAxis();
	void SetHingeUnlimited();
	void SetHingeLimits();
};

struct SFragmentData {
	MAm4 m_fragment_to_smashable;
	PI_HANDLE m_model_handle;
	uint16_t m_physics_model_index;
	uint16_t m_mass_properties_index;
	uint8_t m_flags;
	uint8_t m_density;
	uint8_t m_collision_type;
	unsigned char pad[7];
};

// warning: multiple differing types with the same name (size not equal)
struct SDataHeader {
	uint32_t m_container_id;
	uint32_t m_num_props;
	SPropData *m_prop;
	SFragmentData *m_fragment;
	SBreakBehaviourData *m_break_behaviour;
	SMassProperties *m_mass_properties;
	unsigned int pad[2];
	
	SDataHeader& operator=();
	SDataHeader();
	SDataHeader();
	void Resolve();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_SIMULATION_PROP_PROPDATAWRAPPER_H
