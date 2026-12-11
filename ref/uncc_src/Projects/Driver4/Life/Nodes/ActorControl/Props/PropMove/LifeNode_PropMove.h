// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_ACTORCONTROL_PROPS_PROPMOVE_LIFENODE_PROPMOVE_H
#define PROJECTS_DRIVER4_LIFE_NODES_ACTORCONTROL_PROPS_PROPMOVE_LIFENODE_PROPMOVE_H

extern __vtbl_ptr_type CLifeNode_PropMove virtual table[19];
extern CFactory<CLifeNode_PropMove,EFactoryType_LifeNode_PropMove,ECageType_MissionNodes_Small> factorytype_lifenode_PropMove;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
void CLifeNode_PropMove::~CLifeNode_PropMove(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_PropMove, ILifeNode, 38>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ActorControl_Props_PropMove_LifeNode_PropMove.cpppCaaaa();

#endif // PROJECTS_DRIVER4_LIFE_NODES_ACTORCONTROL_PROPS_PROPMOVE_LIFENODE_PROPMOVE_H
