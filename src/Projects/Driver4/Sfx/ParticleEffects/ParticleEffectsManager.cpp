// STATUS: PORTED untested: 0x218ca8(PS2 hangs on random chain) 0x219100(PS2 crashed) 0x219278(PS2 crashed) 0x219528(PS2 hangs on random chain); fails (tester?): 0x218f60 (port crash in real CParticleEffectData::GetMaxNumParticles with garbage emitter count), 0x219840 (mock GetIssueNum return not sign-extended in 64-bit compare) | untested 0x218ca8/0x219100/0x219278/0x219528 asm-reviewed line by line 2026-12-12
// bucket: vecmath   PS2 file: Projects/Driver4/Sfx/ParticleEffects/ParticleEffectsManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/ParticleEffects/ParticleEffectsManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <new>
#include <math.h>

// 0x218ca8 CParticleEffectManager::~CParticleEffectManager
CParticleEffectManager::~CParticleEffectManager() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CParticleEffectData *from;
	// size_t size;
	// struct CParticleEffectData *to;
	this->Release();
	for (size_t i = 0; i != (size_t)m_EffectsData.m_size; i++) {
		m_EffectsData.m_array[i].~CParticleEffectData();
	}
	void_ri__chain__unlink_CParticleEffectInstance__ri__chain__impl__DefaultGroupId_(m_EffectsDrawChain);
	// PS2 vtable stores and the deleting-destructor `delete`: no PC equivalent
}

// 0x218d78 CParticleEffectManager::Step
void CParticleEffectManager::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// struct iterator_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ itor;
	// struct iterator_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ end_itor;
  CParticleEffectInstance *pCVar1;
  bool isAlive;
  uint32_t uVar3;
  CParticleEffectInstance *this_00;
  TEffectInstanceChain *EffectsDrawChain;
  
  if ((this->m_uiStepCounter & 1) == 0) {
    EffectsDrawChain = &this->m_EffectsDrawChain;
    this_00 = (CParticleEffectInstance *)(this->m_EffectsDrawChain).m_next;
    if (this_00 != (CParticleEffectInstance *)EffectsDrawChain) {
      do {
        pCVar1 = (CParticleEffectInstance *)this_00->m_next;
        isAlive = this_00->IsAlive();
        if (!isAlive) {
          this->RemoveParticleEffect(this_00);
        }
        this_00 = pCVar1;
      } while (pCVar1 != (CParticleEffectInstance *)EffectsDrawChain);
      this_00 = (CParticleEffectInstance *)(this->m_EffectsDrawChain).m_next;
    }
    for (; this_00 != (CParticleEffectInstance *)EffectsDrawChain; this_00 = (CParticleEffectInstance *)this_00->m_next) {
      this_00->Step();
    }
    this->m_bStepCalled = true;
    uVar3 = this->m_uiStepCounter;
  }
  else {
    uVar3 = this->m_uiStepCounter;
  }
  this->m_uiStepCounter = uVar3 + 1;
  return;
}

