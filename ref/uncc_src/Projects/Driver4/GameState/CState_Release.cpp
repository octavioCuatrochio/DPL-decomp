// STATUS: NOT STARTED

#include "CState_Release.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb9679;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct CStateImpl<IRelease> : IRelease {
private:
	CAutoPtr<IStateHandler,int> m_piParentStateHandler;
	
public:
	CStateImpl<IRelease>& operator=();
	CStateImpl();
	CStateImpl();
	/* vtable[1] */ virtual CStateImpl(CStateImpl<IRelease>*, int, void);
	/* vtable[2] */ virtual IStateHandler* GetParentStateHandler();
	/* vtable[3] */ virtual void SetParentStateHandler(CAutoPtr<IStateHandler,int> piParentStateHandler);
	/* vtable[5] */ virtual void OnEnterState();
	/* vtable[6] */ virtual void OnLeaveState();
	/* vtable[4] */ virtual void Step();
	/* vtable[7] */ virtual bool CheckForStateChange();
};

struct event_receiver<CState_Release,SReleaseStateEvent> {
private:
	list_entry<SReleaseStateEvent> m_fuz_event_list_entry;
	
public:
	event_receiver<CState_Release,SReleaseStateEvent>& operator=();
	event_receiver();
	event_receiver();
	event_receiver(event_receiver<CState_Release,SReleaseStateEvent>*, int, void);
private:
	void fuz_event_receiver_call();
};

struct CState_Release : CStateImpl<IRelease>, event_receiver<CState_Release,SReleaseStateEvent> {
private:
	ESingletonType m_nextState;
	
public:
	CState_Release& operator=();
	CState_Release();
	/* vtable[1] */ virtual CState_Release(CState_Release*, int, void);
	void event(SReleaseStateEvent &ev);
	CState_Release();
	/* vtable[5] */ virtual void OnEnterState();
	/* vtable[4] */ virtual void Step();
private:
	/* vtable[8] */ virtual bool HasFinishedLoading();
	/* vtable[9] */ virtual void Unload();
	/* vtable[10] */ virtual bool HasFinishedUnloading();
};

