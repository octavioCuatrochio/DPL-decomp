// STATUS: NOT STARTED

#include "WireCollectionManager.h"

struct WireChunkHeader {
	uint32 count;
};

struct SHamsterObject_OnHeap<CWireCollectionManager,hamster::EFactoryType,EFactoryType_LifeWireCollectionManager,CWireCollectionManager> {
	SHamsterObject_OnHeap<CWireCollectionManager,hamster::EFactoryType,EFactoryType_LifeWireCollectionManager,CWireCollectionManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CWireCollectionManager,hamster::EFactoryType,EFactoryType_LifeWireCollectionManager,CWireCollectionManager>,hamster::SHamsterObject_InCage<CWireCollectionManager,hamster::EFactoryType,EFactoryType_LifeWireCollectionManager,CWireCollectionManager,ECageType_End> > : SHamsterObject_OnHeap<CWireCollectionManager,hamster::EFactoryType,EFactoryType_LifeWireCollectionManager,CWireCollectionManager> {
};

struct CHamsterObject<CWireCollectionManager,hamster::EFactoryType,EFactoryType_LifeWireCollectionManager,CWireCollectionManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CWireCollectionManager,hamster::EFactoryType,EFactoryType_LifeWireCollectionManager,CWireCollectionManager>,hamster::SHamsterObject_InCage<CWireCollectionManager,hamster::EFactoryType,EFactoryType_LifeWireCollectionManager,CWireCollectionManager,ECageType_End> > {
};

struct CFactory<CWireCollectionManager,EFactoryType_LifeWireCollectionManager,ECageType_End> : CHamsterObject<CWireCollectionManager,hamster::EFactoryType,EFactoryType_LifeWireCollectionManager,CWireCollectionManager,ECageType_End> {
};

struct const_raw_data<WireInternals::WireChunkHeader,WireInternals::WireCollectionHeader,ri::fuz_container_failure_policy> {
private:
	header_and_data_type *m_buffer;
	size_t m_capacity;
	
public:
	const_raw_data<WireInternals::WireChunkHeader,WireInternals::WireCollectionHeader,ri::fuz_container_failure_policy>& operator=();
	const_raw_data();
	const_raw_data();
	WireChunkHeader& header();
	WireChunkHeader& operator*();
	WireChunkHeader* operator->();
	void* buffer();
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	unsigned int size_in_bytes();
	WireCollectionHeader& at();
	WireCollectionHeader& operator[]();
	WireCollectionHeader* begin();
	WireCollectionHeader* end();
	reverse_iterator<const WireInternals::WireCollectionHeader *> rbegin();
	reverse_iterator<const WireInternals::WireCollectionHeader *> rend();
	WireCollectionHeader& front();
	WireCollectionHeader& back();
	void swap();
private:
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_length(/* parameters unknown */);
};

// warning: multiple differing types with the same name (type name not equal)
struct header_and_data_type {
	WireChunkHeader header;
	WireCollectionHeader data[1];
};

CFactory<CWireCollectionManager,EFactoryType_LifeWireCollectionManager,ECageType_End> factory_wireCollectionManager;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

bool CWireCollectionManager::GetCollection(int ident, WireCollection &collection) {
	const_raw_data<WireInternals::WireChunkHeader,WireInternals::WireCollectionHeader,ri::fuz_container_failure_policy> internal;
	void *buffer;
	unsigned int num_bytes;
	WireCollectionHeader *pCurrent;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

CWireCollectionManager* CWireCollectionManager::CWireCollectionManager() {}

void CWireCollectionManager::~CWireCollectionManager(int __in_chrg) {}

void CWireCollectionManager::Initialise(void *pDataBlock, size_t length) {}

void CWireCollectionManager::Release() {}

void CWireCollectionManager::SetLifeEventData(CLifeNodeFactory *pNodeFactory) {}

size_t CWireCollectionManager::GetCount() {
	unsigned int num_bytes;
}

creator_function_return_type hamster::CHamsterObjectCreator<CWireCollectionManager, CWireCollectionManager>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_WireCollectionManager.cpp7Paaaa() {}
