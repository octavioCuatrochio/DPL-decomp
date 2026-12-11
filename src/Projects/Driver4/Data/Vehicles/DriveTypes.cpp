// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Data/Vehicles/DriveTypes.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Vehicles/DriveTypes.cpp
#include "dpl.h"

// 0x399f68 CDriveTypeLookup::~CDriveTypeLookup
CDriveTypeLookup::~CDriveTypeLookup() {
	// empty in original (only the vtable reset and optional delete, done by C++)
}

// 0x399f98 CDriveTypeLookup::GetDriveType
EVehicleDriveType CDriveTypeLookup::GetDriveType(tVehicleModelUID type) {
	return (EVehicleDriveType)GetDriveTypeProper(type);
}

// 0x399fc0 CDriveTypeLookup::GetDriveTypeProper
Type__6_7852 CDriveTypeLookup::GetDriveTypeProper(tVehicleModelUID type) {
	return Sedan;
}

// 0x399fc8 CDriveTypeLookup::GetAnimDriveType
EAnimDriveType CDriveTypeLookup::GetAnimDriveType(tVehicleModelUID type) {
	return GetAnimDriveType(GetDriveTypeProper(type));
}

// 0x39a018 CDriveTypeLookup::GetAnimDriveType
EAnimDriveType CDriveTypeLookup::GetAnimDriveType(Type__6_7852 type) {
	switch (type) {
	case SportsCar:
		return eADrive_SportsCar;
	case Sedan:
		return eADrive_Sedan;
	case Pickup:
		return eADrive_FWD;
	case Truck:
		return eADrive_Truck;
	case Boat:
		return eADrive_Boat;
	case SportsBike:
		return eADrive_SportsBike;
	case Cruiser:
		return eADrive_CruiserBike;
	case Scooter:
		return eADrive_ScooterBike;
	default:
		return eADrive_Sedan;
	}
}
