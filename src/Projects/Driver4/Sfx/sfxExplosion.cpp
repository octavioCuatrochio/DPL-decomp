// STATUS: PORTED untested: 0x20a598(ctor: PS2 crashes in SetType on the random emitter pointers; reviewed by hand)
// bucket: vecmath   PS2 file: Projects/Driver4/Sfx/sfxExplosion.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/sfxExplosion.cpp
#include "dpl.h"
#include "ps2_stub.h"
#include <new>

// PS2 cvt.w.s (truncate toward zero, saturate) followed by sb (low byte).
static inline tParticlesColourType ps2_colour(float f) {
	int32_t i;
	if (f != f) {
		uint32_t bits;
		memcpy(&bits, &f, 4);
		i = (bits & 0x80000000u) ? INT32_MIN : INT32_MAX;
	} else if (f >= 2147483648.0f) {
		i = INT32_MAX;
	} else if (f <= -2147483648.0f) {
		i = INT32_MIN;
	} else {
		i = (int32_t)f;
	}
	return (tParticlesColourType)(uint32_t)i;
}

static CParticlesEmitter *NewEmitter(struct CAutoPtr_IModelContainer_int_ pModelContainer, int line, uint32 material, unsigned int maxParticles) {
	CParticlesEmitter *pEmitter = (CParticlesEmitter *)operator_new(sizeof(CParticlesEmitter), (char *)"z:/Projects/Driver4/Sfx/sfxExplosion.cpp", line);
	return new ((void *)pEmitter) CParticlesEmitter(pModelContainer, PI_MATERIAL_HANDLE{material}, PARTICLES_SPRITE, maxParticles);
}

// Fire emitters, SMALL / NORMAL explosion (fixed parameters).
static void SetFireFixed(CParticlesEmitter **ppFire, float startSpeed, float startSpeedVar, float endSpeed, float endSpeedVar,
                         float startSize, float startSizeVar, float startSizeVarXY, float endSize, float endSizeVar,
                         float endSizeVarXY, float emittingRate) {
	float (*pColor)[3] = _13CSfxExplosion_m_FireColor; // CSfxExplosion::m_FireColor
	for (int i = 0; i < 4; i++) {
		float fi = (float)i;
		CParticlesEmitter *p = ppFire[i];
		p->m_tEmitterType = PARTICLES_EMITTER_POINT;
		p->m_vEmitterPositionVariation.fZ = 0.6f;
		p->m_vEmitterPositionVariation.fY = 0.6f;
		p->m_vEmitterPositionVariation.fX = 0.6f;
		p->m_vParticlesAcceleration.fX = 0.0f;
		p->m_vParticlesAcceleration.fY = 0.0003f;
		p->m_vParticlesAcceleration.fZ = 0.0f;
		p->m_fParticlesYawVariation = 6.2831855f;
		p->m_fParticlesPitch = 0.7853982f;
		p->m_fParticlesPitchVariation = 0.2617994f;
		p->m_fParticlesStartSpeed = startSpeed;
		p->m_fParticlesStartSpeedVariation = startSpeedVar;
		p->m_fParticlesEndSpeed = endSpeed;
		p->m_fParticlesEndSpeedVariation = endSpeedVar;
		p->m_fParticlesStartSizeX = startSize;
		p->m_fParticlesStartSizeY = startSize;
		p->m_fParticlesStartSizeVariationX = startSizeVar;
		p->m_fParticlesStartSizeVariationY = startSizeVar;
		p->m_fParticlesStartSizeVariationXY = startSizeVarXY;
		p->m_fParticlesEndSizeX = endSize;
		p->m_fParticlesEndSizeY = endSize;
		p->m_fParticlesEndSizeVariationX = endSizeVar;
		p->m_fParticlesEndSizeVariationY = endSizeVar;
		p->m_fParticlesEndSizeVariationXY = endSizeVarXY;
		p->m_fParticlesStartColorR = ps2_colour((*pColor)[0] * 255.0f);
		p->m_fParticlesStartColorG = ps2_colour((*pColor)[1] * 255.0f);
		p->m_fParticlesStartColorA = ps2_colour((fi * 4.0f + 140.0f) * 0.00390625f * 255.0f);
		p->m_fParticlesStartColorVariationA = 0x45;
		p->m_fParticlesStartColorB = ps2_colour((*pColor)[2] * 255.0f);
		p->m_fParticlesEndColorR = ps2_colour((*pColor)[0] * 255.0f);
		p->m_fParticlesEndColorG = ps2_colour((*pColor)[1] * 255.0f);
		p->m_fParticlesEndColorB = ps2_colour((*pColor)[2] * 255.0f);
		p->m_fParticlesLifeVariation = 30.0f;
		p->m_fParticlesEmittingRate = emittingRate;
		p->m_fParticlesLife = 100.0f;
		pColor++;
	}
}

