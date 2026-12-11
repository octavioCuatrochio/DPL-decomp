// STATUS: NOT STARTED

#include "MCBasePS2.h"

__vtbl_ptr_type CMemoryUnitBase virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitBase::~CMemoryUnitBase,
		/* .__delta2 = */ -20400
	},
	/* [2] = */ {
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
SEntry CMemoryUnitBase::m_fileList[100];

__vtbl_ptr_type IInterface virtual table[3] = {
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
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CMemoryUnitBase* CMemoryUnitBase::CMemoryUnitBase() {
	IInterface *this;
}

void CMemoryUnitBase::SetActiveFilePrefix(char *szDirectoryPrefix, UTF16 *utfName) {
	short unsigned int uname[32];
	char fname[16];
	char directory[32];
	UTF16 *dest;
	UTF16 *src;
	UTF16 *dest;
	UTF16 *src;
	UTF16 *dest;
	char *dest;
	UTF16 c;
	UTF16 *dest;
	UTF16 *src;
}

void CMemoryUnitBase::SetTitle(UTF16 *szTitle, uint32 offsetLF) {
	int bgColours[4][4];
	float lightDirs[3][4];
	float lightCols[3][4];
	_iconVu0FVECTOR ambientCol;
	char ascii[33];
	char *dest;
	UTF16 *utf;
	UTF16 c;
}

int CMemoryUnitBase::LoadData() {
	int ret;
	CMemoryUnitBase *this;
	int result;
	CMemoryUnitBase *this;
	int result;
}

int CMemoryUnitBase::SaveData() {
	int ret;
	CMemoryUnitBase *this;
	int result;
	CMemoryUnitBase *this;
	int result;
	CMemoryUnitBase *this;
	int result;
	CMemoryUnitBase *this;
	int result;
	CMemoryUnitBase *this;
	int result;
	CMemoryUnitBase *this;
	int result;
	CMemoryUnitBase *this;
	int result;
	CMemoryUnitBase *this;
	int result;
}

int CMemoryUnitBase::DeleteData() {
	static char files[18][33];
	static int nEntries;
	static int nIndex;
	MUEntry entry;
	RI_HMUFILE handle;
}

int CMemoryUnitBase::Format() {}

int CMemoryUnitBase::LoadFile(char *szFilename, void *pBuffer, uint32 dataSize, bool bCalcCRC, bool bVerifying) {
	CMemoryUnitBase *this;
	CMemoryUnitBase *this;
	CMemoryUnitBase *this;
}

int CMemoryUnitBase::SaveFile(char *szFilename, void *pBuffer, uint32 dataSize, bool bCalcCRC) {
	int ret;
	CMemoryUnitBase *this;
	int result;
	CMemoryUnitBase *this;
	int result;
	CMemoryUnitBase *this;
	CMemoryUnitBase *this;
}

bool CMemoryUnitBase::ValidateData() {
	RI_HMUFILE handle;
	MUEntry entry;
	bool bFoundTRC;
	bool bFoundSys;
	bool bFoundIcon;
	uint uFoundFiles;
	uint32 i;
}

void CMemoryUnitBase::~CMemoryUnitBase(int __in_chrg) {
	IInterface *this;
}

void CMemoryUnitBase::SetActiveFile(char *szDirectory, UTF16 *utfName) {
	short unsigned int uname[32];
	UTF16 *dest;
	UTF16 *src;
	UTF16 *dest;
	UTF16 *src;
	UTF16 *dest;
	UTF16 *dest;
	UTF16 *src;
}

void CMemoryUnitBase::SetDirectory(char *szDirectory) {}

void CMemoryUnitBase::InitLoad(uint32 nFilesInList, SFileData *pFileList) {}

void CMemoryUnitBase::InitSave(uint32 nFilesInList, SFileData *pFileList) {}

void CMemoryUnitBase::InitAutoSave(uint32 nFilesInList, SFileData *pFileList) {}

void CMemoryUnitBase::InitDelete() {}

void CMemoryUnitBase::InitFormat() {}

void CMemoryUnitBase::CleanupAfterError() {}

bool CMemoryUnitBase::VerifyCRC(void *pBuffer, int dataSize) {
	uint32 crc;
}

uint32 CMemoryUnitBase::CalcCRC(void *pBuffer, int dataSize) {
	uint32 crc;
	int i;
}
