// STATUS: NOT STARTED

#include "RuntimeProp.h"

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

RuntimeProp* prop::RuntimeProp::RuntimeProp() {
	link<prop::RuntimeProp,ri::chain::impl::DefaultGroupId> *this;
	MAm4 result;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAm4 result;
	MAm4 result;
}

Handle prop::RuntimeProp::Create(MAm4ref prop_to_world, CreationData &creation_data, CPropData &prop_data, PHobject *physics_object) {
	CPropData *this;
	unsigned int nContainerID;
	unsigned int nId;
	unsigned int nContainerID;
	unsigned int nId;
	RuntimeProp *runtime_prop;
	uint32_t issue_number;
	Handle *this;
	RuntimeProp *runtime_prop;
	uint32_t issue_number;
}

void prop::RuntimeProp::UpdatePosition(MAm4ref prop_to_world) {
	MAv3 position;
	MAq orientation;
	MAv3 *this;
	MAq *this;
}

void prop::RuntimeProp::UpdateVelocity(MAv4 velocity, MAv4 ang_velocity) {
	MAv3 velocity;
	MAv3 ang_velocity;
	MAreal dummy;
	MAv3 *this;
}

void prop::RuntimeProp::ModifyOverrides(Overrides &overrides) {
	RuntimeProp *runtime_prop;
	uint32_t issue_number;
}

void prop::RuntimeProp::Step(MAv2ref spool_centre, float spool_radiusSq) {
	MAv2 dist;
	RuntimeProp *this;
	MAv2 *this;
	MAv2 *this;
	MAv2 result;
	RuntimeProp *this;
	RuntimeProp *this;
}

void prop::RuntimeProp::StepNonSmashable() {
	MAm4 rotation;
	MAm4 ang_vel_cpm;
	MAm4 *this;
	MAm4 result;
	MAm4 *this;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	MAm4 result;
	MAv3 position;
	MAq orientation;
	MAv3 velocity;
	MAv3 ang_velocity;
	MAv3 *this;
	MAq *this;
	MAreal dummy;
	MAv3 *this;
	MAv3 *this;
}

void prop::RuntimeProp::EnterResidentArea() {
	CPropData *this;
	ICallbackReceiver *callback;
	MAreal dummy;
}

void prop::RuntimeProp::Draw(SDrawHelper &draw_helper) {
	MAm4 inst_to_world;
	ELodType lod;
	MAreal nearest_distance;
	CPropData *this;
	SDrawHelper *this;
	MAreal bounding_radius;
	MAreal draw_distance;
	ELodType &lod;
	MAreal &nearest_distance;
	MAm4 *this;
	SLitStaticInstance instance;
	uint128_t t2;
	uint128_t t1;
	unsigned int nContainerID;
	unsigned int nId;
}

void void ParticleEffectData::CreateParticleEffects<fuz::fixed_vector<ParticleEffectData::EffectRef, 2, ri::fuz_container_failure_policy> >(PI_MODEL_HANDLE model_handle, MAm4ref instance_to_world, uint32_t effect_property_mask, fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> &effects_out) {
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

void void ParticleEffectData::UpdateParticleEffects<fuz::fixed_vector<ParticleEffectData::EffectRef, 2, ri::fuz_container_failure_policy> >(fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> &effects, MAm4ref instance_to_world) {
	EffectRef *effect_ref;
	size_t index;
	MAm4 effect_to_world;
	MAm4 *this;
}

MAm4& MAm4::operator+=(MAm4ref rhs) {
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

void prop::RuntimeProp::SetDrawDistance(MAreal draw_distance) {}

void prop::RuntimeProp::Clear(bool call_callback) {
	RuntimeProp *runtime_prop;
	uint32_t issue_number;
	size_t size;
}

void prop::RuntimeProp::StepSmashable() {}

void prop::RuntimeProp::DeletePhysicsObject() {}

void prop::RuntimeProp::LeaveResidentArea() {
	RuntimeProp *this;
}

MAm4ref prop::RuntimeProp::GetPropToWorld() {}

MAv4 prop::RuntimeProp::GetVelocity() {
	MAreal dummy;
}

MAv4 prop::RuntimeProp::GetAngularVelocity() {
	MAreal dummy;
}

uint32_t unsigned int attractor::impl::GetSize<void>(uint32_t type) {}

void void ParticleEffectData::DeletedParticleEffects<fuz::fixed_vector<ParticleEffectData::EffectRef, 2, ri::fuz_container_failure_policy> >(fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> &effects) {
	EffectRef *effect_ref;
	size_t index;
}
