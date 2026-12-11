// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Visuals/Camera/NitrosCameraEffect.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Visuals/Camera/NitrosCameraEffect.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include "fuz_inline.h"

// VU0 vrsqrt Q = 1 / sqrt(|x|), one rounding toward zero, clamped to the VU max
static inline float vu0RsqrtQ(float x) {
	double r = 1.0 / __builtin_sqrt(__builtin_fabs((double)x));
	if (r >= 3.4028234663852886e38) return 3.4028234663852886e38f;
	float f = (float)r;
	if (__builtin_fabs((double)f) > r) f = __builtin_nextafterf(f, 0.0f);
	return f;
}

static inline void nitrosZeroCamShift(NitrosCameraEffect *self) {
	AP_SET4(self->m_CamShift.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
}

// 0x2a30c0 NitrosCameraEffect::NitrosCameraEffect
NitrosCameraEffect::NitrosCameraEffect() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  bool bVar1;
  float FOVShift;
  int iVar3;
  
  iVar3 = 2;
  do {
    bVar1 = iVar3 != -1;
    iVar3 = iVar3 + -1;
  } while (bVar1);
  iVar3 = 2;
  do {
    bVar1 = iVar3 != -1;
    iVar3 = iVar3 + -1;
  } while (bVar1);
  this->m_FOVShift = 0.0f;
  FOVShift = this->m_FOVShift;
  this->m_POIShift = 1.0f;
  this->m_RumbleVal = FOVShift;
  AP_SET4((this->m_CamShift).m_Vector, FOVShift * 1.0f, FOVShift * 1.0f, FOVShift * 1.0f, 0.0f);
  this->m_currentState = ENitrosEffectStage_Finished;
  AP_SET4((this->m_CamShift).m_Vector, FOVShift * 1.0f, FOVShift * 1.0f, FOVShift * 1.0f, 0.0f);
  this->m_NumEffects = 0;
}

// 0x2a3168 NitrosCameraEffect::Update
ENitrosEffectStage NitrosCameraEffect::Update(bool NitroIsRunning) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int numExhausts;
	// struct CAutoPtr_IVehicle_int_ playersvehicle;
	// MAreal result;
	// struct MAm4 ivehiclemat;
	// unsigned int i;
	// uint index;
	// uint128_t t1;
	// uint128_t t2;
	// float result;
	// int128_t vec1;
	// MAreal dummy;
	// Hand-written from the asm (0x2a3168)
	IVehicle *vehicle = nullptr;
	unsigned int numExhausts = 0;
	IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem])->GetPlayer((EPlayer)0);
	if (player == nullptr) {
		this->m_NumEffects = 0;
	} else {
		CCharacter *character = player->GetCharacter().m_pPointer;
		vehicle = character->GetVehicle().m_pPointer;
		if (vehicle == nullptr) {
			this->m_NumEffects = 0;
		} else {
			IMovingObject *moving = static_cast<IMovingObject *>(vehicle);
			MAv4 velocity = moving->GetVelocity();
			const float *v = AP_F4(velocity.m_Vector);
			float len2 = ((v[0] * v[0] + v[1] * v[1]) + v[2] * v[2]) + v[3] * v[3];
			if (0.1f < __builtin_sqrtf(__builtin_fabsf(len2))) {
				MAm4 ivehiclemat = moving->GetMatrix();
				numExhausts = vehicle->GetSpecification().m_pPointer->m_nExhausts;
				for (unsigned int i = 0; i < 4; i++) {
					MAm4 &nitro = this->m_NitroMatrix[i];
					this->m_prevNitroMatrixPos[i].m_Vector = nitro.m_Matrix.col[3];
					nitro = ivehiclemat;
					MAm4 mat = moving->GetMatrix();
					const float *e = AP_F4(vehicle->GetSpecification().m_pPointer->m_Exhausts[i].pos.m_Vector);
					float *c3 = AP_F4(nitro.m_Matrix.col[3]);
					for (int l = 0; l < 4; l++)
						c3[l] = ((AP_F4(mat.m_Matrix.col[0])[l] * e[0] + AP_F4(mat.m_Matrix.col[1])[l] * e[1]) + AP_F4(mat.m_Matrix.col[2])[l] * e[2]) + AP_F4(mat.m_Matrix.col[3])[l] * e[3];
					mat = moving->GetMatrix();
					for (int l = 0; l < 4; l++) {
						float back = ((AP_F4(mat.m_Matrix.col[0])[l] * 0.0f + AP_F4(mat.m_Matrix.col[1])[l] * 0.0f) + AP_F4(mat.m_Matrix.col[2])[l] * -0.1f) + AP_F4(mat.m_Matrix.col[3])[l] * 0.0f;
						c3[l] = c3[l] + back;
					}
				}
			}
			this->m_NumEffects = 0;
		}
	}
	if (!NitroIsRunning) {
		nitrosZeroCamShift(this);
		int state = (int)this->m_currentState;
		if (state < 4) {
			if (state > 0) this->m_currentState = ENitrosEffectStage_Relax;
			else if (state != 0) this->m_currentState = ENitrosEffectStage_Relax;
		} else if (state != 4) {
			this->m_currentState = ENitrosEffectStage_Relax;
		} else {
			this->m_FOVShift = this->m_FOVShift - 0.004166667f;
			if (this->m_FOVShift <= 0.0f) this->m_FOVShift = 0.0f;
			this->m_POIShift = this->m_POIShift + 0.0020833334f;
			if (1.0f <= this->m_POIShift) this->m_POIShift = 1.0f;
			if (this->m_POIShift == 1.0f && this->m_FOVShift == 0.0f) this->m_currentState = ENitrosEffectStage_Finished;
		}
		return this->m_currentState;
	}
	this->m_NumEffects = numExhausts;
	if (!((CProfileSettings *)_7hamster_g_aSingletons[ESingletonType_ProfileSettings])->m_current.sCamera.bSpeedEffects)
		return this->m_currentState;
	switch ((unsigned int)this->m_currentState) {
	case ENitrosEffectStage_Finished:
	case ENitrosEffectStage_Relax:
		this->m_currentState = ENitrosEffectStage_Start;
		nitrosZeroCamShift(this);
		// fall through
	case ENitrosEffectStage_Start: {
		if (vehicle == nullptr) break;
		float speed = static_cast<IMovingObject *>(vehicle)->GetSpeed();
		if (!(5.0f < speed)) break;
		this->m_FOVShift = this->m_FOVShift + 0.008333334f;
		if (!(0.2f <= this->m_FOVShift)) break;
		this->m_FOVShift = 0.2f;
		this->m_currentState = ENitrosEffectStage_Catchup;
		HamsterRandomClass &rnd = *(HamsterRandomClass *)_7hamster_g_aSingletons[ESingletonType_LifeSystemRandom];
		uint32 r1 = fuz_inline::hamster_uint32(rnd);
		uint32 r2 = fuz_inline::hamster_uint32(rnd);
		uint32 r3 = fuz_inline::hamster_uint32(rnd);
		AP_SET4(this->m_Rumble.m_Vector, (float)(r1 % 360u), (float)(r2 % 360u), (float)(r3 % 360u), 0.0f);
		break;
	}
	case ENitrosEffectStage_Catchup: {
		float *r = AP_F4(this->m_Rumble.m_Vector);
		r[0] = r[0] + 3.0f;
		r[1] = r[1] - 3.0f;
		r[2] = r[2] + 2.0f;
		float *c = AP_F4(this->m_CamShift.m_Vector);
		c[0] = vu0_sin(r[0]);
		c[1] = vu0_sin(r[1]);
		c[2] = vu0_sin(r[2]);
		c[3] = 0.0f;
		float poi = this->m_POIShift;
		float k = (poi - 0.85f) * 0.6666667f;
		float len2 = ((c[0] * c[0] + c[1] * c[1]) + c[2] * c[2]) + c[3] * c[3];
		float q = vu0RsqrtQ(len2);
		for (int l = 0; l < 4; l++) c[l] = (c[l] * q) * k;
		poi = poi - 0.0020833334f;
		this->m_POIShift = poi;
		if (poi <= 0.9f) {
			this->m_currentState = ENitrosEffectStage_Maintain;
			this->m_POIShift = 0.9f;
		}
		break;
	}
	default:   // Maintain and out-of-range states
		nitrosZeroCamShift(this);
		break;
	}
	return this->m_currentState;
}

