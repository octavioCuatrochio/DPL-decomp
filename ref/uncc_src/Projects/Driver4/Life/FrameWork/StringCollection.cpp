// STATUS: NOT STARTED

#include "StringCollection.h"

struct const_raw_data<CStringCollection::StringCollectionHeader,const char *,ri::fuz_container_failure_policy> {
private:
	header_and_data_type *m_buffer;
	size_t m_capacity;
	
public:
	const_raw_data<CStringCollection::StringCollectionHeader,const char *,ri::fuz_container_failure_policy>& operator=();
	const_raw_data();
	const_raw_data();
	StringCollectionHeader& header();
	StringCollectionHeader& operator*();
	StringCollectionHeader* operator->();
	void* buffer();
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	unsigned int size_in_bytes();
	char*& at();
	char*& operator[]();
	char** begin();
	char** end();
	reverse_iterator<const char *const *> rbegin();
	reverse_iterator<const char *const *> rend();
	char*& front();
	char*& back();
	void swap();
private:
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_length(/* parameters unknown */);
};

struct SHamsterObject_OnHeap<CStringCollection,hamster::EFactoryType,EFactoryType_LifeStringCollection,CStringCollection> {
	SHamsterObject_OnHeap<CStringCollection,hamster::EFactoryType,EFactoryType_LifeStringCollection,CStringCollection>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CStringCollection,hamster::EFactoryType,EFactoryType_LifeStringCollection,CStringCollection>,hamster::SHamsterObject_InCage<CStringCollection,hamster::EFactoryType,EFactoryType_LifeStringCollection,CStringCollection,ECageType_End> > : SHamsterObject_OnHeap<CStringCollection,hamster::EFactoryType,EFactoryType_LifeStringCollection,CStringCollection> {
};

struct CHamsterObject<CStringCollection,hamster::EFactoryType,EFactoryType_LifeStringCollection,CStringCollection,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CStringCollection,hamster::EFactoryType,EFactoryType_LifeStringCollection,CStringCollection>,hamster::SHamsterObject_InCage<CStringCollection,hamster::EFactoryType,EFactoryType_LifeStringCollection,CStringCollection,ECageType_End> > {
};

struct CFactory<CStringCollection,EFactoryType_LifeStringCollection,ECageType_End> : CHamsterObject<CStringCollection,hamster::EFactoryType,EFactoryType_LifeStringCollection,CStringCollection,ECageType_End> {
};

// warning: multiple differing types with the same name (type name not equal)
struct header_and_data_type {
	StringCollectionHeader header;
	unsigned int data[1];
};

// warning: multiple differing types with the same name (type name not equal)
struct header_and_data_type {
	StringCollectionHeader header;
	char *data[1];
};

CFactory<CStringCollection,EFactoryType_LifeStringCollection,ECageType_End> factory_lifeStringCollection;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

int CStringCollection::GetStringIndex(char *pszString) {
	const_raw_data<CStringCollection::StringCollectionHeader,const char *,ri::fuz_container_failure_policy> collection;
	int index;
	void *buffer;
	unsigned int num_bytes;
	char **iterator;
	StringCollectionHeader &header;
	size_t index;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

CStringCollection* CStringCollection::CStringCollection() {}

void CStringCollection::~CStringCollection(int __in_chrg) {}

void CStringCollection::Initialise(void *pData, size_t length) {
	raw_data<CStringCollection::StringCollectionHeader,unsigned int,ri::fuz_container_failure_policy> reloc;
	void *buffer;
	uint32 *iterator;
	StringCollectionHeader &header;
}

void CStringCollection::Release() {}

size_t CStringCollection::GetCount() {
	unsigned int num_bytes;
}

char* CStringCollection::GetString(size_t index) {
	const_raw_data<CStringCollection::StringCollectionHeader,const char *,ri::fuz_container_failure_policy> collection;
	void *buffer;
	unsigned int num_bytes;
	size_t index;
}

creator_function_return_type hamster::CHamsterObjectCreator<CStringCollection, CStringCollection>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_StringCollection.cppWBaaaa() {}
