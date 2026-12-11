// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_d4/Hamster/Animation/CAdditionalClip.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Animation/CAdditionalClip.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2a7360 CAdditionalClip::SetTimeAlpha
void CAdditionalClip::SetTimeAlpha(MAreal timeAlpha, bool splat) {
  if (!splat) {
    this->m_previousTimeAlpha = this->m_timeAlpha;
  }
  this->m_timeAlpha = timeAlpha;
  if (splat) {
    this->m_previousTimeAlpha = timeAlpha;
  }
  this->m_timeAlphaUpdated = true;
  return;
}

// 0x2a7388 CAdditionalClip::GetTimeAlpha
MAreal CAdditionalClip::GetTimeAlpha() {
  return this->m_timeAlpha;
}

// 0x2a7390 CAdditionalClip::SetBlendAlpha
void CAdditionalClip::SetBlendAlpha(MAreal blendAlpha, bool splat) {
  if (!splat) {
    this->m_previousBlendAlpha = this->m_blendAlpha;
  }
  this->m_blendAlpha = blendAlpha;
  if (splat) {
    this->m_previousBlendAlpha = blendAlpha;
  }
  this->m_blendAlphaUpdated = true;
  return;
}

// 0x2a73b8 CAdditionalClip::GetBlendAlpha
MAreal CAdditionalClip::GetBlendAlpha() {
  return this->m_blendAlpha;
}

// 0x2a73c8 CAdditionalClip::GetClip
struct AnimLib__CAnimClip *CAdditionalClip::GetClip() {
  return this->m_clip;
}

