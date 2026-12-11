// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_ACQUIRABLEVEHICLEMANAGER_ACQUIRABLEVEHICLEMANAGER_H
#define PROJECTS_DRIVER4_SIMULATION_ACQUIRABLEVEHICLEMANAGER_ACQUIRABLEVEHICLEMANAGER_H

struct AcquirableVehicleManagerInterface : IInterface {
	AcquirableVehicleManagerInterface& operator=();
	AcquirableVehicleManagerInterface();
	AcquirableVehicleManagerInterface();
	/* vtable[1] */ virtual AcquirableVehicleManagerInterface(AcquirableVehicleManagerInterface*, int, void);
	/* vtable[2] */ virtual float acquirableVehicleManagerMaximumHeight();
	/* vtable[3] */ virtual float acquirableVehicleManagerMaximumDistance();
	/* vtable[4] */ virtual unsigned int acquirableVehicleManagerNumberOfVehicles();
	/* vtable[5] */ virtual CAutoPtr<IVehicle,int> acquirableVehicleManagerVehicle();
	/* vtable[6] */ virtual CAutoPtr<IVehicle,int> acquirableVehicleManagerClosestVehicle();
	/* vtable[7] */ virtual void acquirableVehicleManagerBorrowVehicle();
	/* vtable[8] */ virtual void acquirableVehicleManagerReturnVehicle();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

CAutoPtr<IVehicle,int> AcquirableVehicleManager::closestVehicle(AcquirableVehicleManagerInterface &acquirableVehicleManager, CAutoPtr<const ICharacter,int> piCharacter, float maximumDistance, float maximumSpeed, float maximumHeight);
float AcquirableVehicleManager::defaultMaximumHeight();
float AcquirableVehicleManager::defaultMaximumDistance();
float AcquirableVehicleManager::maximumHeight(AcquirableVehicleManagerInterface &acquirableVehicleManager);
float AcquirableVehicleManager::maximumDistance(AcquirableVehicleManagerInterface &acquirableVehicleManager);

#endif // PROJECTS_DRIVER4_SIMULATION_ACQUIRABLEVEHICLEMANAGER_ACQUIRABLEVEHICLEMANAGER_H
