// STATUS: NOT STARTED

#include "AICivilianJourney.h"

__vtbl_ptr_type AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass virtual table[10] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass::length,
		/* .__delta2 = */ -26168
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass::reciprocalLength,
		/* .__delta2 = */ -26136
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass::position,
		/* .__delta2 = */ -26104
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass::position,
		/* .__delta2 = */ -26072
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass::tangentDirectionUnit,
		/* .__delta2 = */ -26040
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass::coordinateFrame,
		/* .__delta2 = */ -26008
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass::coordinateFrame,
		/* .__delta2 = */ -25976
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass::closestParameter,
		/* .__delta2 = */ -25944
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type AI::Civilian::Journey::RoadNormalLaneSegmentClass virtual table[10] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AI::Civilian::Journey::RoadNormalLaneSegmentClass::length,
		/* .__delta2 = */ -26784
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AI::Civilian::Journey::RoadNormalLaneSegmentClass::reciprocalLength,
		/* .__delta2 = */ -26752
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AI::Civilian::Journey::RoadNormalLaneSegmentClass::position,
		/* .__delta2 = */ -26720
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AI::Civilian::Journey::RoadNormalLaneSegmentClass::position,
		/* .__delta2 = */ -26656
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AI::Civilian::Journey::RoadNormalLaneSegmentClass::tangentDirectionUnit,
		/* .__delta2 = */ -26608
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AI::Civilian::Journey::RoadNormalLaneSegmentClass::coordinateFrame,
		/* .__delta2 = */ -26528
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AI::Civilian::Journey::RoadNormalLaneSegmentClass::coordinateFrame,
		/* .__delta2 = */ -26384
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AI::Civilian::Journey::RoadNormalLaneSegmentClass::closestParameter,
		/* .__delta2 = */ -26256
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;

void AI::Civilian::Journey::Class::swap(Class &rhs) {
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneSegmentListIterator;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneJunctionExitSegmentListIterator;
	fixed_list<AI::Civilian::Journey::SegmentClass *,32,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<AI::Civilian::Journey::SegmentClass *,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentClass *,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<AI::Civilian::Journey::SegmentClass *,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentClass *,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentClass *,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentClass *,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > segmentTypeListIterator;
}

void AI::Civilian::Journey::Class::addRoadNormalLane(Class &roadNormalLane, bool oppositeDirection) {
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Class *this;
	float newLength;
	Class &roadNormalLane;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_node;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
}

void AI::Civilian::Journey::Class::addRoadNormalLaneJunctionExit(Class &roadNormalLaneJunctionExit) {
	Class *this;
	float newLength;
	Class &roadNormalLaneJunctionExit;
	fixed_list_node_pointers *new_node;
	fixed_list_node_pointers *p;
}

void AI::Civilian::Journey::Class::popOriginSegment() {
	float originSegmentLength;
	float newLength;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list_node_pointers *p;
	fixed_list_node_pointers *new_front;
	fixed_list_node_pointers *p;
	fixed_list_node_pointers *new_front;
	fixed_list_node_pointers *p;
}

void AI::Civilian::Journey::Class::segmentStep(float timeSinceLastSegmentStep, float closestParameter) {
	float segmentStartPosition;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneSegmentListIterator;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneJunctionExitSegmentListIterator;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > segmentTypeListIterator;
	float segmentEndPosition;
}

MAv4 AI::Civilian::Journey::Class::position(float parameter) {
	float distance;
	float startDistance;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	MAreal dummy;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > segmentPtrListIterator;
	float endDistance;
	MAreal dummy;
}

void AI::Civilian::Journey::Class::coordinateFrame(float parameter, MAv4 &tangentDirectionUnit, MAv4 &normalDirectionUnit, MAv4 &binormalDirectionUnit) {
	float distance;
	float startDistance;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > segmentPtrListIterator;
	float endDistance;
}

float AI::Civilian::Journey::Class::closestParameter(MAv4ref position, float &distanceSquared, MAv4 &closestPosition) {
	float segmentStartPosition;
	bool gotClosest;
	float closestSegmentClosestParameter;
	float returnValue;
	uint128_t t1;
	uint128_t t2;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > segmentPtrListIterator;
	float segmentClosestDistanceSquared;
	MAv4 segmentClosestPosition;
	float segmentClosestParameter;
}

unsigned int AI::Civilian::Journey::Class::segmentIndex(float parameter) {
	unsigned int returnValue;
	float position;
	float segmentStartPosition;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > segmentPtrListIterator;
	float segmentEndPosition;
}

float AI::Civilian::Journey::Class::segmentParameter(float parameter) {
	float position;
	float segmentStartPosition;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > segmentPtrListIterator;
	float segmentEndPosition;
}

float AI::Civilian::Journey::RoadNormalLaneSegmentClass::length() {}

float AI::Civilian::Journey::RoadNormalLaneSegmentClass::reciprocalLength() {}

MAv4 AI::Civilian::Journey::RoadNormalLaneSegmentClass::position(float parameter) {}

MAv4 AI::Civilian::Journey::RoadNormalLaneSegmentClass::position(AIExtremityEnum extremity) {}

MAv4 AI::Civilian::Journey::RoadNormalLaneSegmentClass::tangentDirectionUnit(AIExtremityEnum extremity) {
	AIExtremityEnum extremity;
}

void AI::Civilian::Journey::RoadNormalLaneSegmentClass::coordinateFrame(float parameter, MAv4 &tangentDirectionUnit, MAv4 &normalDirectionUnit, MAv4 &binormalDirectionUnit) {
	MAv4 *this;
	MAv4 *this;
}

