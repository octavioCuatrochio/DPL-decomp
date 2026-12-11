// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_INPUTMAP_SIMULATIONINPUTMANAGER_H
#define PROJECTS_DRIVER4_SIMULATION_INPUTMAP_SIMULATIONINPUTMANAGER_H

extern CSingleton<SimulationInputManager,ESingletonType_InputManager_Simulation,ECageType_End> inputmanager_simulation;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type SimulationInputManager virtual table[6];
extern __vtbl_ptr_type IInterface virtual table[3];

creator_function_return_type hamster::CHamsterObjectCreator<SimulationInputManager, IInputManager_detail>::Create();
void SimulationInputManager::~SimulationInputManager(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Simulation_InputMap_SimulationInputManager.cpp0Laaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_INPUTMAP_SIMULATIONINPUTMANAGER_H