// 0x218e40 CParticleEffectManager::Draw
void CParticleEffectManager::Draw(MAm4ref m4Camera, struct CAutoPtr_IViewport_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct iterator_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ itor;
	// struct SDrawHelper DrawHelper;
	// ELodType eLod;
	// MAreal fNearestDist;
	// MAreal draw_distance;
	// ELodType &lod;
	// MAreal &nearest_distance;
  bool bVar1;
  MAv4 MVar2;
  CParticleEffectInstance *this_00;
  MAreal bounding_radius;
  float draw_distance;
  SDrawHelper DrawHelper;
  ELodType eLod;
  MAreal fNearestDist;
  float fStack_70;
  float fStack_6c;
  float fStack_68;
  float fStack_64;
  
  if (this->m_bStepCalled != false) {
    this_00 = (CParticleEffectInstance *)(this->m_EffectsDrawChain).m_next;
    new ((void *)(&DrawHelper)) SDrawHelper(m4Camera, piViewport);
    eLod = LT_NOSHADOW;
    fNearestDist = 0.0f;
    if (this_00 != (CParticleEffectInstance *)&this->m_EffectsDrawChain) {
      do {
        bounding_radius = ((CParticleEffectInstance *)(this_00))->CParticleEffectInstance::GetBoundingRadius();
        draw_distance = PARTICLE_ATTRACTOR_DRAW_DISTANCE;
        MVar2 = ((CParticleEffectInstance *)(this_00))->CParticleEffectInstance::GetPosition();
        fStack_70 = AP_F4(MVar2.m_Vector)[0];
        fStack_6c = AP_F4(MVar2.m_Vector)[1];
        fStack_68 = AP_F4(MVar2.m_Vector)[2];
        fStack_64 = AP_F4(MVar2.m_Vector)[3];
        if (draw_distance < 0.0f) {
          draw_distance = SDrawHelper::GetCutoffDistance(bounding_radius);
        }
        AP_F4(MVar2.m_Vector)[1] = fStack_6c - AP_F4(DrawHelper.m_camera_to_world.m_Matrix.col[3])[1];
        AP_F4(MVar2.m_Vector)[0] = fStack_70 - AP_F4(DrawHelper.m_camera_to_world.m_Matrix.col[3])[0];
        AP_F4(MVar2.m_Vector)[2] = fStack_68 - AP_F4(DrawHelper.m_camera_to_world.m_Matrix.col[3])[2];
        AP_F4(MVar2.m_Vector)[3] = fStack_64 - AP_F4(DrawHelper.m_camera_to_world.m_Matrix.col[3])[3];
        bVar1 = ((SDrawHelper *)(&DrawHelper))->SDrawHelper::IsInFrustumCamRel(MVar2, bounding_radius, draw_distance, eLod, fNearestDist);
        if (bVar1) {
          ((CParticleEffectInstance *)(this_00))->CParticleEffectInstance::Draw(piViewport);
        }
        this_00 = (CParticleEffectInstance *)this_00->m_next;
      } while (this_00 != (CParticleEffectInstance *)&this->m_EffectsDrawChain);
    }
  }
  return;
}

// 0x218f60 CParticleEffectManager::AddParticleEffect
struct PARTICLE_EFFECT_HANDLE CParticleEffectManager::AddParticleEffect(struct CParticleEffectData *pEffect, MAm4ref m4Transform) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32_t uiNumEffectsLeft;
	// uint32_t uiNumEmittersLeft;
	// uint32_t uiNumParticlesLeft;
	CParticleEffectGFXMemoryManager *gfxMemory = (CParticleEffectGFXMemoryManager *)_7hamster_g_aSingletons[0x7d];
	uint32_t uiNumEffectsLeft = gfxMemory->NumEffectsAvailable();
	uint32_t uiNumEmittersLeft = gfxMemory->NumEmittersAvailable();
	uint32_t uiNumParticlesLeft = gfxMemory->NumParticlesAvailable();
	// make room: drop continuous effects (PrioritiseEffect) until the new effect fits.
	// PS2: a failed first test jumps to the loop-head test, which runs the same test again (its getters
	// included) before the first PrioritiseEffect (asm 0x218fc8 -> 0x219000 -> 0x219040).
	if (!(uiNumEffectsLeft != 0 && !(uiNumEmittersLeft < pEffect->GetNumEmitters()) && !(uiNumParticlesLeft < pEffect->GetMaxNumParticles())))
	while (!(uiNumEffectsLeft != 0 && !(uiNumEmittersLeft < pEffect->GetNumEmitters()) && !(uiNumParticlesLeft < pEffect->GetMaxNumParticles()))) {
		if (!PrioritiseEffect(pEffect, m4Transform)) {
			PARTICLE_EFFECT_HANDLE none;
			none.m_pEffect = nullptr;
			none.m_uiEffectIssueNum = 0;
			return none;
		}
		gfxMemory = (CParticleEffectGFXMemoryManager *)_7hamster_g_aSingletons[0x7d];
		uiNumEffectsLeft = gfxMemory->NumEffectsAvailable();
		uiNumEmittersLeft = gfxMemory->NumEmittersAvailable();
		uiNumParticlesLeft = gfxMemory->NumParticlesAvailable();
	}
	gfxMemory->AllocateEffectMemory(m_EffectsDrawChain);
	// the new instance is appended at the back of the chain (m_prev)
	CParticleEffectInstance *instance = static_cast<CParticleEffectInstance *>(m_EffectsDrawChain.m_prev);
	PARTICLE_EFFECT_HANDLE hEffect;
	if (!instance->Initialise(pEffect, m4Transform)) {
		static_cast<CParticleEffectInstance *>(m_EffectsDrawChain.m_prev)->Release();
		gfxMemory->ReleaseEffectMemory(*static_cast<CParticleEffectInstance *>(m_EffectsDrawChain.m_prev));
		hEffect.m_pEffect = nullptr;
		hEffect.m_uiEffectIssueNum = 0;
		return hEffect;
	}
	instance = static_cast<CParticleEffectInstance *>(m_EffectsDrawChain.m_prev);
	hEffect.m_pEffect = instance;
	hEffect.m_uiEffectIssueNum = instance->GetIssueNum();
	return hEffect;
}

