// STATUS: NOT STARTED

#include "SpoolableSubtitleDataCoordinator.h"

struct CSpoolableSubtitleDataCoordinator : IChunkDataCoordinator {
private:
	uint16_t m_lastEntryID;
	
public:
	CSpoolableSubtitleDataCoordinator& operator=();
	CSpoolableSubtitleDataCoordinator();
	CSpoolableSubtitleDataCoordinator();
	/* vtable[1] */ virtual uint16_t NominateReleaseEntryID();
	/* vtable[2] */ virtual void CancelNominatedRelease();
	/* vtable[3] */ virtual void NowUnregisteringData();
	/* vtable[4] */ virtual void NowUnregisteringData();
	/* vtable[5] */ virtual void RegistrationCompleted(uint16_t entryID);
	/* vtable[6] */ virtual void SetEntityPriority();
	/* vtable[7] */ virtual void ResetPreferredCycle();
};

struct SHamsterObject_OnHeap<CSpoolableSubtitleDataCoordinator,hamster::ESingletonType,ESingletonType_SpoolableSubtitleDataCoordinator,IChunkDataCoordinator> {
	SHamsterObject_OnHeap<CSpoolableSubtitleDataCoordinator,hamster::ESingletonType,ESingletonType_SpoolableSubtitleDataCoordinator,IChunkDataCoordinator>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CSpoolableSubtitleDataCoordinator,hamster::ESingletonType,ESingletonType_SpoolableSubtitleDataCoordinator,IChunkDataCoordinator>,hamster::SHamsterObject_InCage<CSpoolableSubtitleDataCoordinator,hamster::ESingletonType,ESingletonType_SpoolableSubtitleDataCoordinator,IChunkDataCoordinator,ECageType_End> > : SHamsterObject_OnHeap<CSpoolableSubtitleDataCoordinator,hamster::ESingletonType,ESingletonType_SpoolableSubtitleDataCoordinator,IChunkDataCoordinator> {
};

struct CHamsterObject<CSpoolableSubtitleDataCoordinator,hamster::ESingletonType,ESingletonType_SpoolableSubtitleDataCoordinator,IChunkDataCoordinator,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CSpoolableSubtitleDataCoordinator,hamster::ESingletonType,ESingletonType_SpoolableSubtitleDataCoordinator,IChunkDataCoordinator>,hamster::SHamsterObject_InCage<CSpoolableSubtitleDataCoordinator,hamster::ESingletonType,ESingletonType_SpoolableSubtitleDataCoordinator,IChunkDataCoordinator,ECageType_End> > {
};

struct CSingleton<CSpoolableSubtitleDataCoordinator,ESingletonType_SpoolableSubtitleDataCoordinator,ECageType_End> : CHamsterObject<CSpoolableSubtitleDataCoordinator,hamster::ESingletonType,ESingletonType_SpoolableSubtitleDataCoordinator,IChunkDataCoordinator,ECageType_End> {
};

__vtbl_ptr_type CSpoolableSubtitleDataCoordinator virtual table[9] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableSubtitleDataCoordinator::NominateReleaseEntryID,
		/* .__delta2 = */ 25232
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableSubtitleDataCoordinator::CancelNominatedRelease,
		/* .__delta2 = */ 25240
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableSubtitleDataCoordinator::NowUnregisteringData,
		/* .__delta2 = */ 25248
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableSubtitleDataCoordinator::NowUnregisteringData,
		/* .__delta2 = */ 25264
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableSubtitleDataCoordinator::RegistrationCompleted,
		/* .__delta2 = */ 25280
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableSubtitleDataCoordinator::SetEntityPriority,
		/* .__delta2 = */ 25288
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableSubtitleDataCoordinator::ResetPreferredCycle,
		/* .__delta2 = */ 25296
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CSpoolableSubtitleDataCoordinator,ESingletonType_SpoolableSubtitleDataCoordinator,ECageType_End> singleton_SpoolableSubtitleCoordinator;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

CSpoolableSubtitleDataCoordinator* CSpoolableSubtitleDataCoordinator::CSpoolableSubtitleDataCoordinator() {
	IChunkDataCoordinator *this;
}

uint16_t CSpoolableSubtitleDataCoordinator::NominateReleaseEntryID() {}

void CSpoolableSubtitleDataCoordinator::CancelNominatedRelease() {}

void CSpoolableSubtitleDataCoordinator::NowUnregisteringData(ESpoolPriority pendingLoadPriority) {}

void CSpoolableSubtitleDataCoordinator::NowUnregisteringData() {}

void CSpoolableSubtitleDataCoordinator::RegistrationCompleted(uint16_t entryID) {}

void CSpoolableSubtitleDataCoordinator::SetEntityPriority() {}

void CSpoolableSubtitleDataCoordinator::ResetPreferredCycle() {}

creator_function_return_type hamster::CHamsterObjectCreator<CSpoolableSubtitleDataCoordinator, IChunkDataCoordinator>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Data_Subtitles_SpoolableSubtitleDataCoordinator.cppOuaaaa() {}
