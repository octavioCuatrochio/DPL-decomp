// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Vehicles/Dev/Vehicles/Simulation/Gearbox/CEngineAndGearBox.cpp
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/Simulation/Gearbox/CEngineAndGearBox.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2dfb00 CEngineAndGearBox::Step
void CEngineAndGearBox::Step(MAreal wheelSpeed, MAreal throttle, bool freeToSpin, bool wheelsAreLocked, bool hasDriver) {
	// locals in the PS2 build (incl. inlined callees):
	// float desiredLoad;
  char cVar1;
  bool bVar2;
  MAreal MVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  
  bVar2 = false;
  if (hasDriver) {
    bVar2 = freeToSpin;
  }
  if (wheelsAreLocked) {
    wheelSpeed = 0.0f;
    bVar2 = false;
  }
  this->m_freeToSpin = bVar2;
  this->m_wheelSpeed = wheelSpeed;
  if (throttle < 0.0f) {
    this->m_reverseThrottle = true;
    if ((this->m_config).m_hasReverse == false) {
      throttle = 0.0f;
    }
    else if (this->m_gear != 0) {
      throttle = 0.0f;
    }
  }
  else {
    this->m_reverseThrottle = false;
  }
  if (throttle <= 1.0f) {
    if (throttle < -1.0f) {
      throttle = -1.0f;
      goto LAB_002dfbc0;
    }
    cVar1 = this->m_reverseThrottle;
  }
  else {
    throttle = 1.0f;
LAB_002dfbc0:
    cVar1 = this->m_reverseThrottle;
  }
  this->m_throttle = throttle;
  if (cVar1 == '\0') {
    if (this->m_gear != 0) {
      cVar1 = this->m_clutch;
      fVar4 = throttle;
      goto LAB_002dfbf4;
    }
    fVar4 = 0.0f;
  }
  else {
    fVar4 = -throttle;
    this->m_throttle = fVar4;
  }
  cVar1 = this->m_clutch;
LAB_002dfbf4:
  if (cVar1 == '\0') {
    fVar5 = this->m_loadRamp;
    fVar6 = 0.8f;
    fVar4 = fVar4 - fVar5;
  }
  else {
    fVar5 = this->m_loadRamp;
    if (this->m_rpm < this->m_targetRpm) {
      fVar6 = 0.4f;
      fVar4 = 1.0f - fVar5;
    }
    else {
      fVar6 = 0.4f;
      fVar4 = -fVar5;
    }
  }
  this->m_loadRamp = fVar5 + fVar4 * fVar6;
  if (this->m_clutch == false) {
    if (this->m_freeToSpin == false) {
      if (!hasDriver) {
        this->m_targetRpm = 0.0f;
        this->AdjustRpmToTarget();
        return;
      }
      fVar4 = this->CalcTargetRpm(this->m_gear, wheelSpeed);
      MVar3 = (this->m_config).m_idleRpm;
      this->m_targetRpm = fVar4;
      if ((fVar4 < MVar3) || (MVar3 = (this->m_config).m_redlineRpm, MVar3 < fVar4)) {
        this->m_targetRpm = MVar3;
      }
      this->AdjustRpmToTarget();
      MVar3 = this->GetWheelSpin();
      if (0.1f <= MVar3) {
        return;
      }
      this->AutoTransmission(wheelSpeed);
      return;
    }
    if (this->m_gear == 0) {
      if (this->m_reverseThrottle == false) {
        if (0.0f < this->m_throttle) {
          this->m_gear = 1;
        }
        fVar4 = (this->m_config).m_idleRpm;
      }
      else {
        fVar4 = (this->m_config).m_idleRpm;
      }
    }
    else {
      fVar4 = (this->m_config).m_idleRpm;
    }
    fVar6 = (this->m_config).m_redlineRpm;
    fVar5 = throttle * (fVar6 - fVar4) + fVar4;
    this->m_targetRpm = fVar5;
    if (fVar5 < fVar4) {
      this->m_targetRpm = fVar4;
    }
    else if (fVar6 < fVar5) {
      this->m_targetRpm = fVar6;
    }
  }
  else {
    if ((this->m_config).m_hasReverse == false) {
      fVar4 = this->CalcTargetRpm(this->m_gear, wheelSpeed);
      this->m_targetRpm = fVar4;
      fVar4 = this->m_targetRpm;
    }
    else {
      fVar4 = this->m_targetRpm;
    }
    fVar5 = (this->m_config).m_idleRpm;
    if (fVar5 <= fVar4) {
      fVar5 = (this->m_config).m_redlineRpm;
      if (fVar5 < fVar4) {
        this->m_targetRpm = fVar5;
      }
    }
    else {
      this->m_targetRpm = fVar5;
    }
  }
  this->AdjustRpmToTarget();
  return;
}

