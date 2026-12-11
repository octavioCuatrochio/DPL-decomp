// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Shared-D4/Include/CrossPlatform/Attractor/FunctionsImplementation.h
// Bodies: python3 -I tools/agent.py body Projects/Shared-D4/Include/CrossPlatform/Attractor/FunctionsImplementation.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x397a28 attractor::GetSize
uint32_t attractor__GetSize(uint32_t type) {
	return unsigned_int_attractor__impl__GetSize_void_(type);
}

// 0x398230 unsigned int attractor::impl::GetSize<void>
uint32_t unsigned_int_attractor__impl__GetSize_void_(uint32_t type) {
  switch(type) {
  case 0:
  case 2:
  case 6:
  case 9:
  case 10:
    return 8;
  case 1:
  case 0xb:
  case 0xf:
    return 10;
  case 3:
  case 0xc:
    return 0xc;
  case 4:
  case 5:
  case 0xd:
  case 0xe:
    return 0x12;
  case 7:
    return 0x16;
  case 8:
    return 0x10;
  default:
    return 0;
  }
}

// 0x3987e0 EAttractorSubType attractor::impl::GetFirstSubTypeFor<void>
EAttractorSubType EAttractorSubType_attractor__impl__GetFirstSubTypeFor_void_(uint32_t type) {
  switch(type) {
  case 0:
    return EAttractorSubType_None_Last;
  case 1:
    return EAttractorSubType_ParkedVehicle_Generic;
  case 2:
    return EAttractorSubType_AntiParking_Last;
  case 3:
    return EAttractorSubType_Tree_Small;
  case 4:
    return EAttractorSubType_StreetLight_GlowAndPool;
  case 5:
    return EAttractorSubType_TrafficLight_Last;
  case 6:
    return EAttractorSubType_Sound_Last;
  case 7:
    return EAttractorSubType_ParticleEffect_Last;
  case 8:
    return EAttractorSubType_VolumeParticleEffect_RuntimeLitter;
  case 9:
    return EAttractorSubType_Collectable_Last;
  case 10:
    return EAttractorSubType_CharacterSnapToLocation_Last;
  case 0xb:
    return EAttractorSubType_GunEffect_MuzzleFlashPistol;
  case 0xc:
    return EAttractorSubType_GarageDisplayPosition_Last;
  case 0xd:
    return EAttractorSubType_SoundVolume_AmbientLevel;
  case 0xe:
    return EAttractorSubType_EnvironmentLight_Ambient;
  case 0xf:
    return EAttractorSubType_ParkedPed_Generic;
  default:
    return EAttractorSubType_None;
  }
}

// 0x398890 EAttractorSubType attractor::impl::GetLastSubTypeFor<void>
EAttractorSubType EAttractorSubType_attractor__impl__GetLastSubTypeFor_void_(uint32_t type) {
  switch(type) {
  case 0:
    return EAttractorSubType_None_Last;
  case 1:
    return EAttractorSubType_ParkedVehicle_Last;
  case 2:
    return EAttractorSubType_AntiParking_Last;
  case 3:
    return EAttractorSubType_Tree_Last;
  case 4:
    return EAttractorSubType_StreetLight_Last;
  case 5:
    return EAttractorSubType_TrafficLight_Last;
  case 6:
    return EAttractorSubType_Sound_Last;
  case 7:
    return EAttractorSubType_ParticleEffect_Last;
  case 8:
    return EAttractorSubType_VolumeParticleEffect_Last;
  case 9:
    return EAttractorSubType_Collectable_Last;
  case 10:
    return EAttractorSubType_CharacterSnapToLocation_Last;
  case 0xb:
    return EAttractorSubType_GunEffect_Last;
  case 0xc:
    return EAttractorSubType_GarageDisplayPosition_Last;
  case 0xd:
    return EAttractorSubType_SoundVolume_Last;
  case 0xe:
    return EAttractorSubType_EnvironmentLight_Last;
  case 0xf:
    return EAttractorSubType_ParkedPed_Last;
  default:
    return EAttractorSubType_None;
  }
}

// 0x39b1d0 unsigned int attractor::impl::GetCombinedVersion<void>
uint32_t unsigned_int_attractor__impl__GetCombinedVersion_void_() {
  return 0x1b;
}