struct SHamsterObject_OnHeap<CState_Release,hamster::ESingletonType,EStateType_Release,IState> {
	SHamsterObject_OnHeap<CState_Release,hamster::ESingletonType,EStateType_Release,IState>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CState_Release,hamster::ESingletonType,EStateType_Release,IState>,hamster::SHamsterObject_InCage<CState_Release,hamster::ESingletonType,EStateType_Release,IState,ECageType_End> > : SHamsterObject_OnHeap<CState_Release,hamster::ESingletonType,EStateType_Release,IState> {
};

struct CHamsterObject<CState_Release,hamster::ESingletonType,EStateType_Release,IState,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CState_Release,hamster::ESingletonType,EStateType_Release,IState>,hamster::SHamsterObject_InCage<CState_Release,hamster::ESingletonType,EStateType_Release,IState,ECageType_End> > {
};

struct CSingleton<CState_Release,EStateType_Release,ECageType_End> : CHamsterObject<CState_Release,hamster::ESingletonType,EStateType_Release,IState,ECageType_End> {
};

list_entry<SReleaseStateEvent> fuz_detail::event::list_entry<SReleaseStateEvent>::end = {
	/* .next = */ &fuz_detail::event::list_entry<SReleaseStateEvent>::end,
	/* .prev = */ &fuz_detail::event::list_entry<SReleaseStateEvent>::end,
	/* .pmf = */ {
		/* .__delta = */ 0,
		/* .__index = */ -1,
		/* .__pfn_or_delta2 = */ {
			/* .__pfn = */ &fuz_detail::event::list_entry<SReleaseStateEvent>::fuz_event_receiver_call,
			/* .__delta2 = */ -13312
		}
	}
};

__vtbl_ptr_type CState_Release virtual table[12] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Release::~CState_Release,
		/* .__delta2 = */ -12192
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<IRelease>::GetParentStateHandler,
		/* .__delta2 = */ -11720
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<IRelease>::SetParentStateHandler,
		/* .__delta2 = */ -11712
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Release::Step,
		/* .__delta2 = */ 152
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Release::OnEnterState,
		/* .__delta2 = */ 336
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<IRelease>::OnLeaveState,
		/* .__delta2 = */ -11704
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<IRelease>::CheckForStateChange,
		/* .__delta2 = */ -11696
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Release::HasFinishedLoading,
		/* .__delta2 = */ -12088
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Release::Unload,
		/* .__delta2 = */ -11968
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Release::HasFinishedUnloading,
		/* .__delta2 = */ -11888
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CState_Release,EStateType_Release,ECageType_End> state_release;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;

__vtbl_ptr_type CStateImpl<IRelease> virtual table[12] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<IRelease>::~CStateImpl,
		/* .__delta2 = */ -11576
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<IRelease>::GetParentStateHandler,
		/* .__delta2 = */ -11720
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<IRelease>::SetParentStateHandler,
		/* .__delta2 = */ -11712
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<IRelease>::Step,
		/* .__delta2 = */ -11288
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<IRelease>::OnEnterState,
		/* .__delta2 = */ -11280
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<IRelease>::OnLeaveState,
		/* .__delta2 = */ -11704
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<IRelease>::CheckForStateChange,
		/* .__delta2 = */ -11696
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [11] = */ {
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

void CState_Release::Step() {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CState_Release::~CState_Release(int __in_chrg) {
	CStateImpl<IRelease> *this;
	int __in_chrg;
	int __in_chrg;
	IRelease *this;
	IState *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void CState_Release::event(SReleaseStateEvent &ev) {}

bool CState_Release::HasFinishedLoading() {
	SpoolStatus status;
}

void CState_Release::Unload() {}

bool CState_Release::HasFinishedUnloading() {}

void fuz::event_receiver<CState_Release, SReleaseStateEvent>::fuz_event_receiver_call(SReleaseStateEvent &r) {
	SReleaseStateEvent &ev;
}

CState_Release* CState_Release::CState_Release() {
	CStateImpl<IRelease> *this;
	IRelease *this;
	IState *this;
	IInterface *this;
}

void CState_Release::OnEnterState() {}

void fuz_detail::event::list_entry<SReleaseStateEvent>::fuz_event_receiver_call() {}

IStateHandler* CStateImpl<IRelease>::GetParentStateHandler() {}

void CStateImpl<IRelease>::SetParentStateHandler(CAutoPtr<IStateHandler,int> piParentStateHandler) {}

void CStateImpl<IRelease>::OnLeaveState() {}

bool CStateImpl<IRelease>::CheckForStateChange() {}

creator_function_return_type hamster::CHamsterObjectCreator<CState_Release, IState>::Create() {}

void CStateImpl<IRelease>::~CStateImpl(int __in_chrg) {
	IRelease *this;
	IState *this;
	IInterface *this;
}

void void hamster::DeleteSingletonObjectVar<CLifeSystemSpoolCentre>(ESingletonType eSingletonType) {
	void *&r;
	CLifeSystemSpoolCentre *p;
	CLifeSystemSpoolCentre *pPointer;
	ECageType eCage;
	CLifeSystemSpoolCentre *ptr;
	ECageType eCage;
}

void void fuz_detail::event::register_receiver<SReleaseStateEvent>(list_entry<SReleaseStateEvent> &node) {}

void void fuz_detail::event::unregister_receiver<SReleaseStateEvent>(list_entry<SReleaseStateEvent> &node) {}

void CStateImpl<IRelease>::Step() {}

void CStateImpl<IRelease>::OnEnterState() {}

void _GLOBAL_$I$z__Projects_Driver4_GameState_CState_Release.cppHMaaaa() {}
