// STATUS: PORTED intended: PC sizes (remaining FAILs are only allocation sizes / raw bytes holding 8-byte pointers or vptrs; reviewed 2026-12-11)
// note (regression 2026-12-11): CreateInPlace_CVehicleSoundSpecification raw-bytes FAIL = placement-new vptr / PC layout, as above
// bucket: auto   PS2 file: Projects/Driver4/Simulation/Vehicle/CVehicleSoundSpecification.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Vehicle/CVehicleSoundSpecification.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x270b08 CreateInPlace_CVehicleSoundSpecification
void CreateInPlace_CVehicleSoundSpecification(void *pmemory) {
	// PS2 asm: only the vtable pointer is stored at offset 0 (no constructor body); placement new sets the PC vptr
	new (pmemory) CVehicleSoundSpec;
}

// 0x3b6828 CVehicleSoundSpec::~CVehicleSoundSpec
CVehicleSoundSpec::~CVehicleSoundSpec() {

  return;
}

// 0x3b6858 CVehicleSoundSpec::Initialise
bool CVehicleSoundSpec::Initialise(tVehicleModelUID vehicle) {
	// PS2 asm: virtual call GetVehicleSoundSpec(vehicle) on the singleton in slot 0x69; stores the result, returns != 0
	SVehicleSoundSpec *spec = ((IVehicleSoundSpecManager *)_7hamster_g_aSingletons[0x69])->GetVehicleSoundSpec(vehicle);
	this->m_pVSpec = spec;
	return spec != nullptr;
}

// 0x3b68a0 CVehicleSoundSpec::GetHornSpec
struct SHornSpec &CVehicleSoundSpec::GetHornSpec() {
  return this->m_pVSpec->hsHorn;
}

// 0x3b68b0 CVehicleSoundSpec::GetReverseSpec
struct SReverseSpec &CVehicleSoundSpec::GetReverseSpec() {
  return this->m_pVSpec->rsReverse;
}

// 0x3b68c0 CVehicleSoundSpec::GetSuspensionSpec
struct SSuspensionSpec &CVehicleSoundSpec::GetSuspensionSpec() {
  return this->m_pVSpec->ssSuspension;
}

// 0x3b68d0 CVehicleSoundSpec::GetAirBrakeSpec
struct SSampleSpec &CVehicleSoundSpec::GetAirBrakeSpec() {
  return this->m_pVSpec->ssAirBrake;
}

// 0x3b68e0 CVehicleSoundSpec::GetIgnitionSpec
struct SSampleSpec &CVehicleSoundSpec::GetIgnitionSpec() {
  return this->m_pVSpec->ssIgnition;
}

// 0x3b68f0 CVehicleSoundSpec::GetDoorOpenSpec
struct SSampleSpec &CVehicleSoundSpec::GetDoorOpenSpec() {
  return this->m_pVSpec->ssDoorOpen;
}

// 0x3b6900 CVehicleSoundSpec::GetDoorCloseSpec
struct SSampleSpec &CVehicleSoundSpec::GetDoorCloseSpec() {
  return this->m_pVSpec->ssDoorClose;
}

// 0x3b6910 CVehicleSoundSpec::GetNitroSpec
struct SSampleSpec &CVehicleSoundSpec::GetNitroSpec() {
  return this->m_pVSpec->ssNitro;
}

// 0x3b6920 CVehicleSoundSpec::GetWaterImpactSpec
struct SSampleSpec &CVehicleSoundSpec::GetWaterImpactSpec() {
  return this->m_pVSpec->ssWaterImpact;
}

// 0x3b6930 CVehicleSoundSpec::GetEngineDyingSpec
struct SSampleSpec &CVehicleSoundSpec::GetEngineDyingSpec() {
  return this->m_pVSpec->ssDying;
}

// 0x3b6940 CVehicleSoundSpec::GetFlatTyreSpec
struct SSampleSpec &CVehicleSoundSpec::GetFlatTyreSpec() {
  return this->m_pVSpec->ssFlatTyre;
}

// 0x3b6950 CVehicleSoundSpec::GetBlowoutSpec
struct SSampleSpec &CVehicleSoundSpec::GetBlowoutSpec() {
  return this->m_pVSpec->ssBlowout;
}

// 0x3b6960 CVehicleSoundSpec::GetRainSpec
struct SSampleSpec &CVehicleSoundSpec::GetRainSpec() {
  return this->m_pVSpec->ssRain;
}

// 0x3b6970 CVehicleSoundSpec::GetWakeSpec
struct SSampleSpec &CVehicleSoundSpec::GetWakeSpec() {
  return this->m_pVSpec->ssWake;
}

// 0x3b6980 CVehicleSoundSpec::GetLoadedEngineSpec
struct SEngineSpec &CVehicleSoundSpec::GetLoadedEngineSpec() {
  return this->m_pVSpec->esLoaded;
}

// 0x3b6990 CVehicleSoundSpec::GetUnloadedEngineSpec
struct SEngineSpec &CVehicleSoundSpec::GetUnloadedEngineSpec() {
  return this->m_pVSpec->esUnloaded;
}

// 0x3b69a0 CVehicleSoundSpec::GetHookUpSpec
struct SHookUpSpec &CVehicleSoundSpec::GetHookUpSpec() {
  return this->m_pVSpec->ssHookUp;
}

// 0x3b69b0 CVehicleSoundSpec::GetSlidingDoorSpec
struct SSampleSpec &CVehicleSoundSpec::GetSlidingDoorSpec() {
  return this->m_pVSpec->ssSlidingDoor;
}

// 0x3b69c0 CVehicleSoundSpec::GetCargoBayDoorSpec
struct SCargoBaySpec &CVehicleSoundSpec::GetCargoBayDoorSpec() {
  return this->m_pVSpec->ssCargoBayDoor;
}

// 0x3b69d0 CVehicleSoundSpec::GetWindowCrackSpec
struct SSampleSpec &CVehicleSoundSpec::GetWindowCrackSpec() {
  return this->m_pVSpec->ssWindowCrack;
}

// 0x3b69e0 CVehicleSoundSpec::GetWindowShatterSpec
struct SSampleSpec &CVehicleSoundSpec::GetWindowShatterSpec() {
  return this->m_pVSpec->ssWindowShatter;
}

// 0x3b69f0 CVehicleSoundSpec::GetVehicleType
uint32 CVehicleSoundSpec::GetVehicleType() {
  return this->m_pVSpec->vehicleType;
}

