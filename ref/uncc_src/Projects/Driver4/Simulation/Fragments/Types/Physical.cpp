// STATUS: NOT STARTED

#include "Physical.h"

struct FragmentCBHandler : IPostCollisionCallbackHandle, IPostCollisionCallBack {
	FragmentCBHandler& operator=();
	FragmentCBHandler();
	FragmentCBHandler();
	/* vtable[1] */ virtual FragmentCBHandler(FragmentCBHandler*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IPostCollisionCallBack,int> HandleObject();
	/* vtable[2] */ virtual void PostCollisionCallBack();
};

FragmentCBHandler g_post_collision_CB_handler;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type FragmentCBHandler::IPostCollisionCallBack virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &FragmentCBHandler::~FragmentCBHandler,
		/* .__delta2 = */ -26448
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &FragmentCBHandler::PostCollisionCallBack,
		/* .__delta2 = */ -26376
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type FragmentCBHandler virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &FragmentCBHandler::~FragmentCBHandler,
		/* .__delta2 = */ -26448
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &FragmentCBHandler::HandleObject,
		/* .__delta2 = */ -26392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IPostCollisionCallbackHandle::postCollisionCallbackHandleVehicleCallbackHandlePtr,
		/* .__delta2 = */ -26464
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IPostCollisionCallbackHandle::postCollisionCallbackHandleVehicleAutoPtr,
		/* .__delta2 = */ -26456
	},
	/* [5] = */ {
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

bool fragment::Physical::Create(SCreatePhysical1 &create_parameters) {
	MAm4 &m;
	MAm4 *this;
	MAm4 result;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
}

bool fragment::Physical::Create(SCreatePhysical2 &create_parameters) {
	PHobject *physics_object;
	MAv3 position;
	MAq orientation;
	MAv3 velocity;
	MAv3 ang_vel;
	MAv3 mom_of_inertia;
	SCreatePhysical1 create;
	MAm4 *this;
	MAv3 *this;
	MAq *this;
	MAm4 &m;
	MAv3 *this;
	MAv3 *this;
	MAv3 *this;
}

bool fragment::Physical::Create(SCreatePhysical3 &create_parameters) {
	MAv3 ms_pos;
	MAv3 ms_axis;
	MAv3 ms_zero;
	MAv3 ws_pos;
	MAv3 ws_axis;
	MAv3 ws_zero;
}

void fragment::Physical::Draw(SDrawHelper &draw_helper, float step_fraction) {
	MAm4 inst_to_world;
	ELodType lod;
	MAreal dist;
	SDrawHelper *this;
	MAreal bounding_radius;
	ELodType &lod;
	MAreal &nearest_distance;
	MAreal &nearest_distance;
	ELodType &lod;
	MAreal bounding_radius;
	SDrawHelper *this;
	MAm4 *this;
	SLitStaticInstance instance;
	uint128_t t2;
	uint128_t t1;
}

void void ParticleEffectData::CreateParticleEffects<fuz::fixed_vector<ParticleEffectData::EffectRef, 2, ri::fuz_container_failure_policy> >(PI_MODEL_HANDLE model_handle, MAm4ref instance_to_world, uint32_t effect_property_mask, TParticleEffects &effects_out) {
	const_iterator_var begin;
	const_iterator_var end;
	const_iterator_var attractor;
	Type effect_id;
	CParticleEffectData *effect_data;
	EffectRef effect_ref;
	MAm4 effect_to_world;
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> *this;
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> *this;
	MAm4 *this;
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> *this;
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> *this;
}

void void ParticleEffectData::UpdateParticleEffects<fuz::fixed_vector<ParticleEffectData::EffectRef, 2, ri::fuz_container_failure_policy> >(TParticleEffects &effects, MAm4ref instance_to_world) {
	EffectRef *effect_ref;
	size_t index;
	MAm4 effect_to_world;
	MAm4 *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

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

MAm4 maSimpleBlend(MAm4ref from, MAm4ref to, float fraction) {
	MAm4 *result;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAint dummy;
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

Physical* fragment::Physical::Physical() {
	MAm4 *this;
}

void fragment::Physical::~Physical(int __in_chrg) {
	size_t size;
}

void fragment::Physical::Delete() {}

void fragment::Physical::Step() {}

float fragment::Physical::CalculateStepFraction(uint32_t step_count, float step_fraction) {
	float steps;
}

uint32_t unsigned int attractor::impl::GetSize<void>(uint32_t type) {}

sVehicleCallbackHandle* IPostCollisionCallbackHandle::postCollisionCallbackHandleVehicleCallbackHandlePtr() {}

CAutoPtr<IVehicle,int> IPostCollisionCallbackHandle::postCollisionCallbackHandleVehicleAutoPtr() {}

void FragmentCBHandler::~FragmentCBHandler(int __in_chrg) {
	IPostCollisionCallbackHandle *this;
	IInterface *this;
}

CAutoPtr<IPostCollisionCallBack,int> FragmentCBHandler::HandleObject() {}

void FragmentCBHandler::PostCollisionCallBack() {}

void void ParticleEffectData::DeletedParticleEffects<fuz::fixed_vector<ParticleEffectData::EffectRef, 2, ri::fuz_container_failure_policy> >(TParticleEffects &effects) {
	EffectRef *effect_ref;
	size_t index;
}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Fragments_Types_Physical.cppnNaaaa() {}