// 0x219100 CParticleEffectManager::PrioritiseEffect
bool CParticleEffectManager::PrioritiseEffect(struct CParticleEffectData *pEffect, MAm4ref m4Transform) {
	// locals in the PS2 build (incl. inlined callees):
	// struct iterator_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ itor;
	// struct iterator_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ delete_itor;
	// MAreal fDist;
	// bool bFoundContinuous;
	// MAreal result;
	// MAreal fNewEffectDist;
	MAm4 cameraMatrix = GameCamera::GetInstance()->GetCameraMatrix();
	float *cam = AP_F4(cameraMatrix.m_Matrix.col[3]);
	link_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ *end = &m_EffectsDrawChain;
	link_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ *itor = m_EffectsDrawChain.m_next;
	CParticleEffectInstance *delete_itor = static_cast<CParticleEffectInstance *>(m_EffectsDrawChain.m_next);
	MAreal fDist = 0.0f;
	bool bFoundContinuous = false;
	while (itor != end) {
		CParticleEffectInstance *instance = static_cast<CParticleEffectInstance *>(itor);
		if (instance->IsContinuous()) {
			bFoundContinuous = true;
			MAv4 position = instance->GetPosition();
			float *p = AP_F4(position.m_Vector);
			float dx = cam[0] - p[0];
			float dy = cam[1] - p[1];
			float dz = cam[2] - p[2];
			float dw = cam[3] - p[3];
			float sum = dx * dx + dy * dy;
			sum = sum + dz * dz;
			sum = sum + dw * dw;
			float result = sqrtf(sum);
			if (fDist < result) {
				fDist = result;
				delete_itor = instance;
			}
		}
		itor = itor->m_next;
	}
	if (!bFoundContinuous) {
		return false;
	}
	float *newPos = AP_F4(m4Transform.m_Matrix.col[3]);
	float dx = cam[0] - newPos[0];
	float dy = cam[1] - newPos[1];
	float dz = cam[2] - newPos[2];
	float dw = cam[3] - newPos[3];
	float sum = dx * dx + dy * dy;
	sum = sum + dz * dz;
	sum = sum + dw * dw;
	float fNewEffectDist = sqrtf(sum);
	if (!pEffect->IsContinuous() || fNewEffectDist < fDist) {
		if (delete_itor == nullptr) {
			return true;
		}
		delete_itor->Release();
		((CParticleEffectGFXMemoryManager *)(_7hamster_g_aSingletons[0x7d]))->ReleaseEffectMemory(*delete_itor);
		return true;
	}
	return false;
}

// 0x219278 CParticleEffectManager::RegisterData
void CParticleEffectManager::RegisterData(struct CFileChunker *pFileChunker, uint32 nChunk) {
	// locals in the PS2 build (incl. inlined callees):
	// uint *pData;
	// uint uiNumEffects;
	// uint uiCurEffect;
	// struct CParticleEffectData CurEffect;
	// uint uiNumEmitters;
	// struct SEmitterData *pEmitterData;
	// uint uiCurEmitter;
	// struct CEmitterData Emitter;
	// struct SParticleFrame *pFrame;
	// size_t index;
	uint32_t uiCurEffect = 0;
	uint *pData = (uint *)pFileChunker->GetChunkData(nChunk);
	uint uiNumEffects = *pData;
	// the chunk is a packed stream: SParticleEffect, then its SEmitterData entries, each followed by its SParticleFrame array
	char *cursor = (char *)(pData + 1);
	while (uiCurEffect < uiNumEffects) {
		SParticleEffect *effect = (SParticleEffect *)cursor;
		CParticleEffectData CurEffect(effect);
		uiCurEffect = uiCurEffect + 1;
		uint uiNumEmitters = (uint)effect->nEmitters;
		cursor = (char *)(effect + 1);
		for (uint uiCurEmitter = 0; uiCurEmitter < uiNumEmitters; uiCurEmitter++) {
			SEmitterData *pEmitterData = (SEmitterData *)cursor;
			CEmitterData Emitter(pEmitterData);
			CurEffect.AddEmitterData(Emitter);
			cursor = (char *)(pEmitterData + 1) + (size_t)pEmitterData->nFrames * sizeof(SParticleFrame);
		}
		new (&m_EffectsData.m_array[m_EffectsData.m_size]) CParticleEffectData(CurEffect);
		m_EffectsData.m_size = m_EffectsData.m_size + 1;
	}
}

