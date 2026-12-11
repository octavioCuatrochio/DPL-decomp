// STATUS: NOT STARTED

#include "CState_GameRunning.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb15014;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct SpeedDependentTimeFrame : ITimeFrame {
private:
	CState_GameRunning *m_game_state;
	float m_speed_multiplier;
	int m_StallCount;
	
public:
	SpeedDependentTimeFrame& operator=();
	SpeedDependentTimeFrame();
	/* vtable[1] */ virtual SpeedDependentTimeFrame(SpeedDependentTimeFrame*, int, void);
	SpeedDependentTimeFrame();
	/* vtable[2] */ virtual void Step();
	/* vtable[3] */ virtual void TimeUpdate();
};

struct CState_GameRunning : CStateImpl<IState>, IUserCommand {
private:
	bool m_bMenuActive;
	bool m_bInMenu;
	float m_fStringTime;
	LocalisedString m_MileometerCheatString;
	int m_StepWatch;
	unsigned int m_nSuspendViewportCalls;
	unsigned int m_nHideOverlaysCalls;
	bool m_bVisualsManagerCreated;
	bool m_bControllerEnabled;
	bool m_bDeadMenuQueuing;
	CInGameMenuHandler m_MenuHandler;
public:
	SpeedDependentTimeFrame m_simulation_stepper;
	CAutoPtr<ILoop,int> m_piLoop;
	
	CState_GameRunning& operator=();
	CState_GameRunning();
	CState_GameRunning();
	/* vtable[1] */ virtual CState_GameRunning(CState_GameRunning*, int, void);
	/* vtable[5] */ virtual void OnEnterState();
	/* vtable[6] */ virtual void OnLeaveState();
	/* vtable[4] */ virtual void Step();
	/* vtable[2] */ virtual void ProcessCommand(char *szCommand, char *szParameters);
private:
	bool InTestTrackMode();
	void SetTestTrackActive(bool b);
	void HandleVeditTeleport();
	void HandleDeadMoneyDeduction();
	void HandleAutoSaveAfterEraChange();
	void HandleMileometerCheats();
	void HandleStartAndNoControllButtons();
	void HandleAutoSaveFinish();
	void TriggerDeadMenu();
	void HandleAutoUnlockZeroCost();
};

