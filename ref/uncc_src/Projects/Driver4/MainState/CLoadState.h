// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MAINSTATE_CLOADSTATE_H
#define PROJECTS_DRIVER4_MAINSTATE_CLOADSTATE_H

extern __vtbl_ptr_type CLoadState virtual table[9];
extern CSingleton<CLoadState,EStateType_Loading,ECageType_End> state_Loading;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CLoadState::~CLoadState(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CLoadState, IState>::Create();
void _GLOBAL_$I$z__Projects_Driver4_MainState_CLoadState.cpptIaaaa();

#endif // PROJECTS_DRIVER4_MAINSTATE_CLOADSTATE_H
