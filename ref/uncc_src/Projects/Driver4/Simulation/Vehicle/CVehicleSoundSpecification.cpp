// STATUS: NOT STARTED

#include "CVehicleSoundSpecification.h"

struct CVehicleSoundSpec : IVehicleSoundSpecification {
private:
	SVehicleSoundSpec *m_pVSpec;
	
public:
	CVehicleSoundSpec& operator=();
	CVehicleSoundSpec();
	CVehicleSoundSpec();
	/* vtable[1] */ virtual CVehicleSoundSpec(CVehicleSoundSpec*, int, void);
	/* vtable[2] */ virtual bool Initialise(tVehicleModelUID vehicle);
	/* vtable[3] */ virtual SHornSpec& GetHornSpec();
	/* vtable[4] */ virtual SReverseSpec& GetReverseSpec();
	/* vtable[5] */ virtual SSuspensionSpec& GetSuspensionSpec();
	/* vtable[6] */ virtual SSampleSpec& GetAirBrakeSpec();
	/* vtable[7] */ virtual SSampleSpec& GetIgnitionSpec();
	/* vtable[8] */ virtual SSampleSpec& GetDoorOpenSpec();
	/* vtable[9] */ virtual SSampleSpec& GetDoorCloseSpec();
	/* vtable[10] */ virtual SSampleSpec& GetNitroSpec();
	/* vtable[11] */ virtual SSampleSpec& GetWaterImpactSpec();
	/* vtable[12] */ virtual SSampleSpec& GetEngineDyingSpec();
	/* vtable[13] */ virtual SSampleSpec& GetFlatTyreSpec();
	/* vtable[14] */ virtual SSampleSpec& GetBlowoutSpec();
	/* vtable[15] */ virtual SSampleSpec& GetRainSpec();
	/* vtable[16] */ virtual SSampleSpec& GetWakeSpec();
	/* vtable[17] */ virtual SEngineSpec& GetLoadedEngineSpec();
	/* vtable[18] */ virtual SEngineSpec& GetUnloadedEngineSpec();
	/* vtable[19] */ virtual SHookUpSpec& GetHookUpSpec();
	/* vtable[20] */ virtual SSampleSpec& GetSlidingDoorSpec();
	/* vtable[21] */ virtual SCargoBaySpec& GetCargoBayDoorSpec();
	/* vtable[22] */ virtual SSampleSpec& GetWindowCrackSpec();
	/* vtable[23] */ virtual SSampleSpec& GetWindowShatterSpec();
	/* vtable[24] */ virtual uint32 GetVehicleType();
};

