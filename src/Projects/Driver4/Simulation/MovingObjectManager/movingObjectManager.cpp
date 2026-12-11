// STATUS: PORTED tester gaps: 0x276e50 locationOccupied + 0x276fa0 inCylinder FAIL ~15% trials (PS2 calls GetPosition, port no call): typesToConciderArray[m_type] reads bool* arg (4 entries) past a 1-element test buffer; code matches asm
// note (retest 2026-12-11, ticked per OOB/PC-size policy; code matches asm): remaining FAILs are tester/PC-layout gaps: tester: locationOccupied/inCylinder: typesToConciderArray[m_type] reads past 1-element test bool buffer
// bucket: manual   PS2 file: Projects/Driver4/Simulation/MovingObjectManager/movingObjectManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/MovingObjectManager/movingObjectManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <cfloat>
#include <cmath>

namespace {
struct V4 { float x, y, z, w; };
static inline V4 ld(const MAv4 &v) { const float *f = AP_F4(v.m_Vector); return V4{f[0], f[1], f[2], f[3]}; }
static inline V4 sub(V4 a, V4 b) { return V4{a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w}; }
static inline V4 add(V4 a, V4 b) { return V4{a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w}; }
static inline V4 mul(V4 a, V4 b) { return V4{a.x * b.x, a.y * b.y, a.z * b.z, a.w * b.w}; }
static inline V4 scale(V4 a, float k) { return V4{a.x * k, a.y * k, a.z * k, a.w * k}; }
// vmul.xyzw + vaddy.x + vaddz.x
static inline float dot3(V4 a, V4 b) { V4 m = mul(a, b); return (m.x + m.y) + m.z; }
// PS2 FPU: sqrt.s of a negative gives sqrt(|x|)
static inline float ps2_sqrt(float x) { return sqrtf(fabsf(x)); }
}

// 0x276d60 MovingObjectManagerClass::addMovingObject
void MovingObjectManagerClass::addMovingObject(struct MovingObjectManagerElementClass &element) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MovingObjectManagerElementClass &__val;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_MovingObjectManagerElementClass_256_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __first;
	// struct MovingObjectManagerElementClass &__y;
	// struct MovingObjectManagerElementClass &rhs;
	// struct MovingObjectManagerElementClass &val;
	// struct fixed_node_MovingObjectManagerElementClass_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *to;
	// struct MovingObjectManagerElementClass &from;
	// void *place;
	auto &list = this->m_elementList;
	if (!((uint32)list.m_allocator.m_size < 0x100)) return;
	struct fixed_list_node_pointers *end = &list.m_end;
	// inlined std::find(begin, end, element) (operator== compares type and pointer)
	struct fixed_list_node_pointers *it = list.m_end.next;
	while (it != end) {
		auto *n = static_cast<fixed_node_MovingObjectManagerElementClass_fuz__fixed_list_node_pointers_ *>(it);
		bool same = false;
		if (n->value.m_type == element.m_type) same = n->value.m_ptr.m_pPointer == element.m_ptr.m_pPointer;
		if (same) break;
		it = it->next;
	}
	if (it != end) return;
	// inlined push_back
	struct fixed_list_node_pointers *nodePtrs = list.m_allocator.m_next_free;
	auto *node = reinterpret_cast<fixed_list_node_MovingObjectManagerElementClass_ *>(nodePtrs);
	if ((uint32)list.m_allocator.m_num_freed != 0) {
		struct fixed_list_node_pointers *nextFree = nodePtrs->prev;
		node->value.m_type = element.m_type;
		node->value.m_ptr.m_pPointer = element.m_ptr.m_pPointer;
		list.m_allocator.m_next_free = nextFree;
		list.m_allocator.m_num_freed = (uint32)list.m_allocator.m_num_freed - 1;
	} else {
		node->value.m_type = element.m_type;
		node->value.m_ptr.m_pPointer = element.m_ptr.m_pPointer;
		list.m_allocator.m_next_free = &(node + 1)->pointers;
	}
	list.m_allocator.m_size = (uint32)list.m_allocator.m_size + 1;
	nodePtrs->prev = list.m_end.prev;
	nodePtrs->next = end;
	list.m_end.prev->next = nodePtrs;
	list.m_end.prev = nodePtrs;
}

