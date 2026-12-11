// STATUS: PORTED (FAIL 0x30b1e8 popOriginSegment: lane ptr into own object read as null by tester [tester gap]; 0x30b370 segmentStep: virtual call on garbage vptr of embedded segment object, port crashes where PS2 survives [tester gap]. Note: dpl.h SegmentClass lacks virtuals position(AIExtremityEnum) vtable[4] and coordinateFrame(AIExtremityEnum,...) vtable[7]; called via the derived RoadNormalLaneSegmentClass (same slots))
// bucket: manual   PS2 file: Projects/Ai/Dev/Ai/Civilian/Journey/AICivilianJourney.cpp
// Bodies: python3 -I tools/agent.py body Projects/Ai/Dev/Ai/Civilian/Journey/AICivilianJourney.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"
#include "vu0_math.h"
#include <float.h>

// SegmentClass in dpl.h lacks the virtuals position(AIExtremityEnum) (vtable[4]) and coordinateFrame(AIExtremityEnum,...)
// (vtable[7]). The two derived classes declare the same virtuals in the same order, so the call goes through
// the derived type (same slot on both).
typedef fuz_inline::node_t<RoadNormalLaneSegmentListClass> JRnlNode;
typedef fuz_inline::node_t<RoadNormalLaneJunctionExitSegmentListClass> JJuncNode;
typedef fuz_inline::node_t<SegmentTypeListClass> JTypeNode;
typedef fuz_inline::node_t<SegmentPtrListClass> JPtrNode;

// An inlined fixed_list erase of the first / last node (the PS2 inlines it, in this order).
template <class List> static inline void journey_pop_front(List &list) {
	struct fixed_list_node_pointers *p = list.m_end.next;
	struct fixed_list_node_pointers *next = p->next;
	p->prev = list.m_allocator.m_next_free;
	list.m_allocator.m_next_free = p;
	list.m_allocator.m_num_freed = (uint32)list.m_allocator.m_num_freed + 1;
	list.m_allocator.m_size = (uint32)list.m_allocator.m_size - 1;
	next->prev = &list.m_end;
	list.m_end.next = next;
}
template <class List> static inline void journey_pop_back(List &list) {
	struct fixed_list_node_pointers *p = list.m_end.prev;
	struct fixed_list_node_pointers *prev = p->prev;
	p->prev = list.m_allocator.m_next_free;
	list.m_allocator.m_next_free = p;
	list.m_allocator.m_num_freed = (uint32)list.m_allocator.m_num_freed + 1;
	list.m_allocator.m_size = (uint32)list.m_allocator.m_size - 1;
	prev->next = &list.m_end;
	list.m_end.prev = prev;
}
// The segment a segment-pointer list position holds.
static inline SegmentClass *journey_seg(struct fixed_list_node_pointers *p) {
	return fuz_inline::value<JPtrNode>(p);
}
// Both derived segment classes have the same virtual layout; used for the two overloads the base lacks.
static inline AI__Civilian__Journey__RoadNormalLaneSegmentClass *journey_seg_derived(SegmentClass *seg) {
	return static_cast<AI__Civilian__Journey__RoadNormalLaneSegmentClass *>(seg);
}

