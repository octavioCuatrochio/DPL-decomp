// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_FRAMEWORK_WIRECOLLECTION_H
#define PROJECTS_DRIVER4_LIFE_FRAMEWORK_WIRECOLLECTION_H

struct WireCollectionHeader {
	uint32 count;
	
	WireCollectionHeader& operator=();
	WireCollectionHeader();
	WireCollectionHeader();
	WireCollectionHeader* GetNextCollection();
};

struct WireCollection {
	CAutoPtr<ILifeNode,int> m_owningNode;
private:
	WireCollectionHeader *m_pWireList;
	CLifeNodeFactory *m_pNodeFactory;
	
public:
	WireCollection(WireCollectionHeader *pCollection, CLifeNodeFactory *pNodeFactory);
	WireCollection();
	WireCollection();
	WireCollection();
	WireCollection(WireCollection*, int, void);
	WireCollection& operator=(WireCollection &other);
	void NotifySuccess();
	void NotifyFailure();
	void NotifyWireSuccess(uint wireNumber);
	void NotifyWireFailure(uint wireNumber);
	void NodeSpecificEnable();
	void NodeSpecificDisable();
	void RandomEnable(unsigned int randomVal);
	void RandomDisable(unsigned int randomVal);
	uint32 GetNumberOfWires();
private:
	void FireFailureWire(CAutoPtr<ILifeNode,int> pNode, uint8 wireType);
	void FireSuccessWire(CAutoPtr<ILifeNode,int> pNode, uint8 wireType);
	void LogNotifySuccess(bool &bMessageLogged);
	void LogNotifyFailure(bool &bMessageLogged);
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
void WireCollection::~WireCollection(int __in_chrg);

#endif // PROJECTS_DRIVER4_LIFE_FRAMEWORK_WIRECOLLECTION_H
