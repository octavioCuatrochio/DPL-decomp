// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_GAMESTATE_PS2_CINPUTMAP_PAUSE_PS2_H
#define PROJECTS_DRIVER4_GAMESTATE_PS2_CINPUTMAP_PAUSE_PS2_H

extern __vtbl_ptr_type CInputMap_Pause virtual table[4];
extern CFactory<CInputMap_Pause,EFactoryType_InputMap_Pause,ECageType_InputMaps> factory_InputMap_Pause;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CInputMap_Pause::~CInputMap_Pause(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CInputMap_Pause, IDefineInputMap, 27>::Create();
void _GLOBAL_$I$z__Projects_Driver4_GameState_Ps2_CInputMap_Pause_PS2.cppOOaaaa();

#endif // PROJECTS_DRIVER4_GAMESTATE_PS2_CINPUTMAP_PAUSE_PS2_H
