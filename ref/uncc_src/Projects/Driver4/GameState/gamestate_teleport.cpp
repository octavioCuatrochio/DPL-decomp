// STATUS: NOT STARTED

#include "gamestate_teleport.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb11976;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct ITeleport : IState {
	ITeleport& operator=();
	ITeleport();
	ITeleport();
	/* vtable[1] */ virtual ITeleport(ITeleport*, int, void);
	/* vtable[8] */ virtual void RequestTeleport();
	/* vtable[9] */ virtual void RequestTeleport();
	/* vtable[10] */ virtual void TeleportIntoVehicle();
};

struct CStateImpl<ITeleport> : ITeleport {
private:
	CAutoPtr<IStateHandler,int> m_piParentStateHandler;
	
public:
	CStateImpl<ITeleport>& operator=();
	CStateImpl();
	CStateImpl();
	/* vtable[1] */ virtual CStateImpl(CStateImpl<ITeleport>*, int, void);
	/* vtable[2] */ virtual IStateHandler* GetParentStateHandler();
	/* vtable[3] */ virtual void SetParentStateHandler(CAutoPtr<IStateHandler,int> piParentStateHandler);
	/* vtable[5] */ virtual void OnEnterState();
	/* vtable[6] */ virtual void OnLeaveState();
	/* vtable[4] */ virtual void Step();
	/* vtable[7] */ virtual bool CheckForStateChange();
};

struct CGameState_Teleport : CStateImpl<ITeleport> {
private:
	MAm4 m_matrix;
	MAv4 m_testLocation;
	int m_numThingsToDo;
	bool m_bSetup;
	bool m_bTakeVehicle;
	MAreal m_heading;
	CAutoPtr<IVehicle,int> m_pVehicle;
	CAutoPtr<IVehicle,int> m_pVehicleToEnter;
	EVehicleDoor m_door;
	bool m_bFinishedMove;
	int m_steps;
	int m_iStalledStepCount;
	
public:
	CGameState_Teleport& operator=();
	CGameState_Teleport();
	/* vtable[1] */ virtual CGameState_Teleport(CGameState_Teleport*, int, void);
	CGameState_Teleport();
	/* vtable[5] */ virtual void OnEnterState();
	/* vtable[6] */ virtual void OnLeaveState();
	/* vtable[4] */ virtual void Step();
	/* vtable[8] */ virtual void RequestTeleport(MAm4ref matrix, bool takeVehicle);
	/* vtable[9] */ virtual void RequestTeleport();
	/* vtable[10] */ virtual void TeleportIntoVehicle(CAutoPtr<IVehicle,int> pVehicleToEnter, EVehicleDoor door);
};

