// STATUS: NOT STARTED

#include "CGenericStringManager.h"

enum EGenericTextID {
	EGenericTextID_MU = 0,
	EGenericTextID_Network = 1,
	EGenericTextID_VehicleNames = 2,
	NUM_GENERIC_TEXT_IDS = 3
};

struct SHamsterObject_OnHeap<CGenericStringManager,hamster::ESingletonType,ESingletonType_GenericStringManager,CGenericStringManager> {
	SHamsterObject_OnHeap<CGenericStringManager,hamster::ESingletonType,ESingletonType_GenericStringManager,CGenericStringManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CGenericStringManager,hamster::ESingletonType,ESingletonType_GenericStringManager,CGenericStringManager>,hamster::SHamsterObject_InCage<CGenericStringManager,hamster::ESingletonType,ESingletonType_GenericStringManager,CGenericStringManager,ECageType_End> > : SHamsterObject_OnHeap<CGenericStringManager,hamster::ESingletonType,ESingletonType_GenericStringManager,CGenericStringManager> {
};

struct CHamsterObject<CGenericStringManager,hamster::ESingletonType,ESingletonType_GenericStringManager,CGenericStringManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CGenericStringManager,hamster::ESingletonType,ESingletonType_GenericStringManager,CGenericStringManager>,hamster::SHamsterObject_InCage<CGenericStringManager,hamster::ESingletonType,ESingletonType_GenericStringManager,CGenericStringManager,ECageType_End> > {
};

struct CSingleton<CGenericStringManager,ESingletonType_GenericStringManager,ECageType_End> : CHamsterObject<CGenericStringManager,hamster::ESingletonType,ESingletonType_GenericStringManager,CGenericStringManager,ECageType_End> {
};

CSingleton<CGenericStringManager,ESingletonType_GenericStringManager,ECageType_End> singleton_GenericStringManager;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CGenericStringManager::ChangeLanguage() {
	ELanguage &__x;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

CGenericStringManager* CGenericStringManager::CGenericStringManager() {
	uint i;
}

void CGenericStringManager::~CGenericStringManager(int __in_chrg) {
	uint i;
}

void CGenericStringManager::LoadText(EGenericTextID eID, char *szFilename) {}

void CGenericStringManager::UnloadText(EGenericTextID eID) {}

RI_HTEXT CGenericStringManager::GetHandle(EGenericTextID eID) {}

UTF16* CGenericStringManager::GetString(EGenericTextID eID, int index) {}

creator_function_return_type hamster::CHamsterObjectCreator<CGenericStringManager, CGenericStringManager>::Create() {
	uint i;
}

void _GLOBAL_$I$z__Projects_Driver4_Frontend_CGenericStringManager.cppJMaaaa() {}
