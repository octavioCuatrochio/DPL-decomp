// STATUS: PORTED untested: 0x18dee0(PS2 crashes on random input) 0x18e070(hang) 0x18e238(crash) 0x18e260(crash) | all untested asm-reviewed line by line 2026-12-12
// bucket: vecmath   PS2 file: Projects/Driver4/Life/SpoolableMissionObject.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/SpoolableMissionObject.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

typedef fixed_node_mission_dependencies__SObject_fuz__fixed_list_node_pointers_ TSpoolNode;

// 0x18dee0 CSpoolableMissionObject::Uninitialise
void CSpoolableMissionObject::Uninitialise(bool bDeleteAll) {
	CDependencyList *list = this->m_ref.list;
	fixed_list_node_pointers *next = this->m_ref.i.debug.ptr->next;
	bool bVar5 = false;
	if (next != &list->m_objects.m_end) {
		bVar5 = bDeleteAll;
	}
	if (bVar5) {
		list->DeleteAll();
		list = this->m_ref.list;
	} else if (this->m_bStrongLinkWithDependent) {
		((TSpoolNode *)next)->value.piCreation->Delete();
		list = this->m_ref.list;
	} else {
		list = this->m_ref.list;
	}
	if (list->m_objects.m_allocator.m_size == 1) {
		void_hamster__SHamsterDelete d;
		d(list);
	} else {
		fixed_list_node_pointers *ptr = this->m_ref.i.debug.ptr;
		if (ptr != list->m_objects.m_end.next) {
			CSpoolableMissionObject *handler = ((TSpoolNode *)ptr->prev)->value.piCreation->GetSpoolHandler();
			if (handler->m_bStrongLinkWithDependent) {
				handler->m_bStrongLinkWithDependent = false;
			}
		}
		list->Erase(this->m_ref.i);
	}
}

// 0x18dfd0 CSpoolableMissionObject::UnsetDependent
void CSpoolableMissionObject::UnsetDependent() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CDependencyList *from;
	// struct CDependencyList *to;
	// TObjectIterator end;
	// creator_function_return_type p;
	CDependencyList *from = this->m_ref.list;
	size_t size = from->m_objects.m_allocator.m_size;
	if (size != 1 && (size != 2 || !this->m_bStrongLinkWithDependent)) {
		CDependencyList *to = (CDependencyList *)hamster__CreateObject(EFactoryType_DependencyList);
		hamster__GetFactoryName(EFactoryType_DependencyList);
		to = to->Initialise();
		TObjectIterator begin = this->m_ref.i;
		TObjectIterator end;
		end.debug.ptr = begin.debug.ptr->next;
		if (this->m_bStrongLinkWithDependent) {
			end.debug.ptr = end.debug.ptr->next;
		}
		TObjectIterator pos;
		pos.debug.ptr = to->m_objects.m_end.next;
		CSpoolableMissionObject::Transfer(from, begin, end, to, pos);
	}
}

// 0x18e070 CSpoolableMissionObject::Initialise
void CSpoolableMissionObject::Initialise(struct CAutoPtr_ISpoolableMissionObject_int_ piCreationObject, struct CAutoPtr_const_IMovingObject_int_ piMovingObject, MAv4ref v4LastKnownPosition, MAreal lastKnownHeading) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
  fixed_list_node_pointers *pfVar1;
  unsigned __int128 auVar2;
  CDependencyList *this_00;
  
  auVar2 = (unsigned __int128)0x0;
  this_00 = (CDependencyList *)(hamster__CreateObject(EFactoryType_DependencyList));
  hamster__GetFactoryName(EFactoryType_DependencyList);
  (this->m_ref).list = this_00;
  ((CDependencyList *)(this_00))->CDependencyList::Initialise(piCreationObject.m_pPointer, piMovingObject.m_pPointer, AP_VEC<MAv4ref>((auVar2 | (unsigned __int128)v4LastKnownPosition.m_Vector)), lastKnownHeading);
  pfVar1 = (((this->m_ref).list)->m_objects).m_end.next;
  this->m_bStrongLinkWithDependent = false;
  (this->m_ref).i.debug.ptr = pfVar1;
  return;
}

