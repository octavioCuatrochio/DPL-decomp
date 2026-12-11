// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARCOORDINATOR_AICOPCARCOORDINATORBEHAVIOURS_AICOPCARCOORDINATORBEHAVIOURPARSER_AICOPCARCOORDINATORBEHAVIOURPARSER_H
#define PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARCOORDINATOR_AICOPCARCOORDINATORBEHAVIOURS_AICOPCARCOORDINATORBEHAVIOURPARSER_AICOPCARCOORDINATORBEHAVIOURPARSER_H

struct AICopCarCoordinatorBehaviourParserClass {
private:
	AICopCarCoordinatorBehaviourPlanLibraryClass m_TheBehaviourPlanLibrary;
	AICopCarCoordinatorBehaviourStrategyLibraryClass m_TheBehaviourStrategyLibrary;
	AICopCarCoordinatorSatelliteLibraryClass m_TheSatellitesLibrary;
	
public:
	AICopCarCoordinatorBehaviourParserClass& operator=();
	AICopCarCoordinatorBehaviourParserClass();
	AICopCarCoordinatorBehaviourParserClass();
	AICopCarCoordinatorBehaviourPlanLibraryClass* GetBehaviourPlanLibraryPtr();
	AICopCarCoordinatorBehaviourStrategyLibraryClass* GetBehaviourStrategyLibraryPtr();
	void ParseBehaviour(AICopCarCoordinatorSatelliteEnum currentSatellite, AICopCarCoordinatorBehaviourClass &inBehaviour, AICopCarCoordinatorBehaviourScriptClass &outBehaviourScript);
	void ParseStrategy(AICopCarCoordinatorBehaviourStrategyEnum inStrategyEnum, AICopCarCoordinatorBehaviourDirectionEnum inBehaviourDirection, AICopCarCoordinatorBehaviourStrengthEnum inBehaviourStrength, AICopCarCoordinatorBehaviourDurationEnum inBehaviourDuration, AICopCarCoordinatorBehaviourRepetitionEnum inBehaviourRepetition, fixed_list<AICopCarCoordinatorBehaviourClass,3,ri::fuz_container_failure_policy> &outBehaviourList);
};

enum AICopCarCoordinatorBehaviourStrategyEnum {
	E_STYPE_ZEROCAR_WAIT = 0,
	E_STYPE_ONECAR_RAM = 1,
	E_STYPE_ONECAR_FISHTAIL = 2,
	E_STYPE_ONECAR_BROADSIDE = 3,
	E_STYPE_ONECAR_CUTUP = 4,
	E_STYPE_ONECAR_HEADOFF = 5,
	E_STYPE_TWOCAR_DOUBLE_CUTUP = 6,
	E_STYPE_TWOCAR_DOUBLE_HEADOFF = 7,
	E_STYPE_TWOCAR_DOUBLE_HB_BLOCK = 8,
	E_STYPE_TWOCAR_SPIN = 9,
	E_STYPE_NUM_OF = 10,
	E_STYPE_NONE = 11
};

struct fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[24];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static AICopCarCoordinatorBehaviourClass& get_node_value(/* parameters unknown */);
	static AICopCarCoordinatorBehaviourClass& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<AICopCarCoordinatorBehaviourClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<AICopCarCoordinatorBehaviourClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<AICopCarCoordinatorBehaviourClass,3,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<AICopCarCoordinatorBehaviourClass,3,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	AICopCarCoordinatorBehaviourClass& front();
	AICopCarCoordinatorBehaviourClass& front();
	AICopCarCoordinatorBehaviourClass& back();
	AICopCarCoordinatorBehaviourClass& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<AICopCarCoordinatorBehaviourClass,3,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_node<AICopCarCoordinatorSatelliteEnum,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	AICopCarCoordinatorSatelliteEnum value;
};

extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARCOORDINATOR_AICOPCARCOORDINATORBEHAVIOURS_AICOPCARCOORDINATORBEHAVIOURPARSER_AICOPCARCOORDINATORBEHAVIOURPARSER_H
