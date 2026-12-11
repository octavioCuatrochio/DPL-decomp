// STATUS: NOT STARTED

#include "CDebugOptions.h"

struct SHamsterObject_OnHeap<CDebugOptions,hamster::ESingletonType,ESingletonType_DebugOptions,CDebugOptions> {
	SHamsterObject_OnHeap<CDebugOptions,hamster::ESingletonType,ESingletonType_DebugOptions,CDebugOptions>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CDebugOptions,hamster::ESingletonType,ESingletonType_DebugOptions,CDebugOptions>,hamster::SHamsterObject_InCage<CDebugOptions,hamster::ESingletonType,ESingletonType_DebugOptions,CDebugOptions,ECageType_End> > : SHamsterObject_OnHeap<CDebugOptions,hamster::ESingletonType,ESingletonType_DebugOptions,CDebugOptions> {
};

struct CHamsterObject<CDebugOptions,hamster::ESingletonType,ESingletonType_DebugOptions,CDebugOptions,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CDebugOptions,hamster::ESingletonType,ESingletonType_DebugOptions,CDebugOptions>,hamster::SHamsterObject_InCage<CDebugOptions,hamster::ESingletonType,ESingletonType_DebugOptions,CDebugOptions,ECageType_End> > {
};

struct CSingleton<CDebugOptions,ESingletonType_DebugOptions,ECageType_End> : CHamsterObject<CDebugOptions,hamster::ESingletonType,ESingletonType_DebugOptions,CDebugOptions,ECageType_End> {
};

SDebugOptionHandler CDebugOptions::m_options[15] = {
	/* [0] = */ {
		/* .szName = */ 0x42d900,
		/* .iValue = */ 0,
		/* .nMin = */ 0,
		/* .nMax = */ 1
	},
	/* [1] = */ {
		/* .szName = */ 0x42d910,
		/* .iValue = */ 0,
		/* .nMin = */ 0,
		/* .nMax = */ 1
	},
	/* [2] = */ {
		/* .szName = */ 0x42d920,
		/* .iValue = */ 0,
		/* .nMin = */ 0,
		/* .nMax = */ 1
	},
	/* [3] = */ {
		/* .szName = */ 0x42d930,
		/* .iValue = */ 0,
		/* .nMin = */ 0,
		/* .nMax = */ 1
	},
	/* [4] = */ {
		/* .szName = */ 0x42d948,
		/* .iValue = */ 1,
		/* .nMin = */ 0,
		/* .nMax = */ 1
	},
	/* [5] = */ {
		/* .szName = */ 0x42d960,
		/* .iValue = */ 0,
		/* .nMin = */ 0,
		/* .nMax = */ 1
	},
	/* [6] = */ {
		/* .szName = */ 0x42d978,
		/* .iValue = */ 0,
		/* .nMin = */ 0,
		/* .nMax = */ 1
	},
	/* [7] = */ {
		/* .szName = */ 0x42d998,
		/* .iValue = */ 0,
		/* .nMin = */ 0,
		/* .nMax = */ 1
	},
	/* [8] = */ {
		/* .szName = */ 0x42d9b0,
		/* .iValue = */ 0,
		/* .nMin = */ 0,
		/* .nMax = */ 1
	},
	/* [9] = */ {
		/* .szName = */ 0x42d9c0,
		/* .iValue = */ 0,
		/* .nMin = */ 0,
		/* .nMax = */ 1
	},
	/* [10] = */ {
		/* .szName = */ 0x42d9d0,
		/* .iValue = */ 13,
		/* .nMin = */ 0,
		/* .nMax = */ 23
	},
	/* [11] = */ {
		/* .szName = */ 0x42d9e8,
		/* .iValue = */ 0,
		/* .nMin = */ 0,
		/* .nMax = */ 1
	},
	/* [12] = */ {
		/* .szName = */ 0x42da00,
		/* .iValue = */ 180,
		/* .nMin = */ 1,
		/* .nMax = */ 3200
	},
	/* [13] = */ {
		/* .szName = */ 0x42da28,
		/* .iValue = */ 0,
		/* .nMin = */ 0,
		/* .nMax = */ 1
	},
	/* [14] = */ {
		/* .szName = */ 0x42da50,
		/* .iValue = */ 0,
		/* .nMin = */ 0,
		/* .nMax = */ 1
	}
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type CDebugOptions::IUserCommand virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CDebugOptions::~CDebugOptions,
		/* .__delta2 = */ 25720
	},
	/* [2] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CDebugOptions::ProcessCommand,
		/* .__delta2 = */ 27672
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CDebugOptions::IDrawToViewport virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CDebugOptions::~CDebugOptions,
		/* .__delta2 = */ 25720
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CDebugOptions::Draw,
		/* .__delta2 = */ 26312
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CDebugOptions virtual table[9] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDebugOptions::~CDebugOptions,
		/* .__delta2 = */ 25720
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDebugOptions::GetNumberDebugOptions,
		/* .__delta2 = */ 29280
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDebugOptions::GetDebugOptionName,
		/* .__delta2 = */ 29288
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDebugOptions::GetDebugOptionMin,
		/* .__delta2 = */ 29312
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDebugOptions::GetDebugOptionMax,
		/* .__delta2 = */ 29336
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDebugOptions::GetDebugOptionValue,
		/* .__delta2 = */ 29360
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDebugOptions::SetDebugOptionValue,
		/* .__delta2 = */ 29384
	},
	/* [8] = */ {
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

static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
CSingleton<CDebugOptions,ESingletonType_DebugOptions,ECageType_End> singleton_DebugOptions;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;
size_t boost::mpl::size_t<8>::value;

CDebugOptions* CDebugOptions::CDebugOptions() {
	IBaseDebugOptions *this;
	IInterface *this;
	IDrawToViewport *this;
	IInterface *this;
	CDebugOptions *pToCopy;
	CDebugOptions *from;
	CDebugOptions *p;
	creator_function_return_type p;
	CDebugOptions *rhs;
	CDebugOptions *from;
	CDebugOptions *p;
	IBaseDebugOptions *from;
	CDebugOptions *pToCopy;
	CDebugOptions *from;
	CDebugOptions *p;
}

void CDebugOptions::~CDebugOptions(int __in_chrg) {
	CDebugOptions *pToCopy;
	CDebugOptions *from;
	CDebugOptions *p;
	SHamsterDelete d;
	IBaseDebugOptions *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void CDebugOptions::Step() {
	static bool bActive = false;
}

void CDebugOptions::Draw(CAutoPtr<IViewport,int> piViewport) {
	FontSpecs fs;
	uint128_t t2;
	uint128_t t1;
	MAm4 mat;
	size_t characters;
	size_t vehicles;
}

void CDebugOptions::ProcessCommand(char *szCommand) {
	int debugOption;
	unsigned int numOptions;
	bool bUp;
	bool bDown;
	CDebugOptions *rhs;
	CDebugOptions *from;
	CDebugOptions *p;
	IBaseDebugOptions *from;
	uint index;
	int maxVal;
	int minVal;
	int value;
}

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs) {
	char *__result;
	size_t __total_bytes;
	size_t __bytes_left;
	size_t __bytes_to_get;
	_Obj **__my_free_list;
	size_t __bytes;
	size_t __i;
	_Obj **__my_free_list;
	_Obj *__p;
	size_t __bytes;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
}

void* __default_alloc_template<false, 0>::allocate(size_t __n) {
	_Obj **__my_free_list;
	_Obj *__result;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
	size_t __bytes;
	size_t __bytes;
	int __i;
	_Obj *__next_obj;
	_Obj *__current_obj;
	_Obj **__my_free_list;
	char *__chunk;
	int __nobjs;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
}

uint32 CDebugOptions::GetNumOptions() {}

char* CDebugOptions::GetOptionName(uint32 option) {}

int32 CDebugOptions::GetOptionValueI32(uint32 option) {}

void CDebugOptions::SetOptionValueI32(uint32 option, int32 value) {}

int32 CDebugOptions::GetNamedOptionValueI32(char *optionName) {}

unsigned int CDebugOptions::GetNumberDebugOptions() {}

char* CDebugOptions::GetDebugOptionName(unsigned int index) {}

int CDebugOptions::GetDebugOptionMin(unsigned int index) {}

int CDebugOptions::GetDebugOptionMax(unsigned int index) {}

int CDebugOptions::GetDebugOptionValue(unsigned int index) {}

void CDebugOptions::SetDebugOptionValue(unsigned int index, int value) {}

void void hamster::SHamsterDelete::operator()<IFPSCounter>(IFPSCounter *pPointer) {
	ECageType eCage;
	IFPSCounter *ptr;
	ECageType eCage;
}

creator_function_return_type hamster::CHamsterObjectCreator<CDebugOptions, CDebugOptions>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_DevelopmentCode_CDebugOptions.cppcwaaaa() {}
