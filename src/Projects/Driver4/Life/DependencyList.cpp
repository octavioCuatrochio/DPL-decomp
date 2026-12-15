// STATUS: PORTED untested: 0x183458(Insert: PS2 crashes on garbage) 0x1835a0(Erase: same) 0x183a78(TransferElement: same); CreateObjects calls for_each 0x39f6e8; tester gap: every function reaching Register/GetPingRadii (0x1831e0 0x1833a0 0x183df8 0x183e40 0x183ed0 0x183f18 0x183f70 0x184018) FAILs because the mocked GetPingRadii 8-byte struct return reaches the PS2 side as ints (args 3/4 of residentAreaAddResidentAreaDependant PS2 0.0 / 2.4e-38 vs port real floats) | untested 0x183458 0x1835a0 0x183a78 asm-reviewed line by line 2026-12-12
// bucket: vecmath   PS2 file: Projects/Driver4/Life/DependencyList.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/DependencyList.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_list_ool.h"

typedef fixed_node_mission_dependencies__SObject_fuz__fixed_list_node_pointers_ ObjNode;
static inline SObject &objv(fixed_list_node_pointers *p) { return static_cast<ObjNode *>(p)->value; }

// 0x1831e0 CDependencyList::Initialise
struct CDependencyList *CDependencyList::Initialise(struct ISpoolableMissionObject *piObject, struct IMovingObject *piMovingObject, MAv4ref v4LastKnownPosition, MAreal lastKnownHeading) {
	m_positional.fLastKnownHeading = lastKnownHeading;
	m_bResident = false;
	m_bAwaitingCreation = false;
	m_positional.piOverrideMovingObject = nullptr;
	m_positional.v4LastKnownPosition = v4LastKnownPosition;
	m_virtual.m_piVirtualObject = nullptr;
	SObject object;
	object.piCreation = piObject;
	object.piMovingObject = piMovingObject;
	fuz_ool::push_back_copy(m_objects, object);
	bool bWantCreation;
	if (piMovingObject == nullptr) {
		m_piPingInhibitor = piObject;
		bWantCreation = true;
	} else {
		ResidentAreaClass *resi = residentAreaGetSingleton();
		SPingRadii radii = ((CLifeSystem *)(_7hamster_g_aSingletons[ESingletonType_LifeSystem]))->GetPingRadii();
		MAv2 position2d;
		position2d.m_Vector.v[0] = AP_F4(v4LastKnownPosition.m_Vector)[0];
		position2d.m_Vector.v[1] = AP_F4(v4LastKnownPosition.m_Vector)[2];
		bWantCreation = resi->residentAreaResident(position2d, 0.0f, radii.fOut);
		m_piPingInhibitor = nullptr;
	}
	if (bWantCreation && !CreateObjects()) {
		CAutoPtr_ISpoolableMissionObject_int_ first;
		first.m_pPointer = objv(m_objects.m_end.next).piCreation;
		getLifeInstanceManager().MarkForCreation(first);
	}
	if (piMovingObject != nullptr) {
		Register();
	}
	return this;
}

// 0x1833a0 CDependencyList::~CDependencyList
CDependencyList::~CDependencyList() {
	// PS2: vtable stores (no PC equivalent); the "__in_chrg & 1 -> delete" part is C++ delete
	if (m_objects.m_allocator.m_size != 0) {
		TObjectIterator i;
		i.debug.ptr = m_objects.m_end.prev;
		Erase(i);
		while (m_objects.m_allocator.m_size != 0) {
			i.debug.ptr = m_objects.m_end.prev;
			Erase(i);
		}
	}
	// the PS2 then walks the list with the (empty) element destructor
}