// Fire emitters, BIG explosion (tweakable globals).
static void SetFireBig(CParticlesEmitter **ppFire, float accX, float accY, float accZ, float startSpeed, float startSpeedVar,
                       float endSpeed, float endSpeedVar, float pitch, float pitchVar, float yawVar, float life,
                       float lifeVar, float emittingRate) {
	float (*pColor)[3] = _13CSfxExplosion_m_FireColor; // CSfxExplosion::m_FireColor
	for (int i = 0; i < 4; i++) {
		float fi = (float)i;
		CParticlesEmitter *p = ppFire[i];
		p->m_fParticlesPitchVariation = pitchVar * 0.017453292f;
		p->m_vParticlesAcceleration.fX = accX;
		p->m_vParticlesAcceleration.fY = accY;
		p->m_vParticlesAcceleration.fZ = accZ;
		p->m_fParticlesYawVariation = yawVar * 0.017453292f;
		p->m_fParticlesPitch = pitch * 0.017453292f;
		p->m_fParticlesStartSpeed = startSpeed;
		p->m_fParticlesStartSpeedVariation = startSpeedVar;
		p->m_fParticlesEndSpeed = endSpeed;
		p->m_fParticlesEndSpeedVariation = endSpeedVar;
		p->m_tEmitterType = PARTICLES_EMITTER_POINT;
		p->m_vEmitterPositionVariation.fZ = 0.6f;
		p->m_vEmitterPositionVariation.fY = 0.6f;
		p->m_vEmitterPositionVariation.fX = 0.6f;
		p->m_fParticlesStartSizeX = 0.5625f;
		p->m_fParticlesStartSizeY = 0.5625f;
		p->m_fParticlesStartSizeVariationX = 0.022499999f;
		p->m_fParticlesStartSizeVariationY = 0.022499999f;
		p->m_fParticlesStartSizeVariationXY = 0.112500004f;
		p->m_fParticlesEndSizeX = 9.0f;
		p->m_fParticlesEndSizeY = 9.0f;
		p->m_fParticlesEndSizeVariationX = 0.45000002f;
		p->m_fParticlesEndSizeVariationY = 0.45000002f;
		p->m_fParticlesEndSizeVariationXY = 2.25f;
		p->m_fParticlesStartColorR = ps2_colour((*pColor)[0] * 255.0f);
		p->m_fParticlesStartColorG = ps2_colour((*pColor)[1] * 255.0f);
		p->m_fParticlesStartColorA = ps2_colour((fi * 4.0f + 140.0f) * 0.00390625f * 255.0f);
		p->m_fParticlesStartColorVariationA = 0x45;
		p->m_fParticlesStartColorB = ps2_colour((*pColor)[2] * 255.0f);
		p->m_fParticlesEndColorR = ps2_colour((*pColor)[0] * 255.0f);
		p->m_fParticlesEndColorG = ps2_colour((*pColor)[1] * 255.0f);
		p->m_fParticlesEmittingRate = emittingRate;
		p->m_fParticlesEndColorB = ps2_colour((*pColor)[2] * 255.0f);
		p->m_fParticlesLife = life;
		p->m_fParticlesLifeVariation = lifeVar;
		pColor++;
	}
}

// Fire trails, NORMAL / BIG explosion.
static void SetFireTrails(CSfxExplosion *self) {
	for (int i = 0; i < 4; i++) {
		CParticlesEmitter *p = self->m_pFireTrails[i];
		p->m_tEmitterType = PARTICLES_EMITTER_POINT;
		p->m_vEmitterPositionVariation.fZ = 0.01f;
		p->m_vEmitterPositionVariation.fY = 0.01f;
		p->m_vEmitterPositionVariation.fX = 0.01f;
		p->m_vEmitterAcceleration.fX = 0.0f;
		p->m_vEmitterAcceleration.fY = -0.003f;
		p->m_vEmitterAcceleration.fZ = 0.0f;
		p->m_fEmitterYawVariation = 6.2831855f;
		p->m_fEmitterPitch = 0.7853982f;
		p->m_fEmitterPitchVariation = 0.5235988f;
		p->m_fEmitterSpeed = 0.18f;
		p->m_fEmitterSpeedVariation = 0.05f;
		p->m_vParticlesAcceleration.fX = 0.0f;
		p->m_vParticlesAcceleration.fY = 0.0005f;
		p->m_vParticlesAcceleration.fZ = 0.0f;
		p->m_fParticlesStartSizeX = 0.25f;
		p->m_fParticlesStartSizeY = 0.25f;
		p->m_fParticlesStartSizeVariationX = 0.01f;
		p->m_fParticlesStartSizeVariationY = 0.01f;
		p->m_fParticlesStartSizeVariationXY = 0.05f;
		p->m_fParticlesEndSizeX = 0.4f;
		p->m_fParticlesEndSizeY = 0.4f;
		p->m_fParticlesEndSizeVariationX = 0.01f;
		p->m_fParticlesEndSizeVariationY = 0.01f;
		p->m_fParticlesEndSizeVariationXY = 0.05f;
		p->m_fParticlesStartColorR = 0xf0;
		p->m_fParticlesStartColorG = 200;
		p->m_fParticlesStartColorB = 0x44;
		float alpha = self->m_FireTrailsAlpha;
		p->m_fParticlesStartColorVariationRGB = 9;
		p->m_fParticlesStartColorVariationA = 4;
		p->m_fParticlesStartColorA = ps2_colour(alpha * 0.00390625f * 255.0f);
		p->m_fParticlesEndColorR = 0xcd;
		p->m_fParticlesLifeVariation = 1.0f;
		p->m_fParticlesEndColorG = 0x39;
		p->m_fParticlesEmittingRate = 1.0f;
		p->m_fParticlesEmittingRateVariation = 0.3f;
		p->m_fParticlesLife = 15.0f;
	}
}

