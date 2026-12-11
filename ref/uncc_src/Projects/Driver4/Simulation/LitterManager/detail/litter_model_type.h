// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_LITTER_MODEL_TYPE_H
#define PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_LITTER_MODEL_TYPE_H

struct litter_model_type {
	PI_MODEL_HANDLE handle;
	litter_params_type *params;
};

struct fixed_vector<litter_manager::litter_model_type,9,ri::fuz_container_failure_policy> {
private:
	a4 m_array[18];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<litter_manager::litter_model_type,9,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	litter_model_type& at();
	litter_model_type& at();
	litter_model_type& operator[]();
	litter_model_type& operator[]();
	litter_model_type* begin();
	litter_model_type* begin();
	litter_model_type* end();
	litter_model_type* end();
	reverse_iterator<litter_manager::litter_model_type *> rbegin();
	reverse_iterator<const litter_manager::litter_model_type *> rbegin();
	reverse_iterator<litter_manager::litter_model_type *> rend();
	reverse_iterator<const litter_manager::litter_model_type *> rend();
	litter_model_type& front();
	litter_model_type& front();
	litter_model_type& back();
	litter_model_type& back();
	void push_back();
	void pop_back();
	fixed_vector<litter_manager::litter_model_type,9,ri::fuz_container_failure_policy>& operator=();
	void assign();
	litter_model_type* erase();
	litter_model_type* erase();
	void clear();
	litter_model_type* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	litter_model_type* typed_array();
	litter_model_type* typed_array();
	litter_model_type* indexed_pointer();
	litter_model_type* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

extern fixed_vector<litter_manager::litter_model_type,9,ri::fuz_container_failure_policy> litter_manager::g_litter_models;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void _GLOBAL_$I$z__Projects_Driver4_Simulation_LitterManager_detail_litter_model_type.cpp3Jaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_LITTER_MODEL_TYPE_H
