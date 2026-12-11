// STATUS: NOT STARTED

#include "Source_FileSystem.h"

typedef struct {
	u_char trycount;
	u_char spindlctrl;
	u_char datapattern;
	u_char pad;
} sceCdRMode;

typedef struct {
	u_int lsn;
	u_int size;
	char name[16];
	unsigned char date[8];
	u_int flag;
} sceCdlFILE;

typedef struct {
	uint64 offset;
	uint32 size;
} FILEINFO;

struct CFileSystemPS2 : IFileSystem {
private:
	bool m_bBusy;
	char m_imgFilename[64];
	char m_imgPath[64];
	DIRLISTING *m_dirListing;
	uint32 m_nFiles;
	uint32 m_dirLSN;
	int32 m_fileHandle;
	CFilePS2 *m_fileQueue[32];
	uint32 m_fileQueueSize;
	CFilePS2 *pFileWithRights;
	
public:
	CFileSystemPS2& operator=();
	CFileSystemPS2();
private:
	uint32 HashFilename(char *szKey);
	/* vtable[2] */ virtual bool Initialise(char *szPath);
	/* vtable[3] */ virtual void Release();
	void ReadDirectoryListing();
	void FreeDirectoryListing();
	void QueueRequest(CFilePS2 *piFile, bool bHighPriority);
	void HandleRequests();
	void DecryptDirectories(uint8 *pt, int size);
	uint32 CalcCRC(uint8 *pt, uint32 size, uint32 crc);
	bool SearchFile(char *szName, FILEINFO &info);
	/* vtable[4] */ virtual uint32 GetSectorSize();
	bool DiscChanged();
	void WaitForDiscReady();
	void SetBusy(bool b);
	/* vtable[5] */ virtual bool IsBusy();
	char* GetFilePath();
public:
	CFileSystemPS2();
	/* vtable[1] */ virtual CFileSystemPS2(CFileSystemPS2*, int, void);
};

enum FileCmdType {
	CMD_NONE = 0,
	CMD_SEEK = 1,
	CMD_READ = 2,
	CMD_READ_IOP = 3,
	CMD_WRITE = 4,
	CMD_CLOSE = 5
};

struct FileCommand {
	FileCmdType cmd;
	uint32 length;
	uint64 offset;
	void *addr;
};

struct CAutoPtr<CFileSystemPS2,int> {
	CFileSystemPS2 *m_pPointer;
	
	CAutoPtr<CFileSystemPS2,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CFileSystemPS2,int>& operator=();
	CFileSystemPS2* operator->();
	CFileSystemPS2* operator CFileSystemPS2 *();
	bool operator<();
};

struct CFilePS2 : IFilePS2 {
private:
	FileCommand cmd;
	CAutoPtr<CFileSystemPS2,int> pFileSys;
	int fileHandle;
	uint32 fileLSN;
	uint32 fileSize;
	uint32 actualFileSize;
	int filePos;
	int nFilesOpened;
	bool bFileOpen;
	bool bBusy;
	bool bCommandWaiting;
	bool bDiscError;
	bool bHighPriority;
	static sceCdRMode rMode;
	
public:
	CFilePS2& operator=();
	CFilePS2();
	CFilePS2();
	/* vtable[1] */ virtual CFilePS2(CFilePS2*, int, void);
	/* vtable[2] */ virtual bool Open(char *szName, OPENMODE mode);
	/* vtable[3] */ virtual bool Close();
	/* vtable[4] */ virtual bool Read(void *addr, uint32 length);
	/* vtable[5] */ virtual int32 Seek(int32 offset, SEEKMODE mode);
	/* vtable[6] */ virtual int32 GetSize();
	/* vtable[7] */ virtual bool HasIOCompleted();
	/* vtable[8] */ virtual bool ReadIOP(void *addr, uint32 length);
	/* vtable[9] */ virtual bool EndOfFile();
	/* vtable[10] */ virtual void SetHighPriority();
	bool HandleCommand();
private:
	void QueueRequest();
	void IssueCommand();
	void ReIssueCommand();
	void MakeFilename(char *out, char *in);
	int FileOpen(char *szName);
	bool FileSeek(int handle, uint offset);
	bool FileRead(int handle, uint offset, uint length, void *addr);
	bool FileReadIOP(int handle, uint offset, uint length, void *iopAddr);
	bool FileBusy(int handle);
	bool FileClose(int handle);
};

