// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MEMORYCARD_PS2_MCBASEPS2_H
#define PROJECTS_DRIVER4_MEMORYCARD_PS2_MCBASEPS2_H

typedef struct {
	unsigned char Head[4];
	short unsigned int Reserv1;
	short unsigned int OffsLF;
	unsigned int Reserv2;
	unsigned int TransRate;
	int BgColor[4][4];
	float LightDir[3][4];
	float LightColor[3][4];
	_iconVu0FVECTOR Ambient;
	unsigned char TitleName[68];
	unsigned char FnameView[64];
	unsigned char FnameCopy[64];
	unsigned char FnameDel[64];
	unsigned char Reserve3[512];
} sceMc2IconSys;

struct SEntry {
	char szDirectoryName[32];
	short unsigned int utfDisplayName[32];
};

struct SFileData {
	char *szFilename;
	void *pData;
	uint32 uDataSize;
};

struct CAutoPtr<IMemoryUnitPS2,int> {
	IMemoryUnitPS2 *m_pPointer;
	
	CAutoPtr<IMemoryUnitPS2,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IMemoryUnitPS2,int>& operator=();
	IMemoryUnitPS2* operator->();
	IMemoryUnitPS2* operator IMemoryUnitPS2 *();
	bool operator<();
};

enum ELoadState {
	eLoadState_Start = 0,
	eLoadState_Read = 1,
	eLoadState_ReadFile = 2,
	eLoadState_Failed = 3,
	eLoadState_Corrupt = 4,
	eLoadState_Done = 5
};

enum ESaveState {
	eSaveState_Start = 0,
	eSaveState_Start_AS = 1,
	eSaveState_Write = 2,
	eSaveState_Write_AS = 3,
	eSaveState_WriteFile = 4,
	eSaveState_WriteFile_AS = 5,
	eSaveState_Icon = 6,
	eSaveState_TRC = 7,
	eSaveState_Sys = 8,
	eSaveState_Failed = 9,
	eSaveState_Done = 10
};

enum EDeleteState {
	eDeleteState_Start = 0,
	eDeleteState_Delete = 1,
	eDeleteState_Deleting = 2,
	eDeleteState_DeleteDir = 3,
	eDeleteState_DeletingDir = 4,
	eDeleteState_Failed = 5,
	eDeleteState_Done = 6
};

enum EFormatState {
	eFormatState_Start = 0,
	eFormatState_Formatting = 1,
	eFormatState_WaitForIdle = 2,
	eFormatState_Done = 3,
	eFormatState_Failed = 4
};

enum ELoadFileState {
	eLoadFileState_Start = 0,
	eLoadFileState_Reading = 1,
	eLoadFileState_Verify = 2,
	eLoadFileState_Failed = 3,
	eLoadFileState_Corrupt = 4,
	eLoadFileState_Done = 5
};

enum ESaveFileState {
	eSaveFileState_Start = 0,
	eSaveFileState_Writing = 1,
	eSaveFileState_Verify = 2,
	eSaveFileState_Failed = 3,
	eSaveFileState_Done = 4
};

struct CMemoryUnitBase : IInterface {
	CAutoPtr<IMemoryUnitPS2,int> m_piMU;
	short unsigned int m_utfFileTitle[9];
	void *m_pIconData;
	uint32 m_uIconSize;
	uint32 m_uSysSize;
	uint32 m_uTRCSize;
	char m_szDirectory[32];
	CNameEntry m_cNameEntry;
	uint32 m_nFiles;
	static SEntry m_fileList[100];
	uint32 m_pageIndex;
	uint32 m_uTitleBreak;
	UTF16 *m_utfDirectoryName;
private:
	ELoadState m_loadState;
	ESaveState m_saveState;
	EDeleteState m_deleteState;
	EFormatState m_formatState;
	ELoadFileState m_loadFileState;
	ESaveFileState m_saveFileState;
	sceMc2IconSys m_sys;
	char m_szTRCFile[33];
	void *m_pTempBuffer;
	SFileData *m_pFileList;
	uint32 m_nFilesInList;
	uint32 m_uCurrentFile;
	
public:
	CMemoryUnitBase& operator=();
	CMemoryUnitBase();
	/* vtable[1] */ virtual CMemoryUnitBase(CMemoryUnitBase*, int, void);
	CMemoryUnitBase();
	void SetActiveFile(char *szDirectory, UTF16 *utfName);
	void SetActiveFilePrefix(char *szDirectoryPrefix, UTF16 *utfName);
	void SetDirectory(char *szDirectory);
	void SetTitle(UTF16 *szTitle, uint32 offsetLF);
	void InitLoad(uint32 nFilesInList, SFileData *pFileList);
	int LoadData();
	void InitSave(uint32 nFilesInList, SFileData *pFileList);
	void InitAutoSave(uint32 nFilesInList, SFileData *pFileList);
	int SaveData();
	void InitDelete();
	int DeleteData();
	void InitFormat();
	int Format();
	void CleanupAfterError();
	bool SUCCEEDED();
	bool FAILED();
private:
	int LoadFile(char *szFilename, void *pBuffer, uint32 dataSize, bool bCalcCRC, bool bVerifying);
	int SaveFile(char *szFilename, void *pBuffer, uint32 dataSize, bool bCalcCRC);
	bool ValidateData();
	bool VerifyCRC(void *pBuffer, int dataSize);
	uint32 CalcCRC(void *pBuffer, int dataSize);
};

extern __vtbl_ptr_type CMemoryUnitBase virtual table[3];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern SEntry CMemoryUnitBase::m_fileList[100];
extern __vtbl_ptr_type IInterface virtual table[3];

void CMemoryUnitBase::~CMemoryUnitBase(int __in_chrg);

#endif // PROJECTS_DRIVER4_MEMORYCARD_PS2_MCBASEPS2_H
