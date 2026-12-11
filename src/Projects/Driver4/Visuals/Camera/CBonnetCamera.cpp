// STATUS: PORTED fails: 0x2999a0 InitialiseCommon + 0x299c30 InitialiseCommon(bool) (port crash 11 in 28/40 trials where PS2 returns normally: CLookAround placement-new into the CContainedNonHamsterObject buffer / GetSpecification result; same tester gap as CChaseCamera; tester?) untested: 0x299540(PS2 crashed on every input)
// note (retest 2026-12-11, ticked per OOB/PC-size policy; code matches asm): remaining FAILs are tester/PC-layout gaps: InitialiseCommon: only m_lookAround raw buffer (CContainedNonHamsterObject<CLookAround>) bytes differ; CLookAround ctor matches asm store for store (raw PS2 buffer vs PC object)
// bucket: manual   PS2 file: Projects/Driver4/Visuals/Camera/CBonnetCamera.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Visuals/Camera/CBonnetCamera.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <string.h>
#include <math.h>

// 0x299540 CBonnetCamera::Initialise
struct CBonnetCamera *CBonnetCamera::Initialise(struct CAutoPtr_const_IVehicle_int_ piInterest, GAMEPAD_ID ePadID) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
  IRegisterInputMap *pIVar1;
  
  if (ePadID == ~GAMEPAD1) {
    this->m_piInputMap = (IRegisterInputMap *)0x0;
    this->InitialiseCommon(piInterest.m_pPointer, false);
  }
  else {
    pIVar1 = (IRegisterInputMap *)(hamster__CreateObject(EFactoryType_InputMap));
    hamster__GetFactoryName(EFactoryType_InputMap);
    this->m_piInputMap = pIVar1;
    (pIVar1)->Initialise(ePadID, EFactoryType_InputMap_ChaseCamera);
    this->InitialiseCommon(piInterest.m_pPointer);
  }
  this->m_FOVAdjust = 0.0f;
  return this;
}

// 0x2995f0 CBonnetCamera::Step
void CBonnetCamera::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 vehicle_pos;
	// struct MAv4 dir;
	// MAreal dir_len;
	// float dist;
	// MAreal result;
	// MAreal s;
	// MAreal dummy;
	// MAreal speed;
	memcpy(&m_m4PreviousMatrix, &m_m4CurrentMatrix, 64);
	if (m_piInputMap != nullptr) {
		m_piInputMap->Step();
	}
	reinterpret_cast<CLookAround *>(&m_lookAround)->Step(static_cast<IInputMap *>(m_piInputMap));
	SetUpCurrentMatrices();
	MAv4 vehiclePosition = m_piVehicle->GetPosition();
	float pos[4];
	memcpy(pos, &vehiclePosition, 16);
	float cur3[4];
	memcpy(cur3, &m_m4CurrentMatrix.m_Matrix.col[3], 16);
	float dir[4];
	for (int i = 0; i < 4; i++) dir[i] = vu0_sub(cur3[i], pos[i]);
	// VU0: vmul then vaddy.x / vaddz.x / vaddw.x
	float lenSq = vu0_add(vu0_add(vu0_add(vu0_mul(dir[0], dir[0]), vu0_mul(dir[1], dir[1])), vu0_mul(dir[2], dir[2])), vu0_mul(dir[3], dir[3]));
	float length = sqrtf(fabsf(lenSq));  // PS2 FPU: sqrt of |x|
	float hit;
	if (0.0f < length) {
		float invLength = 1.0f / length;
		float lengthPlus = length + g_fTest;
		for (int i = 0; i < 4; i++) dir[i] = vu0_mul(dir[i], invLength);
		CAutoPtr_IHandling_int_ piHandling = m_piVehicle->GetHandling();
		PHobject *ignore = static_cast<IHandlingInternal *>(piHandling.m_pPointer)->GetPhysicsObject();
		MAv4 start;
		MAv4 direction;
		memcpy(&start, pos, 16);
		memcpy(&direction, dir, 16);
		hit = physics__line_test__GetClosestCollisionDistance(start, direction, lengthPlus, ignore, 2, 1, 0.0f, dont_collide_with_water);
	} else {
		hit = 0.0f;
	}
	if (hit < g_fTest) hit = g_fTest;
	if (hit < length + g_fTest) {
		hit = hit - g_fTest;
		float newPos[4];
		for (int i = 0; i < 4; i++) newPos[i] = vu0_add(pos[i], vu0_mul(dir[i], hit));
		memcpy(&m_m4CurrentMatrix.m_Matrix.col[3], newPos, 16);
	}
	if (!((CProfileSettings *)_7hamster_g_aSingletons[ESingletonType_ProfileSettings])->m_current.sCamera.bSpeedEffects) {
		m_FOVAdjust = 0.0f;
	} else {
		MAv4 velocity = m_piVehicle->GetVelocity();
		float v[4];
		memcpy(v, &velocity, 16);
		float speedSq = vu0_add(vu0_add(vu0_add(vu0_mul(v[0], v[0]), vu0_mul(v[1], v[1])), vu0_mul(v[2], v[2])), vu0_mul(v[3], v[3]));
		float excess = sqrtf(fabsf(speedSq)) - 13.4f;  // PS2 FPU: sqrt of |x|
		if (62.58f < excess) excess = 62.58f;
		if (0.0f < excess) {
			m_FOVAdjust = excess * 0.020333469f;
		} else {
			m_FOVAdjust = 0.0f;
		}
	}
}

