// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_FRAGMENTS_TYPES_PHYSICAL_H
#define PROJECTS_DRIVER4_SIMULATION_FRAGMENTS_TYPES_PHYSICAL_H

struct IPostCollisionCallbackHandle : IInterface {
	IPostCollisionCallbackHandle& operator=();
	IPostCollisionCallbackHandle();
	IPostCollisionCallbackHandle();
	/* vtable[1] */ virtual IPostCollisionCallbackHandle(IPostCollisionCallbackHandle*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IPostCollisionCallBack,int> HandleObject();
	/* vtable[3] */ virtual sVehicleCallbackHandle* postCollisionCallbackHandleVehicleCallbackHandlePtr();
	/* vtable[4] */ virtual CAutoPtr<IVehicle,int> postCollisionCallbackHandleVehicleAutoPtr();
};

extern FragmentCBHandler g_post_collision_CB_handler;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type FragmentCBHandler::IPostCollisionCallBack virtual table[4];
extern __vtbl_ptr_type FragmentCBHandler virtual table[6];
extern __vtbl_ptr_type IInterface virtual table[3];

void void ParticleEffectData::CreateParticleEffects<fuz::fixed_vector<ParticleEffectData::EffectRef, 2, ri::fuz_container_failure_policy> >(PI_MODEL_HANDLE model_handle, MAm4ref instance_to_world, uint32_t effect_property_mask, TParticleEffects &effects_out);
void void ParticleEffectData::UpdateParticleEffects<fuz::fixed_vector<ParticleEffectData::EffectRef, 2, ri::fuz_container_failure_policy> >(TParticleEffects &effects, MAm4ref instance_to_world);
MAm4 maSimpleBlend(MAm4ref from, MAm4ref to, float fraction);
void fragment::Physical::~Physical(int __in_chrg);
uint32_t unsigned int attractor::impl::GetSize<void>(uint32_t type);
void FragmentCBHandler::~FragmentCBHandler(int __in_chrg);
void void ParticleEffectData::DeletedParticleEffects<fuz::fixed_vector<ParticleEffectData::EffectRef, 2, ri::fuz_container_failure_policy> >(TParticleEffects &effects);
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Fragments_Types_Physical.cppnNaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_FRAGMENTS_TYPES_PHYSICAL_H
