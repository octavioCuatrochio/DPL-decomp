// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/FrameWork/PropertyList.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/FrameWork/PropertyList.cpp
#include "dpl.h"

// 0x1a64d0 LifeProperties::CPropertyList::CPropertyList
LifeProperties__CPropertyList::LifeProperties__CPropertyList(void *pData) {
	this->m_pHeader = (struct PropertyListHeader *)pData;
}

// 0x1a64e0 LifeProperties::CPropertyList::~CPropertyList
LifeProperties__CPropertyList::~LifeProperties__CPropertyList() {
	// empty in original: the PS2 body only deletes `this` when (__in_chrg & 1); C++ emits that.
}

// 0x1a6508 LifeProperties::CPropertyList::GetPropertyCount
uint32 LifeProperties__CPropertyList::GetPropertyCount() {
	return this->m_pHeader->count;
}

// 0x1a6518 LifeProperties::CPropertyList::GetProperty
struct PROPERTY &LifeProperties__CPropertyList::GetProperty(size_t index) {
	struct PROPERTY *property = (struct PROPERTY *)(this->m_pHeader + 1);
	for (size_t i = 0; i < index; ++i) {
		property = NextProperty(property);
	}
	return *property;
}

// 0x1a6580 LifeProperties::CPropertyList::GetNextListHeader
struct PropertyListHeader *LifeProperties__CPropertyList::GetNextListHeader() {
	return (struct PropertyListHeader *)this->GetFirstPropertyInNextList();
}

// 0x1a65a0 LifeProperties::CPropertyList::NextProperty
struct PROPERTY *LifeProperties__CPropertyList::NextProperty(struct PROPERTY *property) {
	// PS2 32-bit addu wraps at 32 bits before the 4-byte alignment.
	uint32 address = (uint32)(uintptr_t)property + property->length + 11;
	return (struct PROPERTY *)(uintptr_t)(address & 0xfffffffcU);
}

// 0x1a65c0 LifeProperties::CPropertyList::GetFirstPropertyInNextList
struct PROPERTY *LifeProperties__CPropertyList::GetFirstPropertyInNextList() {
	struct PROPERTY *property = (struct PROPERTY *)(this->m_pHeader + 1);
	uint32 count = this->m_pHeader->count;
	for (uint32 i = 0; i < count; ++i) {
		// PS2 32-bit addu wraps at 32 bits before the 4-byte alignment.
		uint32 address = (uint32)(uintptr_t)property + property->length + 11;
		property = (struct PROPERTY *)(uintptr_t)(address & 0xfffffffcU);
	}
	return property;
}
