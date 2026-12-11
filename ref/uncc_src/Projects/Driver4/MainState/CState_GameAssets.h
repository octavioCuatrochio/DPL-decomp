// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MAINSTATE_CSTATE_GAMEASSETS_H
#define PROJECTS_DRIVER4_MAINSTATE_CSTATE_GAMEASSETS_H

extern __vtbl_ptr_type CState_GameAssets::IMovieCompletion virtual table[4];
extern __vtbl_ptr_type CState_GameAssets virtual table[11];
extern CSingleton<CState_GameAssets,EStateType_GameAssets,ECageType_End> singleton_State_GameAssets;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CState_GameAssets::~CState_GameAssets(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CState_GameAssets, IState>::Create();
void _GLOBAL_$I$z__Projects_Driver4_MainState_CState_GameAssets.cppUBaaaa();

#endif // PROJECTS_DRIVER4_MAINSTATE_CSTATE_GAMEASSETS_H
