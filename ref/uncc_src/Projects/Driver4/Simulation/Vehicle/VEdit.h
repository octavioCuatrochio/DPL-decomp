// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_VEHICLE_VEDIT_H
#define PROJECTS_DRIVER4_SIMULATION_VEHICLE_VEDIT_H

enum ePhysicalKitPart {
	eSkirts = 0,
	eEngine1 = 1,
	eEngine2 = 2,
	eEngine3 = 3,
	eBullBar = 4,
	eVentedBonnet = 5,
	eNumPhysicalKitParts = 6
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

eKitPartPhysicsEffect MatchKitPartPhysicsEffectName(char *Token);
void ReadVVars();
ePhysicalKitPart MatchKitPartName(char *Token);

#endif // PROJECTS_DRIVER4_SIMULATION_VEHICLE_VEDIT_H
