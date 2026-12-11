// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MEMORYCARD_CSTATE_MULOADSAVEPROFILE_H
#define PROJECTS_DRIVER4_MEMORYCARD_CSTATE_MULOADSAVEPROFILE_H

struct CAutoPtr<IMemoryUnitFlow,int> {
	IMemoryUnitFlow *m_pPointer;
	
	CAutoPtr<IMemoryUnitFlow,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IMemoryUnitFlow,int>& operator=();
	IMemoryUnitFlow* operator->();
	IMemoryUnitFlow* operator IMemoryUnitFlow *();
	bool operator<();
};

extern __vtbl_ptr_type CState_MULoadSaveProfile virtual table[9];
extern CSingleton<CState_MULoadSaveProfile,EStateType_MULoadSaveProfile,ECageType_End> singleton_State_MULoadSaveProfile;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

creator_function_return_type hamster::CHamsterObjectCreator<CState_MULoadSaveProfile, IState>::Create();
void CState_MULoadSaveProfile::~CState_MULoadSaveProfile(int __in_chrg);
void void hamster::DeleteSingletonObjectVar<IMemoryUnitFlow>(ESingletonType eSingletonType);
void _GLOBAL_$I$z__Projects_Driver4_MemoryCard_CState_MULoadSaveProfile.cpprxaaaa();

#endif // PROJECTS_DRIVER4_MEMORYCARD_CSTATE_MULOADSAVEPROFILE_H
