// STATUS: PORTED (Update/UpdateMotors/ctor/dtor translated from the PS2-only stubs)
// bucket: platform   PS2 file: Projects/Hamster/02.28_d4/Hamster/Devices/PS2/PS2Controller.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Devices/PS2/PS2Controller.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_sdk.h"
#include <string.h>

// inlined: motor drive 0..255 of a waveform pair (min.s 255, max.s 0, cvt.w.s)
static int ps2controller_motor_level(const CPS2Waveform &w) {
	float f = (w.motor[0] + w.motor[1]) * 255.0f;
	f = (f < 255.0f) ? f : 255.0f;
	f = (0.0f < f) ? f : 0.0f;
	return (int)f;
}

// 0x2b1920 CPS2Controller::Clear
void CPS2Controller::Clear() {
                    /* end of inlined section */
  memset(this->sticks,0,0x20);
  memset(this->buttons,0,0x13);
  memset(this->oldbutt,0,0x13);
  memset(this->digibut,0,0x13);
  memset(this->olddigi,0,0x13);
  this->motors[0].tableloop[1] = nullptr;
  this->fForcePower = 1.0f;
  this->valid = 0;
  this->vibrationTime[0] = 0;
  this->vibrationTime[1] = 0;
  this->motors[1].table[0] = nullptr;
  this->motors[1].tableloop[0] = nullptr;
  this->motors[1].table[1] = nullptr;
  this->motors[1].tableloop[1] = nullptr;
  this->motors[0].table[0] = nullptr;
  this->motors[0].tableloop[0] = nullptr;
  this->motors[0].table[1] = nullptr;
  return;
}

// 0x2b19c8 CPS2Controller::Update
bool CPS2Controller::Update(int padDelay, struct GAMEPAD_STATE &state) {
	for (int i = 0; i < 19; i++) this->olddigi[i] = this->digibut[i];
	for (int i = 0; i < 19; i++) this->oldbutt[i] = this->buttons[i];
	if (padDelay != 0) return true;
	state.type = EPadType_NotConnected;
	state.flags = 0;
	int pad_state = scePad2GetState(this->socket);
	if (pad_state != 1) {
		this->valid = 0;
		this->read_state = 0;
	} else {
		int rs = this->read_state;
		if (rs == 1) {
			this->but_size = scePad2GetButtonProfile(this->socket, this->but_profile);
			this->vib_size = sceVibGetProfile(this->socket, this->vib_profile);
			this->read_state = this->read_state + 1;
		} else if (rs == 0) {
			this->read_state = 1;
		} else if (rs == 2) {
			this->valid = scePad2Read(this->socket, this->rdata);
			state.flags = 1;
			state.type = EPadType_PS2_DualShock2;
		}
	}
	if (this->valid == 0) {
		memset(this->buttons, 0, 0x13);
		memset(this->sticks, 0, 0x20);
		memset(this->digibut, 0, 0x13);
		this->digibut[0x12] = 0xff;
		this->buttons[0x10] = 0xff;
		this->buttons[0x12] = 0xff;
		this->digibut[0x10] = 0xff;
	} else {
		unsigned char *rdata = this->rdata;
		this->buttons[0x10] = 0;
		this->buttons[0x11] = 0;
		this->buttons[0x12] = 0xff;
		// pressure buttons (analog), through the dead zone
		static const unsigned char kAnalog[12][2] = {
			{0xe, 0x16}, {0xf, 0x17}, {0xc, 0x15}, {0xd, 0x14}, {0, 0x1a}, {1, 0x19},
			{2, 0x1b}, {3, 0x18}, {4, 0x1c}, {5, 0x1e}, {6, 0x1d}, {7, 0x1f}};
		for (int i = 0; i < 12; i++) {
			int v = scePad2GetButtonInfo(this->socket, rdata, (int)kAnalog[i][1]);
			this->buttons[kAnalog[i][0]] = this->BUTTON_DEADZONE((uint8)v);
		}
		// d-pad: digital, negated (pressed = 1 -> 0xff)
		static const unsigned char kDpad[4][2] = {{8, 3}, {9, 0}, {10, 1}, {0xb, 2}};
		for (int i = 0; i < 4; i++) {
			int v = scePad2GetButtonInfo(this->socket, rdata, (int)kDpad[i][1]);
			this->buttons[kDpad[i][0]] = this->BUTTON_DEADZONE((uint8)(-v));
		}
		int lx = scePad2GetButtonInfo(this->socket, rdata, 0x12) - 0x80;
		int ly = 0x7f - scePad2GetButtonInfo(this->socket, rdata, 0x13);
		int rx = scePad2GetButtonInfo(this->socket, rdata, 0x10) - 0x80;
		int ry = 0x7f - scePad2GetButtonInfo(this->socket, rdata, 0x11);
		this->GetSticksWithCircleDeadZone(lx, ly, this->sticks[0], this->sticks[1]);
		this->GetSticksWithCircleDeadZone(rx, ry, this->sticks[2], this->sticks[3]);
		this->GetSticksWithCrossDeadZone(lx, ly, this->sticks[4], this->sticks[5]);
		this->GetSticksWithCrossDeadZone(rx, ry, this->sticks[6], this->sticks[7]);
		this->digibut[0x12] = 0xff;
		this->digibut[0x10] = 0;
		this->digibut[0x11] = 0;
		static const unsigned char kDigital[12][2] = {
			{0xe, 4}, {0xf, 6}, {0xc, 7}, {0xd, 5}, {0, 0xe}, {1, 0xd},
			{2, 0xf}, {3, 0xc}, {4, 0xa}, {5, 8}, {6, 0xb}, {7, 9}};
		for (int i = 0; i < 12; i++) {
			this->digibut[kDigital[i][0]] = (unsigned char)scePad2GetButtonInfo(this->socket, rdata, (int)kDigital[i][1]);
		}
		this->digibut[8] = this->buttons[8];
		this->digibut[9] = this->buttons[9];
		this->digibut[10] = this->buttons[10];
		this->digibut[0xb] = this->buttons[0xb];
	}
	this->motors[1].Update();
	this->motors[0].Update();
	if (this->valid != 0) {
		if ((ps2controller_motor_level(this->motors[1]) & 0xff) != 0 ||
		    (ps2controller_motor_level(this->motors[0]) & 0xff) != 0) {
			if (this->UpdateMotors()) this->bDSInUse = true;
		} else if (this->bDSInUse != false) {
			if (this->UpdateMotors()) this->bDSInUse = false;
		}
	}
	return true;
}

