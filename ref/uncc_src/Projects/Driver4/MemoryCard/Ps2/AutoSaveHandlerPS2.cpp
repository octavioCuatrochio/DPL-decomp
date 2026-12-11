// STATUS: NOT STARTED

#include "AutoSaveHandlerPS2.h"

struct SHamsterObject_OnHeap<CAutoSaveHandler,hamster::ESingletonType,ESingletonType_AutoSaveHandler,CAutoSaveHandler> {
	SHamsterObject_OnHeap<CAutoSaveHandler,hamster::ESingletonType,ESingletonType_AutoSaveHandler,CAutoSaveHandler>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CAutoSaveHandler,hamster::ESingletonType,ESingletonType_AutoSaveHandler,CAutoSaveHandler>,hamster::SHamsterObject_InCage<CAutoSaveHandler,hamster::ESingletonType,ESingletonType_AutoSaveHandler,CAutoSaveHandler,ECageType_End> > : SHamsterObject_OnHeap<CAutoSaveHandler,hamster::ESingletonType,ESingletonType_AutoSaveHandler,CAutoSaveHandler> {
};

struct CHamsterObject<CAutoSaveHandler,hamster::ESingletonType,ESingletonType_AutoSaveHandler,CAutoSaveHandler,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CAutoSaveHandler,hamster::ESingletonType,ESingletonType_AutoSaveHandler,CAutoSaveHandler>,hamster::SHamsterObject_InCage<CAutoSaveHandler,hamster::ESingletonType,ESingletonType_AutoSaveHandler,CAutoSaveHandler,ECageType_End> > {
};

struct CSingleton<CAutoSaveHandler,ESingletonType_AutoSaveHandler,ECageType_End> : CHamsterObject<CAutoSaveHandler,hamster::ESingletonType,ESingletonType_AutoSaveHandler,CAutoSaveHandler,ECageType_End> {
};

__vtbl_ptr_type CAutoSaveHandler virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CAutoSaveHandler::~CAutoSaveHandler,
		/* .__delta2 = */ -17888
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CAutoSaveHandler,ESingletonType_AutoSaveHandler,ECageType_End> singleton_AutoSaveHandler;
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

CAutoSaveHandler* CAutoSaveHandler::CAutoSaveHandler() {}

void CAutoSaveHandler::Step() {
	short unsigned int uname[32];
	int ret;
	UTF16 *string;
	unsigned int len;
	UTF16 *dest;
	UTF16 *src;
	UTF16 *dest;
	UTF16 *src;
	UTF16 *dest;
	UTF16 *src;
	UTF16 *dest;
	CMemoryUnitBase *this;
	int result;
	CMemoryUnitBase *this;
	int result;
	RI_HMUFILE handle;
	MUEntry entry;
}

bool CAutoSaveHandler::RequestAutoSave(EAutoSaveType eType) {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CAutoSaveHandler::~CAutoSaveHandler(int __in_chrg) {
	CMemoryUnitBase *this;
	IInterface *this;
}

EAutoSaveHandlerStatus CAutoSaveHandler::GetAutoSaveStatus() {}

creator_function_return_type hamster::CHamsterObjectCreator<CAutoSaveHandler, CAutoSaveHandler>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_MemoryCard_Ps2_AutoSaveHandlerPS2.cpputaaaa() {}
