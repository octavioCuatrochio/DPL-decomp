// STATUS: NOT STARTED

#include "CSimulation.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb9693;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct CSimulation : ISimulation {
private:
	time m_constructionTime;
	Class *m_AIAtlasPtr;
	AIManagerAutoPtrClass m_AIManagerAutoPtr;
	VehicleAcquisitionAutoPtrClass m_vehicleAcquisitionAutoPtr;
	
public:
	CSimulation& operator=();
	CSimulation();
	CSimulation();
	/* vtable[1] */ virtual CSimulation(CSimulation*, int, void);
	/* vtable[2] */ virtual void Initialise();
	/* vtable[3] */ virtual void Step(VehicleSpecificationAutoPtrVectorClass &vehicleSpecificationAutoPtrVectorDriving, VehicleSpecificationAutoPtrVectorClass &vehicleSpecificationAutoPtrVectorParked);
	/* vtable[4] */ virtual void Draw(MAm4 &m4CameraMatrix, CAutoPtr<IViewport_Draw,int> piViewport);
	/* vtable[5] */ virtual void AIManagerMaximisePopulationOfVehicles(VehicleSpecificationAutoPtrVectorClass &vehicleSpecificationAutoPtrVectorDriving, VehicleSpecificationAutoPtrVectorClass &vehicleSpecificationAutoPtrVectorParked);
	/* vtable[6] */ virtual time& constructionTime();
};

