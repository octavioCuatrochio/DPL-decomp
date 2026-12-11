// STATUS: NOT STARTED

#include "VeditGarage.h"

struct SVeditTestTrackInfo {
	bool m_bTestTrackActive;
	bool m_bWasInGarage;
};

enum EGarageOptions {
	eGarageOptions_AllOff = 0,
	eGarageOptions_Repair = 1,
	eGarageOptions_MaskID = 2,
	eGarageOptions_VehicleSelect = 4,
	eGarageOptions_Bodywork = 8,
	eGarageOptions_PerformanceParts = 16,
	eGarageOptions_Accessories = 32,
	eGarageOptions_Respray = 64,
	eGarageOptions_Teleport = 128,
	eGarageOptions_Safehouse = 256,
	eGarageOptions_TestTrack = 512
};

SVeditTestTrackInfo veditGarage::g_veditInfo = {
	/* .m_bTestTrackActive = */ false,
	/* .m_bWasInGarage = */ false
};

uint32 veditGarage::g_uGarageOptions = 1023;
eGarages veditGarage::g_TeleportRequest = eGarageNone;

float veditGarage::GarageDisplayHeadings[4] = {
	/* [0] = */ 180.f,
	/* [1] = */ 270.f,
	/* [2] = */ 90.f,
	/* [3] = */ 0.f
};

float veditGarage::GarageExitHeadings[4] = {
	/* [0] = */ 1.f,
	/* [1] = */ -0.5f,
	/* [2] = */ 0.5f,
	/* [3] = */ 0.f
};

float veditGarage::GarageOnFootExitHeadings[3];
MAv4 veditGarage::GarageDisplayPositions[4];
MAv4 veditGarage::GarageExitPositions[4];
MAv4 veditGarage::GarageOnFootExitPositions[3];
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

eGarages veditGarage::GetNearestGarage(MAv4ref playerpos, bool &teleportrequired) {
	MAreal L1;
	MAreal L2;
	MAreal L3;
	MAreal L4;
}

int veditGarage::FindCarInGarage(tVehicleModelUID findid) {
	uint id;
	uint i;
	int garageID;
	uint base_vehicle_UID;
}

void veditGarage::AddVehicleToGarage(tVehicleModelUID id) {
	uint firstfree;
	uint j;
	int garageID;
	uint base_vehicle_UID;
	uint base_vehicle_UID;
	int garageID;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
}

MAreal veditGarage::GetGarageDisplayHeading(eGarages garage) {}

MAv4 veditGarage::GetGarageDisplayPosition(eGarages garage) {}

MAv4 veditGarage::GetGarageExitPosition(eGarages garage) {}

MAreal veditGarage::GetGarageExitHeading(eGarages garage) {}

MAv4 veditGarage::GetGarageOnFootExitPosition(eGarages garage) {}

MAreal veditGarage::GetGarageOnFootExitHeading(eGarages garage) {}

bool veditGarage::IsSafeHouseUnlockedYet() {}

void veditGarage::InitGarageOptions() {}

void veditGarage::EnableGarageOption(EGarageOptions eOption, bool bEnable) {}

bool veditGarage::IsGarageOptionEnabled(EGarageOptions eOption) {}

void _GLOBAL_$I$z__Projects_Driver4_Source_VEditGarage_VeditGarage.cpp4Gaaaa() {}
