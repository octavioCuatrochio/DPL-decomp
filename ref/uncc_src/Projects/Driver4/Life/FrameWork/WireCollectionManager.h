// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_FRAMEWORK_WIRECOLLECTIONMANAGER_H
#define PROJECTS_DRIVER4_LIFE_FRAMEWORK_WIRECOLLECTIONMANAGER_H

struct CWireCollectionManager {
private:
	size_t m_DataLength;
	void *m_pDataBlock;
	CLifeNodeFactory *m_pNodeFactory;
	
public:
	CWireCollectionManager& operator=();
	CWireCollectionManager();
	CWireCollectionManager();
	CWireCollectionManager(CWireCollectionManager*, int, void);
	size_t GetCount();
	void Initialise(void *pDataBlock, size_t length);
	void Release();
	bool GetCollection(int ident, WireCollection &collection);
	void SetLifeEventData(CLifeNodeFactory *pNodeFactory);
};

extern CFactory<CWireCollectionManager,EFactoryType_LifeWireCollectionManager,ECageType_End> factory_wireCollectionManager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CWireCollectionManager::~CWireCollectionManager(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CWireCollectionManager, CWireCollectionManager>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_WireCollectionManager.cpp7Paaaa();

#endif // PROJECTS_DRIVER4_LIFE_FRAMEWORK_WIRECOLLECTIONMANAGER_H
