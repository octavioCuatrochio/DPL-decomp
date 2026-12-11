// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_DELETE_GROUP_H
#define PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_DELETE_GROUP_H

struct delete_group {
private:
	litter_group_array &m_groups;
	static_litter_container &m_static_litter_objects;
	moving_litter_container &m_moving_litter_objects;
	
public:
	delete_group& operator=();
	delete_group();
	delete_group();
	void operator()(litter_group_type &group);
};

struct is_of_group {
	litter_group_type *m_group;
	
	is_of_group& operator=();
	is_of_group();
	is_of_group();
	bool operator()();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

moving_litter_type* litter_manager::moving_litter_type * find_if<litter_manager::moving_litter_type *, litter_manager::is_of_group>(moving_litter_type *__first, moving_litter_type *__last, is_of_group __pred);
moving_litter_type* litter_manager::moving_litter_type * remove_if<litter_manager::moving_litter_type *, litter_manager::is_of_group>(moving_litter_type *__first, moving_litter_type *__last, is_of_group __pred);

#endif // PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_DELETE_GROUP_H
