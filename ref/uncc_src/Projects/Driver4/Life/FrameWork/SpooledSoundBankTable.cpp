// STATUS: NOT STARTED

#include "SpooledSoundBankTable.h"

struct SHamsterObject_OnHeap<CLifeSpooledSoundBankTable,hamster::EFactoryType,EFactoryType_LifeSpooledSoundBankTable,CLifeSpooledSoundBankTable> {
	SHamsterObject_OnHeap<CLifeSpooledSoundBankTable,hamster::EFactoryType,EFactoryType_LifeSpooledSoundBankTable,CLifeSpooledSoundBankTable>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CLifeSpooledSoundBankTable,hamster::EFactoryType,EFactoryType_LifeSpooledSoundBankTable,CLifeSpooledSoundBankTable>,hamster::SHamsterObject_InCage<CLifeSpooledSoundBankTable,hamster::EFactoryType,EFactoryType_LifeSpooledSoundBankTable,CLifeSpooledSoundBankTable,ECageType_End> > : SHamsterObject_OnHeap<CLifeSpooledSoundBankTable,hamster::EFactoryType,EFactoryType_LifeSpooledSoundBankTable,CLifeSpooledSoundBankTable> {
};

struct CHamsterObject<CLifeSpooledSoundBankTable,hamster::EFactoryType,EFactoryType_LifeSpooledSoundBankTable,CLifeSpooledSoundBankTable,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CLifeSpooledSoundBankTable,hamster::EFactoryType,EFactoryType_LifeSpooledSoundBankTable,CLifeSpooledSoundBankTable>,hamster::SHamsterObject_InCage<CLifeSpooledSoundBankTable,hamster::EFactoryType,EFactoryType_LifeSpooledSoundBankTable,CLifeSpooledSoundBankTable,ECageType_End> > {
};

struct CFactory<CLifeSpooledSoundBankTable,EFactoryType_LifeSpooledSoundBankTable,ECageType_End> : CHamsterObject<CLifeSpooledSoundBankTable,hamster::EFactoryType,EFactoryType_LifeSpooledSoundBankTable,CLifeSpooledSoundBankTable,ECageType_End> {
};

CFactory<CLifeSpooledSoundBankTable,EFactoryType_LifeSpooledSoundBankTable,ECageType_End> factory_lifeSpooledSoundBankTable;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

CLifeSpooledSoundBankTable* CLifeSpooledSoundBankTable::CLifeSpooledSoundBankTable() {
	MAv2 *this;
}

void CLifeSpooledSoundBankTable::~CLifeSpooledSoundBankTable(int __in_chrg) {}

void CLifeSpooledSoundBankTable::Initialise(void *pData) {
	int32 count;
}

void CLifeSpooledSoundBankTable::Release() {}

void CLifeSpooledSoundBankTable::RequestData(uint16 missionId) {}

bool CLifeSpooledSoundBankTable::AreYouDoneYet() {}

creator_function_return_type hamster::CHamsterObjectCreator<CLifeSpooledSoundBankTable, CLifeSpooledSoundBankTable>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_SpooledSoundBankTable.cpp0Gaaaa() {}
