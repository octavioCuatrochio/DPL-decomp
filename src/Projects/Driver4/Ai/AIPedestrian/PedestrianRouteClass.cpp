// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Ai/AIPedestrian/PedestrianRouteClass.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/AIPedestrian/PedestrianRouteClass.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"
#include "vu0_math.h"

using PRList = decltype(PedestrianRouteClass::m_PavementPiecesList);
using PRNode = fuz_inline::node_t<PRList>;
// The GenericPavementWrapper a list position holds.
static inline GenericPavementWrapper *&pr_value(fixed_list_node_pointers *p) { return fuz_inline::value<PRNode>(p).m_pPointer; }
// m_next_free after taking a never-used node.
static inline fixed_list_node_pointers *pr_next_fresh(fixed_list_node_pointers *p) { return fuz_inline::links(fuz_inline::node_of<PRNode>(p) + 1); }
// The list position `index` steps from the first.
static inline fixed_list_node_pointers *pr_nth(PRList &list, unsigned int index) {
  fixed_list_node_pointers *p = list.m_end.next;
  for (; index != 0; index = index - 1) p = p->next;
  return p;
}
static inline void pr_destroy(GenericPavementWrapper *w) {
  w->release();
  void_hamster__SHamsterDelete d;
  d = void_hamster__SHamsterDelete();
  d.operator()(w);
}
static inline float pr_dot4(const float a[4], const float b[4]) {
  float p0 = vu0_mul(a[0], b[0]), p1 = vu0_mul(a[1], b[1]), p2 = vu0_mul(a[2], b[2]), p3 = vu0_mul(a[3], b[3]);
  return vu0_add(vu0_add(vu0_add(p0, p1), p2), p3);
}
// Drop segments from the front up to the current one, then from the back down to it (shared by reverse and
// reverseAndAddToBeginingOfRoute).
static void pr_trim_to_current(PRList &list, GenericPavementWrapper *current) {
  fixed_list_node_pointers *end = &list.m_end;
  fixed_list_node_pointers *it = list.m_end.next;
  if (pr_value(it)->eRoadSegmentType == WrappedType_Segment) {
    while (pr_value(it) != current) {
      pr_destroy(pr_value(it));
      fixed_list_node_pointers *next = it->next;
      fuz_inline::erase(list, it);
      it = next;
      if (pr_value(it)->eRoadSegmentType != WrappedType_Segment) break;
    }
  }
  fixed_list_node_pointers *p = list.m_end.prev;
  while (pr_value(p) != current) {
    pr_destroy(pr_value(p));
    p = p->prev;
    fixed_list_node_pointers *back = list.m_end.prev;
    fixed_list_node_pointers *newBack = back->prev;
    back->prev = list.m_allocator.m_next_free;
    list.m_allocator.m_next_free = back;
    list.m_allocator.m_num_freed = list.m_allocator.m_num_freed + 1;
    list.m_allocator.m_size = list.m_allocator.m_size - 1;
    newBack->next = end;
    list.m_end.prev = newBack;
  }
}
// Swap prev/next of every node of the ring, sentinel included.
static void pr_reverse_links(PRList &list) {
  fixed_list_node_pointers *end = &list.m_end;
  fixed_list_node_pointers *n = end;
  do {
    fixed_list_node_pointers *oldNext = n->next;
    fixed_list_node_pointers *oldPrev = n->prev;
    n->prev = oldNext;
    n->next = oldPrev;
    n = oldPrev;
  } while (n != end);
}
static void pr_flip_direction(GenericPavementWrapper *w) {
  w->m_bDirectionWith = !w->m_bDirectionWith;
  w->m_rStartParameter = w->m_bDirectionWith ? 0.0f : 1.0f;
}
// Count straight / curve pavement segments.
static void pr_count(PRList &list, unsigned char &straight, unsigned char &curve) {
  straight = 0;
  curve = 0;
  for (fixed_list_node_pointers *it = list.m_end.next; it != &list.m_end; it = it->next) {
    GenericPavementWrapper *w = pr_value(it);
    if (w->eRoadSegmentType == WrappedType_Segment) {
      if (w->pPavementSegment.m_pPointer->ePavementPieceType == PavementPieceTypeStraight) {
        straight = straight + 1;
      } else {
        curve = curve + 1;
      }
    }
  }
}