// Trails, NORMAL / BIG explosion.
static void SetTrails(CSfxExplosion *self) {
	for (int i = 0; i < 3; i++) {
		CParticlesEmitter *p = self->m_pTrails[i];
		p->m_tEmitterType = PARTICLES_EMITTER_POINT;
		p->m_vEmitterPositionVariation.fZ = 0.05f;
		p->m_vEmitterPositionVariation.fY = 0.05f;
		p->m_vEmitterPositionVariation.fX = 0.05f;
		p->m_vEmitterAcceleration.fX = 0.0f;
		p->m_vEmitterAcceleration.fY = -0.003f;
		p->m_vEmitterAcceleration.fZ = 0.0f;
		p->m_fEmitterYawVariation = 6.2831855f;
		p->m_fEmitterPitch = 0.7853982f;
		p->m_fEmitterPitchVariation = 0.5235988f;
		p->m_fEmitterSpeed = 0.17f;
		p->m_fEmitterSpeedVariation = 0.1f;
		p->m_vParticlesAcceleration.fX = 0.0f;
		p->m_vParticlesAcceleration.fY = 0.0005f;
		p->m_vParticlesAcceleration.fZ = 0.0f;
		p->m_fParticlesStartSizeX = 0.05f;
		p->m_fParticlesStartSizeY = 0.05f;
		p->m_fParticlesStartSizeVariationX = 0.01f;
		p->m_fParticlesStartSizeVariationY = 0.01f;
		p->m_fParticlesStartSizeVariationXY = 0.02f;
		p->m_fParticlesEndSizeX = 1.0f;
		p->m_fParticlesEndSizeY = 1.0f;
		p->m_fParticlesEndSizeVariationX = 0.05f;
		p->m_fParticlesEndSizeVariationY = 0.05f;
		p->m_fParticlesEndSizeVariationXY = 0.25f;
		p->m_fParticlesStartColorR = 0x1d;
		p->m_fParticlesStartColorG = 0x1d;
		p->m_fParticlesStartColorB = 0x1d;
		float alpha = self->m_TrailsAlpha;
		p->m_fParticlesStartColorVariationRGB = 9;
		p->m_fParticlesStartColorVariationA = 4;
		p->m_fParticlesStartColorA = ps2_colour(alpha * 0.00390625f * 255.0f);
		p->m_fParticlesEndColorR = 0x1d;
		p->m_fParticlesLifeVariation = 5.0f;
		p->m_fParticlesEndColorG = 0x1d;
		p->m_fParticlesEndColorB = 0x1d;
		p->m_fParticlesEndColorVariationRGB = 4;
		p->m_fParticlesEmittingRate = 1.0f;
		p->m_fParticlesEmittingRateVariation = 0.3f;
		p->m_fParticlesLife = 30.0f;
	}
}

// Smoke, SMALL / NORMAL explosion.
static void SetSmokeFixed(CParticlesEmitter *p, float speed, float speedVar, float size, float sizeVar, float sizeVarXY,
                          float endSize, float endSizeVar, float endSizeVarXY) {
	p->m_vParticlesAcceleration.fY = 0.0003f;
	p->m_fParticlesYawVariation = 6.2831855f;
	p->m_fParticlesStartSizeVariationXY = sizeVarXY;
	p->m_vEmitterPositionVariation.fX = 0.15f;
	p->m_fParticlesPitchVariation = 0.08726646f;
	p->m_fParticlesEndSpeed = speed;
	p->m_fParticlesEndSpeedVariation = speedVar;
	p->m_fParticlesStartSizeY = size;
	p->m_fParticlesStartSizeVariationY = sizeVar;
	p->m_fParticlesEndSizeY = endSize;
	p->m_fParticlesEndSizeVariationY = endSizeVar;
	p->m_fParticlesEndSizeVariationXY = endSizeVarXY;
	p->m_fParticlesStartColorA = 199;
	p->m_fParticlesStartColorVariationA = 0x13;
	p->m_tEmitterType = PARTICLES_EMITTER_POINT;
	p->m_vEmitterPositionVariation.fZ = 0.15f;
	p->m_vEmitterPositionVariation.fY = 0.15f;
	p->m_vEmitterAcceleration.fX = 0.0f;
	p->m_vEmitterAcceleration.fY = 0.0f;
	p->m_vEmitterAcceleration.fZ = 0.0f;
	p->m_vParticlesAcceleration.fX = 0.0f;
	p->m_vParticlesAcceleration.fZ = 0.0f;
	p->m_fParticlesPitch = 0.08726646f;
	p->m_fParticlesStartSpeed = speed;
	p->m_fParticlesStartSpeedVariation = speedVar;
	p->m_fParticlesStartSizeX = size;
	p->m_fParticlesStartSizeVariationX = sizeVar;
	p->m_fParticlesEndSizeX = endSize;
	p->m_fParticlesEndSizeVariationX = endSizeVar;
	p->m_fParticlesStartColorR = 0x1d;
	p->m_fParticlesStartColorG = 0x1d;
	p->m_fParticlesStartColorB = 0x1d;
	p->m_fParticlesEndColorR = 0x1d;
	p->m_fParticlesLifeVariation = 10.0f;
	p->m_fParticlesEndColorB = 0x1d;
	p->m_fParticlesEmittingRateVariation = 1.5f;
	p->m_fParticlesLife = 80.0f;
	p->m_fParticlesEndColorG = 0x1d;
	p->m_fParticlesEmittingRate = 10.0f;
}

// Debris: same in all three explosion types.
static void SetDebris(CParticlesEmitter *p) {
	p->m_vParticlesAcceleration.fY = -0.002f;
	p->m_fParticlesLifeVariation = 10.0f;
	p->m_fParticlesPitch = 1.5707964f;
	p->m_fParticlesPitchVariation = 1.0471976f;
	p->m_fParticlesYawVariation = 6.2831855f;
	p->m_fParticlesStartSpeedVariation = 0.1f;
	p->m_fParticlesEndSpeed = 0.05f;
	p->m_fParticlesEndSpeedVariation = 0.01f;
	p->m_fParticlesStartSizeY = 0.25f;
	p->m_fParticlesStartSizeVariationXY = 0.2f;
	p->m_fParticlesStartColorB = 0x13;
	p->m_fParticlesStartColorA = 0xff;
	p->m_fParticlesStartColorVariationRGB = 9;
	p->m_bParticlesEndColorEqualStartColor = true;
	p->m_fParticlesEmittingRate = 100.0f;
	p->m_fParticlesLife = 80.0f;
	p->m_tEmitterType = PARTICLES_EMITTER_POINT;
	p->m_vEmitterPositionVariation.fZ = 0.2f;
	p->m_vEmitterPositionVariation.fY = 0.2f;
	p->m_vEmitterPositionVariation.fX = 0.2f;
	p->m_vParticlesAcceleration.fX = 0.0f;
	p->m_vParticlesAcceleration.fZ = 0.0f;
	p->m_fParticlesYaw = 0.0f;
	p->m_fParticlesStartSpeed = 0.2f;
	p->m_bParticlesEndSizeEqualStartSize = true;
	p->m_fParticlesStartSizeX = 0.25f;
	p->m_fParticlesStartColorR = 0x13;
	p->m_fParticlesStartColorG = 0x13;
}

