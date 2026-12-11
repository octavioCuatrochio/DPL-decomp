// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_PROGRESSION_PLAYERPROFILECONTROL_LIFENODE_PLAYERPROFILECONTROL_H
#define PROJECTS_DRIVER4_LIFE_NODES_PROGRESSION_PLAYERPROFILECONTROL_LIFENODE_PLAYERPROFILECONTROL_H

extern __vtbl_ptr_type CLifeNode_PlayerProfileControl virtual table[19];
extern CFactory<CLifeNode_PlayerProfileControl,EFactoryType_LifeNode_PlayerProfileControl,ECageType_MissionNodes_Small> factorytype_lifenode_PlayerProfileControl;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
void CLifeNode_PlayerProfileControl::~CLifeNode_PlayerProfileControl(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_PlayerProfileControl, ILifeNode, 38>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Progression_PlayerProfileControl_LifeNode_PlayerProfileControl.cppHFaaaa();

#endif // PROJECTS_DRIVER4_LIFE_NODES_PROGRESSION_PLAYERPROFILECONTROL_LIFENODE_PLAYERPROFILECONTROL_H
