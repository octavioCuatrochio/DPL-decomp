// STATUS: NOT STARTED

#include "AICopCarAIManager.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb19456;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct AICopCarAIManagerClass : ICopCarAIManager {
private:
	AIChaseManagerClass m_theAIChaseManagerArray[3];
	uint8 m_ui8MaxNumChasePursuers;
	uint8 m_ui8MaxNumChaseAIs;
	uint8 m_ui8MaxNumChaseTargets;
	uint8 m_ui8MaxNumChaseCoordinators;
	uint8 m_ui8MaxNumChaseAntiTargets;
	uint8 m_ui8NumChaseAntiTargets;
	uint8 m_ui8UpdateInterval;
	uint8 m_ui8IntervalTimer;
	uint8 m_ui8CurrentCopToUpdate;
	bool m_bTargetSet;
	bool m_bCopCarActive;
	AISearchRouteFinderRoadMapClass theAISearchRouteFinderRoadMap;
	AISearchPathFinderCellMapClass theAISearchMacroPathFinderCellMap;
	AISearchPathFinderCellMapClass theAISearchMicroPathFinderCellMap;
	FixedSizeAllocator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node> m_routeFinderMemory;
	FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> m_pathFinderMemory;
	AISearchPathFinderCellMapPortalListClass m_thePortalList;
	AICopCarCoordinatorBehaviourParserClass theAICopCarCoordinatorBehaviourParser;
	AICopCarCoordinatorSatelliteLibraryClass theAICopCarCoordinatorSatelliteLibrary;
	HamsterRandomClass m_HamsterRandom;
	
