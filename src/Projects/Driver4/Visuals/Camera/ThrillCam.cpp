// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Visuals/Camera/ThrillCam.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Visuals/Camera/ThrillCam.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// 0x2a3cc8 camera::CreateThrillCam
struct ICamera *camera__CreateThrillCam(struct CAutoPtr_const_IVehicle_int_ piVehicle, float fZoom, float fBlur, float fSpeedMultiplier, float fVerticalOffset) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_IVehicleSpecification_int_ piVehicleSpecification;
	// float fDistance;
	// struct MAv4 pos;
	// MAreal z;
	// uint128_t t2;
	// uint128_t t1;
	// MAreal result;
	// creator_function_return_type p;
	IVehicle *vehicle = piVehicle.m_pPointer;
	CAutoPtr_const_IVehicleSpecification_int_ piSpec = vehicle->GetSpecification();
	CAutoPtr_IHandling_int_ piHandling = vehicle->GetHandling();
	CVehicleSpecification *spec = (CVehicleSpecification *)piSpec.m_pPointer;
	float tweak[4];
	uint32 bits0 = spec->GetHandlingParams()->m_TweakVals[0xf8].data;
	uint32 bits1 = spec->GetHandlingParams()->m_TweakVals[0xf9].data;
	uint32 bits2 = spec->GetHandlingParams()->m_TweakVals[0xfa].data;
	memcpy(&tweak[0], &bits0, 4);
	memcpy(&tweak[1], &bits1, 4);
	memcpy(&tweak[2], &bits2, 4);
	tweak[3] = 0.0f;
	float camPos[4], offset[4];
	memcpy(camPos, &spec->m_CameraPositions[1], 16);
	for (int i = 0; i < 4; i++) offset[i] = vu0_add(camPos[i], tweak[i]);
	float sum = vu0_add(vu0_add(vu0_add(vu0_mul(offset[0], offset[0]), vu0_mul(offset[1], offset[1])), vu0_mul(offset[2], offset[2])), vu0_mul(offset[3], offset[3]));
	float fDistance = sqrtf(fabsf(sum)) * 6.0f;  // PS2 FPU: sqrt of |x|
	MAv4 pos = vehicle->GetPosition();
	MAm4 matrix = vehicle->GetMatrix();
	float matrixF[16];
	memcpy(matrixF, &matrix, sizeof(matrixF));
	MAv4 forward;
	memcpy(&forward, &matrixF[8], 16);
	MAv4 velocity = vehicle->GetVelocity();
	PHobject *ignore = static_cast<IHandlingInternal *>(piHandling.m_pPointer)->GetPhysicsObject();
	MAv4 placed = camera__AutoPlaceCamera(pos, forward, velocity, fDistance, ignore, EAutoPlaceCamera_IgnoreSmashables);
	CTrackingCamera *camera = (CTrackingCamera *)hamster__CreateObject(EFactoryType_Camera_Tracking);
	hamster__GetFactoryName(EFactoryType_Camera_Tracking);
	CAutoPtr_const_IGetPosition_int_ piInterest;
	CAutoPtr_const_ILodHint_int_ piLOD;
	piInterest.m_pPointer = vehicle ? static_cast<IGetPosition *>(vehicle) : nullptr;
	piLOD.m_pPointer = vehicle ? static_cast<ILodHint *>(vehicle) : nullptr;
	return camera->Initialise(placed, piInterest, fZoom, fBlur, fSpeedMultiplier, fVerticalOffset, piLOD, ELodHint_AlwaysHigh, 1);
}

// 0x2a3eb8 camera::CreateCharacterThrillCam
struct ICamera *camera__CreateCharacterThrillCam(struct CAutoPtr_const_ICharacter_int_ piCharacter, float fZoom, float fBlur, float fSpeedMultiplier, float fVerticalOffset) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 pos;
	// uint128_t t1;
	// uint128_t t2;
	// creator_function_return_type p;
	ICharacter *character = piCharacter.m_pPointer;
	MAv4 pos = character->GetPosition();
	MAm4 matrix = character->GetMatrix();
	float matrixF[16];
	memcpy(matrixF, &matrix, sizeof(matrixF));
	MAv4 forward;
	memcpy(&forward, &matrixF[8], 16);
	float zero[4] = {0.0f, 0.0f, 0.0f, 0.0f};
	MAv4 velocity;
	memcpy(&velocity, zero, 16);
	MAv4 placed = camera__AutoPlaceCamera(pos, forward, velocity, 8.0f, nullptr, EAutoPlaceCamera_IgnoreSmashables);
	CTrackingCharacterCamera *camera = (CTrackingCharacterCamera *)hamster__CreateObject(EFactoryType_Camera_Tracking_Character);
	hamster__GetFactoryName(EFactoryType_Camera_Tracking_Character);
	CAutoPtr_const_ILodHint_int_ piLOD;
	piLOD.m_pPointer = character ? static_cast<ILodHint *>(character) : nullptr;
	return camera->Initialise(placed, piCharacter, fZoom, fBlur, fSpeedMultiplier, fVerticalOffset, piLOD, ELodHint_AlwaysHigh, 1);
}

