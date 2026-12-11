// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Sfx/ParticleEffects/ParticleEffectData.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/ParticleEffects/ParticleEffectData.h
#include "dpl.h"

// 0x3b1410 CParticleEffectData::CParticleEffectData
CParticleEffectData::CParticleEffectData(struct CParticleEffectData &_ctor_arg) {
	m_pHeader = _ctor_arg.m_pHeader;
	uint32_t numEmitters = (uint32_t)_ctor_arg.m_Emitters.m_size;
	m_Emitters.m_size = numEmitters;
	for (uint32_t i = 0; i != numEmitters; ++i) {
		CEmitterData &dest = m_Emitters.m_array[i];
		CEmitterData &src = _ctor_arg.m_Emitters.m_array[i];
		dest.m_pEmitterData = src.m_pEmitterData;
		dest.m_uiMaxNumParticlesFromEmitter = src.m_uiMaxNumParticlesFromEmitter;
		uint32_t numFrames = (uint32_t)src.m_pFrames.m_size;
		dest.m_pFrames.m_size = numFrames;
		for (uint32_t j = 0; j != numFrames; ++j) {
			dest.m_pFrames.m_array[j] = src.m_pFrames.m_array[j];
		}
	}
}
