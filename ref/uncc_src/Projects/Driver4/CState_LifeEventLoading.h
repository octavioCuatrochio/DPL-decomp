// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_CSTATE_LIFEEVENTLOADING_H
#define PROJECTS_DRIVER4_CSTATE_LIFEEVENTLOADING_H

extern __vtbl_ptr_type CState_LifeEventLoading virtual table[9];
extern CSingleton<CState_LifeEventLoading,EStateType_LifeEventLoading,ECageType_End> state_lifeeventloading;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CState_LifeEventLoading::~CState_LifeEventLoading(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CState_LifeEventLoading, IState>::Create();
void _GLOBAL_$I$z__Projects_Driver4_CState_LifeEventLoading.cppGNaaaa();

#endif // PROJECTS_DRIVER4_CSTATE_LIFEEVENTLOADING_H
