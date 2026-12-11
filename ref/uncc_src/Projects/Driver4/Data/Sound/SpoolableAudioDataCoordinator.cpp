// STATUS: NOT STARTED

#include "SpoolableAudioDataCoordinator.h"

struct CSpoolableAudioDataCoordinator : IChunkDataCoordinator {
private:
	uint16_t m_lastEntryID;
	bool m_bRequired;
	
public:
	CSpoolableAudioDataCoordinator& operator=();
	CSpoolableAudioDataCoordinator();
	CSpoolableAudioDataCoordinator();
	/* vtable[1] */ virtual uint16_t NominateReleaseEntryID();
	/* vtable[2] */ virtual void CancelNominatedRelease();
	/* vtable[3] */ virtual void NowUnregisteringData();
	/* vtable[4] */ virtual void NowUnregisteringData();
	/* vtable[5] */ virtual void RegistrationCompleted(uint16_t entryID, ESpoolPriority prio);
	/* vtable[6] */ virtual void SetEntityPriority();
	/* vtable[7] */ virtual void ResetPreferredCycle();
};

struct SHamsterObject_OnHeap<CSpoolableAudioDataCoordinator,hamster::ESingletonType,ESingletonType_SpoolableAudioDataCoordinator,IChunkDataCoordinator> {
	SHamsterObject_OnHeap<CSpoolableAudioDataCoordinator,hamster::ESingletonType,ESingletonType_SpoolableAudioDataCoordinator,IChunkDataCoordinator>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CSpoolableAudioDataCoordinator,hamster::ESingletonType,ESingletonType_SpoolableAudioDataCoordinator,IChunkDataCoordinator>,hamster::SHamsterObject_InCage<CSpoolableAudioDataCoordinator,hamster::ESingletonType,ESingletonType_SpoolableAudioDataCoordinator,IChunkDataCoordinator,ECageType_End> > : SHamsterObject_OnHeap<CSpoolableAudioDataCoordinator,hamster::ESingletonType,ESingletonType_SpoolableAudioDataCoordinator,IChunkDataCoordinator> {
};

struct CHamsterObject<CSpoolableAudioDataCoordinator,hamster::ESingletonType,ESingletonType_SpoolableAudioDataCoordinator,IChunkDataCoordinator,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CSpoolableAudioDataCoordinator,hamster::ESingletonType,ESingletonType_SpoolableAudioDataCoordinator,IChunkDataCoordinator>,hamster::SHamsterObject_InCage<CSpoolableAudioDataCoordinator,hamster::ESingletonType,ESingletonType_SpoolableAudioDataCoordinator,IChunkDataCoordinator,ECageType_End> > {
};

struct CSingleton<CSpoolableAudioDataCoordinator,ESingletonType_SpoolableAudioDataCoordinator,ECageType_End> : CHamsterObject<CSpoolableAudioDataCoordinator,hamster::ESingletonType,ESingletonType_SpoolableAudioDataCoordinator,IChunkDataCoordinator,ECageType_End> {
};

__vtbl_ptr_type CSpoolableAudioDataCoordinator virtual table[9] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableAudioDataCoordinator::NominateReleaseEntryID,
		/* .__delta2 = */ 17560
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableAudioDataCoordinator::CancelNominatedRelease,
		/* .__delta2 = */ 17592
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableAudioDataCoordinator::NowUnregisteringData,
		/* .__delta2 = */ 17600
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableAudioDataCoordinator::NowUnregisteringData,
		/* .__delta2 = */ 17616
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableAudioDataCoordinator::RegistrationCompleted,
		/* .__delta2 = */ 17632
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableAudioDataCoordinator::SetEntityPriority,
		/* .__delta2 = */ 17656
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableAudioDataCoordinator::ResetPreferredCycle,
		/* .__delta2 = */ 17664
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CSpoolableAudioDataCoordinator,ESingletonType_SpoolableAudioDataCoordinator,ECageType_End> singleton_SpoolableAudioCoordinator;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

CSpoolableAudioDataCoordinator* CSpoolableAudioDataCoordinator::CSpoolableAudioDataCoordinator() {
	IChunkDataCoordinator *this;
}

uint16_t CSpoolableAudioDataCoordinator::NominateReleaseEntryID() {}

void CSpoolableAudioDataCoordinator::CancelNominatedRelease() {}

void CSpoolableAudioDataCoordinator::NowUnregisteringData(ESpoolPriority pendingLoadPriority) {}

void CSpoolableAudioDataCoordinator::NowUnregisteringData() {}

void CSpoolableAudioDataCoordinator::RegistrationCompleted(uint16_t entryID, ESpoolPriority prio) {}

void CSpoolableAudioDataCoordinator::SetEntityPriority() {}

void CSpoolableAudioDataCoordinator::ResetPreferredCycle() {}

creator_function_return_type hamster::CHamsterObjectCreator<CSpoolableAudioDataCoordinator, IChunkDataCoordinator>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Data_Sound_SpoolableAudioDataCoordinator.cppsCaaaa() {}
