// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_GAMESTATE_CINGAMEMENUHANDLER_H
#define PROJECTS_DRIVER4_GAMESTATE_CINGAMEMENUHANDLER_H

typedef void (*deleter_type)(/* parameters unknown */);

struct deleter_node {
	deleter_type del;
	deleter_node *next;
};

enum eTunableModifier {
	eTMspring = 0,
	eTMdamping = 1,
	eTMrideheight = 2,
	eTMbrakes = 3,
	eTMdownforceF = 4,
	eTMdownforceR = 5,
	eNumTunableModifiers = 6
};

enum eTuningPart {
	eSprings = 0,
	eFrontSpoiler = 1,
	eRearSpoiler = 2,
	eDampers = 3,
	eRideHeight = 4,
	eBrakes = 5,
	eNumTuningParts = 6,
	eSuspension = 0
};

enum EMenuSelect {
	EMenuNONE = 0,
	EMenuPause = 1,
	EMenuOnline = 2,
	EMenuOnlinePause = 3,
	EMenuTRPause = 4
};

enum EProgressScreen {
	EProgressScreen_None = 0,
	EProgressScreen_Now = 1,
	EProgressScreen_Then = 2,
	EProgressScreen_Circuit_Now = 3,
	EProgressScreen_Street_Now = 4,
	EProgressScreen_Hitman_Now = 5,
	EProgressScreen_LoanShark_Now = 6,
	EProgressScreen_MotoX_Now = 7,
	EProgressScreen_PerfectDelivery_Now = 8,
	EProgressScreen_Taxi_Now = 9,
	EProgressScreen_DriverGP_Now = 10,
	EProgressScreen_StickUp_Now = 11,
	EProgressScreen_STO_Now = 12,
	EProgressScreen_Survival_Now = 13,
	EProgressScreen_DemolitionSurvival_Now = 14,
	EProgressScreen_Prison_Now = 15,
	EProgressScreen_Circuit_Then = 16,
	EProgressScreen_Street_Then = 17,
	EProgressScreen_Hitman_Then = 18,
	EProgressScreen_LoanShark_Then = 19,
	EProgressScreen_MotoX_Then = 20,
	EProgressScreen_PerfectDelivery_Then = 21,
	EProgressScreen_Taxi_Then = 22,
	EProgressScreen_DriverGP_Then = 23,
	EProgressScreen_StickUp_Then = 24,
	EProgressScreen_STO_Then = 25,
	EProgressScreen_Survival_Then = 26,
	EProgressScreen_DemolitionSurvival_Then = 27,
	EProgressScreen_Prison_Then = 28
};

enum EPMenuState {
	ePMenuState_Restart = 0,
	ePMenuState_EraChange_Now = 1,
	ePMenuState_EraChange_Then = 2,
	ePMenuState_Quit = 3
};

enum EControlMode {
	eControlMode_InCar = 0,
	eControlMode_OnFoot = 1,
	eControlMode_Crane = 2,
	eControlMode_InNegotiator = 3
};

struct SPerformance {
	MAreal fFDownforce;
	MAreal fRDownforce;
	MAreal fBrake;
	MAreal fRideHeight;
	MAreal fDampers;
	MAreal fSprings;
};