// Ground dust: SMALL / NORMAL use (1.0, 2.5, 40), BIG uses (1.5, 3.0, 80).
static void SetGround(CParticlesEmitter *p, float posVarXZ, float endSize, float emittingRate) {
	p->m_vParticlesAcceleration.fY = -0.0045f;
	p->m_fParticlesPitch = 1.4835298f;
	p->m_fParticlesPitchVariation = 0.08726646f;
	p->m_vEmitterPositionVariation.fZ = posVarXZ;
	p->m_fParticlesStartSpeed = 0.2f;
	p->m_fParticlesStartSpeedVariation = 0.1f;
	p->m_fParticlesEndSpeed = 0.05f;
	p->m_fParticlesEndSpeedVariation = 0.01f;
	p->m_fParticlesStartSizeY = 1.5f;
	p->m_fParticlesEndSizeY = endSize;
	p->m_fParticlesEndSizeVariationXY = 0.5f;
	p->m_fParticlesStartColorA = 0xfe;
	p->m_fParticlesEndColorB = 0x27;
	p->m_tEmitterType = PARTICLES_EMITTER_POINT;
	p->m_vEmitterPositionVariation.fX = posVarXZ;
	p->m_vEmitterPositionVariation.fY = 0.2f;
	p->m_vParticlesAcceleration.fX = 0.0f;
	p->m_vParticlesAcceleration.fZ = 0.0f;
	p->m_fParticlesYaw = 0.0f;
	p->m_fParticlesYawVariation = 0.0f;
	p->m_bParticlesEndSizeEqualStartSize = false;
	p->m_fParticlesStartSizeX = 1.5f;
	p->m_fParticlesStartSizeVariationXY = 0.5f;
	p->m_fParticlesEndSizeX = endSize;
	p->m_fParticlesStartColorR = 0x27;
	p->m_fParticlesStartColorG = 0x27;
	p->m_fParticlesStartColorB = 0x27;
	p->m_fParticlesStartColorVariationRGB = 9;
	p->m_bParticlesEndColorEqualStartColor = false;
	p->m_fParticlesEndColorR = 0x27;
	p->m_fParticlesEndColorG = 0x27;
	p->m_fParticlesEndColorA = 0;
	p->m_fParticlesEndColorVariationRGB = 9;
	p->m_fParticlesLifeVariation = 10.0f;
	p->m_fParticlesEmittingRate = emittingRate;
	p->m_fParticlesLife = 125.0f;
}

static inline void CopyPos(tParticlesVector &dst, const tParticlesVector &src) {
	dst.fX = src.fX;
	dst.fY = src.fY;
	dst.fZ = src.fZ;
}

// 0x20a598 CSfxExplosion::CSfxExplosion
CSfxExplosion::CSfxExplosion(struct CAutoPtr_IModelContainer_int_ pModelContainer) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
	m_pGround = nullptr;
	m_pDebris = nullptr;
	m_pSmoke = nullptr;
	for (int i = 3; i >= 0; i--) m_pFire1[i] = nullptr;
	for (int i = 3; i >= 0; i--) m_pFire2[i] = nullptr;
	for (int i = 3; i >= 0; i--) m_pFireTrails[i] = nullptr;
	for (int i = 2; i >= 0; i--) m_pTrails[i] = nullptr;
	m_FireTrailsAlpha = 150.0f;
	m_TrailsAlpha = 120.0f;
	// PS2: the emitter constructor runs on whatever operator new returned (no null check).
	if (FIREONE_ON) {
		for (int i = 0; i < 4; i++) m_pFire1[i] = NewEmitter(pModelContainer, 0xa8, 0x3b0000, 7);
	}
	if (FIRETWO_ON) {
		for (int i = 0; i < 4; i++) m_pFire2[i] = NewEmitter(pModelContainer, 0xb0, 0x3b0005, 0x10);
	}
	if (FIRETRAILS_ON) {
		for (int i = 0; i < 4; i++) m_pFireTrails[i] = NewEmitter(pModelContainer, 0xb8, 0x3b0005, 0xf);
	}
	if (TRAILS_ON) {
		for (int i = 0; i < 3; i++) m_pTrails[i] = NewEmitter(pModelContainer, 0xc0, 0x3b0000, 0x1e);
	}
	if (SMOKE_ON) {
		m_pSmoke = NewEmitter(pModelContainer, 199, 0x3b0000, 0x50);
	}
	if (DEBRIS_ON) {
		m_pDebris = NewEmitter(pModelContainer, 0xcd, 0x3b0006, 100);
	}
	if (GROUND_ON) {
		m_pGround = NewEmitter(pModelContainer, 0xd3, 0x3b0003, 0x50);
	}
	m_ExplosionType = CSFXEXPLOSION_SMALL;
	SetType(CSFXEXPLOSION_NORMAL);
	m_iFrameCounter = 0;
	m_bRunning = false;
}

// 0x20a8f8 CSfxExplosion::~CSfxExplosion
CSfxExplosion::~CSfxExplosion() {
	if (m_pGround != nullptr) {
		delete m_pGround;
		m_pGround = nullptr;
	}
	if (m_pDebris != nullptr) {
		delete m_pDebris;
		m_pDebris = nullptr;
	}
	if (m_pSmoke != nullptr) {
		delete m_pSmoke;
		m_pSmoke = nullptr;
	}
	for (int i = 0; i < 4; i++) {
		if (m_pFire1[i] != nullptr) {
			delete m_pFire1[i];
			m_pFire1[i] = nullptr;
		}
	}
	for (int i = 0; i < 4; i++) {
		if (m_pFire2[i] != nullptr) {
			delete m_pFire2[i];
			m_pFire2[i] = nullptr;
		}
	}
	for (int i = 0; i < 4; i++) {
		if (m_pFireTrails[i] != nullptr) {
			delete m_pFireTrails[i];
			m_pFireTrails[i] = nullptr;
		}
	}
	for (int i = 0; i < 3; i++) {
		if (m_pTrails[i] != nullptr) {
			delete m_pTrails[i];
			m_pTrails[i] = nullptr;
		}
	}
}

