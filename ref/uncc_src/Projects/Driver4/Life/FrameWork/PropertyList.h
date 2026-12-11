// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_FRAMEWORK_PROPERTYLIST_H
#define PROJECTS_DRIVER4_LIFE_FRAMEWORK_PROPERTYLIST_H

struct PROPERTY {
	uint8 type;
	int8 iPad;
	int16 iString;
	uint32 length;
	
	PROPERTY& operator=();
	PROPERTY();
	PROPERTY();
	void* GetData();
};

struct PropertyListHeader {
	uint32 count;
};

struct CPropertyList {
	PropertyListHeader *m_pHeader;
	
	CPropertyList& operator=();
	CPropertyList(void *pData);
private:
	CPropertyList();
public:
	CPropertyList();
	CPropertyList(CPropertyList*, int, void);
	uint32 GetPropertyCount();
	CPropertyList GetNextList();
	PROPERTY& GetProperty(size_t index);
	PropertyListHeader* GetNextListHeader();
private:
	static PROPERTY* NextProperty(/* parameters unknown */);
	PROPERTY* GetFirstPropertyInNextList();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void LifeProperties::CPropertyList::~CPropertyList(int __in_chrg);

#endif // PROJECTS_DRIVER4_LIFE_FRAMEWORK_PROPERTYLIST_H
