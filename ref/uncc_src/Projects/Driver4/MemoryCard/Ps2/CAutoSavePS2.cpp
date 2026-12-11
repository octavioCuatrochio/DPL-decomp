// STATUS: NOT STARTED

#include "CAutoSavePS2.h"

// warning: multiple differing types with the same name (enum constant not equal)
enum EState {
	eState_Start = 0,
	eState_Searching = 1,
	eState_Found = 2,
	eState_NotFound = 3
};

struct CMUAutoSave : CMemoryUnitBase, IAutoSave {
private:
	EState m_state;
	short unsigned int m_utfTitle[32];
	bool m_bFileActive;
	uint m_uLineBreak;
	MUEntry m_activeFile;
	
public:
	CMUAutoSave& operator=();
	CMUAutoSave();
	/* vtable[1] */ virtual CMUAutoSave(CMUAutoSave*, int, void);
	CMUAutoSave();
	/* vtable[2] */ virtual void SetAutoSaveFile(char *szDirectory, MUEntry *pEntry, UTF16 *utfTitle, uint lineBreak);
	/* vtable[3] */ virtual void SetAutoSaveFile();
	/* vtable[4] */ virtual char* GetAutoSaveDirectory();
	/* vtable[5] */ virtual bool IsAutoSaveEnabled();
	/* vtable[6] */ virtual void ScanForAutoSaveFile();
	/* vtable[7] */ virtual EAutoSaveStatus GetAutoSaveFileStatus();
	/* vtable[8] */ virtual UTF16* GetAutoSaveTitle();
	/* vtable[9] */ virtual uint32 GetAutoSaveTitleBreak();
};

struct SHamsterObject_OnHeap<CMUAutoSave,hamster::ESingletonType,ESingletonType_AutoSave,IAutoSave> {
	SHamsterObject_OnHeap<CMUAutoSave,hamster::ESingletonType,ESingletonType_AutoSave,IAutoSave>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CMUAutoSave,hamster::ESingletonType,ESingletonType_AutoSave,IAutoSave>,hamster::SHamsterObject_InCage<CMUAutoSave,hamster::ESingletonType,ESingletonType_AutoSave,IAutoSave,ECageType_End> > : SHamsterObject_OnHeap<CMUAutoSave,hamster::ESingletonType,ESingletonType_AutoSave,IAutoSave> {
};

struct CHamsterObject<CMUAutoSave,hamster::ESingletonType,ESingletonType_AutoSave,IAutoSave,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CMUAutoSave,hamster::ESingletonType,ESingletonType_AutoSave,IAutoSave>,hamster::SHamsterObject_InCage<CMUAutoSave,hamster::ESingletonType,ESingletonType_AutoSave,IAutoSave,ECageType_End> > {
};

struct CSingleton<CMUAutoSave,ESingletonType_AutoSave,ECageType_End> : CHamsterObject<CMUAutoSave,hamster::ESingletonType,ESingletonType_AutoSave,IAutoSave,ECageType_End> {
};

__vtbl_ptr_type CMUAutoSave virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUAutoSave::~CMUAutoSave,
		/* .__delta2 = */ -20664
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CMUAutoSave::IAutoSave virtual table[11] = {
	/* [0] = */ {
		/* .__delta = */ -1148,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -1148,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUAutoSave::~CMUAutoSave,
		/* .__delta2 = */ -20664
	},
	/* [2] = */ {
		/* .__delta = */ -1148,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUAutoSave::SetAutoSaveFile,
		/* .__delta2 = */ -17312
	},
	/* [3] = */ {
		/* .__delta = */ -1148,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUAutoSave::SetAutoSaveFile,
		/* .__delta2 = */ -17280
	},
	/* [4] = */ {
		/* .__delta = */ -1148,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUAutoSave::GetAutoSaveDirectory,
		/* .__delta2 = */ -20608
	},
	/* [5] = */ {
		/* .__delta = */ -1148,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUAutoSave::IsAutoSaveEnabled,
		/* .__delta2 = */ -20600
	},
	/* [6] = */ {
		/* .__delta = */ -1148,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUAutoSave::ScanForAutoSaveFile,
		/* .__delta2 = */ -16928
	},
	/* [7] = */ {
		/* .__delta = */ -1148,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUAutoSave::GetAutoSaveFileStatus,
		/* .__delta2 = */ -17768
	},
	/* [8] = */ {
		/* .__delta = */ -1148,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUAutoSave::GetAutoSaveTitle,
		/* .__delta2 = */ -20592
	},
	/* [9] = */ {
		/* .__delta = */ -1148,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUAutoSave::GetAutoSaveTitleBreak,
		/* .__delta2 = */ -20584
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CMUAutoSave,ESingletonType_AutoSave,ECageType_End> singleton_MUAutoSave;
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

EAutoSaveStatus CMUAutoSave::GetAutoSaveFileStatus() {
	MUEntry entry;
	RI_HMUFILE handle;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

bool MUEntry::operator==(MUEntry &rhs) {}

void CMUAutoSave::~CMUAutoSave(int __in_chrg) {
	CMemoryUnitBase *this;
	IInterface *this;
}

char* CMUAutoSave::GetAutoSaveDirectory() {}

bool CMUAutoSave::IsAutoSaveEnabled() {}

UTF16* CMUAutoSave::GetAutoSaveTitle() {}

uint32 CMUAutoSave::GetAutoSaveTitleBreak() {}

CMUAutoSave* CMUAutoSave::CMUAutoSave() {}

void CMUAutoSave::SetAutoSaveFile() {}

void CMUAutoSave::SetAutoSaveFile(char *szDirectory, MUEntry *pEntry, UTF16 *utfTitle, uint lineBreak) {
	UTF16 *dest;
	UTF16 *src;
}

void CMUAutoSave::ScanForAutoSaveFile() {}

creator_function_return_type hamster::CHamsterObjectCreator<CMUAutoSave, IAutoSave>::Create() {
	IAutoSave *this;
	IInterface *this;
}

void _GLOBAL_$I$z__Projects_Driver4_MemoryCard_Ps2_CAutoSavePS2.cppHGaaaa() {}