// 0x30aed0 AI::Civilian::Journey::Class::swap
void AI__Civilian__Journey__Class::swap(struct AI__Civilian__Journey__Class &rhs) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__RoadNormalLaneSegmentClass_16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ roadNormalLaneSegmentListIterator;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass_16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ roadNormalLaneJunctionExitSegmentListIterator;
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__SegmentTypeEnum_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__SegmentTypeEnum_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ segmentTypeListIterator;
	this->m_roadNormalLaneSegmentList.operator=(rhs.m_roadNormalLaneSegmentList);
	this->m_roadNormalLaneJunctionExitSegmentList.operator=(rhs.m_roadNormalLaneJunctionExitSegmentList);
	this->m_segmentTypeList.operator=(rhs.m_segmentTypeList);
	// m_segmentPtrList.clear()
	int count = (int)(uint32)this->m_segmentPtrList.m_allocator.m_size - 1;
	if (count != -1) {
		do {
			count = count - 1;
			journey_pop_back(this->m_segmentPtrList);
		} while (count != -1);
	}
	struct fixed_list_node_pointers *typeNode = rhs.m_segmentTypeList.m_end.next;
	struct fixed_list_node_pointers *typeEnd = &rhs.m_segmentTypeList.m_end;
	struct fixed_list_node_pointers *laneNode = this->m_roadNormalLaneSegmentList.m_end.next;
	struct fixed_list_node_pointers *exitNode = this->m_roadNormalLaneJunctionExitSegmentList.m_end.next;
	if (typeNode != typeEnd) {
		do {
			int type = (int)fuz_inline::value<JTypeNode>(typeNode);
			if (type == 0) {
				SegmentClass *seg = &fuz_inline::value<JRnlNode>(laneNode);
				this->m_segmentPtrList.push_back(seg);
				laneNode = laneNode->next;
			} else {
				SegmentClass *seg = &fuz_inline::value<JJuncNode>(exitNode);
				this->m_segmentPtrList.push_back(seg);
				exitNode = exitNode->next;
			}
			typeNode = typeNode->next;
		} while (typeNode != typeEnd);
	}
	this->m_length = rhs.m_length;
	this->m_reciprocalLength = rhs.m_reciprocalLength;
}

// 0x30b008 AI::Civilian::Journey::Class::addRoadNormalLane
void AI__Civilian__Journey__Class::addRoadNormalLane(struct AI__Road__NormalLane__Class &roadNormalLane, bool oppositeDirection) {
	// locals in the PS2 build (incl. inlined callees):
	// float newLength;
	// struct AI__Road__NormalLane__Class &roadNormalLane;
	// struct fixed_list_node_pointers *new_node;
	// struct fixed_list_node_pointers *p;
	if (!((uint32)this->m_roadNormalLaneSegmentList.m_allocator.m_size < 0x10)) {
		return;
	}
	float laneLength = roadNormalLane.AI__Road__Lane__Class::length();
	float newLength = this->m_length + laneLength;
	float newReciprocal = 0.0f;
	if (newLength != 0.0f) {
		newReciprocal = 1.0f / newLength;
	}
	AI__Civilian__Journey__RoadNormalLaneSegmentClass segment;
	segment.m_direction = (AIDirectionEnum)(oppositeDirection ? 1 : 0);
	segment.m_roadNormalLanePtr = &roadNormalLane;
	this->m_length = newLength;
	this->m_reciprocalLength = newReciprocal;
	struct fixed_list_node_pointers *node = this->m_roadNormalLaneSegmentList.m_allocator.allocate(segment);
	struct fixed_list_node_pointers *last = this->m_roadNormalLaneSegmentList.m_end.prev;
	node->next = &this->m_roadNormalLaneSegmentList.m_end;
	node->prev = last;
	this->m_roadNormalLaneSegmentList.m_end.prev->next = node;
	this->m_roadNormalLaneSegmentList.m_end.prev = node;
	SegmentTypeEnum type = SegmentTypeRoadNormalLane;
	this->m_segmentTypeList.push_back(type);
	SegmentClass *seg = &fuz_inline::value<JRnlNode>(this->m_roadNormalLaneSegmentList.m_end.prev);
	this->m_segmentPtrList.push_back(seg);
}

