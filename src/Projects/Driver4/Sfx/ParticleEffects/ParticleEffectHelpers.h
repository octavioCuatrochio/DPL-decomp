// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Sfx/ParticleEffects/ParticleEffectHelpers.h
#include "dpl.h"
#include <string.h>

// effect_to_world = identity with translation column = instance_to_world * pos (VU0 vmulax/vmadd chain)
static void pe_make_effect_to_world(MAm4ref instance_to_world, const MAv4 &pos, MAm4 &out) {
	float m[4][4], p[4];
	memcpy(m, &instance_to_world.m_Matrix.col, sizeof(m));
	memcpy(p, &pos.m_Vector, sizeof(p));
	float e[4][4] = {{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 1.0f}};
	for (int k = 0; k < 4; ++k) {
		e[3][k] = m[0][k] * p[0] + m[1][k] * p[1] + m[2][k] * p[2] + m[3][k] * p[3];
	}
	memcpy(&out.m_Matrix.col, e, sizeof(e));
}

// 0x3b7bc8 ParticleEffectData::CreateParticleEffects<fuz::fixed_vector<ParticleEffectData::EffectRef, 2, ri::fuz_container_failure_policy> >
void ParticleEffectData__CreateParticleEffects_fuz__fixed_vector_ParticleEffectData__EffectRef__2__ri__fuz_container_failure_policy___(PI_MODEL_HANDLE model_handle, MAm4ref instance_to_world, uint32_t effect_property_mask, struct fixed_vector_ParticleEffectData__EffectRef_2_ri__fuz_container_failure_policy_ &effects_out) {
	struct const_iterator_var begin;
	struct const_iterator_var end;
	begin.m_iter = nullptr;
	end.m_iter = nullptr;
	if (!((AttractorManager *)_7hamster_g_aSingletons[0x30])->GetModelAttractors(model_handle, begin, end) || begin.m_iter == end.m_iter) {
		return;
	}
	struct attractor__Base *attractor = begin.m_iter;
	do {
		if ((attractor->m_flags >> 10) == 7) {
			struct SAttractorParticleEffect *pe = (struct SAttractorParticleEffect *)attractor;
			if ((pe->m_effect_flags & effect_property_mask) == effect_property_mask) {
				Type effect_id = (Type)(((uint32_t)pe->m_effect_uid_hi << 16) | pe->m_effect_uid_lo);
				CParticleEffectManager *mgr = (CParticleEffectManager *)_7hamster_g_aSingletons[0x7a];
				struct CParticleEffectData *effect_data = mgr->GetEffect(effect_id);
				if (effect_data != nullptr) {
					if (effects_out.m_size == 2) {
						return;
					}
					struct MAm4 effect_to_world;
					pe_make_effect_to_world(instance_to_world, attractor->GetPosition(), effect_to_world);
					struct PARTICLE_EFFECT_HANDLE h;
					if (effect_data->IsContinuous()) {
						h = ((CParticleEffectManager *)_7hamster_g_aSingletons[0x7a])->AddContinuousParticleEffect(effect_id, effect_to_world);
					} else {
						h = ((CParticleEffectManager *)_7hamster_g_aSingletons[0x7a])->AddOneShotParticleEffect(effect_id, effect_to_world);
					}
					if (h.m_pEffect != nullptr && h.m_uiEffectIssueNum == h.m_pEffect->GetIssueNum()) {
						struct EffectRef &ref = effects_out.m_array[effects_out.m_size];
						ref.m_attractor = pe;
						ref.m_handle = h;
						effects_out.m_size = effects_out.m_size + 1;
					}
				}
			}
		}
		uint32_t size = unsigned_int_attractor__impl__GetSize_void_((uint32_t)attractor->m_flags >> 10);
		attractor = (struct attractor__Base *)((uint8_t *)attractor + size);
	} while (attractor != end.m_iter);
}

// 0x3b7e40 ParticleEffectData::UpdateParticleEffects<fuz::fixed_vector<ParticleEffectData::EffectRef, 2, ri::fuz_container_failure_policy> >
void ParticleEffectData__UpdateParticleEffects_fuz__fixed_vector_ParticleEffectData__EffectRef__2__ri__fuz_container_failure_policy___(struct fixed_vector_ParticleEffectData__EffectRef_2_ri__fuz_container_failure_policy_ &effects, MAm4ref instance_to_world) {
	for (size_t index = 0; index != effects.m_size; ++index) {
		struct EffectRef *effect_ref = &effects.m_array[index];
		struct MAm4 effect_to_world;
		pe_make_effect_to_world(instance_to_world, ((struct attractor__Base *)effect_ref->m_attractor)->GetPosition(), effect_to_world);
		((CParticleEffectManager *)_7hamster_g_aSingletons[0x7a])->UpdateParticleEffectTransform(effect_ref->m_handle, effect_to_world);
	}
}

// 0x3b8028 ParticleEffectData::DeletedParticleEffects<fuz::fixed_vector<ParticleEffectData::EffectRef, 2, ri::fuz_container_failure_policy> >
void ParticleEffectData__DeletedParticleEffects_fuz__fixed_vector_ParticleEffectData__EffectRef__2__ri__fuz_container_failure_policy___(struct fixed_vector_ParticleEffectData__EffectRef_2_ri__fuz_container_failure_policy_ &effects) {
	for (size_t index = 0; index != effects.m_size; ++index) {
		((CParticleEffectManager *)_7hamster_g_aSingletons[0x7a])->RemoveParticleEffect(effects.m_array[index].m_handle);
	}
}
