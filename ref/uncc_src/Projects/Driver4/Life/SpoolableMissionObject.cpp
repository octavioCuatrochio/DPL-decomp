// STATUS: NOT STARTED

#include "SpoolableMissionObject.h"

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CSpoolableMissionObject::Uninitialise(bool bDeleteAll) {
	CDependencyList *this;
}

void CSpoolableMissionObject::UnsetDependent() {
	CDependencyList *from;
	CDependencyList *this;
	CDependencyList *to;
	TObjectIterator end;
	creator_function_return_type p;
	CDependencyList *this;
}

void CSpoolableMissionObject::Initialise(CAutoPtr<ISpoolableMissionObject,int> piCreationObject, CAutoPtr<const IMovingObject,int> piMovingObject, MAv4ref v4LastKnownPosition, MAreal lastKnownHeading) {
	creator_function_return_type p;
}

void CSpoolableMissionObject::Initialise(CAutoPtr<ISpoolableMissionObject,int> piCreationObject, CAutoPtr<const IMovingObject,int> piMovingObject, CAutoPtr<ISpoolableMissionObject,int> piDependee, CAutoPtr<IVirtualObject,int> piVirtualObject, bool bEnableSpooling) {
	SDependentObjectReference ref;
}

void CSpoolableMissionObject::SetDependent(CSpoolableMissionObject *pDependentObject) {
	CDependencyList *list;
	CDependencyList *this;
	CDependencyList *this;
	CDependencyList *piObject;
}

void CSpoolableMissionObject::Unregister() {
	fixed_list_node_pointers *ptrs;
}

void CSpoolableMissionObject::Transfer(CDependencyList *from, TObjectIterator begin, TObjectIterator end, CDependencyList *to, TObjectIterator pos) {
	TObjectIterator i;
	CSpoolableMissionObject *p;
}

void CSpoolableMissionObject::Refresh() {}

bool CSpoolableMissionObject::CreateObjects() {}

bool CSpoolableMissionObject::DeletionCheck(bool removeResident) {}

void void hamster::SHamsterDelete::operator()<CDependencyList>(CDependencyList *pPointer) {
	ECageType eCage;
	CDependencyList *ptr;
	ECageType eCage;
}
