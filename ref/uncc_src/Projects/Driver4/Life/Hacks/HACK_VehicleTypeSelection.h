// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_HACKS_HACK_VEHICLETYPESELECTION_H
#define PROJECTS_DRIVER4_LIFE_HACKS_HACK_VEHICLETYPESELECTION_H

extern sNameToEVehicleType *VEHICLE_SELECTION_HACK::NameToEVehicleTypeMatch;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void VEHICLE_SELECTION_HACK::HACK_ConstructVehicleLookupTables();
void VEHICLE_SELECTION_HACK::AllocateVehicleSelectionHackTable();
void VEHICLE_SELECTION_HACK::FreeVehicleSelectionHackTable();
int VEHICLE_SELECTION_HACK::TEMPHACK_GetVehicleType(char *vehicleName);
int VEHICLE_SELECTION_HACK::GetCurrentVehicleType();
int VEHICLE_SELECTION_HACK::GetNumVehicles();
int VEHICLE_SELECTION_HACK::GetVehicleIndex();
char* VEHICLE_SELECTION_HACK::GetCurrentVehicleName();
char* VEHICLE_SELECTION_HACK::GetVehicleName(int index);
void VEHICLE_SELECTION_HACK::UpdateCurrentVehicleType();
void VEHICLE_SELECTION_HACK::PrevVehicle();
void VEHICLE_SELECTION_HACK::NextVehicle();

#endif // PROJECTS_DRIVER4_LIFE_HACKS_HACK_VEHICLETYPESELECTION_H
