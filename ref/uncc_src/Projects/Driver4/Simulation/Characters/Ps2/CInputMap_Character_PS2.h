// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_CHARACTERS_PS2_CINPUTMAP_CHARACTER_PS2_H
#define PROJECTS_DRIVER4_SIMULATION_CHARACTERS_PS2_CINPUTMAP_CHARACTER_PS2_H

extern __vtbl_ptr_type CInputMap_Character virtual table[4];
extern CFactory<CInputMap_Character,EFactoryType_InputMap_Character,ECageType_InputMaps> factory_InputMap_Character;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CInputMap_Character::~CInputMap_Character(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CInputMap_Character, IDefineInputMap, 27>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_Ps2_CInputMap_Character_PS2.cppbzaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_CHARACTERS_PS2_CINPUTMAP_CHARACTER_PS2_H
