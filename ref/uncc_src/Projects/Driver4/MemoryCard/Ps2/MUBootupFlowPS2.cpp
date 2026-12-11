// STATUS: NOT STARTED

#include "MUBootupFlowPS2.h"

// warning: multiple differing types with the same name (enum constant not equal)
enum EScreenID {
	SCREEN_CHECKING = 0,
	SCREEN_NOCONTROLLER = 1,
	SCREEN_NOCARD = 2,
	SCREEN_NOFILES = 3,
	SCREEN_NOSPACE = 4,
	SCREEN_LOADSAVEDELETE = 5,
	SCREEN_SELECTFILE = 6,
	SCREEN_ENTERNAME = 7,
	SCREEN_INVALIDNAME = 8,
	SCREEN_FILEEXISTS = 9,
	SCREEN_LOAD_YESNO = 10,
	SCREEN_OVERWRITE_YESNO = 11,
	SCREEN_DELETE_YESNO = 12,
	SCREEN_FORMAT_YESNO = 13,
	SCREEN_LOADING = 14,
	SCREEN_SAVING = 15,
	SCREEN_DELETING = 16,
	SCREEN_FORMATTING = 17,
	SCREEN_LOAD_SUCCESS = 18,
	SCREEN_SAVE_SUCCESS = 19,
	SCREEN_DELETE_SUCCESS = 20,
	SCREEN_LOAD_FAILED = 21,
	SCREEN_SAVE_FAILED = 22,
	SCREEN_DELETE_FAILED = 23,
	SCREEN_FORMAT_FAILED = 24,
	SCREEN_CORRUPT = 25,
	SCREEN_AUTOSAVEOFF_YESNO = 26,
	SCREEN_SETUP = 27,
	SCREEN_ASICON1 = 28,
	SCREEN_ASICON2 = 29,
	SCREEN_NUMSCREENS = 30
};

// warning: multiple differing types with the same name (enum constant not equal)
enum EState {
	EState_Check = 0,
	EState_Checking = 1,
	EState_WaitAfterCheck = 2,
	EState_NoController = 3,
	EState_NoCard = 4,
	EState_NoFiles = 5,
	EState_NoSpace = 6,
	EState_LoadSaveDelete = 7,
	EState_SelectFile = 8,
	EState_EnterName = 9,
	EState_InvalidName = 10,
	EState_FileExists = 11,
	EState_Load_YesNo = 12,
	EState_Overwrite_YesNo = 13,
	EState_Delete_YesNo = 14,
	EState_Format_YesNo = 15,
	EState_Load = 16,
	EState_Loading = 17,
	EState_Save = 18,
	EState_Saving = 19,
	EState_Delete = 20,
	EState_Deleting = 21,
	EState_Format = 22,
	EState_Formatting = 23,
	EState_Success = 24,
	EState_Failed = 25,
	EState_Corrupt = 26,
	EState_SetAutoSave = 27,
	EState_AutoSaveOff_YesNo = 28,
	EState_Setup = 29,
	EState_ASIcon1 = 30,
	EState_ASIcon2 = 31,
	EState_Exit = 32
};

// warning: multiple differing types with the same name (enum constant not equal)
enum EMode {
	EMode_None = 0,
	EMode_Load = 1,
	EMode_Save = 2,
	EMode_Delete = 3
};

struct CMUBootupFlow : CMemoryUnitBase, IMemoryUnitFlow, IUserCommand {
private:
	char *m_screenIDs[30];
	uint32 m_screenDelay;
	SFileData m_sFileData[2];
	uint32 m_freeSpace;
	uint32 m_requiredSpace;
	EState m_currState;
	EState m_lastState;
	EScreenID m_currScreen;
	EScreenID m_lastScreen;
	EMode m_mode;
	bool m_bInserted;
	bool m_bFormatted;
	bool m_bFirstRun;
	bool m_bNotSaveAfterSetup;
	bool m_bAutoLoadOn;
	
public:
	CMUBootupFlow& operator=();
	CMUBootupFlow();
	/* vtable[1] */ virtual CMUBootupFlow(CMUBootupFlow*, int, void);
private:
	void SetState(EState state);
	void SetScreen(EScreenID screen);
	bool HandleButtonMessages(char *szCommand);
public:
	CMUBootupFlow();
	/* vtable[2] */ virtual void Initialise();
	/* vtable[3] */ virtual bool Step();
	/* vtable[4] */ virtual void Release();
	/* vtable[5] */ virtual bool WasDataLoaded();
	/* vtable[2] */ virtual void ProcessCommand(char *szCommand);
};

