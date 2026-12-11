// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_LITTERMANAGER_H
#define PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_LITTERMANAGER_H

typedef int ptrdiff_t;

struct litter_group_type {
	MAv4 normal;
	MAv4 centre_position;
	float radius_squared;
	uint16_t first_static_litter_element;
	uint16_t num_total_litter_elements;
	uint16_t num_static_litter_elements;
	uint16_t num_moving_litter_elements;
	
	litter_group_type& operator=();
	litter_group_type();
	litter_group_type();
	float get_height();
};

struct litter_group_array {
private:
	litter_group_type m_groups[60];
	
public:
	litter_group_array& operator=();
	litter_group_array();
	litter_group_array();
	litter_group_type* begin();
	litter_group_type* end();
};

struct moving_litter_type {
	MAv4 position;
	MAq rotation;
	MAq rotational_velocity;
	MAv4 velocity;
	litter_group_type *group;
	litter_model_type *model;
};

typedef fixed_vector<litter_manager::moving_litter_type,30,ri::fuz_container_failure_policy> moving_litter_container;

struct static_litter_type {
	MAv4 rotation_z;
	float x;
	float z;
	litter_model_type *model;
};

typedef fixed_vector<litter_manager::static_litter_type,400,ri::fuz_container_failure_policy> static_litter_container;

struct list_entry<LitterDensityEvent> {
	list_entry<LitterDensityEvent> *next;
	list_entry<LitterDensityEvent> *prev;
	struct {
		short int __delta;
		short int __index;
		union {
			void (*__pfn)();
			short int __delta2;
		} __pfn_or_delta2;
	} pmf;
	static list_entry<LitterDensityEvent> end;
	
	list_entry<LitterDensityEvent>& operator=();
	list_entry();
	list_entry();
	void fuz_event_receiver_call();
};

struct event_receiver<LitterManager,LitterDensityEvent> {
private:
	list_entry<LitterDensityEvent> m_fuz_event_list_entry;
	
public:
	event_receiver<LitterManager,LitterDensityEvent>& operator=();
	event_receiver();
	event_receiver();
	event_receiver(event_receiver<LitterManager,LitterDensityEvent>*, int, void);
private:
	void fuz_event_receiver_call();
};

struct list_entry<LifePlayerCreationEvent> {
	list_entry<LifePlayerCreationEvent> *next;
	list_entry<LifePlayerCreationEvent> *prev;
	struct {
		short int __delta;
		short int __index;
		union {
			void (*__pfn)();
			short int __delta2;
		} __pfn_or_delta2;
	} pmf;
	static list_entry<LifePlayerCreationEvent> end;
	
	list_entry<LifePlayerCreationEvent>& operator=();
	list_entry();
	list_entry();
	void fuz_event_receiver_call();
};

struct event_receiver<LitterManager,LifePlayerCreationEvent> {
private:
	list_entry<LifePlayerCreationEvent> m_fuz_event_list_entry;
	
public:
	event_receiver<LitterManager,LifePlayerCreationEvent>& operator=();
	event_receiver();
	event_receiver();
	event_receiver(event_receiver<LitterManager,LifePlayerCreationEvent>*, int, void);
private:
	void fuz_event_receiver_call();
};

