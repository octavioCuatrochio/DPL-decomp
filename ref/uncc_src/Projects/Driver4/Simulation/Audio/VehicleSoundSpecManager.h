// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_AUDIO_VEHICLESOUNDSPECMANAGER_H
#define PROJECTS_DRIVER4_SIMULATION_AUDIO_VEHICLESOUNDSPECMANAGER_H

struct IVehicleSoundSpecManager : IInterface {
	IVehicleSoundSpecManager& operator=();
	IVehicleSoundSpecManager();
	IVehicleSoundSpecManager();
	/* vtable[1] */ virtual IVehicleSoundSpecManager(IVehicleSoundSpecManager*, int, void);
	/* vtable[2] */ virtual bool Initialise();
	/* vtable[3] */ virtual void RegisterVehicleSoundSpec();
	/* vtable[4] */ virtual void UnregisterVehicleSoundSpec();
	/* vtable[5] */ virtual SVehicleSoundSpec* GetVehicleSoundSpec();
};

struct SVehicleSoundSpec {
	int32 eVehicleID;
	SEngineSpec esLoaded;
	SEngineSpec esUnloaded;
	SHornSpec hsHorn;
	SReverseSpec rsReverse;
	SSampleSpec ssAirBrake;
	SSampleSpec ssIgnition;
	SSampleSpec ssDoorOpen;
	SSampleSpec ssDoorClose;
	SSampleSpec ssNitro;
	SSampleSpec ssWaterImpact;
	SSampleSpec ssDying;
	SSampleSpec ssFlatTyre;
	SSampleSpec ssBlowout;
	SSampleSpec ssRain;
	SSampleSpec ssWake;
	SSampleSpec ssSlidingDoor;
	SSampleSpec ssWindowCrack;
	SSampleSpec ssWindowShatter;
	SCargoBaySpec ssCargoBayDoor;
	SHookUpSpec ssHookUp;
	SSuspensionSpec ssSuspension;
	uint32 vehicleType;
};

extern __vtbl_ptr_type CVehicleSoundSpecManager::ITask virtual table[4];
extern __vtbl_ptr_type CVehicleSoundSpecManager virtual table[7];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<CVehicleSoundSpecManager,ESingletonType_VehicleSoundSpecManager,ECageType_End> singleton_VehicleSoundSpecManager;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CVehicleSoundSpecManager::~CVehicleSoundSpecManager(int __in_chrg);
SVehicleSoundSpec** SVehicleSoundSpec ** find<SVehicleSoundSpec **, SVehicleSoundSpec *>(SVehicleSoundSpec **__first, SVehicleSoundSpec **__last, SVehicleSoundSpec *&__val);
creator_function_return_type hamster::CHamsterObjectCreator<CVehicleSoundSpecManager, IVehicleSoundSpecManager>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_VehicleSoundSpecManager.cppnNaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_AUDIO_VEHICLESOUNDSPECMANAGER_H
