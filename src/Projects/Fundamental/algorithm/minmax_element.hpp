// STATUS: PORTED untested: 0x3bd578(1 trial, others crash on random pointers), 0x3bd678, 0x3bd778 (same; reviewed by hand)
// bucket: auto   PS2 file: Projects/Fundamental/algorithm/minmax_element.hpp
// Bodies: python3 -I tools/agent.py body Projects/Fundamental/algorithm/minmax_element.hpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3bd578 pair<AI::Road::NormalLane::Class *, AI::Road::NormalLane::Class *> ri::minmax_element<AI::Road::NormalLane::Class *, litter_manager::position_x_less_than>
struct pair_const_AI__Road__NormalLane__Class___const_AI__Road__NormalLane__Class___ pair_AI__Road__NormalLane__Class____AI__Road__NormalLane__Class____ri__minmax_element_AI__Road__NormalLane__Class____litter_manager__position_x_less_than_(struct AI__Road__NormalLane__Class *begin, struct AI__Road__NormalLane__Class *end, struct position_x_less_than pred) {
	// locals in the PS2 build (incl. inlined callees):
	// struct pair_const_AI__Road__NormalLane__Class___const_AI__Road__NormalLane__Class___ result;
	// struct AI__Road__NormalLane__Class &rhs;
	// struct AI__Road__NormalLane__Class &lhs;
	// PS2 asm: first = min, second = max of x (offsetPosition().x) over [begin+1, end); both start at begin.
	// Element stride is the PC element size (pointer arithmetic).
	struct pair_const_AI__Road__NormalLane__Class___const_AI__Road__NormalLane__Class___ result;
	result.first = begin;
	result.second = begin;
	if (begin == end) {
		return result;
	}
	for (AI__Road__NormalLane__Class *cur = begin + 1; cur != end; cur = cur + 1) {
		// calls in PS2 order: offsetPosition(cur), offsetPosition(first), then (second, cur)
		float xCur = cur->offsetPosition().m_Vector.v[0];
		float xFirst = result.first->offsetPosition().m_Vector.v[0];
		if (xCur < xFirst) {
			result.first = cur;
		}
		float xSecond = result.second->offsetPosition().m_Vector.v[0];
		float xCur2 = cur->offsetPosition().m_Vector.v[0];
		if (xSecond < xCur2) {
			result.second = cur;
		}
	}
	return result;
}

// 0x3bd678 pair<AI::Road::ParkingLane::Class *, AI::Road::ParkingLane::Class *> ri::minmax_element<AI::Road::ParkingLane::Class *, litter_manager::position_x_less_than>
struct pair_const_AI__Road__ParkingLane__Class___const_AI__Road__ParkingLane__Class___ pair_AI__Road__ParkingLane__Class____AI__Road__ParkingLane__Class____ri__minmax_element_AI__Road__ParkingLane__Class____litter_manager__position_x_less_than_(struct AI__Road__ParkingLane__Class *begin, struct AI__Road__ParkingLane__Class *end, struct position_x_less_than pred) {
	// locals in the PS2 build (incl. inlined callees):
	// struct pair_const_AI__Road__ParkingLane__Class___const_AI__Road__ParkingLane__Class___ result;
	// struct AI__Road__ParkingLane__Class &rhs;
	// struct AI__Road__ParkingLane__Class &lhs;
	// PS2 asm: same algorithm as NormalLane (first = min x, second = max x), element stride 8 on PS2
	struct pair_const_AI__Road__ParkingLane__Class___const_AI__Road__ParkingLane__Class___ result;
	result.first = begin;
	result.second = begin;
	if (begin == end) {
		return result;
	}
	for (AI__Road__ParkingLane__Class *cur = begin + 1; cur != end; cur = cur + 1) {
		float xCur = cur->offsetPosition().m_Vector.v[0];
		float xFirst = result.first->offsetPosition().m_Vector.v[0];
		if (xCur < xFirst) {
			result.first = cur;
		}
		float xSecond = result.second->offsetPosition().m_Vector.v[0];
		float xCur2 = cur->offsetPosition().m_Vector.v[0];
		if (xSecond < xCur2) {
			result.second = cur;
		}
	}
	return result;
}

// 0x3bd778 pair<AI::Road::PavementLane::Class *, AI::Road::PavementLane::Class *> ri::minmax_element<AI::Road::PavementLane::Class *, litter_manager::position_x_less_than>
struct pair_const_AI__Road__PavementLane__Class___const_AI__Road__PavementLane__Class___ pair_AI__Road__PavementLane__Class____AI__Road__PavementLane__Class____ri__minmax_element_AI__Road__PavementLane__Class____litter_manager__position_x_less_than_(struct AI__Road__PavementLane__Class *begin, struct AI__Road__PavementLane__Class *end, struct position_x_less_than pred) {
	// locals in the PS2 build (incl. inlined callees):
	// struct pair_const_AI__Road__PavementLane__Class___const_AI__Road__PavementLane__Class___ result;
	// struct AI__Road__PavementLane__Class &rhs;
	// struct AI__Road__PavementLane__Class &lhs;
	// PS2 asm: same algorithm as NormalLane (first = min x, second = max x), element stride 22 on PS2
	struct pair_const_AI__Road__PavementLane__Class___const_AI__Road__PavementLane__Class___ result;
	result.first = begin;
	result.second = begin;
	if (begin == end) {
		return result;
	}
	for (AI__Road__PavementLane__Class *cur = begin + 1; cur != end; cur = cur + 1) {
		float xCur = cur->offsetPosition().m_Vector.v[0];
		float xFirst = result.first->offsetPosition().m_Vector.v[0];
		if (xCur < xFirst) {
			result.first = cur;
		}
		float xSecond = result.second->offsetPosition().m_Vector.v[0];
		float xCur2 = cur->offsetPosition().m_Vector.v[0];
		if (xSecond < xCur2) {
			result.second = cur;
		}
	}
	return result;
}

