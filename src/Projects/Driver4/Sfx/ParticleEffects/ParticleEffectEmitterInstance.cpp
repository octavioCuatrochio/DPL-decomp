// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Sfx/ParticleEffects/ParticleEffectEmitterInstance.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/ParticleEffects/ParticleEffectEmitterInstance.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <cstring>

// PS2 cvt.w.s: truncate toward zero, saturating
static inline int ps2CvtWS(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int)0x80000000;
	return (int)f;
}

// VU0 matrix * vector: ((c0*x + c1*y) + c2*z) + c3*w, per lane
static inline void emitterMulMV(float out[4], const MAm4 &m, const float v[4]) {
	const float *c0 = AP_F4(m.m_Matrix.col[0]);
	const float *c1 = AP_F4(m.m_Matrix.col[1]);
	const float *c2 = AP_F4(m.m_Matrix.col[2]);
	const float *c3 = AP_F4(m.m_Matrix.col[3]);
	float r[4];
	for (int l = 0; l < 4; l++) r[l] = ((c0[l] * v[0] + c1[l] * v[1]) + c2[l] * v[2]) + c3[l] * v[3];
	memcpy(out, r, 16);
}

// base + var * (2 * maRand() - 1)
static inline float emitterVary(float base, float var) {
	float r = maRand();
	return base + var * ((r + r) - 1.0f);
}

// transform a point relative to (0,0,0,1) and add it back
static inline void emitterTransformPoint(float out[3], const MAm4 &m, float x, float y, float z) {
	float v[4] = {x - 0.0f, y - 0.0f, z - 0.0f, 1.0f - 1.0f};
	float t[4];
	emitterMulMV(t, m, v);
	out[0] = 0.0f + t[0];
	out[1] = 0.0f + t[1];
	out[2] = 0.0f + t[2];
}

// 0x215378 CEmitterInstance::Initialise
bool CEmitterInstance::Initialise(struct CEmitterData *pData, MAm4ref m4Transform, bool bMidPointStart) {
	// locals in the PS2 build (incl. inlined callees):
	// struct link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *elem;
	// Hand-written from the asm (0x215378)
	this->m_pEmitterData = pData;
	this->m_RawEmitterDataCopy = *pData->GetData();
	uint32_t uiNumParticles = this->m_pEmitterData->GetMaxNumParticles();
	if (!((CParticleEffectGFXMemoryManager *)_7hamster_g_aSingletons[0x7d])->AllocateParticleGroupBlocks(uiNumParticles, &this->m_MemBlockChain)) return false;
	link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *first = this->m_MemBlockChain.m_next;
	this->m_ParticleItor.m_BlockEnd.m_elem = (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)&this->m_MemBlockChain;
	this->m_ParticleItor.m_BlockItor.m_elem = first;
	this->m_bAlive = true;
	this->m_ParticleItor.m_BlockStart.m_elem = first;
	this->m_ParticleItor.m_uiCurrentParticleIndex = 0;
	this->m_bActive = true;
	this->m_m4Transform = m4Transform;
	this->UpdateEmitterParticleCreationPos(this->m_m4Transform);
	return true;
}