struct SHamsterObject_OnHeap<CMUBootupFlow,hamster::ESingletonType,ESingletonType_MUBootupFlow,IMemoryUnitFlow> {
	SHamsterObject_OnHeap<CMUBootupFlow,hamster::ESingletonType,ESingletonType_MUBootupFlow,IMemoryUnitFlow>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CMUBootupFlow,hamster::ESingletonType,ESingletonType_MUBootupFlow,IMemoryUnitFlow>,hamster::SHamsterObject_InCage<CMUBootupFlow,hamster::ESingletonType,ESingletonType_MUBootupFlow,IMemoryUnitFlow,ECageType_End> > : SHamsterObject_OnHeap<CMUBootupFlow,hamster::ESingletonType,ESingletonType_MUBootupFlow,IMemoryUnitFlow> {
};

struct CHamsterObject<CMUBootupFlow,hamster::ESingletonType,ESingletonType_MUBootupFlow,IMemoryUnitFlow,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CMUBootupFlow,hamster::ESingletonType,ESingletonType_MUBootupFlow,IMemoryUnitFlow>,hamster::SHamsterObject_InCage<CMUBootupFlow,hamster::ESingletonType,ESingletonType_MUBootupFlow,IMemoryUnitFlow,ECageType_End> > {
};

struct CSingleton<CMUBootupFlow,ESingletonType_MUBootupFlow,ECageType_End> : CHamsterObject<CMUBootupFlow,hamster::ESingletonType,ESingletonType_MUBootupFlow,IMemoryUnitFlow,ECageType_End> {
};

__vtbl_ptr_type CMUBootupFlow virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUBootupFlow::~CMUBootupFlow,
		/* .__delta2 = */ -20232
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CMUBootupFlow::IUserCommand virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -1152,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -1152,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUBootupFlow::~CMUBootupFlow,
		/* .__delta2 = */ -20232
	},
	/* [2] = */ {
		/* .__delta = */ -1152,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUBootupFlow::ProcessCommand,
		/* .__delta2 = */ -6032
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CMUBootupFlow::IMemoryUnitFlow virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ -1148,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -1148,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUBootupFlow::~CMUBootupFlow,
		/* .__delta2 = */ -20232
	},
	/* [2] = */ {
		/* .__delta = */ -1148,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUBootupFlow::Initialise,
		/* .__delta2 = */ -9504
	},
	/* [3] = */ {
		/* .__delta = */ -1148,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUBootupFlow::Step,
		/* .__delta2 = */ -8296
	},
	/* [4] = */ {
		/* .__delta = */ -1148,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUBootupFlow::Release,
		/* .__delta2 = */ -8504
	},
	/* [5] = */ {
		/* .__delta = */ -1148,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUBootupFlow::WasDataLoaded,
		/* .__delta2 = */ -20176
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CMUBootupFlow,ESingletonType_MUBootupFlow,ECageType_End> singleton_MUBootupFlow;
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

void CMUBootupFlow::Initialise() {
	UTF16 *string;
	unsigned int len;
	CMUBootupFlow *pToCopy;
	CMUBootupFlow *from;
	CMUBootupFlow *p;
}

void CMUBootupFlow::Release() {
	CMUBootupFlow *pToCopy;
	CMUBootupFlow *from;
	CMUBootupFlow *p;
}

bool CMUBootupFlow::Step() {
	int ret;
	RI_HMUFILE handle;
	MUEntry entry;
	UTF16 *dest;
	UTF16 *dest;
	CMemoryUnitBase *this;
	int result;
	CMemoryUnitBase *this;
	int result;
	CMemoryUnitBase *this;
	int result;
	CMemoryUnitBase *this;
	int result;
	CMemoryUnitBase *this;
	int result;
	CMemoryUnitBase *this;
	int result;
	CMemoryUnitBase *this;
	int result;
	CMemoryUnitBase *this;
	int result;
	RI_HMUFILE handle;
	MUEntry entry;
	EState state;
	EScreenID screen;
}

void CMUBootupFlow::ProcessCommand(char *szCommand) {
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	EState state;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	uint file;
	UTF16 *dest;
	UTF16 *src;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	uint nFiles;
	uint i;
	UTF16 c2;
	UTF16 c1;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
	CMUBootupFlow *this;
}

bool CMUBootupFlow::HandleButtonMessages(char *szCommand) {
	uint file;
	uint nFiles;
	uint file;
	uint nFiles;
}

creator_function_return_type hamster::CHamsterObjectCreator<CMUBootupFlow, IMemoryUnitFlow>::Create() {
	IMemoryUnitFlow *this;
	IInterface *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CMUBootupFlow::~CMUBootupFlow(int __in_chrg) {
	CMemoryUnitBase *this;
	IInterface *this;
}

bool CMUBootupFlow::WasDataLoaded() {}

CMUBootupFlow* CMUBootupFlow::CMUBootupFlow() {}

void CMUBootupFlow::SetState(EState state) {}

void CMUBootupFlow::SetScreen(EScreenID screen) {}

void _GLOBAL_$I$z__Projects_Driver4_MemoryCard_Ps2_MUBootupFlowPS2.cpppzaaaa() {}
