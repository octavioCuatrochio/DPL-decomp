// STATUS: NOT STARTED

#include "Source_Devices.h"

enum EPortType {
	EPortType_Standard = 0,
	EPortType_USB = 1,
	EPortType_numberOf = 2
};

typedef struct {
	EPortType portType;
	unsigned char topology[8];
} GAMEPAD_INFO;

typedef struct {
	unsigned int option;
	int port;
	int slot;
	int number;
	unsigned char name[16];
} scePad2SocketParam;

struct CPS2Waveform {
private:
	float *table[2];
	float *tableloop[2];
	float motor[2];
	
public:
	CPS2Waveform& operator=();
	CPS2Waveform();
	CPS2Waveform();
	CPS2Waveform(CPS2Waveform*, int, void);
	void SetTable();
	void Update();
	uint8 GetValue();
};

struct CPS2Controller {
private:
	CPS2Waveform motors[2];
	u_long128 *padbuf;
	float sticks[8];
	float fForcePower;
	int socket;
	int read_state;
	int valid;
	int but_size;
	int vib_size;
	int vibrationTime[2];
	uint8 iPort;
	uint8 iSlot;
	unsigned char buttons[19];
	unsigned char oldbutt[19];
	unsigned char digibut[19];
	unsigned char olddigi[19];
	unsigned char but_profile[20];
	unsigned char vib_profile[20];
	unsigned char rdata[32];
	bool bInitialised;
	bool bDSInUse;
public:
	__vtbl_ptr_type *$vf9641;
	
	CPS2Controller& operator=();
	CPS2Controller(uint8 port, uint8 slot);
private:
	void Clear();
	void UpdateData();
	bool UpdateMotors();
	void GetSticksWithCrossDeadZone(int x, int y, float &stickX, float &stickY);
	void GetSticksWithCircleDeadZone(int x, int y, float &stickX, float &stickY);
	uint8 BUTTON_DEADZONE(uint8 v);
	float STICK_DEADZONE(float v, float deadZone);
public:
	CPS2Controller();
	/* vtable[1] */ virtual CPS2Controller(CPS2Controller*, int, void);
	bool Update(int padDelay, GAMEPAD_STATE &state);
	bool IsPressed(GAMEPAD_BUTTON eButton);
	bool WasPressed(GAMEPAD_BUTTON eButton);
	uint GetButton(GAMEPAD_BUTTON eButton);
	float GetStick(GAMEPAD_STICK eStick);
	void SetForceMagnitude(float magnitude);
	bool SetForceEffect(EForceHandle eHandle, GAMEPAD_EFFECT &effect);
	bool GetTopology(uint8 *topology);
};

struct SHamsterObject_OnHeap<CGamepad,hamster::ESingletonType,ESingletonType_Gamepad,CGamepad> {
	SHamsterObject_OnHeap<CGamepad,hamster::ESingletonType,ESingletonType_Gamepad,CGamepad>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CGamepad,hamster::ESingletonType,ESingletonType_Gamepad,CGamepad>,hamster::SHamsterObject_InCage<CGamepad,hamster::ESingletonType,ESingletonType_Gamepad,CGamepad,ECageType_End> > : SHamsterObject_OnHeap<CGamepad,hamster::ESingletonType,ESingletonType_Gamepad,CGamepad> {
};

struct CHamsterObject<CGamepad,hamster::ESingletonType,ESingletonType_Gamepad,CGamepad,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CGamepad,hamster::ESingletonType,ESingletonType_Gamepad,CGamepad>,hamster::SHamsterObject_InCage<CGamepad,hamster::ESingletonType,ESingletonType_Gamepad,CGamepad,ECageType_End> > {
};

struct CSingleton<CGamepad,ESingletonType_Gamepad,ECageType_End> : CHamsterObject<CGamepad,hamster::ESingletonType,ESingletonType_Gamepad,CGamepad,ECageType_End> {
};

struct CAutoPtr<IGamepadInternal,int> {
	CGamepad *m_pPointer;
	
