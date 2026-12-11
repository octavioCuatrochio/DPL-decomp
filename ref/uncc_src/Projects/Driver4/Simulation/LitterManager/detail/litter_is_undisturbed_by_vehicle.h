// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_LITTER_IS_UNDISTURBED_BY_VEHICLE_H
#define PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_LITTER_IS_UNDISTURBED_BY_VEHICLE_H

struct litter_is_undisturbed_by_vehicle {
	MAv4 m_vehicle_position;
	float m_vehicle_speed_squared;
	litter_group_type *m_group;
	
	litter_is_undisturbed_by_vehicle& operator=();
	litter_is_undisturbed_by_vehicle();
	litter_is_undisturbed_by_vehicle();
	bool operator()(static_litter_type &litter);
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void _GLOBAL_$I$z__Projects_Driver4_Simulation_LitterManager_detail_litter_is_undisturbed_by_vehicle.cppwLaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_LITTER_IS_UNDISTURBED_BY_VEHICLE_H
