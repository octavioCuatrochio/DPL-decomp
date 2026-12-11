// STATUS: PARTIAL matches asm; test FAILs ~6% of trials only where first/last iterator pointers are random garbage in different objects (pointer difference / 32-bit wrap differs between PS2 world and host pointers): 0x39ae48 GetPosition arg PS2 0xfffff8 port 0x1000720; 0x39b1d8 port crash 11
// bucket: vecmath   PS2 file: Projects/Shared-All/Include/KDTree.h
// Bodies: python3 -I tools/agent.py body Projects/Shared-All/Include/KDTree.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// divu on the PS2 does not trap: quotient is 0xffffffff when dividing by zero
static inline uint32_t kd_divu(uint32_t a, uint32_t b) { return b ? a / b : 0xffffffffu; }

// 0x39ae48 void kdtree::impl::Find<2, attractor::const_iterator, attractor::AccessorObjectBase>
void void_kdtree__impl__Find_2__attractor__const_iterator__attractor__AccessorObjectBase_(struct const_iterator first, struct const_iterator last, struct Search_2_ &search, struct AccessorObjectBase &func) {
	// locals in the PS2 build (incl. inlined callees):
	// struct const_iterator split_point;
	// struct const_iterator &lhs;
	// struct const_iterator &rhs;
	// struct const_iterator temp;
	// struct const_iterator elem_iter;
	// struct Search_2_ &search;
	// struct AccessorObjectBase &func;
	// float distSq;
	// AxisType a;
	// float dist;
	// AxisType axis;
	// struct const_iterator right;
	// float distance;
  if (first.m_iter == last.m_iter) {
    return;
  }
  // PS2 32-bit arithmetic: element count = unsigned byte difference / element size
  uint32_t count = kd_divu((uint32_t)((uintptr_t)last.m_iter - (uintptr_t)first.m_iter), (uint32_t)last.m_size);
  int32_t half = ((int32_t)count + (int32_t)(count >> 31)) >> 1;
  const_iterator split_point = first;
  split_point.m_iter = first.m_iter + (int32_t)((uint32_t)first.m_size * (uint32_t)half);
  const_iterator right = split_point;
  float distSq = 0.0f;
  for (uint32_t a = 0; a < 2; a++) {
    MAv4 position = ((attractor__Base *)right.m_iter)->GetPosition();
    float pos[4];
    memcpy(pos, &position.m_Vector, sizeof(pos));
    int axis = (a == 0) ? 0 : 2;
    float dist = pos[axis] - search.m_where[a];
    distSq = distSq + dist * dist;
  }
  if (distSq <= search.m_radiusSq) {
    func.AddResult(*(attractor__Base *)right.m_iter, distSq);
  }
  uint32_t count2 = kd_divu((uint32_t)((uintptr_t)last.m_iter - (uintptr_t)first.m_iter), (uint32_t)last.m_size);
  if ((int32_t)count2 < 2) {
    return;
  }
  uint32_t axis = ((attractor__Base *)split_point.m_iter)->m_flags & 1;
  MAv4 position = ((attractor__Base *)split_point.m_iter)->GetPosition();
  float pos[4];
  memcpy(pos, &position.m_Vector, sizeof(pos));
  float where = search.m_where[axis];
  float split_value = pos[axis * 2];
  if (split_value < where) {
    right = split_point;
    right.m_iter = right.m_iter + (int32_t)(uint32_t)right.m_size;
    void_kdtree__impl__Find_2__attractor__const_iterator__attractor__AccessorObjectBase_(right, last, search, func);
    if ((where - split_value) - search.m_radius < 0.0f) {
      void_kdtree__impl__Find_2__attractor__const_iterator__attractor__AccessorObjectBase_(first, split_point, search, func);
    }
  } else {
    void_kdtree__impl__Find_2__attractor__const_iterator__attractor__AccessorObjectBase_(first, split_point, search, func);
    if ((split_value - where) - search.m_radius < 0.0f) {
      right = split_point;
      right.m_iter = right.m_iter + (int32_t)(uint32_t)right.m_size;
      void_kdtree__impl__Find_2__attractor__const_iterator__attractor__AccessorObjectBase_(right, last, search, func);
    }
  }
}

// 0x39b1d8 void kdtree::Find<2, attractor::const_iterator, attractor::AccessorObjectBase>
void void_kdtree__Find_2__attractor__const_iterator__attractor__AccessorObjectBase_(struct const_iterator first, struct const_iterator last, struct Search_2___94_10335 &search, struct AccessorObjectBase &func) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Search_2_ impl_search;
  Search_2_ impl_search;
  impl_search.m_where[0] = search.m_where[0];
  impl_search.m_where[1] = search.m_where[1];
  impl_search.m_radius = search.m_radius;
  impl_search.m_radiusSq = impl_search.m_radius * impl_search.m_radius;
  void_kdtree__impl__Find_2__attractor__const_iterator__attractor__AccessorObjectBase_(first, last, impl_search, func);
}
