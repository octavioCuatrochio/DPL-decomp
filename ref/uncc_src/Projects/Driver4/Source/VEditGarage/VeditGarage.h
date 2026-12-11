// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SOURCE_VEDITGARAGE_VEDITGARAGE_H
#define PROJECTS_DRIVER4_SOURCE_VEDITGARAGE_VEDITGARAGE_H

enum eGarages {
	eGarageNone = -1,
	eGarageHuntsPoint = 0,
	eGarageJersey = 1,
	eGarageLaGuardia = 2,
	eGarageSafehouse = 3
};

extern SVeditTestTrackInfo veditGarage::g_veditInfo;
extern uint32 veditGarage::g_uGarageOptions;
extern eGarages veditGarage::g_TeleportRequest;
extern float veditGarage::GarageDisplayHeadings[4];
extern float veditGarage::GarageExitHeadings[4];
extern float veditGarage::GarageOnFootExitHeadings[3];
extern MAv4 veditGarage::GarageDisplayPositions[4];
extern MAv4 veditGarage::GarageExitPositions[4];
extern MAv4 veditGarage::GarageOnFootExitPositions[3];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

eGarages veditGarage::GetNearestGarage(MAv4ref playerpos, bool &teleportrequired);
int veditGarage::FindCarInGarage(tVehicleModelUID findid);
void veditGarage::AddVehicleToGarage(tVehicleModelUID id);
MAreal veditGarage::GetGarageDisplayHeading(eGarages garage);
MAv4 veditGarage::GetGarageDisplayPosition(eGarages garage);
MAv4 veditGarage::GetGarageExitPosition(eGarages garage);
MAreal veditGarage::GetGarageExitHeading(eGarages garage);
MAv4 veditGarage::GetGarageOnFootExitPosition(eGarages garage);
MAreal veditGarage::GetGarageOnFootExitHeading(eGarages garage);
bool veditGarage::IsSafeHouseUnlockedYet();
void veditGarage::InitGarageOptions();
void veditGarage::EnableGarageOption(EGarageOptions eOption, bool bEnable);
bool veditGarage::IsGarageOptionEnabled(EGarageOptions eOption);
void _GLOBAL_$I$z__Projects_Driver4_Source_VEditGarage_VeditGarage.cpp4Gaaaa();

#endif // PROJECTS_DRIVER4_SOURCE_VEDITGARAGE_VEDITGARAGE_H