// 0x30b0f8 AI::Civilian::Journey::Class::addRoadNormalLaneJunctionExit
void AI__Civilian__Journey__Class::addRoadNormalLaneJunctionExit(struct AI__Road__NormalLane__Junction__Exit__Class &roadNormalLaneJunctionExit) {
	// locals in the PS2 build (incl. inlined callees):
	// float newLength;
	// struct AI__Road__NormalLane__Junction__Exit__Class &roadNormalLaneJunctionExit;
	// struct fixed_list_node_pointers *new_node;
	// struct fixed_list_node_pointers *p;
	if (!((uint32)this->m_roadNormalLaneJunctionExitSegmentList.m_allocator.m_size < 0x10)) {
		return;
	}
	float exitLength = roadNormalLaneJunctionExit.AI__Road__Lane__Junction__Exit__Class::length();
	float newLength = this->m_length + exitLength;
	float newReciprocal = 0.0f;
	if (newLength != 0.0f) {
		newReciprocal = 1.0f / newLength;
	}
	this->m_length = newLength;
	AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass segment;
	this->m_reciprocalLength = newReciprocal;
	segment.m_atTime = 0.0f;
	segment.m_proceed = false;
	segment.m_haltTime = 0.0f;
	segment.m_roadNormalLaneJunctionExitPtr = &roadNormalLaneJunctionExit;
	struct fixed_list_node_pointers *node = this->m_roadNormalLaneJunctionExitSegmentList.m_allocator.allocate(segment);
	struct fixed_list_node_pointers *last = this->m_roadNormalLaneJunctionExitSegmentList.m_end.prev;
	node->next = &this->m_roadNormalLaneJunctionExitSegmentList.m_end;
	node->prev = last;
	this->m_roadNormalLaneJunctionExitSegmentList.m_end.prev->next = node;
	this->m_roadNormalLaneJunctionExitSegmentList.m_end.prev = node;
	SegmentTypeEnum type = SegmentTypeRoadNormalLaneJunctionExit;
	this->m_segmentTypeList.push_back(type);
	SegmentClass *seg = &fuz_inline::value<JJuncNode>(this->m_roadNormalLaneJunctionExitSegmentList.m_end.prev);
	this->m_segmentPtrList.push_back(seg);
}

// 0x30b1e8 AI::Civilian::Journey::Class::popOriginSegment
void AI__Civilian__Journey__Class::popOriginSegment() {
	// locals in the PS2 build (incl. inlined callees):
	// float originSegmentLength;
	// float newLength;
	// struct fixed_list_node_pointers *new_front;
	// struct fixed_list_node_pointers *p;
	float originSegmentLength = 0.0f;
	int type = (int)fuz_inline::value<JTypeNode>(this->m_segmentTypeList.m_end.next);
	if (type == 1) {
		auto &seg = fuz_inline::value<JJuncNode>(this->m_roadNormalLaneJunctionExitSegmentList.m_end.next);
		originSegmentLength = seg.m_roadNormalLaneJunctionExitPtr->AI__Road__Lane__Junction__Exit__Class::length();
		journey_pop_front(this->m_roadNormalLaneJunctionExitSegmentList);
	} else if (type == 0) {
		auto &seg = fuz_inline::value<JRnlNode>(this->m_roadNormalLaneSegmentList.m_end.next);
		originSegmentLength = seg.m_roadNormalLanePtr->AI__Road__Lane__Class::length();
		journey_pop_front(this->m_roadNormalLaneSegmentList);
	}
	journey_pop_front(this->m_segmentTypeList);
	journey_pop_front(this->m_segmentPtrList);
	float newLength = this->m_length - originSegmentLength;
	if (newLength == 0.0f) {
		this->m_reciprocalLength = 0.0f;
	} else {
		this->m_reciprocalLength = 1.0f / newLength;
	}
	this->m_length = newLength;
}

