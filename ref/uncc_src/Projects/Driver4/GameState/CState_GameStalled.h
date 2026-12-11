// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_GAMESTATE_CSTATE_GAMESTALLED_H
#define PROJECTS_DRIVER4_GAMESTATE_CSTATE_GAMESTALLED_H

extern __vtbl_ptr_type CState_GameStalled virtual table[9];
extern CSingleton<CState_GameStalled,EStateType_GameStalled,ECageType_End> state_gameStalled;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CState_GameStalled::~CState_GameStalled(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CState_GameStalled, IState>::Create();
void _GLOBAL_$I$z__Projects_Driver4_GameState_CState_GameStalled.cpp8Oaaaa();

#endif // PROJECTS_DRIVER4_GAMESTATE_CSTATE_GAMESTALLED_H
