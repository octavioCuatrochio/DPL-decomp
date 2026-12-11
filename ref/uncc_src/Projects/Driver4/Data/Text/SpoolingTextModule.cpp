// STATUS: NOT STARTED

#include "SpoolingTextModule.h"

__vtbl_ptr_type SpoolingTextModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpoolingTextModule::RegisterData,
		/* .__delta2 = */ 23648
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpoolingTextModule::RegisterData,
		/* .__delta2 = */ 23736
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpoolingTextModule::UnRegisterData,
		/* .__delta2 = */ 23784
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpoolingTextModule::AreYouDoneYet,
		/* .__delta2 = */ 23872
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpoolingTextModule::GetChunkID,
		/* .__delta2 = */ -17048
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpoolingTextModule::~SpoolingTextModule,
		/* .__delta2 = */ -17096
	},
	/* [7] = */ {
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

__vtbl_ptr_type IChunkDataModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataModule::RegisterData,
		/* .__delta2 = */ -28840
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataModule::~IChunkDataModule,
		/* .__delta2 = */ -28008
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

void SpoolingTextModule::~SpoolingTextModule(int __in_chrg) {
	IChunkDataModule *this;
	SDataModule *this;
}

RI_HTEXT SpoolingTextModule::GetTextID() {}

RI_HTEXT SpoolingTextModule::GetTextHandle() {}

uint32 SpoolingTextModule::GetChunkID() {}

SpoolingTextModule* SpoolingTextModule::SpoolingTextModule() {
	IChunkDataModule *this;
}

void SpoolingTextModule::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {
	uint16 *pData;
}

void SpoolingTextModule::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {}

void SpoolingTextModule::UnRegisterData() {}

bool SpoolingTextModule::AreYouDoneYet() {}

void IChunkDataModule::RegisterData() {}

void IChunkDataModule::~IChunkDataModule(int __in_chrg) {
	SDataModule *this;
}