void AI::Civilian::Journey::RoadNormalLaneSegmentClass::coordinateFrame(AIExtremityEnum extremity, MAv4 &tangentDirectionUnit, MAv4 &normalDirectionUnit, MAv4 &binormalDirectionUnit) {
	AIExtremityEnum extremity;
	MAv4 *this;
	MAv4 *this;
}

float AI::Civilian::Journey::RoadNormalLaneSegmentClass::closestParameter(MAv4ref position, float &distanceSquared, MAv4 &closestPosition) {
	float returnValue;
}

float AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass::length() {}

float AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass::reciprocalLength() {}

MAv4 AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass::position(float parameter) {}

MAv4 AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass::position(AIExtremityEnum extremity) {}

MAv4 AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass::tangentDirectionUnit(AIExtremityEnum extremity) {}

void AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass::coordinateFrame(float parameter, MAv4 &tangentDirectionUnit, MAv4 &normalDirectionUnit, MAv4 &binormalDirectionUnit) {}

void AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass::coordinateFrame(AIExtremityEnum extremity, MAv4 &tangentDirectionUnit, MAv4 &normalDirectionUnit, MAv4 &binormalDirectionUnit) {}

float AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass::closestParameter(MAv4ref position, float &distanceSquared, MAv4 &closestPosition) {}

fixed_list_node_pointers* fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass, 16, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(RoadNormalLaneSegmentClass &val) {
	fixed_node<AI::Civilian::Journey::RoadNormalLaneSegmentClass,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AI::Civilian::Journey::RoadNormalLaneSegmentClass,fuz::fixed_list_node_pointers> *to;
	RoadNormalLaneSegmentClass &from;
	void *place;
	RoadNormalLaneSegmentClass &val;
	RoadNormalLaneSegmentClass &_ctor_arg;
	SegmentClass &_ctor_arg;
	fixed_node<AI::Civilian::Journey::RoadNormalLaneSegmentClass,fuz::fixed_list_node_pointers> *to;
	RoadNormalLaneSegmentClass &from;
	void *place;
	RoadNormalLaneSegmentClass &val;
	RoadNormalLaneSegmentClass &_ctor_arg;
	SegmentClass &_ctor_arg;
}

fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy>& fuz::fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass, 16, ri::fuz_container_failure_policy>::operator=(fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> &rhs) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_node;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
}

fixed_list_node_pointers* fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass, 16, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(RoadNormalLaneJunctionExitSegmentClass &val) {
	fixed_node<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,fuz::fixed_list_node_pointers> *to;
	RoadNormalLaneJunctionExitSegmentClass &from;
	void *place;
	RoadNormalLaneJunctionExitSegmentClass &val;
	RoadNormalLaneJunctionExitSegmentClass &_ctor_arg;
	SegmentClass &_ctor_arg;
	fixed_node<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,fuz::fixed_list_node_pointers> *to;
	RoadNormalLaneJunctionExitSegmentClass &from;
	void *place;
	RoadNormalLaneJunctionExitSegmentClass &val;
	RoadNormalLaneJunctionExitSegmentClass &_ctor_arg;
	SegmentClass &_ctor_arg;
}

fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy>& fuz::fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass, 16, ri::fuz_container_failure_policy>::operator=(fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy> &rhs) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_node;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<AI::Civilian::Journey::SegmentTypeEnum, 32, ri::fuz_container_failure_policy>::push_back(SegmentTypeEnum &val) {
	fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	SegmentTypeEnum &val;
	fixed_node<AI::Civilian::Journey::SegmentTypeEnum,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	SegmentTypeEnum &from;
	fixed_node<AI::Civilian::Journey::SegmentTypeEnum,fuz::fixed_list_node_pointers> *to;
	void *place;
	SegmentTypeEnum &val;
	SegmentTypeEnum &from;
	fixed_node<AI::Civilian::Journey::SegmentTypeEnum,fuz::fixed_list_node_pointers> *to;
	void *place;
	SegmentTypeEnum &val;
	fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy> *this;
}

fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy>& fuz::fixed_list<AI::Civilian::Journey::SegmentTypeEnum, 32, ri::fuz_container_failure_policy>::operator=(fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy> &rhs) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy> *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<AI::Civilian::Journey::SegmentClass *, 32, ri::fuz_container_failure_policy>::push_back(SegmentClass *&val) {
	fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	SegmentClass *&val;
	fixed_node<AI::Civilian::Journey::SegmentClass *,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	SegmentClass *&from;
	fixed_node<AI::Civilian::Journey::SegmentClass *,fuz::fixed_list_node_pointers> *to;
	void *place;
	SegmentClass *&val;
	SegmentClass *&from;
	fixed_node<AI::Civilian::Journey::SegmentClass *,fuz::fixed_list_node_pointers> *to;
	void *place;
	SegmentClass *&val;
	fixed_list<AI::Civilian::Journey::SegmentClass *,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentClass *,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentClass *,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentClass *,32,ri::fuz_container_failure_policy> *this;
}

bool AI::Civilian::Journey::Class::addPossible() {}

void AI::Civilian::Journey::Class::add(float length) {
	float newLength;
}

bool AI::Civilian::Journey::Class::addRoadNormalLanePossible() {}

bool AI::Civilian::Journey::Class::addRoadNormalLaneJunctionExitPossible() {}