// 0x2b2020 CPS2Controller::UpdateMotors
bool CPS2Controller::UpdateMotors() {
	u_char profile = 3;
	int big = ps2controller_motor_level(this->motors[1]);
	int small = ps2controller_motor_level(this->motors[0]);
	unsigned char v[2];
	unsigned char motorData[2];
	v[0] = (unsigned char)big;
	v[1] = (unsigned char)((unsigned int)(small & 0xff) >> 7);
	motorData[0] = (unsigned char)(v[1] | ((big & 0x7f) << 1));
	motorData[1] = (unsigned char)((unsigned int)(big & 0x80) >> 7);
	for (int i = 0; i < 2; i++) {
		if (motorData[i] == 0) {
			this->vibrationTime[i] = 0;
		} else {
			int t = this->vibrationTime[i] + 1;
			this->vibrationTime[i] = t;
			if (0x96 < t) motorData[i] = 0; // vibrate at most 150 frames
		}
	}
	int r = sceVibSetActParam(this->socket, 1, &profile, 2, motorData);
	return -1 < r;
}

// 0x2b2120 CPS2Waveform::Update
void CPS2Waveform::Update() {
	for (int i = 0; i < 2; i++) {
		float *p = this->table[i];
		if (p == nullptr) {
			this->motor[i] = 0.0f;
			continue;
		}
		if (*p < -1.0f) {
			// loop marker: the waveform restarts after it
			this->tableloop[i] = p + 1;
			this->table[i] = p + 1;
		}
		if (*this->table[i] < 0.0f) {
			this->table[i] = this->tableloop[i];
		}
		p = this->table[i];
		float v = *p;
		if (v < 0.0001f) {
			this->table[i] = nullptr;
			this->motor[i] = 0.0f;
		}
		else {
			this->table[i] = p + 1;
			if (v < 1.0f) {
				v = p[1];
				this->table[i] = p + 2;
			}
			else {
				v = 1.0f;
			}
			this->motor[i] = v;
		}
	}
}

