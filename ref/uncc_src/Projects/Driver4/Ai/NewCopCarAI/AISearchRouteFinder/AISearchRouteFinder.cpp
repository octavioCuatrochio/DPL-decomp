// STATUS: NOT STARTED

#include "AISearchRouteFinder.h"

struct fixed_node<const AI::Road::Class *,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	Class *value;
};

struct fixed_node_allocator<const AI::Road::Class *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[300];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<const AI::Road::Class *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static Class*& get_node_value(/* parameters unknown */);
	static Class*& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<const AI::Road::Class *,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<const AI::Road::Class *,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<const AI::Road::Class *,100,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<const AI::Road::Class *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<const AI::Road::Class *,100,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<const AI::Road::Class *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<const AI::Road::Class *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<const AI::Road::Class *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<const AI::Road::Class *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<const AI::Road::Class *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<const AI::Road::Class *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<const AI::Road::Class *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<const AI::Road::Class *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	Class*& front();
	Class*& front();
	Class*& back();
	Class*& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<const AI::Road::Class *,100,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<const AI::Road::Class *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<const AI::Road::Class *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<const AI::Road::Class *,fuz::fixed_list_node_pointers> *data;
};

struct fixed_list_iterator<fuz::fixed_node_allocator<const AI::Road::Class *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<const AI::Road::Class *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	Class*& operator*();
	Class** operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<const AI::Road::Class *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<const AI::Road::Class *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<const AI::Road::Class *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<const AI::Road::Class *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<const AI::Road::Class *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Road::Class *, 100, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_node<const AISearchRouteFinderStateClass *,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	AISearchRouteFinderStateClass *value;
};

struct fixed_node_allocator<const AISearchRouteFinderStateClass *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[300];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<const AISearchRouteFinderStateClass *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static AISearchRouteFinderStateClass*& get_node_value(/* parameters unknown */);
	static AISearchRouteFinderStateClass*& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<const AISearchRouteFinderStateClass *,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<const AISearchRouteFinderStateClass *,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<const AISearchRouteFinderStateClass *,100,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<const AISearchRouteFinderStateClass *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<const AISearchRouteFinderStateClass *,100,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<const AISearchRouteFinderStateClass *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<const AISearchRouteFinderStateClass *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<const AISearchRouteFinderStateClass *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<const AISearchRouteFinderStateClass *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<const AISearchRouteFinderStateClass *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<const AISearchRouteFinderStateClass *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<const AISearchRouteFinderStateClass *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<const AISearchRouteFinderStateClass *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	AISearchRouteFinderStateClass*& front();
	AISearchRouteFinderStateClass*& front();
	AISearchRouteFinderStateClass*& back();
	AISearchRouteFinderStateClass*& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<const AISearchRouteFinderStateClass *,100,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<const AISearchRouteFinderStateClass *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<const AISearchRouteFinderStateClass *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<const AISearchRouteFinderStateClass *,fuz::fixed_list_node_pointers> *data;
};

struct fixed_list_iterator<fuz::fixed_node_allocator<const AISearchRouteFinderStateClass *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<const AISearchRouteFinderStateClass *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	AISearchRouteFinderStateClass*& operator*();
	AISearchRouteFinderStateClass** operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<const AISearchRouteFinderStateClass *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<const AISearchRouteFinderStateClass *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<const AISearchRouteFinderStateClass *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<const AISearchRouteFinderStateClass *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<const AISearchRouteFinderStateClass *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchRouteFinderStateClass *, 100, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

void AISearchRouteFinderClass::GenerateStartStates(AIVector3FloatClass &vehiclePositionVector, AIVector2FloatClass &vehicleHeadingVector, MAreal vehicleSpeed, bool driveAsCiv, bool isHelicopter) {
	MAreal nearestRoadToVehicleDistSquared;
	AIVector3FloatClass positionOnNearestRoadToVehicle;
	MAreal parameterOnNearestRoadToVehicle;
	MAv4 v4VehiclePositionVector;
	Class *newStartRoadPointer;
	Class *newStartLanePointer;
	AIDirectionEnum direction;
	MAreal reciprocalRoadLength;
	MAreal parameterOffset;
	MAreal lowerStartParameter;
	MAreal upperStartParameter;
	bool withOnly;
	bool againstOnly;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAreal result;
	MAv4 v4PositionOnNearestRoadToVehicle;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal x;
	MAreal testValue;
	AIVector2FloatClass *this;
	AIVector2FloatClass *this;
	uint128_t t1;
	uint128_t t2;
}

