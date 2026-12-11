// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_GAMESTATE_CSTATE_SPOOLING_H
#define PROJECTS_DRIVER4_GAMESTATE_CSTATE_SPOOLING_H

extern __vtbl_ptr_type CState_Spooling virtual table[16];
extern CSingleton<CState_Spooling,EStateType_Spooling,ECageType_End> g_cState_Spooling;
extern bool boost::mpl::bool_<true>::value;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

creator_function_return_type hamster::CHamsterObjectCreator<CState_Spooling, IState>::Create();
void CState_Spooling::~CState_Spooling(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_GameState_CState_Spooling.cppxRaaaa();

#endif // PROJECTS_DRIVER4_GAMESTATE_CSTATE_SPOOLING_H
