// STATUS: NOT STARTED

#include "NonPhysical.h"

typedef struct {
	MAreal a;
	MAreal b;
	MAreal c;
	MAint nroots;
	float roots[2];
	MAreal pad1;
	MAreal pad2;
} MAquadratic;

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

bool fragment::NonPhysical::Create(SCreateNonPhysical &create_parameters) {
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
}

void fragment::NonPhysical::Draw(SDrawHelper &draw_helper, float step_fraction) {
	MAm4 rotation;
	float lengthSq;
	MAm4 extrap_instance_to_world;
	ELodType lod;
	MAreal dist;
	NonPhysical *this;
	MAq quat;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	MAreal halfTheta;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
	MAm4 *this;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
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

StepResult fragment::NonPhysical::Step(bool &fragment_was_bounced) {
	NonPhysical *this;
	NonPhysical *this;
	NonPhysical *this;
}

void fragment::NonPhysical::CalculateBounce() {
	PHLineCollisionParameters in;
	PHLineCollisionResult out;
	float ny;
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
	MAv3 x;
	float coeff;
	MAquadratic quad_t;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAv3 dummy;
	MAreal result;
	MAreal b;
	MAreal c;
	float time;
	NonPhysical *this;
}

void fragment::NonPhysical::Update() {
	NonPhysical *this;
	MAq quat;
	MAm4 rotation;
	uint128_t t1;
	uint128_t t2;
	MAreal halfTheta;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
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

void MAm4::initFromQandV3(MAq &q, MAv3 v) {
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

MAint maSolveQuad(MAquadratic *eqn) {
	MAreal discriminant;
	MAquadratic *quad_t;
	MAquadratic *quad_t;
	MAquadratic *quad_t;
	MAquadratic *quad_t;
	MAquadratic *quad_t;
	MAquadratic *quad_t;
	MAquadratic *quad_t;
	MAquadratic *quad_t;
	MAquadratic *quad_t;
	MAquadratic *quad_t;
	MAquadratic *quad_t;
	MAquadratic *quad_t;
	MAquadratic *quad_t;
}

void fragment::NonPhysical::Delete() {}

float fragment::NonPhysical::CalculateStepFraction(uint32_t step_count, float step_fraction) {
	float steps;
}

uint32_t unsigned int attractor::impl::GetSize<void>(uint32_t type) {}

void void ParticleEffectData::DeletedParticleEffects<fuz::fixed_vector<ParticleEffectData::EffectRef, 2, ri::fuz_container_failure_policy> >(TParticleEffects &effects) {
	EffectRef *effect_ref;
	size_t index;
}
