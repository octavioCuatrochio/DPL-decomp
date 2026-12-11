// STATUS: NOT STARTED

#include "CInGameMenuHandler.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb14300;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

int32 g_nDelayB4DecrementDeadMoney = 0;
bool g_bDoDeadMoneyCountDown = false;
bool g_bEraChanged = false;

typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t = {
	/* .node = */ {
		/* .del = */ NULL,
		/* .next = */ NULL
	},
	/* .type = */ {
		/* .x = */ {
			/* [0] = */ {
				/* .a = */ 0
			},
			/* [1] = */ {
				/* .a = */ 0
			},
			/* [2] = */ {
				/* .a = */ 0
			},
			/* [3] = */ {
				/* .a = */ 0
			},
			/* [4] = */ {
				/* .a = */ 0
			},
			/* [5] = */ {
				/* .a = */ 0
			},
			/* [6] = */ {
				/* .a = */ 0
			},
			/* [7] = */ {
				/* .a = */ 0
			},
			/* [8] = */ {
				/* .a = */ 0
			},
			/* [9] = */ {
				/* .a = */ 0
			},
			/* [10] = */ {
				/* .a = */ 0
			},
			/* [11] = */ {
				/* .a = */ 0
			},
			/* [12] = */ {
				/* .a = */ 0
			},
			/* [13] = */ {
				/* .a = */ 0
			},
			/* [14] = */ {
				/* .a = */ 0
			},
			/* [15] = */ {
				/* .a = */ 0
			},
			/* [16] = */ {
				/* .a = */ 0
			},
			/* [17] = */ {
				/* .a = */ 0
			},
			/* [18] = */ {
				/* .a = */ 0
			},
			/* [19] = */ {
				/* .a = */ 0
			},
			/* [20] = */ {
				/* .a = */ 0
			},
			/* [21] = */ {
				/* .a = */ 0
			},
			/* [22] = */ {
				/* .a = */ 0
			},
			/* [23] = */ {
				/* .a = */ 0
			},
			/* [24] = */ {
				/* .a = */ 0
			},
			/* [25] = */ {
				/* .a = */ 0
			},
			/* [26] = */ {
				/* .a = */ 0
			},
			/* [27] = */ {
				/* .a = */ 0
			},
			/* [28] = */ {
				/* .a = */ 0
			},
			/* [29] = */ {
				/* .a = */ 0
			},
			/* [30] = */ {
				/* .a = */ 0
			},
			/* [31] = */ {
				/* .a = */ 0
			},
			/* [32] = */ {
				/* .a = */ 0
			},
			/* [33] = */ {
				/* .a = */ 0
			},
			/* [34] = */ {
				/* .a = */ 0
			},
			/* [35] = */ {
				/* .a = */ 0
			},
			/* [36] = */ {
				/* .a = */ 0
			},
			/* [37] = */ {
				/* .a = */ 0
			},
			/* [38] = */ {
				/* .a = */ 0
			},
			/* [39] = */ {
				/* .a = */ 0
			},
			/* [40] = */ {
				/* .a = */ 0
			},
			/* [41] = */ {
				/* .a = */ 0
			},
			/* [42] = */ {
				/* .a = */ 0
			},
			/* [43] = */ {
				/* .a = */ 0
			},
			/* [44] = */ {
				/* .a = */ 0
			},
			/* [45] = */ {
				/* .a = */ 0
			},
			/* [46] = */ {
				/* .a = */ 0
			},
			/* [47] = */ {
				/* .a = */ 0
			},
			/* [48] = */ {
				/* .a = */ 0
			},
			/* [49] = */ {
				/* .a = */ 0
			},
			/* [50] = */ {
				/* .a = */ 0
			},
			/* [51] = */ {
				/* .a = */ 0
			},
			/* [52] = */ {
				/* .a = */ 0
			},
			/* [53] = */ {
				/* .a = */ 0
			},
			/* [54] = */ {
				/* .a = */ 0
			},
			/* [55] = */ {
				/* .a = */ 0
			},
			/* [56] = */ {
				/* .a = */ 0
			},
			/* [57] = */ {
				/* .a = */ 0
			},
			/* [58] = */ {
				/* .a = */ 0
			},
			/* [59] = */ {
				/* .a = */ 0
			},
			/* [60] = */ {
				/* .a = */ 0
			},
			/* [61] = */ {
				/* .a = */ 0
			},
			/* [62] = */ {
				/* .a = */ 0
			},
			/* [63] = */ {
				/* .a = */ 0
			},
			/* [64] = */ {
				/* .a = */ 0
			}
		}
	}
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type CInGameMenuHandler virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInGameMenuHandler::~CInGameMenuHandler,
		/* .__delta2 = */ -10040
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInGameMenuHandler::ProcessCommand,
		/* .__delta2 = */ -31208
	},
	/* [3] = */ {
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
deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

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

SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

sCustomCar* GetPlayerCarMods() {
	CAutoPtr<CCharacter,int> playerCharacterPtr;
	CAutoPtr<IVehicle,int> piVehicle;
}

CInGameMenuHandler* CInGameMenuHandler::CInGameMenuHandler() {
	IUserCommand *this;
	IInterface *this;
}

void CInGameMenuHandler::Step() {}

void CInGameMenuHandler::ActivateMenu(EMenuSelect menu, bool bWithNoContScreen) {
	CInGameMenuHandler *pToCopy;
	CInGameMenuHandler *from;
	CInGameMenuHandler *p;
	IUserCommand *from;
}

void CInGameMenuHandler::DeactivateMenu() {
	CInGameMenuHandler *pToCopy;
	CInGameMenuHandler *from;
	CInGameMenuHandler *p;
	IUserCommand *from;
}

void CInGameMenuHandler::ProcessCommand(char *szCommand, char *szParams) {}

bool CInGameMenuHandler::ProcessCommand_Teleport(char *szCommand, char *szParams) {}

bool CInGameMenuHandler::ProcessCommand4CheatKeypadCodeScreen(char *szCommand, char *szParams) {
	ECheat eTemp;
}

bool CInGameMenuHandler::ProcessCommand_TR(char *szCommand, char *szParams) {
	sCustomCar *pChav;
	sCustomCar *pChav;
	eTunableModifier val;
	sCustomCar *pChav;
	MAreal x;
	MAreal x;
	eTunableModifier val;
	sCustomCar *pChav;
	MAreal x;
	MAreal x;
	eTunableModifier val;
	sCustomCar *pChav;
	sCustomCar *pChav;
	sCustomCar *this;
	sCustomCar *pChav;
	sCustomCar *this;
	sCustomCar *pChav;
	sCustomCar *this;
	sCustomCar *pChav;
	sCustomCar *this;
	sCustomCar *pChav;
	sCustomCar *this;
	sCustomCar *pChav;
	sCustomCar *this;
	sCustomCar *pChav;
	sCustomCar *this;
	sCustomCar *pChav;
	sCustomCar *this;
	sCustomCar *pChav;
	sCustomCar *this;
	sCustomCar *pChav;
	sCustomCar *this;
	sCustomCar *pChav;
	sCustomCar *this;
	sCustomCar *pChav;
	sCustomCar *this;
}

void CInGameMenuHandler::SetNoController(bool _nocontroller, bool bNoContTriggeredFromGame) {}

void CInGameMenuHandler::HandleSettingsAutoSave() {}

void CInGameMenuHandler::HandleFullScreenMap() {}

void CInGameMenuHandler::HandleDeadMoney() {
	int32 nCur;
}

bool CInGameMenuHandler::ProcessCommand_Progress(char *szCommand, char *szParams) {}

bool CInGameMenuHandler::ProcessCommand_ProgressCheck(EMiniGame _eGame, char *_action) {}

void CInGameMenuHandler::ProcessCommand_ProgressButton(char *szCommand, char *szParams) {
	int nIndex;
}

void CInGameMenuHandler::ProcessCommand_ProgressTime(char *szCommand, char *szParams) {
	STime sTime;
	int nIndex;
	char cTimeText[64];
	UTF16 *dest;
}

void CInGameMenuHandler::ProcessCommand_ProgressImperfect() {}

void CInGameMenuHandler::ProcessCommand_ProgressPerfect(char *szCommand, char *szParams) {
	int nIndex;
}

void CInGameMenuHandler::SetMinigameScreen(EMiniGame _eMinigame) {}

void CInGameMenuHandler::ProcessCommand_ProgressCalculatePerfect(EMiniGame _eMinigame) {}

void CInGameMenuHandler::ProcessCommand_ProgressButtonState(EMiniGame _eMinigame) {}

SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node() {}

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

deleter_node*& ri_detail::singleton::deleter_list_begin() {}

void SLifeEventDebugging::Reset() {}

void SetChavSlider(CAutoPtr<IGameMenuLink_Actions,int> piLink, eTunableModifier val) {
	sCustomCar *pChav;
}

void MoveChavSlider(eTunableModifier val, float dir) {
	sCustomCar *pChav;
	MAreal x;
	MAreal x;
}

bool ShouldDisableSlider(eTuningPart TP) {
	sCustomCar *pChav;
	sCustomCar *this;
	eTuningPart part;
}

void CInGameMenuHandler::~CInGameMenuHandler(int __in_chrg) {
	IUserCommand *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

bool CInGameMenuHandler::MenuActive() {}

void CInGameMenuHandler::ProcessCommand_ProgressPosition(char *szCommand, char *szParameters) {}

void ri::singleton<SLifeEventDebugging>::destroy_node() {}

void ri_detail::singleton::delete_all() {
	deleter_node *p;
	deleter_type del;
}

SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get() {}

void _GLOBAL_$I$z__Projects_Driver4_GameState_CInGameMenuHandler.cppDNaaaa() {}
