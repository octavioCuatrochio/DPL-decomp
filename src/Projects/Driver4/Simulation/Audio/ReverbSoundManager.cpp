// STATUS: PORTED untested: 0x220528(PS2 crashes on every random header: offsetReverbSound is garbage; reviewed by hand)
// bucket: manual   PS2 file: Projects/Driver4/Simulation/Audio/ReverbSoundManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Audio/ReverbSoundManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x220528 CReverbSoundManager::Initialise
void CReverbSoundManager::Initialise(struct SGameSoundHeader *pHeader) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SReverb *pRev;
	// PS2 asm: no header -> REVERB_None and zero depths. Otherwise the reverb block is at header + offsetReverbSound
	// (offset 0 -> NULL): words {mode, depth, delay, feedback}. Then the depth slew is reset and SetReverb runs.
	if (pHeader == nullptr) {
		this->m_defaultDepth = 0.0f;
		this->m_defaultReverb = REVERB_None;
		float fVar3 = this->m_defaultDepth;
		this->m_currentReverb = REVERB_None;
		this->m_defaultFeedback = fVar3;
		this->m_currentDelay = fVar3;
		this->m_defaultDelay = fVar3;
	}
	else {
		const uint32 *pRev = (const uint32 *)((char *)&pHeader->headerID + pHeader->offsetReverbSound);
		if (pHeader->offsetReverbSound == 0) {
			pRev = nullptr;
		}
		EReverbMode EVar1 = (EReverbMode)(int32)pRev[0];
		this->m_defaultReverb = EVar1;
		this->m_currentReverb = EVar1;
		this->m_defaultDepth = BITCAST(float, pRev[1]);
		float fVar3 = BITCAST(float, pRev[2]);
		this->m_defaultDelay = fVar3;
		this->m_currentDelay = fVar3;
		fVar3 = BITCAST(float, pRev[3]);
		this->m_defaultFeedback = fVar3;
	}
	this->m_currentFeedback = this->m_defaultFeedback;
	(this->m_currentDepth).target = 0.0f;
	float fFeedback = this->m_currentFeedback;
	EReverbMode EVar1 = this->m_currentReverb;
	float fVar3 = this->m_currentDelay;
	(this->m_currentDepth).decStep = 0.05f;
	(this->m_currentDepth).maxVal = 1.0f;
	(this->m_currentDepth).value = 0.0f;
	(this->m_currentDepth).incStep = 0.05f;
	(this->m_currentDepth).minVal = 0.0f;
	((CSound *)(_7hamster_g_aSingletons[ESingletonType_Sound]))->SetReverb(EVar1, (this->m_currentDepth).target, fVar3, fFeedback);
}

