// STATUS: NOT STARTED

#include "SpoolableTextDataCoordinator.h"

struct CSpoolableTextDataCoordinator : IChunkDataCoordinator {
private:
	uint16_t m_lastEntryID;
	
public:
	CSpoolableTextDataCoordinator& operator=();
	CSpoolableTextDataCoordinator();
	CSpoolableTextDataCoordinator();
	/* vtable[1] */ virtual uint16_t NominateReleaseEntryID();
	/* vtable[2] */ virtual void CancelNominatedRelease();
	/* vtable[3] */ virtual void NowUnregisteringData();
	/* vtable[4] */ virtual void NowUnregisteringData();
	/* vtable[5] */ virtual void RegistrationCompleted(uint16_t entryID);
	/* vtable[6] */ virtual void SetEntityPriority();
	/* vtable[7] */ virtual void ResetPreferredCycle();
};

struct SHamsterObject_OnHeap<CSpoolableTextDataCoordinator,hamster::ESingletonType,ESingletonType_SpoolableTextDataCoordinator,IChunkDataCoordinator> {
	SHamsterObject_OnHeap<CSpoolableTextDataCoordinator,hamster::ESingletonType,ESingletonType_SpoolableTextDataCoordinator,IChunkDataCoordinator>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CSpoolableTextDataCoordinator,hamster::ESingletonType,ESingletonType_SpoolableTextDataCoordinator,IChunkDataCoordinator>,hamster::SHamsterObject_InCage<CSpoolableTextDataCoordinator,hamster::ESingletonType,ESingletonType_SpoolableTextDataCoordinator,IChunkDataCoordinator,ECageType_End> > : SHamsterObject_OnHeap<CSpoolableTextDataCoordinator,hamster::ESingletonType,ESingletonType_SpoolableTextDataCoordinator,IChunkDataCoordinator> {
};

struct CHamsterObject<CSpoolableTextDataCoordinator,hamster::ESingletonType,ESingletonType_SpoolableTextDataCoordinator,IChunkDataCoordinator,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CSpoolableTextDataCoordinator,hamster::ESingletonType,ESingletonType_SpoolableTextDataCoordinator,IChunkDataCoordinator>,hamster::SHamsterObject_InCage<CSpoolableTextDataCoordinator,hamster::ESingletonType,ESingletonType_SpoolableTextDataCoordinator,IChunkDataCoordinator,ECageType_End> > {
};

struct CSingleton<CSpoolableTextDataCoordinator,ESingletonType_SpoolableTextDataCoordinator,ECageType_End> : CHamsterObject<CSpoolableTextDataCoordinator,hamster::ESingletonType,ESingletonType_SpoolableTextDataCoordinator,IChunkDataCoordinator,ECageType_End> {
};

__vtbl_ptr_type CSpoolableTextDataCoordinator virtual table[9] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableTextDataCoordinator::NominateReleaseEntryID,
		/* .__delta2 = */ 23080
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableTextDataCoordinator::CancelNominatedRelease,
		/* .__delta2 = */ 23088
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableTextDataCoordinator::NowUnregisteringData,
		/* .__delta2 = */ 23096
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableTextDataCoordinator::NowUnregisteringData,
		/* .__delta2 = */ 23112
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableTextDataCoordinator::RegistrationCompleted,
		/* .__delta2 = */ 23128
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableTextDataCoordinator::SetEntityPriority,
		/* .__delta2 = */ 23136
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableTextDataCoordinator::ResetPreferredCycle,
		/* .__delta2 = */ 23144
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CSpoolableTextDataCoordinator,ESingletonType_SpoolableTextDataCoordinator,ECageType_End> singleton_SpoolableTextDataCoordinator;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

CSpoolableTextDataCoordinator* CSpoolableTextDataCoordinator::CSpoolableTextDataCoordinator() {
	IChunkDataCoordinator *this;
}

uint16_t CSpoolableTextDataCoordinator::NominateReleaseEntryID() {}

void CSpoolableTextDataCoordinator::CancelNominatedRelease() {}

void CSpoolableTextDataCoordinator::NowUnregisteringData(ESpoolPriority pendingLoadPriority) {}

void CSpoolableTextDataCoordinator::NowUnregisteringData() {}

void CSpoolableTextDataCoordinator::RegistrationCompleted(uint16_t entryID) {}

void CSpoolableTextDataCoordinator::SetEntityPriority() {}

void CSpoolableTextDataCoordinator::ResetPreferredCycle() {}

creator_function_return_type hamster::CHamsterObjectCreator<CSpoolableTextDataCoordinator, IChunkDataCoordinator>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Data_Text_SpoolableTextDataCoordinator.cppCNaaaa() {}
