// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_FRAMEWORK_ACTIVENODECOLLECTIONMANAGER_H
#define PROJECTS_DRIVER4_LIFE_FRAMEWORK_ACTIVENODECOLLECTIONMANAGER_H

struct ILifeNodeCollection : IInterface {
	ILifeNodeCollection& operator=();
	ILifeNodeCollection();
	ILifeNodeCollection();
	/* vtable[1] */ virtual ILifeNodeCollection(ILifeNodeCollection*, int, void);
	/* vtable[2] */ virtual uint32 GetCount();
	/* vtable[3] */ virtual void Remove();
	/* vtable[4] */ virtual void Remove();
	/* vtable[5] */ virtual void AddNode();
	/* vtable[6] */ virtual ILifeNode* GetNode();
	/* vtable[7] */ virtual ILifeNode* GetNode();
	/* vtable[8] */ virtual void BroadcastUpdate();
	/* vtable[9] */ virtual void BroadcastRender();
};

enum kAction {
	kAddNode = 0,
	kRemoveNode = 1
};

struct fixed_vector<CActiveNodeCollectionManager::ENTRY,68,ri::fuz_container_failure_policy> {
private:
	a4 m_array[136];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<CActiveNodeCollectionManager::ENTRY,68,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	ENTRY& at();
	ENTRY& at();
	ENTRY& operator[]();
	ENTRY& operator[]();
	ENTRY* begin();
	ENTRY* begin();
	ENTRY* end();
	ENTRY* end();
	reverse_iterator<CActiveNodeCollectionManager::ENTRY *> rbegin();
	reverse_iterator<const CActiveNodeCollectionManager::ENTRY *> rbegin();
	reverse_iterator<CActiveNodeCollectionManager::ENTRY *> rend();
	reverse_iterator<const CActiveNodeCollectionManager::ENTRY *> rend();
	ENTRY& front();
	ENTRY& front();
	ENTRY& back();
	ENTRY& back();
	void push_back();
	void pop_back();
	fixed_vector<CActiveNodeCollectionManager::ENTRY,68,ri::fuz_container_failure_policy>& operator=();
	void assign();
	ENTRY* erase();
	ENTRY* erase();
	void clear();
	ENTRY* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	ENTRY* typed_array();
	ENTRY* typed_array();
	ENTRY* indexed_pointer();
	ENTRY* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CActiveNodeCollectionManager {
private:
	fixed_vector<CActiveNodeCollectionManager::ENTRY,68,ri::fuz_container_failure_policy> m_ActionList;
	CAutoPtr<ILifeNodeCollection,int> m_pActiveCollection;
	
public:
	CActiveNodeCollectionManager& operator=();
	CActiveNodeCollectionManager();
	CActiveNodeCollectionManager();
	CActiveNodeCollectionManager(CActiveNodeCollectionManager*, int, void);
	void Apply();
	void PushAction(kAction action, CAutoPtr<ILifeNode,int> node);
	void BroadcastUpdate();
	void DisableActiveNodes();
};

extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern CFactory<CActiveNodeCollectionManager,ESingletonType_ActiveLifeNodeCollectionManager,ECageType_End> factory_activeLifeNodeCollectionManager;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node();
deleter_node*& ri_detail::singleton::deleter_list_begin();
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();
void CActiveNodeCollectionManager::~CActiveNodeCollectionManager(int __in_chrg);
void ri::singleton<SLifeEventDebugging>::destroy_node();
creator_function_return_type hamster::CHamsterObjectCreator<CActiveNodeCollectionManager, CActiveNodeCollectionManager>::Create();
void ri_detail::singleton::delete_all();
void void hamster::SHamsterDelete::operator()<ILifeNodeCollection>(ILifeNodeCollection *pPointer);
void _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_ActiveNodeCollectionManager.cppJyaaaa();

#endif // PROJECTS_DRIVER4_LIFE_FRAMEWORK_ACTIVENODECOLLECTIONMANAGER_H
