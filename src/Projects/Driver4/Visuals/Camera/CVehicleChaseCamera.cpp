// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Visuals/Camera/CVehicleChaseCamera.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Visuals/Camera/CVehicleChaseCamera.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// 0x29eb88 CVehicleChaseCamera::CVehicleChaseCamera
CVehicleChaseCamera::CVehicleChaseCamera(struct CAutoPtr_IVehicle_int_ piInterest) {
  // PS2: the vtable pointer store (CVehicleChaseCamera_virtual_table) has no PC equivalent.
  m_piInterest = piInterest;
  MAm4 vehicleMatrix = piInterest.m_pPointer->GetMatrix();
  m_settings.m_piVehicle = piInterest;
  memcpy(&m_heading, &vehicleMatrix.m_Matrix.col[2], 16);
  m_settings.defaultSettings = Temporary_CChaseCameraSettings::GetSettings(piInterest);
  m_oldSettings = m_settings.defaultSettings;
  m_nBlend = 0;
  MAv4 position = piInterest.m_pPointer->GetPosition();
  m_camera.m_settings = m_oldSettings;
  m_camera.SetupCurrentCameraMatrix(position, m_heading);
  m_camera.m_matPreviousMatrix = m_camera.m_matCurrentMatrix;
  if (ABS(AP_F4(m_heading.m_Vector)[1]) < 0.99f) {
    m_headingLastValid = m_heading;
  } else {
    AP_SET4(m_headingLastValid.m_Vector, 0.0f, 0.0f, 1.0f, 0.0f);
  }
  prev_accel = 0.0f;
  prev_pos = m_piInterest.m_pPointer->GetPosition();
  prev_speed = 0.0f;
  m_FOVAdjust = 0.0f;
  UpdatePreviousVelocity();
}

// 0x29ed10 CVehicleChaseCamera::Step
void CVehicleChaseCamera::Step() {
  SChaseCameraSettings blendedSettings;
  blendedSettings.fIgnoreRadius = 0.0f;  // PS2: uninitialised stack word, copied as-is
  if (m_nBlend != 0) {
    unsigned int blendLeft = m_nBlend - 1;
    m_nBlend = blendLeft;
    float cosine = vu0_cos((float)blendLeft * 0.013089971f);
    float t = (1.0f - cosine) * 0.5f;
    blendedSettings.fDistance = LinearInterpolate(m_settings.defaultSettings.fDistance, m_oldSettings.fDistance, t);
    blendedSettings.fHeight = LinearInterpolate(m_settings.defaultSettings.fHeight, m_oldSettings.fHeight, t);
    blendedSettings.fLookAtOffset = LinearInterpolate(m_settings.defaultSettings.fLookAtOffset, m_oldSettings.fLookAtOffset, t);
    m_camera.m_settings = blendedSettings;
    if (m_nBlend == 0) {
      m_oldSettings = blendedSettings;
    }
  }
  MAv4 position = m_piInterest.m_pPointer->GetPosition();
  float *pos = AP_F4(position.m_Vector);
  float *oldPos = AP_F4(prev_pos.m_Vector);
  float dx = pos[0] - oldPos[0];
  float dy = pos[1] - oldPos[1];
  float dz = pos[2] - oldPos[2];
  float dw = pos[3] - oldPos[3];
  float speed = __builtin_sqrtf(dx * dx + dy * dy + dz * dz + dw * dw);
  if (speed < 0.05f) speed = 0.0f;
  float accel = speed - prev_speed;
  if (-0.06f < accel) accel = 0.0f;
  if (accel < prev_accel) prev_accel = accel;
  float smoothed = LinearInterpolate(prev_accel, accel, 0.2f);
  prev_accel = smoothed;
  prev_speed = speed;
  // PS2 FPU: sqrt of a negative gives sqrt(|x|)
  float scale = __builtin_sqrtf(__builtin_fabsf(-smoothed));
  float *vel = AP_F4(prev_vel.m_Vector);
  prev_pos = position;
  MAv4 newPosition;
  float *np = AP_F4(newPosition.m_Vector);
  for (int i = 0; i < 4; i++) np[i] = pos[i] + vel[i] * scale * 2.0f;
  if (((CProfileSettings *)_7hamster_g_aSingletons[ESingletonType_ProfileSettings])->m_current.sCamera.bSpeedEffects == false) {
    m_FOVAdjust = 0.0f;
  } else {
    MAv4 velocity = m_piInterest.m_pPointer->GetVelocity();
    float *v = AP_F4(velocity.m_Vector);
    float fov = __builtin_sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2] + v[3] * v[3]) - 13.4f;
    if (62.58f < fov) fov = 62.58f;
    if (0.0f < fov) {
      m_FOVAdjust = fov * 0.020333469f;
    } else {
      m_FOVAdjust = 0.0f;
    }
  }
  if (ABS(AP_F4(m_heading.m_Vector)[1]) < 0.99f) {
    m_camera.Step(newPosition, m_heading);
  } else {
    m_camera.Step(newPosition, m_headingLastValid);
  }
  UpdatePreviousVelocity();
}