// 0x18e108 CSpoolableMissionObject::Initialise
void CSpoolableMissionObject::Initialise(struct CAutoPtr_ISpoolableMissionObject_int_ piCreationObject, struct CAutoPtr_const_IMovingObject_int_ piMovingObject, struct CAutoPtr_ISpoolableMissionObject_int_ piDependee, struct CAutoPtr_IVirtualObject_int_ piVirtualObject, bool bEnableSpooling) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SDependentObjectReference ref;
	piDependee.m_pPointer->Create();
	CSpoolableMissionObject *handler = piDependee.m_pPointer->GetSpoolHandler();
	SDependentObjectReference ref;
	ref.list = handler->m_ref.list;
	ref.i = handler->m_ref.i;
	this->m_ref.list = ref.list;
	TObjectIterator it = ref.list->Insert(piCreationObject.m_pPointer, (IMovingObject *)piMovingObject.m_pPointer, ref.i, piVirtualObject, bEnableSpooling);
	this->m_ref.i = it;
	this->m_bStrongLinkWithDependent = false;
	handler = piDependee.m_pPointer->GetSpoolHandler();
	handler->m_bStrongLinkWithDependent = piVirtualObject.m_pPointer != nullptr;
}

// 0x18e1e8 CSpoolableMissionObject::SetDependent
void CSpoolableMissionObject::SetDependent(struct CSpoolableMissionObject *pDependentObject) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CDependencyList *list;
	// struct CDependencyList *piObject;
	CDependencyList *from = pDependentObject->m_ref.list;
	TObjectIterator begin;
	begin.debug.ptr = from->m_objects.m_end.next;
	TObjectIterator end;
	end.debug.ptr = &from->m_objects.m_end;
	TObjectIterator pos;
	pos.debug.ptr = this->m_ref.i.debug.ptr->next;
	CSpoolableMissionObject::Transfer(from, begin, end, this->m_ref.list, pos);
	void_hamster__SHamsterDelete d;
	d(from);
}

// 0x18e238 CSpoolableMissionObject::Unregister
void CSpoolableMissionObject::Unregister() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_node_pointers *ptrs;
  ((CDependencyList *)((this->m_ref).list))->DisablePingingOut((((this->m_ref).i.debug.data)->value).piCreation);
  return;
}

// 0x18e260 CSpoolableMissionObject::Transfer
void CSpoolableMissionObject::Transfer(struct CDependencyList *from, TObjectIterator begin, TObjectIterator end, struct CDependencyList *to, TObjectIterator pos) {
	// locals in the PS2 build (incl. inlined callees):
	// TObjectIterator i;
	// struct CSpoolableMissionObject *p;
	TObjectIterator it = to->Transfer(from, begin, end, pos);
	if (it.debug.ptr != pos.debug.ptr) {
		do {
			CSpoolableMissionObject *p = ((TSpoolNode *)it.debug.ptr)->value.piCreation->GetSpoolHandler();
			p->m_ref.list = to;
			p->m_ref.i = it;
			it.debug.ptr = it.debug.ptr->next;
		} while (it.debug.ptr != pos.debug.ptr);
	}
}

// 0x18e2f0 CSpoolableMissionObject::CreateObjects
bool CSpoolableMissionObject::CreateObjects() {
  bool createObjects;
  
  createObjects = ((CDependencyList *)((this->m_ref).list))->CreateObjects();
  return createObjects;
}

// 0x18e310 CSpoolableMissionObject::DeletionCheck
bool CSpoolableMissionObject::DeletionCheck(bool removeResident) {
  bool deletionCheck;
  
  deletionCheck = ((CDependencyList *)((this->m_ref).list))->DeletionCheck(removeResident);
  return !deletionCheck;
}

