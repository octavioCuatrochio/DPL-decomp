// STATUS: NOT STARTED

#include "NodeCollection.h"

struct SHamsterObject_InCage<CLifeNodeCollection<1024>,hamster::EFactoryType,EFactoryType_LifeNodeCollection,ILifeNodeCollection,ECageType_LifeNodeCollection> {
	SHamsterObject_InCage<CLifeNodeCollection<1024>,hamster::EFactoryType,EFactoryType_LifeNodeCollection,ILifeNodeCollection,ECageType_LifeNodeCollection>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNodeCollection<1024>,hamster::EFactoryType,EFactoryType_LifeNodeCollection,ILifeNodeCollection>,hamster::SHamsterObject_InCage<CLifeNodeCollection<1024>,hamster::EFactoryType,EFactoryType_LifeNodeCollection,ILifeNodeCollection,ECageType_LifeNodeCollection> > : SHamsterObject_InCage<CLifeNodeCollection<1024>,hamster::EFactoryType,EFactoryType_LifeNodeCollection,ILifeNodeCollection,ECageType_LifeNodeCollection> {
};

struct CHamsterObject<CLifeNodeCollection<1024>,hamster::EFactoryType,EFactoryType_LifeNodeCollection,ILifeNodeCollection,ECageType_LifeNodeCollection> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNodeCollection<1024>,hamster::EFactoryType,EFactoryType_LifeNodeCollection,ILifeNodeCollection>,hamster::SHamsterObject_InCage<CLifeNodeCollection<1024>,hamster::EFactoryType,EFactoryType_LifeNodeCollection,ILifeNodeCollection,ECageType_LifeNodeCollection> > {
};

struct CFactory<CLifeNodeCollection<1024>,EFactoryType_LifeNodeCollection,ECageType_LifeNodeCollection> : CHamsterObject<CLifeNodeCollection<1024>,hamster::EFactoryType,EFactoryType_LifeNodeCollection,ILifeNodeCollection,ECageType_LifeNodeCollection> {
};

struct SHamsterObject_InCage<CLifeNodeCollection<1024>,hamster::EFactoryType,EFactoryType_ActiveLifeNodeCollection,ILifeNodeCollection,ECageType_LifeNodeCollection> {
	SHamsterObject_InCage<CLifeNodeCollection<1024>,hamster::EFactoryType,EFactoryType_ActiveLifeNodeCollection,ILifeNodeCollection,ECageType_LifeNodeCollection>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNodeCollection<1024>,hamster::EFactoryType,EFactoryType_ActiveLifeNodeCollection,ILifeNodeCollection>,hamster::SHamsterObject_InCage<CLifeNodeCollection<1024>,hamster::EFactoryType,EFactoryType_ActiveLifeNodeCollection,ILifeNodeCollection,ECageType_LifeNodeCollection> > : SHamsterObject_InCage<CLifeNodeCollection<1024>,hamster::EFactoryType,EFactoryType_ActiveLifeNodeCollection,ILifeNodeCollection,ECageType_LifeNodeCollection> {
};

struct CHamsterObject<CLifeNodeCollection<1024>,hamster::EFactoryType,EFactoryType_ActiveLifeNodeCollection,ILifeNodeCollection,ECageType_LifeNodeCollection> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNodeCollection<1024>,hamster::EFactoryType,EFactoryType_ActiveLifeNodeCollection,ILifeNodeCollection>,hamster::SHamsterObject_InCage<CLifeNodeCollection<1024>,hamster::EFactoryType,EFactoryType_ActiveLifeNodeCollection,ILifeNodeCollection,ECageType_LifeNodeCollection> > {
};

struct CFactory<CLifeNodeCollection<1024>,EFactoryType_ActiveLifeNodeCollection,ECageType_LifeNodeCollection> : CHamsterObject<CLifeNodeCollection<1024>,hamster::EFactoryType,EFactoryType_ActiveLifeNodeCollection,ILifeNodeCollection,ECageType_LifeNodeCollection> {
};

struct NodeRef {
	int iStepCounter;
	int nStepsPerUpdate;
	CAutoPtr<ILifeNode,int> node;
};

struct fixed_vector<CLifeNodeCollection<1024>::NodeRef,1024,ri::fuz_container_failure_policy> {
private:
	a4 m_array[3072];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<CLifeNodeCollection<1024>::NodeRef,1024,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	NodeRef& at();
	NodeRef& at();
	NodeRef& operator[]();
	NodeRef& operator[]();
	NodeRef* begin();
	NodeRef* begin();
	NodeRef* end();
	NodeRef* end();
	reverse_iterator<CLifeNodeCollection<1024>::NodeRef *> rbegin();
	reverse_iterator<const CLifeNodeCollection<1024>::NodeRef *> rbegin();
	reverse_iterator<CLifeNodeCollection<1024>::NodeRef *> rend();
	reverse_iterator<const CLifeNodeCollection<1024>::NodeRef *> rend();
	NodeRef& front();
	NodeRef& front();
	NodeRef& back();
	NodeRef& back();
	void push_back();
	void pop_back();
	fixed_vector<CLifeNodeCollection<1024>::NodeRef,1024,ri::fuz_container_failure_policy>& operator=();
	void assign();
	NodeRef* erase();
	NodeRef* erase();
	void clear();
	NodeRef* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	NodeRef* typed_array();
	NodeRef* typed_array();
	NodeRef* indexed_pointer();
	NodeRef* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CLifeNodeCollection<1024> : ILifeNodeCollection {
private:
	fixed_vector<CLifeNodeCollection<1024>::NodeRef,1024,ri::fuz_container_failure_policy> m_Collection;
	
public:
	CLifeNodeCollection<1024>& operator=();
	CLifeNodeCollection();
	CLifeNodeCollection();
	/* vtable[1] */ virtual CLifeNodeCollection(CLifeNodeCollection<1024>*, int, void);
	/* vtable[2] */ virtual uint32 GetCount();
	/* vtable[3] */ virtual void Remove(CAutoPtr<ILifeNode,int> node);
	/* vtable[4] */ virtual void Remove();
	/* vtable[5] */ virtual void AddNode(CAutoPtr<ILifeNode,int> node);
	/* vtable[6] */ virtual ILifeNode* GetNode(uint32 index);
	/* vtable[7] */ virtual ILifeNode* GetNode();
	/* vtable[8] */ virtual void BroadcastUpdate();
	/* vtable[9] */ virtual void BroadcastRender(CAutoPtr<IViewport_Draw,int> viewport);
};

CFactory<CLifeNodeCollection<1024>,EFactoryType_LifeNodeCollection,ECageType_LifeNodeCollection> entire_node_collection;
CFactory<CLifeNodeCollection<1024>,EFactoryType_ActiveLifeNodeCollection,ECageType_LifeNodeCollection> active_node_collection;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type CLifeNodeCollection<1024> virtual table[11] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNodeCollection<1024>::~CLifeNodeCollection,
		/* .__delta2 = */ 18272
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNodeCollection<1024>::GetCount,
		/* .__delta2 = */ 18624
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNodeCollection<1024>::Remove,
		/* .__delta2 = */ 18632
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNodeCollection<1024>::Remove,
		/* .__delta2 = */ 18720
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNodeCollection<1024>::AddNode,
		/* .__delta2 = */ 18824
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNodeCollection<1024>::GetNode,
		/* .__delta2 = */ 18912
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNodeCollection<1024>::GetNode,
		/* .__delta2 = */ 18960
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNodeCollection<1024>::BroadcastUpdate,
		/* .__delta2 = */ 19008
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNodeCollection<1024>::BroadcastRender,
		/* .__delta2 = */ 19208
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNodeCollection<1024>, ILifeNodeCollection, 29>::Create() {}

void CLifeNodeCollection<1024>::~CLifeNodeCollection(int __in_chrg) {
	NodeRef *iterator;
	fixed_vector<CLifeNodeCollection<1024>::NodeRef,1024,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CLifeNodeCollection<1024>::NodeRef,1024,ri::fuz_container_failure_policy> *this;
	ILifeNode *pPointer;
	ECageType eCage;
	ECageType eCage;
	ILifeNode *ptr;
	size_t size;
	ILifeNodeCollection *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

uint32 CLifeNodeCollection<1024>::GetCount() {}

void CLifeNodeCollection<1024>::Remove(uint32 index) {
	fixed_vector<CLifeNodeCollection<1024>::NodeRef,1024,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	size_t index;
}

void CLifeNodeCollection<1024>::Remove(CAutoPtr<ILifeNode,int> node) {
	size_t index;
	size_t index;
	size_t index;
}

void CLifeNodeCollection<1024>::AddNode(CAutoPtr<ILifeNode,int> node) {
	NodeRef reference;
	fixed_vector<CLifeNodeCollection<1024>::NodeRef,1024,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CLifeNodeCollection<1024>::NodeRef,1024,ri::fuz_container_failure_policy> *this;
}

ILifeNode* CLifeNodeCollection<1024>::GetNode(uint32 index) {
	fixed_vector<CLifeNodeCollection<1024>::NodeRef,1024,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
}

ILifeNode* CLifeNodeCollection<1024>::GetNode(uint32 index) {
	fixed_vector<CLifeNodeCollection<1024>::NodeRef,1024,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
}

void CLifeNodeCollection<1024>::BroadcastUpdate() {
	NodeRef *iterator;
	fixed_vector<CLifeNodeCollection<1024>::NodeRef,1024,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CLifeNodeCollection<1024>::NodeRef,1024,ri::fuz_container_failure_policy> *this;
}

void CLifeNodeCollection<1024>::BroadcastRender(CAutoPtr<IViewport_Draw,int> viewport) {
	NodeRef *iterator;
	fixed_vector<CLifeNodeCollection<1024>::NodeRef,1024,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CLifeNodeCollection<1024>::NodeRef,1024,ri::fuz_container_failure_policy> *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_NodeCollection.cppRJaaaa() {}
