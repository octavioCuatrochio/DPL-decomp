// STATUS: NOT STARTED

#include "NodeFactory.h"

struct SNodeDefinitionsHeader {
	int count;
};

struct NodeEntry {
	uint8 type;
	uint8 padding;
	uint16 nameIndex;
	int objectKey[2];
};

struct raw_data<MissionEditor::SNodeDefinitionsHeader,CLifeNodeFactory::NodeEntry,ri::fuz_container_failure_policy> {
private:
	header_and_data_type *m_buffer;
	size_t m_capacity;
	
public:
	raw_data<MissionEditor::SNodeDefinitionsHeader,CLifeNodeFactory::NodeEntry,ri::fuz_container_failure_policy>& operator=();
	raw_data();
	raw_data();
	raw_data();
	SNodeDefinitionsHeader& header();
	SNodeDefinitionsHeader& header();
	SNodeDefinitionsHeader& operator*();
	SNodeDefinitionsHeader& operator*();
	SNodeDefinitionsHeader* operator->();
	SNodeDefinitionsHeader* operator->();
	void* buffer();
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	unsigned int size_in_bytes();
	NodeEntry& at();
	NodeEntry& at();
	NodeEntry& operator[]();
	NodeEntry& operator[]();
	NodeEntry* begin();
	NodeEntry* begin();
	NodeEntry* end();
	NodeEntry* end();
	reverse_iterator<CLifeNodeFactory::NodeEntry *> rbegin();
	reverse_iterator<const CLifeNodeFactory::NodeEntry *> rbegin();
	reverse_iterator<CLifeNodeFactory::NodeEntry *> rend();
	reverse_iterator<const CLifeNodeFactory::NodeEntry *> rend();
	NodeEntry& front();
	NodeEntry& front();
	NodeEntry& back();
	NodeEntry& back();
	void push_back();
	void pop_back();
	NodeEntry* erase();
	NodeEntry* erase();
	void clear();
	NodeEntry* insert();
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

struct SHamsterObject_OnHeap<CLifeNodeFactory,hamster::EFactoryType,EFactoryType_LifeNodeFactory,CLifeNodeFactory> {
	SHamsterObject_OnHeap<CLifeNodeFactory,hamster::EFactoryType,EFactoryType_LifeNodeFactory,CLifeNodeFactory>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CLifeNodeFactory,hamster::EFactoryType,EFactoryType_LifeNodeFactory,CLifeNodeFactory>,hamster::SHamsterObject_InCage<CLifeNodeFactory,hamster::EFactoryType,EFactoryType_LifeNodeFactory,CLifeNodeFactory,ECageType_End> > : SHamsterObject_OnHeap<CLifeNodeFactory,hamster::EFactoryType,EFactoryType_LifeNodeFactory,CLifeNodeFactory> {
};

struct CHamsterObject<CLifeNodeFactory,hamster::EFactoryType,EFactoryType_LifeNodeFactory,CLifeNodeFactory,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CLifeNodeFactory,hamster::EFactoryType,EFactoryType_LifeNodeFactory,CLifeNodeFactory>,hamster::SHamsterObject_InCage<CLifeNodeFactory,hamster::EFactoryType,EFactoryType_LifeNodeFactory,CLifeNodeFactory,ECageType_End> > {
};

struct CFactory<CLifeNodeFactory,EFactoryType_LifeNodeFactory,ECageType_End> : CHamsterObject<CLifeNodeFactory,hamster::EFactoryType,EFactoryType_LifeNodeFactory,CLifeNodeFactory,ECageType_End> {
};

// warning: multiple differing types with the same name (size not equal)
struct header_and_data_type {
	SNodeDefinitionsHeader header;
	NodeEntry data[1];
};

CAutoPtr<ILifeNode,int> g_nodeBeingInitialised;
CFactory<CLifeNodeFactory,EFactoryType_LifeNodeFactory,ECageType_End> factory_missionNodeFactory;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CLifeNodeFactory::CreateNodes() {
	raw_data<MissionEditor::SNodeDefinitionsHeader,CLifeNodeFactory::NodeEntry,ri::fuz_container_failure_policy> collection;
	creator_function_return_type p;
	void *buffer;
	unsigned int num_bytes;
	NodeEntry *iterator;
	SNodeDefinitionsHeader &header;
}

void CLifeNodeFactory::InitialiseNodes(CLifePropertyStream *pPropertyStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent) {
	LifeNodeIterator iterator;
	raw_data<MissionEditor::SNodeDefinitionsHeader,CLifeNodeFactory::NodeEntry,ri::fuz_container_failure_policy> collection;
	void *buffer;
	unsigned int num_bytes;
	uint64 uidHigh;
	uint64 uid;
	CLifePropertyStream *pToCopy;
	CLifePropertyStream *from;
	CLifePropertyStream *p;
	CLifePropertyStream *from;
}

char* LifeSystem::GetNodeTypeAsString(uint8 nodeIdent) {}

void CLifeNodeFactory::CreateNode(NodeEntry &entry) {
	EFactoryType type;
	EFactoryType eFactoryType;
	creator_function_return_type p;
}

EFactoryType CLifeNodeFactory::GetNodeFactoryType(uint8 nodeIdent) {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

CLifeNodeFactory* CLifeNodeFactory::CLifeNodeFactory() {}

void CLifeNodeFactory::~CLifeNodeFactory(int __in_chrg) {}

void CLifeNodeFactory::Initialise(void *pData, size_t length) {}

void CLifeNodeFactory::Release() {
	ILifeNodeCollection *piObject;
}

void CLifeNodeFactory::DeleteNodes() {
	ILifeNodeCollection *piObject;
}

void CLifeNodeFactory::EnableNode(uint32 index) {}

ILifeNode* CLifeNodeFactory::GetNode(uint32 index) {}

creator_function_return_type hamster::CHamsterObjectCreator<CLifeNodeFactory, CLifeNodeFactory>::Create() {}

void void hamster::SHamsterDelete::operator()<ILifeNodeCollection>(ILifeNodeCollection *pPointer) {
	ECageType eCage;
	ILifeNodeCollection *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_NodeFactory.cppsNaaaa() {}
