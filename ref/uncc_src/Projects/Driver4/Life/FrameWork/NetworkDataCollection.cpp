// STATUS: NOT STARTED

#include "NetworkDataCollection.h"

struct SHamsterObject_OnHeap<CNetworkDataCollection,hamster::EFactoryType,EFactoryType_NetworkDataCollection,CNetworkDataCollection> {
	SHamsterObject_OnHeap<CNetworkDataCollection,hamster::EFactoryType,EFactoryType_NetworkDataCollection,CNetworkDataCollection>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CNetworkDataCollection,hamster::EFactoryType,EFactoryType_NetworkDataCollection,CNetworkDataCollection>,hamster::SHamsterObject_InCage<CNetworkDataCollection,hamster::EFactoryType,EFactoryType_NetworkDataCollection,CNetworkDataCollection,ECageType_End> > : SHamsterObject_OnHeap<CNetworkDataCollection,hamster::EFactoryType,EFactoryType_NetworkDataCollection,CNetworkDataCollection> {
};

struct CHamsterObject<CNetworkDataCollection,hamster::EFactoryType,EFactoryType_NetworkDataCollection,CNetworkDataCollection,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CNetworkDataCollection,hamster::EFactoryType,EFactoryType_NetworkDataCollection,CNetworkDataCollection>,hamster::SHamsterObject_InCage<CNetworkDataCollection,hamster::EFactoryType,EFactoryType_NetworkDataCollection,CNetworkDataCollection,ECageType_End> > {
};

struct CFactory<CNetworkDataCollection,EFactoryType_NetworkDataCollection,ECageType_End> : CHamsterObject<CNetworkDataCollection,hamster::EFactoryType,EFactoryType_NetworkDataCollection,CNetworkDataCollection,ECageType_End> {
};

CFactory<CNetworkDataCollection,EFactoryType_NetworkDataCollection,ECageType_End> factory_networkDataCollection;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

CNetworkDataCollection* CNetworkDataCollection::CNetworkDataCollection() {}

void CNetworkDataCollection::~CNetworkDataCollection(int __in_chrg) {}

void CNetworkDataCollection::Initialise(void *pData, size_t length) {}

size_t CNetworkDataCollection::GetNumVars() {}

void CNetworkDataCollection::Reset() {}

short int CNetworkDataCollection::GetVarStringIndex(size_t index) {}

creator_function_return_type hamster::CHamsterObjectCreator<CNetworkDataCollection, CNetworkDataCollection>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_NetworkDataCollection.cppCIaaaa() {}