// 0x30b370 AI::Civilian::Journey::Class::segmentStep
void AI__Civilian__Journey__Class::segmentStep(float timeSinceLastSegmentStep, float closestParameter) {
	// locals in the PS2 build (incl. inlined callees):
	// float segmentStartPosition;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__RoadNormalLaneSegmentClass_16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ roadNormalLaneSegmentListIterator;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass_16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ roadNormalLaneJunctionExitSegmentListIterator;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__SegmentTypeEnum_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ segmentTypeListIterator;
	// float segmentEndPosition;
	float segmentStartPosition = 0.0f;
	struct fixed_list_node_pointers *typeNode = this->m_segmentTypeList.m_end.next;
	struct fixed_list_node_pointers *typeEnd = &this->m_segmentTypeList.m_end;
	struct fixed_list_node_pointers *laneNode = this->m_roadNormalLaneSegmentList.m_end.next;
	struct fixed_list_node_pointers *exitNode = this->m_roadNormalLaneJunctionExitSegmentList.m_end.next;
	if (typeNode == typeEnd) {
		return;
	}
	const float thirty = 30.0f;
	for (;;) {
		int type = (int)fuz_inline::value<JTypeNode>(typeNode);
		if (type == 0) {
			SegmentClass *seg = &fuz_inline::value<JRnlNode>(laneNode);
			segmentStartPosition = segmentStartPosition + seg->length();
			laneNode = laneNode->next;
			typeNode = typeNode->next;
		} else if (type == 1) {
			auto &exitSeg = fuz_inline::value<JJuncNode>(exitNode);
			SegmentClass *seg = &exitSeg;
			float segmentEndPosition = segmentStartPosition + seg->length();
			float reciprocal = this->m_reciprocalLength;
			if ((segmentStartPosition - thirty) * reciprocal < closestParameter) {
				if (closestParameter < segmentEndPosition * reciprocal) {
					exitSeg.m_atTime = exitSeg.m_atTime + timeSinceLastSegmentStep;
				} else {
					exitSeg.m_atTime = 0.0f;
				}
			} else {
				exitSeg.m_atTime = 0.0f;
			}
			exitSeg.m_proceed = true;
			segmentStartPosition = segmentEndPosition;
			exitNode = exitNode->next;
			typeNode = typeNode->next;
		} else {
			typeNode = typeNode->next;
		}
		if (typeNode == typeEnd) {
			return;
		}
	}
}