// 0x159840 PedestrianRouteClass::initialise
void PedestrianRouteClass::initialise(struct CAutoPtr_GenericPavementWrapper_int_ aGenericWrapper) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// struct fixed_node_hamster__CAutoPtr_GenericPavementWrapper_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_hamster__CAutoPtr_GenericPavementWrapper_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  size_t sVar3;
  int iVar4;
  
  iVar4 = (this->m_PavementPiecesList).m_allocator.m_size - 1;
  if (iVar4 == -1) {
    sVar3 = (this->m_PavementPiecesList).m_allocator.m_num_freed;
  }
  else {
    do {
      pfVar1 = (this->m_PavementPiecesList).m_end.prev;
      iVar4 = iVar4 + -1;
      pfVar2 = pfVar1->prev;
      pfVar1->prev = (this->m_PavementPiecesList).m_allocator.m_next_free;
      (this->m_PavementPiecesList).m_allocator.m_next_free = pfVar1;
      sVar3 = (this->m_PavementPiecesList).m_allocator.m_size;
      (this->m_PavementPiecesList).m_allocator.m_num_freed =
           (this->m_PavementPiecesList).m_allocator.m_num_freed + 1;
      (this->m_PavementPiecesList).m_allocator.m_size = sVar3 - 1;
      pfVar2->next = &(this->m_PavementPiecesList).m_end;
      (this->m_PavementPiecesList).m_end.prev = pfVar2;
    } while (iVar4 != -1);
    sVar3 = (this->m_PavementPiecesList).m_allocator.m_num_freed;
  }
  pfVar1 = (this->m_PavementPiecesList).m_allocator.m_next_free;
  if (sVar3 == 0) {
    pr_value(pfVar1) = aGenericWrapper.m_pPointer;
    (this->m_PavementPiecesList).m_allocator.m_next_free = pr_next_fresh(pfVar1);
  }
  else {
    pr_value(pfVar1) = aGenericWrapper.m_pPointer;
    sVar3 = (this->m_PavementPiecesList).m_allocator.m_num_freed;
    (this->m_PavementPiecesList).m_allocator.m_next_free = pfVar1->prev;
    (this->m_PavementPiecesList).m_allocator.m_num_freed = sVar3 - 1;
  }
  pfVar2 = (this->m_PavementPiecesList).m_end.prev;
  (this->m_PavementPiecesList).m_allocator.m_size =
       (this->m_PavementPiecesList).m_allocator.m_size + 1;
  pfVar1->prev = pfVar2;
  pfVar1->next = &(this->m_PavementPiecesList).m_end;
  ((this->m_PavementPiecesList).m_end.prev)->next = pfVar1;
  (this->m_PavementPiecesList).m_end.prev = pfVar1;
  this->m_ui8PavementPieceIndex = '\0';
  return;
}

