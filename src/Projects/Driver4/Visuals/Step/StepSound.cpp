// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Visuals/Step/StepSound.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Visuals/Step/StepSound.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2a4560 visuals_step::StepSound
void visuals_step__StepSound() {
	// locals in the PS2 build (incl. inlined callees):
	// struct GameCamera *pGameCam;
	// struct CAutoPtr_IMovingObject_int_ piInterest;
	// struct MAm4 matrix;
	// struct MAv4 velocity;
	// struct MAv4 last;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal dummy;
	GameCamera *pGameCam = GameCamera::GetInstance();
	if (pGameCam == nullptr) {
		return;
	}
	ICamera *camera = pGameCam->GetCamera().m_pPointer;
	if (camera == nullptr) {
		return;
	}
	IMovingObject *piInterest = pGameCam->GetInterest().m_pPointer;
	MAm4 matrix = camera->GetMatrix();
	MAv4 velocity;
	if (piInterest == nullptr) {
		if (visuals_step__StepSound__last__guard == 0) {
			visuals_step__StepSound__last__guard = 1;
			AP_SET4(visuals_step__StepSound__last.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
		}
		float *pos = AP_F4(matrix.m_Matrix.col[3]);
		float *last = AP_F4(visuals_step__StepSound__last.m_Vector);
		float v0 = (pos[0] - last[0]) * 120.0f;
		float v1 = (pos[1] - last[1]) * 120.0f;
		float v2 = (pos[2] - last[2]) * 120.0f;
		float v3 = (pos[3] - last[3]) * 120.0f;
		AP_COPY4(visuals_step__StepSound__last.m_Vector, matrix.m_Matrix.col[3]);
		AP_SET4(velocity.m_Vector, v0, v1, v2, v3);
	} else {
		velocity = piInterest->GetVelocity();
	}
	((CGameSoundManager *)(_7hamster_g_aSingletons[0x5e]))->SetCameraData(matrix, velocity);
}

