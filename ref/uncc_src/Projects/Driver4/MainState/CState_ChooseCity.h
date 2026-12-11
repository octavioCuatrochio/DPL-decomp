// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MAINSTATE_CSTATE_CHOOSECITY_H
#define PROJECTS_DRIVER4_MAINSTATE_CSTATE_CHOOSECITY_H

extern __vtbl_ptr_type CState_ChooseCity::IUserCommand virtual table[4];
extern __vtbl_ptr_type CState_ChooseCity::IAttractMode virtual table[3];
extern __vtbl_ptr_type CState_ChooseCity virtual table[9];
extern CSingleton<CState_ChooseCity,EStateType_ChooseCity,ECageType_End> singleton_State_ChooseCity;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type CAttractModeTimer virtual table[4];
extern __vtbl_ptr_type IInterface virtual table[3];

void CState_ChooseCity::~CState_ChooseCity(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CState_ChooseCity, IState>::Create();
void CAttractModeTimer::~CAttractModeTimer(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_MainState_CState_ChooseCity.cppTIaaaa();

#endif // PROJECTS_DRIVER4_MAINSTATE_CSTATE_CHOOSECITY_H