// 0x183458 CDependencyList::Insert
TObjectIterator CDependencyList::Insert(struct ISpoolableMissionObject *piDependentObject, struct IMovingObject *piMovingObject, TObjectIterator iImmediateDependee, struct CAutoPtr_IVirtualObject_int_ piVirtualObject, bool bEnableSpooling) {
	if (m_bResident) {
		piDependentObject->CoreCreate();
	}
	fixed_list_node_pointers *at = iImmediateDependee.debug.ptr->next;
	SObject object;
	object.piCreation = piDependentObject;
	object.piMovingObject = piMovingObject;
	fixed_list_node_pointers *l = fuz_ool::take_node(m_objects, [&](void *place) { new (place) SObject(object); });
	m_objects.m_allocator.m_size = m_objects.m_allocator.m_size + 1;
	fixed_list_node_pointers *atPrev = at->prev;
	l->next = at;
	l->prev = atPrev;
	at->prev = l;
	atPrev->next = l;
	if (!bEnableSpooling) {
		// inlined InhibitPing
		Unregister();
		if (m_bResident == false) {
			PingIn();
			m_piPingInhibitor = piDependentObject;
		} else {
			m_piPingInhibitor = piDependentObject;
		}
	}
	if (piVirtualObject.m_pPointer != nullptr) {
		bool bResident = m_bResident;
		m_virtual.m_piVirtualObject = piVirtualObject.m_pPointer;
		m_virtual.m_piVirtualObjectSupplier = piDependentObject;
		if (bResident == false) {
			CreateVirtualObject();
		}
	}
	TObjectIterator result;
	result.debug.ptr = l;
	return result;
}

// 0x1835a0 CDependencyList::Erase
void CDependencyList::Erase(TObjectIterator i) {
	fixed_list_node_pointers *node = i.debug.ptr;
	if (m_bResident) {
		objv(node).piCreation->CoreDelete();
	}
	bool bVirtual = false;
	ISpoolableMissionObject *piCreation = objv(node).piCreation;
	if (m_virtual.m_piVirtualObject != nullptr) {
		bVirtual = (piCreation == m_virtual.m_piVirtualObjectSupplier);
	}
	ISpoolableMissionObject *piPingInhibitor = m_piPingInhibitor;
	if (bVirtual) {
		if (!m_bResident) {
			IMovingObject *pi = m_positional.piOverrideMovingObject;
			m_positional.v4LastKnownPosition = pi->GetPosition();
			m_positional.fLastKnownHeading = pi->GetHeading();
			DeleteVirtualObject();
			m_positional.piOverrideMovingObject = nullptr;
		}
	}
	fixed_list_node_pointers *prev = node->prev;
	fixed_list_node_pointers *next = node->next;
	next->prev = prev;
	prev->next = next;
	node->prev = m_objects.m_allocator.m_next_free;
	m_objects.m_allocator.m_next_free = node;
	size_t size = m_objects.m_allocator.m_size;
	m_objects.m_allocator.m_num_freed = (uint32)m_objects.m_allocator.m_num_freed + 1;
	m_objects.m_allocator.m_size = (uint32)size - 1;
	OnElementRemoved(bVirtual, piCreation == piPingInhibitor);
}

// 0x1836c8 CDependencyList::Transfer
TObjectIterator CDependencyList::Transfer(struct CDependencyList *list, TObjectIterator begin, TObjectIterator end, TObjectIterator pos) {
	int n = 0;
	for (fixed_list_node_pointers *p = begin.debug.ptr; p != end.debug.ptr; p = p->next) {
		n = n + 1;
	}
	if (begin.debug.ptr != end.debug.ptr) {
		do {
			TransferElement(list, begin, pos);
			begin.debug.ptr = begin.debug.ptr->next;
		} while (begin.debug.ptr != end.debug.ptr);
	}
	// std::advance(pos, -n): n steps back
	for (int k = 0; k < n; k++) {
		pos.debug.ptr = pos.debug.ptr->prev;
	}
	return pos;
}

// 0x1837f0 CDependencyList::DeleteAll
void CDependencyList::DeleteAll() {
	TObjectList objects(m_objects);
	if (&objects.m_end != objects.m_end.next) {
		fixed_list_node_pointers *p = objects.m_end.prev;
		for (;;) {
			objv(p).piCreation->Delete();
			if (p == objects.m_end.next) break;
			p = p->prev;
		}
	}
	// the copy's elements are trivially destructible
}

// 0x183888 CDependencyList::GetObjectPosition
struct MAv4 CDependencyList::GetObjectPosition() {
	fixed_list_node_pointers *first = m_objects.m_end.next;
	IMovingObject *piMovingObject = objv(first).piMovingObject;
	if (piMovingObject == nullptr) {
		CSpoolableMissionObject *handler = objv(first).piCreation->GetSpoolHandler();
		return handler->GetPosition();
	}
	return piMovingObject->GetPosition();
}

