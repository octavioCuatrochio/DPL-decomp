// STATUS: PORTED note (tester gaps): ctor m_pParticlePool = the malloc_dbg block, mapped back to another PS2 object; Reset passes a scratchpad (0x70000080) vertex pointer the native side cannot map. Code matches asm
// bucket: manual   PS2 file: Projects/Driver4/Sfx/sfxParticlesEmitter.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/sfxParticlesEmitter.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <string.h>

// 0x20e560 CParticlesEmitter::CParticlesEmitter
CParticlesEmitter::CParticlesEmitter(struct CAutoPtr_IModelContainer_int_ pModelContainer, struct PI_MATERIAL_HANDLE hTextureHandle, tParticlesType ParticlesType, unsigned int uiMaximumParticlesNumber) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int i;
	// Hand-written from the asm (0x20e560).
	this->m_hParticleModel.handle_m = 0xcccccccc;
	this->m_pModelContainer = pModelContainer;
	this->m_sParticleGroup.hMaterial = hTextureHandle;
	this->m_sParticleGroup.nNumParticles = (int)uiMaximumParticlesNumber;
	if (ParticlesType == PARTICLES_LINE) this->m_sParticleGroup.eType = EParticleType_Line;
	else this->m_sParticleGroup.eType = EParticleType_Quad;
	this->m_hParticleModel = this->m_pModelContainer.m_pPointer->AddParticleGroup(&this->m_sParticleGroup);
	this->m_pParticlePool = (struct tParticle *)malloc_dbg(uiMaximumParticlesNumber << 2, (char *)"z:/Projects/Driver4/Sfx/sfxParticlesEmitter.cpp", 0x75);
	this->m_uiParticlePoolIndex = 0;
	this->m_tEmitterType = (tParticlesEmitterType)0;
	for (int i = 0; i < 4; i++) { this->m_vEmitterPosition[i].fX = 0.0f; this->m_vEmitterPosition[i].fY = 0.0f; this->m_vEmitterPosition[i].fZ = 0.0f; }
	this->m_vEmitterPositionVariation.fX = 0.0f; this->m_vEmitterPositionVariation.fY = 0.0f; this->m_vEmitterPositionVariation.fZ = 0.0f;
	this->m_fEmitterDiameter = 0.0f;
	this->m_fEmitterOrientation = 0.0f;
	this->m_vEmitterAcceleration.fX = 0.0f; this->m_vEmitterAcceleration.fY = 0.0f; this->m_vEmitterAcceleration.fZ = 0.0f;
	this->m_fEmitterYaw = 0.0f; this->m_fEmitterYawVariation = 0.0f;
	this->m_fEmitterPitch = 0.0f; this->m_fEmitterPitchVariation = 0.0f;
	this->m_fEmitterSpeed = 0.0f; this->m_fEmitterSpeedVariation = 0.0f;
	this->m_vEmitterVelocity.fX = 0.0f; this->m_vEmitterVelocity.fY = 0.0f; this->m_vEmitterVelocity.fZ = 0.0f;
	this->m_fEmitterCurrentTime = 0.0f;
	this->m_fEmitterGameTime = 0.0f;
	this->m_tParticlesType = ParticlesType;
	this->m_bEmitterIsEmitting = false;
	this->m_bEmitterIsMoving = false;
	this->m_bEmitterIsFollowingAnotherEmitter = false;
	this->m_pEmitterToFollow = nullptr;
	this->m_bEmitterIsBeingMovedExternally = false;
	this->m_uiParticlesMaximumNumber = uiMaximumParticlesNumber;
	this->m_uiParticlesCurrentNumber = 0;
	this->m_fParticlesEmissionCounter = 0.0f;
	this->m_vParticlesAcceleration.fX = 0.0f; this->m_vParticlesAcceleration.fY = 0.0f; this->m_vParticlesAcceleration.fZ = 0.0f;
	this->m_fParticlesYaw = 0.0f; this->m_fParticlesYawVariation = 0.0f;
	this->m_fParticlesPitch = 0.0f; this->m_fParticlesPitchVariation = 0.0f;
	this->m_fParticlesStartSpeed = 0.0f; this->m_fParticlesStartSpeedVariation = 0.0f;
	this->m_fParticlesEndSpeed = 0.0f; this->m_fParticlesEndSpeedVariation = 0.0f;
	this->m_bParticlesEndSizeEqualStartSize = false;
	this->m_fParticlesStartSizeX = 0.0f; this->m_fParticlesStartSizeY = 0.0f;
	this->m_fParticlesStartSizeVariationX = 0.0f; this->m_fParticlesStartSizeVariationY = 0.0f; this->m_fParticlesStartSizeVariationXY = 0.0f;
	this->m_fParticlesEndSizeX = 0.0f; this->m_fParticlesEndSizeY = 0.0f;
	this->m_fParticlesEndSizeVariationX = 0.0f; this->m_fParticlesEndSizeVariationY = 0.0f; this->m_fParticlesEndSizeVariationXY = 0.0f;
	this->m_fParticlesStartColorR = 0; this->m_fParticlesStartColorG = 0; this->m_fParticlesStartColorB = 0;
	this->m_fParticlesBrightnessRGB = 0xff;
	this->m_fParticlesStartColorA = 0;
	this->m_fParticlesStartColorVariationR = 0; this->m_fParticlesStartColorVariationG = 0; this->m_fParticlesStartColorVariationB = 0;
	this->m_fParticlesStartColorVariationRGB = 0; this->m_fParticlesStartColorVariationA = 0;
	this->m_fParticlesEndColorR = 0; this->m_fParticlesEndColorG = 0; this->m_fParticlesEndColorB = 0; this->m_fParticlesEndColorA = 0;
	this->m_fParticlesEndColorVariationR = 0; this->m_fParticlesEndColorVariationG = 0; this->m_fParticlesEndColorVariationB = 0;
	this->m_fParticlesEndColorVariationRGB = 0; this->m_fParticlesEndColorVariationA = 0;
	this->m_bParticlesEndColorEqualStartColor = false;
	this->m_fParticlesBrightnessR = 0xff; this->m_fParticlesBrightnessG = 0xff; this->m_fParticlesBrightnessB = 0xff;
	this->m_fParticlesEmittingRate = 0.0f; this->m_fParticlesEmittingRateVariation = 0.0f;
	this->m_fParticlesLife = 0.0f; this->m_fParticlesLifeVariation = 0.0f;
	if (uiMaximumParticlesNumber != 0) {
		float initial = this->m_vEmitterPosition[0].fX;
		unsigned int i = 0;
		do {
			this->m_pParticlePool[i].fLifeEndTime = initial;
			i++;
		} while (i < this->m_uiParticlesMaximumNumber);
	}
}

