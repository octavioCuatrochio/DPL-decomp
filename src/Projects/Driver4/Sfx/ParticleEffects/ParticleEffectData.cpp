// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Sfx/ParticleEffects/ParticleEffectData.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/ParticleEffects/ParticleEffectData.cpp
#include "dpl.h"

// 0x214d90 CParticleEffectData::CParticleEffectData
CParticleEffectData::CParticleEffectData(struct SParticleEffect *pEffectData) {
	m_pHeader = pEffectData;
	m_Emitters.m_size = 0;
}

// 0x214da0 CParticleEffectData::~CParticleEffectData
CParticleEffectData::~CParticleEffectData() {
	ClearData();
	// the inlined member destructor walks whatever size ClearData left (zero)
	uint32_t count = (uint32_t)m_Emitters.m_size;
	for (uint32_t i = 0; i != count; ++i) {
		m_Emitters.m_array[i].~CEmitterData();
	}
}

// 0x214e40 CParticleEffectData::GetHeader
struct SParticleEffect *CParticleEffectData::GetHeader() {
	return m_pHeader;
}

// 0x214e48 CParticleEffectData::IsContinuous
bool CParticleEffectData::IsContinuous() {
	return (m_pHeader->iEffectFlags & 1) != 0;
}

// 0x214e58 CParticleEffectData::IsMidPointStart
bool CParticleEffectData::IsMidPointStart() {
	return (m_pHeader->iEffectFlags & 2) != 0;
}

// 0x214e70 CParticleEffectData::ClearData
void CParticleEffectData::ClearData() {
	uint32_t count = (uint32_t)m_Emitters.m_size;
	for (uint32_t i = 0; i != count; ++i) {
		m_Emitters.m_array[i].~CEmitterData();
	}
	m_Emitters.m_size = 0;
}

// 0x214ee8 CParticleEffectData::AddEmitterData
void CParticleEffectData::AddEmitterData(struct CEmitterData &Emitter) {
	CEmitterData *dest = &m_Emitters.m_array[(uint32_t)m_Emitters.m_size];
	dest->m_pEmitterData = Emitter.m_pEmitterData;
	dest->m_uiMaxNumParticlesFromEmitter = Emitter.m_uiMaxNumParticlesFromEmitter;
	uint32_t numFrames = (uint32_t)Emitter.m_pFrames.m_size;
	dest->m_pFrames.m_size = numFrames;
	for (uint32_t i = 0; i != numFrames; ++i) {
		dest->m_pFrames.m_array[i] = Emitter.m_pFrames.m_array[i];
	}
	m_Emitters.m_size = (uint32_t)m_Emitters.m_size + 1;
}

// 0x214f60 CParticleEffectData::GetNumEmitters
unsigned int CParticleEffectData::GetNumEmitters() {
	return (unsigned int)m_Emitters.m_size;
}

// 0x214f68 CParticleEffectData::GetMaxNumParticles
uint32_t CParticleEffectData::GetMaxNumParticles() {
	uint32_t total = 0;
	for (uint32_t i = 0; i < (uint32_t)m_Emitters.m_size; ++i) {
		total += m_Emitters.m_array[i].GetMaxNumParticles();
	}
	return total;
}

// 0x214fd8 CParticleEffectData::GetEmitterData
struct CEmitterData *CParticleEffectData::GetEmitterData(uint uiEmitterNum) {
	return &m_Emitters.m_array[uiEmitterNum];
}

// 0x214ff0 CParticleEffectData::GetID
unsigned int CParticleEffectData::GetID() {
	return m_pHeader->nId;
}
