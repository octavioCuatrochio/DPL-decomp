// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_FRAMEWORK_ACTORSETS_ACTORSETCOLLECTION_H
#define PROJECTS_DRIVER4_LIFE_FRAMEWORK_ACTORSETS_ACTORSETCOLLECTION_H

struct CAutoPtr<CLifeActorFactory,int> {
	CLifeActorFactory *m_pPointer;
	
	CAutoPtr<CLifeActorFactory,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CLifeActorFactory,int>& operator=();
	CLifeActorFactory* operator->();
	CLifeActorFactory* operator CLifeActorFactory *();
	bool operator<();
};

struct CollectionHeader {
	uint32 count;
	
	CollectionHeader& operator=();
	CollectionHeader();
	CollectionHeader();
	CollectionHeader* GetNextCollection();
};

enum EStateOfActors {
	EStateOfActors_SomeAlive = 0,
	EStateOfActors_AllDead = 1,
	EStateOfActors_Max = 2
};

struct CActorSetCollection {
private:
	EStateOfActors m_currentState;
	unsigned int m_lastUpdateFrame;
	CollectionHeader *m_pSetList;
	CAutoPtr<CLifeActorFactory,int> m_pActorFactory;
	
public:
	CActorSetCollection& operator=();
	CActorSetCollection(CActorSetCollection &other);
	CActorSetCollection();
	CActorSetCollection();
	CActorSetCollection();
	CActorSetCollection(CActorSetCollection*, int, void);
	void Enable();
	void Disable();
	CAutoPtr<ILifeActor,int> operator[](unsigned int i);
	CAutoPtr<const ILifeActor,int> operator[]();
	bool GetPositionOfMember(unsigned int index, MAv4 &r);
	bool IsMemberAlive(unsigned int index);
	int SizeOfSet();
	EStateOfActors GetState();
private:
	EStateOfActors UpdateState();
};

extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node();
FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
deleter_node*& ri_detail::singleton::deleter_list_begin();
void CActorSetCollection::~CActorSetCollection(int __in_chrg);
void ri::singleton<SLifeEventDebugging>::destroy_node();
void ri_detail::singleton::delete_all();
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();

#endif // PROJECTS_DRIVER4_LIFE_FRAMEWORK_ACTORSETS_ACTORSETCOLLECTION_H
