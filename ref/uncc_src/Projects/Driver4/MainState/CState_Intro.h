// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MAINSTATE_CSTATE_INTRO_H
#define PROJECTS_DRIVER4_MAINSTATE_CSTATE_INTRO_H

extern __vtbl_ptr_type CState_Intro virtual table[9];
extern CSingleton<CState_Intro,EStateType_Intro,ECageType_End> state_intro;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CState_Intro::~CState_Intro(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CState_Intro, IState>::Create();
void _GLOBAL_$I$z__Projects_Driver4_MainState_CState_Intro.cppfEaaaa();

#endif // PROJECTS_DRIVER4_MAINSTATE_CSTATE_INTRO_H