// 0x215500 CEmitterInstance::Step
void CEmitterInstance::Step(uint32_t uiStepCounter) {
	// locals in the PS2 build (incl. inlined callees):
	// float fNumParticlesToCreate;
	// float fCurTime;
	// struct SParticle Particle;
	// struct SUpdateParticle UpdateParticles;
	// Hand-written from the asm (0x215500)
	if (!this->m_bAlive) return;
	if (!this->m_bActive) {
		if (uiStepCounter == this->m_uiDeathClock) this->m_bAlive = false;
	} else {
		this->StepEmitterFrames((float)uiStepCounter, &this->m_RawEmitterDataCopy);
		if ((this->m_RawEmitterDataCopy.nFlags & 2) == 0 && !(uiStepCounter < (uint32_t)ps2CvtWS(this->m_RawEmitterDataCopy.fEmitterLifeTime))) {
			this->Deactivate(uiStepCounter);
			return;
		}
		float r = this->GetRandomVariationZeroToOne();
		this->m_fNumParticlesToCreate = this->m_fNumParticlesToCreate + (this->m_RawEmitterDataCopy.fEmissionRate + this->m_RawEmitterDataCopy.fEmissionRateVar * r) * 0.016666668f;
		while ((float)this->m_uiNumParticlesCreated < this->m_fNumParticlesToCreate) {
			MAv4 effectPos;
			effectPos.m_Vector = this->m_m4Transform.m_Matrix.col[3];
			SParticle Particle = this->CreateParticle((float)uiStepCounter, effectPos, &this->m_RawEmitterDataCopy);
			SUpdateParticle UpdateParticles;
			UpdateParticles.hParticleGroup.handle_m = 0xcccccccc;
			SParticleGroupHeader *block = (SParticleGroupHeader *)this->m_ParticleItor.m_BlockItor.m_elem;
			UpdateParticles.hParticleGroup = block->m_hParticleModel;
			UpdateParticles.nFirstParticle = (int)this->m_ParticleItor.m_uiCurrentParticleIndex;
			UpdateParticles.nNumParticles = 1;
			UpdateParticles.pParticles = &Particle;
			((CParticleEffectGFXMemoryManager *)_7hamster_g_aSingletons[0x7d])->GetModelContainer().m_pPointer->UpdateParticles(&UpdateParticles);
			uint32_t index = this->m_ParticleItor.m_uiCurrentParticleIndex + 1;
			SParticleGroupHeader *current = (SParticleGroupHeader *)this->m_ParticleItor.m_BlockItor.m_elem;
			this->m_ParticleItor.m_uiCurrentParticleIndex = index;
			if (index == current->m_uiNumParticles) {
				this->m_ParticleItor.m_uiCurrentParticleIndex = 0;
				link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *next = current->m_next;
				this->m_ParticleItor.m_BlockItor.m_elem = next;
				if (next == this->m_ParticleItor.m_BlockEnd.m_elem) this->m_ParticleItor.m_BlockItor.m_elem = this->m_ParticleItor.m_BlockStart.m_elem;
			}
			this->m_uiNumParticlesCreated = this->m_uiNumParticlesCreated + 1;
		}
	}
	if (!this->m_bStepCalled) this->m_bStepCalled = true;
}

// 0x215780 CEmitterInstance::Draw
void CEmitterInstance::Draw(struct CAutoPtr_IViewport_int_ piViewport, uint32_t uiStepCounter) {
	// locals in the PS2 build (incl. inlined callees):
	// float fCurTime;
	// float fFinalTime;
	// struct SParticleGroupInstance ParticleGroupInstance;
	// struct const_iterator_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ CurBlock;
	// uint id;
	// Hand-written from the asm (0x215780)
	if (!this->m_bStepCalled) return;
	if (this->m_fAlphaMultiplier == 0.0f) return;
	float fStep = (float)uiStepCounter;
	float currentTime = LinearInterpolate(fStep, fStep, ((CGameTime *)_7hamster_g_aSingletons[0x25])->m_fStepFraction);
	link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *end = this->m_ParticleItor.m_BlockEnd.m_elem;
	link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *block = this->m_ParticleItor.m_BlockStart.m_elem;
	SParticleGroupInstance ParticleGroupInstance;
	ParticleGroupInstance.hParticleGroup.handle_m = 0xcccccccc;
	ParticleGroupInstance.hMaterial.handle_m = 0xffffffff;
	ParticleGroupInstance.alpha = 1.0f;
	ParticleGroupInstance.whichSubstance = 0;
	for (; block != end; block = block->m_next) {
		ParticleGroupInstance.currentTime = currentTime;
		ParticleGroupInstance.hParticleGroup = ((SParticleGroupHeader *)block)->m_hParticleModel;
		SEmitterData *data = this->m_pEmitterData->GetData();
		ParticleGroupInstance.hMaterial.handle_m = (uint32)data->nMaterialID | 0x220000;
		ParticleGroupInstance.alpha = this->m_fAlphaMultiplier;
		((CPS2Viewport *)piViewport.m_pPointer)->AddParticleGroupInstance(&ParticleGroupInstance);
	}
}

