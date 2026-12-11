// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_STATUSCONTROL_H
#define PROJECTS_DRIVER4_LIFE_NODES_STATUSCONTROL_H

extern __vtbl_ptr_type CStatusControlNode virtual table[19];
extern CFactory<CStatusControlNode,EFactoryType_StatusControlNode,ECageType_MissionNodes_Small> factory_statusControlNode;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CStatusControlNode::~CStatusControlNode(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CStatusControlNode, ILifeNode, 38>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_StatusControl.cppsGaaaa();

#endif // PROJECTS_DRIVER4_LIFE_NODES_STATUSCONTROL_H