// 0x20e7b0 CParticlesEmitter::InitMovementParameters
void CParticlesEmitter::InitMovementParameters() {
	// locals in the PS2 build (incl. inlined callees):
	// float yaw;
	// float pitch;
	// float speed;
	// float fRandomNumber;
	// MAreal x;
	// int128_t vec1;
	// float result;
	// Hand-written from the asm (0x20e7b0).
	float yaw = this->m_fEmitterYaw + this->m_fEmitterYawVariation * ((maRand() * 2.0f) - 1.0f);
	float pitch = this->m_fEmitterPitch + this->m_fEmitterPitchVariation * ((maRand() * 2.0f) - 1.0f);
	this->m_vEmitterVelocity.fX = -vu0_sin(yaw) * vu0_cos(pitch);
	this->m_vEmitterVelocity.fY = vu0_sin(pitch);
	this->m_vEmitterVelocity.fZ = vu0_cos(pitch) * vu0_cos(yaw);
	float speed = this->m_fEmitterSpeed + this->m_fEmitterSpeedVariation * ((maRand() * 2.0f) - 1.0f);
	this->m_vEmitterVelocity.fZ = this->m_vEmitterVelocity.fZ * speed;
	this->m_vEmitterVelocity.fX = this->m_vEmitterVelocity.fX * speed;
	this->m_vEmitterVelocity.fY = this->m_vEmitterVelocity.fY * speed;
}

// 0x20e8d8 CParticlesEmitter::StartMovingEmitter
void CParticlesEmitter::StartMovingEmitter() {
	// locals in the PS2 build (incl. inlined callees):
	// float yaw;
	// float pitch;
	// float speed;
	// float fRandomNumber;
	// MAreal x;
	// int128_t vec1;
	// float result;
	// Hand-written from the asm (0x20e8d8).
	float yaw = this->m_fEmitterYaw + this->m_fEmitterYawVariation * ((maRand() * 2.0f) - 1.0f);
	float pitch = this->m_fEmitterPitch + this->m_fEmitterPitchVariation * ((maRand() * 2.0f) - 1.0f);
	this->m_vEmitterVelocity.fX = -vu0_sin(yaw) * vu0_cos(pitch);
	this->m_vEmitterVelocity.fY = vu0_sin(pitch);
	this->m_vEmitterVelocity.fZ = vu0_cos(pitch) * vu0_cos(yaw);
	float speed = this->m_fEmitterSpeed + this->m_fEmitterSpeedVariation * ((maRand() * 2.0f) - 1.0f);
	this->m_vEmitterVelocity.fZ = this->m_vEmitterVelocity.fZ * speed;
	this->m_vEmitterVelocity.fX = this->m_vEmitterVelocity.fX * speed;
	this->m_vEmitterVelocity.fY = this->m_vEmitterVelocity.fY * speed;
	this->m_bEmitterIsMoving = true;
}

