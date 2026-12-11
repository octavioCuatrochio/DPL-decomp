// STATUS: NOT STARTED

#include "ScriptCounterCollection.h"

struct InternalScriptCounterListHeader {
	int count;
};

struct raw_data<InternalScriptCounterListHeader,InternalScriptCounter,ri::fuz_container_failure_policy> {
private:
	header_and_data_type *m_buffer;
	size_t m_capacity;
	
public:
	raw_data<InternalScriptCounterListHeader,InternalScriptCounter,ri::fuz_container_failure_policy>& operator=();
	raw_data();
	raw_data();
	raw_data();
	InternalScriptCounterListHeader& header();
	InternalScriptCounterListHeader& header();
	InternalScriptCounterListHeader& operator*();
	InternalScriptCounterListHeader& operator*();
	InternalScriptCounterListHeader* operator->();
	InternalScriptCounterListHeader* operator->();
	void* buffer();
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	unsigned int size_in_bytes();
	InternalScriptCounter& at();
	InternalScriptCounter& at();
	InternalScriptCounter& operator[]();
	InternalScriptCounter& operator[]();
	InternalScriptCounter* begin();
	InternalScriptCounter* begin();
	InternalScriptCounter* end();
	InternalScriptCounter* end();
	reverse_iterator<InternalScriptCounter *> rbegin();
	reverse_iterator<const InternalScriptCounter *> rbegin();
	reverse_iterator<InternalScriptCounter *> rend();
	reverse_iterator<const InternalScriptCounter *> rend();
	InternalScriptCounter& front();
	InternalScriptCounter& front();
	InternalScriptCounter& back();
	InternalScriptCounter& back();
	void push_back();
	void pop_back();
	InternalScriptCounter* erase();
	InternalScriptCounter* erase();
	void clear();
	InternalScriptCounter* insert();
	void resize();
	void resize();
	void reserve();
	void swap();
private:
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	static void validate_container_length(/* parameters unknown */);
	void set_size();
};

struct SHamsterObject_OnHeap<CScriptCounterCollection,hamster::EFactoryType,EFactoryType_ScriptCounterCollection,CScriptCounterCollection> {
	SHamsterObject_OnHeap<CScriptCounterCollection,hamster::EFactoryType,EFactoryType_ScriptCounterCollection,CScriptCounterCollection>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CScriptCounterCollection,hamster::EFactoryType,EFactoryType_ScriptCounterCollection,CScriptCounterCollection>,hamster::SHamsterObject_InCage<CScriptCounterCollection,hamster::EFactoryType,EFactoryType_ScriptCounterCollection,CScriptCounterCollection,ECageType_End> > : SHamsterObject_OnHeap<CScriptCounterCollection,hamster::EFactoryType,EFactoryType_ScriptCounterCollection,CScriptCounterCollection> {
};

struct CHamsterObject<CScriptCounterCollection,hamster::EFactoryType,EFactoryType_ScriptCounterCollection,CScriptCounterCollection,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CScriptCounterCollection,hamster::EFactoryType,EFactoryType_ScriptCounterCollection,CScriptCounterCollection>,hamster::SHamsterObject_InCage<CScriptCounterCollection,hamster::EFactoryType,EFactoryType_ScriptCounterCollection,CScriptCounterCollection,ECageType_End> > {
};

struct CFactory<CScriptCounterCollection,EFactoryType_ScriptCounterCollection,ECageType_End> : CHamsterObject<CScriptCounterCollection,hamster::EFactoryType,EFactoryType_ScriptCounterCollection,CScriptCounterCollection,ECageType_End> {
};

// warning: multiple differing types with the same name (type name not equal)
struct header_and_data_type {
	InternalScriptCounterListHeader header;
	InternalScriptCounter data[1];
};

CFactory<CScriptCounterCollection,EFactoryType_ScriptCounterCollection,ECageType_End> factory_scriptCounterCollection;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CScriptCounterCollection::Reset() {
	raw_data<InternalScriptCounterListHeader,InternalScriptCounter,ri::fuz_container_failure_policy> list;
	unsigned int num_bytes;
	InternalScriptCounter *iterator;
	InternalScriptCounterListHeader &header;
}

ScriptedCounter CScriptCounterCollection::GetCounter(size_t index) {
	raw_data<InternalScriptCounterListHeader,InternalScriptCounter,ri::fuz_container_failure_policy> list;
	void *buffer;
	unsigned int num_bytes;
	size_t index;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

CScriptCounterCollection* CScriptCounterCollection::CScriptCounterCollection() {}

void CScriptCounterCollection::~CScriptCounterCollection(int __in_chrg) {}

void CScriptCounterCollection::Initialise(void *pData, size_t length) {}

void CScriptCounterCollection::Release() {}

size_t CScriptCounterCollection::GetNumCounters() {
	unsigned int num_bytes;
}

creator_function_return_type hamster::CHamsterObjectCreator<CScriptCounterCollection, CScriptCounterCollection>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_ScriptCounterCollection.cppSDaaaa() {}
