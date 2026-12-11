// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_INPUTOUTPUT_MUSICCONTROL_LIFENODE_MUSICCONTROL_H
#define PROJECTS_DRIVER4_LIFE_NODES_INPUTOUTPUT_MUSICCONTROL_LIFENODE_MUSICCONTROL_H

extern __vtbl_ptr_type CLifeNode_MusicControl virtual table[19];
extern CFactory<CLifeNode_MusicControl,EFactoryType_LifeNode_MusicControl,ECageType_MissionNodes_Small> factorytype_LifeNode_MusicControl;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CLifeNode_MusicControl::~CLifeNode_MusicControl(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_MusicControl, ILifeNode, 38>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_MusicControl_LifeNode_MusicControl.cppmDaaaa();

#endif // PROJECTS_DRIVER4_LIFE_NODES_INPUTOUTPUT_MUSICCONTROL_LIFENODE_MUSICCONTROL_H