// 0x159908 PedestrianRouteClass::release
void PedestrianRouteClass::release() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_GenericPavementWrapper_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ itPavementPiecesList;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_GenericPavementWrapper_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct void_hamster__SHamsterDelete d;
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
  size_t s2;
  int iVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  void_hamster__SHamsterDelete d;
  
  pfVar4 = &(this->m_PavementPiecesList).m_end;
  pfVar3 = (this->m_PavementPiecesList).m_end.next;
  if (pfVar3 == pfVar4) {
    s2 = (this->m_PavementPiecesList).m_allocator.m_size;
  }
  else {
    do {
      pr_value(pfVar3)->release();
      d = void_hamster__SHamsterDelete();
      (&d)->operator()(pr_value(pfVar3));
      pfVar3 = pfVar3->next;
    } while (pfVar3 != pfVar4);
    s2 = (this->m_PavementPiecesList).m_allocator.m_size;
  }
  iVar2 = s2 - 1;
  if (iVar2 != -1) {
    do {
      pfVar3 = (this->m_PavementPiecesList).m_end.prev;
      iVar2 = iVar2 + -1;
      pfVar4 = pfVar3->prev;
      pfVar3->prev = (this->m_PavementPiecesList).m_allocator.m_next_free;
      (this->m_PavementPiecesList).m_allocator.m_next_free = pfVar3;
      s2 = (this->m_PavementPiecesList).m_allocator.m_size;
      (this->m_PavementPiecesList).m_allocator.m_num_freed =
           (this->m_PavementPiecesList).m_allocator.m_num_freed + 1;
      (this->m_PavementPiecesList).m_allocator.m_size = s2 - 1;
      pfVar4->next = &(this->m_PavementPiecesList).m_end;
      (this->m_PavementPiecesList).m_end.prev = pfVar4;
    } while (iVar2 != -1);
  }
  return;
}

// 0x1599d0 PedestrianRouteClass::addPathToJourneyEnd
void PedestrianRouteClass::addPathToJourneyEnd(struct CAutoPtr_GenericPavementWrapper_int_ &pNextGenericSegment) {
  unsigned char ui8StraightCount, ui8CurveCount;
  pr_count(m_PavementPiecesList, ui8StraightCount, ui8CurveCount);
  if (!(ui8StraightCount < 3) || !(ui8CurveCount < 2)) {
    this->clearRouteList();
  }
  // fixed_list::push_back(pNextGenericSegment), inlined
  fixed_list_node_pointers *node = m_PavementPiecesList.m_allocator.m_next_free;
  if (m_PavementPiecesList.m_allocator.m_num_freed == 0) {
    pr_value(node) = pNextGenericSegment.m_pPointer;
    m_PavementPiecesList.m_allocator.m_next_free = pr_next_fresh(node);
  } else {
    pr_value(node) = pNextGenericSegment.m_pPointer;
    m_PavementPiecesList.m_allocator.m_next_free = node->prev;
    m_PavementPiecesList.m_allocator.m_num_freed = m_PavementPiecesList.m_allocator.m_num_freed - 1;
  }
  fixed_list_node_pointers *back = m_PavementPiecesList.m_end.prev;
  m_PavementPiecesList.m_allocator.m_size = m_PavementPiecesList.m_allocator.m_size + 1;
  node->prev = back;
  node->next = &m_PavementPiecesList.m_end;
  m_PavementPiecesList.m_end.prev->next = node;
  m_PavementPiecesList.m_end.prev = node;
}

// 0x159ae0 PedestrianRouteClass::reverseAndAddToBeginingOfRoute
void PedestrianRouteClass::reverseAndAddToBeginingOfRoute(struct CAutoPtr_GenericPavementWrapper_int_ &pNextGenericSegment, MAreal rejoinParameter) {
  fixed_list_node_pointers *end = &m_PavementPiecesList.m_end;
  GenericPavementWrapper *segment = pNextGenericSegment.m_pPointer;
  if (segment->eRoadSegmentType == WrappedType_Segment) {
    if (segment->m_bDirectionWith != true) {
      segment->m_bDirectionWith = true;
    }
    GenericPavementWrapper *current = this->getCurrentGenericPath().m_pPointer;
    pr_trim_to_current(m_PavementPiecesList, current);
    unsigned char ui8StraightCount, ui8CurveCount;
    pr_count(m_PavementPiecesList, ui8StraightCount, ui8CurveCount);
    if (!(ui8StraightCount < 3) || !(ui8CurveCount < 2)) {
      this->clearRouteList();
    }
    this->addPathToJourneyEnd(pNextGenericSegment);
    pr_reverse_links(m_PavementPiecesList);
    m_ui8PavementPieceIndex = 0;
    fixed_list_node_pointers *second = m_PavementPiecesList.m_end.next->next;
    pr_value(second)->m_bDirectionWith = !pr_value(second)->m_bDirectionWith;
    pr_value(second)->m_rStartParameter = rejoinParameter;
    for (fixed_list_node_pointers *it = second->next; it != end; it = it->next) {
      pr_flip_direction(pr_value(it));
    }
  }
}

