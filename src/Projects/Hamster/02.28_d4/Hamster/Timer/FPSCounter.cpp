// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_d4/Hamster/Timer/FPSCounter.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Timer/FPSCounter.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3cb9e8 CFPSCounter::~CFPSCounter
CFPSCounter::~CFPSCounter() {

  return;
}

// 0x3cba18 CFPSCounter::Initialise
void CFPSCounter::Initialise() {
  this->Reset();
  return;
}

// 0x3cba38 CFPSCounter::Reset
void CFPSCounter::Reset() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 t;
  (this->m_nLastFPSTime).time_ = AP_COP0_COUNT();
  this->m_nNumberOfFrames = 0;
  this->m_nPreviousNumberOfFrames = 0;
  this->m_fCurrentFPS = 0.0f;
  return;
}

// 0x3cba50 CFPSCounter::FramePassed
void CFPSCounter::FramePassed() {
	// locals in the PS2 build (incl. inlined callees):
	// float fDuration;
	// int nNumberOfFrames;
	// uint32 t;
  int iVar1;
  float fDuration;
  
  iVar1 = this->m_nNumberOfFrames + 1;
  this->m_nNumberOfFrames = iVar1;
  fDuration = (float)(int32_t)(uint32_t)(AP_COP0_COUNT() - (this->m_nLastFPSTime).time_) * BITCAST(float, 0x31690453u);
  if (0.5f <= fDuration) {
    (this)->Reset();
    this->m_nPreviousNumberOfFrames = iVar1;
    this->m_fPreviousDuration = fDuration;
  }
  if (this->m_nPreviousNumberOfFrames != 0) {
    iVar1 = iVar1 + this->m_nPreviousNumberOfFrames;
    fDuration = fDuration + this->m_fPreviousDuration;
  }
  this->m_fCurrentFPS = (float)iVar1 / fDuration;
  return;
}

// 0x3cbb18 CFPSCounter::GetFPS
float CFPSCounter::GetFPS() {
  return this->m_fCurrentFPS;
}

