// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MEMORYCARD_PS2_AUTOSAVEHANDLERPS2_H
#define PROJECTS_DRIVER4_MEMORYCARD_PS2_AUTOSAVEHANDLERPS2_H

enum EAutoSaveHandlerStatus {
	EAutoSaveHandlerStatus_Idle = 0,
	EAutoSaveHandlerStatus_Error = 1,
	EAutoSaveHandlerStatus_Busy = 2
};

enum EAutoSaveType {
	EAutoSaveType_Settings = 0,
	EAutoSaveType_All = 1
};

// warning: multiple differing types with the same name (enum constant not equal)
enum EState {
	EState_Idle = 0,
	EState_AutoSave = 1,
	EState_Save = 2,
	EState_Saving = 3,
	EState_Saved = 4,
	EState_Done = 5,
	EState_Error = 6
};

struct CAutoPtr<IAutoSave,int> {
	IAutoSave *m_pPointer;
	
	CAutoPtr<IAutoSave,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IAutoSave,int>& operator=();
	IAutoSave* operator->();
	IAutoSave* operator IAutoSave *();
	bool operator<();
};

struct CAutoSaveHandler : CMemoryUnitBase {
private:
	CAutoPtr<IAutoSave,int> m_piAS;
	EState m_eState;
	EAutoSaveType m_eQueuedType;
	SFileData m_sFileData[2];
	uint32 m_nFileData;
	int m_iBusyCounter;
	int m_iErrorCounter;
	bool m_bAutoSaveQueued;
	
public:
	CAutoSaveHandler& operator=();
	CAutoSaveHandler();
	CAutoSaveHandler();
	/* vtable[1] */ virtual CAutoSaveHandler(CAutoSaveHandler*, int, void);
	void Step();
	bool RequestAutoSave(EAutoSaveType eType);
	EAutoSaveHandlerStatus GetAutoSaveStatus();
};

extern __vtbl_ptr_type CAutoSaveHandler virtual table[3];
extern CSingleton<CAutoSaveHandler,ESingletonType_AutoSaveHandler,ECageType_End> singleton_AutoSaveHandler;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CAutoSaveHandler::~CAutoSaveHandler(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CAutoSaveHandler, CAutoSaveHandler>::Create();
void _GLOBAL_$I$z__Projects_Driver4_MemoryCard_Ps2_AutoSaveHandlerPS2.cpputaaaa();

#endif // PROJECTS_DRIVER4_MEMORYCARD_PS2_AUTOSAVEHANDLERPS2_H
