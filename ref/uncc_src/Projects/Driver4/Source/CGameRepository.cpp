// STATUS: NOT STARTED

#include "CGameRepository.h"

struct CGameTime {
private:
	float m_fStepFraction;
	int m_nGameFrame;
	
public:
	CGameTime& operator=();
	CGameTime();
	CGameTime();
	void Initialise();
	float GetStepFraction();
	float GetGameTime();
	int GetGameFrame();
	void SetStepFraction();
	void Step();
	void Reset();
};

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb10671;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct CGameRepository : IGameRepository {
	CGameRepository& operator=();
	CGameRepository();
	CGameRepository();
	/* vtable[1] */ virtual CGameRepository(CGameRepository*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IGameRepository,int> Initialise();
};

struct SHamsterObject_OnHeap<CGameRepository,hamster::ESingletonType,ESingletonType_GameRepository,IGameRepository> {
	SHamsterObject_OnHeap<CGameRepository,hamster::ESingletonType,ESingletonType_GameRepository,IGameRepository>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CGameRepository,hamster::ESingletonType,ESingletonType_GameRepository,IGameRepository>,hamster::SHamsterObject_InCage<CGameRepository,hamster::ESingletonType,ESingletonType_GameRepository,IGameRepository,ECageType_End> > : SHamsterObject_OnHeap<CGameRepository,hamster::ESingletonType,ESingletonType_GameRepository,IGameRepository> {
};

struct CHamsterObject<CGameRepository,hamster::ESingletonType,ESingletonType_GameRepository,IGameRepository,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CGameRepository,hamster::ESingletonType,ESingletonType_GameRepository,IGameRepository>,hamster::SHamsterObject_InCage<CGameRepository,hamster::ESingletonType,ESingletonType_GameRepository,IGameRepository,ECageType_End> > {
};

struct CSingleton<CGameRepository,ESingletonType_GameRepository,ECageType_End> : CHamsterObject<CGameRepository,hamster::ESingletonType,ESingletonType_GameRepository,IGameRepository,ECageType_End> {
};

__vtbl_ptr_type CGameRepository virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameRepository::~CGameRepository,
		/* .__delta2 = */ -24384
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameRepository::Initialise,
		/* .__delta2 = */ -24088
	},
	/* [3] = */ {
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

CSingleton<CGameRepository,ESingletonType_GameRepository,ECageType_End> singleton_gameRepository;
SpoolCentre *m_pSpoolCentre;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;
size_t boost::mpl::size_t<8>::value;

void CGameRepository::~CGameRepository(int __in_chrg) {
	IGameRepository *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

CAutoPtr<IGameRepository,int> CGameRepository::Initialise() {
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	CGameRepository *pToCopy;
	CGameRepository *from;
	CGameRepository *p;
	IGameRepository *from;
}

void ri::segmented_list<256, fuz::fixed_list<attractor::dynamic_map::Element, 1000, ri::fuz_container_failure_policy> >::~segmented_list(int __in_chrg) {
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> *this;
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> *this;
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> *this;
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> *this;
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
}

void attractor::Store<SAttractorCollectable, 200>::~Store(int __in_chrg) {
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	IStore *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void attractor::DynamicMap::~DynamicMap(int __in_chrg) {
	Store<SAttractorParkedPed,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorEnvironmentLight,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorSoundVolume,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorGarageDisplayPosition,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorGunEffect,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorCharacterSnapToLocation,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorVolumeParticleEffect,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorParticleEffect,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorSound,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorTrafficLight,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorStreetLight,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorTree,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorAntiParking,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorParkedVehicle,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorNone,0> *this;
	IStore *this;
	IInterface *this;
}

void void hamster::DeleteCageSlotObject<AttractorManager>(AttractorManager *ptr, ECageType eCage) {
	AttractorManager *this;
	size_t size;
	fixed_vector<hamster::CAutoPtr<AttractorSuperRegionDataModule,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<AttractorSuperRegionDataModule,int>,5,ri::fuz_container_failure_policy> *this;
	size_t size;
}

void void hamster::SHamsterDelete::operator()<AttractorManager>(AttractorManager *pPointer) {
	ECageType eCage;
	AttractorManager *this;
	size_t size;
	fixed_vector<hamster::CAutoPtr<AttractorSuperRegionDataModule,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<AttractorSuperRegionDataModule,int>,5,ri::fuz_container_failure_policy> *this;
	size_t size;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CGameTime::Reset() {}

void void hamster::DeleteSingletonObjectVar<CLifeEnvironment>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CLifeEnvironment *p;
	CLifeEnvironment *pPointer;
	ECageType eCage;
	CLifeEnvironment *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IVehicleManager>(ESingletonType eSingletonType) {
	void *&r;
	IVehicleManager *p;
	IVehicleManager *pPointer;
	ECageType eCage;
	IVehicleManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IDataManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IDataManager *p;
	IDataManager *pPointer;
	ECageType eCage;
	IDataManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<SpoolableResourceManager>(ESingletonType eSingletonType) {
	void *&r;
	SpoolableResourceManager *p;
	SpoolableResourceManager *pPointer;
	ECageType eCage;
	SpoolableResourceManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CGameTime>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CGameTime *p;
	CGameTime *pPointer;
	ECageType eCage;
	CGameTime *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IRuntimeModelManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IRuntimeModelManager *p;
	IRuntimeModelManager *pPointer;
	ECageType eCage;
	IRuntimeModelManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<AttractorManager>(ESingletonType eSingletonType) {
	void *&r;
	AttractorManager *p;
	SHamsterDelete d;
}

void void hamster::DeleteSingletonObjectVar<CLifeEventDataManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CLifeEventDataManager *p;
	CLifeEventDataManager *pPointer;
	ECageType eCage;
	CLifeEventDataManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IChunkDataCoordinator>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IChunkDataCoordinator *p;
	IChunkDataCoordinator *pPointer;
	ECageType eCage;
	IChunkDataCoordinator *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CCharacterCategoryManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CCharacterCategoryManager *p;
	CCharacterCategoryManager *pPointer;
	ECageType eCage;
	CCharacterCategoryManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<HAnimSystem>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	HAnimSystem *p;
	HAnimSystem *pPointer;
	ECageType eCage;
	HAnimSystem *ptr;
	ECageType eCage;
}

creator_function_return_type hamster::CHamsterObjectCreator<CGameRepository, IGameRepository>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Source_CGameRepository.cppmCaaaa() {}
