// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_FRAMEWORK_NETWORKDATACOLLECTION_H
#define PROJECTS_DRIVER4_LIFE_FRAMEWORK_NETWORKDATACOLLECTION_H

struct CNetworkDataCollection {
private:
	size_t m_DataLength;
	void *m_pRawData;
	short int *m_NetworkDataIndices;
	
public:
	CNetworkDataCollection& operator=();
	CNetworkDataCollection();
	CNetworkDataCollection();
	CNetworkDataCollection(CNetworkDataCollection*, int, void);
	void Initialise(void *pData, size_t length);
	void Reset();
	size_t GetNumVars();
	short int GetVarStringIndex(size_t index);
};

extern CFactory<CNetworkDataCollection,EFactoryType_NetworkDataCollection,ECageType_End> factory_networkDataCollection;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CNetworkDataCollection::~CNetworkDataCollection(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CNetworkDataCollection, CNetworkDataCollection>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_NetworkDataCollection.cppCIaaaa();

#endif // PROJECTS_DRIVER4_LIFE_FRAMEWORK_NETWORKDATACOLLECTION_H
