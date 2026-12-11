// STATUS: NOT STARTED

#include "HACK_VehicleTypeSelection.h"

struct sNameToEVehicleType {
	char str[128];
	int type;
};

static int VEHICLE_SELECTION_HACK::numVehicles = 0;
static int VEHICLE_SELECTION_HACK::currentVehicle = -1;
static int VEHICLE_SELECTION_HACK::currentVehicleType = -1;
sNameToEVehicleType *VEHICLE_SELECTION_HACK::NameToEVehicleTypeMatch = NULL;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void VEHICLE_SELECTION_HACK::HACK_ConstructVehicleLookupTables() {
	CTextFileParser fileParser;
	int counter;
	char *buffer;
	char token[128];
}

void VEHICLE_SELECTION_HACK::AllocateVehicleSelectionHackTable() {}

void VEHICLE_SELECTION_HACK::FreeVehicleSelectionHackTable() {}

int VEHICLE_SELECTION_HACK::TEMPHACK_GetVehicleType(char *vehicleName) {
	sNameToEVehicleType *current;
	int i;
}

int VEHICLE_SELECTION_HACK::GetCurrentVehicleType() {}

int VEHICLE_SELECTION_HACK::GetNumVehicles() {}

int VEHICLE_SELECTION_HACK::GetVehicleIndex() {}

char* VEHICLE_SELECTION_HACK::GetCurrentVehicleName() {}

char* VEHICLE_SELECTION_HACK::GetVehicleName(int index) {}

void VEHICLE_SELECTION_HACK::UpdateCurrentVehicleType() {}

void VEHICLE_SELECTION_HACK::PrevVehicle() {}

void VEHICLE_SELECTION_HACK::NextVehicle() {}