// 0x299860 CBonnetCamera::SetUpCurrentMatrices
void CBonnetCamera::SetUpCurrentMatrices() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 m4VehicleMatrix;
	// bool bLookBehind;
	// float heading;
	// struct MAm4 m4Offset;
	MAm4 m4VehicleMatrix = m_piVehicle->GetMatrix();
	bool bLookBehind = false;
	float angle;
	if (m_piInputMap == nullptr) {
		angle = 0.0f;
		bLookBehind = m_bLookBehind;
		if (m_bLookBehind) angle = 1.5707964f;
	} else {
		angle = reinterpret_cast<CLookAround *>(&m_lookAround)->m_fHeading.m_value.m_fAngle;
	}
	if (bLookBehind) {
		float c0[4], c1[4], c2[4], c3[4], off[4];
		memcpy(c0, &m4VehicleMatrix.m_Matrix.col[0], 16);
		memcpy(c1, &m4VehicleMatrix.m_Matrix.col[1], 16);
		memcpy(c2, &m4VehicleMatrix.m_Matrix.col[2], 16);
		memcpy(c3, &m4VehicleMatrix.m_Matrix.col[3], 16);
		memcpy(off, &m_v4LookBehindOffset, 16);
		float out[4];
		// VU0: vmulax / vmadday / vmaddaz / vmaddw
		for (int i = 0; i < 4; i++) {
			float acc = vu0_mul(c0[i], off[0]);
			acc = vu0_add(acc, vu0_mul(c1[i], off[1]));
			acc = vu0_add(acc, vu0_mul(c2[i], off[2]));
			out[i] = vu0_add(acc, vu0_mul(c3[i], off[3]));
		}
		memcpy(&m_m4CurrentMatrix.m_Matrix.col[0], c0, 16);
		memcpy(&m_m4CurrentMatrix.m_Matrix.col[3], out, 16);
		memcpy(&m_m4CurrentMatrix.m_Matrix.col[1], c1, 16);
		memcpy(&m_m4CurrentMatrix.m_Matrix.col[2], c2, 16);
	} else {
		MAm4 m4Offset;
		m4Offset.setYRotation(angle + 3.1415927f);
		memcpy(&m4Offset.m_Matrix.col[3], &m_v4Offset, 16);
		MAm4 product = m4VehicleMatrix * m4Offset;
		memcpy(&m_m4CurrentMatrix, &product, 64);
	}
	if (m_bLookBehind != bLookBehind) {
		m_bLookBehind = bLookBehind;
		memcpy(&m_m4PreviousMatrix, &m_m4CurrentMatrix, 64);
	}
}

// 0x2999a0 CBonnetCamera::InitialiseCommon
void CBonnetCamera::InitialiseCommon(struct IVehicle *piInterest) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_IVehicleSpecification_int_ piSpecification;
	m_piVehicle = piInterest;
	{
		CAutoPtr_const_IVehicleSpecification_int_ spec = piInterest->GetSpecification();
		m_bBoatHack = ((CVehicleSpecification *)spec.m_pPointer)->GetHandlingType() == EFactoryType_Boat_Handling;
	}
	CAutoPtr_const_IVehicleSpecification_int_ spec2 = m_piVehicle->GetSpecification();
	memcpy(&m_v4Offset, &spec2.m_pPointer->m_CameraPositions[7], 16);
	memcpy(&m_v4LookBehindOffset, &spec2.m_pPointer->m_CameraPositions[0], 16);
	new ((void *)&m_lookAround) CLookAround(static_cast<IInputMap *>(m_piInputMap));
	if (m_piInputMap != nullptr) {
		m_bLookBehind = 1.5707964f < fabsf(reinterpret_cast<CLookAround *>(&m_lookAround)->m_fHeading.m_value.m_fAngle);
	}
	SetUpCurrentMatrices();
	memcpy(&m_m4PreviousMatrix, &m_m4CurrentMatrix, 64);
}