// 0x2dfdf0 CEngineAndGearBox::AdjustRpmToTarget
void CEngineAndGearBox::AdjustRpmToTarget() {
  bool bVar1;
  float fVar2;
  float fVar3;
  
  if (this->m_freeToSpin == false) {
    this->m_bounceingOffRedline = false;
  }
  if (this->m_bounceingOffRedline == false) {
    fVar2 = this->m_targetRpm;
    fVar3 = this->m_rpm;
    if (fVar3 < fVar2) {
      fVar3 = fVar3 + fVar3 * (this->m_config).m_revUpFactor2 + (this->m_config).m_revUpFactor;
      bVar1 = fVar2 <= fVar3;
      this->m_rpm = fVar3;
    }
    else {
      fVar3 = (fVar3 - fVar3 * (this->m_config).m_revDownFactor2) - (this->m_config).m_revDownFactor
      ;
      bVar1 = fVar3 <= fVar2;
      this->m_rpm = fVar3;
    }
    if (bVar1) {
      this->m_rpm = fVar2;
      this->m_clutch = false;
    }
  }
  else {
    fVar3 = (this->m_config).m_redlineRpm;
    fVar2 = (this->m_rpm - this->m_rpm * (this->m_config).m_revDownFactor2) -
            (this->m_config).m_revDownFactor;
    this->m_rpm = fVar2;
    if (fVar2 < fVar3 * 0.95f) {
      this->m_bounceingOffRedline = false;
      return;
    }
  }
  return;
}

// 0x2dfeb0 CEngineAndGearBox::AutoTransmission
void CEngineAndGearBox::AutoTransmission(MAreal wheelSpeed) {
	// locals in the PS2 build (incl. inlined callees):
	// float changeDownFactor;
	// bool shouldChangeDown;
	// float newRpm;
  bool shouldChangeDown;
  char cVar2;
  int iVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  
  iVar3 = this->m_gear;
  if (iVar3 < 1) {
LAB_002dff24:
    fVar5 = this->m_throttle;
  }
  else {
    if (iVar3 < (this->m_config).m_numGears + -1) {
      if ((this->m_config).m_redlineRpm * (this->m_config).m_changeUpFactor < this->m_rpm) {
        this->m_gear = iVar3 + 1;
        fVar5 = this->CalcTargetRpm(iVar3 + 1, wheelSpeed);
        goto LAB_002e00d4;
      }
      goto LAB_002dff24;
    }
    fVar5 = this->m_throttle;
  }
  fVar7 = (this->m_config).m_changeDownFactor;
  if (fVar5 == 1.0f) {
    fVar7 = (this->m_config).m_kickDownFactor;
  }
  iVar3 = this->m_gear;
  if (iVar3 < 2) {
    cVar2 = (this->m_config).m_hasReverse;
  }
  else {
    do {
      fVar4 = this->CalcTargetRpm(iVar3 + -1, wheelSpeed);
      fVar5 = (this->m_config).m_redlineRpm;
      shouldChangeDown = true;
      if (fVar4 < fVar5 * fVar7) {
        fVar6 = (this->m_config).m_idleRpm;
        this->m_gear = this->m_gear + -1;
        if ((fVar6 <= fVar4) && (fVar6 = fVar4, fVar5 < fVar4)) {
          fVar6 = fVar5;
        }
        if ((this->m_config).m_hasReverse == false) {
          this->m_targetRpm = fVar6;
        }
        else {
          fVar5 = (this->m_config).m_blipFactor;
          this->m_targetRpm = (this->m_config).m_redlineRpm * fVar5 + fVar6 * (1.0f - fVar5);
        }
        this->m_clutch = true;
      }
      else {
        shouldChangeDown = false;
      }
      if (!shouldChangeDown) {
        cVar2 = (this->m_config).m_hasReverse;
        goto LAB_002e0014;
      }
      iVar3 = this->m_gear;
    } while (1 < iVar3);
    cVar2 = (this->m_config).m_hasReverse;
  }
LAB_002e0014:
  if (cVar2 == '\0') {
    return;
  }
  if (((this->m_gear != 1) || (0.0f <= wheelSpeed)) || (this->m_reverseThrottle == false)) {
    if (this->m_gear != 0) {
      return;
    }
    if (wheelSpeed <= 0.0f) {
      return;
    }
    if (this->m_reverseThrottle != false) {
      return;
    }
    this->m_gear = 1;
    iVar3 = 1;
  }
  else {
    this->m_gear = 0;
    iVar3 = 0;
  }
  fVar7 = this->CalcTargetRpm(iVar3, wheelSpeed);
  fVar5 = (this->m_config).m_idleRpm;
  if (fVar5 <= fVar7) {
    fVar4 = (this->m_config).m_redlineRpm;
    fVar5 = fVar7;
    if (fVar4 < fVar7) {
      fVar5 = fVar4;
    }
  }
LAB_002e00d4:
  this->m_targetRpm = fVar5;
  this->m_clutch = true;
  return;
}

