// STATUS: NOT STARTED

#include "PropertyList.h"

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

CPropertyList* LifeProperties::CPropertyList::CPropertyList() {}

CPropertyList* LifeProperties::CPropertyList::CPropertyList(void *pData) {}

void LifeProperties::CPropertyList::~CPropertyList(int __in_chrg) {}

uint32 LifeProperties::CPropertyList::GetPropertyCount() {}

PROPERTY& LifeProperties::CPropertyList::GetProperty(size_t index) {
	PROPERTY *property;
}

CPropertyList LifeProperties::CPropertyList::GetNextList() {}

PropertyListHeader* LifeProperties::CPropertyList::GetNextListHeader() {}

PROPERTY* LifeProperties::CPropertyList::NextProperty(PROPERTY *property) {
	unsigned int nPropertyAddress;
}

PROPERTY* LifeProperties::CPropertyList::GetFirstPropertyInNextList() {
	PROPERTY *property;
	uint32 loop;
	unsigned int nPropertyAddress;
}