struct SHamsterObject_OnHeap<CState_GameRunning,hamster::ESingletonType,EStateType_GameRunning,IState> {
	SHamsterObject_OnHeap<CState_GameRunning,hamster::ESingletonType,EStateType_GameRunning,IState>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CState_GameRunning,hamster::ESingletonType,EStateType_GameRunning,IState>,hamster::SHamsterObject_InCage<CState_GameRunning,hamster::ESingletonType,EStateType_GameRunning,IState,ECageType_End> > : SHamsterObject_OnHeap<CState_GameRunning,hamster::ESingletonType,EStateType_GameRunning,IState> {
};

struct CHamsterObject<CState_GameRunning,hamster::ESingletonType,EStateType_GameRunning,IState,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CState_GameRunning,hamster::ESingletonType,EStateType_GameRunning,IState>,hamster::SHamsterObject_InCage<CState_GameRunning,hamster::ESingletonType,EStateType_GameRunning,IState,ECageType_End> > {
};

struct CSingleton<CState_GameRunning,EStateType_GameRunning,ECageType_End> : CHamsterObject<CState_GameRunning,hamster::ESingletonType,EStateType_GameRunning,IState,ECageType_End> {
};

bool g_bNewGameRequestCreate = false;
bool g_bMissionFailed = false;
bool g_bGameReloading = false;
bool g_bDisallowPauseMenuOnly = false;
int32 g_nDeadMoneyCount = 0;
bool g_bNoController = false;
bool g_bNoContScrFromDeathCam = false;
bool g_bGamePaused = false;
bool g_bFinishJumpToGarage = false;
size_t g_num_initial_characters = 6;
bool g_bOverRideAutoZeroCost = false;
void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
char ri_detail::temp_string::buffer_container<char, ri_detail::temp_string::default_string_context>::buffer[256];
__wchar_t ri_detail::temp_string::buffer_container<wchar_t, ri_detail::temp_string::default_string_context>::buffer[256];

__vtbl_ptr_type CState_GameRunning::IUserCommand virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_GameRunning::~CState_GameRunning,
		/* .__delta2 = */ -7280
	},
	/* [2] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_GameRunning::ProcessCommand,
		/* .__delta2 = */ -6592
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CState_GameRunning virtual table[9] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_GameRunning::~CState_GameRunning,
		/* .__delta2 = */ -7280
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<IState>::GetParentStateHandler,
		/* .__delta2 = */ -12880
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<IState>::SetParentStateHandler,
		/* .__delta2 = */ -12544
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_GameRunning::Step,
		/* .__delta2 = */ -6856
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_GameRunning::OnEnterState,
		/* .__delta2 = */ -1952
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_GameRunning::OnLeaveState,
		/* .__delta2 = */ -1904
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<IState>::CheckForStateChange,
		/* .__delta2 = */ -12536
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type SpeedDependentTimeFrame virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpeedDependentTimeFrame::~SpeedDependentTimeFrame,
		/* .__delta2 = */ -12984
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpeedDependentTimeFrame::Step,
		/* .__delta2 = */ -2448
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpeedDependentTimeFrame::TimeUpdate,
		/* .__delta2 = */ -1600
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ITimeFrame virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ITimeFrame::~ITimeFrame,
		/* .__delta2 = */ -13088
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ITimeFrame::TimeUpdate,
		/* .__delta2 = */ -12992
	},
	/* [4] = */ {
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
CSingleton<CState_GameRunning,EStateType_GameRunning,ECageType_End> g_cState_GameRunning;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;
size_t boost::mpl::size_t<8>::value;

void SetGameSpeedMultiplier(float speed) {}

CState_GameRunning* CState_GameRunning::CState_GameRunning() {
	CStateImpl<IState> *this;
	IState *this;
	IInterface *this;
	IUserCommand *this;
	IInterface *this;
	link<ITimeFrame,ri::chain::impl::DefaultGroupId> *this;
	creator_function_return_type p;
	CState_GameRunning *pToCopy;
	CState_GameRunning *from;
	CState_GameRunning *p;
	creator_function_return_type p;
}

void CState_GameRunning::~CState_GameRunning(int __in_chrg) {
	type copAsset;
	EType era;
	type copSkinAsset;
	SpooledEntryID playerAvatar;
	uint16 uiCharacter;
	SHamsterDelete d;
	CState_GameRunning *pToCopy;
	CState_GameRunning *from;
	CState_GameRunning *p;
	CStateImpl<IState> *this;
	int __in_chrg;
	int __in_chrg;
	IState *this;
	IInterface *this;
	int __in_chrg;
}

void CState_GameRunning::Step() {}

void CState_GameRunning::ProcessCommand(char *szCommand, char *szParameters) {
	CAutoPtr<CCharacter,int> piCharacter;
}

void CState_GameRunning::HandleAutoSaveAfterEraChange() {}

void CState_GameRunning::HandleVeditTeleport() {
	MAm4 matrix;
}

void CState_GameRunning::HandleDeadMoneyDeduction() {
	int32 nCur;
}

void CState_GameRunning::HandleMileometerCheats() {
	float fVal;
}

void CState_GameRunning::TriggerDeadMenu() {}

void CState_GameRunning::HandleAutoUnlockZeroCost() {}

void CState_GameRunning::HandleStartAndNoControllButtons() {
	bool bNoContTriggeredFromGame;
	CState_GameRunning *this;
	EAutoSaveHandlerStatus eAutoSaveStatus;
	CState_GameRunning *this;
}

void SpeedDependentTimeFrame::Step() {}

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

void MAm4::setYRotation(MAreal theta) {
	MAm4 *this;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void ITimeFrame::~ITimeFrame(int __in_chrg) {
	IInterface *this;
	int __in_chrg;
}

void ITimeFrame::TimeUpdate() {}

void SpeedDependentTimeFrame::~SpeedDependentTimeFrame(int __in_chrg) {
	ITimeFrame *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

SpeedDependentTimeFrame* SpeedDependentTimeFrame::SpeedDependentTimeFrame() {
	ITimeFrame *this;
	IInterface *this;
	link<ITimeFrame,ri::chain::impl::DefaultGroupId> *this;
}

void CState_GameRunning::OnEnterState() {}

void CState_GameRunning::OnLeaveState() {}

IStateHandler* CStateImpl<IState>::GetParentStateHandler() {}

bool CState_GameRunning::InTestTrackMode() {}

void CState_GameRunning::SetTestTrackActive(bool b) {}

void CState_GameRunning::HandleAutoSaveFinish() {
	CState_GameRunning *this;
}

void SpeedDependentTimeFrame::TimeUpdate() {
	ITimeFrame *this;
}

void HackyTimeframeUpdater(difference diff) {}

void void ri::chain::unlink<ITimeFrame, ri::chain::impl::DefaultGroupId>(link<ITimeFrame,ri::chain::impl::DefaultGroupId> &what) {}

void void hamster::SHamsterDelete::operator()<CLoop>(CLoop *pPointer) {
	ECageType eCage;
	CLoop *ptr;
	ECageType eCage;
	CLoop *this;
	head<ITimeFrame,ri::chain::impl::DefaultGroupId> *this;
	link<ITimeFrame,ri::chain::impl::DefaultGroupId> *this;
	CLoop *this;
	head<ITimeFrame,ri::chain::impl::DefaultGroupId> *this;
	link<ITimeFrame,ri::chain::impl::DefaultGroupId> *this;
}

void void hamster::DeleteSingletonObjectVar<CLifeSystem>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CLifeSystem *p;
	CLifeSystem *pPointer;
	ECageType eCage;
	CLifeSystem *ptr;
	ECageType eCage;
}

void CStateImpl<IState>::SetParentStateHandler(CAutoPtr<IStateHandler,int> piParentStateHandler) {}

bool CStateImpl<IState>::CheckForStateChange() {}

creator_function_return_type hamster::CHamsterObjectCreator<CState_GameRunning, IState>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_GameState_CState_GameRunning.cppqGaaaa() {}
