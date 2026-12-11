// STATUS: PORTED (GetGarageDisplayHeading garage=-1 reads before the table: out-of-bounds trials skipped by the tester, user decision 2026-12-11)
// bucket: vecmath   PS2 file: Projects/Driver4/Source/VEditGarage/VeditGarage.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Source/VEditGarage/VeditGarage.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// Squared distance from the player to garage display position g (VU0: x*x+y*y, then +z*z, then +w*w).
static float VeditGarageDistSq(MAv4 &p, int g) {
	float dx = AP_F4(p.m_Vector)[0] - AP_F4(_11veditGarage_GarageDisplayPositions[g].m_Vector)[0];
	float dy = AP_F4(p.m_Vector)[1] - AP_F4(_11veditGarage_GarageDisplayPositions[g].m_Vector)[1];
	float dz = AP_F4(p.m_Vector)[2] - AP_F4(_11veditGarage_GarageDisplayPositions[g].m_Vector)[2];
	float dw = AP_F4(p.m_Vector)[3] - AP_F4(_11veditGarage_GarageDisplayPositions[g].m_Vector)[3];
	float s = dx * dx + dy * dy;
	s = s + dz * dz;
	s = s + dw * dw;
	return s;
}

// 0x28a3e8 veditGarage::GetNearestGarage
eGarages veditGarage__GetNearestGarage(MAv4ref playerpos, bool &teleportrequired) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal L1;
	// MAreal L2;
	// MAreal L3;
	// MAreal L4;
	// asm: d0..d3 = distances to garages 0..3 (kept in f20..f23); teleport flag stored before the choice.
	float d0 = VeditGarageDistSq(playerpos, 0);
	float d1 = VeditGarageDistSq(playerpos, 1);
	float d2 = VeditGarageDistSq(playerpos, 2);
	float d3 = VeditGarageDistSq(playerpos, 3);

	bool bAllLifeEvents = false;
	// asm: each GetLifeEventStatus is preceded by its own GetLifeProgression() call, stopping at the first != 3
	if (GetLifeProgression().GetLifeEventStatus(0x19) == 3) {
		if (GetLifeProgression().GetLifeEventStatus(0x1b) == 3) {
			if (GetLifeProgression().GetLifeEventStatus(0x1d) == 3) {
				bAllLifeEvents = true;
			}
		}
	}

	if (bAllLifeEvents) {
		teleportrequired = (100.0f < d0) && (100.0f < d1) && (100.0f < d2) && (100.0f < d3);
		// asm: (d0<d1 && d0<d2 && d0<d3) -> 0; (d1<d2 && d1<d3) -> 1; (d2<d3) -> 2; else 3
		if (d0 < d1 && d0 < d2 && d0 < d3) return eGarageHuntsPoint;
		if (d1 < d2 && d1 < d3) return eGarageJersey;
		if (d2 < d3) return eGarageLaGuardia;
		return eGarageSafehouse;
	}
	teleportrequired = (100.0f < d0) && (100.0f < d1) && (100.0f < d2);
	// asm: (d1<=d0 || d2<=d0) -> (d1<d2 ? 1 : 2); else 0
	if (d1 <= d0 || d2 <= d0) {
		return (d1 < d2) ? eGarageJersey : eGarageLaGuardia;
	}
	return eGarageHuntsPoint;
}

// 0x28a658 veditGarage::FindCarInGarage
int veditGarage__FindCarInGarage(tVehicleModelUID findid) {
	// locals in the PS2 build (incl. inlined callees):
	// uint id;
	// uint i;
	// int garageID;
	// uint base_vehicle_UID;
	uint uVar2 = 1;
	CProfileSettings *pSettings = (CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]);
	do {
		if ((pSettings->m_vedit.sGarage.vehicles[uVar2].make_ID & 0xfff) == ((uint32)findid & 0xfff)) {
			return uVar2;
		}
		uVar2 = uVar2 + 1;
	} while (uVar2 < 0x80);
	return 0;
}

