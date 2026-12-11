// STATUS: NOT STARTED

#include "CState_Movie.h"

struct IMovieState : IState {
	IMovieState& operator=();
	IMovieState();
	IMovieState();
	/* vtable[1] */ virtual IMovieState(IMovieState*, int, void);
	/* vtable[8] */ virtual void SetMovieFile();
	/* vtable[9] */ virtual void SetMovieCompletionInterface();
};

struct CStateImpl<IMovieState> : IMovieState {
private:
	CAutoPtr<IStateHandler,int> m_piParentStateHandler;
	
public:
	CStateImpl<IMovieState>& operator=();
	CStateImpl();
	CStateImpl();
	/* vtable[1] */ virtual CStateImpl(CStateImpl<IMovieState>*, int, void);
	/* vtable[2] */ virtual IStateHandler* GetParentStateHandler();
	/* vtable[3] */ virtual void SetParentStateHandler(CAutoPtr<IStateHandler,int> piParentStateHandler);
	/* vtable[5] */ virtual void OnEnterState();
	/* vtable[6] */ virtual void OnLeaveState();
	/* vtable[4] */ virtual void Step();
	/* vtable[7] */ virtual bool CheckForStateChange();
};

struct CAutoPtr<IMoviePlayer,int> {
	IMoviePlayer *m_pPointer;
	
	CAutoPtr<IMoviePlayer,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IMoviePlayer,int>& operator=();
	IMoviePlayer* operator->();
	IMoviePlayer* operator IMoviePlayer *();
	bool operator<();
};

struct CAutoPtr<IMovieCompletion,int> {
	IMovieCompletion *m_pPointer;
	
	CAutoPtr<IMovieCompletion,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IMovieCompletion,int>& operator=();
	IMovieCompletion* operator->();
	IMovieCompletion* operator IMovieCompletion *();
	bool operator<();
};

struct CState_Movie : CStateImpl<IMovieState> {
private:
	CAutoPtr<IMoviePlayer,int> m_piMoviePlayer;
	CAutoPtr<IMovieCompletion,int> m_piCompletion;
	Input m_skip[2];
	float m_fTimeToPlay;
	int m_iTimeToSkipable;
	char m_movieFilename[64];
	char m_subtitleFilename[64];
	bool m_bLooping;
	bool m_bHoldLastFrame;
	bool m_bShowTextBox;
	
public:
	CState_Movie& operator=();
	CState_Movie();
	/* vtable[1] */ virtual CState_Movie(CState_Movie*, int, void);
	CState_Movie();
	/* vtable[5] */ virtual void OnEnterState();
	/* vtable[6] */ virtual void OnLeaveState();
	/* vtable[4] */ virtual void Step();
	/* vtable[8] */ virtual void SetMovieFile(char *szFilename, bool bLoop, bool bHoldLastFrame, int secondsToSkipable, float fTimeToPlay);
	/* vtable[9] */ virtual void SetMovieCompletionInterface(CAutoPtr<IMovieCompletion,int> piCompletion);
};

struct SHamsterObject_OnHeap<CState_Movie,hamster::ESingletonType,EStateType_Movie,IState> {
	SHamsterObject_OnHeap<CState_Movie,hamster::ESingletonType,EStateType_Movie,IState>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CState_Movie,hamster::ESingletonType,EStateType_Movie,IState>,hamster::SHamsterObject_InCage<CState_Movie,hamster::ESingletonType,EStateType_Movie,IState,ECageType_End> > : SHamsterObject_OnHeap<CState_Movie,hamster::ESingletonType,EStateType_Movie,IState> {
};

struct CHamsterObject<CState_Movie,hamster::ESingletonType,EStateType_Movie,IState,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CState_Movie,hamster::ESingletonType,EStateType_Movie,IState>,hamster::SHamsterObject_InCage<CState_Movie,hamster::ESingletonType,EStateType_Movie,IState,ECageType_End> > {
};

struct CSingleton<CState_Movie,EStateType_Movie,ECageType_End> : CHamsterObject<CState_Movie,hamster::ESingletonType,EStateType_Movie,IState,ECageType_End> {
};

__vtbl_ptr_type CState_Movie virtual table[11] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Movie::~CState_Movie,
		/* .__delta2 = */ -22400
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<IMovieState>::GetParentStateHandler,
		/* .__delta2 = */ -22336
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<IMovieState>::SetParentStateHandler,
		/* .__delta2 = */ -22192
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Movie::Step,
		/* .__delta2 = */ -21984
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Movie::OnEnterState,
		/* .__delta2 = */ -22424
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Movie::OnLeaveState,
		/* .__delta2 = */ -22128
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<IMovieState>::CheckForStateChange,
		/* .__delta2 = */ -22184
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Movie::SetMovieFile,
		/* .__delta2 = */ -21392
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Movie::SetMovieCompletionInterface,
		/* .__delta2 = */ -22344
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CState_Movie,EStateType_Movie,ECageType_End> state_movie;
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

void CState_Movie::OnEnterState() {
	creator_function_return_type p;
}

void CState_Movie::OnLeaveState() {
	SHamsterDelete d;
}

void CState_Movie::Step() {
	char movieFilename[64];
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CState_Movie::~CState_Movie(int __in_chrg) {
	CStateImpl<IMovieState> *this;
	IMovieState *this;
	IState *this;
	IInterface *this;
}

CState_Movie* CState_Movie::CState_Movie() {
	CStateImpl<IMovieState> *this;
	IMovieState *this;
	IState *this;
	IInterface *this;
}

void CState_Movie::SetMovieCompletionInterface(CAutoPtr<IMovieCompletion,int> piCompletion) {}

IStateHandler* CStateImpl<IMovieState>::GetParentStateHandler() {}

void CState_Movie::SetMovieFile(char *szFilename, bool bLoop, bool bHoldLastFrame, int secondsToSkipable, float fTimeToPlay) {}

void void hamster::SHamsterDelete::operator()<IMoviePlayer>(IMoviePlayer *pPointer) {
	ECageType eCage;
	IMoviePlayer *ptr;
	ECageType eCage;
}

void CStateImpl<IMovieState>::SetParentStateHandler(CAutoPtr<IStateHandler,int> piParentStateHandler) {}

bool CStateImpl<IMovieState>::CheckForStateChange() {}

creator_function_return_type hamster::CHamsterObjectCreator<CState_Movie, IState>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_MainState_CState_Movie.cppPxaaaa() {}