	CAutoPtr<IGamepadInternal,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IGamepadInternal,int>& operator=();
	CGamepad* operator->();
	CGamepad* operator CGamepad *();
	bool operator<();
};

struct _sceGifPackNop {
	long unsigned int pad[2];
};

enum EMemoryUnitMode {
	EMemoryUnitMode_Synchronous = 0,
	EMemoryUnitMode_Asynchronous = 1,
	EMemoryUnitMode_MCProtectionSystem = 2
};

struct IMemoryUnitProtectionPS2 : IMemoryUnitPS2 {
	IMemoryUnitProtectionPS2& operator=();
	IMemoryUnitProtectionPS2();
	IMemoryUnitProtectionPS2();
	/* vtable[1] */ virtual IMemoryUnitProtectionPS2(IMemoryUnitProtectionPS2*, int, void);
	/* vtable[31] */ virtual uint32 GetFreeEntries();
	/* vtable[32] */ virtual bool SetDirectory();
};

typedef struct {
	sceCdCLOCK timeOfCreation;
	uint64 machineID;
	sceCdCLOCK timeOfLastRun;
} MACHINE;

typedef struct {
	uint8 numDaysAllowed;
	unsigned char pad1[2];
	uint8 nMachines;
	unsigned char pad2[1];
	uint8 nMachinesAllowed;
	unsigned char pad3[2];
	MACHINE machineData[4];
} PS2HEADER;

typedef struct {
	uint32 id;
	char unused1[161792];
	uint32 moduleOffset;
	char unused2[92092];
	uint32 moduleSize;
	char unused3[131072];
	PS2HEADER ps2header;
	char unused4[32772];
	uint64 creatorID;
	char unused5[35828];
	uint32 crc;
} MC_HEADER;

struct CAutoPtr<IMemoryUnitProtectionPS2,int> {
	IMemoryUnitProtectionPS2 *m_pPointer;
	
	CAutoPtr<IMemoryUnitProtectionPS2,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IMemoryUnitProtectionPS2,int>& operator=();
	IMemoryUnitProtectionPS2* operator->();
	IMemoryUnitProtectionPS2* operator IMemoryUnitProtectionPS2 *();
	bool operator<();
};

typedef struct {
	unsigned char Resv2;
	unsigned char Sec;
	unsigned char Min;
	unsigned char Hour;
	unsigned char Day;
	unsigned char Month;
	short unsigned int Year;
} sceMcStDateTime;

typedef struct {
	sceMcStDateTime _Create;
	sceMcStDateTime _Modify;
	unsigned int FileSizeByte;
	short unsigned int AttrFile;
	short unsigned int Reserve1;
	unsigned int Reserve2;
	unsigned int PdaAplNo;
	unsigned char EntryName[32];
} sceMcTblGetDir;

struct CMUAccess {
	__vtbl_ptr_type *$vf10928;
	
