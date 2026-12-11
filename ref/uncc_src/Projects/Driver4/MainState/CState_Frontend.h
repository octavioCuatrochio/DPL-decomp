// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MAINSTATE_CSTATE_FRONTEND_H
#define PROJECTS_DRIVER4_MAINSTATE_CSTATE_FRONTEND_H

extern __vtbl_ptr_type CState_Frontend virtual table[16];
extern __vtbl_ptr_type CState_Frontend::IUserCommand virtual table[4];
extern CSingleton<CState_Frontend,EStateType_Frontend,ECageType_End> singleton_State_Frontend;
extern bool boost::mpl::bool_<true>::value;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CState_Frontend::~CState_Frontend(int __in_chrg);
void void hamster::DeleteSingletonObjectVar<CFrontendMusic>(ESingletonType eSingletonType);
creator_function_return_type hamster::CHamsterObjectCreator<CState_Frontend, IState>::Create();
void _GLOBAL_$I$z__Projects_Driver4_MainState_CState_Frontend.cppyIaaaa();

#endif // PROJECTS_DRIVER4_MAINSTATE_CSTATE_FRONTEND_H
