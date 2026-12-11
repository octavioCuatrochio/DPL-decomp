// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Simulation/Rumble/CRumble.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Rumble/CRumble.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x277330 CRumble::Initialise
void CRumble::Initialise() {
  void *pvVar1;
  
  pvVar1 = _7hamster_g_aSingletons[0x20];
  this->m_bEnabled = true;
  (this->m_piGamepad).m_pPointer = (struct CGamepad *)(pvVar1);
  return;
}

// 0x277350 CRumble::SetImpact
void CRumble::SetImpact(EPlayer player, float impact) {
	// locals in the PS2 build (incl. inlined callees):
	// struct GAMEPAD_EFFECT effect;
  GAMEPAD_EFFECT effect;
  
  if (this->m_bEnabled != false) {
    if (15000.0f < impact) {
      effect.pWaveform = _7CRumble_m_highshake;
    }
    else if (7000.0f < impact) {
      effect.pWaveform = _7CRumble_m_medshake;
    }
    else if (2000.0f < impact) {
      effect.pWaveform = _7CRumble_m_lowshake;
    }
    else {
      effect.pWaveform = (float *)0x0;
    }
    this->SendEffect(player, eForceHandle_1, effect);
  }
  return;
}

// 0x277400 CRumble::SetShot
void CRumble::SetShot(EPlayer player) {
	// locals in the PS2 build (incl. inlined callees):
	// struct GAMEPAD_EFFECT effect;
  GAMEPAD_EFFECT effect;
  
  if (this->m_bEnabled != false) {
    effect.pWaveform = _7CRumble_m_shot;
    this->SendEffect(player, eForceHandle_2, effect);
  }
  return;
}

// 0x277438 CRumble::SetCopAware
void CRumble::SetCopAware(EPlayer player) {
	// locals in the PS2 build (incl. inlined callees):
	// struct GAMEPAD_EFFECT effect;
  GAMEPAD_EFFECT effect;
  
  if (this->m_bEnabled != false) {
    effect.pWaveform = _7CRumble_m_copaware;
    this->SendEffect(player, eForceHandle_3, effect);
  }
  return;
}

// 0x277470 CRumble::SetBumpyRoad
void CRumble::SetBumpyRoad(EPlayer player, float intensity) {
	// locals in the PS2 build (incl. inlined callees):
	// struct GAMEPAD_EFFECT effect;
  GAMEPAD_EFFECT effect;
  
  if (this->m_bEnabled != false) {
    if (intensity < 0.1f) {
      effect.pWaveform = _7CRumble_m_grass1;
    }
    else if (intensity < 0.2f) {
      effect.pWaveform = _7CRumble_m_grass2;
    }
    else {
      effect.pWaveform = _7CRumble_m_grass3;
    }
    this->SendEffect(player, eForceHandle_2, effect);
  }
  return;
}

// 0x2774f8 CRumble::SetShoot
void CRumble::SetShoot(EPlayer player) {
	// locals in the PS2 build (incl. inlined callees):
	// struct GAMEPAD_EFFECT effect;
  GAMEPAD_EFFECT effect;
  
  if (this->m_bEnabled != false) {
    effect.pWaveform = _7CRumble_m_shoot;
    this->SendEffect(player, eForceHandle_1, effect);
  }
  return;
}

// 0x277530 CRumble::SendEffect
void CRumble::SendEffect(EPlayer player, EForceHandle handle, struct GAMEPAD_EFFECT &effect) {
	// PS2 asm: the vibration flag is a byte at singleton 0xa1 (CProfileSettings) +0x769 = m_current.sController.bVibration.
	// The EPlayer value is passed on as-is (raw int) as the GAMEPAD_ID of CGamepad::SetForceEffect.
	float fVar1 = 0.0f;
	if (*(unsigned char *)&((CProfileSettings *)(_7hamster_g_aSingletons[0xa1]))->m_current.sController.bVibration != 0) {
		fVar1 = 1.0f;
	}
	if (0.0003f < fVar1) {
		(this->m_piGamepad).m_pPointer->SetForceEffect((GAMEPAD_ID)(int)player, handle, effect);
	}
}