// 0x2e0100 CEngineAndGearBox::CEngineAndGearBox
CEngineAndGearBox::CEngineAndGearBox() {
  this->m_initialised = false;
}

// 0x2e0110 CEngineAndGearBox::~CEngineAndGearBox
CEngineAndGearBox::~CEngineAndGearBox() {
  return;
}

// 0x2e0138 CEngineAndGearBox::Initialise
void CEngineAndGearBox::Initialise(struct SEngineAndGearBoxConfig *config, float initialWheelSpeed, float maxReverseSpeed, float maxSpeed) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
	// PS2 asm: the 0x50-byte config is copied whole into m_config (the Ghidra per-field loop is this struct copy).
	// The m_numGears countdown loop that follows has no side effects, so it is not ported.
	this->m_config = *config;
	this->m_initialised = true;
	this->m_maxReverseSpeed = maxReverseSpeed;
	this->m_maxSpeed = maxSpeed;
	this->m_gear = 1;
	this->m_targetRpm = (this->m_config).m_idleRpm;
	this->m_wheelSpeed = 0.0f;
	this->m_clutch = false;
	this->m_rpm = (this->m_config).m_idleRpm;
	this->m_throttle = 0.0f;
	this->m_reverseThrottle = false;
	this->m_freeToSpin = false;
	this->m_loadRamp = 0.0f;
	this->m_bounceingOffRedline = false;
}

// 0x2e0260 CEngineAndGearBox::Reset
void CEngineAndGearBox::Reset() {
  MAreal MVar1;
  
  MVar1 = (this->m_config).m_idleRpm;
  this->m_gear = 1;
  this->m_targetRpm = MVar1;
  this->m_wheelSpeed = 0.0f;
  this->m_clutch = false;
  this->m_rpm = MVar1;
  this->m_throttle = 0.0f;
  this->m_reverseThrottle = false;
  this->m_freeToSpin = false;
  this->m_bounceingOffRedline = false;
  return;
}

// 0x2e0290 CEngineAndGearBox::SetMaxSpeed
void CEngineAndGearBox::SetMaxSpeed(float maxSpeed) {
  this->m_maxSpeed = maxSpeed;
  return;
}

// 0x2e0298 CEngineAndGearBox::GetClutch
MAreal CEngineAndGearBox::GetClutch() {
	// locals in the PS2 build (incl. inlined callees):
	// float clutch;
  MAreal MVar1;
  
  MVar1 = 1.0f - (float)this->m_clutch;
  if (((this->m_config).m_isBike == false) && (MVar1 < 0.7f)) {
    MVar1 = 0.7f;
  }
  return MVar1;
}

// 0x2e02e8 CEngineAndGearBox::GetRPM
MAreal CEngineAndGearBox::GetRPM() {
  return this->m_rpm;
}

// 0x2e02f0 CEngineAndGearBox::GetEngineLoad
MAreal CEngineAndGearBox::GetEngineLoad() {
  return this->m_loadRamp;
}

// 0x2e02f8 CEngineAndGearBox::GetWheelSpin
MAreal CEngineAndGearBox::GetWheelSpin() {
	// locals in the PS2 build (incl. inlined callees):
	// float roadRpm;
	// float spin;
  float fVar1;
  MAreal MVar2;
  float fVar3;
  
  if (this->m_clutch == false) {
    fVar1 = this->CalcTargetRpm(this->m_gear, this->m_wheelSpeed);
    fVar3 = (this->m_config).m_idleRpm;
    if (fVar1 < fVar3) {
      fVar1 = fVar3;
    }
    MVar2 = (this->m_rpm - fVar1) / ((this->m_config).m_redlineRpm - fVar3);
  }
  else {
    MVar2 = 0.0f;
  }
  return MVar2;
}

// 0x2e0370 CEngineAndGearBox::CalcTargetRpm
float CEngineAndGearBox::CalcTargetRpm(int gear, float speed) {
	// locals in the PS2 build (incl. inlined callees):
	// float gearTopSpeed;
  float fVar1;
  float fVar2;
  
  if (gear == 0) {
    fVar1 = -((this->m_config).m_ratios[0] / (this->m_config).m_changeUpFactor) *
            this->m_maxReverseSpeed;
  }
  else {
    fVar1 = ((this->m_config).m_ratios[gear] / (this->m_config).m_changeUpFactor) * this->m_maxSpeed
    ;
  }
  fVar2 = (this->m_config).m_idleRpm;
  return (speed / fVar1) * ((this->m_config).m_redlineRpm - fVar2) + fVar2;
}