// 0x1838f0 CDependencyList::DeletionCheck
bool CDependencyList::DeletionCheck(bool removeResident) {
	bool canDelete = true;
	if (!removeResident && m_bResident) {
		canDelete = false;
	}
	fixed_list_node_pointers *p = &m_objects.m_end;
	while (p != m_objects.m_end.next && canDelete) {
		p = p->prev;
		if (objv(p).piCreation->IsOwned()) {
			canDelete = false;
		}
	}
	if (canDelete) {
		fixed_list_node_pointers *i = &m_objects.m_end;
		while (i != m_objects.m_end.next) {
			i = i->prev;
			CAutoPtr_ISpoolableMissionObject_int_ obj;
			obj.m_pPointer = objv(i).piCreation;
			getLifeInstanceManager().MarkForRemoval(obj);
		}
	}
	return canDelete;
}

// 0x1839e0 CDependencyList::CreateObjects
bool CDependencyList::CreateObjects() {
	IVirtualObject *piVirtual = m_virtual.m_piVirtualObject;
	if (piVirtual != nullptr && !piVirtual->SafeToDevirtualise()) {
		return false;
	}
	if (IsCreationPossible()) {
		m_bAwaitingCreation = false;
		m_bResident = true;
		{
			// for_each<TObjectIterator, mission_dependencies::CoreCreate>(begin, end, CoreCreate()): out-of-line call 0x39f6e8
			TObjectIterator first, last;
			first.debug.ptr = m_objects.m_end.next;
			last.debug.ptr = &m_objects.m_end;
			struct CoreCreate f{};
			for_each_fuz__fixed_list_iterator_fuz__fixed_node_allocator_mission_dependencies__SObject__8__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_____mission_dependencies__CoreCreate_(first, last, f);
		}
		if (m_virtual.m_piVirtualObject == nullptr) {
			return m_bResident;
		}
		DeleteVirtualObject();
		m_positional.piOverrideMovingObject = nullptr;
	} else {
		m_bAwaitingCreation = true;
	}
	return m_bResident;
}

// 0x183a78 CDependencyList::TransferElement
void CDependencyList::TransferElement(struct CDependencyList *list, TObjectIterator i, TObjectIterator pos) {
	fixed_list_node_pointers *node = i.debug.ptr;
	bool bFromVirtual = false;
	if (list->m_virtual.m_piVirtualObject != nullptr) {
		bFromVirtual = (objv(node).piCreation == list->m_virtual.m_piVirtualObjectSupplier);
	}
	bool bToEmpty = false;
	bool bToNonEmpty = m_objects.m_allocator.m_size != 0;
	bool bFromInhibit = (objv(node).piCreation == list->m_piPingInhibitor);
	bool bToVirtual = false;
	if (bToNonEmpty) {
		bToVirtual = m_virtual.m_piVirtualObject != nullptr;
	}
	bool bToInhibit = false;
	if (bToNonEmpty) {
		bToInhibit = m_piPingInhibitor != nullptr;
	}
	(void)bToEmpty;
	SObject value = objv(node);
	fixed_list_node_pointers *l = fuz_ool::take_node(m_objects, [&](void *place) { new (place) SObject(value); });
	m_objects.m_allocator.m_size = m_objects.m_allocator.m_size + 1;
	fixed_list_node_pointers *posPtr = pos.debug.ptr;
	fixed_list_node_pointers *posPrev = posPtr->prev;
	l->next = posPtr;
	l->prev = posPrev;
	posPtr->prev = l;
	posPrev->next = l;
	// unlink the source node and put it on the other list's free list
	fixed_list_node_pointers *nodePrev = node->prev;
	fixed_list_node_pointers *nodeNext = node->next;
	nodeNext->prev = nodePrev;
	nodePrev->next = nodeNext;
	node->prev = list->m_objects.m_allocator.m_next_free;
	list->m_objects.m_allocator.m_next_free = node;
	size_t fromSize = list->m_objects.m_allocator.m_size;
	list->m_objects.m_allocator.m_num_freed = (uint32)list->m_objects.m_allocator.m_num_freed + 1;
	list->m_objects.m_allocator.m_size = (uint32)fromSize - 1;
	if (bFromVirtual) {
		if (m_bResident == false) {
			if (bToVirtual) {
				DeleteVirtualObject();
			}
			m_positional.piOverrideMovingObject = list->m_positional.piOverrideMovingObject;
			list->m_positional.piOverrideMovingObject = nullptr;
		}
		m_virtual = list->m_virtual;
	}
	if (bFromInhibit) {
		if (bToInhibit) {
			m_piPingInhibitor = list->m_piPingInhibitor;
		} else if (!bToNonEmpty) {
			m_piPingInhibitor = list->m_piPingInhibitor;
		}
	}
	if (!bToNonEmpty) {
		m_bResident = list->m_bResident;
		if (!bFromVirtual) {
			m_virtual.m_piVirtualObject = nullptr;
			m_positional = list->m_positional;
		}
		if (!bFromInhibit) {
			m_piPingInhibitor = nullptr;
			Register();
		}
	} else if (bFromInhibit && !bToInhibit) {
		ISpoolableMissionObject *piPingInhibitor = list->m_piPingInhibitor;
		Unregister();
		if (m_bResident == false) {
			PingIn();
			m_piPingInhibitor = piPingInhibitor;
		} else {
			m_piPingInhibitor = piPingInhibitor;
		}
	}
	if (list->m_objects.m_allocator.m_size == 0) {
		if (list->m_piPingInhibitor == nullptr) {
			list->Unregister();
		}
	} else {
		if (bFromVirtual) {
			list->m_virtual.m_piVirtualObject = nullptr;
		}
		if (bFromInhibit) {
			list->m_piPingInhibitor = nullptr;
			list->Register();
		}
	}
}

