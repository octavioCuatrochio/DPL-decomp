// STATUS: NOT STARTED

#include "SpooledMissionSoundModule.h"

__vtbl_ptr_type SpooledMissionSoundModule virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpooledMissionSoundModule::~SpooledMissionSoundModule,
		/* .__delta2 = */ 18216
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpooledMissionSoundModule::RegisterData,
		/* .__delta2 = */ 17704
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpooledMissionSoundModule::UnRegisterData,
		/* .__delta2 = */ -17592
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpooledMissionSoundModule::AreYouDoneYet,
		/* .__delta2 = */ 18416
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpooledMissionSoundModule::GetBank,
		/* .__delta2 = */ -17584
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type SpooledSoundModule virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpooledSoundModule::~SpooledSoundModule,
		/* .__delta2 = */ -17568
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpooledSoundModule::RegisterData,
		/* .__delta2 = */ -17480
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpooledSoundModule::UnRegisterData,
		/* .__delta2 = */ -17472
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpooledSoundModule::AreYouDoneYet,
		/* .__delta2 = */ -17464
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpooledSoundModule::GetBank,
		/* .__delta2 = */ -17456
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

bool SpooledMissionSoundModule::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {
	SGenericSpooledBankHeader *pHeader;
	SNDBankHeader *pSBK;
	SpooledSoundModule *this;
}

void SpooledMissionSoundModule::UnRegisterData() {}

int SpooledMissionSoundModule::GetBank() {}

bool SpooledMissionSoundModule::InUse() {}

void SpooledMissionSoundModule::Resurrect() {}

SpooledMissionSoundModule* SpooledMissionSoundModule::SpooledMissionSoundModule() {
	SpooledSoundModule *this;
}

void SpooledMissionSoundModule::~SpooledMissionSoundModule(int __in_chrg) {
	SpooledMissionSoundModule *this;
	SpooledSoundModule *this;
	int __in_chrg;
}

void SpooledMissionSoundModule::ReallyUnregisterData() {}

bool SpooledMissionSoundModule::AreYouDoneYet() {}

void SpooledSoundModule::~SpooledSoundModule(int __in_chrg) {}

bool SpooledSoundModule::RegisterData() {}

void SpooledSoundModule::UnRegisterData() {}

bool SpooledSoundModule::AreYouDoneYet() {}

int SpooledSoundModule::GetBank() {}