	CMUAccess& operator=();
	CMUAccess();
	CMUAccess();
	/* vtable[1] */ virtual int ReadFile();
	/* vtable[2] */ virtual int WriteFile();
	/* vtable[3] */ virtual int RenameFile();
	/* vtable[4] */ virtual int DeleteFile();
	/* vtable[5] */ virtual int Format();
	/* vtable[6] */ virtual int Update();
	/* vtable[7] */ virtual int GetResult();
	/* vtable[8] */ virtual bool IsBusy();
};

enum MU_PHASE {
	MU_PHASE_IDLE = 0,
	MU_PHASE_GET_INFO = 1,
	MU_PHASE_GETTING_INFO = 2,
	MU_PHASE_GET_ENTRY_SPACE = 3,
	MU_PHASE_GETTING_ENTRY_SPACE = 4,
	MU_PHASE_READ_DIRECTORY = 5,
	MU_PHASE_READING_DIRECTORY = 6
};

struct CMemoryUnitPS2 : IMemoryUnitProtectionPS2 {
private:
	sceMcTblGetDir *m_pDirList;
	sceMcTblGetDir *m_pDirEntry;
	char m_path[32];
	bool m_bInitialised;
	EMemoryUnitMode m_eMode;
	int m_port;
	int m_slot;
	MU_PHASE m_phase;
	MU_ERROR m_lastError;
	int m_idleDelay;
	bool m_bCmdSuccess;
	bool m_bInserted;
	bool m_bChanged;
	int m_bFormatted;
	int m_deviceType;
	int m_lastType;
	int m_freeClusters;
	int m_entriesFree;
	bool m_bDirValid;
	int m_byteCount;
	int m_nFiles;
	int m_nUserFiles;
	CMUAccess *m_pAccess;
	sceMcTblGetDir m_attr;
	
public:
	CMemoryUnitPS2& operator=();
	CMemoryUnitPS2();
private:
	/* vtable[2] */ virtual bool Initialise(EMemoryUnitMode mode);
	/* vtable[3] */ virtual void Release();
	/* vtable[4] */ virtual void Update();
	/* vtable[5] */ virtual bool SetDirectory(char *szProductCode, char *szDirectory);
	/* vtable[6] */ virtual void SetCopyProtection(bool bProtected);
	/* vtable[7] */ virtual bool IsBusy();
	/* vtable[8] */ virtual bool IsPresent();
	/* vtable[9] */ virtual bool IsFormatted();
	/* vtable[10] */ virtual bool HasChanged();
	/* vtable[11] */ virtual void ClearChanged();
	/* vtable[15] */ virtual bool GetResult();
	/* vtable[12] */ virtual float GetUsage();
	/* vtable[13] */ virtual uint32 GetBlockSize();
	/* vtable[14] */ virtual uint32 GetBlocksFree();
	/* vtable[16] */ virtual MU_ERROR GetLastError();
	/* vtable[18] */ virtual RI_HMUFILE FindFirstFile(MUEntry &info);
	/* vtable[19] */ virtual bool FindNextFile(RI_HMUFILE &handle, MUEntry &info);
	/* vtable[20] */ virtual void FindNextFileClose(RI_HMUFILE &handle);
	/* vtable[21] */ virtual RI_HMUFILE FindFirstDirectory(MUEntry &info);
	/* vtable[22] */ virtual bool FindNextDirectory(RI_HMUFILE &handle, MUEntry &info);
	/* vtable[23] */ virtual void FindNextDirectoryClose(RI_HMUFILE &handle);
	/* vtable[24] */ virtual bool ReadFile(char *szFilename, void *pData, uint32 length);
	/* vtable[25] */ virtual bool WriteFile(char *szFilename, void *pData, uint32 length);
	/* vtable[26] */ virtual bool RenameFile(char *pOldName, char *pNewName);
	/* vtable[27] */ virtual bool DeleteFile(char *szFilename);
	/* vtable[28] */ virtual bool Format();
	/* vtable[29] */ virtual bool HasIOCompleted();
	/* vtable[17] */ virtual uint32 CalcFileSize(uint32 dataSize);
	/* vtable[30] */ virtual uint32 CalcSpaceRequired(uint32 nFiles, uint32 dataSize);
	/* vtable[31] */ virtual uint32 GetFreeEntries();
	/* vtable[32] */ virtual bool SetDirectory();
	uint32 BytesFree();
	bool CheckCompletionState();
	void SetCompletionState(int command, int result);
	void InvalidateDirectory();
	void GetDirectoryListing();
	bool MakeCurrentDirectory();
	void ProcessDirectoryListing();
	bool Error();
	int WaitForIdle();
	bool GetDir(char *szSearch, int index, int count, sceMcTblGetDir *listing);
	void MAKETIME(MUTime &out, sceMcStDateTime &in);
	void STR2UTF16(UTF16 *out, char *in);
public:
	CMemoryUnitPS2();
	/* vtable[1] */ virtual CMemoryUnitPS2(CMemoryUnitPS2*, int, void);
};

struct CMUSynchronous : CMUAccess {
private:
	CMemoryUnitPS2 *m_pSys;
	int m_status;
	int m_lastRes;
	int m_port;
	int m_slot;
	
public:
	CMUSynchronous& operator=();
	CMUSynchronous(CMemoryUnitPS2 *pSys, int port, int slot);
	CMUSynchronous();
	/* vtable[1] */ virtual int ReadFile(char *szFilename, void *pData, uint32 length);
	/* vtable[2] */ virtual int WriteFile(char *szFilename, void *pData, uint32 length);
	/* vtable[3] */ virtual int RenameFile(char *szOldName, char *szNewName);
	/* vtable[4] */ virtual int DeleteFile(char *szFilename);
	/* vtable[5] */ virtual int Format();
	/* vtable[6] */ virtual int Update();
	/* vtable[7] */ virtual int GetResult();
	/* vtable[8] */ virtual bool IsBusy();
};

// warning: multiple differing types with the same name (enum constant not equal)
enum ECmd {
	MU_CMD_None = 0,
	MU_CMD_CreateDir = 1,
	MU_CMD_OpenRead = 2,
	MU_CMD_Read = 3,
	MU_CMD_OpenWrite = 4,
	MU_CMD_Write = 5,
	MU_CMD_Close = 6,
	MU_CMD_Rename = 7,
	MU_CMD_Delete = 8,
	MU_CMD_Format = 9,
	MU_CMD_Wait = 10,
	MU_CMD_SetFileInfo = 11
};

struct MUCommand {
	ECmd command;
	int handle;
	void *address;
	int length;
	char szFilename[64];
};

struct CMUAsynchronous : CMUAccess {
private:
	CMemoryUnitPS2 *m_pSys;
	MUCommand m_cmd;
	int m_lastRes;
	int m_port;
	int m_slot;
	bool m_bReadWriteSuccess;
	
public:
	CMUAsynchronous& operator=();
	CMUAsynchronous(CMemoryUnitPS2 *pSys, int port, int slot);
	CMUAsynchronous();
	/* vtable[1] */ virtual int ReadFile(char *szFilename, void *pData, uint32 length);
	/* vtable[2] */ virtual int WriteFile(char *szFilename, void *pData, uint32 length);
	/* vtable[3] */ virtual int RenameFile(char *szOldName, char *szNewName);
	/* vtable[4] */ virtual int DeleteFile(char *szFilename);
	/* vtable[5] */ virtual int Format();
	/* vtable[6] */ virtual int Update();
	/* vtable[7] */ virtual int GetResult();
	/* vtable[8] */ virtual bool IsBusy();
};

struct SHamsterObject_OnHeap<CMemoryUnitPS2,hamster::ESingletonType,ESingletonType_MemoryUnit,IMemoryUnit> {
	SHamsterObject_OnHeap<CMemoryUnitPS2,hamster::ESingletonType,ESingletonType_MemoryUnit,IMemoryUnit>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CMemoryUnitPS2,hamster::ESingletonType,ESingletonType_MemoryUnit,IMemoryUnit>,hamster::SHamsterObject_InCage<CMemoryUnitPS2,hamster::ESingletonType,ESingletonType_MemoryUnit,IMemoryUnit,ECageType_End> > : SHamsterObject_OnHeap<CMemoryUnitPS2,hamster::ESingletonType,ESingletonType_MemoryUnit,IMemoryUnit> {
};

struct CHamsterObject<CMemoryUnitPS2,hamster::ESingletonType,ESingletonType_MemoryUnit,IMemoryUnit,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CMemoryUnitPS2,hamster::ESingletonType,ESingletonType_MemoryUnit,IMemoryUnit>,hamster::SHamsterObject_InCage<CMemoryUnitPS2,hamster::ESingletonType,ESingletonType_MemoryUnit,IMemoryUnit,ECageType_End> > {
};

struct CSingleton<CMemoryUnitPS2,ESingletonType_MemoryUnit,ECageType_End> : CHamsterObject<CMemoryUnitPS2,hamster::ESingletonType,ESingletonType_MemoryUnit,IMemoryUnit,ECageType_End> {
};

__vtbl_ptr_type CMUAsynchronous virtual table[10] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUAsynchronous::ReadFile,
		/* .__delta2 = */ 18120
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUAsynchronous::WriteFile,
		/* .__delta2 = */ 18280
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUAsynchronous::RenameFile,
		/* .__delta2 = */ 18448
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUAsynchronous::DeleteFile,
		/* .__delta2 = */ 18584
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUAsynchronous::Format,
		/* .__delta2 = */ 18704
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUAsynchronous::Update,
		/* .__delta2 = */ 12016
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUAsynchronous::GetResult,
		/* .__delta2 = */ 18808
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUAsynchronous::IsBusy,
		/* .__delta2 = */ 28712
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CMUSynchronous virtual table[10] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUSynchronous::ReadFile,
		/* .__delta2 = */ 18832
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUSynchronous::WriteFile,
		/* .__delta2 = */ 12576
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUSynchronous::RenameFile,
		/* .__delta2 = */ 19120
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUSynchronous::DeleteFile,
		/* .__delta2 = */ 19272
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUSynchronous::Format,
		/* .__delta2 = */ 19408
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUSynchronous::Update,
		/* .__delta2 = */ 19528
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUSynchronous::GetResult,
		/* .__delta2 = */ 28688
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMUSynchronous::IsBusy,
		/* .__delta2 = */ 28696
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CMemoryUnitPS2 virtual table[34] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitPS2::~CMemoryUnitPS2,
		/* .__delta2 = */ 15600
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitPS2::Initialise,
		/* .__delta2 = */ 8712
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitPS2::Release,
		/* .__delta2 = */ 15648
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitPS2::Update,
		/* .__delta2 = */ 9224
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitPS2::SetDirectory,
		/* .__delta2 = */ 17560
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitPS2::SetCopyProtection,
		/* .__delta2 = */ 17872
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitPS2::IsBusy,
		/* .__delta2 = */ 28408
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitPS2::IsPresent,
		/* .__delta2 = */ 28424
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitPS2::IsFormatted,
		/* .__delta2 = */ 28432
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitPS2::HasChanged,
		/* .__delta2 = */ 28448
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitPS2::ClearChanged,
		/* .__delta2 = */ 28456
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitPS2::GetUsage,
		/* .__delta2 = */ 28472
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitPS2::GetBlockSize,
		/* .__delta2 = */ 28584
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitPS2::GetBlocksFree,
		/* .__delta2 = */ 28592
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitPS2::GetResult,
		/* .__delta2 = */ 28464
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitPS2::GetLastError,
		/* .__delta2 = */ 28624
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitPS2::CalcFileSize,
		/* .__delta2 = */ 17936
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitPS2::FindFirstFile,
		/* .__delta2 = */ 9680
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitPS2::FindNextFile,
		/* .__delta2 = */ 10096
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitPS2::FindNextFileClose,
		/* .__delta2 = */ 28632
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitPS2::FindFirstDirectory,
		/* .__delta2 = */ 15840
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitPS2::FindNextDirectory,
		/* .__delta2 = */ 10568
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitPS2::FindNextDirectoryClose,
		/* .__delta2 = */ 28648
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitPS2::ReadFile,
		/* .__delta2 = */ 15920
	},
	/* [25] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitPS2::WriteFile,
		/* .__delta2 = */ 16224
	},
	/* [26] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitPS2::RenameFile,
		/* .__delta2 = */ 16520
	},
	/* [27] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitPS2::DeleteFile,
		/* .__delta2 = */ 11064
	},
	/* [28] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitPS2::Format,
		/* .__delta2 = */ 16768
	},
	/* [29] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitPS2::HasIOCompleted,
		/* .__delta2 = */ 11328
	},
	/* [30] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitPS2::CalcSpaceRequired,
		/* .__delta2 = */ 17904
	},
	/* [31] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitPS2::GetFreeEntries,
		/* .__delta2 = */ 17952
	},
	/* [32] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMemoryUnitPS2::SetDirectory,
		/* .__delta2 = */ 17736
	},
	/* [33] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CPS2Controller virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Controller::~CPS2Controller,
		/* .__delta2 = */ 14760
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CGamepad,ESingletonType_Gamepad,ECageType_End> singleton_Gamepad;
CSingleton<CMemoryUnitPS2,ESingletonType_MemoryUnit,ECageType_End> singleton_MemoryUnit;
static long unsigned int machineID[2];
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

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

