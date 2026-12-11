// STATUS: NOT STARTED

#include "ActorSets.h"

// warning: multiple differing types with the same name (name not equal)
struct Header {
	uint32 count;
};

struct SHamsterObject_OnHeap<CActorSets,hamster::EFactoryType,EFactoryType_ActorSets,CActorSets> {
	SHamsterObject_OnHeap<CActorSets,hamster::EFactoryType,EFactoryType_ActorSets,CActorSets>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CActorSets,hamster::EFactoryType,EFactoryType_ActorSets,CActorSets>,hamster::SHamsterObject_InCage<CActorSets,hamster::EFactoryType,EFactoryType_ActorSets,CActorSets,ECageType_End> > : SHamsterObject_OnHeap<CActorSets,hamster::EFactoryType,EFactoryType_ActorSets,CActorSets> {
};

struct CHamsterObject<CActorSets,hamster::EFactoryType,EFactoryType_ActorSets,CActorSets,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CActorSets,hamster::EFactoryType,EFactoryType_ActorSets,CActorSets>,hamster::SHamsterObject_InCage<CActorSets,hamster::EFactoryType,EFactoryType_ActorSets,CActorSets,ECageType_End> > {
};

struct CFactory<CActorSets,EFactoryType_ActorSets,ECageType_End> : CHamsterObject<CActorSets,hamster::EFactoryType,EFactoryType_ActorSets,CActorSets,ECageType_End> {
};

struct const_raw_data<actorSets::Header,actorSets::CollectionHeader,ri::fuz_container_failure_policy> {
private:
	header_and_data_type *m_buffer;
	size_t m_capacity;
	
public:
	const_raw_data<actorSets::Header,actorSets::CollectionHeader,ri::fuz_container_failure_policy>& operator=();
	const_raw_data();
	const_raw_data();
	Header& header();
	Header& operator*();
	Header* operator->();
	void* buffer();
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	unsigned int size_in_bytes();
	CollectionHeader& at();
	CollectionHeader& operator[]();
	CollectionHeader* begin();
	CollectionHeader* end();
	reverse_iterator<const actorSets::CollectionHeader *> rbegin();
	reverse_iterator<const actorSets::CollectionHeader *> rend();
	CollectionHeader& front();
	CollectionHeader& back();
	void swap();
private:
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_length(/* parameters unknown */);
};

// warning: multiple differing types with the same name (type name not equal)
struct header_and_data_type {
	Header header;
	CollectionHeader data[1];
};

CFactory<CActorSets,EFactoryType_ActorSets,ECageType_End> factory_actorSets;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

bool CActorSets::GetCollection(int index, CActorSetCollection &set) {
	const_raw_data<actorSets::Header,actorSets::CollectionHeader,ri::fuz_container_failure_policy> internal;
	void *buffer;
	unsigned int num_bytes;
	CollectionHeader *pCurrent;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

CActorSets* CActorSets::CActorSets() {}

void CActorSets::~CActorSets(int __in_chrg) {}

void CActorSets::Initialise(void *pData, size_t length) {}

void CActorSets::Release() {}

void CActorSets::SetActorFactory(CAutoPtr<CLifeActorFactory,int> pFactory) {}

creator_function_return_type hamster::CHamsterObjectCreator<CActorSets, CActorSets>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_ActorSets_ActorSets.cpp2Kaaaa() {}
