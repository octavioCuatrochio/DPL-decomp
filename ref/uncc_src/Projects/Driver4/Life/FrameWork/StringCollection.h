// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_FRAMEWORK_STRINGCOLLECTION_H
#define PROJECTS_DRIVER4_LIFE_FRAMEWORK_STRINGCOLLECTION_H

struct CStringCollection {
private:
	size_t m_DataLength;
	void *m_pData;
	
public:
	CStringCollection& operator=();
	CStringCollection();
	CStringCollection();
	CStringCollection(CStringCollection*, int, void);
	void Initialise(void *pData, size_t length);
	void Release();
	size_t GetCount();
	char* GetString(size_t index);
	int GetStringIndex(char *pszString);
};

struct StringCollectionHeader {
	int count;
};

extern CFactory<CStringCollection,EFactoryType_LifeStringCollection,ECageType_End> factory_lifeStringCollection;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CStringCollection::~CStringCollection(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CStringCollection, CStringCollection>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_StringCollection.cppWBaaaa();

#endif // PROJECTS_DRIVER4_LIFE_FRAMEWORK_STRINGCOLLECTION_H
