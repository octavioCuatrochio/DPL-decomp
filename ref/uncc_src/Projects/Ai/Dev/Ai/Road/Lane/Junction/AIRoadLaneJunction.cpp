// STATUS: NOT STARTED

#include "AIRoadLaneJunction.h"

struct DataClass {
private:
	MAv4 m_position;
	float m_distanceSquared;
	float m_parameter;
	
public:
	DataClass& operator=();
	DataClass();
	DataClass();
	MAv4 position();
	float distanceSquared();
	float parameter();
};

typedef fixed_list<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,ri::fuz_container_failure_policy> DataListClass;

struct fixed_node<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	DataClass value;
};

struct fixed_node_allocator<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a16 m_array[21];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static DataClass& get_node_value(/* parameters unknown */);
	static DataClass& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	DataClass& front();
	DataClass& front();
	DataClass& back();
	DataClass& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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
	fixed_node<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,fuz::fixed_list_node_pointers> *data;
};

struct fixed_list_iterator<fuz::fixed_node_allocator<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	DataClass& operator*();
	DataClass* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass, 7, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

DataListClass AI::Road::Lane::Junction::Exit::ClosestParameter::dataList;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<16>::value;

Class* AI::Road::Lane::Junction::Exit::Class::Class(MAv4 &controlPointPosition1, MAv4 &controlPointPosition2, Enum splineCurvature, float length) {
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
}

MAv4 AI::Road::Lane::Junction::Exit::Class::position(float parameter, Class &fromRoadLane, AIExtremityEnum fromRoadLaneExtremity, Class &toRoadLane, AIExtremityEnum toRoadLaneExtremity) {
	MAv4 theControlPointPosition0;
	MAm4 matrix;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	uint128_t t2;
	uint128_t t1;
	Class *this;
	Class *this;
	Class *this;
	uint128_t t2;
	uint128_t t1;
	MAreal y;
	MAreal y;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	MAreal dummy;
}

MAv4 AI::Road::Lane::Junction::Exit::Class::tangentDirectionUnit(float parameter, Class &fromRoadLane, AIExtremityEnum fromRoadLaneExtremity, Class &toRoadLane, AIExtremityEnum toRoadLaneExtremity) {
	MAv4 theControlPointPosition0;
	MAm4 matrix;
	MAv4 tangent;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	uint128_t t2;
	uint128_t t1;
	Class *this;
	Class *this;
	Class *this;
	uint128_t t2;
	uint128_t t1;
	MAreal y;
	MAreal y;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
}

MAv4 AI::Road::Lane::Junction::Exit::Class::binormalDirectionUnit(float parameter, Class &fromRoadLane, AIExtremityEnum fromRoadLaneExtremity, Class &toRoadLane, AIExtremityEnum toRoadLaneExtremity) {
	MAv4 theTangentDirectionUnit;
	MAv4 theNormalDirectionUnit;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
}

void AI::Road::Lane::Junction::Exit::Class::coordinateFrame(float parameter, Class &fromRoadLane, AIExtremityEnum fromRoadLaneExtremity, Class &toRoadLane, AIExtremityEnum toRoadLaneExtremity, MAv4 &returnTangentDirectionUnit, MAv4 &returnNormalDirectionUnit, MAv4 &returnBinormalDirectionUnit) {
	MAv4 *this;
	MAv4 *this;
	MAreal x;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAreal x;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
}

