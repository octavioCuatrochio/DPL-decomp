// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Visuals/Camera/CThrillCamTM.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Visuals/Camera/CThrillCamTM.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x29dde8 CThrillCamTM::InitialiseCommon
void CThrillCamTM::InitialiseCommon(struct CAutoPtr_const_IVehicle_int_ piVehicle, float fSpeed, float fBlur) {
  bool bVar1;
  ICamera *camera__CreateThrillCam2;
  
  camera__CreateThrillCam2 = camera__CreateThrillCam(piVehicle,2.0f,0.0f,1.0f,0.5f);
  (this->m_piCamera).m_pPointer = camera__CreateThrillCam2;
  this->m_piVehicle = piVehicle.m_pPointer;
  this->m_fDesiredSpeed = fSpeed;
  this->m_fDesiredMotionBlur = fBlur;
  this->m_fCurrentSpeed = fSpeed;
  this->m_fPreviousSpeed = fSpeed;
  this->m_fCurrentMotionBlur = fBlur;
  this->m_fPreviousMotionBlur = fBlur;
  bVar1 = ((CGameOverlayManager *)(_7hamster_g_aSingletons[ESingletonType_GameOverlayManager]))->m_bShowOverlays;
  this->m_bOverlaysEnabled = bVar1;
  if (bVar1 != false) {
    ((CGameOverlayManager *)(_7hamster_g_aSingletons[ESingletonType_GameOverlayManager]))->EnableOverlays(false);
    ((CGameOverlayManager *)(_7hamster_g_aSingletons[ESingletonType_GameOverlayManager]))->EnableOverheadMap(false);
  }
  return;
}

// 0x29dee8 CThrillCamTM::~CThrillCamTM
CThrillCamTM::~CThrillCamTM() {
	// locals in the PS2 build (incl. inlined callees):
	// struct void_hamster__SHamsterDelete d;
	// int __in_chrg;
  void_hamster__SHamsterDelete d;

  if (this->m_bOverlaysEnabled != false) {
    ((CGameOverlayManager *)(_7hamster_g_aSingletons[ESingletonType_GameOverlayManager]))->EnableOverheadMap(true);
    ((CGameOverlayManager *)(_7hamster_g_aSingletons[ESingletonType_GameOverlayManager]))->EnableOverlays(true);
  }
  d = void_hamster__SHamsterDelete();
  (&d)->operator()((this->m_piCamera).m_pPointer);

  return;
}

// 0x29df80 CThrillCamTM::Initialise
struct IThrillCamTM *CThrillCamTM::Initialise(struct CAutoPtr_const_IVehicle_int_ piVehicle, float fPressure) {
  float fSpeed;
  float fBlur;
  
  this->InitialiseProfileData();
  fSpeed = this->GetSpeedFromPressure(fPressure);
  fBlur = this->GetBlurFromPressure(fPressure);
  this->InitialiseCommon(piVehicle, fSpeed, fBlur);
  return (IThrillCamTM *)this;
}

// 0x29dff8 CThrillCamTM::Initialise
struct IThrillCamTM *CThrillCamTM::Initialise(struct CAutoPtr_const_IVehicle_int_ piVehicle, float fPlaybackSpeed, float fBlur) {
  this->InitialiseProfileData();
  this->InitialiseCommon(piVehicle, fPlaybackSpeed, fBlur);
  return (IThrillCamTM *)this;
}

// 0x29e058 CThrillCamTM::SetPressure
void CThrillCamTM::SetPressure(float fPressure) {
  float fSpeed;
  float fBlur;
  
  fSpeed = this->GetSpeedFromPressure(fPressure);
  fBlur = this->GetBlurFromPressure(fPressure);
  this->SetSpeedAndBlur(fSpeed, fBlur);
  return;
}

// 0x29e0b0 CThrillCamTM::SetSpeedAndBlur
void CThrillCamTM::SetSpeedAndBlur(float fSpeed, float fBlur) {
  this->m_fDesiredMotionBlur = fBlur;
  this->m_fDesiredSpeed = fSpeed;
  return;
}

// 0x29e0c0 CThrillCamTM::GetMatrix
struct MAm4 CThrillCamTM::GetMatrix() {
	// PS2: forwards to the wrapped camera's GetMatrix (virtual, vtable slot 4), returning its matrix by value
	return this->m_piCamera.m_pPointer->GetMatrix();
}

// 0x29e100 CThrillCamTM::Step
void CThrillCamTM::Step() {
  ICamera *pIVar1;
  float fCurrentMotionBlur;
  float fCurrentSpeed;
  
  fCurrentSpeed = this->m_fCurrentSpeed;
  fCurrentMotionBlur = this->m_fCurrentMotionBlur;
  this->m_fPreviousSpeed = fCurrentSpeed;
  this->m_fPreviousMotionBlur = fCurrentMotionBlur;
  pIVar1 = (this->m_piCamera).m_pPointer;
  this->m_fCurrentSpeed = fCurrentSpeed + (this->m_fDesiredSpeed - fCurrentSpeed) * 0.1f;
  this->m_fCurrentMotionBlur = fCurrentMotionBlur + (this->m_fDesiredMotionBlur - fCurrentMotionBlur) * 0.1f;
  (pIVar1)->Step();
  return;
}

// 0x29e170 CThrillCamTM::Draw
void CThrillCamTM::Draw(struct SCameraDrawData &rDrawData) {
	auto *rDrawData__p = &rDrawData;
  ICamera *pIVar1;
  MAreal MVar3;
  MAreal t;
  
  pIVar1 = (this->m_piCamera).m_pPointer;
  (pIVar1)->Draw(*(rDrawData__p));
  t = *(MAreal *)_7hamster_g_aSingletons[0x25];
  MVar3 = LinearInterpolate(this->m_fPreviousMotionBlur,this->m_fCurrentMotionBlur,t);
  rDrawData__p->blur = MVar3;
  MVar3 = LinearInterpolate(this->m_fPreviousSpeed,this->m_fCurrentSpeed,t);
  rDrawData__p->speed_multiplier = MVar3;
  return;
}

// 0x29e1f0 CThrillCamTM::InitialiseProfileData
void CThrillCamTM::InitialiseProfileData() {
  this->m_fProfileMotionBlur = ((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->m_current.sCamera.fThrillCamMotionBlur;
  this->m_bProfilePressure = (*(char *)&((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->m_current.sCamera.bThrillCamPressureSensitive) != '\0';
  return;
}

// 0x29e218 CThrillCamTM::GetBlurFromPressure
float CThrillCamTM::GetBlurFromPressure(float fPressure) {
  float fVar1;
  
  fVar1 = this->m_fProfileMotionBlur;
  if (this->m_bProfilePressure != false) {
    fVar1 = fVar1 * (1.0f - fPressure);
  }
  return fVar1;
}

// 0x29e240 CThrillCamTM::GetSpeedFromPressure
float CThrillCamTM::GetSpeedFromPressure(float fPressure) {
  float fVar1;
  
  fVar1 = 1.0f;
  if (this->m_bProfilePressure != false) {
    fVar1 = 1.0f - (1.0f - fPressure) * 0.8f;
  }
  return fVar1;
}