// 0x159db0 PedestrianRouteClass::reverse
void PedestrianRouteClass::reverse(MAreal rejoinParameter) {
  fixed_list_node_pointers *end = &m_PavementPiecesList.m_end;
  if (rejoinParameter < 0.0f) rejoinParameter = 0.0f;
  if (1.0f < rejoinParameter) rejoinParameter = 1.0f;
  GenericPavementWrapper *current = this->getCurrentGenericPath().m_pPointer;
  pr_trim_to_current(m_PavementPiecesList, current);
  pr_reverse_links(m_PavementPiecesList);
  m_ui8PavementPieceIndex = 0;
  fixed_list_node_pointers *first = m_PavementPiecesList.m_end.next;
  pr_value(first)->m_bDirectionWith = !pr_value(first)->m_bDirectionWith;
  pr_value(first)->m_rStartParameter = rejoinParameter;
  for (fixed_list_node_pointers *it = first->next; it != end; it = it->next) {
    pr_flip_direction(pr_value(it));
  }
}

// 0x159ff0 PedestrianRouteClass::incrementRoutePath
MAreal PedestrianRouteClass::incrementRoutePath() {
  unsigned char previousIndex = m_ui8PavementPieceIndex;
  fixed_list_node_pointers *first = m_PavementPiecesList.m_end.next;
  m_ui8PavementPieceIndex = previousIndex + 1;
  unsigned int ii = m_ui8PavementPieceIndex;
  fixed_list_node_pointers *p = first;
  for (; ii != 0; ii = ii - 1) p = p->next;
  GenericPavementWrapper *current = pr_value(p);
  if (current->eRoadSegmentType == WrappedType_Road) {
    fixed_list_node_pointers *itRoute = m_PavementPiecesList.m_end.next;
    if (pr_value(itRoute) == current) {
      m_ui8PavementPieceIndex = 0;
    } else {
      do {
        pr_destroy(pr_value(itRoute));
        fixed_list_node_pointers *next = itRoute->next;
        fuz_inline::erase(m_PavementPiecesList, itRoute);
        itRoute = next;
      } while (pr_value(itRoute) != current);
      m_ui8PavementPieceIndex = 0;
    }
  }
  return current->m_rStartParameter;
}

