// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/InputOutput/MotionBlur/LifeNode_MotionBlur.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/InputOutput/MotionBlur/LifeNode_MotionBlur.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c0680 CLifeNode_MotionBlur::~CLifeNode_MotionBlur
CLifeNode_MotionBlur::~CLifeNode_MotionBlur() {

  this->OnDisable();

  return;
}

// 0x1c06c8 CLifeNode_MotionBlur::OnInitialise
void CLifeNode_MotionBlur::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
	// locals in the PS2 build (incl. inlined callees):
	int flags = 0;
	CLifePropertyStream *ps = propertiesStream.m_pPointer;
	ps->GetScalar((char *)"Blur", this->m_motionBlur);
	if (1.0f < this->m_motionBlur || this->m_motionBlur < -0.01f) {
		this->m_motionBlur = 0.6f;
	}
	ps->GetScalar((char *)"Field of View Adjustment", this->m_FOV_Adjust);
	if (1.0f < this->m_FOV_Adjust) {
		this->m_FOV_Adjust = 1.0f;
	} else if (this->m_FOV_Adjust < 0.0f) {
		this->m_FOV_Adjust = 0.0f;
	}
	ps->GetFlags((char *)"Flags", flags);
	this->m_includeInitialFail = (flags >> 3) & 1;
	this->m_singleShot = flags & 1;
	this->m_includeInitialSuccess = (flags >> 2) & 1;
}

// 0x1c07e8 CLifeNode_MotionBlur::OnEnable
void CLifeNode_MotionBlur::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// float fovAdjust;
	// float blur;
  GameCamera *pGVar1;
  
  wireToFire = eWire_Success;
  pGVar1 = GameCamera::GetInstance();
  if (pGVar1 == nullptr) {
    enabled = false;
  }
  else {
    pGVar1 = GameCamera::GetInstance();
    pGVar1->m_FOVAdjust = this->m_FOV_Adjust;
    pGVar1 = GameCamera::GetInstance();
    pGVar1->m_blur = this->m_motionBlur;
    pGVar1 = GameCamera::GetInstance();
    pGVar1->m_ignoringBlur = true;
    enabled = false;
  }
  return;
}

// 0x1c0850 CLifeNode_MotionBlur::OnDisable
void CLifeNode_MotionBlur::OnDisable() {
  return;
}

// 0x1c0858 CLifeNode_MotionBlur::OnUpdate
int CLifeNode_MotionBlur::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  return 1;
}