// 0x20ea08 CParticlesEmitter::Draw
static inline float pe_bits(uint32_t b) { return __builtin_bit_cast(float, b); }
static inline uint8_t pe_byte(const bool &b) { return *(const uint8_t *)&b; }
// MIPS cvt.w.s (truncate toward zero, saturating)
static inline int pe_cvt_w_s(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int)0x80000000;
	return (int)f;
}
static inline float pe_abs(float r) { return r < 0.0f ? r - (r + r) : r; }

void CParticlesEmitter::Draw(struct CAutoPtr_IViewport_int_ pViewport, float fDrawTimeFraction, uint &uiSubstance) {
	// locals in the PS2 build (incl. inlined callees):
	// struct tCParticlesEmitterDraw *pLocals;
	// int i;
	// unsigned int g_uiSeed;
	// unsigned int seed;
	// float result;
	// Hand-written from the asm (0x20ea08). The PS2 keeps these locals in the scratchpad (0x70000000);
	// on PC they are a static struct. Ghidra's operand grouping was wrong in several float expressions
	// (counter + (rate + var*rand), var * (rand * 1/255)): the asm order is used.
	static struct tCParticlesEmitterDraw locals_storage;
	struct tCParticlesEmitterDraw *pLocals = &locals_storage;
	const float k255 = pe_bits(0x3b808080); // 1/255
	const float kPi = pe_bits(0x40490fdb);
	float *R = pLocals->fRandomNumbers;
	pLocals->sParticleGroupInstance.hMaterial.handle_m = 0xffffffff;
	pLocals->sParticleGroupInstance.alpha = 1.0f;
	if (1.0f <= this->m_fEmitterGameTime) {
		do {
			if (pe_byte(this->m_bEmitterIsFollowingAnotherEmitter) == 1) {
				CParticlesEmitter *follow = this->m_pEmitterToFollow;
				if (follow != nullptr) {
					if (this->m_tEmitterType == follow->m_tEmitterType) {
						this->m_vEmitterPosition[0] = follow->m_vEmitterPosition[0];
						this->m_vEmitterPosition[1] = follow->m_vEmitterPosition[1];
					}
				}
			} else if (pe_byte(this->m_bEmitterIsMoving) == 1) {
				float vx = this->m_vEmitterVelocity.fX;
				float vy = this->m_vEmitterVelocity.fY;
				float vz = this->m_vEmitterVelocity.fZ;
				float p1x = this->m_vEmitterPosition[1].fX;
				float p1y = this->m_vEmitterPosition[1].fY;
				float p1z = this->m_vEmitterPosition[1].fZ;
				float ax = this->m_vEmitterAcceleration.fX;
				float ay = this->m_vEmitterAcceleration.fY;
				float az = this->m_vEmitterAcceleration.fZ;
				this->m_vEmitterPosition[0].fX = this->m_vEmitterPosition[0].fX + vx;
				this->m_vEmitterPosition[0].fY = this->m_vEmitterPosition[0].fY + vy;
				this->m_vEmitterPosition[0].fZ = this->m_vEmitterPosition[0].fZ + vz;
				this->m_vEmitterPosition[1].fX = p1x + vx;
				this->m_vEmitterPosition[1].fY = p1y + vy;
				this->m_vEmitterPosition[1].fZ = p1z + vz;
				this->m_vEmitterVelocity.fX = vx + ax;
				this->m_vEmitterVelocity.fY = vy + ay;
				this->m_vEmitterVelocity.fZ = vz + az;
			}
			if (this->m_uiParticlesCurrentNumber == 0) {
				if (65000.0f < this->m_fEmitterCurrentTime) {
					this->m_fEmitterCurrentTime = 0.0f;
				}
			} else if ((int)this->m_uiParticlesMaximumNumber >= 1) {
				int n = 0;
				do {
					float *life = &this->m_pParticlePool[n].fLifeEndTime;
					float v = *life;
					if (0.0f < v) {
						if (v < this->m_fEmitterCurrentTime) {
							*life = 0.0f;
							this->m_uiParticlesCurrentNumber = this->m_uiParticlesCurrentNumber - 1;
						}
					}
					n = n + 1;
				} while (n < (int)this->m_uiParticlesMaximumNumber);
			}
			if (pe_byte(this->m_bEmitterIsEmitting) == 1) {
				uint32_t seed = CParticlesEmitter__Draw__g_uiSeed * 0x19660du + 0x3c6ef35fu;
				pLocals->uiSeed = seed;
				pLocals->uiTemp = (seed & 0x7fffffu) | 0x3f800000u;
				float rnd = pe_bits(pLocals->uiTemp) - 1.5f;
				rnd = rnd + rnd;
				pLocals->fResult = rnd;
				float counter = this->m_fParticlesEmissionCounter +
					(this->m_fParticlesEmittingRate + this->m_fParticlesEmittingRateVariation * rnd);
				this->m_fParticlesEmissionCounter = counter;
				if (1.0f <= counter) {
					pLocals->i = 0;
					if (0 < pe_cvt_w_s(this->m_fParticlesEmissionCounter)) {
						do {
							seed = pLocals->uiSeed;
							uint32_t bits = 0;
							for (int j = 0; j < 38; j++) {
								seed = seed * 0x19660du + 0x3c6ef35fu;
								bits = (seed & 0x7fffffu) | 0x3f800000u;
								float r = pe_bits(bits) - 1.5f;
								r = r + r;
								R[j] = r;
								rnd = r;
							}
							pLocals->uiSeed = seed;
							pLocals->uiTemp = bits;
							pLocals->fResult = rnd;
							if (this->m_uiParticlesCurrentNumber < this->m_uiParticlesMaximumNumber) {
								uint32_t idx = this->m_uiParticlePoolIndex;
								for (;;) {
									idx = idx + 1;
									this->m_uiParticlePoolIndex = idx;
									if (!(idx < this->m_uiParticlesMaximumNumber)) {
										this->m_uiParticlePoolIndex = 0;
									}
									pLocals->uiNewParticleIndex = this->m_uiParticlePoolIndex;
									if (!(this->m_fEmitterCurrentTime < this->m_pParticlePool[pLocals->uiNewParticleIndex].fLifeEndTime)) break;
									idx = this->m_uiParticlePoolIndex;
								}
								if (0.0f < this->m_pParticlePool[pLocals->uiNewParticleIndex].fLifeEndTime) {
									this->m_uiParticlesCurrentNumber = this->m_uiParticlesCurrentNumber - 1;
								}
								pLocals->pParticle = this->m_pParticlePool + pLocals->uiNewParticleIndex;
								tParticlesEmitterType etype = this->m_tEmitterType;
								if (etype == PARTICLES_EMITTER_LINE) {
									pLocals->fLocalRandomNumber = pe_abs(R[3]);
									float lerp = pLocals->fLocalRandomNumber;
									float x = (this->m_vEmitterPosition[1].fX - this->m_vEmitterPosition[0].fX) * lerp + this->m_vEmitterPosition[0].fX;
									float y = (this->m_vEmitterPosition[1].fY - this->m_vEmitterPosition[0].fY) * lerp + this->m_vEmitterPosition[0].fY;
									float z = (this->m_vEmitterPosition[1].fZ - this->m_vEmitterPosition[0].fZ) * lerp + this->m_vEmitterPosition[0].fZ;
									pLocals->fPositionX = x + this->m_vEmitterPositionVariation.fX * R[4];
									pLocals->fPositionY = y + this->m_vEmitterPositionVariation.fY * R[5];
									pLocals->fPositionZ = z + this->m_vEmitterPositionVariation.fZ * R[6];
								} else if (etype == PARTICLES_EMITTER_POINT) {
									pLocals->fPositionX = this->m_vEmitterPosition[0].fX + this->m_vEmitterPositionVariation.fX * R[0];
									pLocals->fPositionY = this->m_vEmitterPosition[0].fY + this->m_vEmitterPositionVariation.fY * R[1];
									pLocals->fPositionZ = this->m_vEmitterPosition[0].fZ + this->m_vEmitterPositionVariation.fZ * R[2];
								} else if (etype == PARTICLES_EMITTER_CIRCLE) {
									float angle = R[7] * kPi;
									memcpy(&pLocals->fLocalRandomNumber, &angle, 4);
									float x = this->m_vEmitterPosition[0].fX + this->m_vEmitterPositionVariation.fX * R[8];
									float y = this->m_vEmitterPosition[0].fY + this->m_vEmitterPositionVariation.fY * R[9];
									float z = this->m_vEmitterPosition[0].fZ + this->m_vEmitterPositionVariation.fZ * R[10];
									float cosO = vu0_cos(this->m_fEmitterOrientation);
									float cosA = vu0_cos(angle);
									x = x + cosO * cosA * this->m_fEmitterDiameter;
									pLocals->fPositionX = x;
									float sinA = vu0_sin(angle);
									y = y + sinA * this->m_fEmitterDiameter;
									pLocals->fPositionY = y;
									float sinO = vu0_sin(this->m_fEmitterOrientation);
									cosA = vu0_cos(angle);
									z = z + sinO * cosA * this->m_fEmitterDiameter;
									pLocals->fPositionZ = z;
								} else if (etype == PARTICLES_EMITTER_QUAD) {
									pLocals->fLocalRandomNumber1 = pe_abs(R[11]);
									pLocals->fLocalRandomNumber2 = pe_abs(R[12]);
									float a = pLocals->fLocalRandomNumber1;
									float b = pLocals->fLocalRandomNumber2;
									pLocals->fPosition1X = (this->m_vEmitterPosition[1].fX - this->m_vEmitterPosition[0].fX) * a + this->m_vEmitterPosition[0].fX;
									pLocals->fPosition1Y = (this->m_vEmitterPosition[1].fY - this->m_vEmitterPosition[0].fY) * a + this->m_vEmitterPosition[0].fY;
									pLocals->fPosition1Z = (this->m_vEmitterPosition[1].fZ - this->m_vEmitterPosition[0].fZ) * a + this->m_vEmitterPosition[0].fZ;
									pLocals->fPosition2X = (this->m_vEmitterPosition[3].fX - this->m_vEmitterPosition[2].fX) * a + this->m_vEmitterPosition[2].fX;
									pLocals->fPosition2Y = (this->m_vEmitterPosition[3].fY - this->m_vEmitterPosition[2].fY) * a + this->m_vEmitterPosition[2].fY;
									pLocals->fPosition2Z = (this->m_vEmitterPosition[3].fZ - this->m_vEmitterPosition[2].fZ) * a + this->m_vEmitterPosition[2].fZ;
									pLocals->fPositionX = (pLocals->fPosition2X - pLocals->fPosition1X) * b + pLocals->fPosition1X + this->m_vEmitterPositionVariation.fX * R[13];
									pLocals->fPositionY = (pLocals->fPosition2Y - pLocals->fPosition1Y) * b + pLocals->fPosition1Y + this->m_vEmitterPositionVariation.fY * R[14];
									pLocals->fPositionZ = (pLocals->fPosition2Z - pLocals->fPosition1Z) * b + pLocals->fPosition1Z + this->m_vEmitterPositionVariation.fZ * R[15];
								}
								if (this->m_tParticlesType == PARTICLES_SPRITE) {
									pLocals->fStartSizeXY = this->m_fParticlesStartSizeVariationXY * R[16];
									pLocals->fStartSizeX = (this->m_fParticlesStartSizeX + pLocals->fStartSizeXY) + this->m_fParticlesStartSizeVariationX * R[17];
									pLocals->fStartSizeY = (this->m_fParticlesStartSizeY + pLocals->fStartSizeXY) + this->m_fParticlesStartSizeVariationY * R[18];
									if (pe_byte(this->m_bParticlesEndSizeEqualStartSize) == 1) {
										pLocals->fEndSizeX = pLocals->fStartSizeX;
										pLocals->fEndSizeY = pLocals->fStartSizeY;
									} else {
										pLocals->fEndSizeXY = this->m_fParticlesEndSizeVariationXY * R[19];
										pLocals->fEndSizeX = (this->m_fParticlesEndSizeX + pLocals->fEndSizeXY) + this->m_fParticlesEndSizeVariationX * R[20];
										pLocals->fEndSizeY = (this->m_fParticlesEndSizeY + pLocals->fEndSizeXY) + this->m_fParticlesEndSizeVariationY * R[21];
									}
								}
								float brR = (float)this->m_fParticlesBrightnessR;
								float brG = (float)this->m_fParticlesBrightnessG;
								float brB = (float)this->m_fParticlesBrightnessB;
								float brRGB = (float)this->m_fParticlesBrightnessRGB;
								float vR = R[23] * k255;
								float vG = R[24] * k255;
								float vB = R[25] * k255;
								float vA = R[26] * k255;
								pLocals->fStartRGB = (float)this->m_fParticlesStartColorVariationRGB * (R[22] * k255);
								pLocals->fStartR = ((((((float)this->m_fParticlesStartColorR * k255 + pLocals->fStartRGB) + (float)this->m_fParticlesStartColorVariationR * vR) * k255) * brR) * k255) * brRGB;
								pLocals->fStartG = ((((((float)this->m_fParticlesStartColorG * k255 + pLocals->fStartRGB) + (float)this->m_fParticlesStartColorVariationG * vG) * k255) * brG) * k255) * brRGB;
								pLocals->fStartB = ((((((float)this->m_fParticlesStartColorB * k255 + pLocals->fStartRGB) + (float)this->m_fParticlesStartColorVariationB * vB) * k255) * brB) * k255) * brRGB;
								pLocals->fStartA = (float)this->m_fParticlesStartColorA * k255 + (float)this->m_fParticlesStartColorVariationA * vA;
								if (pe_byte(this->m_bParticlesEndColorEqualStartColor) == 1) {
									pLocals->fEndR = pLocals->fStartR;
									pLocals->fEndG = pLocals->fStartG;
									pLocals->fEndB = pLocals->fStartB;
									pLocals->fEndA = pLocals->fStartA;
								} else {
									float eR = R[28] * k255;
									float eG = R[29] * k255;
									float eB = R[30] * k255;
									float eA = R[31] * k255;
									pLocals->fEndRGB = (float)this->m_fParticlesEndColorVariationRGB * (R[27] * k255);
									pLocals->fEndR = ((((((float)this->m_fParticlesEndColorR * k255 + pLocals->fEndRGB) + (float)this->m_fParticlesEndColorVariationR * eR) * k255) * brR) * k255) * brRGB;
									pLocals->fEndG = ((((((float)this->m_fParticlesEndColorG * k255 + pLocals->fEndRGB) + (float)this->m_fParticlesEndColorVariationG * eG) * k255) * brG) * k255) * brRGB;
									pLocals->fEndB = ((((((float)this->m_fParticlesEndColorB * k255 + pLocals->fEndRGB) + (float)this->m_fParticlesEndColorVariationB * eB) * k255) * brB) * k255) * brRGB;
									pLocals->fEndA = (float)this->m_fParticlesEndColorA * k255 + (float)this->m_fParticlesEndColorVariationA * eA;
								}
								pLocals->fLifespan = this->m_fParticlesLife + (float)pe_cvt_w_s(this->m_fParticlesLifeVariation * R[32]);
								pLocals->fYaw = this->m_fParticlesYaw + this->m_fParticlesYawVariation * R[33];
								pLocals->fPitch = this->m_fParticlesPitch + this->m_fParticlesPitchVariation * R[34];
								// start direction
								float sinYaw = vu0_sin(pLocals->fYaw);
								float cosPitch = vu0_cos(pLocals->fPitch);
								float dirX = (-sinYaw) * cosPitch;
								float dirY = vu0_sin(pLocals->fPitch);
								cosPitch = vu0_cos(pLocals->fPitch);
								float cosYaw = vu0_cos(pLocals->fYaw);
								float dirZ = cosPitch * cosYaw;
								pLocals->fStartSpeed = this->m_fParticlesStartSpeed + this->m_fParticlesStartSpeedVariation * R[35];
								dirZ = dirZ * pLocals->fStartSpeed;
								dirX = dirX * pLocals->fStartSpeed;
								dirY = dirY * pLocals->fStartSpeed;
								pLocals->StartDirection.fX = dirX;
								pLocals->StartDirection.fY = dirY;
								pLocals->StartDirection.fZ = dirZ;
								// end direction
								sinYaw = vu0_sin(pLocals->fYaw);
								cosPitch = vu0_cos(pLocals->fPitch);
								float endX = (-sinYaw) * cosPitch;
								float endY = vu0_sin(pLocals->fPitch);
								cosPitch = vu0_cos(pLocals->fPitch);
								cosYaw = vu0_cos(pLocals->fYaw);
								float endZ = cosPitch * cosYaw;
								pLocals->fEndSpeed = this->m_fParticlesEndSpeed + this->m_fParticlesEndSpeedVariation * R[36];
								endX = endX * pLocals->fEndSpeed;
								endZ = endZ * pLocals->fEndSpeed;
								endY = endY * pLocals->fEndSpeed;
								pLocals->EndDirection.fX = endX;
								pLocals->EndDirection.fY = endY;
								pLocals->EndDirection.fZ = endZ;
								// PS2 FPU: x/0 clamps to +-max (lifespan 0)
								pLocals->fAccelerationX = (endX - dirX) / pLocals->fLifespan + this->m_vParticlesAcceleration.fX;
								pLocals->fAccelerationY = (endY - dirY) / pLocals->fLifespan + this->m_vParticlesAcceleration.fY;
								pLocals->fAccelerationZ = (endZ - dirZ) / pLocals->fLifespan + this->m_vParticlesAcceleration.fZ;
								float startTime = this->m_fEmitterCurrentTime;
								if (pe_byte(this->m_bEmitterIsBeingMovedExternally) != 0) {
									startTime = startTime + this->m_fEmitterGameTime;
								}
								pLocals->fStartTime = startTime;
								this->m_uiParticlesCurrentNumber = this->m_uiParticlesCurrentNumber + 1;
								tParticlesType ptype = this->m_tParticlesType;
								if (ptype == PARTICLES_SPRITE) {
									struct SParticle &p = pLocals->sParticleSprite;
									AP_SET4(p.initialPosition.m_Vector, pLocals->fPositionX, pLocals->fPositionY, pLocals->fPositionZ, 0.0f);
									AP_SET4(p.initialVelocity.m_Vector, pLocals->StartDirection.fX, pLocals->StartDirection.fY, pLocals->StartDirection.fZ, 0.0f);
									AP_SET4(p.initialAcceleration.m_Vector, pLocals->fAccelerationX, pLocals->fAccelerationY, pLocals->fAccelerationZ, 0.0f);
									AP_SET4(p.startingEndingSize.m_Vector, pLocals->fStartSizeX, pLocals->fStartSizeY, pLocals->fEndSizeX, pLocals->fEndSizeY);
									AP_SET4(p.startingColour.m_Vector, pLocals->fStartR, pLocals->fStartG, pLocals->fStartB, pLocals->fStartA);
									AP_SET4(p.endingColour.m_Vector, pLocals->fEndR, pLocals->fEndG, pLocals->fEndB, pLocals->fEndA);
									float endTime = pLocals->fStartTime + pLocals->fLifespan;
									p.startingLife = pLocals->fStartTime;
									pLocals->pParticle->fLifeEndTime = endTime;
									p.endingLife = endTime;
									pLocals->sParticleUpdateSprite.nFirstParticle = (int)this->m_uiParticlePoolIndex;
									pLocals->sParticleUpdateSprite.nNumParticles = 1;
									pLocals->sParticleUpdateSprite.hParticleGroup = this->m_hParticleModel;
									pLocals->sParticleUpdateSprite.pParticles = &pLocals->sParticleSprite;
									this->m_pModelContainer.m_pPointer->UpdateParticles(&pLocals->sParticleUpdateSprite);
								} else if (ptype == PARTICLES_LINE) {
									struct SLineParticle &p = pLocals->sParticleLine;
									AP_SET4(p.initialPosition.m_Vector, pLocals->fPositionX, pLocals->fPositionY, pLocals->fPositionZ, 0.0f);
									AP_SET4(p.initialVelocity.m_Vector, pLocals->StartDirection.fX, pLocals->StartDirection.fY, pLocals->StartDirection.fZ, 0.0f);
									AP_SET4(p.initialAcceleration.m_Vector, pLocals->fAccelerationX, pLocals->fAccelerationY, pLocals->fAccelerationZ, 0.0f);
									AP_SET4(p.startingColour.m_Vector, pLocals->fStartR, pLocals->fStartG, pLocals->fStartB, pLocals->fStartA);
									AP_SET4(p.endingColour.m_Vector, pLocals->fEndR, pLocals->fEndG, pLocals->fEndB, pLocals->fEndA);
									float endTime = pLocals->fStartTime + pLocals->fLifespan;
									p.startingLife = pLocals->fStartTime;
									pLocals->pParticle->fLifeEndTime = endTime;
									p.endingLife = endTime;
									p.length = this->m_fParticlesStartSizeX + this->m_fParticlesStartSizeVariationX * R[37];
									pLocals->sParticleUpdateLine.nFirstParticle = (int)this->m_uiParticlePoolIndex;
									pLocals->sParticleUpdateLine.nNumParticles = 1;
									pLocals->sParticleUpdateLine.hParticleGroup = this->m_hParticleModel;
									pLocals->sParticleUpdateLine.pLineParticles = &pLocals->sParticleLine;
									this->m_pModelContainer.m_pPointer->UpdateParticles(&pLocals->sParticleUpdateLine);
								}
							}
							pLocals->i = pLocals->i + 1;
						} while (pLocals->i < pe_cvt_w_s(this->m_fParticlesEmissionCounter));
					}
					this->m_fParticlesEmissionCounter = this->m_fParticlesEmissionCounter - (float)pe_cvt_w_s(this->m_fParticlesEmissionCounter);
				}
				CParticlesEmitter__Draw__g_uiSeed = pLocals->uiSeed;
			}
			float gameTime = this->m_fEmitterGameTime - 1.0f;
			float curTime = this->m_fEmitterCurrentTime + 1.0f;
			this->m_fEmitterGameTime = gameTime;
			this->m_fEmitterCurrentTime = curTime;
		} while (1.0f <= this->m_fEmitterGameTime);
	}
	if (this->m_uiParticlesCurrentNumber != 0) {
		pLocals->sParticleGroupInstance.whichSubstance = (int)uiSubstance;
		pLocals->sParticleGroupInstance.currentTime = this->m_fEmitterCurrentTime + this->m_fEmitterGameTime + fDrawTimeFraction * 0.5f;
		pLocals->sParticleGroupInstance.hParticleGroup = this->m_hParticleModel;
		((CPS2Viewport *)pViewport.m_pPointer)->AddParticleGroupInstance(&pLocals->sParticleGroupInstance);
	}
}