void AISearchRouteFinderClass::UpdateStatus(AIVector3FloatClass &vehiclePositionVector, AIVector2FloatClass &vehicleHeadingVector, MAreal vehicleSpeed, AIVector3FloatClass &targetPositionVector, AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> &theCurrentRoute, bool targetSet, bool driveAsCiv, bool inCommitToDirection, bool requireJoinPoint, bool isTank, bool isHelicopter, bool createNominalRoute) {
	bool requireJoinPoint;
	bool isTank;
	bool isHelicopter;
	bool createNominalRoute;
	MAreal nearestRoadToTargetDistSquared;
	AIVector3FloatClass positionOnNearestRoadToTarget;
	MAreal parameterOnNearestRoadToTarget;
	Class *newGoalRoadPointer;
	MAreal nearestRoadToVehicleDistSquared;
	AIVector3FloatClass positionOnNearestRoadToVehicle;
	MAreal parameterOnNearestRoadToVehicle;
	Class *newStartRoadPointer;
	MAreal safetyParameterDistance;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Class *newStartLanePointer;
	AIDirectionEnum direction;
	MAreal lowerStartParameter;
	MAreal upperStartParameter;
	bool updateDone;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	MAv4 v4VehiclePositionVector;
	MAv4 v4PositionOnNearestRoadToVehicle;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal reciprocalRoadLength;
	MAreal parameterOffset;
	MAreal x;
	bool withOnly;
	bool againstOnly;
	MAreal testValue;
	AIVector2FloatClass *this;
	AIVector2FloatClass *this;
	uint128_t t1;
	uint128_t t2;
}

bool AISearchRouteFinderClass::UpdateRoute(AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> &theCurrentRoute, bool targetSet) {
	AISearchRouteFinderStateClass newState;
	AISearchRouteFinderStateClass testState;
	uint8 failureCount;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRouteFinderRoadMapClass *this;
}

void AISearchRouteFinderClass::GetSolutionRouteFullAsList(fixed_list<const AI::Road::Class *,100,ri::fuz_container_failure_policy> &theListToPutThemIn) {
	AISearchRouteFinderClass *this;
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
	fixed_list<const AI::Road::Class *,100,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<const AI::Road::Class *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<const AI::Road::Class *,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<const AI::Road::Class *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<const AI::Road::Class *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<const AI::Road::Class *,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<const AI::Road::Class *,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<const AI::Road::Class *,100,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Road::Class *,100,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Road::Class *,100,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Road::Class *,100,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Road::Class *,100,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<const AI::Road::Class *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<const AI::Road::Class *,100,ri::fuz_container_failure_policy> *this;
	AISearchRouteFinderClass *this;
	AISearchRouteFinderStateClass *theNextState;
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
	fixed_list<const AI::Road::Class *,100,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<const AI::Road::Class *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<const AI::Road::Class *,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<const AI::Road::Class *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<const AI::Road::Class *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<const AI::Road::Class *,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<const AI::Road::Class *,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<const AI::Road::Class *,100,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Road::Class *,100,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Road::Class *,100,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Road::Class *,100,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Road::Class *,100,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<const AI::Road::Class *,100,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Road::Class *,100,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<const AI::Road::Class *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<const AI::Road::Class *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Road::Class *,100,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<const AI::Road::Class *,100,ri::fuz_container_failure_policy> *this;
}

void AISearchRouteFinderClass::GetSolutionRouteFullAsStatePointerList(fixed_list<const AISearchRouteFinderStateClass *,100,ri::fuz_container_failure_policy> &theListToPutThemIn) {
	AISearchRouteFinderClass *this;
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
	fixed_list<const AISearchRouteFinderStateClass *,100,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<const AISearchRouteFinderStateClass *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<const AISearchRouteFinderStateClass *,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<const AISearchRouteFinderStateClass *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<const AISearchRouteFinderStateClass *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<const AISearchRouteFinderStateClass *,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<const AISearchRouteFinderStateClass *,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<const AISearchRouteFinderStateClass *,100,ri::fuz_container_failure_policy> *this;
	fixed_list<const AISearchRouteFinderStateClass *,100,ri::fuz_container_failure_policy> *this;
	fixed_list<const AISearchRouteFinderStateClass *,100,ri::fuz_container_failure_policy> *this;
	fixed_list<const AISearchRouteFinderStateClass *,100,ri::fuz_container_failure_policy> *this;
	fixed_list<const AISearchRouteFinderStateClass *,100,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<const AISearchRouteFinderStateClass *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<const AISearchRouteFinderStateClass *,100,ri::fuz_container_failure_policy> *this;
	AISearchRouteFinderClass *this;
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
	fixed_list<const AISearchRouteFinderStateClass *,100,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<const AISearchRouteFinderStateClass *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<const AISearchRouteFinderStateClass *,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<const AISearchRouteFinderStateClass *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<const AISearchRouteFinderStateClass *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<const AISearchRouteFinderStateClass *,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<const AISearchRouteFinderStateClass *,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<const AISearchRouteFinderStateClass *,100,ri::fuz_container_failure_policy> *this;
	fixed_list<const AISearchRouteFinderStateClass *,100,ri::fuz_container_failure_policy> *this;
	fixed_list<const AISearchRouteFinderStateClass *,100,ri::fuz_container_failure_policy> *this;
	fixed_list<const AISearchRouteFinderStateClass *,100,ri::fuz_container_failure_policy> *this;
}