// 0x2b38d0 CPS2Controller::CPS2Controller
CPS2Controller::CPS2Controller(uint8 port, uint8 slot) {
	for (int i = 0; i < 2; i++) {
		this->motors[i].table[0] = nullptr;
		this->motors[i].table[1] = nullptr;
		this->motors[i].tableloop[0] = nullptr;
		this->motors[i].tableloop[1] = nullptr;
		this->motors[i].motor[0] = 0.0f;
		this->motors[i].motor[1] = 0.0f;
	}
	this->Clear();
	this->padbuf = (u_long128 *)memalign_dbg(0x40, 0x100, (char *)"z:/Projects/Hamster/02.28_d4/Hamster/Devices/PS2/PS2Controller.cpp", 0x2b);
	struct scePad2SocketParam socketParam;
	memset(&socketParam, 0, sizeof(socketParam));
	socketParam.option = 2;
	socketParam.port = (int)port;
	socketParam.slot = (int)slot;
	socketParam.number = 0;
	socketParam.name[0] = 0;
	this->socket = scePad2CreateSocket(&socketParam, this->padbuf);
	this->iPort = port;
	this->iSlot = slot;
	this->read_state = 0;
	this->valid = 0;
}

// 0x2b39a8 CPS2Controller::~CPS2Controller
CPS2Controller::~CPS2Controller() {
	u_char profile = 3;
	unsigned char motorData[2];
	memset(motorData, 0, 2);
	sceVibSetActParam(this->socket, 1, &profile, 2, motorData); // motors off
	scePad2DeleteSocket(this->socket);
	free_dbg(this->padbuf);
	// motors[] destructors are trivial; __in_chrg & 1 -> __builtin_delete is C++ delete's job
}

// 0x2b3a70 CPS2Controller::SetForceEffect
bool CPS2Controller::SetForceEffect(EForceHandle eHandle, struct GAMEPAD_EFFECT &effect) {
	float *pWaveform = effect.pWaveform;
	if (pWaveform == nullptr) {
		return false;
	}
	// bit 1 of the handle selects motor 0 (set) or motor 1 (clear); bit 0 the slot
	struct CPS2Waveform &w = (eHandle & 2) != 0 ? this->motors[0] : this->motors[1];
	w.table[eHandle & 1] = pWaveform;
	w.tableloop[eHandle & 1] = pWaveform;
	return true;
}

// 0x2b3ac8 CPS2Controller::GetSticksWithCircleDeadZone
void CPS2Controller::GetSticksWithCircleDeadZone(int x, int y, float &stickX, float &stickY) {
	// locals in the PS2 build (incl. inlined callees):
	// float fX;
	// float fY;
	// float length;
	// float tX;
	// float tY;
	// MAreal x;
  float fVar1;
  float v;
  float v_00;
  float fVar2;
  
  v = (float)x;
  v_00 = (float)y;
  fVar1 = SQRT(v * v + v_00 * v_00);
  if (fVar1 < 45.0f) {
    stickX = 0.0f;
    stickY = 0.0f;
  }
  else {
    fVar2 = v_00 / fVar1;
    fVar1 = this->STICK_DEADZONE(v, ABS((v / fVar1) * 45.0f));
    stickX = fVar1;
    fVar1 = this->STICK_DEADZONE(v_00, ABS(fVar2 * 45.0f));
    stickY = fVar1;
  }
  return;
}

// 0x2b3ba0 CPS2Controller::GetSticksWithCrossDeadZone
void CPS2Controller::GetSticksWithCrossDeadZone(int x, int y, float &stickX, float &stickY) {
  float fVar1;
  
  fVar1 = this->STICK_DEADZONE((float)x, 37.0f);
  stickX = fVar1;
  fVar1 = this->STICK_DEADZONE((float)y, 37.0f);
  stickY = fVar1;
  return;
}

// 0x2b3c28 CPS2Controller::STICK_DEADZONE
float CPS2Controller::STICK_DEADZONE(float v, float deadZone) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal y;
  float y;
  
  if (v < -deadZone) {
    y = (v + deadZone) / (128.0f - deadZone);
  }
  else if (deadZone < v) {
    y = (v - deadZone) / ((128.0f - deadZone) - 1.0f);
  }
  else {
    y = 0.0f;
  }
  y = BITCAST(float,BITCAST(int,y) * (uint)(y < 1.0f) | (uint)(y >= 1.0f) * 0x3f800000 );
  return BITCAST(float,BITCAST(int,y) * (uint)(-1.0f < y) | (uint)(-1.0f >= y) * -0x40800000);
}

// 0x2b3cb0 CPS2Controller::BUTTON_DEADZONE
uint8 CPS2Controller::BUTTON_DEADZONE(uint8 v) {
	// locals in the PS2 build (incl. inlined callees):
	// uint nv;
  uint uVar1;
  uint uVar2;
  
  if (v < 0x19) {
    return '\0';
  }
  uVar1 = (int)((v - 0x19) * 0xff) / 0xe6;
  uVar2 = 0xff;
  if (uVar1 < 0x100) {
    uVar2 = uVar1;
  }
  return (uint8)uVar2;
}

