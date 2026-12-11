// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_CHECKFORVEHICLEENTRY_H
#define PROJECTS_DRIVER4_LIFE_CHECKFORVEHICLEENTRY_H

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

bool CheckVehicleEntryTargetByCylinder(CAutoPtr<const ICharacter,int> piCharacter, CAutoPtr<const IVehicle,int> piVehicle, MAv4ref targetPosition);
bool IsVehicleEntryDoorAvailable(CAutoPtr<IVehicle,int> piVehicle, EVehicleDoor door, bool bCheckEntry, bool bCheckPlayer, CAutoPtr<ICharacter,int> piCharacter);
CAutoPtr<IVehicle,int> FindClosestVehicleForEntry(CAutoPtr<const ICharacter,int> piCharacter, EVehicleDoor &eDoor, bool bShyOfPassengers, bool bWillDrive, bool bCheckBack, bool bCheckOrientation);
void CheckForVehicleEntry(CAutoPtr<ICharacter,int> piCharacter, bool bShyOfPassengers, bool bWillDrive, bool bCheckBack);

#endif // PROJECTS_DRIVER4_LIFE_CHECKFORVEHICLEENTRY_H