// 0x276e50 MovingObjectManagerClass::locationOccupied
bool MovingObjectManagerClass::locationOccupied(struct MAv4 position, struct MAv4 directionUnit, float speed, float radius, float heightTolerance, float time, bool *typesToConciderArray) {
	// locals in the PS2 build (incl. inlined callees):
	// float speed;
	// float time;
	// MAreal result;
	// uint128_t t2;
	// uint128_t t1;
	// MAreal dummy;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_MovingObjectManagerElementClass_256_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct MovingObjectManagerFindIfMovingObjectLocatedHereClass __pred;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_MovingObjectManagerElementClass_256_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __first;
	// inlined predicate constructor
	MovingObjectManagerFindIfMovingObjectLocatedHereClass pred;
	V4 pos = ld(position), dir = ld(directionUnit);
	float change = speed * time;
	V4 positionChange = scale(dir, change);
	V4 after = add(pos, positionChange);
	AP_COPY4(pred.m_position.m_Vector, position.m_Vector);
	AP_COPY4(pred.m_directionUnit.m_Vector, directionUnit.m_Vector);
	pred.m_positionDotDirectionUnit = dot3(pos, dir);
	pred.m_speed = speed;
	pred.m_radius = radius;
	pred.m_heightTolerance = heightTolerance;
	pred.m_time = time;
	AP_SET4(pred.m_positionChange.m_Vector, positionChange.x, positionChange.y, positionChange.z, positionChange.w);
	pred.m_positionChangeLength = change;
	pred.m_positionChangeLengthSquared = change * change;
	AP_SET4(pred.m_positionAfterChange.m_Vector, after.x, after.y, after.z, after.w);
	for (int i = 0; i < 4; i++) pred.m_typesToConciderArray[i] = typesToConciderArray[i];
	// inlined std::find_if (the predicate is copied by value, then called out of line)
	MovingObjectManagerFindIfMovingObjectLocatedHereClass predCopy = pred;
	struct fixed_list_node_pointers *end = &this->m_elementList.m_end;
	struct fixed_list_node_pointers *it = this->m_elementList.m_end.next;
	while (it != end) {
		auto *n = static_cast<fixed_node_MovingObjectManagerElementClass_fuz__fixed_list_node_pointers_ *>(it);
		if (predCopy(n->value)) break;
		it = it->next;
	}
	return end != it;
}

// 0x276fa0 MovingObjectManagerClass::inCylinder
unsigned int MovingObjectManagerClass::inCylinder(struct MAv4 position, float radiusSquared, float heightTolerance, bool *typesToConciderArray, struct CAutoPtr_const_IMovingObject_int_ *inCylinderMovingObjectPtrArray, unsigned int inCylinderMovingObjectPtrArraySize) {
	// locals in the PS2 build (incl. inlined callees):
	// float topPosition;
	// float bottomPosition;
	// unsigned int numberOfElementsInCylinder;
	// MAreal result;
	// uint128_t t1;
	// uint128_t t2;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_MovingObjectManagerElementClass_256_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ elementListIterator;
	// struct MAv4 movingObjectPosition;
	V4 p = ld(position);
	float bottomPosition = p.y - heightTolerance;
	float topPosition = p.y + heightTolerance;
	V4 flat = V4{p.x, 0.0f, p.z, 1.0f};
	unsigned int numberOfElementsInCylinder = 0;
	struct fixed_list_node_pointers *end = &this->m_elementList.m_end;
	struct fixed_list_node_pointers *it = this->m_elementList.m_end.next;
	while (it != end && numberOfElementsInCylinder < inCylinderMovingObjectPtrArraySize) {
		auto *n = static_cast<fixed_node_MovingObjectManagerElementClass_fuz__fixed_list_node_pointers_ *>(it);
		if (typesToConciderArray[(int)n->value.m_type]) {
			IMovingObject *obj = n->value.m_ptr.m_pPointer;
			MAv4 objPos = obj->GetPosition();
			V4 o = ld(objPos);
			if (bottomPosition < o.y && o.y < topPosition) {
				V4 oFlat = V4{o.x, 0.0f, o.z, 1.0f};
				V4 d = sub(flat, oFlat);
				if (dot3(d, d) < radiusSquared) {
					inCylinderMovingObjectPtrArray->m_pPointer = obj;
					numberOfElementsInCylinder++;
					inCylinderMovingObjectPtrArray++;
				}
			}
		}
		it = it->next;
	}
	return numberOfElementsInCylinder;
}

