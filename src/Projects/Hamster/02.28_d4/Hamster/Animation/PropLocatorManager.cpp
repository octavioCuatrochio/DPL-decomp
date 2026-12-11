// STATUS: PORTED (Initialise FAILS only when m_size starts >= fixed_vector capacity 2: PS2 m_array[2] aliases m_size, and 8-byte PC pointers; asm matches. dtor, GetPropLocator PASS)
// bucket: auto   PS2 file: Projects/Hamster/02.28_d4/Hamster/Animation/PropLocatorManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Animation/PropLocatorManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2a6638 CPropLocatorManager::Initialise
void CPropLocatorManager::Initialise(uint32 nPropLocators, uint8 *pPropLocatorData) {
	// PS2: one CPropLocator per 0x50-byte record of the data; its first word is the record pointer,
	// the object is appended to the vector (raw pointer store, no ref-count)
	uint32 uVar2 = 0;
	if (nPropLocators != 0) {
		do {
			uVar2 = uVar2 + 1;
			creator_function_return_type aVar1 = hamster__CreateObject(EFactoryType_PropLocator);
			hamster__GetFactoryName(EFactoryType_PropLocator);
			((struct CPropLocator *)aVar1)->m_pLocatorData = (struct s_PropLocator *)pPropLocatorData;
			pPropLocatorData = pPropLocatorData + 0x50;
			this->m_PropLocatorVector.m_array[this->m_PropLocatorVector.m_size].m_pPointer = (struct CPropLocator *)aVar1;
			this->m_PropLocatorVector.m_size = this->m_PropLocatorVector.m_size + 1;
		} while (uVar2 < nPropLocators);
	}
}

// 0x2a7ff8 CPropLocatorManager::~CPropLocatorManager
CPropLocatorManager::~CPropLocatorManager() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
	// size_t size;
	// vtable store has no PC equivalent; the deleting-destructor "delete this" is C++'s job.
	// for_each(m_array, m_array + m_size, FDeleteFactoryObject) inlined (PS2 0x3c68d0): per element
	// a cage slot is freed, otherwise the object is deleted (no destructor call in a cage).
	CAutoPtr_CPropLocator_int_ *first = this->m_PropLocatorVector.m_array;
	CAutoPtr_CPropLocator_int_ *last = this->m_PropLocatorVector.m_array + this->m_PropLocatorVector.m_size;
	for (; first != last; ++first) {
		CPropLocator *ptr = first->m_pPointer;
		ECageType eCage = hamster__FindCageSlot(ptr);
		if (eCage != ECageType_End) {
			hamster__cage_detail__FreeCageSlot(eCage, ptr);
		} else if (ptr != nullptr) {
			delete ptr;
		}
	}
}

// 0x2a8098 CPropLocatorManager::GetPropLocator
struct CAutoPtr_const_CPropLocator_int_ CPropLocatorManager::GetPropLocator(uint32 PropLocatorID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CPropLocator_int_ *it_iPropLocator;
	// struct CAutoPtr_CPropLocator_int_ &rcpToCopy;
	// struct CAutoPtr_CPropLocator_int_ &from;
	struct CAutoPtr_const_CPropLocator_int_ result;
	result.m_pPointer = nullptr;
	CAutoPtr_CPropLocator_int_ *it = this->m_PropLocatorVector.m_array;
	CAutoPtr_CPropLocator_int_ *end = this->m_PropLocatorVector.m_array + this->m_PropLocatorVector.m_size;
	for (; it != end; ++it) {
		if (it->m_pPointer->m_pLocatorData->m_ID == PropLocatorID) {
			result.m_pPointer = it->m_pPointer;
			return result;
		}
	}
	return result;
}