// 0x2158b8 CEmitterInstance::CreateParticle
struct SParticle CEmitterInstance::CreateParticle(float fTimeInTicks, MAv4ref v4EffectPos, struct SEmitterData *pEmitterDataCopy) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SParticle Particle;
	// struct MAv4 v4ParticlePos;
	// float fLifeTimeInTicks;
	// struct MAv4 v4MoodColourModifier;
	// float fStartColourR;
	// float fStartColourG;
	// float fStartColourB;
	// float fEndColourR;
	// float fEndColourG;
	// float fEndColourB;
	// float fPitchRad;
	// float fYawRad;
	// struct MAv4 v4StartDirection;
	// struct MAv4 v4EndDirection;
	// float fLifespan;
	// float fZ;
	// float fX;
	// MAreal x;
	// int128_t vec1;
	// float result;
	// MAreal z;
	// uint128_t t2;
	// uint128_t t1;
	// MAreal y;
	// Hand-written from the asm (0x2158b8)
	SEmitterData *d = pEmitterDataCopy;
	SParticle Particle;
	Particle.initialPosition = this->GetParticlePosition(v4EffectPos);
	Particle.startingLife = fTimeInTicks;
	Particle.endingLife = fTimeInTicks + emitterVary(d->fParticleLifetime, d->fParticleLifetimeVar);
	MAv4 mood = ((CLifeEnvironment *)_7hamster_g_aSingletons[0xaf])->GetParticleColour();
	const float *mc = AP_F4(mood.m_Vector);
	float *sc = AP_F4(Particle.startingColour.m_Vector);
	float *ec = AP_F4(Particle.endingColour.m_Vector);
	const float startBase[3] = {d->fParticleStartColourR, d->fParticleStartColourG, d->fParticleStartColourB};
	const float startVar[3] = {d->fParticleStartColourRVar, d->fParticleStartColourGVar, d->fParticleStartColourBVar};
	for (int c = 0; c < 3; c++) {
		float v = emitterVary(startBase[c], startVar[c]);
		if ((d->nFlags & 1) != 0) v = (v * mc[c]) * mc[3];
		if (v < 0.0f) v = 0.0f;
		if (1.0f < v) v = 1.0f;
		sc[c] = v;
	}
	sc[3] = emitterVary(d->fParticleStartColourA, d->fParticleStartColourAVar);
	const float endBase[3] = {d->fParticleEndColourR, d->fParticleEndColourG, d->fParticleEndColourB};
	const float endVar[3] = {d->fParticleEndColourRVar, d->fParticleEndColourGVar, d->fParticleEndColourBVar};
	for (int c = 0; c < 3; c++) {
		float v = emitterVary(endBase[c], endVar[c]);
		if ((d->nFlags & 1) != 0) v = (v * mc[c]) * mc[3];
		if (c < 2) {   // the blue channel is not clamped on the PS2
			if (v < 0.0f) v = 0.0f;
			if (1.0f < v) v = 1.0f;
		}
		ec[c] = v;
	}
	ec[3] = emitterVary(d->fParticleEndColourA, d->fParticleEndColourAVar);
	float *sz = AP_F4(Particle.startingEndingSize.m_Vector);
	sz[0] = emitterVary(d->fParticleStartSizeX, d->fParticleStartSizeXVar);
	sz[1] = emitterVary(d->fParticleStartSizeY, d->fParticleStartSizeYVar);
	sz[2] = emitterVary(d->fParticleEndSizeX, d->fParticleEndSizeXVar);
	sz[3] = emitterVary(d->fParticleEndSizeY, d->fParticleEndSizeYVar);
	float pitch = emitterVary(d->fParticlePitch, d->fParticlePitchVariation);
	float yaw = emitterVary(d->fParticleYaw, d->fParticleYawVariation);
	float sinYaw = vu0_sin(yaw);
	float cosPitch = vu0_cos(pitch);
	float dx = -sinYaw * cosPitch;
	float sinPitch = vu0_sin(pitch);
	float cosPitch2 = vu0_cos(pitch);
	float cosYaw = vu0_cos(yaw);
	float dir[4] = {dx, sinPitch, cosPitch2 * cosYaw, 0.0f};
	float v[4];
	emitterMulMV(v, this->m_m4Transform, dir);
	v[0] = v[0] * emitterVary(d->fParticleStartSpeed, d->fParticleStartSpeedVar);
	v[1] = v[1] * emitterVary(d->fParticleStartSpeed, d->fParticleStartSpeedVar);
	float e[4];
	emitterMulMV(e, this->m_m4Transform, dir);
	v[2] = v[2] * emitterVary(d->fParticleStartSpeed, d->fParticleStartSpeedVar);
	AP_SET4(Particle.initialVelocity.m_Vector, v[0], v[1], v[2], 0.0f);
	e[0] = e[0] * emitterVary(d->fParticleEndSpeed, d->fParticleEndSpeedVar);
	e[1] = e[1] * emitterVary(d->fParticleEndSpeed, d->fParticleEndSpeedVar);
	e[2] = e[2] * emitterVary(d->fParticleEndSpeed, d->fParticleEndSpeedVar);
	float life = Particle.endingLife - Particle.startingLife;   // PS2 FPU: x/0 gives +-max
	float *acc = AP_F4(Particle.initialAcceleration.m_Vector);
	acc[0] = (e[0] - v[0]) / life + d->fParticleAccelerationX;
	acc[1] = (e[1] - v[1]) / life + d->fParticleAccelerationY;
	acc[3] = 0.0f;
	acc[2] = (e[2] - v[2]) / life + d->fParticleAccelerationZ;
	return Particle;
}