// 0x20aa98 CSfxExplosion::SetType
void CSfxExplosion::SetType(tCSfxExplosionType explosionType) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
	// struct CParticlesEmitter *pFire1;
	// float ParticlesAccelerationX;
	// float ParticlesAccelerationY;
	// float ParticlesAccelerationZ;
	// float ParticlesStartSpeed;
	// float ParticlesStartSpeedVariation;
	// float ParticlesEndSpeed;
	// float ParticlesEndSpeedVariation;
	// float fParticlesStartColorR;
	// float fParticlesStartColorG;
	// float fParticlesStartColorB;
	// float fParticlesEndColorR;
	// float fParticlesEndColorG;
	// float fParticlesEndColorB;
	// float ParticlesLife;
	// float ParticlesLifeVariation;
	// struct CParticlesEmitter *pFire2;
	// struct CParticlesEmitter *pFireTrails;
	// struct CParticlesEmitter *pTrails;
	// struct CParticlesEmitter *pSmoke;
	// float fEmitterAccelerationX;
	// float fEmitterAccelerationY;
	// float fEmitterAccelerationZ;
	// float ParticlesEmitsPerFrame;
	// struct CParticlesEmitter *pDebris;
	// struct CParticlesEmitter *pGround;
	if (explosionType == m_ExplosionType) {
		return;
	}
	if (explosionType == CSFXEXPLOSION_SMALL) {
		if (FIREONE_ON) {
			SetFireFixed(m_pFire1, 0.045f, 0.0075f, -0.015f, 0.0075f, 0.1875f, 0.0075f, 0.0375f, 3.0f, 0.15f, 0.75f, 3.0f);
		}
		if (FIRETWO_ON) {
			SetFireFixed(m_pFire2, 0.045f, 0.0075f, -0.015f, 0.0075f, 0.1875f, 0.0075f, 0.0375f, 3.0f, 0.15f, 0.75f, 15.0f);
		}
		if (FIRETRAILS_ON) {
			for (int i = 0; i < 4; i++) {
				m_pFireTrails[i]->m_fParticlesEmittingRateVariation = 0.0f;
				m_pFireTrails[i]->m_fParticlesEmittingRate = 0.0f;
			}
		}
		if (TRAILS_ON) {
			for (int i = 0; i < 3; i++) {
				m_pTrails[i]->m_fParticlesEmittingRateVariation = 0.0f;
				m_pTrails[i]->m_fParticlesEmittingRate = 0.0f;
			}
		}
		if (SMOKE_ON) {
			SetSmokeFixed(m_pSmoke, 0.0225f, 0.0075f, 0.15f, 0.015f, 0.0375f, 1.875f, 0.1875f, 0.375f);
		}
		if (DEBRIS_ON) {
			SetDebris(m_pDebris);
		}
		if (GROUND_ON) {
			SetGround(m_pGround, 1.0f, 2.5f, 40.0f);
		}
		m_ExplosionType = CSFXEXPLOSION_SMALL;
		return;
	}
	if (explosionType == CSFXEXPLOSION_BIG) {
		if (FIREONE_ON) {
			SetFireBig(m_pFire1, fFireOneAccelerationX, fFireOneAccelerationY, fFireOneAccelerationZ, fFireOneStartSpeed,
			           fFireOneStartSpeedVar, fFireOneEndSpeed, fFireOneEndSpeedVar, fFireOnePitch, fFireOnePitchVar,
			           fFireOneYawVar, fFireOneLife, fFireOneLifeVar, 3.0f);
		}
		if (FIRETWO_ON) {
			SetFireBig(m_pFire2, fFireTwoAccelerationX, fFireTwoAccelerationY, fFireTwoAccelerationZ, fFireTwoStartSpeed,
			           fFireTwoStartSpeedVar, fFireTwoEndSpeed, fFireTwoEndSpeedVar, fFireTwoPitch, fFireTwoPitchVar,
			           fFireTwoYawVar, fFireTwoLife, fFireTwoLifeVar, 15.0f);
		}
		if (FIRETRAILS_ON) {
			SetFireTrails(this);
		}
		if (TRAILS_ON) {
			SetTrails(this);
		}
		if (SMOKE_ON) {
			CParticlesEmitter *p = m_pSmoke;
			p->m_vEmitterPositionVariation.fX = 0.15f;
			p->m_fParticlesYawVariation = 6.2831855f;
			p->m_fParticlesPitch = 0.2617994f;
			p->m_fParticlesPitchVariation = 0.08726646f;
			p->m_fParticlesStartSizeY = 0.45000002f;
			p->m_fParticlesStartSizeVariationY = 0.044999998f;
			p->m_vEmitterPositionVariation.fZ = 0.15f;
			p->m_vEmitterPositionVariation.fY = 0.15f;
			p->m_fParticlesStartSizeX = 0.45000002f;
			p->m_fParticlesStartSizeVariationX = 0.044999998f;
			p->m_vEmitterAcceleration.fX = fSmokeEmitterAccelerationX;
			p->m_vEmitterAcceleration.fY = fSmokeEmitterAccelerationY;
			p->m_vEmitterAcceleration.fZ = fSmokeEmitterAccelerationZ;
			p->m_vParticlesAcceleration.fX = fSmokeParticleAccelerationX;
			p->m_vParticlesAcceleration.fY = fSmokeParticleAccelerationY;
			p->m_vParticlesAcceleration.fZ = fSmokeParticleAccelerationZ;
			p->m_fParticlesStartSpeed = fSmokeStartSpeed;
			p->m_fParticlesStartSpeedVariation = fSmokeStartSpeedVar;
			p->m_fParticlesEndSpeed = fSmokeEndSpeed;
			p->m_fParticlesEndSpeedVariation = fSmokeEndSpeedVar;
			p->m_fParticlesStartSizeVariationXY = 0.112500004f;
			p->m_tEmitterType = PARTICLES_EMITTER_POINT;
			p->m_fParticlesEndSizeX = 5.625f;
			p->m_fParticlesEndSizeVariationXY = 1.125f;
			p->m_fParticlesEndSizeY = 5.625f;
			p->m_fParticlesEndSizeVariationY = 0.5625f;
			p->m_fParticlesEndSizeVariationX = 0.5625f;
			p->m_fParticlesStartColorR = ps2_colour(fSmokeStartColourR * 0.00390625f * 255.0f);
			p->m_fParticlesStartColorG = ps2_colour(fSmokeStartColourG * 0.00390625f * 255.0f);
			p->m_fParticlesStartColorA = 199;
			p->m_fParticlesStartColorVariationA = 0x13;
			p->m_fParticlesStartColorB = ps2_colour(fSmokeStartColourB * 0.00390625f * 255.0f);
			p->m_fParticlesEndColorR = ps2_colour(fSmokeEndColourR * 0.00390625f * 255.0f);
			p->m_fParticlesEndColorG = ps2_colour(fSmokeEndColourG * 0.00390625f * 255.0f);
			p->m_fParticlesEndColorB = ps2_colour(fSmokeEndColourB * 0.00390625f * 255.0f);
			p->m_fParticlesEmittingRate = fSmokeEmissionRate;
			p->m_fParticlesLifeVariation = fSmokeLifeVar;
			p->m_fParticlesEmittingRateVariation = 1.5f;
			p->m_fParticlesLife = fSmokeLife;
		}
		if (DEBRIS_ON) {
			SetDebris(m_pDebris);
		}
		if (GROUND_ON) {
			SetGround(m_pGround, 1.5f, 3.0f, 80.0f);
		}
		m_ExplosionType = CSFXEXPLOSION_BIG;
		return;
	}
	// CSFXEXPLOSION_NORMAL, and any other value.
	if (FIREONE_ON) {
		SetFireFixed(m_pFire1, 0.09f, 0.015f, -0.03f, 0.015f, 0.375f, 0.015f, 0.075f, 6.0f, 0.3f, 1.5f, 3.0f);
	}
	if (FIRETWO_ON) {
		SetFireFixed(m_pFire2, 0.09f, 0.015f, -0.03f, 0.015f, 0.375f, 0.015f, 0.075f, 6.0f, 0.3f, 1.5f, 15.0f);
	}
	if (FIRETRAILS_ON) {
		SetFireTrails(this);
	}
	if (TRAILS_ON) {
		SetTrails(this);
	}
	if (SMOKE_ON) {
		SetSmokeFixed(m_pSmoke, 0.045f, 0.015f, 0.3f, 0.03f, 0.075f, 3.75f, 0.375f, 0.75f);
	}
	if (DEBRIS_ON) {
		SetDebris(m_pDebris);
	}
	if (GROUND_ON) {
		SetGround(m_pGround, 1.0f, 2.5f, 40.0f);
	}
	m_ExplosionType = CSFXEXPLOSION_NORMAL;
}

