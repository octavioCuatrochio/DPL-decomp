// STATUS: NOT STARTED

#include "movingObjectManager.h"

struct MovingObjectManagerFindIfMovingObjectLocatedHereClass {
private:
	MAv4 m_position;
	MAv4 m_directionUnit;
	float m_positionDotDirectionUnit;
	float m_speed;
	float m_radius;
	float m_heightTolerance;
	float m_time;
	MAv4 m_positionChange;
	float m_positionChangeLength;
	float m_positionChangeLengthSquared;
	MAv4 m_positionAfterChange;
	bool m_typesToConciderArray[4];
	
public:
	MovingObjectManagerFindIfMovingObjectLocatedHereClass& operator=();
	MovingObjectManagerFindIfMovingObjectLocatedHereClass();
	MovingObjectManagerFindIfMovingObjectLocatedHereClass();
	bool operator()(MovingObjectManagerElementClass &element);
};

struct SHamsterObject_OnHeap<MovingObjectManagerClass,hamster::ESingletonType,ESingletonType_movingObjectManager,MovingObjectManagerClass> {
	SHamsterObject_OnHeap<MovingObjectManagerClass,hamster::ESingletonType,ESingletonType_movingObjectManager,MovingObjectManagerClass>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<MovingObjectManagerClass,hamster::ESingletonType,ESingletonType_movingObjectManager,MovingObjectManagerClass>,hamster::SHamsterObject_InCage<MovingObjectManagerClass,hamster::ESingletonType,ESingletonType_movingObjectManager,MovingObjectManagerClass,ECageType_End> > : SHamsterObject_OnHeap<MovingObjectManagerClass,hamster::ESingletonType,ESingletonType_movingObjectManager,MovingObjectManagerClass> {
};

struct CHamsterObject<MovingObjectManagerClass,hamster::ESingletonType,ESingletonType_movingObjectManager,MovingObjectManagerClass,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<MovingObjectManagerClass,hamster::ESingletonType,ESingletonType_movingObjectManager,MovingObjectManagerClass>,hamster::SHamsterObject_InCage<MovingObjectManagerClass,hamster::ESingletonType,ESingletonType_movingObjectManager,MovingObjectManagerClass,ECageType_End> > {
};

struct CSingleton<MovingObjectManagerClass,ESingletonType_movingObjectManager,ECageType_End> : CHamsterObject<MovingObjectManagerClass,hamster::ESingletonType,ESingletonType_movingObjectManager,MovingObjectManagerClass,ECageType_End> {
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
CSingleton<MovingObjectManagerClass,ESingletonType_movingObjectManager,ECageType_End> MovingObjectManagerSingleton;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void MovingObjectManagerClass::addMovingObject(MovingObjectManagerElementClass &element) {
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	MovingObjectManagerElementClass &__val;
	MovingObjectManagerElementClass &__val;
	fixed_list_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	MovingObjectManagerElementClass &__y;
	MovingObjectManagerElementClass &rhs;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	MovingObjectManagerElementClass &val;
	MovingObjectManagerElementClass &val;
	fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<MovingObjectManagerElementClass,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<MovingObjectManagerElementClass,fuz::fixed_list_node_pointers> *to;
	MovingObjectManagerElementClass &from;
	void *place;
	MovingObjectManagerElementClass &val;
	fixed_node<MovingObjectManagerElementClass,fuz::fixed_list_node_pointers> *to;
	MovingObjectManagerElementClass &from;
	void *place;
	MovingObjectManagerElementClass &val;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
}

bool MovingObjectManagerClass::locationOccupied(MAv4 position, MAv4 directionUnit, float speed, float radius, float heightTolerance, float time, bool *typesToConciderArray) {
	float speed;
	float time;
	MAreal result;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	MovingObjectManagerFindIfMovingObjectLocatedHereClass __pred;
	MovingObjectManagerFindIfMovingObjectLocatedHereClass __pred;
	fixed_list_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
}

unsigned int MovingObjectManagerClass::inCylinder(MAv4 position, float radiusSquared, float heightTolerance, bool *typesToConciderArray, CAutoPtr<const IMovingObject,int> *inCylinderMovingObjectPtrArray, unsigned int inCylinderMovingObjectPtrArraySize) {
	float topPosition;
	float bottomPosition;
	unsigned int numberOfElementsInCylinder;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	fixed_list_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > elementListIterator;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	MAv4 movingObjectPosition;
	MAreal result;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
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

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
}

bool MovingObjectManagerFindIfMovingObjectLocatedHereClass::operator()(MovingObjectManagerElementClass &element) {
	MAv4 movingObjectPosition;
	float combinedRadius;
	MovingObjectManagerElementClass *this;
	MovingObjectManagerElementClass *this;
	MAv4 *this;
	MAreal result;
	MAv4 movingObjectVelocity;
	MAv4 closestPositionToMovingObjectClosestPosition;
	MAreal dummy;
	MAv4 result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAv4 &rhs;
	float s;
	MAreal result;
	MAv4 &rhs;
	MAreal s;
	MAreal dummy;
	MAv4 *this;
	MAv4 movingObjectDirectionUnit;
	float movingObjectPositionChangeLength;
	float t;
	MAreal result;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAreal result;
	MAreal result;
	MAv4 &rhs;
	MAv4 &rhs;
	MAreal s;
	MAreal dummy;
	MAv4 &rhs;
	float s;
	float t;
	MAv4 closestPosition;
	MAv4 movingObjectClosestPosition;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal s;
	MAreal dummy;
	MAreal s;
	MAreal dummy;
	MAv4 movingObjectDirectionUnit;
	MAv4 linePositionArray[2];
	MAv4 lineDirectionArray[2];
	float lineLengthArray[2];
	MAv4 pointPositionArray[4];
	float smallestClosestDistanceSquared;
	MAreal result;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	unsigned int lineIndex;
	unsigned int pointIndex;
	float parameter;
	MAv4 &rhs;
	MAv4 &rhs;
	MAv4 *this;
	MAreal s;
	MAreal dummy;
	MAv4 *this;
	MAreal result;
	MAreal x;
}

bool MovingObjectManagerClass::addMovingObjectPossible() {}

void MovingObjectManagerClass::removeMovingObject(MovingObjectManagerElementClass &element) {}

creator_function_return_type hamster::CHamsterObjectCreator<MovingObjectManagerClass, MovingObjectManagerClass>::Create() {}

void fuz::fixed_list<MovingObjectManagerElementClass, 256, ri::fuz_container_failure_policy>::remove(MovingObjectManagerElementClass &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	MovingObjectManagerElementClass &rhs;
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_MovingObjectManager_movingObjectManager.cppKFaaaa() {}