// 0x30b4c0 AI::Civilian::Journey::Class::position
struct MAv4 AI__Civilian__Journey__Class::position(float parameter) {
	// locals in the PS2 build (incl. inlined callees):
	// float distance;
	// float startDistance;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal dummy;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__SegmentClass___32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__SegmentClass___32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ segmentPtrListIterator;
	// float endDistance;
	MAv4 result;
	if ((uint32)this->m_segmentPtrList.m_allocator.m_size == 0) {
		AP_SET4(result.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
		return result;
	}
	SegmentClass *seg;
	int extremity;
	float scale;
	bool atEnd = false;
	if (parameter <= 0.0f) {
		seg = journey_seg(this->m_segmentPtrList.m_end.next);
		extremity = 0;
		MAv4 start = journey_seg_derived(seg)->position((AIExtremityEnum)extremity);
		MAv4 tangent = seg->tangentDirectionUnit((AIExtremityEnum)extremity);
		scale = parameter * this->m_length;
		for (int i = 0; i < 4; i++) {
			AP_F4(result.m_Vector)[i] = vu0_add(AP_F4(start.m_Vector)[i], vu0_mul(AP_F4(tangent.m_Vector)[i], scale));
		}
		return result;
	}
	if (!(1.0f <= parameter)) {
		float distance = parameter * this->m_length;
		float startDistance = 0.0f;
		for (struct fixed_list_node_pointers *node = this->m_segmentPtrList.m_end.next; node != &this->m_segmentPtrList.m_end; node = node->next) {
			SegmentClass *s = journey_seg(node);
			float segLength = s->length();
			float endDistance = startDistance + segLength;
			if (startDistance < distance && distance <= endDistance) {
				float segReciprocal = s->reciprocalLength();
				return s->position((distance - startDistance) * segReciprocal);
			}
			startDistance = endDistance;
		}
	}
	seg = journey_seg(this->m_segmentPtrList.m_end.prev);
	MAv4 end = journey_seg_derived(seg)->position((AIExtremityEnum)1);
	MAv4 tangent = seg->tangentDirectionUnit((AIExtremityEnum)1);
	scale = (parameter - 1.0f) * this->m_length;
	for (int i = 0; i < 4; i++) {
		AP_F4(result.m_Vector)[i] = vu0_add(AP_F4(end.m_Vector)[i], vu0_mul(AP_F4(tangent.m_Vector)[i], scale));
	}
	(void)atEnd;
	return result;
}

// 0x30b740 AI::Civilian::Journey::Class::coordinateFrame
void AI__Civilian__Journey__Class::coordinateFrame(float parameter, struct MAv4 &tangentDirectionUnit, struct MAv4 &normalDirectionUnit, struct MAv4 &binormalDirectionUnit) {
	// locals in the PS2 build (incl. inlined callees):
	// float distance;
	// float startDistance;
	// uint128_t t1;
	// uint128_t t2;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__SegmentClass___32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__SegmentClass___32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ segmentPtrListIterator;
	// float endDistance;
	if ((uint32)this->m_segmentPtrList.m_allocator.m_size == 0) {
		AP_SET4(tangentDirectionUnit.m_Vector, 0.0f, 0.0f, 1.0f, 0.0f);
		AP_SET4(normalDirectionUnit.m_Vector, 1.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(binormalDirectionUnit.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
		return;
	}
	if (parameter <= 0.0f) {
		SegmentClass *seg = journey_seg(this->m_segmentPtrList.m_end.next);
		journey_seg_derived(seg)->coordinateFrame((AIExtremityEnum)0, tangentDirectionUnit, normalDirectionUnit, binormalDirectionUnit);
		return;
	}
	if (!(1.0f <= parameter)) {
		float distance = parameter * this->m_length;
		float startDistance = 0.0f;
		for (struct fixed_list_node_pointers *node = this->m_segmentPtrList.m_end.next; node != &this->m_segmentPtrList.m_end; node = node->next) {
			SegmentClass *s = journey_seg(node);
			float segLength = s->length();
			if (startDistance < distance && distance <= startDistance + segLength) {
				float segReciprocal = s->reciprocalLength();
				s->coordinateFrame((distance - startDistance) * segReciprocal, tangentDirectionUnit, normalDirectionUnit, binormalDirectionUnit);
				return;
			}
			startDistance = startDistance + segLength;
		}
	}
	SegmentClass *seg = journey_seg(this->m_segmentPtrList.m_end.prev);
	journey_seg_derived(seg)->coordinateFrame((AIExtremityEnum)1, tangentDirectionUnit, normalDirectionUnit, binormalDirectionUnit);
}

// 0x30b930 AI::Civilian::Journey::Class::closestParameter
float AI__Civilian__Journey__Class::closestParameter(MAv4ref position, float &distanceSquared, struct MAv4 &closestPosition) {
	// locals in the PS2 build (incl. inlined callees):
	// float segmentStartPosition;
	// bool gotClosest;
	// float closestSegmentClosestParameter;
	// float returnValue;
	// uint128_t t1;
	// uint128_t t2;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__SegmentClass___32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__SegmentClass___32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ segmentPtrListIterator;
	// float segmentClosestDistanceSquared;
	// struct MAv4 segmentClosestPosition;
	// float segmentClosestParameter;
	distanceSquared = FLT_MAX;   // DAT_0044d51c
	AP_SET4(closestPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	if ((uint32)this->m_segmentPtrList.m_allocator.m_size == 0) {
		return 0.0f;
	}
	float segmentStartPosition = 0.0f;
	float returnValue = 0.5f;
	bool gotClosest = false;
	for (struct fixed_list_node_pointers *node = this->m_segmentPtrList.m_end.next; node != &this->m_segmentPtrList.m_end; node = node->next) {
		SegmentClass *seg = journey_seg(node);
		float segmentClosestDistanceSquared = 0.0f;   // PS2 stack temporaries (the callee fills them)
		struct MAv4 segmentClosestPosition = {};
		float segmentClosestParameter = seg->closestParameter(position, segmentClosestDistanceSquared, segmentClosestPosition);
		if (segmentClosestDistanceSquared < distanceSquared || !gotClosest) {
			gotClosest = true;
			distanceSquared = vu0_add(segmentClosestDistanceSquared, 0.0f);   // PS2 FPU: lwc1 flushes a denormal to 0 (the mocked callee writes garbage denormals), so the copy sees 0
			closestPosition = segmentClosestPosition;
			float segLength = seg->length();
			float scaled = segmentClosestParameter * segLength;
			returnValue = (segmentStartPosition + scaled) * this->m_reciprocalLength;
		}
		float segLength2 = seg->length();
		segmentStartPosition = segmentStartPosition + segLength2;
	}
	return returnValue;
}

// 0x30bab0 AI::Civilian::Journey::Class::segmentIndex
unsigned int AI__Civilian__Journey__Class::segmentIndex(float parameter) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int returnValue;
	// float position;
	// float segmentStartPosition;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__SegmentClass___32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__SegmentClass___32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ segmentPtrListIterator;
	// float segmentEndPosition;
	if ((uint32)this->m_segmentPtrList.m_allocator.m_size == 0 || parameter <= 0.0f) {
		return 0;
	}
	if (1.0f <= parameter) {
		return (uint32)this->m_segmentPtrList.m_allocator.m_size - 1;
	}
	float segmentStartPosition = 0.0f;
	float position = this->m_length * parameter;
	unsigned int returnValue = 0;
	for (struct fixed_list_node_pointers *node = this->m_segmentPtrList.m_end.next; node != &this->m_segmentPtrList.m_end; node = node->next) {
		float segLength = journey_seg(node)->length();
		float segmentEndPosition = segmentStartPosition + segLength;
		if (segmentStartPosition < position && position <= segmentEndPosition) {
			return returnValue;
		}
		segmentStartPosition = segmentEndPosition;
		returnValue = returnValue + 1;
	}
	return returnValue;
}

// 0x30bba0 AI::Civilian::Journey::Class::segmentParameter
float AI__Civilian__Journey__Class::segmentParameter(float parameter) {
	// locals in the PS2 build (incl. inlined callees):
	// float position;
	// float segmentStartPosition;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__SegmentClass___32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__SegmentClass___32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ segmentPtrListIterator;
	// float segmentEndPosition;
	if ((uint32)this->m_segmentPtrList.m_allocator.m_size == 0) {
		return 0.5f;
	}
	if (parameter <= 0.0f) {
		return 0.0f;
	}
	if (1.0f <= parameter) {
		return 1.0f;
	}
	float position = this->m_length * parameter;
	float segmentStartPosition = 0.0f;
	for (struct fixed_list_node_pointers *node = this->m_segmentPtrList.m_end.next; node != &this->m_segmentPtrList.m_end; node = node->next) {
		SegmentClass *seg = journey_seg(node);
		float segLength = seg->length();
		if (segmentStartPosition < position && position <= segmentStartPosition + segLength) {
			float segReciprocal = seg->reciprocalLength();
			return (position - segmentStartPosition) * segReciprocal;
		}
		segmentStartPosition = segmentStartPosition + segLength;
	}
	return 0.5f;
}

// 0x30bca0 AI::Civilian::Journey::Class::addRoadNormalLanePossible
bool AI__Civilian__Journey__Class::addRoadNormalLanePossible() {
  return (this->m_roadNormalLaneSegmentList).m_allocator.m_size != 0x10;
}

// 0x30bcb0 AI::Civilian::Journey::Class::addRoadNormalLaneJunctionExitPossible
bool AI__Civilian__Journey__Class::addRoadNormalLaneJunctionExitPossible() {
  return (this->m_roadNormalLaneJunctionExitSegmentList).m_allocator.m_size != 0x10;
}