// 0x29f050 CVehicleChaseCamera::UpdatePreviousVelocity
void CVehicleChaseCamera::UpdatePreviousVelocity() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 vel;
	// MAreal result;
  IVehicle *pIVar1;
  MAv4 MVar3;
  float MVar3_x;
  float MVar3_y;
  float MVar3_z;
  float MVar3_w;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  
  fVar8 = 1.0f;
  fVar11 = 0.0f;
  fVar10 = 0.0f;
  fVar9 = 0.0f;
  pIVar1 = (this->m_piInterest).m_pPointer;
  MVar3 = (pIVar1)->GetVelocity()
  ;
  MVar3_x = AP_F4(MVar3.m_Vector)[0];
  MVar3_y = AP_F4(MVar3.m_Vector)[1];
  MVar3_z = AP_F4(MVar3.m_Vector)[2];
  MVar3_w = AP_F4(MVar3.m_Vector)[3];
  if (0.01f < SQRT(MVar3_x * MVar3_x + MVar3_y * MVar3_y + MVar3_z * MVar3_z + MVar3_w * MVar3_w)) {
    fVar8 = fVar8 / SQRT(MVar3_x * MVar3_x + MVar3_y * MVar3_y + MVar3_z * MVar3_z + MVar3_w * MVar3_w);
    AP_SET4((this->prev_vel).m_Vector, MVar3_x * fVar8, MVar3_y * fVar8, MVar3_z * fVar8, MVar3_w * fVar8);
  }
  else {
    AP_SET4((this->prev_vel).m_Vector, fVar9 - fVar9, fVar10 - fVar10, fVar11 - fVar11, fVar8 - fVar8);
  }
  return;
}

// 0x29f100 CVehicleChaseCamera::~CVehicleChaseCamera
CVehicleChaseCamera::~CVehicleChaseCamera() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CVehicleChaseCamera *pToCopy;
	// struct CVehicleChaseCamera *from;
	// struct CVehicleChaseCamera *p;
	// struct IVehicleObserver *from;

  return;
}

// 0x29f130 CVehicleChaseCamera::GetPOIAdjust
MAreal CVehicleChaseCamera::GetPOIAdjust() {
                    /* end of inlined section */
  return this->m_FOVAdjust * 0.13f + 1.0f;
}

// 0x29f158 CVehicleChaseCamera::GetFOVAdjust
MAreal CVehicleChaseCamera::GetFOVAdjust() {
  return this->m_FOVAdjust * 0.25f;
}

// 0x29f170 CVehicleChaseCamera::SetHeading
void CVehicleChaseCamera::SetHeading(MAv4ref heading) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal x;
  float heading_y;
  float heading_z;
  float heading_w;
  
  if (ABS(AP_F4((this->m_heading).m_Vector)[1]) < 0.99f) {
    heading_y = AP_F4((this->m_heading).m_Vector)[1];
    heading_z = AP_F4((this->m_heading).m_Vector)[2];
    heading_w = AP_F4((this->m_heading).m_Vector)[3];
    AP_SET4((this->m_headingLastValid).m_Vector, AP_F4((this->m_heading).m_Vector)[0], heading_y, heading_z, heading_w);
  }
  AP_COPY4((this->m_heading).m_Vector, heading.m_Vector);
  return;
}

// 0x29f1a8 CVehicleChaseCamera::GetMatrix
struct MAm4 &CVehicleChaseCamera::GetMatrix() {
  return (this->m_camera).m_matCurrentMatrix;
}

// 0x29f1b0 CVehicleChaseCamera::Notify
void CVehicleChaseCamera::Notify(struct CAutoPtr_const_IVehicle_int_ unused0) {
  (*(uint32_t *)&this->m_nBlend) = 0xf0;
  return;
}