float AI::Road::Lane::Junction::Exit::Class::closestParameter(MAv4 &position, Class &fromRoadLane, AIExtremityEnum fromRoadLaneExtremity, Class &toRoadLane, AIExtremityEnum toRoadLaneExtremity, float &returnDistanceSquared, MAv4 &returnClosestPosition) {
	float parameter;
	static MAv4 origin;
	DataClass closestData;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > closestDataIterator;
	DataClass secondClosestData;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > secondClosestDataIterator;
	size_t s;
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	unsigned int positionIndex;
	MAv4 thePosition;
	MAv4 &rhs;
	MAreal result;
	float parameter;
	uint128_t t1;
	uint128_t t2;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > dataIterator;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > dataIterator;
	MAreal result;
	float lineParameter;
	MAreal dummy;
	MAv4 *this;
	MAreal result;
	MAreal result;
	MAreal s;
	MAreal s;
	MAreal dummy;
	MAv4 *this;
	MAv4 &rhs;
	MAreal result;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void AI::Road::Lane::Junction::Exit::Class::import() {}

int AI::Road::Lane::Junction::Exit::Class::scaledControlPointPosition1X() {}

float AI::Road::Lane::Junction::Exit::Class::controlPointPosition1X() {}

int AI::Road::Lane::Junction::Exit::Class::scaledControlPointPosition1Y() {}

float AI::Road::Lane::Junction::Exit::Class::controlPointPosition1Y() {
	Class *this;
}

int AI::Road::Lane::Junction::Exit::Class::scaledControlPointPosition1Z() {}

float AI::Road::Lane::Junction::Exit::Class::controlPointPosition1Z() {}

MAv4 AI::Road::Lane::Junction::Exit::Class::controlPointPosition1() {
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	uint128_t t1;
	uint128_t t2;
}

MAv4 AI::Road::Lane::Junction::Exit::Class::controlPointPosition2() {
	Class *this;
	Class *this;
	uint128_t t1;
	uint128_t t2;
}

Enum AI::Road::Lane::Junction::Exit::Class::splineCurvature() {}

float AI::Road::Lane::Junction::Exit::Class::length() {}

float AI::Road::Lane::Junction::Exit::Class::reciprocalLength() {}

MAv4 AI::Road::Lane::Junction::Exit::Class::position(AIExtremityEnum extremity, Class &fromRoadLane, AIExtremityEnum fromRoadLaneExtremity, Class &toRoadLane, AIExtremityEnum toRoadLaneExtremity) {}

MAv4 AI::Road::Lane::Junction::Exit::Class::tangentDirectionUnit(AIExtremityEnum extremity, Class &fromRoadLane, AIExtremityEnum fromRoadLaneExtremity, Class &toRoadLane, AIExtremityEnum toRoadLaneExtremity) {}

MAv4 AI::Road::Lane::Junction::Exit::Class::normalDirectionUnit(float parameter, Class &fromRoadLane, AIExtremityEnum fromRoadLaneExtremity, Class &toRoadLane, AIExtremityEnum toRoadLaneExtremity) {
	MAv4 theTangentDirectionUnit;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
}

MAv4 AI::Road::Lane::Junction::Exit::Class::normalDirectionUnit(AIExtremityEnum extremity, Class &fromRoadLane, AIExtremityEnum fromRoadLaneExtremity, Class &toRoadLane, AIExtremityEnum toRoadLaneExtremity) {
	Class *this;
	Class &fromRoadLane;
	AIExtremityEnum fromRoadLaneExtremity;
	Class &toRoadLane;
	AIExtremityEnum toRoadLaneExtremity;
	MAv4 theTangentDirectionUnit;
	MAreal result;
	MAreal result;
	uint128_t t2;
	uint128_t t1;
	MAreal result;
}

MAv4 AI::Road::Lane::Junction::Exit::Class::binormalDirectionUnit(AIExtremityEnum extremity, Class &fromRoadLane, AIExtremityEnum fromRoadLaneExtremity, Class &toRoadLane, AIExtremityEnum toRoadLaneExtremity) {}

void AI::Road::Lane::Junction::Exit::Class::coordinateFrame(AIExtremityEnum extremity, Class &fromRoadLane, AIExtremityEnum fromRoadLaneExtremity, Class &toRoadLane, AIExtremityEnum toRoadLaneExtremity, MAv4 &returnTangentDirectionUnit, MAv4 &returnNormalDirectionUnit, MAv4 &returnBinormalDirectionUnit) {}

void fuz::fixed_list<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass, 7, ri::fuz_container_failure_policy>::push_back(DataClass &val) {
	fixed_node_allocator<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	DataClass &val;
	fixed_node<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	DataClass &from;
	fixed_node<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,fuz::fixed_list_node_pointers> *to;
	void *place;
	DataClass &val;
	DataClass &from;
	fixed_node<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,fuz::fixed_list_node_pointers> *to;
	void *place;
	DataClass &val;
	fixed_list<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,ri::fuz_container_failure_policy> *this;
}

void _GLOBAL_$I$z__Projects_Ai_Dev_Ai_Road_Lane_Junction_AIRoadLaneJunction.cppJMaaaa() {}
