// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MEMORYCARD_PS2_CAUTOSAVEPS2_H
#define PROJECTS_DRIVER4_MEMORYCARD_PS2_CAUTOSAVEPS2_H

struct MUEntry {
	char szFilename[260];
	char szDisplayname[32];
	short unsigned int utfDisplayname[32];
	uint32 size;
	uint32 attributes;
	MUTime created;
	MUTime modified;
	
	MUEntry& operator=();
	MUEntry();
	MUEntry();
	bool operator==(MUEntry &rhs);
};

enum EAutoSaveStatus {
	eAutoSaveStatus_Searching = 0,
	eAutoSaveStatus_Found = 1,
	eAutoSaveStatus_NotFound = 2
};

struct IAutoSave : IInterface {
	IAutoSave& operator=();
	IAutoSave();
	IAutoSave();
	/* vtable[1] */ virtual IAutoSave(IAutoSave*, int, void);
	/* vtable[2] */ virtual void SetAutoSaveFile();
	/* vtable[3] */ virtual void SetAutoSaveFile();
	/* vtable[4] */ virtual char* GetAutoSaveDirectory();
	/* vtable[5] */ virtual bool IsAutoSaveEnabled();
	/* vtable[6] */ virtual void ScanForAutoSaveFile();
	/* vtable[7] */ virtual EAutoSaveStatus GetAutoSaveFileStatus();
	/* vtable[8] */ virtual UTF16* GetAutoSaveTitle();
	/* vtable[9] */ virtual uint32 GetAutoSaveTitleBreak();
};

extern __vtbl_ptr_type CMUAutoSave virtual table[3];
extern __vtbl_ptr_type CMUAutoSave::IAutoSave virtual table[11];
extern CSingleton<CMUAutoSave,ESingletonType_AutoSave,ECageType_End> singleton_MUAutoSave;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CMUAutoSave::~CMUAutoSave(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CMUAutoSave, IAutoSave>::Create();
void _GLOBAL_$I$z__Projects_Driver4_MemoryCard_Ps2_CAutoSavePS2.cppHGaaaa();

#endif // PROJECTS_DRIVER4_MEMORYCARD_PS2_CAUTOSAVEPS2_H
