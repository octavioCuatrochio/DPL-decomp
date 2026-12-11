// STATUS: NOT STARTED

#include "LifeEventCreationData.h"

struct ILifeEventCreationData_Initialise : ILifeEventCreationData {
	ILifeEventCreationData_Initialise& operator=();
	ILifeEventCreationData_Initialise();
	ILifeEventCreationData_Initialise();
	/* vtable[1] */ virtual ILifeEventCreationData_Initialise(ILifeEventCreationData_Initialise*, int, void);
	/* vtable[4] */ virtual ILifeEventCreationData* Initialise();
};

struct SCreationDataHeader {
	uint16 nSize;
	uint8 nVersion;
	uint8 nAlignment;
};

struct CLifeEventCreationData : ILifeEventCreationData_Initialise {
private:
	void *m_pData;
	unsigned int m_nSize;
	
public:
	CLifeEventCreationData& operator=();
	CLifeEventCreationData();
	CLifeEventCreationData();
	/* vtable[1] */ virtual CLifeEventCreationData(CLifeEventCreationData*, int, void);
	/* vtable[4] */ virtual ILifeEventCreationData* Initialise(CBinaryStream &bs);
	/* vtable[2] */ virtual void* LoadCreationData();
	/* vtable[3] */ virtual unsigned int GetCreationDataSize();
};

struct SHamsterObject_OnHeap<CLifeEventCreationData,hamster::EFactoryType,EFactoryType_LifeEventCreationData,ILifeEventCreationData_Initialise> {
	SHamsterObject_OnHeap<CLifeEventCreationData,hamster::EFactoryType,EFactoryType_LifeEventCreationData,ILifeEventCreationData_Initialise>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CLifeEventCreationData,hamster::EFactoryType,EFactoryType_LifeEventCreationData,ILifeEventCreationData_Initialise>,hamster::SHamsterObject_InCage<CLifeEventCreationData,hamster::EFactoryType,EFactoryType_LifeEventCreationData,ILifeEventCreationData_Initialise,ECageType_End> > : SHamsterObject_OnHeap<CLifeEventCreationData,hamster::EFactoryType,EFactoryType_LifeEventCreationData,ILifeEventCreationData_Initialise> {
};

struct CHamsterObject<CLifeEventCreationData,hamster::EFactoryType,EFactoryType_LifeEventCreationData,ILifeEventCreationData_Initialise,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CLifeEventCreationData,hamster::EFactoryType,EFactoryType_LifeEventCreationData,ILifeEventCreationData_Initialise>,hamster::SHamsterObject_InCage<CLifeEventCreationData,hamster::EFactoryType,EFactoryType_LifeEventCreationData,ILifeEventCreationData_Initialise,ECageType_End> > {
};

struct CFactory<CLifeEventCreationData,EFactoryType_LifeEventCreationData,ECageType_End> : CHamsterObject<CLifeEventCreationData,hamster::EFactoryType,EFactoryType_LifeEventCreationData,ILifeEventCreationData_Initialise,ECageType_End> {
};

__vtbl_ptr_type CLifeEventCreationData virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeEventCreationData::~CLifeEventCreationData,
		/* .__delta2 = */ -1720
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeEventCreationData::LoadCreationData,
		/* .__delta2 = */ 22040
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeEventCreationData::GetCreationDataSize,
		/* .__delta2 = */ 22048
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeEventCreationData::Initialise,
		/* .__delta2 = */ 21768
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CLifeEventCreationData,EFactoryType_LifeEventCreationData,ECageType_End> factory_LifeEventCreationData;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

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

ILifeEventCreationData* CLifeEventCreationData::Initialise(CBinaryStream &bs) {
	SCreationDataHeader header;
	CBinaryStream *this;
	unsigned int in;
	CBinaryStream *this;
	unsigned int &bitPattern;
	unsigned int in;
	CBinaryStream *this;
	CBinaryStream *this;
	unsigned int n;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CLifeEventCreationData::~CLifeEventCreationData(int __in_chrg) {
	ILifeEventCreationData_Initialise *this;
	ILifeEventCreationData *this;
	IInterface *this;
}

void* CLifeEventCreationData::LoadCreationData() {}

unsigned int CLifeEventCreationData::GetCreationDataSize() {}

creator_function_return_type hamster::CHamsterObjectCreator<CLifeEventCreationData, ILifeEventCreationData_Initialise>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_LifeEventCreationData.cpp5Vaaaa() {}
