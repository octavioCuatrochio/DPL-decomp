// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Visuals/Camera/EmbarkationCamera.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Visuals/Camera/EmbarkationCamera.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// 0x29f1c0 camera::CreateDefaultEmbarkationCamera
struct ICamera *camera__CreateDefaultEmbarkationCamera(struct CAutoPtr_const_CCharacter_int_ characterPtr, EVehicleDoor eDoor) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_IVehicle_int_ piVehicle;
	// struct MAv4 vecVehiclePosition;
	// float fAngle;
	// MAreal x;
	// float result;
	// int128_t vec1;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal dummy;
	// MAreal result;
	// creator_function_return_type p;
	CCharacter *character = characterPtr.m_pPointer;
	CAutoPtr_const_IVehicle_int_ piVehicle = character->GetVehicle__c();
	if (piVehicle.m_pPointer == nullptr) {
		piVehicle = character->GetEnteringVehicle__c();
		if (piVehicle.m_pPointer == nullptr) return nullptr;
	}
	IVehicle *vehicle = piVehicle.m_pPointer;
	CAutoPtr_IHandling_int_ piHandling = vehicle->GetHandling();
	float fSide = 2.0f;
	MAv4 vecVehiclePosition = vehicle->GetPosition();
	if (eDoor == EVehicleDoor_FrontRight) fSide = -2.0f;
	MAm4 vehicleMatrix = vehicle->GetMatrix();
	float matrixF[16];
	memcpy(matrixF, &vehicleMatrix, sizeof(matrixF));
	if (matrixF[5] < 0.0f) fSide = -fSide;
	float angle = fSide + vehicle->GetHeading();
	float sinA = vu0_sin(angle);
	float cosA = vu0_cos(angle);
	// vf1 = (sin, 0.2, cos, 0) * 6.0 (VU0 vmulx)
	float dir[4] = {vu0_mul(sinA, 6.0f), vu0_mul(0.2f, 6.0f), vu0_mul(cosA, 6.0f), vu0_mul(0.0f, 6.0f)};
	float sum = vu0_add(vu0_add(vu0_add(vu0_mul(dir[0], dir[0]), vu0_mul(dir[1], dir[1])), vu0_mul(dir[2], dir[2])), vu0_mul(dir[3], dir[3]));
	float length = sqrtf(fabsf(sum));  // PS2 FPU: sqrt of |x|
	float invLength = 1.0f / length;
	float dirUnit[4];
	for (int i = 0; i < 4; i++) dirUnit[i] = vu0_mul(dir[i], invLength);
	PHobject *ignore = static_cast<IHandlingInternal *>(piHandling.m_pPointer)->GetPhysicsObject();
	MAv4 direction;
	memcpy(&direction, dirUnit, 16);
	float hit = physics__line_test__GetClosestCollisionDistance(vecVehiclePosition, direction, length, ignore, 2, 1, 0.0f, dont_collide_with_water);
	float pos[4];
	memcpy(pos, &vecVehiclePosition, 16);
	float camPos[4];
	for (int i = 0; i < 4; i++) camPos[i] = vu0_add(pos[i], vu0_mul(dirUnit[i], hit));
	MAv4 v4Position;
	memcpy(&v4Position, camPos, 16);
	CTrackingCamera *camera = (CTrackingCamera *)hamster__CreateObject(EFactoryType_Camera_Tracking);
	hamster__GetFactoryName(EFactoryType_Camera_Tracking);
	CAutoPtr_const_IGetPosition_int_ piInterest;
	piInterest.m_pPointer = static_cast<IGetPosition *>(character);
	CAutoPtr_const_ILodHint_int_ piLOD;
	piLOD.m_pPointer = character ? static_cast<ILodHint *>(character) : nullptr;
	return camera->Initialise(v4Position, piInterest, 1.0f, 0.0f, 1.0f, 0.0f, piLOD, ELodHint_AlwaysHigh, 1);
}

