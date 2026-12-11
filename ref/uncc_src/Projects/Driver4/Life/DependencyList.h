// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_DEPENDENCYLIST_H
#define PROJECTS_DRIVER4_LIFE_DEPENDENCYLIST_H

struct IVirtualObject : IInterface {
	IVirtualObject& operator=();
	IVirtualObject();
	IVirtualObject();
	/* vtable[1] */ virtual IVirtualObject(IVirtualObject*, int, void);
	/* vtable[2] */ virtual void CreateVirtualObject();
	/* vtable[3] */ virtual void DeleteVirtualObject();
	/* vtable[4] */ virtual bool SafeToDevirtualise();
	/* vtable[5] */ virtual IMovingObject* GetVirtualMovingObject();
};

struct SObject {
	ISpoolableMissionObject *piCreation;
	IMovingObject *piMovingObject;
};

struct SPositionalStuff {
	IMovingObject *piOverrideMovingObject;
	MAv4 v4LastKnownPosition;
	float fLastKnownHeading;
	
	SPositionalStuff& operator=();
	SPositionalStuff();
	SPositionalStuff();
	void SetLastKnowns();
};

typedef fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> TObjectList;

struct fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[32];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static SObject& get_node_value(/* parameters unknown */);
	static SObject& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<mission_dependencies::SObject,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<mission_dependencies::SObject,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	SObject& front();
	SObject& front();
	SObject& back();
	SObject& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	void remove();
	void reverse();
	void splice();
private:
	fixed_list_node_pointers* get_front_ptr();
	void set_front_ptr();
	fixed_list_node_pointers* get_back_ptr();
	void set_back_ptr();
	fixed_list_node_pointers* get_end_ptr();
	fixed_list_node_pointers* get_end_ptr();
	void construct();
	static void validate_container_full(/* parameters unknown */);
};

typedef fixed_list_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > TObjectIterator;

struct CVirtualObject {
private:
	IVirtualObject *m_piVirtualObject;
	ISpoolableMissionObject *m_piVirtualObjectSupplier;
	
public:
	CVirtualObject& operator=();
	CVirtualObject();
	CVirtualObject();
	IVirtualObject* Object();
	ISpoolableMissionObject* Supplier();
	void Set();
	void Set();
	void Release();
};

struct CDependencyList : ResidentAreaDependantEventInterface, ResidentAreaDependantInterface {
private:
	TObjectList m_objects;
	SPositionalStuff m_positional;
	bool m_bResident;
	bool m_bAwaitingCreation;
	CVirtualObject m_virtual;
	ISpoolableMissionObject *m_piPingInhibitor;
	
public:
	CDependencyList& operator=();
	CDependencyList();
	CDependencyList* Initialise();
	CDependencyList* Initialise();
	CDependencyList();
	/* vtable[1] */ virtual CDependencyList(CDependencyList*, int, void);
	TObjectIterator Insert(ISpoolableMissionObject *piDependentObject, IMovingObject *piMovingObject, TObjectIterator iImmediateDependee, CAutoPtr<IVirtualObject,int> piVirtualObject, bool bEnableSpooling);
	void Erase(TObjectIterator i);
	void DisablePingingOut(ISpoolableMissionObject *piPingInhibitor);
	SPositionalStuff& GetPositionalStuff();
	TObjectIterator Begin();
	TObjectIterator End();
	unsigned int Size();
	TObjectIterator Transfer(CDependencyList *list, TObjectIterator begin, TObjectIterator end, TObjectIterator pos);
	void DeleteAll();
	void Refresh();
	bool DeletionCheck(bool removeResident);
	bool CreateObjects();
	MAv4 GetObjectPosition();
	/* vtable[2] */ virtual void residentAreaDependantEventLeftResidentArea();
	/* vtable[3] */ virtual void residentAreaDependantEventEnteredResidentArea();
	/* vtable[2] */ virtual MAv2 residentAreaDependantPosition();
	/* vtable[3] */ virtual float residentAreaDependantRadius();
private:
	static void Output(/* parameters unknown */);
	void AllowPing();
	void InhibitPing(ISpoolableMissionObject *piPingInhibitor);
	void OnElementRemoved(bool bVirtual, bool bInhibit);
	void TransferElement(CDependencyList *list, TObjectIterator i, TObjectIterator pos);
	void Register();
	void Unregister();
	void PingIn();
	void PingOut();
	void CreateVirtualObject();
	void DeleteVirtualObject();
	bool IsCreationPossible();
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<mission_dependencies::SObject,fuz::fixed_list_node_pointers> *data;
};

struct fixed_list_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	SObject& operator*();
	SObject* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject, 8, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct CAutoPtr<IVirtualObject,int> {
	IVirtualObject *m_pPointer;
	
	CAutoPtr<IVirtualObject,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IVirtualObject,int>& operator=();
	IVirtualObject* operator->();
	IVirtualObject* operator IVirtualObject *();
	bool operator<();
};

extern __vtbl_ptr_type CDependencyList::ResidentAreaDependantInterface virtual table[5];
extern __vtbl_ptr_type CDependencyList virtual table[5];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CFactory<CDependencyList,EFactoryType_DependencyList,ECageType_DependencyList> factory_dependencyList;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

void CDependencyList::~CDependencyList(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CDependencyList, CDependencyList, 42>::Create();
fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy>* fuz::fixed_list<mission_dependencies::SObject, 8, ri::fuz_container_failure_policy>::fixed_list(fixed_list<mission_dependencies::SObject,8,ri::fuz_container_failure_policy> &rhs);
CoreCreate mission_dependencies::CoreCreate for_each<fuz::fixed_list_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject, 8, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >, mission_dependencies::CoreCreate>(fixed_list_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first, fixed_list_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __last, CoreCreate __f);
void _GLOBAL_$I$z__Projects_Driver4_Life_DependencyList.cppdNaaaa();

#endif // PROJECTS_DRIVER4_LIFE_DEPENDENCYLIST_H
