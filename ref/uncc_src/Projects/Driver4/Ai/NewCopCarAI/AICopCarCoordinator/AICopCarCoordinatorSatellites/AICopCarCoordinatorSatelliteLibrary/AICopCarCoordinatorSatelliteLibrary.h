// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARCOORDINATOR_AICOPCARCOORDINATORSATELLITES_AICOPCARCOORDINATORSATELLITELIBRARY_AICOPCARCOORDINATORSATELLITELIBRARY_H
#define PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARCOORDINATOR_AICOPCARCOORDINATORSATELLITES_AICOPCARCOORDINATORSATELLITELIBRARY_AICOPCARCOORDINATORSATELLITELIBRARY_H

enum AICopCarCoordinatorSatelliteEnum {
	E_SAT_BEHIND_LEFT = 0,
	E_SAT_BEHIND_WITH = 1,
	E_SAT_BEHIND_RIGHT = 2,
	E_SAT_BEHIND_OVERLAP_LEFT = 3,
	E_SAT_BEHIND_OVERLAP_WITH = 4,
	E_SAT_BEHIND_OVERLAP_RIGHT = 5,
	E_SAT_WITH_LEFT = 6,
	E_SAT_WITH_WITH = 7,
	E_SAT_WITH_RIGHT = 8,
	E_SAT_AHEAD_OVERLAP_LEFT = 9,
	E_SAT_AHEAD_OVERLAP_WITH = 10,
	E_SAT_AHEAD_OVERLAP_RIGHT = 11,
	E_SAT_AHEAD_LEFT = 12,
	E_SAT_AHEAD_WITH = 13,
	E_SAT_AHEAD_RIGHT = 14,
	E_SAT_NUM_OF = 15,
	E_SAT_NONE = 16
};

struct AICopCarCoordinatorSatelliteLibraryClass {
private:
	static float AICopCarCoordinatorSatelliteLevelValuesArray[5];
	static float AICopCarCoordinatorSatelliteOffsetValuesArray[3];
	static AICopCarCoordinatorSatelliteClass AICopCarCoordinatorSatelliteLibraryArray[15];
	
public:
	AICopCarCoordinatorSatelliteLibraryClass& operator=();
	AICopCarCoordinatorSatelliteLibraryClass();
	AICopCarCoordinatorSatelliteLibraryClass();
	AICopCarCoordinatorSatelliteLevelEnum GetSatelliteLevelFromSatellite();
	AICopCarCoordinatorSatelliteOffsetEnum GetSatelliteOffsetFromSatellite();
	MAreal GetSatelliteLevelValueFromSatellite();
	MAreal GetSatelliteOffsetValueFromSatellite();
	MAreal GetSatelliteLevelValueFromSatelliteLevel();
	MAreal GetSatelliteOffsetValueFromSatelliteOffset();
	AICopCarCoordinatorSatelliteEnum GetSatelliteFromSatelliteLevelAndOffset(AICopCarCoordinatorSatelliteLevelEnum satelliteLevelEnum, AICopCarCoordinatorSatelliteOffsetEnum satelliteOffsetEnum);
	void GenerateSatelliteManouvreList(AICopCarCoordinatorSatelliteEnum startSatelliteEnum, AICopCarCoordinatorSatelliteEnum endSatelliteEnum, fixed_list<AICopCarCoordinatorSatelliteEnum,6,ri::fuz_container_failure_policy> &outSatelliteList);
};

struct fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[18];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static AICopCarCoordinatorSatelliteEnum& get_node_value(/* parameters unknown */);
	static AICopCarCoordinatorSatelliteEnum& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<AICopCarCoordinatorSatelliteEnum,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<AICopCarCoordinatorSatelliteEnum,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<AICopCarCoordinatorSatelliteEnum,6,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<AICopCarCoordinatorSatelliteEnum,6,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	AICopCarCoordinatorSatelliteEnum& front();
	AICopCarCoordinatorSatelliteEnum& front();
	AICopCarCoordinatorSatelliteEnum& back();
	AICopCarCoordinatorSatelliteEnum& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<AICopCarCoordinatorSatelliteEnum,6,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	void remove();
	void reverse();
	void splice();
private:
	fixed_list_node_pointers* get_front_ptr();
	void set_front_ptr();
	fixed_list_node_pointers* get_back_ptr();
	void set_back_ptr();
	fixed_list_node_pointers* get_end_ptr();
	fixed_list_node_pointers* get_end_ptr();
	void construct();
	static void validate_container_full(/* parameters unknown */);
};

extern float AICopCarCoordinatorSatelliteLibraryClass::AICopCarCoordinatorSatelliteLevelValuesArray[5];
extern float AICopCarCoordinatorSatelliteLibraryClass::AICopCarCoordinatorSatelliteOffsetValuesArray[3];
extern AICopCarCoordinatorSatelliteClass AICopCarCoordinatorSatelliteLibraryClass::AICopCarCoordinatorSatelliteLibraryArray[15];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AICopCarCoordinator_AICopCarCoordinatorSatellites_AICopCarCoordinatorSatelliteLibrary_AICopCarCoordinatorSatelliteLibrary.cppxKaaaa();

#endif // PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARCOORDINATOR_AICOPCARCOORDINATORSATELLITES_AICOPCARCOORDINATORSATELLITELIBRARY_AICOPCARCOORDINATORSATELLITELIBRARY_H
