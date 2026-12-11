// STATUS: PORTED
// bucket: header   PS2 file: Projects/Vehicles/Dev/Vehicles/Simulation/network/D4RemoveNetwork.cpp
#include "dpl.h"

// 0x1eea38 GetNumberofAquirableNetworkVehicles
unsigned int GetNumberofAquirableNetworkVehicles() {
    return 0;
}

// 0x1eea40 GetAquirableNetworkVehicle
struct CAutoPtr_IVehicle_int_ GetAquirableNetworkVehicle(unsigned int _Idx) {
    struct CAutoPtr_IVehicle_int_ r;
    r.m_pPointer = nullptr;
    return r;
}

// 0x1eea48 NetworkAddAIVehicle
bool NetworkAddAIVehicle(struct AIVehicleClass *_aivehicle) {
    return true;
}

// 0x1eea50 NetworkRemoveAIVehicle
bool NetworkRemoveAIVehicle(struct AIVehicleClass *_aivehicle) {
    return true;
}

// 0x1eea58 NetworkCharacterDamage
bool NetworkCharacterDamage(struct CAutoPtr_ICharacter_int_ _character, float amount, struct MAv4 *from, EWeapons *weapon, bool headShot) {
    return false;
}

// 0x1eea60 PublishVehicle
void PublishVehicle(struct CAutoPtr_IVehicle_int_ _vehicle) {
    // empty in original
}

// 0x1eea68 RemoveVehicle
void RemoveVehicle(unsigned int _handle) {
    // empty in original
}
