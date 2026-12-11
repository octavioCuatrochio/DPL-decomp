// STATUS: NOT STARTED

#include "LitterManager.h"

struct no_distribution {
	no_distribution& operator=();
	no_distribution();
	no_distribution();
	void operator()();
};

struct left_distribution {
	left_distribution& operator=();
	left_distribution();
	left_distribution();
	void operator()();
};

struct right_distribution {
	right_distribution& operator=();
	right_distribution();
	right_distribution();
	void operator()();
};

struct left_and_right_distribution {
	left_and_right_distribution& operator=();
	left_and_right_distribution();
	left_and_right_distribution();
	void operator()();
};

struct has_distribution_type {
private:
	distribution_enum m_distribution;
	
public:
	has_distribution_type& operator=();
	has_distribution_type();
	has_distribution_type();
	bool operator()();
};

struct in_front_of_camera {
private:
	MAv4 m_cam_z;
	float m_cam_pos_dot_z;
	
public:
	in_front_of_camera& operator=();
	in_front_of_camera();
	in_front_of_camera();
	bool operator()();
	bool operator()();
};

struct is_empty_group {
	is_empty_group& operator=();
	is_empty_group();
	is_empty_group();
	bool operator()();
};

struct is_littered_road {
	is_littered_road& operator=();
	is_littered_road();
	is_littered_road();
	bool operator()();
};

struct litter_has_not_disappeared_through_ground {
	litter_has_not_disappeared_through_ground& operator=();
	litter_has_not_disappeared_through_ground();
	litter_has_not_disappeared_through_ground();
	bool operator()(moving_litter_type &litter);
};

typedef fixed_vector<hamster::CAutoPtr<const IVehicle,int>,6,ri::fuz_container_failure_policy> vehicle_container_type;

struct fixed_vector<hamster::CAutoPtr<const IVehicle,int>,6,ri::fuz_container_failure_policy> {
private:
	a4 m_array[6];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<const IVehicle,int>,6,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<const IVehicle,int>& at();
	CAutoPtr<const IVehicle,int>& at();
	CAutoPtr<const IVehicle,int>& operator[]();
	CAutoPtr<const IVehicle,int>& operator[]();
	CAutoPtr<const IVehicle,int>* begin();
	CAutoPtr<const IVehicle,int>* begin();
	CAutoPtr<const IVehicle,int>* end();
	CAutoPtr<const IVehicle,int>* end();
	reverse_iterator<hamster::CAutoPtr<const IVehicle,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<const IVehicle,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<const IVehicle,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<const IVehicle,int> *> rend();
	CAutoPtr<const IVehicle,int>& front();
	CAutoPtr<const IVehicle,int>& front();
	CAutoPtr<const IVehicle,int>& back();
	CAutoPtr<const IVehicle,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<const IVehicle,int>,6,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<const IVehicle,int>* erase();
	CAutoPtr<const IVehicle,int>* erase();
	void clear();
	CAutoPtr<const IVehicle,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<const IVehicle,int>* typed_array();
	CAutoPtr<const IVehicle,int>* typed_array();
	CAutoPtr<const IVehicle,int>* indexed_pointer();
	CAutoPtr<const IVehicle,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct non_zero_velocity {
	non_zero_velocity& operator=();
	non_zero_velocity();
	non_zero_velocity();
	bool operator()();
};

struct source_quad_exists {
private:
	litter_group_type *m_group_begin;
	litter_group_type *m_group_end;
	
public:
	source_quad_exists& operator=();
	source_quad_exists();
	source_quad_exists();
	bool operator()();
};

struct SHamsterObject_OnHeap<LitterManager,hamster::ESingletonType,ESingletonType_LitterManager,LitterManager> {
	SHamsterObject_OnHeap<LitterManager,hamster::ESingletonType,ESingletonType_LitterManager,LitterManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<LitterManager,hamster::ESingletonType,ESingletonType_LitterManager,LitterManager>,hamster::SHamsterObject_InCage<LitterManager,hamster::ESingletonType,ESingletonType_LitterManager,LitterManager,ECageType_End> > : SHamsterObject_OnHeap<LitterManager,hamster::ESingletonType,ESingletonType_LitterManager,LitterManager> {
};

struct CHamsterObject<LitterManager,hamster::ESingletonType,ESingletonType_LitterManager,LitterManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<LitterManager,hamster::ESingletonType,ESingletonType_LitterManager,LitterManager>,hamster::SHamsterObject_InCage<LitterManager,hamster::ESingletonType,ESingletonType_LitterManager,LitterManager,ECageType_End> > {
};

struct CSingleton<LitterManager,ESingletonType_LitterManager,ECageType_End> : CHamsterObject<LitterManager,hamster::ESingletonType,ESingletonType_LitterManager,LitterManager,ECageType_End> {
};

struct CAutoPtr<LitterManager,int> {
	LitterManager *m_pPointer;
	