bool MemCardProtection() {
	CAutoPtr<IGamepad,int> pGamepad;
	CAutoPtr<IMemoryUnitProtectionPS2,int> pMemory;
	MC_HEADER *pHeader;
	bool success;
	sceCdCLOCK clock;
	creator_function_return_type p;
	CGamepad *pObject;
	creator_function_return_type p;
	int i;
	int i;
	uint8 i;
	static int padDelay = 0;
	uint32 i;
	bool found;
	int i;
	uint32 i;
	uint32 i;
	uint32 i;
	uint32 i;
}

static int TimeCompare(sceCdCLOCK current, sceCdCLOCK time) {
	unsigned char months[12];
	uint32 year1;
	uint32 month1;
	uint32 days1;
	uint32 hour1;
	uint32 minute1;
	uint32 second1;
	uint32 year2;
	uint32 month2;
	uint32 days2;
	uint32 hour2;
	uint32 minute2;
	uint32 second2;
	uint32 time1;
	uint32 time2;
	uint32 i;
}

static int TimeCompare(sceCdCLOCK current, sceCdCLOCK time, uint32 days) {
	unsigned char months[12];
	uint32 year1;
	uint32 month1;
	uint32 days1;
	uint32 hour1;
	uint32 minute1;
	uint32 second1;
	uint32 year2;
	uint32 month2;
	uint32 days2;
	uint32 hour2;
	uint32 minute2;
	uint32 second2;
	uint32 time1;
	uint32 time2;
	uint32 i;
}