struct SHamsterObject_OnHeap<CVehicleSoundSpec,hamster::EFactoryType,EFactoryType_VehicleSoundSpecification,IVehicleSoundSpecification> {
	SHamsterObject_OnHeap<CVehicleSoundSpec,hamster::EFactoryType,EFactoryType_VehicleSoundSpecification,IVehicleSoundSpecification>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CVehicleSoundSpec,hamster::EFactoryType,EFactoryType_VehicleSoundSpecification,IVehicleSoundSpecification>,hamster::SHamsterObject_InCage<CVehicleSoundSpec,hamster::EFactoryType,EFactoryType_VehicleSoundSpecification,IVehicleSoundSpecification,ECageType_End> > : SHamsterObject_OnHeap<CVehicleSoundSpec,hamster::EFactoryType,EFactoryType_VehicleSoundSpecification,IVehicleSoundSpecification> {
};

struct CHamsterObject<CVehicleSoundSpec,hamster::EFactoryType,EFactoryType_VehicleSoundSpecification,IVehicleSoundSpecification,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CVehicleSoundSpec,hamster::EFactoryType,EFactoryType_VehicleSoundSpecification,IVehicleSoundSpecification>,hamster::SHamsterObject_InCage<CVehicleSoundSpec,hamster::EFactoryType,EFactoryType_VehicleSoundSpecification,IVehicleSoundSpecification,ECageType_End> > {
};

struct CFactory<CVehicleSoundSpec,EFactoryType_VehicleSoundSpecification,ECageType_End> : CHamsterObject<CVehicleSoundSpec,hamster::EFactoryType,EFactoryType_VehicleSoundSpecification,IVehicleSoundSpecification,ECageType_End> {
};

size_t sizeof_cvehiclesoundspecification = 8;
CFactory<CVehicleSoundSpec,EFactoryType_VehicleSoundSpecification,ECageType_End> factory_VehicleSoundSpec;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type CVehicleSoundSpec virtual table[26] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSoundSpec::~CVehicleSoundSpec,
		/* .__delta2 = */ 26664
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSoundSpec::Initialise,
		/* .__delta2 = */ 26712
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSoundSpec::GetHornSpec,
		/* .__delta2 = */ 26784
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSoundSpec::GetReverseSpec,
		/* .__delta2 = */ 26800
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSoundSpec::GetSuspensionSpec,
		/* .__delta2 = */ 26816
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSoundSpec::GetAirBrakeSpec,
		/* .__delta2 = */ 26832
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSoundSpec::GetIgnitionSpec,
		/* .__delta2 = */ 26848
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSoundSpec::GetDoorOpenSpec,
		/* .__delta2 = */ 26864
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSoundSpec::GetDoorCloseSpec,
		/* .__delta2 = */ 26880
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSoundSpec::GetNitroSpec,
		/* .__delta2 = */ 26896
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSoundSpec::GetWaterImpactSpec,
		/* .__delta2 = */ 26912
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSoundSpec::GetEngineDyingSpec,
		/* .__delta2 = */ 26928
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSoundSpec::GetFlatTyreSpec,
		/* .__delta2 = */ 26944
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSoundSpec::GetBlowoutSpec,
		/* .__delta2 = */ 26960
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSoundSpec::GetRainSpec,
		/* .__delta2 = */ 26976
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSoundSpec::GetWakeSpec,
		/* .__delta2 = */ 26992
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSoundSpec::GetLoadedEngineSpec,
		/* .__delta2 = */ 27008
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSoundSpec::GetUnloadedEngineSpec,
		/* .__delta2 = */ 27024
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSoundSpec::GetHookUpSpec,
		/* .__delta2 = */ 27040
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSoundSpec::GetSlidingDoorSpec,
		/* .__delta2 = */ 27056
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSoundSpec::GetCargoBayDoorSpec,
		/* .__delta2 = */ 27072
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSoundSpec::GetWindowCrackSpec,
		/* .__delta2 = */ 27088
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSoundSpec::GetWindowShatterSpec,
		/* .__delta2 = */ 27104
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSoundSpec::GetVehicleType,
		/* .__delta2 = */ 27120
	},
	/* [25] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CreateInPlace_CVehicleSoundSpecification(void *pmemory) {}

creator_function_return_type hamster::CHamsterObjectCreator<CVehicleSoundSpec, IVehicleSoundSpecification>::Create() {}

void CVehicleSoundSpec::~CVehicleSoundSpec(int __in_chrg) {
	IVehicleSoundSpecification *this;
	IInterface *this;
}

bool CVehicleSoundSpec::Initialise(tVehicleModelUID vehicle) {}

SHornSpec& CVehicleSoundSpec::GetHornSpec() {}

SReverseSpec& CVehicleSoundSpec::GetReverseSpec() {}

SSuspensionSpec& CVehicleSoundSpec::GetSuspensionSpec() {}

SSampleSpec& CVehicleSoundSpec::GetAirBrakeSpec() {}

SSampleSpec& CVehicleSoundSpec::GetIgnitionSpec() {}

SSampleSpec& CVehicleSoundSpec::GetDoorOpenSpec() {}

SSampleSpec& CVehicleSoundSpec::GetDoorCloseSpec() {}

SSampleSpec& CVehicleSoundSpec::GetNitroSpec() {}

SSampleSpec& CVehicleSoundSpec::GetWaterImpactSpec() {}

SSampleSpec& CVehicleSoundSpec::GetEngineDyingSpec() {}

SSampleSpec& CVehicleSoundSpec::GetFlatTyreSpec() {}

SSampleSpec& CVehicleSoundSpec::GetBlowoutSpec() {}

SSampleSpec& CVehicleSoundSpec::GetRainSpec() {}

SSampleSpec& CVehicleSoundSpec::GetWakeSpec() {}

SEngineSpec& CVehicleSoundSpec::GetLoadedEngineSpec() {}

SEngineSpec& CVehicleSoundSpec::GetUnloadedEngineSpec() {}

SHookUpSpec& CVehicleSoundSpec::GetHookUpSpec() {}

SSampleSpec& CVehicleSoundSpec::GetSlidingDoorSpec() {}

SCargoBaySpec& CVehicleSoundSpec::GetCargoBayDoorSpec() {}

SSampleSpec& CVehicleSoundSpec::GetWindowCrackSpec() {}

SSampleSpec& CVehicleSoundSpec::GetWindowShatterSpec() {}

uint32 CVehicleSoundSpec::GetVehicleType() {}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Vehicle_CVehicleSoundSpecification.cppDHaaaa() {}