	CAutoPtr<LitterManager,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<LitterManager,int>& operator=();
	LitterManager* operator->();
	LitterManager* operator LitterManager *();
	bool operator<();
};

struct generate_litter<litter_manager::no_distribution> {
private:
	litter_model_type *m_litter_models_begin;
	size_t m_num_litter_models;
	fixed_vector<litter_manager::static_litter_type,400,ri::fuz_container_failure_policy> &m_litter_container;
	no_distribution m_distributor;
	float m_density;
	
public:
	generate_litter<litter_manager::no_distribution>& operator=();
	generate_litter();
	generate_litter();
	void operator()();
};

struct generate_litter<litter_manager::left_distribution> {
private:
	litter_model_type *m_litter_models_begin;
	size_t m_num_litter_models;
	fixed_vector<litter_manager::static_litter_type,400,ri::fuz_container_failure_policy> &m_litter_container;
	left_distribution m_distributor;
	float m_density;
	
public:
	generate_litter<litter_manager::left_distribution>& operator=();
	generate_litter();
	generate_litter();
	void operator()();
};

struct generate_litter<litter_manager::right_distribution> {
private:
	litter_model_type *m_litter_models_begin;
	size_t m_num_litter_models;
	fixed_vector<litter_manager::static_litter_type,400,ri::fuz_container_failure_policy> &m_litter_container;
	right_distribution m_distributor;
	float m_density;
	
public:
	generate_litter<litter_manager::right_distribution>& operator=();
	generate_litter();
	generate_litter();
	void operator()();
};

struct generate_litter<litter_manager::left_and_right_distribution> {
private:
	litter_model_type *m_litter_models_begin;
	size_t m_num_litter_models;
	fixed_vector<litter_manager::static_litter_type,400,ri::fuz_container_failure_policy> &m_litter_container;
	left_and_right_distribution m_distributor;
	float m_density;
	
public:
	generate_litter<litter_manager::left_and_right_distribution>& operator=();
	generate_litter();
	generate_litter();
	void operator()();
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

list_entry<LitterDensityEvent> fuz_detail::event::list_entry<LitterDensityEvent>::end = {
	/* .next = */ &fuz_detail::event::list_entry<LitterDensityEvent>::end,
	/* .prev = */ &fuz_detail::event::list_entry<LitterDensityEvent>::end,
	/* .pmf = */ {
		/* .__delta = */ 0,
		/* .__index = */ -1,
		/* .__pfn_or_delta2 = */ {
			/* .__pfn = */ &fuz_detail::event::list_entry<LitterDensityEvent>::fuz_event_receiver_call,
			/* .__delta2 = */ 32064
		}
	}
};

list_entry<LifePlayerCreationEvent> fuz_detail::event::list_entry<LifePlayerCreationEvent>::end = {
	/* .next = */ &fuz_detail::event::list_entry<LifePlayerCreationEvent>::end,
	/* .prev = */ &fuz_detail::event::list_entry<LifePlayerCreationEvent>::end,
	/* .pmf = */ {
		/* .__delta = */ 0,
		/* .__index = */ -1,
		/* .__pfn_or_delta2 = */ {
			/* .__pfn = */ &fuz_detail::event::list_entry<LifePlayerCreationEvent>::fuz_event_receiver_call,
			/* .__delta2 = */ -3016
		}
	}
};

__vtbl_ptr_type attractor::AccessorObject<attractor::pred::AlwaysTrue> virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::AccessorObject<attractor::pred::AlwaysTrue>::AddResult,
		/* .__delta2 = */ -3864
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type LitterManager virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &LitterManager::~LitterManager,
		/* .__delta2 = */ -13768
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::CreateModule,
		/* .__delta2 = */ -17392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::DeleteModule,
		/* .__delta2 = */ -17376
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataManager::ModuleActive,
		/* .__delta2 = */ -31024
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataManager::ModuleInactive,
		/* .__delta2 = */ -31016
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type LitterManager::IChunkDataModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &LitterManager::RegisterData,
		/* .__delta2 = */ -32168
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataModule::RegisterData,
		/* .__delta2 = */ -28840
	},
	/* [3] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &LitterManager::UnRegisterData,
		/* .__delta2 = */ -30424
	},
	/* [4] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::AreYouDoneYet,
		/* .__delta2 = */ -72
	},
	/* [5] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::GetChunkID,
		/* .__delta2 = */ -17408
	},
	/* [6] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &LitterManager::~LitterManager,
		/* .__delta2 = */ -13768
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IChunkDataReceiverTemplate<IChunkDataModule>::IChunkDataModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ -4,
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
		/* .__pfn = */ &IChunkDataModule::RegisterData,
		/* .__delta2 = */ -28840
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [4] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::AreYouDoneYet,
		/* .__delta2 = */ -72
	},
	/* [5] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::GetChunkID,
		/* .__delta2 = */ -17408
	},
	/* [6] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::~IChunkDataReceiverTemplate,
		/* .__delta2 = */ -13512
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IChunkDataReceiverTemplate<IChunkDataModule> virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::~IChunkDataReceiverTemplate,
		/* .__delta2 = */ -13512
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::CreateModule,
		/* .__delta2 = */ -17392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::DeleteModule,
		/* .__delta2 = */ -17376
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataManager::ModuleActive,
		/* .__delta2 = */ -31024
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataManager::ModuleInactive,
		/* .__delta2 = */ -31016
	},
	/* [6] = */ {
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
CSingleton<LitterManager,ESingletonType_LitterManager,ECageType_End> g_cLitterManager;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

__vtbl_ptr_type IChunkDataModule virtual table[8] = {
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
		/* .__pfn = */ &IChunkDataModule::RegisterData,
		/* .__delta2 = */ -28840
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataModule::~IChunkDataModule,
		/* .__delta2 = */ -28008
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

LitterManager* LitterManager::LitterManager(int __in_chrg) {
	IChunkDataReceiverTemplate<IChunkDataModule> *this;
	IChunkDataManager *this;
	IInterface *this;
}

CAutoPtr<LitterManager,int> LitterManager::Initialise(MAv2ref spool_centre) {
	fixed_vector<litter_manager::static_litter_type,400,ri::fuz_container_failure_policy> *this;
	fixed_vector<litter_manager::static_litter_type,400,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_vector<litter_manager::moving_litter_type,30,ri::fuz_container_failure_policy> *this;
	fixed_vector<litter_manager::moving_litter_type,30,ri::fuz_container_failure_policy> *this;
	size_t size;
	LitterManager *pToCopy;
	LitterManager *from;
	LitterManager *p;
	LitterManager *from;
}

void LitterManager::Step(MAv2ref spool_centre) {
	int frame_number;
	vehicle_container_type vehicles;
	ptrdiff_t free_moving_litter_slots;
	CAutoPtr<IVehicle,int> piPlayerVehicle;
	AIFelonySystemChaseCarTypeEnum chase_car_type;
	uint32_t cop;
	CAutoPtr<AIChasePursuerClass,int> piPursuer;
	CAutoPtr<const IVehicle,int> *vehicle;
	size_t index;
	MAv4 vehicle_position;
	CAutoPtr<const IVehicle,int> *this;
	litter_group_type *group;
	litter_group_type *group_end;
	MAv4 vehicle_to_group;
	MAv4 *this;
	MAreal result;
	transform_static_litter_to_moving_litter transform;
	litter_is_undisturbed_by_vehicle undisturbed;
	static_litter_type *group_litter_begin;
	static_litter_type *group_litter_end;
	static_litter_type *disturbed_litter_begin;
	litter_group_type *group;
	litter_group_type *group;
	MAreal result;
	fixed_vector<litter_manager::static_litter_type,400,ri::fuz_container_failure_policy> *this;
	fixed_vector<litter_manager::static_litter_type,400,ri::fuz_container_failure_policy> *this;
	static_litter_type *__last;
	litter_is_undisturbed_by_vehicle __pred;
	fixed_vector<litter_manager::moving_litter_type,30,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<litter_manager::moving_litter_type,30,ri::fuz_container_failure_policy> *this;
	moving_litter_type *moving_iter;
	size_t index;
	litter_params_type &params;
	CAutoPtr<const IVehicle,int> *vehicle_iter;
	size_t index;
	float vehicle_speed;
	float radius_of_effect;
	float distance_to_litter;
	CAutoPtr<const IVehicle,int> *this;
	MAv4 *this;
	CAutoPtr<const IVehicle,int> *this;
	MAreal result;
	MAreal result;
	float radial_effect_value;
	MAm4 rotate;
	float &__b;
	MAreal s;
	MAreal dummy;
	MAreal dummy;
	size_t size;
	fixed_vector<litter_manager::moving_litter_type,30,ri::fuz_container_failure_policy> *this;
	fixed_vector<litter_manager::moving_litter_type,30,ri::fuz_container_failure_policy> *this;
	size_t index;
	moving_litter_type *moving_end;
	moving_litter_type *first_erased_object;
	transform_moving_litter_to_static_litter transform;
	litter_group_array *this;
	static_litter_container &static_litter_objects;
	MAv2 *this;
	MAv2 result;
	MAv2 *this;
	MAv2 result;
	MAv2ref centre;
	size_t index;
	moving_litter_type *__last;
	moving_litter_type *iter;
	moving_litter_type *begin;
	moving_litter_type *end;
	ptrdiff_t num_remove;
	moving_litter_type *to;
	moving_litter_type *from;
	size_t size;
	size_t size;
	size_t size;
	moving_litter_type *iter;
	litter_group_type *group;
	size_t index;
	size_t index;
	moving_litter_type *begin;
	moving_litter_type *end;
	ptrdiff_t num_remove;
	moving_litter_type *to;
	moving_litter_type *from;
	size_t size;
	size_t size;
	size_t size;
}

void LitterManager::Draw(CAutoPtr<IViewport_Draw,int> piViewport, MAm4ref camera) {
	SStaticInstance instance;
	BatchAddInstances batch;
	in_front_of_camera is_in_front_of_camera;
	float one_minus_step_fraction;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
	SStaticInstance &instance_to_fill;
	SStaticInstance *instance;
	int num_instances;
	MAm4ref camera;
	MAm4 *this;
	MAm4 *this;
	MAreal result;
	litter_group_type *group;
	static_litter_type *litter_iter;
	static_litter_type *litter_end;
	fixed_vector<litter_manager::static_litter_type,400,ri::fuz_container_failure_policy> *this;
	fixed_vector<litter_manager::static_litter_type,400,ri::fuz_container_failure_policy> *this;
	static_litter_type &litter;
	MAreal result;
	MAreal result;
	litter_group_type *this;
	float x;
	float z;
	MAreal z;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	uint128_t t1;
	MAv4 *this;
	MAv4 *this;
	moving_litter_type *litter_iter;
	size_t index;
	moving_litter_type &litter;
	MAv4 *this;
	MAreal result;
	MAreal s;
	MAreal dummy;
	MAv4 *this;
	MAm4 result;
}

void LitterManager::RegisterData(CFileChunker *piChunker, uint32_t chunk) {
	uint8_t *ptr;
	uint8_t count;
	size_t size;
	uint8_t model_index;
	uint8_t params_index;
	uint id;
	litter_params_type *params_in;
}

void LitterManager::GenerateLitter(Class &atlas, MAv2ref previous_spool_centre, MAv2ref spool_centre) {
	MAv2 spool_centre_diff;
	MAv2 litter_generation_centre;
	size_t num_free_group_slots;
	MAv2 *this;
	MAv2 &rhs;
	MAv2 result;
	MAv2 *this;
	MAv2 result;
	litter_group_array *this;
	source_quad_container source_quads;
	largest_face_attractor_collector collector;
	int spatial_unit_s;
	int spatial_unit_t;
	source_quad_type *source_begin;
	source_quad_type *source_end;
	uint128_t t2;
	uint128_t t1;
	AccessorObject<attractor::pred::AlwaysTrue> accessor;
	AccessorObject<attractor::pred::AlwaysTrue> *this;
	AccessorObjectBase *this;
	Class *this;
	MAv2ref spool_centre;
	size_t index;
	source_quad_type *end;
	ptrdiff_t num_remove;
	source_quad_type *to;
	source_quad_type *from;
	size_t size;
	size_t size;
	size_t size;
	litter_group_type *group;
	transform_source_quad_to_litter_group transform;
	fixed_vector<litter_manager::static_litter_type,400,ri::fuz_container_failure_policy> &litter_container;
	float density;
	float density;
	float density;
	float density;
	size_t size;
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

delete_group litter_manager::delete_group ri::for_each_if<litter_manager::litter_group_type *, litter_manager::delete_group, litter_manager::outside_circle>(litter_group_type *begin, litter_group_type *end, delete_group func, outside_circle pred) {
	outside_circle *this;
	MAv2 dir;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAv2 &rhs;
	MAv2 result;
}

moving_litter_type* litter_manager::moving_litter_type * __partition<litter_manager::moving_litter_type *, litter_manager::non_zero_velocity>(moving_litter_type *__first, moving_litter_type *__last, non_zero_velocity __pred) {
	moving_litter_type &obj;
	uint128_t t2;
	uint128_t t1;
	uint128_t resultI;
	uint64_t result64;
	moving_litter_type &obj;
	uint128_t t2;
	uint128_t t1;
	uint128_t resultI;
	uint64_t result64;
	moving_litter_type *__b;
	moving_litter_type *__b;
	moving_litter_type __tmp;
}

source_quad_type* litter_manager::source_quad_type * find_if<litter_manager::source_quad_type *, litter_manager::source_quad_exists>(source_quad_type *__first, source_quad_type *__last, source_quad_exists __pred) {
	ptrdiff_t __trip_count;
	source_quad_exists *this;
	source_quad_type &quad_t;
	MAreal dummy;
	MAv4 *this;
	litter_group_type *group;
	uint128_t tmp;
	uint64_t tmp64;
	uint64_t x80000000twice;
	source_quad_exists *this;
	source_quad_type &quad_t;
	MAreal dummy;
	MAv4 *this;
	litter_group_type *group;
	uint128_t tmp;
	uint64_t x80000000twice;
	source_quad_exists *this;
	source_quad_type &quad_t;
	MAreal dummy;
	MAv4 *this;
	litter_group_type *group;
	uint128_t tmp;
	uint64_t x80000000twice;
	source_quad_exists *this;
	source_quad_type &quad_t;
	MAreal dummy;
	MAv4 *this;
	litter_group_type *group;
	uint128_t tmp;
	uint64_t x80000000twice;
	source_quad_exists *this;
	source_quad_type &quad_t;
	MAreal dummy;
	MAv4 *this;
	litter_group_type *group;
	uint128_t tmp;
	uint64_t tmp64;
	uint64_t x80000000twice;
	source_quad_exists *this;
	source_quad_type &quad_t;
	MAreal dummy;
	MAv4 *this;
	litter_group_type *group;
	uint128_t tmp;
	uint64_t tmp64;
	uint64_t x80000000twice;
	source_quad_exists *this;
	source_quad_type &quad_t;
	MAreal dummy;
	MAv4 *this;
	litter_group_type *group;
	uint128_t tmp;
	uint64_t tmp64;
	uint64_t x80000000twice;
}

source_quad_type* litter_manager::source_quad_type * remove_copy_if<litter_manager::source_quad_type *, litter_manager::source_quad_type *, litter_manager::source_quad_exists>(source_quad_type *__first, source_quad_type *__last, source_quad_type *__result, source_quad_exists __pred) {
	source_quad_exists *this;
	source_quad_type &quad_t;
	MAreal dummy;
	MAv4 *this;
	litter_group_type *group;
	uint128_t tmp;
	uint64_t tmp64;
	uint64_t x80000000twice;
}

void litter_manager::generate_litter<litter_manager::no_distribution>::operator()(source_quad_type &source) {
	int num_litter_elements;
	static_litter_type obj;
	fixed_vector<litter_manager::static_litter_type,400,ri::fuz_container_failure_policy> *this;
	ptrdiff_t &__a;
	ptrdiff_t &__b;
	fixed_vector<litter_manager::static_litter_type,400,ri::fuz_container_failure_policy> *this;
	float u;
	float v;
	float angle;
	MAv4 litter_position;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	quad_type *this;
	MAreal dummy;
	MAv4 *this;
	MAint dummy;
	MAreal dummy;
	MAv4 *this;
	fixed_vector<litter_manager::static_litter_type,400,ri::fuz_container_failure_policy> *this;
	fixed_vector<litter_manager::static_litter_type,400,ri::fuz_container_failure_policy> *this;
}

void litter_manager::generate_litter<litter_manager::left_distribution>::operator()(source_quad_type &source) {
	int num_litter_elements;
	static_litter_type obj;
	fixed_vector<litter_manager::static_litter_type,400,ri::fuz_container_failure_policy> *this;
	ptrdiff_t &__a;
	ptrdiff_t &__b;
	fixed_vector<litter_manager::static_litter_type,400,ri::fuz_container_failure_policy> *this;
	float u;
	float v;
	float angle;
	MAv4 litter_position;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	quad_type *this;
	MAreal dummy;
	MAv4 *this;
	MAint dummy;
	MAreal dummy;
	MAv4 *this;
	fixed_vector<litter_manager::static_litter_type,400,ri::fuz_container_failure_policy> *this;
	fixed_vector<litter_manager::static_litter_type,400,ri::fuz_container_failure_policy> *this;
}

void litter_manager::generate_litter<litter_manager::right_distribution>::operator()(source_quad_type &source) {
	int num_litter_elements;
	static_litter_type obj;
	fixed_vector<litter_manager::static_litter_type,400,ri::fuz_container_failure_policy> *this;
	ptrdiff_t &__a;
	ptrdiff_t &__b;
	fixed_vector<litter_manager::static_litter_type,400,ri::fuz_container_failure_policy> *this;
	float u;
	float v;
	float angle;
	MAv4 litter_position;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	quad_type *this;
	MAreal dummy;
	MAv4 *this;
	MAint dummy;
	MAreal dummy;
	MAv4 *this;
	fixed_vector<litter_manager::static_litter_type,400,ri::fuz_container_failure_policy> *this;
	fixed_vector<litter_manager::static_litter_type,400,ri::fuz_container_failure_policy> *this;
}

void litter_manager::generate_litter<litter_manager::left_and_right_distribution>::operator()(source_quad_type &source) {
	int num_litter_elements;
	static_litter_type obj;
	fixed_vector<litter_manager::static_litter_type,400,ri::fuz_container_failure_policy> *this;
	ptrdiff_t &__a;
	ptrdiff_t &__b;
	fixed_vector<litter_manager::static_litter_type,400,ri::fuz_container_failure_policy> *this;
	float u;
	float v;
	float angle;
	MAv4 litter_position;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	quad_type *this;
	MAreal dummy;
	MAv4 *this;
	MAint dummy;
	MAreal dummy;
	MAv4 *this;
	fixed_vector<litter_manager::static_litter_type,400,ri::fuz_container_failure_policy> *this;
	fixed_vector<litter_manager::static_litter_type,400,ri::fuz_container_failure_policy> *this;
}

litter_group_type* litter_manager::litter_group_type * find_if<litter_manager::litter_group_type *, litter_manager::is_empty_group>(litter_group_type *__first, litter_group_type *__last, is_empty_group __pred) {
	ptrdiff_t __trip_count;
	litter_group_type &group;
	litter_group_type &group;
	litter_group_type &group;
	litter_group_type &group;
	litter_group_type &group;
	litter_group_type &group;
	litter_group_type &group;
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

void LitterManager::~LitterManager(int __in_chrg) {
	size_t size;
	size_t size;
	IChunkDataReceiverTemplate<IChunkDataModule> *this;
	IChunkDataManager *this;
	IInterface *this;
}

void MAm4::setXRotation(MAreal theta) {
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

void MAm4::setZRotation(MAreal theta) {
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

void MAm4::initFromQandV3(MAq &q, MAv3 v) {
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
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

void IChunkDataManager::ModuleActive() {}

void IChunkDataManager::ModuleInactive() {}

void IChunkDataModule::RegisterData() {}

void IChunkDataReceiverTemplate<IChunkDataModule>::~IChunkDataReceiverTemplate(int __in_chrg) {
	IChunkDataManager *this;
	IInterface *this;
}

uint32_t BatchAddInstances::SendBatch() {
	uint32_t num_instances;
	CAutoPtr<IViewport_Draw,int> *this;
}

void fuz::event_receiver<LitterManager, LitterDensityEvent>::fuz_event_receiver_call(LitterDensityEvent &r) {}

void fuz::event_receiver<LitterManager, LifePlayerCreationEvent>::fuz_event_receiver_call(LifePlayerCreationEvent &r) {}

void LitterManager::UnRegisterData() {
	size_t size;
}

char* LitterManager::GetLitterFilename() {}

void LitterManager::event(LitterDensityEvent &event) {}

void LitterManager::event(LifePlayerCreationEvent &event) {
	MAreal result;
	MAreal result;
	MAv2 result;
}

void LitterManager::GenerateLitter(MAv2ref previous_spool_centre, MAv2ref spool_centre) {}

void fuz_detail::event::list_entry<LitterDensityEvent>::fuz_event_receiver_call() {}

void void fuz_detail::event::register_receiver<LitterDensityEvent>(list_entry<LitterDensityEvent> &node) {}

void void fuz_detail::event::unregister_receiver<LitterDensityEvent>(list_entry<LitterDensityEvent> &node) {}

void fuz_detail::event::list_entry<LifePlayerCreationEvent>::fuz_event_receiver_call() {}

void void fuz_detail::event::register_receiver<LifePlayerCreationEvent>(list_entry<LifePlayerCreationEvent> &node) {}

void void fuz_detail::event::unregister_receiver<LifePlayerCreationEvent>(list_entry<LifePlayerCreationEvent> &node) {}

static_litter_type* litter_manager::static_litter_type * __partition<litter_manager::static_litter_type *, litter_manager::litter_is_undisturbed_by_vehicle>(static_litter_type *__first, static_litter_type *__last, litter_is_undisturbed_by_vehicle __pred) {
	static_litter_type *__b;
	static_litter_type *__b;
	static_litter_type __tmp;
}

step_moving_litter_object litter_manager::step_moving_litter_object for_each<litter_manager::moving_litter_type *, litter_manager::step_moving_litter_object>(moving_litter_type *__first, moving_litter_type *__last, step_moving_litter_object __f) {}

moving_litter_type* litter_manager::moving_litter_type * __partition<litter_manager::moving_litter_type *, litter_manager::litter_has_not_disappeared_through_ground>(moving_litter_type *__first, moving_litter_type *__last, litter_has_not_disappeared_through_ground __pred) {
	moving_litter_type *__b;
	moving_litter_type *__b;
	moving_litter_type __tmp;
}

ptrdiff_t iterator_traits<litter_manager::litter_group_type *>::difference_type count_if<litter_manager::litter_group_type *, litter_manager::is_empty_group>(litter_group_type *__first, litter_group_type *__last, is_empty_group __pred) {
	ptrdiff_t __n;
	litter_group_type &group;
}

collect_road_quads litter_manager::collect_road_quads ri::for_each_if<AI::Atlas::SpatialUnit::RoadIteratorClass, litter_manager::collect_road_quads, litter_manager::is_littered_road>(RoadIteratorClass begin, RoadIteratorClass end, collect_road_quads func, is_littered_road pred) {
	RoadIteratorClass *this;
	RoadIteratorClass &rhs;
	Class &ref;
	RoadIteratorClass *this;
	RoadIteratorClass returnValue;
	Class &road;
}

source_quad_type* litter_manager::source_quad_type * remove_if<litter_manager::source_quad_type *, litter_manager::source_quad_exists>(source_quad_type *__first, source_quad_type *__last, source_quad_exists __pred) {
	source_quad_type *__last;
	source_quad_exists __pred;
}

generate_litter<litter_manager::no_distribution> litter_manager::generate_litter<litter_manager::no_distribution> ri::for_each_if<litter_manager::source_quad_type *, litter_manager::generate_litter<litter_manager::no_distribution>, litter_manager::has_distribution_type>(source_quad_type *begin, source_quad_type *end, generate_litter<litter_manager::no_distribution> func, has_distribution_type pred) {}

generate_litter<litter_manager::left_distribution> litter_manager::generate_litter<litter_manager::left_distribution> ri::for_each_if<litter_manager::source_quad_type *, litter_manager::generate_litter<litter_manager::left_distribution>, litter_manager::has_distribution_type>(source_quad_type *begin, source_quad_type *end, generate_litter<litter_manager::left_distribution> func, has_distribution_type pred) {}

generate_litter<litter_manager::right_distribution> litter_manager::generate_litter<litter_manager::right_distribution> ri::for_each_if<litter_manager::source_quad_type *, litter_manager::generate_litter<litter_manager::right_distribution>, litter_manager::has_distribution_type>(source_quad_type *begin, source_quad_type *end, generate_litter<litter_manager::right_distribution> func, has_distribution_type pred) {}

generate_litter<litter_manager::left_and_right_distribution> litter_manager::generate_litter<litter_manager::left_and_right_distribution> ri::for_each_if<litter_manager::source_quad_type *, litter_manager::generate_litter<litter_manager::left_and_right_distribution>, litter_manager::has_distribution_type>(source_quad_type *begin, source_quad_type *end, generate_litter<litter_manager::left_and_right_distribution> func, has_distribution_type pred) {}

void attractor::AccessorObject<attractor::pred::AlwaysTrue>::AddResult(Base &attractor, float distSq) {}

CAutoPtr<IChunkDataModule,int> IChunkDataReceiverTemplate<IChunkDataModule>::CreateModule() {}

void IChunkDataReceiverTemplate<IChunkDataModule>::DeleteModule() {}

bool IChunkDataReceiverTemplate<IChunkDataModule>::AreYouDoneYet() {}

uint32 IChunkDataReceiverTemplate<IChunkDataModule>::GetChunkID() {
	CChunkDataReceiver *this;
}

creator_function_return_type hamster::CHamsterObjectCreator<LitterManager, LitterManager>::Create() {}

void IChunkDataModule::~IChunkDataModule(int __in_chrg) {
	SDataModule *this;
}

bool litter_manager::litter_has_not_disappeared_through_ground::operator()(moving_litter_type &litter) {
	MAv4 position;
	litter_group_type *this;
	float x;
	float z;
	MAreal z;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_LitterManager_LitterManager.cppwQaaaa() {}