// 0x215f40 CEmitterInstance::UpdateEmitterParticleCreationPos
void CEmitterInstance::UpdateEmitterParticleCreationPos(MAm4ref m4Transform) {
	// Hand-written from the asm (0x215f40)
	SEmitterData *copy = &this->m_RawEmitterDataCopy;
	if ((int)copy->eEmitterType == 1) {
		SEmitterData *data = this->m_pEmitterData->GetData();
		float p1[3], p2[3];
		emitterTransformPoint(p2, m4Transform, data->fEmitterPosX2, data->fEmitterPosY2, data->fEmitterPosZ2);
		emitterTransformPoint(p1, m4Transform, data->fEmitterPosX1, data->fEmitterPosY1, data->fEmitterPosZ1);
		copy->fEmitterPosZ2 = p2[2];
		copy->fEmitterPosX1 = p1[0];
		copy->fEmitterPosY1 = p1[1];
		copy->fEmitterPosZ1 = p1[2];
		copy->fEmitterPosX2 = p2[0];
		copy->fEmitterPosY2 = p2[1];
	} else if ((int)copy->eEmitterType == 3) {
		SEmitterData *data = this->m_pEmitterData->GetData();
		float p1[3], p2[3], p3[3], p4[3];
		emitterTransformPoint(p1, m4Transform, data->fEmitterPosX1, data->fEmitterPosY1, data->fEmitterPosZ1);
		emitterTransformPoint(p2, m4Transform, data->fEmitterPosX2, data->fEmitterPosY2, data->fEmitterPosZ2);
		emitterTransformPoint(p3, m4Transform, data->fEmitterPosX3, data->fEmitterPosY3, data->fEmitterPosZ3);
		emitterTransformPoint(p4, m4Transform, data->fEmitterPosX4, data->fEmitterPosY4, data->fEmitterPosZ4);
		copy->fEmitterPosX1 = p1[0];
		copy->fEmitterPosY1 = p1[1];
		copy->fEmitterPosZ1 = p1[2];
		copy->fEmitterPosX2 = p2[0];
		copy->fEmitterPosY2 = p2[1];
		copy->fEmitterPosZ2 = p2[2];
		copy->fEmitterPosX3 = p3[0];
		copy->fEmitterPosY3 = p3[1];
		copy->fEmitterPosZ3 = p3[2];
		copy->fEmitterPosX4 = p4[0];
		copy->fEmitterPosY4 = p4[1];
		copy->fEmitterPosZ4 = p4[2];
	}
}