// 0x20ca18 CSfxExplosion::Booom
bool CSfxExplosion::Booom(float fPositionX, float fPositionY, float fPositionZ) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 vColor;
	// struct tParticlesVector FirePosition1;
	// struct tParticlesVector FirePosition2;
	// struct tParticlesVector FireTrailsPosition;
	// struct tParticlesVector TrailsPosition;
	// struct tParticlesVector SmokePosition;
	// float fParticlesBrightnessR;
	// float fParticlesBrightnessG;
	// float fParticlesBrightnessB;
	// float fParticlesBrightnessRGB;
	// MAreal x;
	// MAreal y;
	// uint128_t t1;
	// uint128_t t2;
	// struct tParticlesVector vPosition;
	if (m_bRunning) {
		return false;
	}
	float vColor[4];
	{
		MAv4 &colour = ((CLifeEnvironment *)_7hamster_g_aSingletons[0xaf])->GetParticleColour();
		memcpy(vColor, &colour.m_Vector, 16);
	}
	CParticlesEmitter *const pBright[3] = {m_pSmoke, m_pDebris, m_pGround};
	const bool bBright[3] = {SMOKE_ON, DEBRIS_ON, GROUND_ON};
	for (int k = 0; k < 3; k++) {
		if (bBright[k]) {
			pBright[k]->m_fParticlesBrightnessR = ps2_colour(vColor[0] * 255.0f);
			pBright[k]->m_fParticlesBrightnessG = ps2_colour(vColor[1] * 255.0f);
			pBright[k]->m_fParticlesBrightnessB = ps2_colour(vColor[2] * 255.0f);
			pBright[k]->m_fParticlesBrightnessRGB = ps2_colour(vColor[3] * 255.0f);
		}
	}
	// PS2 builds the terrain query vector as {X, Z, 0, 0} (pextlw + pcpyld).
	m_vExplosionPosition.fY = fPositionY;
	m_vExplosionPosition.fX = fPositionX;
	m_vExplosionPosition.fZ = fPositionZ;
	MAv4 v4Position;
	{
		float q[4] = {fPositionX, fPositionZ, 0.0f, 0.0f};
		memcpy(&v4Position.m_Vector, q, 16);
	}
	MAreal height = ((CTerrainSearch *)_7hamster_g_aSingletons[0x5b])->GetTerrainHeight(v4Position);
	m_fHeightOfGround = height + 0.04f;

	tParticlesVector FirePosition1, FirePosition2, FireTrailsPosition, TrailsPosition;
	CopyPos(FirePosition1, m_vExplosionPosition);
	CopyPos(FirePosition2, m_vExplosionPosition);
	CopyPos(FireTrailsPosition, m_vExplosionPosition);
	FireTrailsPosition.fY = FireTrailsPosition.fY + 1.0f;
	CopyPos(TrailsPosition, m_vExplosionPosition);
	TrailsPosition.fY = TrailsPosition.fY + 1.0f;
	if (FIREONE_ON) {
		for (int i = 0; i < 4; i++) {
			CopyPos(m_pFire1[i]->m_vEmitterPosition[0], FirePosition1);
			FirePosition1.fY = FirePosition1.fY + 0.25f;
		}
	}
	if (FIRETWO_ON) {
		for (int i = 0; i < 4; i++) {
			CopyPos(m_pFire2[i]->m_vEmitterPosition[0], FirePosition2);
			FirePosition2.fY = FirePosition2.fY + 0.25f;
		}
	}
	if (FIRETRAILS_ON) {
		for (int i = 0; i < 4; i++) {
			CopyPos(m_pFireTrails[i]->m_vEmitterPosition[0], FireTrailsPosition);
		}
	}
	if (TRAILS_ON) {
		for (int i = 0; i < 3; i++) {
			CopyPos(m_pTrails[i]->m_vEmitterPosition[0], TrailsPosition);
			m_pTrails[i]->m_fParticlesBrightnessR = ps2_colour(vColor[0] * 255.0f);
			m_pTrails[i]->m_fParticlesBrightnessG = ps2_colour(vColor[1] * 255.0f);
			m_pTrails[i]->m_fParticlesBrightnessB = ps2_colour(vColor[2] * 255.0f);
			m_pTrails[i]->m_fParticlesBrightnessRGB = ps2_colour(vColor[3] * 255.0f);
		}
	}
	tParticlesVector SmokePosition;
	CopyPos(SmokePosition, m_vExplosionPosition);
	if (SMOKE_ON) {
		CopyPos(m_pSmoke->m_vEmitterPosition[0], SmokePosition);
	}
	if (DEBRIS_ON) {
		CopyPos(m_pDebris->m_vEmitterPosition[0], m_vExplosionPosition);
	}
	if (GROUND_ON) {
		CopyPos(m_pGround->m_vEmitterPosition[0], m_vExplosionPosition);
	}
	m_bRunning = true;
	return true;
}

