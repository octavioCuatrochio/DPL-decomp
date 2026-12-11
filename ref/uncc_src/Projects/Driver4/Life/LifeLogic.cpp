// STATUS: NOT STARTED

#include "LifeLogic.h"

struct SHamsterObject_OnHeap<CLifeLogic,hamster::EFactoryType,EFactoryType_LifeLogic,CLifeLogic> {
	SHamsterObject_OnHeap<CLifeLogic,hamster::EFactoryType,EFactoryType_LifeLogic,CLifeLogic>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CLifeLogic,hamster::EFactoryType,EFactoryType_LifeLogic,CLifeLogic>,hamster::SHamsterObject_InCage<CLifeLogic,hamster::EFactoryType,EFactoryType_LifeLogic,CLifeLogic,ECageType_End> > : SHamsterObject_OnHeap<CLifeLogic,hamster::EFactoryType,EFactoryType_LifeLogic,CLifeLogic> {
};

struct CHamsterObject<CLifeLogic,hamster::EFactoryType,EFactoryType_LifeLogic,CLifeLogic,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CLifeLogic,hamster::EFactoryType,EFactoryType_LifeLogic,CLifeLogic>,hamster::SHamsterObject_InCage<CLifeLogic,hamster::EFactoryType,EFactoryType_LifeLogic,CLifeLogic,ECageType_End> > {
};

struct CFactory<CLifeLogic,EFactoryType_LifeLogic,ECageType_End> : CHamsterObject<CLifeLogic,hamster::EFactoryType,EFactoryType_LifeLogic,CLifeLogic,ECageType_End> {
};

CFactory<CLifeLogic,EFactoryType_LifeLogic,ECageType_End> factory_lifeLogic;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;
size_t boost::mpl::size_t<2>::value;

void CLifeLogic::Draw(CAutoPtr<IViewport_Draw,int> pViewport) {
	FontSpecs specs;
	uint128_t t2;
	uint128_t t1;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

CLifeLogic* CLifeLogic::CLifeLogic() {}

void CLifeLogic::~CLifeLogic(int __in_chrg) {}

void CLifeLogic::Reset() {}

void CLifeLogic::Update(CAutoPtr<CActiveNodeCollectionManager,int> pActiveNodeManager) {}

bool CLifeLogic::HasFailed() {}

bool CLifeLogic::HasSucceeded() {}

LocalisedString CLifeLogic::GetEndMessage() {}

void CLifeLogic::End(LocalisedString &message) {}

void CLifeLogic::End(kMissionResult result, LocalisedString &message) {}

void CLifeLogic::End(kMissionResult result, LocalisedString &message, float fDelay) {}

void CLifeLogic::SetTerminationReason(kMissionResult result) {}

CLifeLogic* CLifeLogic::Initialise(EMS_MissionID ID) {
	CLifeLogic *this;
}

void CLifeLogic::DisableActiveNodes(CAutoPtr<CActiveNodeCollectionManager,int> pActiveNodeManager) {}

void CLifeLogic::TerminateMission() {}

creator_function_return_type hamster::CHamsterObjectCreator<CLifeLogic, CLifeLogic>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_LifeLogic.cpp0naaaa() {}