// 0x183ce8 CDependencyList::PingOut
void CDependencyList::PingOut() {
	m_bResident = false;
	IMovingObject *pi = objv(m_objects.m_end.next).piMovingObject;
	if (pi == nullptr) {
		pi = m_positional.piOverrideMovingObject;
	}
	m_positional.v4LastKnownPosition = pi->GetPosition();
	MAreal heading = pi->GetHeading();
	IVirtualObject *piVirtual = m_virtual.m_piVirtualObject;
	m_positional.fLastKnownHeading = heading;
	if (piVirtual != nullptr) {
		CreateVirtualObject();
	}
	if (&m_objects.m_end != m_objects.m_end.next) {
		fixed_list_node_pointers *p = m_objects.m_end.prev;
		for (;;) {
			objv(p).piCreation->CoreDelete();
			if (p == m_objects.m_end.next) break;
			p = p->prev;
		}
	}
	DeletionCheck(false);
}

// 0x183df0 CDependencyList::Initialise
struct CDependencyList *CDependencyList::Initialise() {
                    /* end of inlined section */
  return this;
}

// 0x183df8 CDependencyList::DisablePingingOut
void CDependencyList::DisablePingingOut(struct ISpoolableMissionObject *piPingInhibitor) {
  this->InhibitPing(piPingInhibitor);
  return;
}

// 0x183e20 CDependencyList::residentAreaDependantEventLeftResidentArea
void CDependencyList::residentAreaDependantEventLeftResidentArea(struct ResidentAreaDependantInterface *unused0) {
  this->PingOut();
  return;
}

// 0x183e40 CDependencyList::residentAreaDependantEventEnteredResidentArea
void CDependencyList::residentAreaDependantEventEnteredResidentArea(struct ResidentAreaDependantInterface *unused0) {
  this->PingIn();
  return;
}

// 0x183e60 CDependencyList::residentAreaDependantPosition
struct MAv2 CDependencyList::residentAreaDependantPosition() {
	MAv4 pos = objv(m_objects.m_end.next).piMovingObject->GetPosition();
	MAv2 result;
	result.m_Vector.v[0] = AP_F4(pos.m_Vector)[0];
	result.m_Vector.v[1] = AP_F4(pos.m_Vector)[2];
	return result;
}

// 0x183ec0 CDependencyList::residentAreaDependantRadius
float CDependencyList::residentAreaDependantRadius() {
  return 0.0f;
}