// 0x20cf90 CSfxExplosion::Step
void CSfxExplosion::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv3 Pos;
	// struct MAv3 Dir;
	// struct tParticlesVector InitialPosition;
	// struct tParticlesVector vPosition;
	// float fRandomNumber;
	// struct CParticlesEmitter *EmitterToFollow;
	// struct tParticlesVector FireTrailsPosition;
	// (Pos / Dir are filled on the PS2 stack but never used.)
	if (m_bRunning != true) {
		return;
	}
	int frame = m_iFrameCounter;
	bool bFadeTrails = false;
	if (frame == 0x3c) {
		if (FIREONE_ON) {
			for (int i = 0; i < 4; i++) m_pFire1[i]->m_bEmitterIsEmitting = false;
		}
		if (FIRETWO_ON) {
			for (int i = 0; i < 4; i++) m_pFire2[i]->m_bEmitterIsEmitting = false;
		}
	} else if (frame == 2) {
		if (FIREONE_ON) {
			m_pFire1[0]->m_bEmitterIsEmitting = true;
			m_pFire1[1]->m_bEmitterIsEmitting = true;
		}
		if (FIRETWO_ON) {
			m_pFire2[0]->m_bEmitterIsEmitting = true;
			m_pFire2[1]->m_bEmitterIsEmitting = true;
		}
		tParticlesVector vPosition;
		CopyPos(vPosition, m_vExplosionPosition);
		if (SMOKE_ON) {
			CopyPos(m_pSmoke->m_vEmitterPosition[0], vPosition);
			m_pSmoke->m_bEmitterIsEmitting = true;
		}
		if (DEBRIS_ON) {
			CopyPos(m_pDebris->m_vEmitterPosition[0], m_vExplosionPosition);
			m_pDebris->m_bEmitterIsEmitting = true;
		}
		if (GROUND_ON) {
			CopyPos(m_pGround->m_vEmitterPosition[0], m_vExplosionPosition);
			m_pGround->m_bEmitterIsEmitting = true;
		}
	} else if (frame == 0) {
		tParticlesVector FireTrailsPosition;
		CopyPos(FireTrailsPosition, m_vExplosionPosition);
		FireTrailsPosition.fY = FireTrailsPosition.fY + 1.0f;
		if (FIRETRAILS_ON) {
			for (int i = 0; i < 4; i++) {
				CopyPos(m_pFireTrails[i]->m_vEmitterPosition[0], FireTrailsPosition);
				m_pFireTrails[i]->InitMovementParameters();
				m_pFireTrails[i]->StartMovingEmitter();
				m_pFireTrails[i]->m_bEmitterIsEmitting = true;
			}
		}
		if (TRAILS_ON) {
			for (int i = 0; i < 3; i++) {
				MAreal fRandomNumber = maRand();
				float f = ((fRandomNumber + fRandomNumber) - 1.0f) * 30.0f;
				m_FireTrailsAlpha = f + 90.0f;
				CParticlesEmitter *pTrail = m_pTrails[i];
				pTrail->m_bEmitterIsFollowingAnotherEmitter = true;
				pTrail->m_pEmitterToFollow = m_pFireTrails[i];
				m_pTrails[i]->m_bEmitterIsEmitting = true;
				m_TrailsAlpha = f + 60.0f;
			}
		}
	} else if (frame == 10) {
		if (FIREONE_ON) {
			m_pFire1[2]->m_bEmitterIsEmitting = true;
			m_pFire1[3]->m_bEmitterIsEmitting = true;
		}
		if (FIRETWO_ON) {
			m_pFire2[2]->m_bEmitterIsEmitting = true;
			m_pFire2[3]->m_bEmitterIsEmitting = true;
		}
		if (DEBRIS_ON) {
			m_pDebris->m_bEmitterIsEmitting = false;
		}
		if (GROUND_ON) {
			m_pGround->m_bEmitterIsEmitting = false;
		}
	} else if (frame == 0x104) {
		if (FIRETRAILS_ON) {
			for (int i = 0; i < 4; i++) {
				m_pFireTrails[i]->m_bEmitterIsMoving = false;
				m_pFireTrails[i]->m_bEmitterIsEmitting = false;
			}
		}
		if (TRAILS_ON) {
			for (int i = 0; i < 3; i++) {
				CParticlesEmitter *pTrail = m_pTrails[i];
				pTrail->m_bEmitterIsFollowingAnotherEmitter = false;
				pTrail->m_pEmitterToFollow = nullptr;
				m_pTrails[i]->m_bEmitterIsEmitting = false;
			}
		}
	} else if (frame == 100) {
		if (SMOKE_ON) {
			m_pSmoke->m_bEmitterIsEmitting = false;
		}
	} else if (frame == 0x154) {
		SetType(CSFXEXPLOSION_NORMAL);
		m_bRunning = false;
		m_iFrameCounter = -1;
	} else {
		bFadeTrails = true;
	}
	if (bFadeTrails) {
		if ((uint32_t)(m_iFrameCounter - 0x33) < 0x4f) {
			if (10.0f < m_FireTrailsAlpha) {
				m_FireTrailsAlpha = m_FireTrailsAlpha - 1.0f;
			}
			float trailsAlpha = m_TrailsAlpha;
			if (10.0f < trailsAlpha) {
				m_TrailsAlpha = trailsAlpha - 1.0f;
			}
		}
	}
	m_iFrameCounter = m_iFrameCounter + 1;
	if (FIREONE_ON) {
		for (int i = 0; i < 4; i++) m_pFire1[i]->m_fEmitterGameTime = m_pFire1[i]->m_fEmitterGameTime + 0.5f;
	}
	if (FIRETWO_ON) {
		for (int i = 0; i < 4; i++) m_pFire2[i]->m_fEmitterGameTime = m_pFire2[i]->m_fEmitterGameTime + 0.5f;
	}
	if (FIRETRAILS_ON) {
		for (int i = 0; i < 4; i++) {
			m_pFireTrails[i]->m_fParticlesStartColorA = ps2_colour(m_FireTrailsAlpha * 0.00390625f * 255.0f);
			m_pFireTrails[i]->m_fEmitterGameTime = m_pFireTrails[i]->m_fEmitterGameTime + 0.5f;
		}
	}
	if (TRAILS_ON) {
		for (int i = 0; i < 3; i++) {
			m_pTrails[i]->m_fParticlesStartColorA = ps2_colour(m_TrailsAlpha * 0.00390625f * 255.0f);
			m_pTrails[i]->m_fEmitterGameTime = m_pTrails[i]->m_fEmitterGameTime + 0.5f;
		}
	}
	if (FIRETRAILS_ON) {
		for (int i = 0; i < 4; i++) {
			CParticlesEmitter *p = m_pFireTrails[i];
			float height = m_fHeightOfGround;
			if (p->m_vEmitterPosition[0].fY <= height) {
				p->m_vEmitterVelocity.fY = -p->m_vEmitterVelocity.fY * 0.7f;
			}
		}
	}
	if (SMOKE_ON) {
		m_pSmoke->m_fEmitterGameTime = m_pSmoke->m_fEmitterGameTime + 0.5f;
	}
	if (DEBRIS_ON) {
		m_pDebris->m_fEmitterGameTime = m_pDebris->m_fEmitterGameTime + 0.5f;
	}
	if (GROUND_ON) {
		m_pGround->m_fEmitterGameTime = m_pGround->m_fEmitterGameTime + 0.5f;
	}
}

