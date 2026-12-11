// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Visuals/Camera/ExplosionCameraEffect.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Visuals/Camera/ExplosionCameraEffect.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// 0x29f550 ExplosionCameraEffect::Calculate
bool ExplosionCameraEffect::Calculate(float timeElapsed, struct MAm4 &addativeCameraMatrix) {
	// locals in the PS2 build (incl. inlined callees):
	// float scale;
	// float maxdeflection;
	// struct MAm4 temp;
	// float maxmove;
	// MAreal x;
	// float result;
	// int128_t vec1;
	float timeRemaining = this->m_timeRemaining - timeElapsed;
	this->m_timeRemaining = timeRemaining;
	if (timeRemaining <= 0.0f) {
		this->m_zRandom = 0.0f;
		this->m_running = false;
		this->m_timeRemaining = 0.0f;
		this->m_totalTime = 0.0f;
		this->m_violence = 0.0f;
		this->m_blur = 0.0f;
		this->m_xRandom = 0.0f;
		this->m_yRandom = 0.0f;
		return false;
	}
	float scale = timeRemaining / this->m_totalTime;
	if (1.0f < scale) scale = 1.0f;
	this->m_blur = scale;
	float step = timeElapsed * 30.0f;
	float newY = this->m_yRandom + step;
	float newX = this->m_xRandom + step;
	this->m_yRandom = newY;
	this->m_xRandom = newX;
	// addativeCameraMatrix = identity; temp = scratch (VU0 register shuffles of vf0 on the PS2)
	struct MAm4 temp;
	AP_SET4(addativeCameraMatrix.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(addativeCameraMatrix.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
	AP_SET4(addativeCameraMatrix.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
	AP_SET4(addativeCameraMatrix.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(temp.m_Matrix.col[0], 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(temp.m_Matrix.col[1], 0.0f, 0.0f, 1.0f, 0.0f);
	AP_SET4(temp.m_Matrix.col[2], 0.0f, 1.0f, 0.0f, 0.0f);
	AP_SET4(temp.m_Matrix.col[3], 1.0f, 0.0f, 0.0f, 0.0f);
	const float maxdeflection = vu0_from_bits(0x3e19999au);   // 0.15f
	addativeCameraMatrix.setXRotation(vu0_sin(this->m_xRandom) * maxdeflection * scale * this->m_violence);
	temp.setYRotation(vu0_sin(this->m_yRandom) * maxdeflection * scale * this->m_violence);
	struct MAm4 product = addativeCameraMatrix * temp;
	AP_COPY4(addativeCameraMatrix.m_Matrix.col[0], product.m_Matrix.col[0]);
	AP_COPY4(addativeCameraMatrix.m_Matrix.col[1], product.m_Matrix.col[1]);
	AP_COPY4(addativeCameraMatrix.m_Matrix.col[2], product.m_Matrix.col[2]);
	AP_COPY4(addativeCameraMatrix.m_Matrix.col[3], product.m_Matrix.col[3]);
	const float maxmove = vu0_from_bits(0x3dcccccdu);   // 0.1f
	float *col3 = AP_F4(addativeCameraMatrix.m_Matrix.col[3]);
	col3[0] = vu0_sin(this->m_xRandom) * maxmove * scale * this->m_violence;
	col3[3] = 1.0f;
	col3[1] = vu0_sin(this->m_yRandom) * maxmove * scale * this->m_violence;
	return true;
}

// 0x29f768 ExplosionCameraEffect::Running
bool ExplosionCameraEffect::Running() {
                    /* end of inlined section */
  return this->m_running;
}

// 0x29f770 ExplosionCameraEffect::Reset
bool ExplosionCameraEffect::Reset() {
  this->m_zRandom = 0.0f;
  this->m_running = false;
  this->m_timeRemaining = 0.0f;
  this->m_totalTime = 0.0f;
  this->m_violence = 0.0f;
  this->m_blur = 0.0f;
  this->m_xRandom = 0.0f;
  this->m_yRandom = 0.0f;
  return true;
}

// 0x29f798 ExplosionCameraEffect::ExplosionCameraEffect
ExplosionCameraEffect::ExplosionCameraEffect() {
  this->m_running = false;
  this->m_timeRemaining = 0.0f;
  this->m_violence = 0.0f;
  this->m_blur = 0.0f;
  this->m_xRandom = 0.0f;
  this->m_yRandom = 0.0f;
  this->m_zRandom = 0.0f;
}

// 0x29f7c0 ExplosionCameraEffect::Initilize
bool ExplosionCameraEffect::Initilize(float time, float violence, float blur) {
  this->m_running = true;
  this->m_violence = violence;
  this->m_timeRemaining = time * 1.15f;
  this->m_blur = blur;
  this->m_xRandom = 90.0f;
  this->m_yRandom = -90.0f;
  this->m_zRandom = 0.0f;
  this->m_totalTime = time;
  return true;
}

