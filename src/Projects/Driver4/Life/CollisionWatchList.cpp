// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/CollisionWatchList.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/CollisionWatchList.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"

// 0x1822c8 CCollisionWatchList::AddCollision
void CCollisionWatchList::AddCollision(PHbaseObj *pObject, PHbaseObj *pObject2, PHv3 *v3Impulse, ECollisionWatchType eType) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SCollisionInfo collisionInfo;
	// PHbaseObj *pPHobject;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_const_hamster__CAutoPtr_IWatchPhysicsObject_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iter;
	// struct MAv3 &v;
	// MAreal result;
	// struct MAv3 dummy;
	using Node = fuz_inline::node_t<decltype(this->m_watchTargets)>;
	if (pObject == nullptr && pObject2 == nullptr) return;
	if (this->m_watchTargets.m_allocator.m_size == 0) return;
	if (v3Impulse == nullptr) return;
	struct fixed_list_node_pointers *end = &this->m_watchTargets.m_end;
	for (struct fixed_list_node_pointers *iter = this->m_watchTargets.m_end.next; iter != end; iter = iter->next) {
		struct IWatchPhysicsObject *watch = fuz_inline::value<Node>(iter).m_pPointer;
		PHbaseObj *pPHobject = watch->GetPhysicsObject();
		struct SCollisionInfo collisionInfo;
		if (pObject == pPHobject) {
			collisionInfo.pObject = pObject2;
		} else if (pObject2 == pPHobject) {
			collisionInfo.pObject = pObject;
		} else {
			continue;
		}
		const float *v = AP_F4(v3Impulse->m_Vector);
		collisionInfo.vImpulse = *v3Impulse;
		collisionInfo.fForce = __builtin_sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
		collisionInfo.eType = eType;
		fuz_inline::value<Node>(iter).m_pPointer->CollisionCallback(collisionInfo);
	}
}

// 0x182418 CCollisionWatchList::RegisterPhysicsWatch
void CCollisionWatchList::RegisterPhysicsWatch(struct CAutoPtr_IWatchPhysicsObject_int_ pWatch) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_node_const_hamster__CAutoPtr_IWatchPhysicsObject_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_const_hamster__CAutoPtr_IWatchPhysicsObject_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
  fixed_list_node_pointers *pfVar1;
  size_t sVar2;
  fixed_list_node_pointers *pfVar3;
  
  if ((this->m_watchTargets).m_allocator.m_size < 5) {
    pfVar1 = (this->m_watchTargets).m_allocator.m_next_free;
    if ((this->m_watchTargets).m_allocator.m_num_freed == 0) {
      pfVar1[1].prev = (fixed_list_node_pointers *)pWatch.m_pPointer;
      (this->m_watchTargets).m_allocator.m_next_free = (fixed_list_node_pointers *)&pfVar1[1].next;
    }
    else {
      pfVar1[1].prev = (fixed_list_node_pointers *)pWatch.m_pPointer;
      sVar2 = (this->m_watchTargets).m_allocator.m_num_freed;
      (this->m_watchTargets).m_allocator.m_next_free = pfVar1->prev;
      (this->m_watchTargets).m_allocator.m_num_freed = sVar2 - 1;
    }
    pfVar3 = (this->m_watchTargets).m_end.prev;
    (this->m_watchTargets).m_allocator.m_size = (this->m_watchTargets).m_allocator.m_size + 1;
    pfVar1->prev = pfVar3;
    pfVar1->next = &(this->m_watchTargets).m_end;
    ((this->m_watchTargets).m_end.prev)->next = pfVar1;
    (this->m_watchTargets).m_end.prev = pfVar1;
  }
  return;
}

// 0x1824c0 CCollisionWatchList::UnRegisterPhysicsWatch
void CCollisionWatchList::UnRegisterPhysicsWatch(struct CAutoPtr_IWatchPhysicsObject_int_ pWatch) {
	this->m_watchTargets.remove(pWatch);
}