// 0x15a0e8 PedestrianRouteClass::CheckAndRegisterObstruction
bool PedestrianRouteClass::CheckAndRegisterObstruction(struct CAutoPtr_const_IMovingObject_int_ pMovingObject, MAreal rCurrentPedestrianParameter) {
  GenericPavementWrapper *w = pr_value(pr_nth(m_PavementPiecesList, m_ui8PavementPieceIndex));
  bool bBlocked = false;
  float rEndBlock = 1.0f;
  MAv4 pos4 = pMovingObject.m_pPointer->GetPosition();
  float rStartBlock = 0.0f;
  float rRadius = pMovingObject.m_pPointer->GetBoundingRadius();
  float rDistanceSquared = 0.0f;
  MAv4 v4ClosestNextLanePosition;
  float rClosestLaneParameter = w->closestParameter(pos4, rDistanceSquared, v4ClosestNextLanePosition);
  float closest[4], pos[4], d[4];
  memcpy(closest, &v4ClosestNextLanePosition, 16);
  memcpy(pos, &pos4, 16);
  for (int i = 0; i < 4; i++) d[i] = vu0_sub(closest[i], pos[i]);
  float radiusSquared = rRadius * rRadius;
  float rDist = pr_dot4(d, d) - 1.0f;
  if (rDist < radiusSquared) {
    bool skip = false;
    if (w->eRoadSegmentType == WrappedType_Segment) {
      if (w->pPavementSegment.m_pPointer->ePavementPieceType == PavementPieceTypeArc) skip = true;
    }
    if (!skip) {
      float head[4], perp[4], n[4], nperp[4];
      MAv4 t = pMovingObject.m_pPointer->GetHeadingVector();
      memcpy(head, &t, 16);
      perp[0] = -head[2];
      perp[1] = head[1];
      perp[2] = head[0];
      perp[3] = 0.0f;
      float length = pMovingObject.m_pPointer->movingObjectLength();
      float width = pMovingObject.m_pPointer->movingObjectWidth();
      t = w->normalDirectionUnit(rClosestLaneParameter);
      memcpy(n, &t, 16);
      float s1 = pr_dot4(head, n);
      float s2 = pr_dot4(perp, n);
      float extent = __builtin_fabsf(s1 * length) + __builtin_fabsf(s2 * width);
      if (rDist < extent) {
        nperp[0] = -n[2];
        nperp[1] = n[1];
        nperp[2] = n[0];
        nperp[3] = 0.0f;
        bBlocked = true;
        float a = pr_dot4(perp, nperp);
        float b = pr_dot4(head, nperp);
        float half = (b * length + a * width) * 0.5f;
        half = half / w->length();
        rEndBlock = rClosestLaneParameter + half;
        rStartBlock = rClosestLaneParameter - half;
      }
    }
  }
  if (bBlocked) {
    w->addBlockage(rStartBlock, rEndBlock, rCurrentPedestrianParameter, w->m_bDirectionWith);
  }
  return bBlocked;
}

// 0x15a408 PedestrianRouteClass::currentRouteSectionBlockage
bool PedestrianRouteClass::currentRouteSectionBlockage(MAreal rLaneParameter, MAreal rCheckParameterDistance) {
  if (1.0f < rCheckParameterDistance) rCheckParameterDistance = 1.0f;
  if (rCheckParameterDistance < -1.0f) rCheckParameterDistance = -1.0f;
  GenericPavementWrapper *w = pr_value(pr_nth(m_PavementPiecesList, m_ui8PavementPieceIndex));
  float sum = rLaneParameter + rCheckParameterDistance;
  if (0.0f < rCheckParameterDistance) {
    float blockage = w->m_rHighParamaterBlockage;
    return (blockage <= 1.0f) && (rLaneParameter < blockage) && (blockage < sum);
  }
  float blockage = w->m_rLowParamaterBlockage;
  return (0.0f <= blockage) && (blockage < rLaneParameter) && (sum < blockage);
}

// 0x15a540 PedestrianRouteClass::PedestrianRouteClass
PedestrianRouteClass::PedestrianRouteClass() {
  fuz_inline::init(m_PavementPiecesList);
  m_ui8PavementPieceIndex = 0;
}

// 0x15a568 PedestrianRouteClass::getCurrentGenericPath
struct CAutoPtr_const_GenericPavementWrapper_int_ PedestrianRouteClass::getCurrentGenericPath() {
  GenericPavementWrapper *w = pr_value(pr_nth(m_PavementPiecesList, m_ui8PavementPieceIndex));
  return CAutoPtr_const_GenericPavementWrapper_int_{w};
}

// 0x15a598 PedestrianRouteClass::clearBlockages
void PedestrianRouteClass::clearBlockages() {
  for (fixed_list_node_pointers *p = m_PavementPiecesList.m_end.next; p != &m_PavementPiecesList.m_end; p = p->next) {
    pr_value(p)->clearBlockages();
  }
}

// 0x15a5e8 PedestrianRouteClass::hasFurtherSections
bool PedestrianRouteClass::hasFurtherSections() {
  return (this->m_ui8PavementPieceIndex + 1 & 0xff) <
         (this->m_PavementPiecesList).m_allocator.m_size;
}

// 0x15a600 PedestrianRouteClass::clearRouteList
void PedestrianRouteClass::clearRouteList() {
  this->release();
  this->m_ui8PavementPieceIndex = '\0';
  return;
}

