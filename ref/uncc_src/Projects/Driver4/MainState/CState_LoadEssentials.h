// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MAINSTATE_CSTATE_LOADESSENTIALS_H
#define PROJECTS_DRIVER4_MAINSTATE_CSTATE_LOADESSENTIALS_H

extern __vtbl_ptr_type CState_LoadEssentials virtual table[9];
extern CSingleton<CState_LoadEssentials,EStateType_LoadEssentials,ECageType_End> singleton_State_LoadEssentials;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CState_LoadEssentials::~CState_LoadEssentials(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CState_LoadEssentials, IState>::Create();
void _GLOBAL_$I$z__Projects_Driver4_MainState_CState_LoadEssentials.cppSHaaaa();

#endif // PROJECTS_DRIVER4_MAINSTATE_CSTATE_LOADESSENTIALS_H