struct SHamsterObject_OnHeap<CGameState_Teleport,hamster::ESingletonType,EStateType_Teleport,IState> {
	SHamsterObject_OnHeap<CGameState_Teleport,hamster::ESingletonType,EStateType_Teleport,IState>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CGameState_Teleport,hamster::ESingletonType,EStateType_Teleport,IState>,hamster::SHamsterObject_InCage<CGameState_Teleport,hamster::ESingletonType,EStateType_Teleport,IState,ECageType_End> > : SHamsterObject_OnHeap<CGameState_Teleport,hamster::ESingletonType,EStateType_Teleport,IState> {
};

struct CHamsterObject<CGameState_Teleport,hamster::ESingletonType,EStateType_Teleport,IState,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CGameState_Teleport,hamster::ESingletonType,EStateType_Teleport,IState>,hamster::SHamsterObject_InCage<CGameState_Teleport,hamster::ESingletonType,EStateType_Teleport,IState,ECageType_End> > {
};

struct CSingleton<CGameState_Teleport,EStateType_Teleport,ECageType_End> : CHamsterObject<CGameState_Teleport,hamster::ESingletonType,EStateType_Teleport,IState,ECageType_End> {
};

struct sSimpleInstruction<eMsgResetDisconnectTimer> : sVehicleMessage {
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type CGameState_Teleport virtual table[12] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameState_Teleport::~CGameState_Teleport,
		/* .__delta2 = */ -10184
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<ITeleport>::GetParentStateHandler,
		/* .__delta2 = */ -10136
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<ITeleport>::SetParentStateHandler,
		/* .__delta2 = */ -10128
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameState_Teleport::Step,
		/* .__delta2 = */ 5152
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameState_Teleport::OnEnterState,
		/* .__delta2 = */ 3792
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameState_Teleport::OnLeaveState,
		/* .__delta2 = */ 4992
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<ITeleport>::CheckForStateChange,
		/* .__delta2 = */ -10120
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameState_Teleport::RequestTeleport,
		/* .__delta2 = */ 6632
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameState_Teleport::RequestTeleport,
		/* .__delta2 = */ 6720
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameState_Teleport::TeleportIntoVehicle,
		/* .__delta2 = */ 6824
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type wipe::fade_from_colour virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &wipe::fade_from_colour::~fade_from_colour,
		/* .__delta2 = */ -10360
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &wipe::fade_from_colour::Step,
		/* .__delta2 = */ -10312
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &wipe::fade_from_colour::Draw,
		/* .__delta2 = */ -10248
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
CSingleton<CGameState_Teleport,EStateType_Teleport,ECageType_End> state_teleport;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;
size_t boost::mpl::size_t<2>::value;

void CGameState_Teleport::OnEnterState() {
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	cMaskedSnapshot snap;
	sReturnJoinedVehicleWithoutCrashingCamera msg;
	sSimpleInstruction<eMsgResetDisconnectTimer> disMsg;
	MAm4 *this;
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
	MAm4 *this;
	MAv2 result;
}

void CGameState_Teleport::OnLeaveState() {}

void CGameState_Teleport::Step() {
	PHobject *pPhysObj;
	MAreal dist;
	uint128_t t1;
	uint128_t t2;
	MAv4 pos;
	MAm4 *this;
	cMaskedSnapshot snap;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
	sSimpleInstruction<eMsgResetDisconnectTimer> disMsg2;
	uint128_t t1;
	uint128_t t2;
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

fade_from_colour* hamster::CManualPtrImpl::ptr<wipe::fade_from_colour>::type CWipeManager::AddWipe<wipe::fade_from_colour>(fade_from_colour &val, EAddWipe eAddType, bool bSpeedDependent) {
	void *new_node;
	Allocator<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	wipe_pair pair;
	void *place;
	fade_from_colour &_ctor_arg;
	IWipe &_ctor_arg;
	IInterface &_ctor_arg;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<CWipeManager::wipe_pair,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<CWipeManager::wipe_pair,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<CWipeManager::wipe_pair,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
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

MAq MAq::construct(MAm4 &m) {
	MAq result;
	MAreal trace;
	MAreal s;
	MAq dummy;
	MAreal m_00;
	MAreal m_11;
	MAreal m_22;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void wipe::fade_from_colour::~fade_from_colour(int __in_chrg) {
	IWipe *this;
	IInterface *this;
}

bool wipe::fade_from_colour::Step() {}

void wipe::fade_from_colour::Draw(WipeDrawHelper &helper) {}

void CGameState_Teleport::~CGameState_Teleport(int __in_chrg) {
	CStateImpl<ITeleport> *this;
	ITeleport *this;
	IState *this;
	IInterface *this;
}

CGameState_Teleport* CGameState_Teleport::CGameState_Teleport() {
	CStateImpl<ITeleport> *this;
	ITeleport *this;
	IState *this;
	IInterface *this;
}

IStateHandler* CStateImpl<ITeleport>::GetParentStateHandler() {}

void CGameState_Teleport::RequestTeleport(MAv4ref location, MAreal heading, bool takeVehicle) {}

void CGameState_Teleport::RequestTeleport(MAm4ref matrix, bool takeVehicle) {}

void CGameState_Teleport::TeleportIntoVehicle(CAutoPtr<IVehicle,int> pVehicleToEnter, EVehicleDoor door) {}

void CStateImpl<ITeleport>::SetParentStateHandler(CAutoPtr<IStateHandler,int> piParentStateHandler) {}

bool CStateImpl<ITeleport>::CheckForStateChange() {}

creator_function_return_type hamster::CHamsterObjectCreator<CGameState_Teleport, IState>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_GameState_gamestate_teleport.cpp2Haaaa() {}