struct CInGameMenuHandler : IUserCommand {
	bool m_NoController;
	bool m_bAutoSaving;
	bool m_bSettingsAutoSaving;
	bool m_bSettingsChanged;
	bool m_bSpecialEdition;
private:
	EMenuSelect m_ActiveMenu;
	EPMenuState m_PMenuState;
	EControlMode m_eControlMode;
	EProgressScreen m_CurrentGameScreen;
	EProgressScreen m_eCurrentEra;
	bool m_bMenuActive;
	bool m_bNoContTriggeredFromGame;
	bool m_bUpArrow;
	bool m_bDownArrow;
	int m_nStatsArrowCount;
	SPerformance m_PerformanceBackup;
	eTunableModifier m_eTRMode;
public:
	bool m_bEnterCheatMode;
	bool m_bEnterCodeButtonOn;
	CCheats_KeyPadCode m_cCheatsKeyPadCode;
private:
	short unsigned int m_utfLapTime[64];
	
public:
	CInGameMenuHandler& operator=();
	CInGameMenuHandler();
	CInGameMenuHandler();
	/* vtable[1] */ virtual CInGameMenuHandler(CInGameMenuHandler*, int, void);
	void Step();
	/* vtable[2] */ virtual void ProcessCommand(char *szCommand, char *szParams);
	void ActivateMenu(EMenuSelect menu, bool bWithNoContScreen);
	void DeactivateMenu();
	bool MenuActive();
	void SetNoController(bool _nocontroller, bool bNoContTriggeredFromGame);
private:
	bool ProcessCommand4CheatKeypadCodeScreen(char *szCommand, char *szParams);
	bool ProcessCommand_Teleport(char *szCommand, char *szParams);
	bool ProcessCommand_TR(char *szCommand, char *szParams);
	bool ProcessCommand_Progress(char *szCommand, char *szParams);
	bool ProcessCommand_ProgressCheck(EMiniGame _eGame, char *_action);
	void ProcessCommand_ProgressPerfect(char *szCommand, char *szParams);
	void ProcessCommand_ProgressImperfect();
	void ProcessCommand_ProgressPosition(char *szCommand, char *szParameters);
	void ProcessCommand_ProgressCalculatePerfect(EMiniGame _eMinigame);
	void ProcessCommand_ProgressTime(char *szCommand, char *szParams);
	void ProcessCommand_ProgressButton(char *szCommand, char *szParams);
	void ProcessCommand_ProgressButtonState(EMiniGame _eMinigame);
	void SetMinigameScreen(EMiniGame _eMinigame);
	void PopulateList();
	void HandleSettingsAutoSave();
	void HandleFullScreenMap();
	void HandleDeadMoney();
};

struct SLifeEventDebugging {
	char buffer[256];
	char *p;
	
	SLifeEventDebugging& operator=();
	SLifeEventDebugging();
	SLifeEventDebugging();
	void Reset();
	unsigned int Remaining();
};

struct IGameMenuLink_Actions : IGameMenuLink {
	IGameMenuLink_Actions& operator=();
	IGameMenuLink_Actions();
	IGameMenuLink_Actions();
	/* vtable[1] */ virtual IGameMenuLink_Actions(IGameMenuLink_Actions*, int, void);
	/* vtable[8] */ virtual void SetState();
	/* vtable[9] */ virtual void SetText();
	/* vtable[10] */ virtual void SetDebugText();
	/* vtable[11] */ virtual void SetValue(IGameMenuLink_Actions*, int, void);
	/* vtable[12] */ virtual void SetValue();
	/* vtable[13] */ virtual void SetValue();
	/* vtable[14] */ virtual void SetValue();
	/* vtable[15] */ virtual void SetFloatValue();
	/* vtable[16] */ virtual void SetFloatValue();
};

struct CAutoPtr<IGameMenuLink_Actions,int> {
	IGameMenuLink_Actions *m_pPointer;
	
	CAutoPtr<IGameMenuLink_Actions,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IGameMenuLink_Actions,int>& operator=();
	IGameMenuLink_Actions* operator->();
	IGameMenuLink_Actions* operator IGameMenuLink_Actions *();
	bool operator<();
};

struct buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,260> {
	type x[65];
};

struct typed_node<SLifeEventDebugging> {
	deleter_node node;
	buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,260> type;
};

extern int32 g_nDelayB4DecrementDeadMoney;
extern bool g_bDoDeadMoneyCountDown;
extern bool g_bEraChanged;
extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type CInGameMenuHandler virtual table[4];
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern __vtbl_ptr_type IInterface virtual table[3];
extern SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

sCustomCar* GetPlayerCarMods();
SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node();
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
deleter_node*& ri_detail::singleton::deleter_list_begin();
void SetChavSlider(CAutoPtr<IGameMenuLink_Actions,int> piLink, eTunableModifier val);
void MoveChavSlider(eTunableModifier val, float dir);
bool ShouldDisableSlider(eTuningPart TP);
void CInGameMenuHandler::~CInGameMenuHandler(int __in_chrg);
void ri::singleton<SLifeEventDebugging>::destroy_node();
void ri_detail::singleton::delete_all();
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();
void _GLOBAL_$I$z__Projects_Driver4_GameState_CInGameMenuHandler.cppDNaaaa();

#endif // PROJECTS_DRIVER4_GAMESTATE_CINGAMEMENUHANDLER_H
