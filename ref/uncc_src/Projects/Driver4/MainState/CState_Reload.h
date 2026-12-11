// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MAINSTATE_CSTATE_RELOAD_H
#define PROJECTS_DRIVER4_MAINSTATE_CSTATE_RELOAD_H

extern uint32 gReloadLevel;
extern CSingleton<CState_Reload,EStateType_Reload,ECageType_End> singleton_State_Reload;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type CState_Reload virtual table[9];
extern __vtbl_ptr_type IInterface virtual table[3];

creator_function_return_type hamster::CHamsterObjectCreator<CState_Reload, IState>::Create();
void CState_Reload::~CState_Reload(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_MainState_CState_Reload.cppxAaaaa();

#endif // PROJECTS_DRIVER4_MAINSTATE_CSTATE_RELOAD_H