void AISearchRouteFinderClass::CopySolutionRouteFullToRouteClass(AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> &theRouteToPutThemIn) {
	AISearchRouteFinderStateClass *temp;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRouteFinderClass *this;
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
	AISearchRouteFinderClass *this;
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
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

void void __adjust_heap<AISearchAStarClass<AISearchRouteFinderRoadMapClass, AISearchRouteFinderStateClass>::Node **, int, AISearchAStarClass<AISearchRouteFinderRoadMapClass, AISearchRouteFinderStateClass>::Node *, AISearchAStarClass<AISearchRouteFinderRoadMapClass, AISearchRouteFinderStateClass>::HeapCompare_f>(Node **__first, int __holeIndex, int __len, Node *__value, HeapCompare_f __comp) {
	int __topIndex;
	int __secondChild;
	Node *x;
	Node *y;
	Node **__first;
	int __holeIndex;
	int __topIndex;
	Node *__value;
	int __parent;
	Node *y;
	Node *x;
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

AISearchRouteFinderClass* AISearchRouteFinderClass::AISearchRouteFinderClass() {
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
}

void AISearchRouteFinderClass::Initialise(AISearchRouteFinderRoadMapClass &theRoadMapIn, FixedSizeAllocator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node> &RouteFinderMemIn) {
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
	AISearchRouteFinderRoadMapClass &theMapIn;
}

void AISearchRouteFinderClass::SetMapPointer(AISearchRouteFinderRoadMapClass &theRoadMapIn) {
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
	AISearchRouteFinderRoadMapClass &theMapIn;
}

void AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass>::DeleteStartState() {
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
}

void AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass>::AppendGoalState(AISearchRouteFinderStateClass &stateToAppend) {
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRouteFinderStateClass &val;
	AISearchRouteFinderStateClass &val;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AISearchRouteFinderStateClass,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AISearchRouteFinderStateClass,fuz::fixed_list_node_pointers> *to;
	AISearchRouteFinderStateClass &from;
	void *place;
	AISearchRouteFinderStateClass &val;
	fixed_node<AISearchRouteFinderStateClass,fuz::fixed_list_node_pointers> *to;
	AISearchRouteFinderStateClass &from;
	void *place;
	AISearchRouteFinderStateClass &val;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
}

void AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass>::DeleteGoalState() {
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
}

void AISearchAStarClass<AISearchRouteFinderRoadMapClass, AISearchRouteFinderStateClass>::FreeAllNodes() {
	Node **iterOpen;
	Node **iterClosed;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
	Node *node;
	Node *&user_data;
	FixedSizeAllocator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node> *this;
	FSA_ELEMENT *pNode;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,300,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,300,ri::fuz_container_failure_policy> *this;
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
	Node *node;
	Node *&user_data;
	FixedSizeAllocator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node> *this;
	FSA_ELEMENT *pNode;
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
	Node *node;
	Node *&user_data;
	FixedSizeAllocator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node> *this;
	FSA_ELEMENT *pNode;
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
	Node *node;
	Node *&user_data;
	FixedSizeAllocator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node> *this;
	FSA_ELEMENT *pNode;
}

void AISearchAStarClass<AISearchRouteFinderRoadMapClass, AISearchRouteFinderStateClass>::SetTwinStartAndGoalStates(AISearchRouteFinderStateClass &StartA, AISearchRouteFinderStateClass &StartB, AISearchRouteFinderStateClass &GoalA, AISearchRouteFinderStateClass &GoalB) {
	MAreal goalADistEstA;
	MAreal goalBDistEstA;
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
	Node *address;
	FixedSizeAllocator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node> *this;
	void *place;
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
	Node *address;
	FixedSizeAllocator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node> *this;
	void *place;
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
	Node *address;
	FixedSizeAllocator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node> *this;
	void *place;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	MAreal goalADistEstB;
	MAreal goalBDistEstB;
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
	Node *address;
	FixedSizeAllocator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node> *this;
	void *place;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
}

void AISearchRouteFinderClass::SetStartAndGoal(AISearchRouteFinderStateClass &startState, AISearchRouteFinderStateClass &goalState) {}

void AISearchRouteFinderClass::SetStartAndGoal(Class *&startAIRoad, Class *&goalAIRoad, Class *&startAILane, Class *&goalAILane, AIExtremityEnum startLeavingExtremity, AIExtremityEnum goalLeavingExtremity) {
	AISearchRouteFinderStateClass startState;
	AISearchRouteFinderStateClass goalState;
}

eSearchStatus AISearchRouteFinderClass::PerformNStepSearch(short unsigned int steps) {
	eSearchStatus currentStatus;
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
}

eSearchStatus AISearchRouteFinderClass::PerformFullSearch() {
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
}

Class* AISearchRouteFinderClass::GetSolutionRouteStartAs() {
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
}

AISearchRouteFinderStateClass* AISearchRouteFinderClass::GetSolutionRouteStartAsStatePointer() {
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
}

Class* AISearchRouteFinderClass::GetSolutionRouteNextAs() {
	AISearchRouteFinderStateClass *theNextState;
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
}

AISearchRouteFinderStateClass* AISearchRouteFinderClass::GetSolutionRouteNextAsStatePointer() {
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
}

void AISearchRouteFinderClass::AppendSolutionRouteFullToRouteClass(AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> &theRouteToPutThemIn) {
	AISearchRouteFinderStateClass *temp;
	AISearchRouteFinderClass *this;
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
	AISearchRouteFinderClass *this;
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
}

AISearchRouteFinderRoadMapClass* AISearchRouteFinderClass::GetAISearchRouteFinderRoadMapPointer() {}

AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>& AISearchRouteFinderClass::GetAISearchAStar() {}

void AISearchRouteFinderClass::Cleanup() {}

void AISearchAStarClass<AISearchRouteFinderRoadMapClass, AISearchRouteFinderStateClass>::SetStartAndGoalStates(AISearchRouteFinderStateClass &Start, AISearchRouteFinderStateClass &Goal) {
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
	Node *address;
	FixedSizeAllocator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node> *this;
	void *place;
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
	Node *address;
	FixedSizeAllocator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node> *this;
	void *place;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
}

eSearchStatus AISearchAStarClass<AISearchRouteFinderRoadMapClass, AISearchRouteFinderStateClass>::SearchStep() {
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	Node *__value;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
	Node *node;
	Node *&user_data;
	FixedSizeAllocator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node> *this;
	FSA_ELEMENT *pNode;
	Node *nodeChild;
	Node *nodeParent;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,10,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,10,ri::fuz_container_failure_policy> *this;
	Node **successor;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,10,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,10,ri::fuz_container_failure_policy> *this;
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
	Node *node;
	Node *&user_data;
	FixedSizeAllocator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node> *this;
	FSA_ELEMENT *pNode;
	size_t index;
	Node **successor;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,10,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,10,ri::fuz_container_failure_policy> *this;
	MAreal goalADistEst;
	MAreal goalBDistEst;
	MAreal newg;
	Node **openlistResult;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
	Node *node;
	Node *&user_data;
	FixedSizeAllocator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node> *this;
	FSA_ELEMENT *pNode;
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
	Node *node;
	Node *&user_data;
	FixedSizeAllocator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node> *this;
	FSA_ELEMENT *pNode;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	Node **remove;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	Node **from;
	size_t size;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	Node **closedlistResult;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,300,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,300,ri::fuz_container_failure_policy> *this;
	size_t index;
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
	Node *node;
	Node *&user_data;
	FixedSizeAllocator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node> *this;
	FSA_ELEMENT *pNode;
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
	Node *node;
	Node *&user_data;
	FixedSizeAllocator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node> *this;
	FSA_ELEMENT *pNode;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,300,ri::fuz_container_failure_policy> *this;
	Node **remove;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,300,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,300,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,300,ri::fuz_container_failure_policy> *this;
	Node **from;
	size_t size;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,300,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,300,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	Node *&val;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	Node *&from;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	Node **__first;
	size_t index;
}

void void __push_heap<AISearchAStarClass<AISearchRouteFinderRoadMapClass, AISearchRouteFinderStateClass>::Node **, int, AISearchAStarClass<AISearchRouteFinderRoadMapClass, AISearchRouteFinderStateClass>::Node *, AISearchAStarClass<AISearchRouteFinderRoadMapClass, AISearchRouteFinderStateClass>::HeapCompare_f>(Node **__first, int __holeIndex, int __topIndex, Node *__value, HeapCompare_f __comp) {
	int __parent;
	Node *x;
	Node *y;
}

void void __make_heap<AISearchAStarClass<AISearchRouteFinderRoadMapClass, AISearchRouteFinderStateClass>::Node **, AISearchAStarClass<AISearchRouteFinderRoadMapClass, AISearchRouteFinderStateClass>::HeapCompare_f, AISearchAStarClass<AISearchRouteFinderRoadMapClass, AISearchRouteFinderStateClass>::Node *, int>(Node **__first, Node **__last, HeapCompare_f __comp) {
	ptrdiff_t __parent;
}

void _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AISearchRouteFinder_AISearchRouteFinder.cppKQaaaa() {}