struct SHamsterObject_OnHeap<CSimulation,hamster::ESingletonType,ESingletonType_Simulation,ISimulation> {
	SHamsterObject_OnHeap<CSimulation,hamster::ESingletonType,ESingletonType_Simulation,ISimulation>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CSimulation,hamster::ESingletonType,ESingletonType_Simulation,ISimulation>,hamster::SHamsterObject_InCage<CSimulation,hamster::ESingletonType,ESingletonType_Simulation,ISimulation,ECageType_End> > : SHamsterObject_OnHeap<CSimulation,hamster::ESingletonType,ESingletonType_Simulation,ISimulation> {
};

struct CHamsterObject<CSimulation,hamster::ESingletonType,ESingletonType_Simulation,ISimulation,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CSimulation,hamster::ESingletonType,ESingletonType_Simulation,ISimulation>,hamster::SHamsterObject_InCage<CSimulation,hamster::ESingletonType,ESingletonType_Simulation,ISimulation,ECageType_End> > {
};

struct CSingleton<CSimulation,ESingletonType_Simulation,ECageType_End> : CHamsterObject<CSimulation,hamster::ESingletonType,ESingletonType_Simulation,ISimulation,ECageType_End> {
};

bool g_SimulationPaused = false;
bool nSimulation::g_bSimulationValid = false;
void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type CSimulation virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSimulation::~CSimulation,
		/* .__delta2 = */ -25624
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSimulation::Initialise,
		/* .__delta2 = */ -25248
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSimulation::Step,
		/* .__delta2 = */ -24432
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSimulation::Draw,
		/* .__delta2 = */ -23976
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSimulation::AIManagerMaximisePopulationOfVehicles,
		/* .__delta2 = */ 6176
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSimulation::constructionTime,
		/* .__delta2 = */ 6216
	},
	/* [7] = */ {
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
CSingleton<CSimulation,ESingletonType_Simulation,ECageType_End> singleton_Simulation;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;
size_t boost::mpl::size_t<2>::value;

void CSimulation::~CSimulation(int __in_chrg) {
	ISimulation *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void CSimulation::Initialise() {
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
}

void CSimulation::Step(VehicleSpecificationAutoPtrVectorClass &vehicleSpecificationAutoPtrVectorDriving, VehicleSpecificationAutoPtrVectorClass &vehicleSpecificationAutoPtrVectorParked) {}

void CSimulation::Draw(MAm4 &m4CameraMatrix, CAutoPtr<IViewport_Draw,int> piViewport) {}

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

Physical* fragment::Physical::Physical(Physical &_ctor_arg) {
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> &rhs;
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> *this;
	size_t size;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical1>(SCreatePhysical1 &create_parameters, TPhysical &container, Physical **fragment) {
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical2>(SCreatePhysical2 &create_parameters, TPhysical &container, Physical **fragment) {
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical3>(SCreatePhysical3 &create_parameters, TPhysical &container, Physical **fragment) {
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
}

NonPhysical* fragment::NonPhysical::NonPhysical(NonPhysical &_ctor_arg) {
	size_t size;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::NonPhysical, fuz::fixed_list<fragment::NonPhysical, 60, ri::fuz_container_failure_policy>, fragment::SCreateNonPhysical>(SCreateNonPhysical &create_parameters, TNonPhysical &container, NonPhysical **fragment) {
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::NonPhysical,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::NonPhysical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<fragment::NonPhysical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
}

fixed_list_node_pointers* fuz::fixed_node_allocator<fragment::StaticNonPhysical, 20, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(StaticNonPhysical &val) {
	fixed_node<fragment::StaticNonPhysical,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::StaticNonPhysical,fuz::fixed_list_node_pointers> *to;
	StaticNonPhysical &from;
	void *place;
	StaticNonPhysical &val;
	StaticNonPhysical &_ctor_arg;
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> &rhs;
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node<fragment::StaticNonPhysical,fuz::fixed_list_node_pointers> *to;
	StaticNonPhysical &from;
	void *place;
	StaticNonPhysical &val;
	StaticNonPhysical &_ctor_arg;
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> &rhs;
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> *this;
	size_t size;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::StaticNonPhysical, fuz::fixed_list<fragment::StaticNonPhysical, 20, ri::fuz_container_failure_policy>, fragment::SCreateStaticNonPhysical>(SCreateStaticNonPhysical &create_parameters, TStaticNonPhysical &container, StaticNonPhysical **fragment) {
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_node;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
}

fixed_list_node_pointers* fuz::fixed_node_allocator<fragment::VehiclePanel, 20, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(VehiclePanel &val) {
	fixed_node<fragment::VehiclePanel,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::VehiclePanel,fuz::fixed_list_node_pointers> *to;
	VehiclePanel &from;
	void *place;
	VehiclePanel &val;
	VehiclePanel &_ctor_arg;
	fixed_node<fragment::VehiclePanel,fuz::fixed_list_node_pointers> *to;
	VehiclePanel &from;
	void *place;
	VehiclePanel &val;
	VehiclePanel &_ctor_arg;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::VehiclePanel, fuz::fixed_list<fragment::VehiclePanel, 20, ri::fuz_container_failure_policy>, fragment::SCreateVehiclePanel1>(SCreateVehiclePanel1 &create_parameters, TVehiclePanel &container, VehiclePanel **fragment) {
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_node;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy>::push_front(Grenade &val) {
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Grenade &val;
	fixed_node<fragment::Grenade,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Grenade &from;
	fixed_node<fragment::Grenade,fuz::fixed_list_node_pointers> *to;
	void *place;
	Grenade &val;
	Grenade &_ctor_arg;
	Grenade &from;
	fixed_node<fragment::Grenade,fuz::fixed_list_node_pointers> *to;
	void *place;
	Grenade &val;
	Grenade &_ctor_arg;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Grenade, fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy>, fragment::SCreateGrenade>(SCreateGrenade &create_parameters, TGrenade &container, Grenade **fragment) {
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy>::push_front(Flash &val) {
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Flash &val;
	fixed_node<fragment::Flash,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Flash &from;
	fixed_node<fragment::Flash,fuz::fixed_list_node_pointers> *to;
	void *place;
	Flash &val;
	Flash &from;
	fixed_node<fragment::Flash,fuz::fixed_list_node_pointers> *to;
	void *place;
	Flash &val;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Flash, fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy>, fragment::SCreateFlash>(SCreateFlash &create_parameters, TFlash &container, Flash **fragment) {
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy>::push_front(Rocket &val) {
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Rocket &val;
	fixed_node<fragment::Rocket,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Rocket &from;
	fixed_node<fragment::Rocket,fuz::fixed_list_node_pointers> *to;
	void *place;
	Rocket &val;
	Rocket &from;
	fixed_node<fragment::Rocket,fuz::fixed_list_node_pointers> *to;
	void *place;
	Rocket &val;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Rocket, fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy>, fragment::SCreateRocket>(SCreateRocket &create_parameters, TRocket &container, Rocket **fragment) {
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy> >(Physical *frag, TPhysical &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::NonPhysical, fuz::fixed_list<fragment::NonPhysical, 60, ri::fuz_container_failure_policy> >(NonPhysical *frag, TNonPhysical &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::StaticNonPhysical, fuz::fixed_list<fragment::StaticNonPhysical, 20, ri::fuz_container_failure_policy> >(StaticNonPhysical *frag, TStaticNonPhysical &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::VehiclePanel, fuz::fixed_list<fragment::VehiclePanel, 20, ri::fuz_container_failure_policy> >(VehiclePanel *frag, TVehiclePanel &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::Grenade, fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy> >(Grenade *frag, TGrenade &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::Flash, fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy> >(Flash *frag, TFlash &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::Rocket, fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy> >(Rocket *frag, TRocket &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void hamster::SHamsterDelete::operator()<MovingObjectManagerClass>(MovingObjectManagerClass *pPointer) {
	ECageType eCage;
	MovingObjectManagerClass *ptr;
	ECageType eCage;
	MovingObjectManagerClass *this;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	MovingObjectManagerClass *this;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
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

void AI::Cop::Class::~Class(int __in_chrg) {
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
}

Class& AI::Cop::Class::operator=(Class &_ctor_arg) {
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
}

void nSimulation::SetSimulationValid() {}

void nSimulation::SetSimulationInvalid() {}

bool nSimulation::IsSimulationValid() {}

CSimulation* CSimulation::CSimulation() {
	ISimulation *this;
	IInterface *this;
	uint32 t;
}

void CSimulation::AIManagerMaximisePopulationOfVehicles(VehicleSpecificationAutoPtrVectorClass &vehicleSpecificationAutoPtrVectorDriving, VehicleSpecificationAutoPtrVectorClass &vehicleSpecificationAutoPtrVectorParked) {}

time& CSimulation::constructionTime() {}

void void hamster::DeleteSingletonObjectVar<IFelonyManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IFelonyManager *p;
	IFelonyManager *pPointer;
	ECageType eCage;
	IFelonyManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<ICopCarAIManager>(ESingletonType eSingletonType) {
	void *&r;
	ICopCarAIManager *p;
	ICopCarAIManager *pPointer;
	ECageType eCage;
	ICopCarAIManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<AIPedestrianManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	AIPedestrianManager *p;
	AIPedestrianManager *pPointer;
	ECageType eCage;
	AIPedestrianManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<AITrafficlightSingletonClass>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	AITrafficlightSingletonClass *p;
	AITrafficlightSingletonClass *pPointer;
	ECageType eCage;
	AITrafficlightSingletonClass *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CCharacterManager>(ESingletonType eSingletonType) {
	void *&r;
	CCharacterManager *p;
	CCharacterManager *pPointer;
	ECageType eCage;
	CCharacterManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CCharacterTargetManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CCharacterTargetManager *p;
	CCharacterTargetManager *pPointer;
	ECageType eCage;
	CCharacterTargetManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IWeaponsStore>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IWeaponsStore *p;
	IWeaponsStore *pPointer;
	ECageType eCage;
	IWeaponsStore *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CParticleEffectSearchManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CParticleEffectSearchManager *p;
	CParticleEffectSearchManager *pPointer;
	ECageType eCage;
	CParticleEffectSearchManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CTrafficLightManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CTrafficLightManager *p;
	CTrafficLightManager *pPointer;
	ECageType eCage;
	CTrafficLightManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<Ikillkillkill>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	Ikillkillkill *p;
	Ikillkillkill *pPointer;
	ECageType eCage;
	Ikillkillkill *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CTerrainSearch>(ESingletonType eSingletonType) {
	void *&r;
	CTerrainSearch *p;
	CTerrainSearch *pPointer;
	ECageType eCage;
	CTerrainSearch *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<StaticInstanceManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	StaticInstanceManager *p;
	StaticInstanceManager *pPointer;
	ECageType eCage;
	StaticInstanceManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<AnimatedObjectManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	AnimatedObjectManager *p;
	AnimatedObjectManager *pPointer;
	ECageType eCage;
	AnimatedObjectManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<FragmentManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	FragmentManager *p;
	FragmentManager *pPointer;
	ECageType eCage;
	FragmentManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<LightingEnvironment>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	LightingEnvironment *p;
	LightingEnvironment *pPointer;
	ECageType eCage;
	LightingEnvironment *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<PropManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	PropManager *p;
	PropManager *pPointer;
	ECageType eCage;
	PropManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IInputManager_detail>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IInputManager_detail *p;
	IInputManager_detail *pPointer;
	ECageType eCage;
	IInputManager_detail *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CWaterManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CWaterManager *p;
	CWaterManager *pPointer;
	ECageType eCage;
	CWaterManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CProjectedMeshManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CProjectedMeshManager *p;
	CProjectedMeshManager *pPointer;
	ECageType eCage;
	CProjectedMeshManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<MovingObjectManagerClass>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	MovingObjectManagerClass *p;
	SHamsterDelete d;
}

creator_function_return_type hamster::CHamsterObjectCreator<CSimulation, ISimulation>::Create() {
	uint32 t;
}

fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy>& fuz::fixed_list<AI::Cop::Character::Class, 48, ri::fuz_container_failure_policy>::operator=(fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> &rhs) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AI::Cop::Character::Class,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AI::Cop::Character::Class,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<AI::Cop::Character::Class,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<AI::Cop::Felon::Anonymous::Class, 4, ri::fuz_container_failure_policy>::clear() {
	size_t s;
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<AI::Cop::Felon::Anonymous::Class, 4, ri::fuz_container_failure_policy>::push_back(Class &val) {
	fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Class &val;
	fixed_node<AI::Cop::Felon::Anonymous::Class,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Class &from;
	fixed_node<AI::Cop::Felon::Anonymous::Class,fuz::fixed_list_node_pointers> *to;
	void *place;
	Class &val;
	Class &_ctor_arg;
	Class &from;
	fixed_node<AI::Cop::Felon::Anonymous::Class,fuz::fixed_list_node_pointers> *to;
	void *place;
	Class &val;
	Class &_ctor_arg;
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> *this;
}

fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy>& fuz::fixed_list<AI::Cop::Felon::Suspect::Class, 5, ri::fuz_container_failure_policy>::operator=(fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy> &rhs) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy> *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AI::Cop::Felon::Suspect::Class,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AI::Cop::Felon::Suspect::Class,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<AI::Cop::Felon::Suspect::Class,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<AI::Cop::Felon::Anonymous::Class, 4, ri::fuz_container_failure_policy>::~fixed_list(int __in_chrg) {
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
}

void void fuz::memory_op::resolve_trivial<false>::destruct_iterator_range<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> > >(fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from, fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > to) {
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::CharacterData::Class,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
}

Class* AI::Cop::Felon::Suspect::Class::Class(Class &_ctor_arg) {
	fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Felon::Suspect::CharacterData::Class,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Felon::Suspect::CharacterData::Class,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::CharacterData::Class,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::CharacterData::Class,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
}

Class* AI::Cop::Character::Class::Class(Class &_ctor_arg) {}

fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy>* fuz::fixed_list<AI::Cop::Character::Class *, 8, ri::fuz_container_failure_policy>::fixed_list(fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> &rhs) {
	fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<const AI::Cop::Character::Class *,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<const AI::Cop::Character::Class *,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<const AI::Cop::Character::Class *,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::deallocate(fixed_list_node_pointers *ptr) {
	fixed_list_node_pointers *ptrs;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::CharacterData::Class,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
}

void fuz::fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class, 10, ri::fuz_container_failure_policy>::push_back(Class &val) {
	fixed_node_allocator<AI::Cop::Felon::Suspect::CharacterData::Class,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Class &val;
	fixed_node<AI::Cop::Felon::Suspect::CharacterData::Class,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AI::Cop::Felon::Suspect::CharacterData::Class,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AI::Cop::Felon::Suspect::CharacterData::Class,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Class &from;
	fixed_node<AI::Cop::Felon::Suspect::CharacterData::Class,fuz::fixed_list_node_pointers> *to;
	void *place;
	Class &val;
	Class &from;
	fixed_node<AI::Cop::Felon::Suspect::CharacterData::Class,fuz::fixed_list_node_pointers> *to;
	void *place;
	Class &val;
	fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_CSimulation.cppqCaaaa() {}
