// STATUS: NOT STARTED

#include "LifeSystemSpoolCentre.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb9604;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct SHamsterObject_OnHeap<CLifeSystemSpoolCentre,hamster::ESingletonType,ESingletonType_LifeSystemSpoolCentre,CLifeSystemSpoolCentre> {
	SHamsterObject_OnHeap<CLifeSystemSpoolCentre,hamster::ESingletonType,ESingletonType_LifeSystemSpoolCentre,CLifeSystemSpoolCentre>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CLifeSystemSpoolCentre,hamster::ESingletonType,ESingletonType_LifeSystemSpoolCentre,CLifeSystemSpoolCentre>,hamster::SHamsterObject_InCage<CLifeSystemSpoolCentre,hamster::ESingletonType,ESingletonType_LifeSystemSpoolCentre,CLifeSystemSpoolCentre,ECageType_End> > : SHamsterObject_OnHeap<CLifeSystemSpoolCentre,hamster::ESingletonType,ESingletonType_LifeSystemSpoolCentre,CLifeSystemSpoolCentre> {
};

struct CHamsterObject<CLifeSystemSpoolCentre,hamster::ESingletonType,ESingletonType_LifeSystemSpoolCentre,CLifeSystemSpoolCentre,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CLifeSystemSpoolCentre,hamster::ESingletonType,ESingletonType_LifeSystemSpoolCentre,CLifeSystemSpoolCentre>,hamster::SHamsterObject_InCage<CLifeSystemSpoolCentre,hamster::ESingletonType,ESingletonType_LifeSystemSpoolCentre,CLifeSystemSpoolCentre,ECageType_End> > {
};

struct CSingleton<CLifeSystemSpoolCentre,ESingletonType_LifeSystemSpoolCentre,ECageType_End> : CHamsterObject<CLifeSystemSpoolCentre,hamster::ESingletonType,ESingletonType_LifeSystemSpoolCentre,CLifeSystemSpoolCentre,ECageType_End> {
};

CSingleton<CLifeSystemSpoolCentre,ESingletonType_LifeSystemSpoolCentre,ECageType_End> singleton_missionSpoolCentre;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

MAv2 LifeSystem::XZ(MAv4ref v4Position) {
	MAreal result;
	MAreal result;
	MAv2 *this;
	MAv2 result;
}

CLifeSystemSpoolCentre* CLifeSystemSpoolCentre::CLifeSystemSpoolCentre() {}

void CLifeSystemSpoolCentre::~CLifeSystemSpoolCentre(int __in_chrg) {
	SpoolCentre *piObject;
}

CLifeSystemSpoolCentre* CLifeSystemSpoolCentre::Initialise() {
	creator_function_return_type p;
}

void CLifeSystemSpoolCentre::SetInitialSpoolCentre(MAv4ref pos) {
	MAreal result;
	MAreal result;
	MAv2 result;
}

void CLifeSystemSpoolCentre::SetPlayerSpoolCentre(IGetPosition *piGetPosition) {
	MAreal result;
	MAreal result;
	MAv2 result;
}

void CLifeSystemSpoolCentre::Reset() {}

void CLifeSystemSpoolCentre::Step() {
	MAv2 v2Position;
	MAreal result;
	MAreal result;
	MAv2 result;
}

void CLifeSystemSpoolCentre::SetSpoolCentre(float x, float z) {
	MAv2 result;
}

creator_function_return_type hamster::CHamsterObjectCreator<CLifeSystemSpoolCentre, CLifeSystemSpoolCentre>::Create() {}

void void hamster::SHamsterDelete::operator()<SpoolCentre>(SpoolCentre *pPointer) {
	ECageType eCage;
	SpoolCentre *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Driver4_Life_LifeSystemSpoolCentre.cppBLaaaa() {}