// 0x2a3918 NitrosCameraEffect::Draw
void NitrosCameraEffect::Draw(struct CAutoPtr_IViewport_int_ piViewport, float step_fraction) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SStaticInstance instance;
	// uint128_t t1;
	// uint128_t t2;
	// unsigned int i;
	// unsigned int nContainerID;
	// unsigned int nId;
	// float fraction;
	// MAreal t;
	// MAint dummy;
	// Hand-written from the asm (0x2a3918)
	SStaticInstance instance;
	AP_SET4(instance.colour.m_Vector, 1.0f, 1.0f, 1.0f, 0.0f);
	instance.whichSubstance = 0;
	instance.hModel.handle_m = 0xcccccccc;
	instance.roomMask = 1;
	instance.distanceFromCamera = 0.0f;
	for (unsigned int i = 0; i < this->m_NumEffects; i++) {
		PI_HANDLE handle = ((CGadgetHandler *)_7hamster_g_aSingletons[ESingletonType_GadgetHandler])->GetGadgetModelHandle(99);
		const MAm4 &nitro = this->m_NitroMatrix[i];
		instance.mtxWorldTransform.m_Matrix.col[0] = nitro.m_Matrix.col[0];
		instance.mtxWorldTransform.m_Matrix.col[1] = nitro.m_Matrix.col[1];
		instance.mtxWorldTransform.m_Matrix.col[2] = nitro.m_Matrix.col[2];
		instance.mtxWorldTransform.m_Matrix.col[3] = nitro.m_Matrix.col[3];
		unsigned int h = handle.handle_m;
		instance.hModel.handle_m = (((h & 0xffff) >> 10) << 16) | (h & 0x3ff);
		instance.eLOD = (ELodType)30;
		instance.fAlpha = 1.0f;
		instance.roomMask = 0xffffffff;
		const float *prev = AP_F4(this->m_prevNitroMatrixPos[i].m_Vector);
		float *c3 = AP_F4(instance.mtxWorldTransform.m_Matrix.col[3]);
		for (int l = 0; l < 4; l++) c3[l] = (prev[l] * 1.0f - prev[l] * step_fraction) + c3[l] * step_fraction;
		((CPS2Viewport *)(piViewport.m_pPointer))->AddStaticInstance(&instance);
	}
}

// 0x2a3bc0 NitrosCameraEffect::GetFOVShift
float NitrosCameraEffect::GetFOVShift() {
  if ((*(char *)&((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->m_current.sCamera.bSpeedEffects) == '\0') {
    return 0.0f;
  }
  return this->m_FOVShift;
}

// 0x2a3bf0 NitrosCameraEffect::GetPOIShift
float NitrosCameraEffect::GetPOIShift() {
  if ((*(char *)&((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->m_current.sCamera.bSpeedEffects) == '\0') {
    return 1.0f;
  }
  return this->m_POIShift;
}

