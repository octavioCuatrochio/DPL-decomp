// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MAINSTATE_CSTATE_FRONTENDLOADER_H
#define PROJECTS_DRIVER4_MAINSTATE_CSTATE_FRONTENDLOADER_H

extern __vtbl_ptr_type CState_FrontendLoader virtual table[9];
extern CSingleton<CState_FrontendLoader,EStateType_FrontendLoader,ECageType_End> singleton_State_FrontendLoader;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CState_FrontendLoader::~CState_FrontendLoader(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CState_FrontendLoader, IState>::Create();
void _GLOBAL_$I$z__Projects_Driver4_MainState_CState_FrontendLoader.cpp5zaaaa();

#endif // PROJECTS_DRIVER4_MAINSTATE_CSTATE_FRONTENDLOADER_H