// 0x2194e8 CParticleEffectManager::Initialise
struct CAutoPtr_CParticleEffectManager_int_ CParticleEffectManager::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
	// struct CParticleEffectManager *pToCopy;
	// struct CParticleEffectManager *from;
	// struct CParticleEffectManager *p;
  _7hamster_g_aSingletons[0x7d] =
       hamster__CreateObject(ESingletonType_ParticleEffectGFXMemoryManager);
  ((CParticleEffectGFXMemoryManager *)(_7hamster_g_aSingletons[0x7d]))->CParticleEffectGFXMemoryManager::Initialise();
  return CAutoPtr_CParticleEffectManager_int_{(decltype(CAutoPtr_CParticleEffectManager_int_::m_pPointer))(this)};
}

// 0x219528 CParticleEffectManager::Release
void CParticleEffectManager::Release() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
	// struct CParticleEffectData *to;
	// release every live effect instance
	while (!(m_EffectsDrawChain.m_next == &m_EffectsDrawChain && m_EffectsDrawChain.m_prev == m_EffectsDrawChain.m_next)) {
		CParticleEffectInstance *instance = static_cast<CParticleEffectInstance *>(m_EffectsDrawChain.m_next);
		instance->Release();
		((CParticleEffectGFXMemoryManager *)(_7hamster_g_aSingletons[0x7d]))->ReleaseEffectMemory(*static_cast<CParticleEffectInstance *>(m_EffectsDrawChain.m_next));
	}
	for (size_t i = 0; i != (size_t)m_EffectsData.m_size; i++) {
		m_EffectsData.m_array[i].~CParticleEffectData();
	}
	m_EffectsData.m_size = 0;
	void_hamster__DeleteSingletonObjectVar_CParticleEffectGFXMemoryManager_(ESingletonType_ParticleEffectGFXMemoryManager);
}

// 0x2195f8 CParticleEffectManager::GetEffectDrawChain
TEffectInstanceChain &CParticleEffectManager::GetEffectDrawChain() {
  return this->m_EffectsDrawChain;
}

// 0x219608 CParticleEffectManager::GetEffect
struct CParticleEffectData *CParticleEffectManager::GetEffect(Type ParticleId) {
	// locals in the PS2 build (incl. inlined callees):
	// uint uiNumEffects;
	// uint uiCurEffect;
	// size_t index;
	uint uiNumEffects = m_EffectsData.m_size;
	for (uint uiCurEffect = 0; uiCurEffect < uiNumEffects; ) {
		CParticleEffectData *effect = &m_EffectsData.m_array[uiCurEffect];
		Type id = (Type)effect->GetID();
		uiCurEffect = uiCurEffect + 1;
		if (ParticleId == id) {
			return effect;
		}
	}
	return (CParticleEffectData *)0;
}

// 0x219680 CParticleEffectManager::AddContinuousParticleEffect
struct PARTICLE_EFFECT_HANDLE CParticleEffectManager::AddContinuousParticleEffect(Type ParticleId, MAm4ref m4Transform) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CParticleEffectData *pEffect;
	// Type ParticleId;
	// uint uiNumEffects;
	// uint uiCurEffect;
	// size_t index;
	// GetEffect inlined (GetID stays a call)
	CParticleEffectData *pEffect = nullptr;
	uint uiNumEffects = m_EffectsData.m_size;
	for (uint uiCurEffect = 0; uiCurEffect < uiNumEffects; ) {
		CParticleEffectData *candidate = &m_EffectsData.m_array[uiCurEffect];
		Type id = (Type)candidate->GetID();
		uiCurEffect = uiCurEffect + 1;
		if (ParticleId == id) {
			pEffect = candidate;
			break;
		}
	}
	if (pEffect != nullptr && pEffect->IsContinuous()) {
		return AddParticleEffect(pEffect, m4Transform);
	}
	PARTICLE_EFFECT_HANDLE none;
	none.m_pEffect = nullptr;
	none.m_uiEffectIssueNum = 0;
	return none;
}

