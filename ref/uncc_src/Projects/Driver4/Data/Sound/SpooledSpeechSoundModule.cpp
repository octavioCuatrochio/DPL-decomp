// STATUS: NOT STARTED

#include "SpooledSpeechSoundModule.h"

__vtbl_ptr_type SpooledSpeechSoundModule virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpooledSpeechSoundModule::~SpooledSpeechSoundModule,
		/* .__delta2 = */ 22752
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpooledSpeechSoundModule::RegisterData,
		/* .__delta2 = */ 22240
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpooledSpeechSoundModule::UnRegisterData,
		/* .__delta2 = */ -17328
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpooledSpeechSoundModule::AreYouDoneYet,
		/* .__delta2 = */ 22952
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpooledSpeechSoundModule::GetBank,
		/* .__delta2 = */ -17320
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

bool SpooledSpeechSoundModule::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {
	SGenericSpooledBankHeader *pHeader;
	SNDBankHeader *pSBK;
	SpooledSoundModule *this;
}

void SpooledSpeechSoundModule::UnRegisterData() {}

int SpooledSpeechSoundModule::GetBank() {}

bool SpooledSpeechSoundModule::InUse() {}

void SpooledSpeechSoundModule::Resurrect() {}

SpooledSpeechSoundModule* SpooledSpeechSoundModule::SpooledSpeechSoundModule() {
	SpooledSoundModule *this;
}

void SpooledSpeechSoundModule::~SpooledSpeechSoundModule(int __in_chrg) {
	SpooledSpeechSoundModule *this;
	SpooledSoundModule *this;
	int __in_chrg;
}

void SpooledSpeechSoundModule::ReallyUnregisterData() {}

bool SpooledSpeechSoundModule::AreYouDoneYet() {}

void SpooledSoundModule::~SpooledSoundModule(int __in_chrg) {}

bool SpooledSoundModule::RegisterData() {}

void SpooledSoundModule::UnRegisterData() {}

bool SpooledSoundModule::AreYouDoneYet() {}

int SpooledSoundModule::GetBank() {}
