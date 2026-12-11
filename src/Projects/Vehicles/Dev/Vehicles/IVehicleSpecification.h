// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Vehicles/Dev/Vehicles/IVehicleSpecification.h
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/IVehicleSpecification.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// 0x3d8810 CVehicleSpecification::CVehicleSpecification
CVehicleSpecification::CVehicleSpecification() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t2;
	// uint128_t t1;
  bool bVar1;
  sCosmeticInfo *psVar2;
  int iVar3;
  int iVar4;
  sLampInfo *psVar5;
  sPanelWindowInfo *t12;

  iVar4 = 6;
  do {
    bVar1 = iVar4 != -1;
    iVar4 = iVar4 + -1;
  } while (bVar1);
  psVar2 = this->m_Exhausts;
  psVar5 = this->m_LampInfo;
  iVar4 = 6;
  do {
    bVar1 = iVar4 != -1;
    iVar4 = iVar4 + -1;
  } while (bVar1);
  iVar4 = 6;
  do {
    bVar1 = iVar4 != -1;
    iVar4 = iVar4 + -1;
  } while (bVar1);
  for (iVar4 = 8; iVar4 != -1; iVar4 = iVar4 + -1) {
  }
  (this->m_Allin1lighthandle).handle_m = 0xcccccccc;
  (this->m_LODhandle).handle_m = 0xcccccccc;
  iVar4 = 3;
  do {
    AP_SET4((psVar2->pos).m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
    iVar4 = iVar4 + -1;
    psVar2->DPID = -1;
    psVar2->PID = -1;
    psVar2->ispresent = false;
    psVar2 = psVar2 + 1;
  } while (iVar4 != -1);
  (this->m_HookPoint).PID = -1;
  (this->m_Engine).DPID = -1;
  AP_SET4((this->m_Engine).pos.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
  (this->m_Engine).PID = -1;
  AP_SET4((this->m_HookPoint).pos.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
  iVar4 = 0x13;
  (this->m_HookPoint).DPID = -1;
  (this->m_Engine).ispresent = false;
  (this->m_HookPoint).ispresent = false;
  do {
    AP_SET4((psVar5->info).pos.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
    iVar4 = iVar4 + -1;
    (psVar5->info).DPID = -1;
    (psVar5->info).PID = -1;
    (psVar5->info).ispresent = false;
    psVar5->type = PST_NONE;
    psVar5->canblur = true;
    psVar5 = psVar5 + 1;
  } while (iVar4 != -1);
  iVar4 = 0x13;
  t12 = this->m_Window;
  do {
    iVar4 = iVar4 + -1;
    iVar3 = 2;
    do {
      bVar1 = iVar3 != -1;
      iVar3 = iVar3 + -1;
    } while (bVar1);
    t12->haswindow = false;
    AP_SET4(t12->window[0].m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
    AP_SET4(t12->window[3].m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
    AP_SET4(t12->window[2].m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
    AP_SET4(t12->window[1].m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
    t12 = t12 + 1;
  } while (iVar4 != -1);
  ((cVehicleProperties *)(&this->m_HandlingMagicVals))->SetDefaults();
}

// 0x3d8a30 CVehicleSpecification::GetWheelCentrePosition
struct MAv4 CVehicleSpecification::GetWheelCentrePosition(eWheelIndex i, struct cVehicleProperties *pMods) {
	// PS2: ride height = stored value (no mods) or the ride height adjust for pMods; result = wheel
	// position + ride height, lane by lane (VU0 vadd)
	MAv4 rideHeight;
	if (pMods == 0) {
		rideHeight = this->m_RideHeight[i];
	} else {
		rideHeight = GetRideheightAdjust(i, this->m_htype, pMods);
	}
	MAv4 result;
	float *wheel = AP_F4(this->m_WheelPositions[i].m_Vector);
	float *ride = AP_F4(rideHeight.m_Vector);
	float *out = AP_F4(result.m_Vector);
	for (int lane = 0; lane < 4; lane++) {
		out[lane] = vu0_add(wheel[lane], ride[lane]);
	}
	return result;
}

// 0x3d8ab0 CVehicleSpecification::GetHandlingParams
struct cVehicleProperties *CVehicleSpecification::GetHandlingParams() {
  return &this->m_HandlingMagicVals;
}

// 0x3d8af8 IVehicleSpecificationInternal::~IVehicleSpecificationInternal
IVehicleSpecificationInternal::~IVehicleSpecificationInternal() {

  return;
}

