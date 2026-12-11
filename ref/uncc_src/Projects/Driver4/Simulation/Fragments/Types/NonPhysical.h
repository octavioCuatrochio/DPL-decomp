// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_FRAGMENTS_TYPES_NONPHYSICAL_H
#define PROJECTS_DRIVER4_SIMULATION_FRAGMENTS_TYPES_NONPHYSICAL_H

typedef fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> TParticleEffects;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void void ParticleEffectData::CreateParticleEffects<fuz::fixed_vector<ParticleEffectData::EffectRef, 2, ri::fuz_container_failure_policy> >(PI_MODEL_HANDLE model_handle, MAm4ref instance_to_world, uint32_t effect_property_mask, TParticleEffects &effects_out);
void void ParticleEffectData::UpdateParticleEffects<fuz::fixed_vector<ParticleEffectData::EffectRef, 2, ri::fuz_container_failure_policy> >(TParticleEffects &effects, MAm4ref instance_to_world);
MAint maSolveQuad(MAquadratic *eqn);
uint32_t unsigned int attractor::impl::GetSize<void>(uint32_t type);
void void ParticleEffectData::DeletedParticleEffects<fuz::fixed_vector<ParticleEffectData::EffectRef, 2, ri::fuz_container_failure_policy> >(TParticleEffects &effects);

#endif // PROJECTS_DRIVER4_SIMULATION_FRAGMENTS_TYPES_NONPHYSICAL_H
