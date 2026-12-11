// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_INPUTMAP_FRONTENDINPUTMANAGER_H
#define PROJECTS_DRIVER4_SIMULATION_INPUTMAP_FRONTENDINPUTMANAGER_H

extern CSingleton<FrontendInputManager,ESingletonType_InputManager_Frontend,ECageType_End> inputmanager_frontend;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type FrontendInputManager virtual table[6];
extern __vtbl_ptr_type IInterface virtual table[3];

creator_function_return_type hamster::CHamsterObjectCreator<FrontendInputManager, IInputManager_detail>::Create();
void FrontendInputManager::~FrontendInputManager(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Simulation_InputMap_FrontendInputManager.cppLKaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_INPUTMAP_FRONTENDINPUTMANAGER_H
