// STATUS: NOT STARTED

#include "DriveTypes.h"

struct CDriveTypeLookup : IDriveTypeLookup {
	CDriveTypeLookup& operator=();
	CDriveTypeLookup();
	/* vtable[1] */ virtual CDriveTypeLookup(CDriveTypeLookup*, int, void);
	CDriveTypeLookup();
	/* vtable[2] */ virtual EVehicleDriveType GetDriveType(tVehicleModelUID type);
	/* vtable[3] */ virtual Type GetDriveTypeProper(tVehicleModelUID type);
	/* vtable[5] */ virtual EAnimDriveType GetAnimDriveType(Type type);
	/* vtable[4] */ virtual EAnimDriveType GetAnimDriveType();
};

struct SHamsterObject_OnHeap<CDriveTypeLookup,hamster::ESingletonType,ESingletonType_DriveTypeLookup,IDriveTypeLookup> {
	SHamsterObject_OnHeap<CDriveTypeLookup,hamster::ESingletonType,ESingletonType_DriveTypeLookup,IDriveTypeLookup>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CDriveTypeLookup,hamster::ESingletonType,ESingletonType_DriveTypeLookup,IDriveTypeLookup>,hamster::SHamsterObject_InCage<CDriveTypeLookup,hamster::ESingletonType,ESingletonType_DriveTypeLookup,IDriveTypeLookup,ECageType_End> > : SHamsterObject_OnHeap<CDriveTypeLookup,hamster::ESingletonType,ESingletonType_DriveTypeLookup,IDriveTypeLookup> {
};

struct CHamsterObject<CDriveTypeLookup,hamster::ESingletonType,ESingletonType_DriveTypeLookup,IDriveTypeLookup,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CDriveTypeLookup,hamster::ESingletonType,ESingletonType_DriveTypeLookup,IDriveTypeLookup>,hamster::SHamsterObject_InCage<CDriveTypeLookup,hamster::ESingletonType,ESingletonType_DriveTypeLookup,IDriveTypeLookup,ECageType_End> > {
};

struct CSingleton<CDriveTypeLookup,ESingletonType_DriveTypeLookup,ECageType_End> : CHamsterObject<CDriveTypeLookup,hamster::ESingletonType,ESingletonType_DriveTypeLookup,IDriveTypeLookup,ECageType_End> {
};

CSingleton<CDriveTypeLookup,ESingletonType_DriveTypeLookup,ECageType_End> singleton_DriveTypeLookup;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type CDriveTypeLookup virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDriveTypeLookup::~CDriveTypeLookup,
		/* .__delta2 = */ -24728
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDriveTypeLookup::GetDriveType,
		/* .__delta2 = */ -24680
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDriveTypeLookup::GetDriveTypeProper,
		/* .__delta2 = */ -24640
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDriveTypeLookup::GetAnimDriveType,
		/* .__delta2 = */ -24552
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDriveTypeLookup::GetAnimDriveType,
		/* .__delta2 = */ -24632
	},
	/* [6] = */ {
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

creator_function_return_type hamster::CHamsterObjectCreator<CDriveTypeLookup, IDriveTypeLookup>::Create() {}

void CDriveTypeLookup::~CDriveTypeLookup(int __in_chrg) {
	IDriveTypeLookup *this;
	IInterface *this;
}

EVehicleDriveType CDriveTypeLookup::GetDriveType(tVehicleModelUID type) {}

Type CDriveTypeLookup::GetDriveTypeProper(tVehicleModelUID type) {}

EAnimDriveType CDriveTypeLookup::GetAnimDriveType(tVehicleModelUID type) {}

EAnimDriveType CDriveTypeLookup::GetAnimDriveType(Type type) {
	EAnimDriveType eADrive;
}

void _GLOBAL_$I$z__Projects_Driver4_Data_Vehicles_DriveTypes.cpp0Faaaa() {}
