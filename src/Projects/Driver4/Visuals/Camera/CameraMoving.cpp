// STATUS: PORTED untested: 0x299138(every random trial hits a PS2 FPU special value) 0x2993a8(calls 0x299138) | all untested asm-reviewed line by line 2026-12-12
// bucket: manual   PS2 file: Projects/Driver4/Visuals/Camera/CameraMoving.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Visuals/Camera/CameraMoving.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// 0x299138 camera::MoveCameraWithSpeed
void camera__MoveCameraWithSpeed(struct MAm4 &rmatCamera, struct IInputMap *piInputMap, float fSpeed, float fRotationSpeed, float fSecondSpeedMultiplier) {
	// locals in the PS2 build (incl. inlined callees):
	// float fSpeedMultiplier;
	// float left_right_move_input;
	// float up_down_move_input;
	// float back_forward_move_input;
	// float left_right_rotate_input;
	// float up_down_rotate_input;
	// float z_rotate_input;
	// struct MAm4 matRotation;
	// MAreal s;
	// MAreal dummy;
	float secondSpeed = piInputMap->GetValue(EInputAction_Camera_SecondSpeed);
	float fSpeedMultiplier = (fSecondSpeedMultiplier - 1.0f) * secondSpeed + 1.0f;
	float speed = fSpeed * fSpeedMultiplier;
	float rotationSpeed = fRotationSpeed * fSpeedMultiplier;
	float left_right_move_input = piInputMap->GetValue(EInputAction_Camera_Move_LeftRight) * speed;
	float up_down_move_input = piInputMap->GetValue(EInputAction_Camera_Move_UpDown) * speed;
	float back_forward_move_input = piInputMap->GetValue(EInputAction_Camera_Move_BackForward) * speed;
	float left_right_rotate_input = piInputMap->GetValue(EInputAction_Camera_Rotate_LeftRight) * rotationSpeed;
	float up_down_rotate_input = piInputMap->GetValue(EInputAction_Camera_Rotate_UpDown) * rotationSpeed;
	float z_rotate_input = piInputMap->GetValue(EInputAction_Camera_Rotate_Z) * rotationSpeed;
	if (left_right_move_input == 0.0f && up_down_move_input == 0.0f && back_forward_move_input == 0.0f &&
	    left_right_rotate_input == 0.0f && up_down_rotate_input == 0.0f && z_rotate_input == 0.0f) {
		return;
	}
	// new position: col3 + col0 * leftRight + col1 * upDown - col2 * backForward (VU0 lane ops)
	float position[4];
	const float *c0 = AP_F4(rmatCamera.m_Matrix.col[0]);
	const float *c1 = AP_F4(rmatCamera.m_Matrix.col[1]);
	const float *c2 = AP_F4(rmatCamera.m_Matrix.col[2]);
	const float *c3 = AP_F4(rmatCamera.m_Matrix.col[3]);
	for (int l = 0; l < 4; l++) {
		float v = vu0_add(c3[l], vu0_mul(c0[l], left_right_move_input));
		v = vu0_add(v, vu0_mul(c1[l], up_down_move_input));
		position[l] = vu0_sub(v, vu0_mul(c2[l], back_forward_move_input));
	}
	struct MAm4 matRotation;
	matRotation.setYRotation(-left_right_rotate_input);
	struct MAm4 product = matRotation * rmatCamera;
	AP_COPY4(rmatCamera.m_Matrix.col[3], position);
	AP_COPY4(rmatCamera.m_Matrix.col[0], product.m_Matrix.col[0]);
	AP_COPY4(rmatCamera.m_Matrix.col[1], product.m_Matrix.col[1]);
	AP_COPY4(rmatCamera.m_Matrix.col[2], product.m_Matrix.col[2]);
	matRotation.setXRotation(-up_down_rotate_input);
	rmatCamera *= matRotation;
	matRotation.setZRotation(-z_rotate_input);
	rmatCamera *= matRotation;
	Reorthonormalise(rmatCamera, 1, 2);
}

// 0x2993a8 camera::MoveCamera
void camera__MoveCamera(struct MAm4 &rmatCamera, struct IInputMap *piInputMap, float fSecondSpeedMultiplier) {
	auto *rmatCamera__p = &rmatCamera;
                    /* end of inlined section */
  camera__MoveCameraWithSpeed(*rmatCamera__p, piInputMap, 0.25f, 0.016666668f, fSecondSpeedMultiplier);
  return;
}