// 0x2772b0 MovingObjectManagerClass::addMovingObjectPossible
bool MovingObjectManagerClass::addMovingObjectPossible() {
  return (uint32)(this->m_elementList).m_allocator.m_size < 0x100;
}

// 0x2772c0 MovingObjectManagerClass::removeMovingObject
void MovingObjectManagerClass::removeMovingObject(struct MovingObjectManagerElementClass &element) {
	this->m_elementList.remove(element);
}

// 0x3b6f60 MovingObjectManagerFindIfMovingObjectLocatedHereClass::operator()
bool MovingObjectManagerFindIfMovingObjectLocatedHereClass::operator()(struct MovingObjectManagerElementClass &element) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 movingObjectPosition;
	// float combinedRadius;
	// MAreal result;
	// struct MAv4 movingObjectVelocity;
	// struct MAv4 closestPositionToMovingObjectClosestPosition;
	// MAreal dummy;
	// struct MAv4 result;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv4 &rhs;
	// float s;
	// MAreal s;
	// struct MAv4 movingObjectDirectionUnit;
	// float movingObjectPositionChangeLength;
	// float t;
	// struct MAv4 closestPosition;
	// struct MAv4 movingObjectClosestPosition;
	// struct MAv4 linePositionArray[2];
	// struct MAv4 lineDirectionArray[2];
	// float lineLengthArray[2];
	// struct MAv4 pointPositionArray[4];
	// float smallestClosestDistanceSquared;
	// unsigned int lineIndex;
	// unsigned int pointIndex;
	// float parameter;
	// MAreal x;
	// Hand-written from the asm (0x3b6f60)
	if (!this->m_typesToConciderArray[(int)element.m_type]) return false;
	IMovingObject *obj = element.m_ptr.m_pPointer;
	MAv4 objPosition = obj->GetPosition();
	V4 movingObjectPosition = ld(objPosition);
	float combinedRadius = obj->GetBoundingRadius() + this->m_radius;
	V4 myPos = ld(this->m_position);
	V4 toMe = sub(myPos, movingObjectPosition);
	float far = combinedRadius + 100.0f;
	if (!(dot3(toMe, toMe) < far * far)) return false;

	MAv4 objVelocity = obj->GetVelocity();
	V4 movingObjectVelocity = ld(objVelocity);
	V4 movingObjectPositionChange = scale(movingObjectVelocity, this->m_time);
	float objChangeLengthSquared = dot3(movingObjectPositionChange, movingObjectPositionChange);
	const float eps = 1e-05f;   // 0x3727c5ac
	V4 closest;                 // closestPositionToMovingObjectClosestPosition
	float combinedRadiusSquared = 0.0f;

	if (objChangeLengthSquared <= eps) {
		if (this->m_speed <= eps) {
			// neither moves
			combinedRadiusSquared = combinedRadius * combinedRadius;
			closest = sub(movingObjectPosition, myPos);
		} else {
			// only this one moves: closest point on our segment
			V4 dir = ld(this->m_directionUnit);
			float t = dot3(movingObjectPosition, dir) - this->m_positionDotDirectionUnit;
			combinedRadiusSquared = combinedRadius * combinedRadius;
			if (t < 0.0f) {
				closest = sub(movingObjectPosition, myPos);
			} else if (this->m_positionChangeLength < t) {
				closest = sub(movingObjectPosition, ld(this->m_positionAfterChange));
			} else {
				closest = sub(movingObjectPosition, add(myPos, scale(dir, t)));
			}
		}
	} else if (this->m_speed <= eps) {
		// only the other one moves: closest point on its segment
		float s = ps2_sqrt(dot3(movingObjectVelocity, movingObjectVelocity));
		V4 dirUnit;
		if (eps < s) dirUnit = scale(movingObjectVelocity, 1.0f / s);
		else dirUnit = V4{0.0f, 0.0f, 1.0f, 0.0f};
		float t = dot3(myPos, dirUnit) - dot3(movingObjectPosition, dirUnit);
		float objLength = s * this->m_time;
		combinedRadiusSquared = combinedRadius * combinedRadius;
		if (t < 0.0f) {
			closest = sub(movingObjectPosition, myPos);
		} else if (objLength < t) {
			closest = sub(add(movingObjectPosition, movingObjectPositionChange), myPos);
		} else {
			closest = sub(add(movingObjectPosition, scale(dirUnit, t)), myPos);
		}
	} else {
		// both move: closest points of the two lines
		V4 pc = ld(this->m_positionChange);
		V4 v = movingObjectPositionChange;
		V4 cr = V4{pc.y * v.z - v.y * pc.z, pc.z * v.x - v.z * pc.x, pc.x * v.y - v.x * pc.y, 0.0f};
		V4 negV = V4{0.0f - v.x, 0.0f - v.y, 0.0f - v.z, 1.0f - v.w};
		V4 negPc = V4{0.0f - pc.x, 0.0f - pc.y, 0.0f - pc.z, 1.0f - pc.w};
		float crossLengthSquared = dot3(cr, cr);
		float pcDotToMe = dot3(pc, toMe);       // f5
		float toMeDotNegV = dot3(toMe, negV);   // f6
		float vDotNegPc = dot3(v, negPc);       // f7
		float vLengthSquared = dot3(v, v);      // f3
		float inv = 0.0f;
		if (!(crossLengthSquared == 0.0f)) inv = 1.0f / crossLengthSquared;
		float a = (vDotNegPc * toMeDotNegV - vLengthSquared * pcDotToMe) * inv;
		float b = (vDotNegPc * pcDotToMe - this->m_positionChangeLengthSquared * toMeDotNegV) * inv;
		V4 movingObjectClosestPosition = movingObjectPosition;   // vf9
		V4 closestPosition = myPos;                              // vf8
		if (0.0f < a && a < 1.0f && 0.0f < b && b < 1.0f) {
			movingObjectClosestPosition = add(movingObjectClosestPosition, scale(v, b));
			closestPosition = add(closestPosition, scale(pc, a));
			combinedRadiusSquared = combinedRadius * combinedRadius;
		} else {
			float s = ps2_sqrt(dot3(movingObjectVelocity, movingObjectVelocity));
			V4 dirUnit;
			if (eps < s) dirUnit = scale(movingObjectVelocity, 1.0f / s);
			else dirUnit = V4{0.0f, 0.0f, 1.0f, 0.0f};
			combinedRadiusSquared = combinedRadius * combinedRadius;
			V4 linePositionArray[2] = {myPos, movingObjectPosition};
			V4 lineDirectionArray[2] = {ld(this->m_directionUnit), dirUnit};
			float lineLengthArray[2] = {this->m_positionChangeLength, s * this->m_time};
			V4 pointPositionArray[4] = {movingObjectPosition, add(movingObjectPosition, v), myPos, ld(this->m_positionAfterChange)};
			float smallestClosestDistanceSquared = FLT_MAX;   // DAT_00442320
			for (unsigned int lineIndex = 0; lineIndex < 2; lineIndex++) {
				V4 lp = linePositionArray[lineIndex];
				V4 ldir = lineDirectionArray[lineIndex];
				for (unsigned int pointIndex = 0; pointIndex < 2; pointIndex++) {
					V4 point = pointPositionArray[lineIndex * 2 + pointIndex];
					float parameter = dot3(sub(point, lp), ldir);
					if (parameter < 0.0f) parameter = 0.0f;
					else if (lineLengthArray[lineIndex] < parameter) parameter = lineLengthArray[lineIndex];
					V4 onLine = add(lp, scale(ldir, parameter));
					V4 d = sub(onLine, point);
					float d2 = dot3(d, d);
					if (d2 < smallestClosestDistanceSquared) {
						closestPosition = point;
						smallestClosestDistanceSquared = d2;
						movingObjectClosestPosition = onLine;
					}
				}
			}
		}
		closest = sub(movingObjectClosestPosition, closestPosition);
	}

	float horizontal = closest.x * closest.x + closest.z * closest.z;
	float height = obj->movingObjectHeight();
	if (!(horizontal < combinedRadiusSquared)) return false;
	return fabsf(closest.y) < this->m_heightTolerance + height;
}