public:
	AICopCarAIManagerClass& operator=();
	AICopCarAIManagerClass();
	AICopCarAIManagerClass();
	/* vtable[1] */ virtual AICopCarAIManagerClass(AICopCarAIManagerClass*, int, void);
	/* vtable[2] */ virtual void Initialise();
	/* vtable[3] */ virtual void UpdateCellMapData();
	/* vtable[4] */ virtual void Step();
	/* vtable[5] */ virtual void CleanupAllChaseManagers();
	/* vtable[6] */ virtual bool RegisterChaseTarget(CAutoPtr<AIChaseTargetClass,int> piChaseTarget, AIFelonySystemChaseCarTypeEnum chaseCarType);
	/* vtable[7] */ virtual void UnregisterChaseTarget(CAutoPtr<AIChaseTargetClass,int> piChaseTarget, AIFelonySystemChaseCarTypeEnum chaseCarType);
	/* vtable[34] */ virtual uint32 GetNumChaseTargets();
	/* vtable[8] */ virtual bool CreateChaseCoordinator(CAutoPtr<AIChaseTargetClass,int> piChaseTarget, AIFelonySystemChaseCarTypeEnum chaseCarType);
	/* vtable[9] */ virtual void DeleteChaseCoordinator(CAutoPtr<AIChaseTargetClass,int> piChaseTarget, AIFelonySystemChaseCarTypeEnum chaseCarType);
	/* vtable[35] */ virtual uint32 GetNumChaseCoordinators();
	/* vtable[10] */ virtual CAutoPtr<AICopCarCoordinatorClass,int> GetChaseCoordinator(CAutoPtr<AIChaseTargetClass,int> piChaseTarget, AIFelonySystemChaseCarTypeEnum chaseCarType);
	/* vtable[11] */ virtual bool RegisterChasePursuer(CAutoPtr<AIChasePursuerClass,int> piPursuer, AIFelonySystemChaseCarTypeEnum chaseCarType);
	/* vtable[12] */ virtual void UnregisterChasePursuer(CAutoPtr<AIChasePursuerClass,int> piPursuer, AIFelonySystemChaseCarTypeEnum chaseCarType);
	/* vtable[13] */ virtual bool CreateChaseAIBehaviour(CAutoPtr<AIChasePursuerClass,int> piPursuer, AIFelonySystemChaseCarTypeEnum chaseCarType);
	/* vtable[14] */ virtual void DeleteChaseAIBehaviour(CAutoPtr<AIChasePursuerClass,int> &piPursuer, AIFelonySystemChaseCarTypeEnum chaseCarType);
	/* vtable[15] */ virtual void StartChaseAI(CAutoPtr<AIChasePursuerClass,int> piPursuer, AIFelonySystemChaseCarTypeEnum chaseCarType);
	/* vtable[16] */ virtual void StopChaseAI(CAutoPtr<AIChasePursuerClass,int> piPursuer, AIFelonySystemChaseCarTypeEnum chaseCarType);
	/* vtable[17] */ virtual uint32 GetNumChasePursuers(AIFelonySystemChaseCarTypeEnum currentChaseCarType);
	/* vtable[18] */ virtual uint32 GetNumChasePursuers();
	/* vtable[19] */ virtual CAutoPtr<AIChasePursuerClass,int> GetChasePursuerPtr(uint32 chasePurserIndex, AIFelonySystemChaseCarTypeEnum currentChaseCarType);
	/* vtable[20] */ virtual CAutoPtr<const AIChasePursuerClass,int> GetNearestChasePursuer(MAv3 &positionToCheck, MAreal &outDistanceSquared, AIFelonySystemChaseCarTypeEnum chaseCarType);
	/* vtable[21] */ virtual CAutoPtr<AICopCarCoordinatorClass,int> GetChaseCarCoordinator(CAutoPtr<AIChasePursuerClass,int> piPursuer, AIFelonySystemChaseCarTypeEnum chaseCarType);
	uint32 GetNumChaseAIs();
	/* vtable[22] */ virtual bool RegisterChaseAntiTarget(CAutoPtr<AIChaseAntiTargetClass,int> pAntiTarget, AIFelonySystemChaseCarTypeEnum chaseCarType);
	/* vtable[23] */ virtual void UnregisterChaseAntiTarget(CAutoPtr<AIChaseAntiTargetClass,int> pAntiTarget, AIFelonySystemChaseCarTypeEnum chaseCarType);
	/* vtable[24] */ virtual AIFelonySystemPursuitTypeEnum GetPursuitType(CAutoPtr<AIChasePursuerClass,int> piPursuer, AIFelonySystemChaseCarTypeEnum chaseCarType);
	/* vtable[25] */ virtual CAutoPtr<AICopCarCoordinatorClass,int> SetVehicleInPursuit(CAutoPtr<AIChasePursuerClass,int> piPursuer, CAutoPtr<AIChaseTargetClass,int> piChaseTarget, AIFelonySystemChaseCarTypeEnum chaseCarType);
	/* vtable[26] */ virtual bool SetVehicleRandomRouteFinding(CAutoPtr<AIChasePursuerClass,int> piPursuer, AIFelonySystemChaseCarTypeEnum chaseCarType);
	/* vtable[27] */ virtual bool SetPursuerAvoidingAntiTarget(CAutoPtr<AIChasePursuerClass,int> piPursuer, CAutoPtr<AIChaseAntiTargetClass,int> pAntiTarget, AIFelonySystemChaseCarTypeEnum chaseCarType);
	/* vtable[28] */ virtual bool StopPursuerAvoidingAntiTarget(CAutoPtr<AIChasePursuerClass,int> piPursuer, CAutoPtr<AIChaseAntiTargetClass,int> pAntiTarget, AIFelonySystemChaseCarTypeEnum chaseCarType);
	/* vtable[29] */ virtual bool RemoveVehicleFromPursuit(CAutoPtr<AIChasePursuerClass,int> piPursuer, AIFelonySystemChaseCarTypeEnum chaseCarType);
	/* vtable[30] */ virtual void AddChaseCarsToMinimap();
	/* vtable[31] */ virtual void Notify_PursuerBecomingVirtualVehicle(CAutoPtr<AIChasePursuerClass,int> inChasePursuer, AIFelonySystemChaseCarTypeEnum chaseCarType);
	/* vtable[32] */ virtual void Notify_PursuerBecomingCharacter(CAutoPtr<AIChasePursuerClass,int> inChasePursuer, AIFelonySystemChaseCarTypeEnum chaseCarType);
	/* vtable[33] */ virtual AIChaseManagerClass* AIChaseManagerPtr(unsigned int index);
};