// 0x2205f0 CReverbSoundManager::Step
void CReverbSoundManager::Step(MAv4ref camera, uint32 loadBalance) {
	// locals in the PS2 build (incl. inlined callees):
	// float depth;
	// float delay;
	// float feedback;
	// float t;
  bool bVar1;
  CNumberSlew *currentDepth;
  float fVar3;
  float fVar4;
  float fVar5;
  float defaultFeedback;
  
  if (loadBalance != 0) {
    return;
  }
  fVar5 = this->m_defaultDepth;
  fVar4 = this->m_defaultDelay;
  defaultFeedback = this->m_defaultFeedback;
  if (this->m_defaultReverb == this->m_currentReverb) {
    fVar3 = (this->m_currentDepth).minVal;
    if (fVar3 <= fVar5) {
      fVar3 = (this->m_currentDepth).maxVal;
      if (fVar3 < fVar5) goto LAB_002206c8;
      (this->m_currentDepth).target = fVar5;
    }
    else {
      (this->m_currentDepth).target = fVar3;
    }
  }
  else {
    fVar3 = (this->m_currentDepth).minVal;
    if ((this->m_currentDepth).value <= 0.0001f) {
      this->m_currentReverb = this->m_defaultReverb;
      this->m_currentDelay = fVar4;
      this->m_currentFeedback = defaultFeedback;
      if (fVar3 <= fVar5) {
        fVar3 = (this->m_currentDepth).maxVal;
        if (fVar5 <= fVar3) {
          (this->m_currentDepth).target = fVar5;
        }
        else {
          (this->m_currentDepth).target = fVar3;
        }
      }
      else {
LAB_002206c8:
        (this->m_currentDepth).target = fVar3;
      }
    }
    else if (fVar3 <= 0.0f) {
      fVar5 = (this->m_currentDepth).maxVal;
      if (0.0f <= fVar5) {
        (this->m_currentDepth).target = 0.0f;
      }
      else {
        (this->m_currentDepth).target = fVar5;
      }
    }
    else {
      (this->m_currentDepth).target = fVar3;
    }
  }
  fVar5 = (this->m_currentDepth).value;
  if (fVar5 == (this->m_currentDepth).target) {
    if (this->m_currentDelay == fVar4) {
      if (this->m_currentFeedback == defaultFeedback) {
        return;
      }
      fVar5 = (this->m_currentDepth).value;
      goto LAB_00220714;
    }
    fVar3 = (this->m_currentDepth).target;
  }
  else {
LAB_00220714:
    fVar3 = (this->m_currentDepth).target;
  }
  currentDepth = &this->m_currentDepth;
  this->m_currentDelay = fVar4;
  this->m_currentFeedback = defaultFeedback;
  if (fVar5 < fVar3) {
    fVar5 = fVar5 + (this->m_currentDepth).incStep;
    bVar1 = fVar3 < fVar5;
    (this->m_currentDepth).value = fVar5;
  }
  else {
    if (fVar5 <= fVar3) {
      fVar4 = currentDepth->value;
      goto LAB_0022076c;
    }
    fVar5 = fVar5 - (this->m_currentDepth).decStep;
    bVar1 = fVar5 < fVar3;
    (this->m_currentDepth).value = fVar5;
  }
  if (bVar1) {
    (this->m_currentDepth).value = fVar3;
  }
  fVar4 = currentDepth->value;
LAB_0022076c:
  fVar5 = (this->m_currentDepth).minVal;
  if (fVar5 <= fVar4) {
    fVar5 = (this->m_currentDepth).maxVal;
    if (fVar5 < fVar4) {
      currentDepth->value = fVar5;
    }
  }
  else {
    currentDepth->value = fVar5;
  }
  ((CSound *)(_7hamster_g_aSingletons[ESingletonType_Sound]))->SetReverb(this->m_currentReverb, (this->m_currentDepth).value, this->m_currentDelay, this->m_currentFeedback);
  return;
}

// 0x2207c0 CReverbSoundManager::PausedStep
void CReverbSoundManager::PausedStep() {
  bool bVar1;
  CNumberSlew *currentDepth;
  float fVar3;
  float fVar4;
  
  fVar3 = (this->m_currentDepth).minVal;
  if (fVar3 <= 0.0f) {
    fVar3 = (this->m_currentDepth).maxVal;
    if (fVar3 < 0.0f) {
      (this->m_currentDepth).target = fVar3;
    }
    else {
      (this->m_currentDepth).target = 0.0f;
    }
  }
  else {
    (this->m_currentDepth).target = fVar3;
  }
  fVar4 = (this->m_currentDepth).value;
  fVar3 = (this->m_currentDepth).target;
  currentDepth = &this->m_currentDepth;
  if (fVar4 == fVar3) {
    return;
  }
  if (fVar4 < fVar3) {
    fVar4 = fVar4 + (this->m_currentDepth).incStep;
    bVar1 = fVar3 < fVar4;
    (this->m_currentDepth).value = fVar4;
  }
  else {
    if (fVar4 <= fVar3) {
      fVar3 = currentDepth->value;
      goto LAB_00220864;
    }
    fVar4 = fVar4 - (this->m_currentDepth).decStep;
    bVar1 = fVar4 < fVar3;
    (this->m_currentDepth).value = fVar4;
  }
  if (bVar1) {
    (this->m_currentDepth).value = fVar3;
  }
  fVar3 = currentDepth->value;
LAB_00220864:
  fVar4 = (this->m_currentDepth).minVal;
  if (fVar4 <= fVar3) {
    fVar4 = (this->m_currentDepth).maxVal;
    if (fVar4 < fVar3) {
      currentDepth->value = fVar4;
    }
  }
  else {
    currentDepth->value = fVar4;
  }
  ((CSound *)(_7hamster_g_aSingletons[ESingletonType_Sound]))->SetReverb(this->m_currentReverb, (this->m_currentDepth).value, this->m_currentDelay, this->m_currentFeedback);
  return;
}

// 0x2208e8 CReverbSoundManager::Release
void CReverbSoundManager::Release() {
  ((CSound *)(_7hamster_g_aSingletons[ESingletonType_Sound]))->SetReverb(REVERB_None, 0.0f, 0.0f, 0.0f);
  return;
}