// 0x216260 CEmitterInstance::GetParticlePosition
struct MAv4 CEmitterInstance::GetParticlePosition(MAv4ref v4EffectPos) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal x;
	// MAreal y;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal s;
	// MAreal dummy;
	// struct MAv4 v4Positions[4];
	// float fHighestX;
	// float fHighestY;
	// float fHighestZ;
	// float fLowestX;
	// float fLowestY;
	// float fLowestZ;
	// float fFinalX;
	// float fFinalY;
	// float fFinalZ;
	// Hand-written from the asm (0x216260)
	const SEmitterData &c = this->m_RawEmitterDataCopy;
	const float *pos = AP_F4(v4EffectPos.m_Vector);
	float offset[4];
	int type = (int)c.eEmitterType;
	if (type == 1) {
		float d[4] = {c.fEmitterPosX1 - c.fEmitterPosX2, c.fEmitterPosY1 - c.fEmitterPosY2, c.fEmitterPosZ1 - c.fEmitterPosZ2, 1.0f - 1.0f};
		float r = maRand();
		for (int l = 0; l < 4; l++) offset[l] = d[l] * r;
	} else if (type == 0) {
		AP_SET4(offset, c.fEmitterPosX1, c.fEmitterPosY1, c.fEmitterPosZ1, 0.0f);
	} else if (type == 2) {
		float r1 = maRand();
		float a = (r1 + r1) - 1.0f;
		float r2 = maRand();
		float b = (r2 + r2) - 1.0f;
		float radius = c.fEmitterRadius;
		float o[4] = {a * radius, 0.0f * radius, b * radius, 0.0f * radius};
		float centre[4] = {c.fEmitterPosX1, c.fEmitterPosY1, c.fEmitterPosZ1, 0.0f};
		for (int l = 0; l < 4; l++) offset[l] = centre[l] + o[l];
	} else if (type == 3) {
		const float corners[4][3] = {
			{c.fEmitterPosX1, c.fEmitterPosY1, c.fEmitterPosZ1},
			{c.fEmitterPosX2, c.fEmitterPosY2, c.fEmitterPosZ2},
			{c.fEmitterPosX3, c.fEmitterPosY3, c.fEmitterPosZ3},
			{c.fEmitterPosX4, c.fEmitterPosY4, c.fEmitterPosZ4},
		};
		float maxX = 0.0f, maxY = 0.0f, maxZ = 0.0f, minX = 10000.0f, minY = 10000.0f, minZ = 10000.0f;
		for (int i = 0; i < 4; i++) {
			float x = corners[i][0], y = corners[i][1], z = corners[i][2];
			if (maxX < x) maxX = x;
			if (maxY < y) maxY = y;
			if (maxZ < z) maxZ = z;
			if (x < minX) minX = x;
			if (y < minY) minY = y;
			if (z < minZ) minZ = z;
		}
		float dx = (maxX - minX) * maRand();
		float dy = (maxY - minY) * maRand();
		float dz = (maxZ - minZ) * maRand();
		AP_SET4(offset, dx, dy, dz, 0.0f);
	} else {
		return v4EffectPos;
	}
	MAv4 result;
	AP_SET4(result.m_Vector, pos[0] + offset[0], pos[1] + offset[1], pos[2] + offset[2], pos[3] + offset[3]);
	return result;
}

