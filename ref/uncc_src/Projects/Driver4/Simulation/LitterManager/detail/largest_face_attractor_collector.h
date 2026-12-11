// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_LARGEST_FACE_ATTRACTOR_COLLECTOR_H
#define PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_LARGEST_FACE_ATTRACTOR_COLLECTOR_H

typedef fixed_vector<litter_manager::source_quad_type,60,ri::fuz_container_failure_policy> source_quad_container;

struct largest_face_attractor_collector : ICollector {
private:
	source_quad_container &m_source_quads;
	
public:
	largest_face_attractor_collector& operator=();
	largest_face_attractor_collector(source_quad_container &source_quads);
	/* vtable[1] */ virtual largest_face_attractor_collector(largest_face_attractor_collector*, int, void);
	largest_face_attractor_collector();
	/* vtable[2] */ virtual void AddResult(Base &base);
};

struct fixed_vector<litter_manager::source_quad_type,60,ri::fuz_container_failure_policy> {
private:
	a16 m_array[300];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<litter_manager::source_quad_type,60,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	source_quad_type& at();
	source_quad_type& at();
	source_quad_type& operator[]();
	source_quad_type& operator[]();
	source_quad_type* begin();
	source_quad_type* begin();
	source_quad_type* end();
	source_quad_type* end();
	reverse_iterator<litter_manager::source_quad_type *> rbegin();
	reverse_iterator<const litter_manager::source_quad_type *> rbegin();
	reverse_iterator<litter_manager::source_quad_type *> rend();
	reverse_iterator<const litter_manager::source_quad_type *> rend();
	source_quad_type& front();
	source_quad_type& front();
	source_quad_type& back();
	source_quad_type& back();
	void push_back();
	void pop_back();
	fixed_vector<litter_manager::source_quad_type,60,ri::fuz_container_failure_policy>& operator=();
	void assign();
	source_quad_type* erase();
	source_quad_type* erase();
	void clear();
	source_quad_type* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	source_quad_type* typed_array();
	source_quad_type* typed_array();
	source_quad_type* indexed_pointer();
	source_quad_type* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

extern __vtbl_ptr_type litter_manager::largest_face_attractor_collector virtual table[4];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void litter_manager::largest_face_attractor_collector::~largest_face_attractor_collector(int __in_chrg);

#endif // PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_LARGEST_FACE_ATTRACTOR_COLLECTOR_H
