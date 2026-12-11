// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Hamster/02.28_d4/Hamster/Devices/PS2/CDevicePS2.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Devices/PS2/CDevicePS2.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_sdk.h"
#include <new>

// 0x2b3300 CGamepad::~CGamepad
CGamepad::~CGamepad() {
  this->Release();
  return;
}

// 0x2b3348 CGamepad::Initialise
bool CGamepad::Initialise() {
	if (this->bInitialised == false) {
		sceDbcInit();
		scePad2Init(0);
		for (int i = 0; i < 2; i++) {
			void *mem = operator_new(sizeof(CPS2Controller), (char *)"z:/Projects/Hamster/02.28_d4/Hamster/Devices/PS2/CDevicePS2.cpp", 0x2d);
			this->pPads[i] = new (mem) CPS2Controller((uint8)i, 0);
		}
		this->bInitialised = true;
	}
	return true;
}

// 0x2b33e8 CGamepad::Release
bool CGamepad::Release() {
	if (this->bInitialised != false) {
		for (int i = 0; i < 2; i++) {
			if (this->pPads[i] != nullptr) {
				// virtual deleting destructor (__in_chrg 3): destroy, then the game's __builtin_delete
				CPS2Controller *pad = this->pPads[i];
				pad->~CPS2Controller();
				__builtin_delete(pad);
				this->pPads[i] = nullptr;
			}
		}
		scePad2End();
		sceDbcEnd();
	}
	return true;
}

// 0x2b3470 CGamepad::Update
bool CGamepad::Update() {
	// locals in the PS2 build (incl. inlined callees):
	// int padDelay;
	// uint8 i;
	if (this->bInitialised == false) {
		return false;
	}
	// padDelay is the function's static local (0x40b350; dpl.h names it after MemCardProtection)
	MemCardProtection__padDelay = (MemCardProtection__padDelay + 1) & 3;
	for (uint8 i = 0; i < 2; i++) {
		this->pPads[i]->Update(MemCardProtection__padDelay, this->padState[i]);
	}
	return true;
}

// 0x2b3510 CGamepad::SetForceMagnitude
void CGamepad::SetForceMagnitude(GAMEPAD_ID ePad, float fMagnitude) {
	// locals in the PS2 build (incl. inlined callees):
	// float magnitude;
  float magnitude;
  
  if (ePad < GAMEPAD3) {
    magnitude = BITCAST(float,BITCAST(int,fMagnitude) * (uint)(fMagnitude < 1.0f) | (uint)(fMagnitude >= 1.0f) * 0x3f800000);
    this->pPads[ePad]->fForcePower = BITCAST(float,BITCAST(int,magnitude) * (uint)(0.0f < magnitude));
  }
  return;
}

// 0x2b3548 CGamepad::SetForceEffect
bool CGamepad::SetForceEffect(GAMEPAD_ID ePad, EForceHandle eHandle, struct GAMEPAD_EFFECT &effect) {
	auto *effect__p = &effect;
  bool bVar1;
  
  if (ePad < GAMEPAD3) {
    bVar1 = ((CPS2Controller *)(this->pPads[ePad]))->CPS2Controller::SetForceEffect(eHandle, *(effect__p));
  }
  else {
    bVar1 = false;
  }
  return bVar1;
}

// 0x2b3588 CGamepad::IsPressed
bool CGamepad::IsPressed(GAMEPAD_ID ePad, GAMEPAD_BUTTON eButton) {
	// locals in the PS2 build (incl. inlined callees):
	// GAMEPAD_BUTTON eButton;
  if (ePad < GAMEPAD3) {
    return this->pPads[ePad]->digibut[eButton] != '\0';
  }
  return false;
}

// 0x2b35b8 CGamepad::WasPressed
bool CGamepad::WasPressed(GAMEPAD_ID ePad, GAMEPAD_BUTTON eButton) {
	// locals in the PS2 build (incl. inlined callees):
	// GAMEPAD_BUTTON eButton;
  if (ePad < GAMEPAD3) {
    return this->pPads[ePad]->olddigi[eButton] != '\0';
  }
  return false;
}

// 0x2b35e8 CGamepad::GetButtonU8
uint CGamepad::GetButtonU8(GAMEPAD_ID ePad, GAMEPAD_BUTTON eButton) {
	// locals in the PS2 build (incl. inlined callees):
	// GAMEPAD_BUTTON eButton;
  if (ePad < GAMEPAD3) {
    return (uint)this->pPads[ePad]->buttons[eButton];
  }
  return 0;
}

// 0x2b3610 CGamepad::GetButtonF
float CGamepad::GetButtonF(GAMEPAD_ID ePad, GAMEPAD_BUTTON eButton) {
	// locals in the PS2 build (incl. inlined callees):
	// GAMEPAD_BUTTON eButton;
  float fVar1;
  
  if (ePad < GAMEPAD3) {
    fVar1 = (float)this->pPads[ePad]->buttons[eButton] * 0.003921569f;
    fVar1 = BITCAST(float,BITCAST(int,fVar1) * (uint)(fVar1 < 1.0f) | (uint)(fVar1 >= 1.0f) * 0x3f800000);
    return BITCAST(float,BITCAST(int,fVar1) * (uint)(0.0f < fVar1));
  }
  return 0.0f;
}

// 0x2b3698 CGamepad::GetStickF
float CGamepad::GetStickF(GAMEPAD_ID ePad, GAMEPAD_STICK eStick) {
	// locals in the PS2 build (incl. inlined callees):
	// GAMEPAD_STICK eStick;
  if (ePad < GAMEPAD3) {
    return this->pPads[ePad]->sticks[eStick];
  }
  return 0.0f;
}