struct SHamsterObject_InCage<CFilePS2,hamster::EFactoryType,EFactoryType_File,IFile,ECageType_Files> {
	SHamsterObject_InCage<CFilePS2,hamster::EFactoryType,EFactoryType_File,IFile,ECageType_Files>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CFilePS2,hamster::EFactoryType,EFactoryType_File,IFile>,hamster::SHamsterObject_InCage<CFilePS2,hamster::EFactoryType,EFactoryType_File,IFile,ECageType_Files> > : SHamsterObject_InCage<CFilePS2,hamster::EFactoryType,EFactoryType_File,IFile,ECageType_Files> {
};

struct CHamsterObject<CFilePS2,hamster::EFactoryType,EFactoryType_File,IFile,ECageType_Files> : iif_c<false,hamster::SHamsterObject_OnHeap<CFilePS2,hamster::EFactoryType,EFactoryType_File,IFile>,hamster::SHamsterObject_InCage<CFilePS2,hamster::EFactoryType,EFactoryType_File,IFile,ECageType_Files> > {
};

struct CFactory<CFilePS2,EFactoryType_File,ECageType_Files> : CHamsterObject<CFilePS2,hamster::EFactoryType,EFactoryType_File,IFile,ECageType_Files> {
};

struct SHamsterObject_OnHeap<CFileSystemPS2,hamster::ESingletonType,ESingletonType_FileSystem,IFileSystem> {
	SHamsterObject_OnHeap<CFileSystemPS2,hamster::ESingletonType,ESingletonType_FileSystem,IFileSystem>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CFileSystemPS2,hamster::ESingletonType,ESingletonType_FileSystem,IFileSystem>,hamster::SHamsterObject_InCage<CFileSystemPS2,hamster::ESingletonType,ESingletonType_FileSystem,IFileSystem,ECageType_End> > : SHamsterObject_OnHeap<CFileSystemPS2,hamster::ESingletonType,ESingletonType_FileSystem,IFileSystem> {
};

struct CHamsterObject<CFileSystemPS2,hamster::ESingletonType,ESingletonType_FileSystem,IFileSystem,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CFileSystemPS2,hamster::ESingletonType,ESingletonType_FileSystem,IFileSystem>,hamster::SHamsterObject_InCage<CFileSystemPS2,hamster::ESingletonType,ESingletonType_FileSystem,IFileSystem,ECageType_End> > {
};

struct CSingleton<CFileSystemPS2,ESingletonType_FileSystem,ECageType_End> : CHamsterObject<CFileSystemPS2,hamster::ESingletonType,ESingletonType_FileSystem,IFileSystem,ECageType_End> {
};

__vtbl_ptr_type CFilePS2 virtual table[12] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFilePS2::~CFilePS2,
		/* .__delta2 = */ 30872
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFilePS2::Open,
		/* .__delta2 = */ 30976
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFilePS2::Close,
		/* .__delta2 = */ 31544
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFilePS2::Read,
		/* .__delta2 = */ 31056
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFilePS2::Seek,
		/* .__delta2 = */ 31328
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFilePS2::GetSize,
		/* .__delta2 = */ 31656
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFilePS2::HasIOCompleted,
		/* .__delta2 = */ 31688
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFilePS2::ReadIOP,
		/* .__delta2 = */ 31200
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFilePS2::EndOfFile,
		/* .__delta2 = */ 32064
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFilePS2::SetHighPriority,
		/* .__delta2 = */ 32088
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CFileSystemPS2 virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFileSystemPS2::~CFileSystemPS2,
		/* .__delta2 = */ 32536
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFileSystemPS2::Initialise,
		/* .__delta2 = */ 32648
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFileSystemPS2::Release,
		/* .__delta2 = */ 32752
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFileSystemPS2::GetSectorSize,
		/* .__delta2 = */ 31560
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFileSystemPS2::IsBusy,
		/* .__delta2 = */ 31568
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CFilePS2,EFactoryType_File,ECageType_Files> factory_FilePS2;
CSingleton<CFileSystemPS2,ESingletonType_FileSystem,ECageType_End> singleton_FileSystemPS2;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
sceCdRMode CFilePS2::rMode;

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

CFilePS2* CFilePS2::CFilePS2() {
	IFilePS2 *this;
	IFile *this;
	IInterface *this;
}

bool CFilePS2::HandleCommand() {}

void CFilePS2::MakeFilename(char *out, char *in) {
	char temp[260];
}

void CFileSystemPS2::ReadDirectoryListing() {
	IMGHDR hdr;
	char fn[64];
	sceCdlFILE fp;
	int fd;
	int len;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

uint32 CFileSystemPS2::GetSectorSize() {}

void CFileSystemPS2::SetBusy(bool b) {}

bool CFileSystemPS2::IsBusy() {}

char* CFileSystemPS2::GetFilePath() {}

void CFilePS2::~CFilePS2(int __in_chrg) {
	IFilePS2 *this;
	int __in_chrg;
	int __in_chrg;
	IFile *this;
	IInterface *this;
	int __in_chrg;
}

bool CFilePS2::Open(char *szName, OPENMODE mode) {}

bool CFilePS2::Read(void *addr, uint32 length) {}

bool CFilePS2::ReadIOP(void *addr, uint32 length) {}

int32 CFilePS2::Seek(int32 offset, SEEKMODE mode) {
	SEEKMODE m1;
	SEEKMODE m1;
}

bool CFilePS2::Close() {}

int32 CFilePS2::GetSize() {}

bool CFilePS2::HasIOCompleted() {}

void CFilePS2::QueueRequest() {}

void CFilePS2::IssueCommand() {}

void CFilePS2::ReIssueCommand() {}

bool CFilePS2::EndOfFile() {}

void CFilePS2::SetHighPriority() {}

int CFilePS2::FileOpen(char *szName) {
	FILEINFO fi;
	char filename[280];
}

bool CFilePS2::FileSeek(int handle, uint offset) {}

bool CFilePS2::FileRead(int handle, uint offset, uint length, void *addr) {}

bool CFilePS2::FileReadIOP(int handle, uint offset, uint length, void *iopAddr) {}

bool CFilePS2::FileBusy(int handle) {
	bool bBusy;
	int err;
}

bool CFilePS2::FileClose(int handle) {}

CFileSystemPS2* CFileSystemPS2::CFileSystemPS2() {
	IFileSystem *this;
	IInterface *this;
}

void CFileSystemPS2::~CFileSystemPS2(int __in_chrg) {
	IFileSystem *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

bool CFileSystemPS2::Initialise(char *szPath) {}

void CFileSystemPS2::Release() {}

bool CFileSystemPS2::SearchFile(char *szName, FILEINFO &info) {
	uint32 hash;
	uint32 i;
}

void CFileSystemPS2::FreeDirectoryListing() {}

void CFileSystemPS2::QueueRequest(CFilePS2 *piFile, bool bHighPriority) {
	uint32 i;
}

void CFileSystemPS2::HandleRequests() {}

bool CFileSystemPS2::DiscChanged() {
	u_int check;
}

void CFileSystemPS2::WaitForDiscReady() {}

void CFileSystemPS2::DecryptDirectories(uint8 *pt, int size) {
	uint8 c;
	int i;
}

uint32 CFileSystemPS2::CalcCRC(uint8 *pt, uint32 size, uint32 crc) {
	uint32 i;
}

uint32 CFileSystemPS2::HashFilename(char *szKey) {
	uint32 hash;
}

creator_function_return_type hamster::CCagedObjectCreator<CFilePS2, IFile, 0>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<CFileSystemPS2, IFileSystem>::Create() {}

void _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_FileSystem_Source_FileSystem.cppyxaaaa() {}
