// STATUS: NOT STARTED

#include "MULoadSaveProfileFlowPS2.h"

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
	SCREEN_NUMSCREENS = 27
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
	EState_Exit = 29
};

// warning: multiple differing types with the same name (enum constant not equal)
enum EMode {
	EMode_None = 0,
	EMode_Load = 1,
	EMode_Save = 2,
	EMode_Delete = 3,
	EMode_NewGame = 4
};

struct CMULoadSaveProfileFlow : CMemoryUnitBase, IMemoryUnitFlow, IUserCommand {
private:
	char *m_screenIDs[27];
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
	bool m_bDataWasLoaded;
	
public:
	CMULoadSaveProfileFlow& operator=();
	CMULoadSaveProfileFlow();
	CMULoadSaveProfileFlow();
	/* vtable[1] */ virtual CMULoadSaveProfileFlow(CMULoadSaveProfileFlow*, int, void);
private:
	void SetState(EState state);
	void SetScreen(EScreenID screen);
	bool IsScreenLoaded();
	bool HandleButtonMessages(char *szCommand);
public:
	/* vtable[2] */ virtual void Initialise();
	/* vtable[3] */ virtual bool Step();
	/* vtable[4] */ virtual void Release();
	/* vtable[5] */ virtual bool WasDataLoaded();
	/* vtable[2] */ virtual void ProcessCommand(char *szCommand);
};

struct SHamsterObject_OnHeap<CMULoadSaveProfileFlow,hamster::ESingletonType,ESingletonType_MULoadSaveProfileFlow,IMemoryUnitFlow> {
	SHamsterObject_OnHeap<CMULoadSaveProfileFlow,hamster::ESingletonType,ESingletonType_MULoadSaveProfileFlow,IMemoryUnitFlow>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CMULoadSaveProfileFlow,hamster::ESingletonType,ESingletonType_MULoadSaveProfileFlow,IMemoryUnitFlow>,hamster::SHamsterObject_InCage<CMULoadSaveProfileFlow,hamster::ESingletonType,ESingletonType_MULoadSaveProfileFlow,IMemoryUnitFlow,ECageType_End> > : SHamsterObject_OnHeap<CMULoadSaveProfileFlow,hamster::ESingletonType,ESingletonType_MULoadSaveProfileFlow,IMemoryUnitFlow> {
};

struct CHamsterObject<CMULoadSaveProfileFlow,hamster::ESingletonType,ESingletonType_MULoadSaveProfileFlow,IMemoryUnitFlow,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CMULoadSaveProfileFlow,hamster::ESingletonType,ESingletonType_MULoadSaveProfileFlow,IMemoryUnitFlow>,hamster::SHamsterObject_InCage<CMULoadSaveProfileFlow,hamster::ESingletonType,ESingletonType_MULoadSaveProfileFlow,IMemoryUnitFlow,ECageType_End> > {
};

struct CSingleton<CMULoadSaveProfileFlow,ESingletonType_MULoadSaveProfileFlow,ECageType_End> : CHamsterObject<CMULoadSaveProfileFlow,hamster::ESingletonType,ESingletonType_MULoadSaveProfileFlow,IMemoryUnitFlow,ECageType_End> {
};

__vtbl_ptr_type CMULoadSaveProfileFlow virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMULoadSaveProfileFlow::~CMULoadSaveProfileFlow,
		/* .__delta2 = */ -20168
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CMULoadSaveProfileFlow::IUserCommand virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -1152,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -1152,
		/* .__index = */ 0,
		/* .__pfn = */ &CMULoadSaveProfileFlow::~CMULoadSaveProfileFlow,
		/* .__delta2 = */ -20168
	},
	/* [2] = */ {
		/* .__delta = */ -1152,
		/* .__index = */ 0,
		/* .__pfn = */ &CMULoadSaveProfileFlow::ProcessCommand,
		/* .__delta2 = */ 3064
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CMULoadSaveProfileFlow::IMemoryUnitFlow virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ -1148,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -1148,
		/* .__index = */ 0,
		/* .__pfn = */ &CMULoadSaveProfileFlow::~CMULoadSaveProfileFlow,
		/* .__delta2 = */ -20168
	},
	/* [2] = */ {
		/* .__delta = */ -1148,
		/* .__index = */ 0,
		/* .__pfn = */ &CMULoadSaveProfileFlow::Initialise,
		/* .__delta2 = */ -224
	},
	/* [3] = */ {
		/* .__delta = */ -1148,
		/* .__index = */ 0,
		/* .__pfn = */ &CMULoadSaveProfileFlow::Step,
		/* .__delta2 = */ 936
	},
	/* [4] = */ {
		/* .__delta = */ -1148,
		/* .__index = */ 0,
		/* .__pfn = */ &CMULoadSaveProfileFlow::Release,
		/* .__delta2 = */ 760
	},
	/* [5] = */ {
		/* .__delta = */ -1148,
		/* .__index = */ 0,
		/* .__pfn = */ &CMULoadSaveProfileFlow::WasDataLoaded,
		/* .__delta2 = */ -20112
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CMULoadSaveProfileFlow,ESingletonType_MULoadSaveProfileFlow,ECageType_End> singleton_MULoadSaveProfileFlow;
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

void CMULoadSaveProfileFlow::Initialise() {
	UTF16 *string;
	unsigned int len;
	CMULoadSaveProfileFlow *pToCopy;
	CMULoadSaveProfileFlow *from;
	CMULoadSaveProfileFlow *p;
}

void CMULoadSaveProfileFlow::Release() {
	CMULoadSaveProfileFlow *pToCopy;
	CMULoadSaveProfileFlow *from;
	CMULoadSaveProfileFlow *p;
}

bool CMULoadSaveProfileFlow::Step() {
	int ret;
	RI_HMUFILE handle;
	MUEntry entry;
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

void CMULoadSaveProfileFlow::ProcessCommand(char *szCommand) {
	CMULoadSaveProfileFlow *this;
	EState state;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	uint file;
	UTF16 *dest;
	UTF16 *src;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	uint nFiles;
	uint i;
	UTF16 c2;
	UTF16 c1;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
	CMULoadSaveProfileFlow *this;
}

bool CMULoadSaveProfileFlow::HandleButtonMessages(char *szCommand) {
	uint file;
	uint nFiles;
	uint file;
	uint nFiles;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CMULoadSaveProfileFlow::~CMULoadSaveProfileFlow(int __in_chrg) {
	CMemoryUnitBase *this;
	IInterface *this;
}

bool CMULoadSaveProfileFlow::WasDataLoaded() {}

void CMULoadSaveProfileFlow::SetState(EState state) {}

void CMULoadSaveProfileFlow::SetScreen(EScreenID screen) {}

bool CMULoadSaveProfileFlow::IsScreenLoaded() {}

creator_function_return_type hamster::CHamsterObjectCreator<CMULoadSaveProfileFlow, IMemoryUnitFlow>::Create() {
	IMemoryUnitFlow *this;
	IInterface *this;
}

void _GLOBAL_$I$z__Projects_Driver4_MemoryCard_Ps2_MULoadSaveProfileFlowPS2.cpp1taaaa() {}