void CPS2Controller::Clear() {
	CPS2Waveform *this;
	CPS2Waveform *this;
}

bool CPS2Controller::Update(int padDelay, GAMEPAD_STATE &state) {
	int pad_state;
	int lx;
	int ly;
	int rx;
	int ry;
	CPS2Waveform *this;
}

bool CPS2Controller::UpdateMotors() {
	u_char profile;
	unsigned char motorData[2];
	unsigned char v[2];
	CPS2Waveform *this;
}

void CPS2Waveform::Update() {}

bool CMemoryUnitPS2::Initialise(EMemoryUnitMode mode) {
	CMemoryUnitPS2 *pSys;
	CMemoryUnitPS2 *pSys;
	CMemoryUnitPS2 *pSys;
	int port;
}

void CMemoryUnitPS2::Update() {
	int complete;
	int success;
	char fname[64];
}

RI_HMUFILE CMemoryUnitPS2::FindFirstFile(MUEntry &info) {
	RI_HMUFILE handle;
	CMemoryUnitPS2 *this;
	UTF16 *out;
	char *in;
	CMemoryUnitPS2 *this;
	sceMcStDateTime &in;
	CMemoryUnitPS2 *this;
	sceMcStDateTime &in;
}

bool CMemoryUnitPS2::FindNextFile(RI_HMUFILE &handle, MUEntry &info) {
	CMemoryUnitPS2 *this;
	UTF16 *out;
	char *in;
	CMemoryUnitPS2 *this;
	sceMcStDateTime &in;
	CMemoryUnitPS2 *this;
	sceMcStDateTime &in;
}