// 0x219760 CParticleEffectManager::AddOneShotParticleEffect
struct PARTICLE_EFFECT_HANDLE CParticleEffectManager::AddOneShotParticleEffect(Type ParticleId, MAm4ref m4Transform) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CParticleEffectData *pEffect;
	// Type ParticleId;
	// uint uiNumEffects;
	// uint uiCurEffect;
	// size_t index;
	// GetEffect inlined (GetID stays a call)
	CParticleEffectData *pEffect = nullptr;
	uint uiNumEffects = m_EffectsData.m_size;
	for (uint uiCurEffect = 0; uiCurEffect < uiNumEffects; ) {
		CParticleEffectData *candidate = &m_EffectsData.m_array[uiCurEffect];
		Type id = (Type)candidate->GetID();
		uiCurEffect = uiCurEffect + 1;
		if (ParticleId == id) {
			pEffect = candidate;
			break;
		}
	}
	if (pEffect != nullptr && !pEffect->IsContinuous()) {
		return AddParticleEffect(pEffect, m4Transform);
	}
	PARTICLE_EFFECT_HANDLE none;
	none.m_pEffect = nullptr;
	none.m_uiEffectIssueNum = 0;
	return none;
}

// 0x219840 CParticleEffectManager::EndParticleEffect
void CParticleEffectManager::EndParticleEffect(struct PARTICLE_EFFECT_HANDLE &hEffect) {
  bool bVar1;
  uint32_t issueNum;
  
  bVar1 = false;
  if (hEffect.m_pEffect != nullptr) {
    issueNum = ((CParticleEffectInstance *)(hEffect.m_pEffect))->GetIssueNum();
    bVar1 = false;
    if (hEffect.m_uiEffectIssueNum == issueNum) {
      bVar1 = true;
    }
  }
  if (bVar1) {
    ((CParticleEffectInstance *)(hEffect.m_pEffect))->KillEffect();
    hEffect.m_pEffect = nullptr;
  }
  return;
}

// 0x2198a0 CParticleEffectManager::RemoveParticleEffect
void CParticleEffectManager::RemoveParticleEffect(struct PARTICLE_EFFECT_HANDLE &hEffect) {
  bool bVar1;
  uint32_t issueNum;
  
  bVar1 = false;
  if (hEffect.m_pEffect != nullptr) {
    issueNum = ((CParticleEffectInstance *)(hEffect.m_pEffect))->GetIssueNum();
    bVar1 = false;
    if (hEffect.m_uiEffectIssueNum == issueNum) {
      bVar1 = true;
    }
  }
  if (bVar1) {
    this->RemoveParticleEffect(hEffect.m_pEffect);
    hEffect.m_pEffect = nullptr;
  }
  return;
}

// 0x219910 CParticleEffectManager::RemoveParticleEffect
void CParticleEffectManager::RemoveParticleEffect(struct CParticleEffectInstance *pInstance) {
  if (pInstance != (CParticleEffectInstance *)0x0) {
    ((CParticleEffectInstance *)(pInstance))->CParticleEffectInstance::Release();
    ((CParticleEffectGFXMemoryManager *)(_7hamster_g_aSingletons[0x7d]))->CParticleEffectGFXMemoryManager::ReleaseEffectMemory(*(pInstance));
  }
  return;
}

// 0x219950 CParticleEffectManager::UpdateParticleEffectTransform
bool CParticleEffectManager::UpdateParticleEffectTransform(struct PARTICLE_EFFECT_HANDLE &hEffect, MAm4ref m4Transform) {
  bool bVar1;
  uint32_t issueNum;
  
  if (hEffect.m_pEffect != nullptr) {
    issueNum = ((CParticleEffectInstance *)(hEffect.m_pEffect))->GetIssueNum();
    bVar1 = true;
    if (hEffect.m_uiEffectIssueNum == issueNum) goto LAB_00219988;
  }
  bVar1 = false;
LAB_00219988:
  if (bVar1) {
    ((CParticleEffectInstance *)(hEffect.m_pEffect))->SetTransform(m4Transform);
  }
  return bVar1;
}

// 0x2199b8 CParticleEffectManager::UnRegisterData
void CParticleEffectManager::UnRegisterData() {
	// locals in the PS2 build (incl. inlined callees):
	// uint uiCurEffect;
	// size_t index;
	// size_t size;
	// struct CParticleEffectData *to;
	uint uiCurEffect = 0;
	if (m_EffectsData.m_size != 0) {
		do {
			CParticleEffectData *effect = &m_EffectsData.m_array[uiCurEffect];
			uiCurEffect = uiCurEffect + 1;
			effect->ClearData();
		} while (uiCurEffect < m_EffectsData.m_size);
	}
	for (size_t i = 0; i != (size_t)m_EffectsData.m_size; i++) {
		m_EffectsData.m_array[i].~CParticleEffectData();
	}
	m_EffectsData.m_size = 0;
}
