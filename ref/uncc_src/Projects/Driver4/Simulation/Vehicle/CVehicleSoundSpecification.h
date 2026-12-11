// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_VEHICLE_CVEHICLESOUNDSPECIFICATION_H
#define PROJECTS_DRIVER4_SIMULATION_VEHICLE_CVEHICLESOUNDSPECIFICATION_H

struct SSampleSpec {
	int16 iBank;
	int8 iSample;
	int8 iVolume;
};

struct SCargoBaySpec {
	int16 iBank;
	int8 iOpen;
	int8 iClose;
	int8 iVolume;
	signed char unused[3];
};

struct SHookUpSpec {
	int16 iBank;
	int8 iHookUp;
	int8 iUnHook;
	int8 iVolume;
	signed char unused[3];
};

struct SEngineSpec {
	int16 iBank;
	signed char iSamples[4];
	int8 iVolume;
	int8 unused;
	SEngGraph sGraphs[4];
};

struct SHornSpec {
	SSampleSpec sample;
	uint8 uType;
	signed char unused[3];
};

struct SReverseSpec {
	SSampleSpec sample;
	uint8 uReverseType;
	signed char unused[3];
	float fReverseRatio;
	SEngGraph sGraph;
};

struct SSuspensionSpec {
	int16 iBank;
	signed char iSamples[3];
	int8 iVolume;
	signed char unused[2];
	float fThresholds[3];
};

extern size_t sizeof_cvehiclesoundspecification;
extern CFactory<CVehicleSoundSpec,EFactoryType_VehicleSoundSpecification,ECageType_End> factory_VehicleSoundSpec;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type CVehicleSoundSpec virtual table[26];
extern __vtbl_ptr_type IInterface virtual table[3];

void CreateInPlace_CVehicleSoundSpecification(void *pmemory);
creator_function_return_type hamster::CHamsterObjectCreator<CVehicleSoundSpec, IVehicleSoundSpecification>::Create();
void CVehicleSoundSpec::~CVehicleSoundSpec(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Vehicle_CVehicleSoundSpecification.cppDHaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_VEHICLE_CVEHICLESOUNDSPECIFICATION_H