// 0x28a6a0 veditGarage::AddVehicleToGarage
void veditGarage__AddVehicleToGarage(tVehicleModelUID id) {
	// locals in the PS2 build (incl. inlined callees):
	// uint firstfree;
	// uint j;
	// int garageID;
	// uint base_vehicle_UID;
	CProfileSettings *pSettings = (CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]);
	uint uVar3 = 0x80;   // firstfree
	uint uVar2 = 1;
	do {
		SVehicle &veh = pSettings->m_vedit.sGarage.vehicles[uVar2];
		if ((veh.make_ID & 0xfff) == ((uint32)id & 0xfff)) {
			return;
		}
		if (veh.make_ID == (uint32)tVehicleModelUID_Invalid && uVar2 < uVar3) {
			uVar3 = uVar2;
		}
		uVar2 = uVar2 + 1;
	} while (uVar2 < 0x80);
	if (uVar3 < 0x80) {
		SVehicle &veh = pSettings->m_vedit.sGarage.vehicles[uVar3];
		veh.felony = 0.0f;
		veh.version = 2;
		veh.make_ID = (uint32)tVehicleModelUID_Invalid;
		veh.mod_state.Reset();
		veh.make_ID = (uint32)id;
		// damage_state: bytes 0..11 written (16-bit stores are two bytes each); the rest is left alone
		veh.damage_state[0] = 4;
		veh.damage_state[1] = 0xc;
		veh.damage_state[2] = 0xff;
		veh.damage_state[3] = 0xff;
		veh.damage_state[4] = 0xff;
		veh.damage_state[5] = 0xff;
		veh.damage_state[6] = 0xff;
		veh.damage_state[7] = 0xff;
		for (int b = 8; b < 12; b++) {
			veh.damage_state[b] = 0;
		}
	}
}

// 0x28a9e0 veditGarage::GetGarageDisplayHeading
MAreal veditGarage__GetGarageDisplayHeading(eGarages garage) {
	return _11veditGarage_GarageDisplayHeadings[garage];
}

// 0x28a9f8 veditGarage::GetGarageDisplayPosition
struct MAv4 veditGarage__GetGarageDisplayPosition(eGarages garage) {
  return AP_VEC<MAv4>(*&_11veditGarage_GarageDisplayPositions[garage].m_Vector);
}

// 0x28aa10 veditGarage::GetGarageExitPosition
struct MAv4 veditGarage__GetGarageExitPosition(eGarages garage) {
  return AP_VEC<MAv4>(*&_11veditGarage_GarageExitPositions[garage].m_Vector);
}

// 0x28aa28 veditGarage::GetGarageExitHeading
MAreal veditGarage__GetGarageExitHeading(eGarages garage) {
	return _11veditGarage_GarageExitHeadings[garage];
}

// 0x28aa40 veditGarage::GetGarageOnFootExitPosition
struct MAv4 veditGarage__GetGarageOnFootExitPosition(eGarages garage) {
  return AP_VEC<MAv4>(*&_11veditGarage_GarageOnFootExitPositions[garage].m_Vector);
}

// 0x28aa60 veditGarage::InitGarageOptions
void veditGarage__InitGarageOptions() {
  _11veditGarage_g_uGarageOptions = 0x3ff;
  return;
}

// 0x28aa70 veditGarage::EnableGarageOption
void veditGarage__EnableGarageOption(EGarageOptions eOption, bool bEnable) {
  if (bEnable) {
    _11veditGarage_g_uGarageOptions = _11veditGarage_g_uGarageOptions | eOption;
    return;
  }
  _11veditGarage_g_uGarageOptions = _11veditGarage_g_uGarageOptions & ~eOption;
  return;
}

// 0x28aaa8 veditGarage::IsGarageOptionEnabled
bool veditGarage__IsGarageOptionEnabled(EGarageOptions eOption) {
  return (_11veditGarage_g_uGarageOptions & eOption) != eGarageOptions_AllOff;
}
