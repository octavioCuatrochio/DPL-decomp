// STATUS: NOT STARTED

#include "ActorFactory.h"

struct SActorDefinitionsHeader {
	int count;
};

struct ActorEntry {
	uint8 type;
	uint8 pad;
	uint16 nameIndex;
	uint32 objectIndex;
	int objectKey[2];
};

struct raw_data<MissionEditor::SActorDefinitionsHeader,CLifeActorFactory::ActorEntry,ri::fuz_container_failure_policy> {
private:
	header_and_data_type *m_buffer;
	size_t m_capacity;
	
public:
	raw_data<MissionEditor::SActorDefinitionsHeader,CLifeActorFactory::ActorEntry,ri::fuz_container_failure_policy>& operator=();
	raw_data();
	raw_data();
	raw_data();
	SActorDefinitionsHeader& header();
	SActorDefinitionsHeader& header();
	SActorDefinitionsHeader& operator*();
	SActorDefinitionsHeader& operator*();
	SActorDefinitionsHeader* operator->();
	SActorDefinitionsHeader* operator->();
	void* buffer();
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	unsigned int size_in_bytes();
	ActorEntry& at();
	ActorEntry& at();
	ActorEntry& operator[]();
	ActorEntry& operator[]();
	ActorEntry* begin();
	ActorEntry* begin();
	ActorEntry* end();
	ActorEntry* end();
	reverse_iterator<CLifeActorFactory::ActorEntry *> rbegin();
	reverse_iterator<const CLifeActorFactory::ActorEntry *> rbegin();
	reverse_iterator<CLifeActorFactory::ActorEntry *> rend();
	reverse_iterator<const CLifeActorFactory::ActorEntry *> rend();
	ActorEntry& front();
	ActorEntry& front();
	ActorEntry& back();
	ActorEntry& back();
	void push_back();
	void pop_back();
	ActorEntry* erase();
	ActorEntry* erase();
	void clear();
	ActorEntry* insert();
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

struct SHamsterObject_OnHeap<CLifeActorFactory,hamster::EFactoryType,EFactoryType_LifeActorFactory,CLifeActorFactory> {
	SHamsterObject_OnHeap<CLifeActorFactory,hamster::EFactoryType,EFactoryType_LifeActorFactory,CLifeActorFactory>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CLifeActorFactory,hamster::EFactoryType,EFactoryType_LifeActorFactory,CLifeActorFactory>,hamster::SHamsterObject_InCage<CLifeActorFactory,hamster::EFactoryType,EFactoryType_LifeActorFactory,CLifeActorFactory,ECageType_End> > : SHamsterObject_OnHeap<CLifeActorFactory,hamster::EFactoryType,EFactoryType_LifeActorFactory,CLifeActorFactory> {
};

struct CHamsterObject<CLifeActorFactory,hamster::EFactoryType,EFactoryType_LifeActorFactory,CLifeActorFactory,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CLifeActorFactory,hamster::EFactoryType,EFactoryType_LifeActorFactory,CLifeActorFactory>,hamster::SHamsterObject_InCage<CLifeActorFactory,hamster::EFactoryType,EFactoryType_LifeActorFactory,CLifeActorFactory,ECageType_End> > {
};

struct CFactory<CLifeActorFactory,EFactoryType_LifeActorFactory,ECageType_End> : CHamsterObject<CLifeActorFactory,hamster::EFactoryType,EFactoryType_LifeActorFactory,CLifeActorFactory,ECageType_End> {
};

// warning: multiple differing types with the same name (size not equal)
struct header_and_data_type {
	SActorDefinitionsHeader header;
	ActorEntry data[1];
};

CFactory<CLifeActorFactory,EFactoryType_LifeActorFactory,ECageType_End> factory_lifeActorFactory;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CLifeActorFactory::CreateActors() {
	raw_data<MissionEditor::SActorDefinitionsHeader,CLifeActorFactory::ActorEntry,ri::fuz_container_failure_policy> collection;
	creator_function_return_type p;
	void *buffer;
	unsigned int num_bytes;
	ActorEntry *iterator;
	SActorDefinitionsHeader &header;
}

void CLifeActorFactory::InitialiseActors(CLifePropertyStream *pPropertyStream, SLifeDataObjects *pDataObjects) {
	raw_data<MissionEditor::SActorDefinitionsHeader,CLifeActorFactory::ActorEntry,ri::fuz_container_failure_policy> collection;
	LifeActorIterator iterator;
	void *buffer;
	unsigned int num_bytes;
	uint64 uidHigh;
	uint64 uid;
	CLifePropertyStream *pToCopy;
	CLifePropertyStream *from;
	CLifePropertyStream *p;
	CLifePropertyStream *from;
}

EFactoryType CLifeActorFactory::GetActorFactoryType(uint8 nId) {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

CLifeActorFactory* CLifeActorFactory::CLifeActorFactory() {}

void CLifeActorFactory::~CLifeActorFactory(int __in_chrg) {}

void CLifeActorFactory::Initialise(void *pData, size_t length) {}

void CLifeActorFactory::Release() {
	ILifeActorCollection *piObject;
}

void CLifeActorFactory::DeleteActors() {
	ILifeActorCollection *piObject;
}

void CLifeActorFactory::CreateActor(ActorEntry &entry) {
	EFactoryType type;
	EFactoryType eFactoryType;
	creator_function_return_type p;
}

CAutoPtr<ILifeActor,int> CLifeActorFactory::GetActor(uint32 index) {}

CAutoPtr<const ILifeActor,int> CLifeActorFactory::GetActor(uint32 index) {}

CAutoPtr<ILifeActor,int> CLifeActorFactory::GetActorByUID(uint64 index) {}

creator_function_return_type hamster::CHamsterObjectCreator<CLifeActorFactory, CLifeActorFactory>::Create() {}

void void hamster::SHamsterDelete::operator()<ILifeActorCollection>(ILifeActorCollection *pPointer) {
	ECageType eCage;
	ILifeActorCollection *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_ActorFactory.cppeKaaaa() {}
