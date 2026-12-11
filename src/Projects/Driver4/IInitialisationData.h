// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/IInitialisationData.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/IInitialisationData.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x39f248 IInitialisationData::CopSwingingBumpersAllowed
bool IInitialisationData::CopSwingingBumpersAllowed() {
  return false;
}

// 0x39f250 IInitialisationData::VehicleSpoolingIsFrozen
bool IInitialisationData::VehicleSpoolingIsFrozen() {
  return false;
}

// 0x39f258 IInitialisationData::RigTruckWheelsAreUndetachable
bool IInitialisationData::RigTruckWheelsAreUndetachable() {
  return false;
}

// 0x39f260 IInitialisationData::RigTruckCannotDisconnect
bool IInitialisationData::RigTruckCannotDisconnect() {
  return false;
}

// 0x39f268 IInitialisationData::LooseCarDoorsDisallowed
bool IInitialisationData::LooseCarDoorsDisallowed() {
  return false;
}