// 0x183ed0 CDependencyList::InhibitPing
void CDependencyList::InhibitPing(struct ISpoolableMissionObject *piPingInhibitor) {
  this->Unregister();
  if (this->m_bResident == false) {
    this->PingIn();
    this->m_piPingInhibitor = piPingInhibitor;
  }
  else {
    this->m_piPingInhibitor = piPingInhibitor;
  }
  return;
}

// 0x183f18 CDependencyList::OnElementRemoved
void CDependencyList::OnElementRemoved(bool bVirtual, bool bInhibit) {
  if ((this->m_objects).m_allocator.m_size == 0) {
    if (this->m_piPingInhibitor == nullptr) {
      this->Unregister();
    }
  }
  else {
    if (bVirtual) {
      (this->m_virtual).m_piVirtualObject = nullptr;
    }
    if (bInhibit) {
      this->m_piPingInhibitor = nullptr;
      this->Register();
    }
  }
  return;
}

// 0x183f70 CDependencyList::Register
void CDependencyList::Register() {
	// locals in the PS2 build (incl. inlined callees):
	// ResidentAreaAutoPtrClass resi;
	// struct SPingRadii radii;
  ResidentAreaAutoPtrClass resi;
  SPingRadii pingRadii;
  
  resi = residentAreaGetSingleton();
  pingRadii = ((CLifeSystem *)(_7hamster_g_aSingletons[ESingletonType_LifeSystem]))->GetPingRadii();
  ((ResidentAreaClass *)(resi))->residentAreaAddResidentAreaDependant((ResidentAreaDependantAutoPtrClass)this, (ResidentAreaDependantEventAutoPtrClass)this, pingRadii.fOut, pingRadii.fIn, this->m_bResident);
  return;
}

// 0x183fe0 CDependencyList::Unregister
void CDependencyList::Unregister() {
  ResidentAreaAutoPtrClass this_00;
  
  this_00 = residentAreaGetSingleton();
  ((ResidentAreaClass *)(this_00))->residentAreaRemoveResidentAreaDependant((ResidentAreaDependantAutoPtrClass)this, (ResidentAreaDependantEventAutoPtrClass)this);
  return;
}

// 0x184018 CDependencyList::PingIn
void CDependencyList::PingIn() {
  if (this->m_bAwaitingCreation == false && this->m_bResident == false && !this->CreateObjects()) {
    fixed_list_node_pointers *front = (this->m_objects).m_end.next;
    CLifeInstances &lifeInstances = getLifeInstanceManager();   // a reference: the manager itself, not a copy
    CAutoPtr_ISpoolableMissionObject_int_ first;
    first.m_pPointer = objv(front).piCreation;
    lifeInstances.MarkForCreation(first);
  }
}

// 0x184078 CDependencyList::CreateVirtualObject
void CDependencyList::CreateVirtualObject() {
  IVirtualObject *pIVar1;
  IMovingObject *virtualMovingObject;
  
  pIVar1 = (this->m_virtual).m_piVirtualObject;
  (pIVar1)->CreateVirtualObject();
  pIVar1 = (this->m_virtual).m_piVirtualObject;
  virtualMovingObject = (pIVar1)->GetVirtualMovingObject();
  (this->m_positional).piOverrideMovingObject = virtualMovingObject;
  return;
}

// 0x1840d0 CDependencyList::DeleteVirtualObject
void CDependencyList::DeleteVirtualObject() {
  IVirtualObject *pIVar1;
  
  pIVar1 = (this->m_virtual).m_piVirtualObject;
  (pIVar1)->DeleteVirtualObject();
  return;
}

// 0x184100 CDependencyList::IsCreationPossible
bool CDependencyList::IsCreationPossible() {
	bool bAbleToCreate = true;
	fixed_list_node_pointers *p = m_objects.m_end.next;
	if (p != &m_objects.m_end) {
		ISpoolableMissionObject *pi = objv(p).piCreation;
		for (;;) {
			bAbleToCreate = pi->IsCoreCreatePossible();
			p = p->next;
			if (p == &m_objects.m_end || !bAbleToCreate) break;
			pi = objv(p).piCreation;
		}
	}
	return bAbleToCreate;
}