bool CMemoryUnitPS2::FindNextDirectory(RI_HMUFILE &handle, MUEntry &info) {
	char *szProductCode;
	char search[64];
	int cmds;
	int rslt;
	CMemoryUnitPS2 *this;
	UTF16 *out;
	char *in;
	CMemoryUnitPS2 *this;
	sceMcStDateTime &in;
	CMemoryUnitPS2 *this;
}

bool CMemoryUnitPS2::DeleteFile(char *szFilename) {
	char filename[64];
	int res;
}

bool CMemoryUnitPS2::HasIOCompleted() {
	int res;
}

void CMemoryUnitPS2::SetCompletionState(int command, int result) {}

int CMUAsynchronous::Update() {
	int cmd;
	int res;
}

int CMUSynchronous::WriteFile(char *szFilename, void *pData, uint32 length) {
	int retry;
	int cmd;
	int wrote;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

bool CPS2Controller::IsPressed(GAMEPAD_BUTTON eButton) {}

bool CPS2Controller::WasPressed(GAMEPAD_BUTTON eButton) {}

uint CPS2Controller::GetButton(GAMEPAD_BUTTON eButton) {}

float CPS2Controller::GetStick(GAMEPAD_STICK eStick) {}

void CPS2Controller::SetForceMagnitude(float magnitude) {}

CGamepad* CGamepad::CGamepad() {
	int i;
}

void CGamepad::~CGamepad(int __in_chrg) {}

bool CGamepad::Initialise() {
	int i;
}

bool CGamepad::Release() {}

bool CGamepad::Update() {
	static int padDelay = 0;
	uint8 i;
}

bool CGamepad::GetPadState(GAMEPAD_ID ePad, GAMEPAD_STATE &state) {}

void CGamepad::SetForceMagnitude(GAMEPAD_ID ePad, float fMagnitude) {
	CPS2Controller *this;
	float magnitude;
}

bool CGamepad::SetForceEffect(GAMEPAD_ID ePad, EForceHandle eHandle, GAMEPAD_EFFECT &effect) {}

bool CGamepad::IsPressed(GAMEPAD_ID ePad, GAMEPAD_BUTTON eButton) {
	CPS2Controller *this;
	GAMEPAD_BUTTON eButton;
}

bool CGamepad::WasPressed(GAMEPAD_ID ePad, GAMEPAD_BUTTON eButton) {
	CPS2Controller *this;
	GAMEPAD_BUTTON eButton;
}

uint CGamepad::GetButtonU8(GAMEPAD_ID ePad, GAMEPAD_BUTTON eButton) {
	CPS2Controller *this;
	GAMEPAD_BUTTON eButton;
}

float CGamepad::GetButtonF(GAMEPAD_ID ePad, GAMEPAD_BUTTON eButton) {
	CPS2Controller *this;
	GAMEPAD_BUTTON eButton;
}

int CGamepad::GetStickI8(GAMEPAD_ID ePad, GAMEPAD_STICK eStick) {
	int val;
	CPS2Controller *this;
	GAMEPAD_STICK eStick;
	GAMEPAD_STICK eStick;
	GAMEPAD_STICK eStick;
	GAMEPAD_STICK eStick;
}

float CGamepad::GetStickF(GAMEPAD_ID ePad, GAMEPAD_STICK eStick) {
	CPS2Controller *this;
	GAMEPAD_STICK eStick;
}

bool CGamepad::IsAnyButtonPressed(GAMEPAD_ID ePad, GAMEPAD_BUTTON &eButton) {
	int i;
	CPS2Controller *this;
	GAMEPAD_BUTTON eButton;
}

bool CGamepad::IsAnyStickPressed(GAMEPAD_ID ePad, GAMEPAD_STICK &eStick, bool &bDirection) {
	int i;
	CPS2Controller *this;
	GAMEPAD_STICK eStick;
}

bool CGamepad::GetPortSettings(GAMEPAD_ID ePad, GAMEPAD_INFO &info) {}

CAutoPtr<IGamepadInternal,int> CGamepad::GetGamepadInternal() {}

void GetMachineID(char *szIopImageName) {
	CRPCClient *pClient;
	CRPCClient *this;
}

static bool LoadModuleBuffer(void *buffer, int length) {
	sceSifDmaData sd;
	char *ioppt;
}

static uint32 GetCRC(char *buffer, int size, char *skipme, int skipsize) {
	uint32 crcval;
}

CPS2Controller* CPS2Controller::CPS2Controller(uint8 port, uint8 slot) {
	scePad2SocketParam socketParam;
}

void CPS2Controller::~CPS2Controller(int __in_chrg) {
	u_char profile;
	unsigned char motorData[2];
	CPS2Waveform *this;
}

bool CPS2Controller::SetForceEffect(EForceHandle eHandle, GAMEPAD_EFFECT &effect) {
	CPS2Waveform *this;
	CPS2Waveform *this;
}

bool CPS2Controller::GetTopology(uint8 *topology) {}

void CPS2Controller::GetSticksWithCircleDeadZone(int x, int y, float &stickX, float &stickY) {
	float fX;
	float fY;
	float length;
	float tX;
	float tY;
	MAreal x;
	MAreal x;
}

void CPS2Controller::GetSticksWithCrossDeadZone(int x, int y, float &stickX, float &stickY) {}

float CPS2Controller::STICK_DEADZONE(float v, float deadZone) {
	MAreal y;
}

uint8 CPS2Controller::BUTTON_DEADZONE(uint8 v) {
	uint nv;
}

bool CMemoryUnitPS2::IsBusy() {}

bool CMemoryUnitPS2::IsPresent() {}

bool CMemoryUnitPS2::IsFormatted() {}

bool CMemoryUnitPS2::HasChanged() {}

void CMemoryUnitPS2::ClearChanged() {}

bool CMemoryUnitPS2::GetResult() {}

float CMemoryUnitPS2::GetUsage() {}

uint32 CMemoryUnitPS2::GetBlockSize() {}

uint32 CMemoryUnitPS2::GetBlocksFree() {}

MU_ERROR CMemoryUnitPS2::GetLastError() {}

void CMemoryUnitPS2::FindNextFileClose(RI_HMUFILE &handle) {}

void CMemoryUnitPS2::FindNextDirectoryClose(RI_HMUFILE &handle) {}

void CMemoryUnitPS2::MAKETIME(MUTime &out, sceMcStDateTime &in) {}

void CMemoryUnitPS2::STR2UTF16(UTF16 *out, char *in) {}

CMUSynchronous* CMUSynchronous::CMUSynchronous(CMemoryUnitPS2 *pSys, int port, int slot) {
	CMUAccess *this;
}

int CMUSynchronous::GetResult() {}

bool CMUSynchronous::IsBusy() {}

CMUAsynchronous* CMUAsynchronous::CMUAsynchronous(CMemoryUnitPS2 *pSys, int port, int slot) {
	CMUAccess *this;
}

bool CMUAsynchronous::IsBusy() {}

CMemoryUnitPS2* CMemoryUnitPS2::CMemoryUnitPS2() {
	IMemoryUnitProtectionPS2 *this;
	IMemoryUnitPS2 *this;
	IMemoryUnit *this;
	IInterface *this;
}

void CMemoryUnitPS2::~CMemoryUnitPS2(int __in_chrg) {
	IMemoryUnitProtectionPS2 *this;
	IMemoryUnitPS2 *this;
	IMemoryUnit *this;
	IInterface *this;
}

void CMemoryUnitPS2::Release() {
	int cmds;
	int rslt;
}

uint32 CMemoryUnitPS2::BytesFree() {}

RI_HMUFILE CMemoryUnitPS2::FindFirstDirectory(MUEntry &info) {
	RI_HMUFILE handle;
}

bool CMemoryUnitPS2::ReadFile(char *szFilename, void *pData, uint32 length) {
	char filename[64];
	int res;
}

bool CMemoryUnitPS2::WriteFile(char *szFilename, void *pData, uint32 length) {
	char filename[64];
	int res;
}

bool CMemoryUnitPS2::RenameFile(char *pOldName, char *pNewName) {
	char filename[64];
	int res;
}

bool CMemoryUnitPS2::Format() {
	int res;
}

bool CMemoryUnitPS2::CheckCompletionState() {
	int ret;
	int cmd;
	int rslt;
}

void CMemoryUnitPS2::InvalidateDirectory() {}

bool CMemoryUnitPS2::Error() {
	MU_ERROR err;
}

int CMemoryUnitPS2::WaitForIdle() {}

void CMemoryUnitPS2::ProcessDirectoryListing() {
	int i;
}

bool CMemoryUnitPS2::SetDirectory(char *szDirectory) {
	CMemoryUnitPS2 *this;
}

bool CMemoryUnitPS2::SetDirectory(char *szProductCode, char *szDirectory) {
	CMemoryUnitPS2 *this;
}

void CMemoryUnitPS2::SetCopyProtection(bool bProtected) {}

uint32 CMemoryUnitPS2::CalcSpaceRequired(uint32 nFiles, uint32 dataSize) {
	uint32 clusters;
}

uint32 CMemoryUnitPS2::CalcFileSize(uint32 dataSize) {
	uint32 clusters;
}

uint32 CMemoryUnitPS2::GetFreeEntries() {}

bool CMemoryUnitPS2::GetDir(char *szSearch, int index, int count, sceMcTblGetDir *listing) {
	int retry;
}

int CMUAsynchronous::ReadFile(char *szFilename, void *pData, uint32 length) {
	int retry;
}

int CMUAsynchronous::WriteFile(char *szFilename, void *pData, uint32 length) {
	int retry;
}

int CMUAsynchronous::RenameFile(char *szOldName, char *szNewName) {
	int retry;
}

int CMUAsynchronous::DeleteFile(char *szFilename) {
	int retry;
}

int CMUAsynchronous::Format() {
	int retry;
}

int CMUAsynchronous::GetResult() {}

int CMUSynchronous::ReadFile(char *szFilename, void *pData, uint32 length) {
	int retry;
	int cmd;
	int read;
}

int CMUSynchronous::RenameFile(char *szOldName, char *szNewName) {
	int retry;
	int cmd;
}

int CMUSynchronous::DeleteFile(char *szFilename) {
	int retry;
	int cmd;
}

int CMUSynchronous::Format() {
	int retry;
	int cmd;
}

int CMUSynchronous::Update() {}

void void hamster::DeleteSingletonObjectVar<IMemoryUnit>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IMemoryUnit *p;
	IMemoryUnit *pPointer;
	ECageType eCage;
	IMemoryUnit *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CGamepad>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CGamepad *p;
	CGamepad *pPointer;
	ECageType eCage;
	CGamepad *ptr;
	ECageType eCage;
	CGamepad *this;
	CGamepad *this;
}

creator_function_return_type hamster::CHamsterObjectCreator<CGamepad, CGamepad>::Create() {
	int i;
}

creator_function_return_type hamster::CHamsterObjectCreator<CMemoryUnitPS2, IMemoryUnit>::Create() {}

void _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_Devices_Source_Devices.cpp9Daaaa() {}