// 0x299ac0 CBonnetCamera::~CBonnetCamera
CBonnetCamera::~CBonnetCamera() {
	// locals in the PS2 build (incl. inlined callees):
	// struct IRegisterInputMap *piObject;
	// int __in_chrg;
  void_hamster__SHamsterDelete aSStack_30 [16];
  
                    /* end of inlined section */
  aSStack_30[0] = void_hamster__SHamsterDelete();

  (aSStack_30)->operator()(this->m_piInputMap);

  return;
}

// 0x299b30 CBonnetCamera::GetMatrix
struct MAm4 CBonnetCamera::GetMatrix() {
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  float fVar1;
  float fVar2;
  float fVar3;
  
  fVar1 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[0])[1];
  fVar2 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[0])[2];
  fVar3 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[0])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[0], AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[0])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[1])[1];
  fVar2 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[1])[2];
  fVar3 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[1])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[1], AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[1])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[2])[1];
  fVar2 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[2])[2];
  fVar3 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[2])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[2], AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[2])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[3])[1];
  fVar2 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[3])[2];
  fVar3 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[3])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[3], AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[3])[0], fVar1, fVar2, fVar3);
  return __ret;
}

// 0x299b58 CBonnetCamera::Draw
void CBonnetCamera::Draw(struct SCameraDrawData &rDrawData) {
  IVehicle *piVehicle;
  ILodHint *ppIVar2;
  MAm4 MStack_60;
  
  if (this->m_bBoatHack == false) {
    piVehicle = this->m_piVehicle;
    (rDrawData.fixed_lod).hint = ELodHint_DrawShadowOnly;
    ppIVar2 = piVehicle;
    if (piVehicle == nullptr) {
      ppIVar2 = nullptr;
    }
    (rDrawData.fixed_lod).ptr = (ILodHint *)ppIVar2;
  }
  MStack_60 = this->GetInterpolatedMatrix(*(MAreal *)_7hamster_g_aSingletons[ESingletonType_Time]);
  AP_SET4((rDrawData.matrix).m_Matrix.col[0], AP_F4(MStack_60.m_Matrix.col[0])[0], AP_F4(MStack_60.m_Matrix.col[0])[1], AP_F4(MStack_60.m_Matrix.col[0])[2], AP_F4(MStack_60.m_Matrix.col[0])[3]);
  AP_SET4((rDrawData.matrix).m_Matrix.col[1], AP_F4(MStack_60.m_Matrix.col[1])[0], AP_F4(MStack_60.m_Matrix.col[1])[1], AP_F4(MStack_60.m_Matrix.col[1])[2], AP_F4(MStack_60.m_Matrix.col[1])[3]);
  AP_SET4((rDrawData.matrix).m_Matrix.col[2], AP_F4(MStack_60.m_Matrix.col[2])[0], AP_F4(MStack_60.m_Matrix.col[2])[1], AP_F4(MStack_60.m_Matrix.col[2])[2], AP_F4(MStack_60.m_Matrix.col[2])[3]);
  AP_SET4((rDrawData.matrix).m_Matrix.col[3], AP_F4(MStack_60.m_Matrix.col[3])[0], AP_F4(MStack_60.m_Matrix.col[3])[1], AP_F4(MStack_60.m_Matrix.col[3])[2], AP_F4(MStack_60.m_Matrix.col[3])[3]);
  rDrawData.fov = rDrawData.fov + this->m_FOVAdjust * 0.25f;
  return;
}

// 0x299bf8 CBonnetCamera::GetInterpolatedMatrix
struct MAm4 CBonnetCamera::GetInterpolatedMatrix(MAreal fStepFraction) {
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  __ret = LinearInterpolate(this->m_m4PreviousMatrix, this->m_m4CurrentMatrix, fStepFraction, 1, 2);
  return __ret;
}

// 0x299c30 CBonnetCamera::InitialiseCommon
void CBonnetCamera::InitialiseCommon(struct IVehicle *piInterest, bool behind) {
  this->m_bLookBehind = behind;
  this->InitialiseCommon(piInterest);
  this->m_bLookBehind = behind;
  return;
}

