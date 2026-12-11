// STATUS: NOT STARTED

#include "CVehicleSpecificationModule.h"

struct IVehicleSpecificationModule : IInterface {
};

struct cFixedStack<SOldVehicleHierarchyHeader *,12> {
private:
	SOldVehicleHierarchyHeader *m_Stack[12];
	SOldVehicleHierarchyHeader **m_pNext;
	
public:
	cFixedStack();
	bool empty();
	int size();
	SOldVehicleHierarchyHeader*& top();
	void push();
	void pop();
	void pop();
	SOldVehicleHierarchyHeader*& operator[]();
	SOldVehicleHierarchyHeader*& operator[]();
	void reset();
	void clear();
	SOldVehicleHierarchyHeader** raw();
private:
	cFixedStack();
	cFixedStack<SOldVehicleHierarchyHeader *,12>& operator=();
};

struct CVehicleSpecificationModule : IChunkDataModule, IVehicleSpecificationModule {
private:
	cFixedStack<SOldVehicleHierarchyHeader *,12> m_vehicleData;
	
public:
	CVehicleSpecificationModule& operator=(CVehicleSpecificationModule*, CVehicleSpecificationModule&, void);
	CVehicleSpecificationModule(CVehicleSpecificationModule*, CVehicleSpecificationModule&, void);
	CVehicleSpecificationModule(CVehicleSpecificationModule*, void);
	/* vtable[6] */ virtual CVehicleSpecificationModule(CVehicleSpecificationModule*, int, void);
	void Initialise(CVehicleSpecificationModule*, void);
	/* vtable[1] */ virtual void RegisterData(uint32 nContainerId, CFileChunker *pFileChunker, uint32 nChunk);
	/* vtable[2] */ virtual void RegisterData(CVehicleSpecificationModule*, unsigned int, CFileChunker*, unsigned int, void);
	/* vtable[3] */ virtual void UnRegisterData();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct SHamsterObject_OnHeap<{anonymous}::CVehicleSpecificationModule,hamster::EFactoryType,EFactoryType_VehicleSpecificationModule,IChunkDataModule> {
	SHamsterObject_OnHeap<{anonymous}::CVehicleSpecificationModule,hamster::EFactoryType,EFactoryType_VehicleSpecificationModule,IChunkDataModule>& operator=(SHamsterObject_OnHeap<{anonymous}::CVehicleSpecificationModule,hamster::EFactoryType,EFactoryType_VehicleSpecificationModule,IChunkDataModule>*, SHamsterObject_OnHeap<{anonymous}::CVehicleSpecificationModule,hamster::EFactoryType,EFactoryType_VehicleSpecificationModule,IChunkDataModule>&, void);
	SHamsterObject_OnHeap(SHamsterObject_OnHeap<{anonymous}::CVehicleSpecificationModule,hamster::EFactoryType,EFactoryType_VehicleSpecificationModule,IChunkDataModule>*, SHamsterObject_OnHeap<{anonymous}::CVehicleSpecificationModule,hamster::EFactoryType,EFactoryType_VehicleSpecificationModule,IChunkDataModule>&, void);
	SHamsterObject_OnHeap(SHamsterObject_OnHeap<{anonymous}::CVehicleSpecificationModule,hamster::EFactoryType,EFactoryType_VehicleSpecificationModule,IChunkDataModule>*, void);
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<{anonymous}::CVehicleSpecificationModule,hamster::EFactoryType,EFactoryType_VehicleSpecificationModule,IChunkDataModule>,hamster::SHamsterObject_InCage<{anonymous}::CVehicleSpecificationModule,hamster::EFactoryType,EFactoryType_VehicleSpecificationModule,IChunkDataModule,ECageType_End> > : SHamsterObject_OnHeap<{anonymous}::CVehicleSpecificationModule,hamster::EFactoryType,EFactoryType_VehicleSpecificationModule,IChunkDataModule> {
};

struct CHamsterObject<{anonymous}::CVehicleSpecificationModule,hamster::EFactoryType,EFactoryType_VehicleSpecificationModule,IChunkDataModule,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<{anonymous}::CVehicleSpecificationModule,hamster::EFactoryType,EFactoryType_VehicleSpecificationModule,IChunkDataModule>,hamster::SHamsterObject_InCage<{anonymous}::CVehicleSpecificationModule,hamster::EFactoryType,EFactoryType_VehicleSpecificationModule,IChunkDataModule,ECageType_End> > {
};

struct CFactory<{anonymous}::CVehicleSpecificationModule,EFactoryType_VehicleSpecificationModule,ECageType_End> : CHamsterObject<{anonymous}::CVehicleSpecificationModule,hamster::EFactoryType,EFactoryType_VehicleSpecificationModule,IChunkDataModule,ECageType_End> {
};

__vtbl_ptr_type {anonymous}::CVehicleSpecificationModule::IVehicleSpecificationModule virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &{anonymous}::CVehicleSpecificationModule::~CVehicleSpecificationModule,
		/* .__delta2 = */ 1192
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type {anonymous}::CVehicleSpecificationModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &{anonymous}::CVehicleSpecificationModule::RegisterData,
		/* .__delta2 = */ -14096
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &{anonymous}::CVehicleSpecificationModule::RegisterData,
		/* .__delta2 = */ -14000
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &{anonymous}::CVehicleSpecificationModule::UnRegisterData,
		/* .__delta2 = */ -13888
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &{anonymous}::CVehicleSpecificationModule::AreYouDoneYet,
		/* .__delta2 = */ -13808
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &{anonymous}::CVehicleSpecificationModule::GetChunkID,
		/* .__delta2 = */ -13800
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &{anonymous}::CVehicleSpecificationModule::~CVehicleSpecificationModule,
		/* .__delta2 = */ 1192
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<{anonymous}::CVehicleSpecificationModule,EFactoryType_VehicleSpecificationModule,ECageType_End> {anonymous}::factory_vehicleSpecificationModule;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type IChunkDataModule virtual table[8] = {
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
		/* .__pfn = */ &IChunkDataModule::RegisterData,
		/* .__delta2 = */ -28840
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataModule::~IChunkDataModule,
		/* .__delta2 = */ -28008
	},
	/* [7] = */ {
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

void {anonymous}::CVehicleSpecificationModule::~CVehicleSpecificationModule(int __in_chrg) {
	IChunkDataModule *this;
	SDataModule *this;
}

void {anonymous}::CVehicleSpecificationModule::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {
	void *pData;
}

void {anonymous}::CVehicleSpecificationModule::RegisterData(uint32 nContainerId, CFileChunker *pFileChunker, uint32 nChunk) {
	void *pData;
}

void {anonymous}::CVehicleSpecificationModule::UnRegisterData() {}

bool {anonymous}::CVehicleSpecificationModule::AreYouDoneYet() {}

uint32 {anonymous}::CVehicleSpecificationModule::GetChunkID() {}

creator_function_return_type hamster::CHamsterObjectCreator<{anonymous}::CVehicleSpecificationModule, IChunkDataModule>::Create() {
	cFixedStack<SOldVehicleHierarchyHeader *,12> *this;
}

void IChunkDataModule::RegisterData() {}

void IChunkDataModule::~IChunkDataModule(int __in_chrg) {
	SDataModule *this;
}

void _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Data_CVehicleSpecificationModule.cpp8qbaaa() {}