struct SHamsterObject_InCage<AICopCarAIManagerClass,hamster::ESingletonType,ESingletonType_CopCarAIManager,ICopCarAIManager,ECageType_CopCarAIManager> {
	SHamsterObject_InCage<AICopCarAIManagerClass,hamster::ESingletonType,ESingletonType_CopCarAIManager,ICopCarAIManager,ECageType_CopCarAIManager>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<AICopCarAIManagerClass,hamster::ESingletonType,ESingletonType_CopCarAIManager,ICopCarAIManager>,hamster::SHamsterObject_InCage<AICopCarAIManagerClass,hamster::ESingletonType,ESingletonType_CopCarAIManager,ICopCarAIManager,ECageType_CopCarAIManager> > : SHamsterObject_InCage<AICopCarAIManagerClass,hamster::ESingletonType,ESingletonType_CopCarAIManager,ICopCarAIManager,ECageType_CopCarAIManager> {
};

struct CHamsterObject<AICopCarAIManagerClass,hamster::ESingletonType,ESingletonType_CopCarAIManager,ICopCarAIManager,ECageType_CopCarAIManager> : iif_c<false,hamster::SHamsterObject_OnHeap<AICopCarAIManagerClass,hamster::ESingletonType,ESingletonType_CopCarAIManager,ICopCarAIManager>,hamster::SHamsterObject_InCage<AICopCarAIManagerClass,hamster::ESingletonType,ESingletonType_CopCarAIManager,ICopCarAIManager,ECageType_CopCarAIManager> > {
};

struct CSingleton<AICopCarAIManagerClass,ESingletonType_CopCarAIManager,ECageType_CopCarAIManager> : CHamsterObject<AICopCarAIManagerClass,hamster::ESingletonType,ESingletonType_CopCarAIManager,ICopCarAIManager,ECageType_CopCarAIManager> {
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type AICopCarAIManagerClass virtual table[37] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::~AICopCarAIManagerClass,
		/* .__delta2 = */ -13328
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::Initialise,
		/* .__delta2 = */ -13080
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::UpdateCellMapData,
		/* .__delta2 = */ -1408
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::Step,
		/* .__delta2 = */ -12496
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::CleanupAllChaseManagers,
		/* .__delta2 = */ -8568
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::RegisterChaseTarget,
		/* .__delta2 = */ -12032
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::UnregisterChaseTarget,
		/* .__delta2 = */ -8496
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::CreateChaseCoordinator,
		/* .__delta2 = */ -11832
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::DeleteChaseCoordinator,
		/* .__delta2 = */ -8368
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::GetChaseCoordinator,
		/* .__delta2 = */ -8232
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::RegisterChasePursuer,
		/* .__delta2 = */ -8192
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::UnregisterChasePursuer,
		/* .__delta2 = */ -7992
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::CreateChaseAIBehaviour,
		/* .__delta2 = */ -11544
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::DeleteChaseAIBehaviour,
		/* .__delta2 = */ -10848
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::StartChaseAI,
		/* .__delta2 = */ -1256
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::StopChaseAI,
		/* .__delta2 = */ -1216
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::GetNumChasePursuers,
		/* .__delta2 = */ -1176
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::GetNumChasePursuers,
		/* .__delta2 = */ -1128
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::GetChasePursuerPtr,
		/* .__delta2 = */ -1104
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::GetNearestChasePursuer,
		/* .__delta2 = */ -1064
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::GetChaseCarCoordinator,
		/* .__delta2 = */ -7864
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::RegisterChaseAntiTarget,
		/* .__delta2 = */ -10368
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::UnregisterChaseAntiTarget,
		/* .__delta2 = */ -7768
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::GetPursuitType,
		/* .__delta2 = */ -7624
	},
	/* [25] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::SetVehicleInPursuit,
		/* .__delta2 = */ -10184
	},
	/* [26] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::SetVehicleRandomRouteFinding,
		/* .__delta2 = */ -9360
	},
	/* [27] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::SetPursuerAvoidingAntiTarget,
		/* .__delta2 = */ -7456
	},
	/* [28] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::StopPursuerAvoidingAntiTarget,
		/* .__delta2 = */ -7280
	},
	/* [29] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::RemoveVehicleFromPursuit,
		/* .__delta2 = */ -9104
	},
	/* [30] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::AddChaseCarsToMinimap,
		/* .__delta2 = */ -7112
	},
	/* [31] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::Notify_PursuerBecomingVirtualVehicle,
		/* .__delta2 = */ -7040
	},
	/* [32] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::Notify_PursuerBecomingCharacter,
		/* .__delta2 = */ -7000
	},
	/* [33] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::AIChaseManagerPtr,
		/* .__delta2 = */ -6960
	},
	/* [34] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::GetNumChaseTargets,
		/* .__delta2 = */ -1352
	},
	/* [35] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICopCarAIManagerClass::GetNumChaseCoordinators,
		/* .__delta2 = */ -1304
	},
	/* [36] = */ {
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
static PI_HANDLE GadgetLookup::PI_HANDLE_INVALID;
CSingleton<AICopCarAIManagerClass,ESingletonType_CopCarAIManager,ECageType_CopCarAIManager> singletonAICopCarAIManager;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

AICopCarAIManagerClass* AICopCarAIManagerClass::AICopCarAIManagerClass() {
	ICopCarAIManager *this;
	IVehicleBehaviourManager *this;
	IInterface *this;
	FixedSizeAllocator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node> *this;
	FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> *this;
	AISearchPathFinderCellMapPortalListClass *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
}

void AICopCarAIManagerClass::~AICopCarAIManagerClass(int __in_chrg) {
	AISearchPathFinderCellMapPortalListClass *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> *this;
	FixedSizeAllocator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node> *this;
	ICopCarAIManager *this;
	int __in_chrg;
	int __in_chrg;
	IVehicleBehaviourManager *this;
	IInterface *this;
	int __in_chrg;
}

void AICopCarAIManagerClass::Initialise() {
	FixedSizeAllocator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node> *this;
	FSA_ELEMENT *pElement;
	unsigned int i;
	FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> *this;
	FSA_ELEMENT *pElement;
	unsigned int i;
	AISearchPathFinderCellMapPortalListClass *inPortalListPointer;
	AISearchPathFinderCellMapClass *this;
}

void AICopCarAIManagerClass::Step() {
	int currentLifeEventID;
	uint8 iterateCount;
	uint32 inPermittedRoadsSubSetArraySize;
	uint32 inPermittedRoadsSubSetArraySize;
	uint32 inPermittedRoadsSubSetArraySize;
	uint32 currentChaseCarTypeAsInt;
	int8 chaseAIToFlagSafeDevirt;
	int8 chaseAIToMacroUpdate;
	int8 chaseAIToMicroUpdate;
	int8 chaseAIToDriveUpdate;
}

bool AICopCarAIManagerClass::RegisterChaseTarget(CAutoPtr<AIChaseTargetClass,int> piChaseTarget, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	AIChaseManagerClass *this;
	CAutoPtr<AIChaseTargetClass,int> chaseTargetPtr;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	AIChaseManagerClass *this;
}

bool AICopCarAIManagerClass::CreateChaseCoordinator(CAutoPtr<AIChaseTargetClass,int> piChaseTarget, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	AIChaseManagerClass *this;
	CAutoPtr<AIChaseTargetClass,int> chaseTargetPtr;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	creator_function_return_type p;
}

bool AICopCarAIManagerClass::CreateChaseAIBehaviour(CAutoPtr<AIChasePursuerClass,int> piPursuer, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	AICopCarAIManagerClass *this;
	uint32 totalNumChaseAIs;
	uint32 currentChaseCarTypeAsInt;
	AIChaseManagerClass *this;
	CAutoPtr<AIChasePursuerClass,int> piPursuer;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	CAutoPtr<IVehicle,int> piVehicle;
	AICivilianCarAutoPtrClass civilianCar;
	AICivilianCarClass *this;
	AICivilianCarAutoPtrClass inCivilianCarPointer;
	creator_function_return_type p;
	AICopCarAIManagerClass *this;
	uint32 totalNumChaseAIs;
	uint32 currentChaseCarTypeAsInt;
}

void AICopCarAIManagerClass::DeleteChaseAIBehaviour(CAutoPtr<AIChasePursuerClass,int> &piPursuer, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	CAutoPtr<AICopCarAIClass,int> piChaseCarAI;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<IVehicle,int> piVehicle;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	AICopCarAIManagerClass *this;
	uint32 totalNumChaseAIs;
	uint32 currentChaseCarTypeAsInt;
	AICopCarAIManagerClass *this;
	uint32 totalNumChaseAIs;
	uint32 currentChaseCarTypeAsInt;
}

bool AICopCarAIManagerClass::RegisterChaseAntiTarget(CAutoPtr<AIChaseAntiTargetClass,int> pAntiTarget, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	AIChaseManagerClass *this;
	AIChaseManagerClass *this;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
}

CAutoPtr<AICopCarCoordinatorClass,int> AICopCarAIManagerClass::SetVehicleInPursuit(CAutoPtr<AIChasePursuerClass,int> piPursuer, CAutoPtr<AIChaseTargetClass,int> piChaseTarget, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	AIChaseManagerClass *this;
	CAutoPtr<AIChasePursuerClass,int> piPursuer;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	CAutoPtr<AICopCarAIClass,int> chaseCarAIPtr;
	CAutoPtr<AIChaseTargetClass,int> chaseCarAICurrentChaseTarget;
	AIChaseManagerClass *this;
	CAutoPtr<AIChaseTargetClass,int> chaseTargetPtr;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	AIChaseManagerClass *this;
	CAutoPtr<AIChaseTargetClass,int> chaseTargetPtr;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
}

bool AICopCarAIManagerClass::SetVehicleRandomRouteFinding(CAutoPtr<AIChasePursuerClass,int> piPursuer, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	AIChaseManagerClass *this;
	CAutoPtr<AIChasePursuerClass,int> piPursuer;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	CAutoPtr<AICopCarAIClass,int> chaseCarAIPtr;
}

bool AICopCarAIManagerClass::RemoveVehicleFromPursuit(CAutoPtr<AIChasePursuerClass,int> piPursuer, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	AIChaseManagerClass *this;
	CAutoPtr<AIChasePursuerClass,int> piPursuer;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	CAutoPtr<AICopCarAIClass,int> chaseCarAIPtr;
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

void HamsterRandomClass::seed(int seed) {
	int i;
}

void void fuz::memory_op::resolve_trivial<false>::destruct_iterator_range<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass, 16, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> > >(fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from, fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > to) {
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
}

pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<hamster::CAutoPtr<AIChasePursuerClass, int>, hamster::CAutoPtr<AICopCarAIClass, int>, 5, less<hamster::CAutoPtr<AIChasePursuerClass, int> >, ri::fuz_container_failure_policy>::equal_range(CAutoPtr<AIChasePursuerClass,int> &key) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	CAutoPtr<AIChasePursuerClass,int> &__y;
	CAutoPtr<AIChasePursuerClass,int> &rhs;
	CAutoPtr<AIChasePursuerClass,int> &__x;
	CAutoPtr<AIChasePursuerClass,int> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<hamster::CAutoPtr<AIChaseTargetClass, int>, hamster::CAutoPtr<AICopCarCoordinatorClass, int>, 6, less<hamster::CAutoPtr<AIChaseTargetClass, int> >, ri::fuz_container_failure_policy>::equal_range(CAutoPtr<AIChaseTargetClass,int> &key) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int>,6,less<hamster::CAutoPtr<AIChaseTargetClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy> *this;
	fixed_map<hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int>,6,less<hamster::CAutoPtr<AIChaseTargetClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy> *this;
	CAutoPtr<AIChaseTargetClass,int> &__y;
	CAutoPtr<AIChaseTargetClass,int> &rhs;
	CAutoPtr<AIChaseTargetClass,int> &__x;
	CAutoPtr<AIChaseTargetClass,int> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

void AICopCarAIManagerClass::UpdateCellMapData() {}

uint32 AICopCarAIManagerClass::GetNumChaseTargets() {
	uint32 totalNumChaseTargets;
	uint32 currentChaseCarTypeAsInt;
}

uint32 AICopCarAIManagerClass::GetNumChaseCoordinators() {
	uint32 totalNumChaseCoordinators;
	uint32 currentChaseCarTypeAsInt;
}

void AICopCarAIManagerClass::StartChaseAI(CAutoPtr<AIChasePursuerClass,int> piPursuer, AIFelonySystemChaseCarTypeEnum chaseCarType) {}

void AICopCarAIManagerClass::StopChaseAI(CAutoPtr<AIChasePursuerClass,int> piPursuer, AIFelonySystemChaseCarTypeEnum chaseCarType) {}

uint32 AICopCarAIManagerClass::GetNumChasePursuers() {
	uint32 totalNumChasePursuers;
	uint32 currentChaseCarTypeAsInt;
}

uint32 AICopCarAIManagerClass::GetNumChasePursuers(AIFelonySystemChaseCarTypeEnum currentChaseCarType) {
	AIChaseManagerClass *this;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

CAutoPtr<AIChasePursuerClass,int> AICopCarAIManagerClass::GetChasePursuerPtr(uint32 chasePurserIndex, AIFelonySystemChaseCarTypeEnum currentChaseCarType) {}

CAutoPtr<const AIChasePursuerClass,int> AICopCarAIManagerClass::GetNearestChasePursuer(MAv3 &positionToCheck, MAreal &outDistanceSquared, AIFelonySystemChaseCarTypeEnum chaseCarType) {}

uint32 AICopCarAIManagerClass::GetNumChaseAIs() {
	uint32 totalNumChaseAIs;
	uint32 currentChaseCarTypeAsInt;
}

void AICopCarAIManagerClass::CleanupAllChaseManagers() {
	uint32 currentChaseCarTypeAsInt;
}

void AICopCarAIManagerClass::UnregisterChaseTarget(CAutoPtr<AIChaseTargetClass,int> piChaseTarget, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	AIChaseManagerClass *this;
	CAutoPtr<AIChaseTargetClass,int> chaseTargetPtr;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
}

void AICopCarAIManagerClass::DeleteChaseCoordinator(CAutoPtr<AIChaseTargetClass,int> piChaseTarget, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	CAutoPtr<AICopCarCoordinatorClass,int> chaseCoordinatorPtr;
}

CAutoPtr<AICopCarCoordinatorClass,int> AICopCarAIManagerClass::GetChaseCoordinator(CAutoPtr<AIChaseTargetClass,int> piChaseTarget, AIFelonySystemChaseCarTypeEnum chaseCarType) {}

bool AICopCarAIManagerClass::RegisterChasePursuer(CAutoPtr<AIChasePursuerClass,int> piPursuer, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	AIChaseManagerClass *this;
	CAutoPtr<AIChasePursuerClass,int> piPursuer;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	AIChaseManagerClass *this;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void AICopCarAIManagerClass::UnregisterChasePursuer(CAutoPtr<AIChasePursuerClass,int> piPursuer, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	AIChaseManagerClass *this;
	CAutoPtr<AIChasePursuerClass,int> piPursuer;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
}

CAutoPtr<AICopCarCoordinatorClass,int> AICopCarAIManagerClass::GetChaseCarCoordinator(CAutoPtr<AIChasePursuerClass,int> piPursuer, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	CAutoPtr<AICopCarAIClass,int> chaseCarAIPtr;
	CAutoPtr<AIChaseTargetClass,int> chaseCarAICurrentChaseTarget;
}

void AICopCarAIManagerClass::UnregisterChaseAntiTarget(CAutoPtr<AIChaseAntiTargetClass,int> pAntiTarget, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	AIChaseManagerClass *this;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
}

AIFelonySystemPursuitTypeEnum AICopCarAIManagerClass::GetPursuitType(CAutoPtr<AIChasePursuerClass,int> piPursuer, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	AIChaseManagerClass *this;
	CAutoPtr<AIChasePursuerClass,int> piPursuer;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	CAutoPtr<AICopCarAIClass,int> copCarAIPtr;
}

bool AICopCarAIManagerClass::SetPursuerAvoidingAntiTarget(CAutoPtr<AIChasePursuerClass,int> piPursuer, CAutoPtr<AIChaseAntiTargetClass,int> pAntiTarget, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	AIChaseManagerClass *this;
	CAutoPtr<AIChasePursuerClass,int> piPursuer;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	CAutoPtr<AICopCarAIClass,int> chaseCarAIPtr;
}

bool AICopCarAIManagerClass::StopPursuerAvoidingAntiTarget(CAutoPtr<AIChasePursuerClass,int> piPursuer, CAutoPtr<AIChaseAntiTargetClass,int> pAntiTarget, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	AIChaseManagerClass *this;
	CAutoPtr<AIChasePursuerClass,int> piPursuer;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	CAutoPtr<AICopCarAIClass,int> chaseCarAIPtr;
}

void AICopCarAIManagerClass::AddChaseCarsToMinimap() {
	int32 currentChaseCarTypeAsInt;
}

void AICopCarAIManagerClass::Notify_PursuerBecomingVirtualVehicle(CAutoPtr<AIChasePursuerClass,int> inChasePursuer, AIFelonySystemChaseCarTypeEnum chaseCarType) {}

void AICopCarAIManagerClass::Notify_PursuerBecomingCharacter(CAutoPtr<AIChasePursuerClass,int> inChasePursuer, AIFelonySystemChaseCarTypeEnum chaseCarType) {}

AIChaseManagerClass* AICopCarAIManagerClass::AIChaseManagerPtr(unsigned int index) {}

creator_function_return_type hamster::CCagedObjectCreator<AICopCarAIManagerClass, ICopCarAIManager, 11>::Create() {}

int32 HamsterRandomClass::asInt32() {}

void _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AICopCarAIManager_AICopCarAIManager.cppsQaaaa() {}