// 0x20d760 CSfxExplosion::Draw
void CSfxExplosion::Draw(struct CAutoPtr_IViewport_int_ pViewport, float fDrawTimeFraction) {
	if (m_bRunning != true) {
		return;
	}
	uint uiSubstance[7] = {0, 0, 0, 0, 0, 0, 0};
	if (DEBRIS_ON) {
		uiSubstance[0] = 0;
		m_pDebris->Draw(pViewport, fDrawTimeFraction, uiSubstance[0]);
	}
	if (TRAILS_ON) {
		for (int i = 0; i < 3; i++) {
			uiSubstance[1] = 0;
			m_pTrails[i]->Draw(pViewport, fDrawTimeFraction, uiSubstance[1]);
		}
	}
	if (FIRETRAILS_ON) {
		for (int i = 0; i < 4; i++) {
			uiSubstance[2] = 0;
			m_pFireTrails[i]->Draw(pViewport, fDrawTimeFraction, uiSubstance[2]);
		}
	}
	if (FIREONE_ON) {
		for (int i = 0; i < 4; i++) {
			uiSubstance[3] = 0;
			m_pFire1[i]->Draw(pViewport, fDrawTimeFraction, uiSubstance[3]);
		}
	}
	if (FIRETWO_ON) {
		for (int i = 0; i < 4; i++) {
			uiSubstance[4] = 0;
			m_pFire2[i]->Draw(pViewport, fDrawTimeFraction, uiSubstance[4]);
		}
	}
	if (SMOKE_ON) {
		uiSubstance[5] = 0;
		m_pSmoke->Draw(pViewport, fDrawTimeFraction, uiSubstance[5]);
	}
	if (GROUND_ON) {
		uiSubstance[6] = 0;
		m_pGround->Draw(pViewport, fDrawTimeFraction, uiSubstance[6]);
	}
}

// 0x20d940 CSfxExplosion::Reset
void CSfxExplosion::Reset() {
	if (FIREONE_ON) {
		for (int i = 0; i < 4; i++) m_pFire1[i]->Reset();
	}
	if (FIRETWO_ON) {
		for (int i = 0; i < 4; i++) m_pFire2[i]->Reset();
	}
	if (FIRETRAILS_ON) {
		for (int i = 0; i < 4; i++) m_pFireTrails[i]->Reset();
	}
	if (TRAILS_ON) {
		for (int i = 0; i < 3; i++) m_pTrails[i]->Reset();
	}
	if (SMOKE_ON) {
		m_pSmoke->Reset();
	}
	if (DEBRIS_ON) {
		m_pDebris->Reset();
	}
	if (GROUND_ON) {
		m_pGround->Reset();
	}
	m_bRunning = false;
	m_iFrameCounter = -1;
}