// 0x216700 CEmitterInstance::CEmitterInstance
CEmitterInstance::CEmitterInstance() {
                    /* end of inlined section */
  (this->m_MemBlockChain).m_next =
       (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)&this->m_MemBlockChain;
  this->m_fAlphaMultiplier = 1.0f;
  this->m_prev = (link_CEmitterInstance_ri__chain__impl__DefaultGroupId_ *)this;
  this->m_next = (link_CEmitterInstance_ri__chain__impl__DefaultGroupId_ *)this;
  (this->m_MemBlockChain).m_prev =
       (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)&this->m_MemBlockChain;
  this->m_fTime = 0.0f;
  this->m_fPrevTime = 0.0f;
  this->m_fNumParticlesToCreate = 0.0f;
  this->m_uiNumParticlesCreated = 0;
  this->m_bActive = false;
  this->m_bAlive = false;
  this->m_uiDeathClock = 0;
  this->m_uiActiveKeyFrame = 0;
  this->m_bStepCalled = false;
}

// 0x216750 CEmitterInstance::~CEmitterInstance
CEmitterInstance::~CEmitterInstance() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
  this->Release();
  void_ri__chain__unlink_SParticleGroupHeader__ri__chain__impl__DefaultGroupId_(*((link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)&this->m_MemBlockChain));
  void_ri__chain__unlink_CEmitterInstance__ri__chain__impl__DefaultGroupId_(*((link_CEmitterInstance_ri__chain__impl__DefaultGroupId_ *)this));
  return;
}

// 0x2167a8 CEmitterInstance::Release
void CEmitterInstance::Release() {
  ((CParticleEffectGFXMemoryManager *)(_7hamster_g_aSingletons[0x7d]))->CParticleEffectGFXMemoryManager::ReleaseParticleGroupBlocks(this->m_MemBlockChain);
  return;
}

// 0x2167d0 CEmitterInstance::GetRandomVariationZeroToOne
float CEmitterInstance::GetRandomVariationZeroToOne() {
  MAreal maRand2;
  
  maRand2 = maRand();
  return maRand2;
}

// 0x216800 CEmitterInstance::StepEmitterFrames
void CEmitterInstance::StepEmitterFrames(float fCurTime, struct SEmitterData *pEmitterDataCopy) {
	// locals in the PS2 build (incl. inlined callees):
	// uint uiNumFrames;
	// uint uiCurFrame;
	// struct SParticleFrame *pFrame;
	// float *pProperty;
  uint32_t numFrames;
  SParticleFrame *pFrame;
  uint32_t uVar3;
  uint uiFrameNum;
  
  numFrames = ((CEmitterData *)(this->m_pEmitterData))->GetNumFrames();
  uiFrameNum = this->m_uiActiveKeyFrame;
  while ((uiFrameNum < numFrames && (pFrame = ((CEmitterData *)(this->m_pEmitterData))->GetFrame(uiFrameNum), pFrame->fTimeIndex <= fCurTime))) {
    if (pFrame->eActionType == ChangeProperty) {
      (&pEmitterDataCopy->nFrames)[pFrame->ePropertyType] = BITCAST(int,pFrame->fNewVal);
      uVar3 = this->m_uiActiveKeyFrame;
    }
    else {
      uVar3 = this->m_uiActiveKeyFrame;
    }
    uiFrameNum = uiFrameNum + 1;
    this->m_uiActiveKeyFrame = uVar3 + 1;
  }
  return;
}

// 0x2168c8 CEmitterInstance::IsAlive
bool CEmitterInstance::IsAlive() {
  return this->m_bAlive;
}

// 0x2168d0 CEmitterInstance::Deactivate
void CEmitterInstance::Deactivate(uint32_t uiStepCounter) {
	// locals in the PS2 build (incl. inlined callees):
	// float fLifeTime;
  float fVar1;
  float fVar2;
  
  fVar1 = (this->m_RawEmitterDataCopy).fParticleLifetimeVar;
  fVar2 = (this->m_RawEmitterDataCopy).fParticleLifetime;
  this->m_bActive = false;
  this->m_uiDeathClock = uiStepCounter + (int)(fVar2 + fVar1);
  return;
}