// 0x20fb60 CParticlesEmitter::Reset
void CParticlesEmitter::Reset() {
	// locals in the PS2 build (incl. inlined callees):
	// struct tCParticlesEmitterReset *pLocals;
	// uint128_t t1;
	// uint128_t t2;
	// Hand-written from the asm (0x20fb60). The PS2 keeps these locals in the scratchpad (0x70000000);
	// on PC they are a local struct.
	static struct tCParticlesEmitterReset locals_storage;
	struct tCParticlesEmitterReset *pLocals = &locals_storage;
	this->m_bEmitterIsEmitting = false;
	this->m_bEmitterIsMoving = false;
	this->m_uiParticlesCurrentNumber = 0;
	this->m_fParticlesEmissionCounter = 0.0f;
	this->m_fEmitterGameTime = 0.0f;
	pLocals->sParticle.fLifeEndTime = 0.0f;
	if (this->m_tParticlesType == PARTICLES_SPRITE) {
		struct SParticle &p = pLocals->sParticleSprite;
		memset(&p, 0, 0x60); // the six MAv4 vectors
		p.startingLife = 0.0f;
		p.endingLife = 0.0f;
		pLocals->sParticleUpdateSprite.nNumParticles = 1;
		pLocals->sParticleUpdateSprite.hParticleGroup = this->m_hParticleModel;
		pLocals->sParticleUpdateSprite.pParticles = &pLocals->sParticleSprite;
		pLocals->i = 0;
		if (this->m_uiParticlesMaximumNumber != 0) {
			do {
				this->m_pParticlePool[pLocals->i].fLifeEndTime = pLocals->sParticle.fLifeEndTime;
				pLocals->sParticleUpdateSprite.nFirstParticle = (int)pLocals->i;
				this->m_pModelContainer.m_pPointer->UpdateParticles(&pLocals->sParticleUpdateSprite);
				pLocals->i = pLocals->i + 1;
			} while (pLocals->i < this->m_uiParticlesMaximumNumber);
		}
	} else if (this->m_tParticlesType == PARTICLES_LINE) {
		struct SLineParticle &p = pLocals->sParticleLine;
		memset(&p, 0, 0x50); // the five MAv4 vectors (filled with sParticle.fLifeEndTime == 0)
		p.length = 0.0f;
		p.startingLife = 0.0f;
		p.endingLife = 0.0f;
		pLocals->sParticleUpdateLine.hParticleGroup = this->m_hParticleModel;
		pLocals->sParticleUpdateLine.pLineParticles = &pLocals->sParticleLine;
		pLocals->i = 0;
		pLocals->sParticleUpdateLine.nNumParticles = 1;
		if (this->m_uiParticlesMaximumNumber != 0) {
			do {
				this->m_pParticlePool[pLocals->i].fLifeEndTime = pLocals->sParticle.fLifeEndTime;
				pLocals->sParticleUpdateLine.nFirstParticle = (int)pLocals->i;
				this->m_pModelContainer.m_pPointer->UpdateParticles(&pLocals->sParticleUpdateLine);
				pLocals->i = pLocals->i + 1;
			} while (pLocals->i < this->m_uiParticlesMaximumNumber);
		}
	}
}

// 0x20fdb0 CParticlesEmitter::~CParticlesEmitter
CParticlesEmitter::~CParticlesEmitter() {
  if (this->m_pParticlePool != nullptr) {
    free_dbg(this->m_pParticlePool);
    this->m_pParticlePool = nullptr;
  }
  return;
}