struct fixed_vector<litter_manager::static_litter_type,400,ri::fuz_container_failure_policy> {
private:
	a16 m_array[800];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<litter_manager::static_litter_type,400,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	static_litter_type& at();
	static_litter_type& at();
	static_litter_type& operator[]();
	static_litter_type& operator[]();
	static_litter_type* begin();
	static_litter_type* begin();
	static_litter_type* end();
	static_litter_type* end();
	reverse_iterator<litter_manager::static_litter_type *> rbegin();
	reverse_iterator<const litter_manager::static_litter_type *> rbegin();
	reverse_iterator<litter_manager::static_litter_type *> rend();
	reverse_iterator<const litter_manager::static_litter_type *> rend();
	static_litter_type& front();
	static_litter_type& front();
	static_litter_type& back();
	static_litter_type& back();
	void push_back();
	void pop_back();
	fixed_vector<litter_manager::static_litter_type,400,ri::fuz_container_failure_policy>& operator=();
	void assign();
	static_litter_type* erase();
	static_litter_type* erase();
	void clear();
	static_litter_type* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	static_litter_type* typed_array();
	static_litter_type* typed_array();
	static_litter_type* indexed_pointer();
	static_litter_type* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct fixed_vector<litter_manager::moving_litter_type,30,ri::fuz_container_failure_policy> {
private:
	a16 m_array[150];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<litter_manager::moving_litter_type,30,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	moving_litter_type& at();
	moving_litter_type& at();
	moving_litter_type& operator[]();
	moving_litter_type& operator[]();
	moving_litter_type* begin();
	moving_litter_type* begin();
	moving_litter_type* end();
	moving_litter_type* end();
	reverse_iterator<litter_manager::moving_litter_type *> rbegin();
	reverse_iterator<const litter_manager::moving_litter_type *> rbegin();
	reverse_iterator<litter_manager::moving_litter_type *> rend();
	reverse_iterator<const litter_manager::moving_litter_type *> rend();
	moving_litter_type& front();
	moving_litter_type& front();
	moving_litter_type& back();
	moving_litter_type& back();
	void push_back();
	void pop_back();
	fixed_vector<litter_manager::moving_litter_type,30,ri::fuz_container_failure_policy>& operator=();
	void assign();
	moving_litter_type* erase();
	moving_litter_type* erase();
	void clear();
	moving_litter_type* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	moving_litter_type* typed_array();
	moving_litter_type* typed_array();
	moving_litter_type* indexed_pointer();
	moving_litter_type* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct LitterManager : IChunkDataReceiverTemplate<IChunkDataModule>, event_receiver<LitterManager,LitterDensityEvent>, event_receiver<LitterManager,LifePlayerCreationEvent> {
private:
	static_litter_container m_static_litter_objects;
	moving_litter_container m_moving_litter_objects;
	litter_group_array m_groups;
	float m_density;
	MAv2 m_previous_spool_centre;
	
public:
	LitterManager& operator=();
	LitterManager(int __in_chrg);
	/* vtable[1] */ virtual LitterManager(LitterManager*, int, void);
	LitterManager();
	CAutoPtr<LitterManager,int> Initialise(MAv2ref spool_centre);
	void Step(MAv2ref spool_centre);
	void Draw(CAutoPtr<IViewport_Draw,int> piViewport, MAm4ref camera);
	void SetDensity();
	/* vtable[1] */ virtual void RegisterData(CFileChunker *piChunker, uint32_t chunk);
	/* vtable[3] */ virtual void UnRegisterData();
	char* GetLitterFilename();
	void event(LifePlayerCreationEvent &event);
	void event();
private:
	void GenerateLitter(MAv2ref previous_spool_centre, MAv2ref spool_centre);
	void GenerateLitter();
};

struct LifePlayerCreationEvent {
	MAv4 position;
};

struct LitterDensityEvent {
	float density;
};

struct BatchAddInstances {
private:
	CAutoPtr<IViewport_Draw,int> m_viewport;
	uint32_t m_num_instances;
	
public:
	BatchAddInstances& operator=();
	BatchAddInstances();
	BatchAddInstances();
	BatchAddInstances();
	BatchAddInstances(BatchAddInstances*, int, void);
	uint32_t SendBatch();
	SStaticInstance& GetInstance();
};

enum distribution_enum {
	distribution_none = 0,
	distribution_left = 1,
	distribution_right = 2,
	distribution_left_and_right = 3
};

struct quad_type {
	MAv4 m_corner1;
	MAv4 m_corner1_to_2;
	MAv4 m_corner4_to_3;
	MAv4 m_corner1_to_4;
	
	quad_type& operator=();
	quad_type();
	quad_type();
	MAv4 get_position();
};

struct source_quad_type {
	quad_type quad_t;
	distribution_enum distribution;
	int first_litter_index;
	int num_litter_elements;
};

struct outside_circle {
private:
	MAv2 m_centre;
	float m_radius_squared;
	
public:
	outside_circle& operator=();
	outside_circle();
	outside_circle();
	outside_circle();
	bool operator()();
	bool operator()();
	bool operator()();
	bool operator()();
	bool operator()();
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern list_entry<LitterDensityEvent> fuz_detail::event::list_entry<LitterDensityEvent>::end;
extern list_entry<LifePlayerCreationEvent> fuz_detail::event::list_entry<LifePlayerCreationEvent>::end;
extern __vtbl_ptr_type attractor::AccessorObject<attractor::pred::AlwaysTrue> virtual table[3];
extern __vtbl_ptr_type LitterManager virtual table[7];
extern __vtbl_ptr_type LitterManager::IChunkDataModule virtual table[8];
extern __vtbl_ptr_type IChunkDataReceiverTemplate<IChunkDataModule>::IChunkDataModule virtual table[8];
extern __vtbl_ptr_type IChunkDataReceiverTemplate<IChunkDataModule> virtual table[7];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<LitterManager,ESingletonType_LitterManager,ECageType_End> g_cLitterManager;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern __vtbl_ptr_type IChunkDataModule virtual table[8];

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
delete_group litter_manager::delete_group ri::for_each_if<litter_manager::litter_group_type *, litter_manager::delete_group, litter_manager::outside_circle>(litter_group_type *begin, litter_group_type *end, delete_group func, outside_circle pred);
moving_litter_type* litter_manager::moving_litter_type * __partition<litter_manager::moving_litter_type *, litter_manager::non_zero_velocity>(moving_litter_type *__first, moving_litter_type *__last, non_zero_velocity __pred);
source_quad_type* litter_manager::source_quad_type * find_if<litter_manager::source_quad_type *, litter_manager::source_quad_exists>(source_quad_type *__first, source_quad_type *__last, source_quad_exists __pred);
source_quad_type* litter_manager::source_quad_type * remove_copy_if<litter_manager::source_quad_type *, litter_manager::source_quad_type *, litter_manager::source_quad_exists>(source_quad_type *__first, source_quad_type *__last, source_quad_type *__result, source_quad_exists __pred);
void litter_manager::generate_litter<litter_manager::no_distribution>::operator()(source_quad_type &source);
void litter_manager::generate_litter<litter_manager::left_distribution>::operator()(source_quad_type &source);
void litter_manager::generate_litter<litter_manager::right_distribution>::operator()(source_quad_type &source);
void litter_manager::generate_litter<litter_manager::left_and_right_distribution>::operator()(source_quad_type &source);
litter_group_type* litter_manager::litter_group_type * find_if<litter_manager::litter_group_type *, litter_manager::is_empty_group>(litter_group_type *__first, litter_group_type *__last, is_empty_group __pred);
void LitterManager::~LitterManager(int __in_chrg);
void IChunkDataReceiverTemplate<IChunkDataModule>::~IChunkDataReceiverTemplate(int __in_chrg);
void fuz::event_receiver<LitterManager, LitterDensityEvent>::fuz_event_receiver_call(LitterDensityEvent &r);
void fuz::event_receiver<LitterManager, LifePlayerCreationEvent>::fuz_event_receiver_call(LifePlayerCreationEvent &r);
void void fuz_detail::event::register_receiver<LitterDensityEvent>(list_entry<LitterDensityEvent> &node);
void void fuz_detail::event::unregister_receiver<LitterDensityEvent>(list_entry<LitterDensityEvent> &node);
void void fuz_detail::event::register_receiver<LifePlayerCreationEvent>(list_entry<LifePlayerCreationEvent> &node);
void void fuz_detail::event::unregister_receiver<LifePlayerCreationEvent>(list_entry<LifePlayerCreationEvent> &node);
static_litter_type* litter_manager::static_litter_type * __partition<litter_manager::static_litter_type *, litter_manager::litter_is_undisturbed_by_vehicle>(static_litter_type *__first, static_litter_type *__last, litter_is_undisturbed_by_vehicle __pred);
step_moving_litter_object litter_manager::step_moving_litter_object for_each<litter_manager::moving_litter_type *, litter_manager::step_moving_litter_object>(moving_litter_type *__first, moving_litter_type *__last, step_moving_litter_object __f);
moving_litter_type* litter_manager::moving_litter_type * __partition<litter_manager::moving_litter_type *, litter_manager::litter_has_not_disappeared_through_ground>(moving_litter_type *__first, moving_litter_type *__last, litter_has_not_disappeared_through_ground __pred);
ptrdiff_t iterator_traits<litter_manager::litter_group_type *>::difference_type count_if<litter_manager::litter_group_type *, litter_manager::is_empty_group>(litter_group_type *__first, litter_group_type *__last, is_empty_group __pred);
collect_road_quads litter_manager::collect_road_quads ri::for_each_if<AI::Atlas::SpatialUnit::RoadIteratorClass, litter_manager::collect_road_quads, litter_manager::is_littered_road>(RoadIteratorClass begin, RoadIteratorClass end, collect_road_quads func, is_littered_road pred);
source_quad_type* litter_manager::source_quad_type * remove_if<litter_manager::source_quad_type *, litter_manager::source_quad_exists>(source_quad_type *__first, source_quad_type *__last, source_quad_exists __pred);
generate_litter<litter_manager::no_distribution> litter_manager::generate_litter<litter_manager::no_distribution> ri::for_each_if<litter_manager::source_quad_type *, litter_manager::generate_litter<litter_manager::no_distribution>, litter_manager::has_distribution_type>(source_quad_type *begin, source_quad_type *end, generate_litter<litter_manager::no_distribution> func, has_distribution_type pred);
generate_litter<litter_manager::left_distribution> litter_manager::generate_litter<litter_manager::left_distribution> ri::for_each_if<litter_manager::source_quad_type *, litter_manager::generate_litter<litter_manager::left_distribution>, litter_manager::has_distribution_type>(source_quad_type *begin, source_quad_type *end, generate_litter<litter_manager::left_distribution> func, has_distribution_type pred);
generate_litter<litter_manager::right_distribution> litter_manager::generate_litter<litter_manager::right_distribution> ri::for_each_if<litter_manager::source_quad_type *, litter_manager::generate_litter<litter_manager::right_distribution>, litter_manager::has_distribution_type>(source_quad_type *begin, source_quad_type *end, generate_litter<litter_manager::right_distribution> func, has_distribution_type pred);
generate_litter<litter_manager::left_and_right_distribution> litter_manager::generate_litter<litter_manager::left_and_right_distribution> ri::for_each_if<litter_manager::source_quad_type *, litter_manager::generate_litter<litter_manager::left_and_right_distribution>, litter_manager::has_distribution_type>(source_quad_type *begin, source_quad_type *end, generate_litter<litter_manager::left_and_right_distribution> func, has_distribution_type pred);
void attractor::AccessorObject<attractor::pred::AlwaysTrue>::AddResult(Base &attractor, float distSq);
creator_function_return_type hamster::CHamsterObjectCreator<LitterManager, LitterManager>::Create();
void IChunkDataModule::~IChunkDataModule(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Simulation_LitterManager_LitterManager.cppwQaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_LITTERMANAGER_H
