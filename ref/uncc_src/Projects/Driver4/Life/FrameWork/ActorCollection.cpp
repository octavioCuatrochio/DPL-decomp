// STATUS: NOT STARTED

#include "ActorCollection.h"

struct SHamsterObject_InCage<CLifeActorCollection<1024>,hamster::EFactoryType,EFactoryType_LifeActorCollection,ILifeActorCollection,ECageType_LifeActorCollection> {
	SHamsterObject_InCage<CLifeActorCollection<1024>,hamster::EFactoryType,EFactoryType_LifeActorCollection,ILifeActorCollection,ECageType_LifeActorCollection>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActorCollection<1024>,hamster::EFactoryType,EFactoryType_LifeActorCollection,ILifeActorCollection>,hamster::SHamsterObject_InCage<CLifeActorCollection<1024>,hamster::EFactoryType,EFactoryType_LifeActorCollection,ILifeActorCollection,ECageType_LifeActorCollection> > : SHamsterObject_InCage<CLifeActorCollection<1024>,hamster::EFactoryType,EFactoryType_LifeActorCollection,ILifeActorCollection,ECageType_LifeActorCollection> {
};

struct CHamsterObject<CLifeActorCollection<1024>,hamster::EFactoryType,EFactoryType_LifeActorCollection,ILifeActorCollection,ECageType_LifeActorCollection> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActorCollection<1024>,hamster::EFactoryType,EFactoryType_LifeActorCollection,ILifeActorCollection>,hamster::SHamsterObject_InCage<CLifeActorCollection<1024>,hamster::EFactoryType,EFactoryType_LifeActorCollection,ILifeActorCollection,ECageType_LifeActorCollection> > {
};

struct CFactory<CLifeActorCollection<1024>,EFactoryType_LifeActorCollection,ECageType_LifeActorCollection> : CHamsterObject<CLifeActorCollection<1024>,hamster::EFactoryType,EFactoryType_LifeActorCollection,ILifeActorCollection,ECageType_LifeActorCollection> {
};

struct fixed_vector<hamster::CAutoPtr<ILifeActor,int>,1024,ri::fuz_container_failure_policy> {
private:
	a4 m_array[1024];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<ILifeActor,int>,1024,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<ILifeActor,int>& at();
	CAutoPtr<ILifeActor,int>& at();
	CAutoPtr<ILifeActor,int>& operator[]();
	CAutoPtr<ILifeActor,int>& operator[]();
	CAutoPtr<ILifeActor,int>* begin();
	CAutoPtr<ILifeActor,int>* begin();
	CAutoPtr<ILifeActor,int>* end();
	CAutoPtr<ILifeActor,int>* end();
	reverse_iterator<hamster::CAutoPtr<ILifeActor,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<ILifeActor,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<ILifeActor,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<ILifeActor,int> *> rend();
	CAutoPtr<ILifeActor,int>& front();
	CAutoPtr<ILifeActor,int>& front();
	CAutoPtr<ILifeActor,int>& back();
	CAutoPtr<ILifeActor,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,1024,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<ILifeActor,int>* erase();
	CAutoPtr<ILifeActor,int>* erase();
	void clear();
	CAutoPtr<ILifeActor,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<ILifeActor,int>* typed_array();
	CAutoPtr<ILifeActor,int>* typed_array();
	CAutoPtr<ILifeActor,int>* indexed_pointer();
	CAutoPtr<ILifeActor,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CLifeActorCollection<1024> : ILifeActorCollection {
private:
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,1024,ri::fuz_container_failure_policy> m_Collection;
	
public:
	CLifeActorCollection<1024>& operator=();
	CLifeActorCollection();
	CLifeActorCollection();
	/* vtable[1] */ virtual CLifeActorCollection(CLifeActorCollection<1024>*, int, void);
	/* vtable[2] */ virtual uint32 GetCount();
	/* vtable[3] */ virtual void Remove(CAutoPtr<ILifeActor,int> actor);
	/* vtable[4] */ virtual void Remove();
	/* vtable[5] */ virtual void AddActor(CAutoPtr<ILifeActor,int> actor);
	/* vtable[6] */ virtual ILifeActor* GetActor(uint32 index);
	/* vtable[7] */ virtual ILifeActor* GetActor();
	/* vtable[8] */ virtual ILifeActor* GetActorByUID(uint64 index);
};

CFactory<CLifeActorCollection<1024>,EFactoryType_LifeActorCollection,ECageType_LifeActorCollection> actor_collection;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type CLifeActorCollection<1024> virtual table[10] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActorCollection<1024>::~CLifeActorCollection,
		/* .__delta2 = */ 17072
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActorCollection<1024>::GetCount,
		/* .__delta2 = */ 17416
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActorCollection<1024>::Remove,
		/* .__delta2 = */ 17424
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActorCollection<1024>::Remove,
		/* .__delta2 = */ 17496
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActorCollection<1024>::AddActor,
		/* .__delta2 = */ 17600
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActorCollection<1024>::GetActor,
		/* .__delta2 = */ 17640
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActorCollection<1024>::GetActor,
		/* .__delta2 = */ 17680
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActorCollection<1024>::GetActorByUID,
		/* .__delta2 = */ 17720
	},
	/* [9] = */ {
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

creator_function_return_type hamster::CCagedObjectCreator<CLifeActorCollection<1024>, ILifeActorCollection, 28>::Create() {}

void CLifeActorCollection<1024>::~CLifeActorCollection(int __in_chrg) {
	int size;
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,1024,ri::fuz_container_failure_policy> *this;
	size_t index;
	int i;
	ILifeActor *pPointer;
	ECageType eCage;
	ECageType eCage;
	ILifeActor *ptr;
	size_t size;
	ILifeActorCollection *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

uint32 CLifeActorCollection<1024>::GetCount() {}

void CLifeActorCollection<1024>::Remove(uint32 index) {
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,1024,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	size_t index;
}

void CLifeActorCollection<1024>::Remove(CAutoPtr<ILifeActor,int> actor) {
	size_t index;
	size_t index;
	size_t index;
}

void CLifeActorCollection<1024>::AddActor(CAutoPtr<ILifeActor,int> actor) {
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,1024,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,1024,ri::fuz_container_failure_policy> *this;
}

ILifeActor* CLifeActorCollection<1024>::GetActor(uint32 index) {
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,1024,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
}

ILifeActor* CLifeActorCollection<1024>::GetActor(uint32 index) {
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,1024,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
}

ILifeActor* CLifeActorCollection<1024>::GetActorByUID(uint64 index) {
	CAutoPtr<ILifeActor,int> *it;
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,1024,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,1024,ri::fuz_container_failure_policy> *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_ActorCollection.cppapaaaa() {}