// 0x2168f8 CEmitterInstance::GetEmissionRate
float CEmitterInstance::GetEmissionRate() {
  return (this->m_RawEmitterDataCopy).fEmissionRate;
}

// 0x216900 CEmitterInstance::GetParticleLifetime
float CEmitterInstance::GetParticleLifetime() {
  return (this->m_RawEmitterDataCopy).fParticleLifetime;
}

// 0x216908 CEmitterInstance::GetParticleLifetimeVar
float CEmitterInstance::GetParticleLifetimeVar() {
  return (this->m_RawEmitterDataCopy).fParticleLifetimeVar;
}

// 0x216910 CEmitterInstance::SetAlphaMultiplier
void CEmitterInstance::SetAlphaMultiplier(float fAlpha) {
  SEmitterData *data;
  
  data = ((CEmitterData *)(this->m_pEmitterData))->GetData();
  if ((data->nFlags & 2U) != 0) {
    this->m_fAlphaMultiplier = fAlpha;
  }
  return;
}

// 0x216958 CEmitterInstance::SetTransform
void CEmitterInstance::SetTransform(MAm4ref m4Transform) {
  float fVar1;
  float fVar2;
  float fVar3;
  
  fVar1 = AP_F4((m4Transform.m_Matrix).col[0])[1];
  fVar2 = AP_F4((m4Transform.m_Matrix).col[0])[2];
  fVar3 = AP_F4((m4Transform.m_Matrix).col[0])[3];
  AP_F4((this->m_m4Transform).m_Matrix.col[0])[0] = AP_F4((m4Transform.m_Matrix).col[0])[0];
  AP_F4((this->m_m4Transform).m_Matrix.col[0])[1] = fVar1;
  AP_F4((this->m_m4Transform).m_Matrix.col[0])[2] = fVar2;
  AP_F4((this->m_m4Transform).m_Matrix.col[0])[3] = fVar3;
  fVar1 = AP_F4((m4Transform.m_Matrix).col[1])[1];
  fVar2 = AP_F4((m4Transform.m_Matrix).col[1])[2];
  fVar3 = AP_F4((m4Transform.m_Matrix).col[1])[3];
  AP_F4((this->m_m4Transform).m_Matrix.col[1])[0] = AP_F4((m4Transform.m_Matrix).col[1])[0];
  AP_F4((this->m_m4Transform).m_Matrix.col[1])[1] = fVar1;
  AP_F4((this->m_m4Transform).m_Matrix.col[1])[2] = fVar2;
  AP_F4((this->m_m4Transform).m_Matrix.col[1])[3] = fVar3;
  fVar1 = AP_F4((m4Transform.m_Matrix).col[2])[1];
  fVar2 = AP_F4((m4Transform.m_Matrix).col[2])[2];
  fVar3 = AP_F4((m4Transform.m_Matrix).col[2])[3];
  AP_F4((this->m_m4Transform).m_Matrix.col[2])[0] = AP_F4((m4Transform.m_Matrix).col[2])[0];
  AP_F4((this->m_m4Transform).m_Matrix.col[2])[1] = fVar1;
  AP_F4((this->m_m4Transform).m_Matrix.col[2])[2] = fVar2;
  AP_F4((this->m_m4Transform).m_Matrix.col[2])[3] = fVar3;
  fVar1 = AP_F4((m4Transform.m_Matrix).col[3])[1];
  fVar2 = AP_F4((m4Transform.m_Matrix).col[3])[2];
  fVar3 = AP_F4((m4Transform.m_Matrix).col[3])[3];
  AP_F4((this->m_m4Transform).m_Matrix.col[3])[0] = AP_F4((m4Transform.m_Matrix).col[3])[0];
  AP_F4((this->m_m4Transform).m_Matrix.col[3])[1] = fVar1;
  AP_F4((this->m_m4Transform).m_Matrix.col[3])[2] = fVar2;
  AP_F4((this->m_m4Transform).m_Matrix.col[3])[3] = fVar3;
  this->UpdateEmitterParticleCreationPos(this->m_m4Transform);
  return;
}

