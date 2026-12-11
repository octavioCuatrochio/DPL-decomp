// STATUS: PORTED untested: 0x2993e8(PS2 crashed on every random input: null vehicle pointers; reviewed by hand against asm twice)
// bucket: manual   PS2 file: Projects/Driver4/Visuals/Camera/CarSpecificationCamera.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Visuals/Camera/CarSpecificationCamera.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <string.h>

// 0x2993e8 camera::CreateCarSpecificationCamera
struct ICamera *camera__CreateCarSpecificationCamera(struct CAutoPtr_const_IVehicle_int_ piVehicle, EFXType camera_type) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 matOffset;
	// EFXType i;
	// MAreal z;
	// uint128_t t2;
	// uint128_t t1;
	// creator_function_return_type p;
	struct MAm4 matOffset;
	AP_SET4(matOffset.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(matOffset.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
	AP_SET4(matOffset.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
	AP_SET4(matOffset.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
	IVehicleSpecification *spec = piVehicle.m_pPointer->GetSpecification().m_pPointer;
	float *position = AP_F4(matOffset.m_Matrix.col[3]);
	if (camera_type == FX_CAMERA_CHASE) {
		uint32 d0 = spec->GetHandlingParams()->m_TweakVals[0xf8].data;
		uint32 d1 = spec->GetHandlingParams()->m_TweakVals[0xf9].data;
		uint32 d2 = spec->GetHandlingParams()->m_TweakVals[0xfa].data;
		float offset[4] = { vu0_from_bits(d0), vu0_from_bits(d1), vu0_from_bits(d2), 0.0f };
		const float *camera = AP_F4(spec->m_CameraPositions[1].m_Vector);
		for (int l = 0; l < 4; l++) position[l] = vu0_add(camera[l], offset[l]);
	} else {
		const float *wheel = AP_F4((&spec->m_WheelPositions[0])[camera_type + FX_ENGINE].m_Vector);
		for (int l = 0; l < 4; l++) position[l] = wheel[l];
	}
	if (camera_type != FX_CAMERA_FIRST) {
		AP_F4(matOffset.m_Matrix.col[2])[2] = -1.0f;
		AP_F4(matOffset.m_Matrix.col[0])[0] = -1.0f;
	}
	CMatrixOffsetCamera *created = (CMatrixOffsetCamera *)hamster__CreateObject(EFactoryType_Camera_MatrixOffset);
	hamster__GetFactoryName(EFactoryType_Camera_MatrixOffset);
	IGetMatrix *attach = (piVehicle.m_pPointer != nullptr) ? (IGetMatrix *)(IMovingObject *)piVehicle.m_pPointer : nullptr;
	return created->Initialise(attach, matOffset);
}

