// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_ACTORCONTROL_TRAINMOVE_LIFENODE_TRAINMOVE_H
#define PROJECTS_DRIVER4_LIFE_NODES_ACTORCONTROL_TRAINMOVE_LIFENODE_TRAINMOVE_H

extern __vtbl_ptr_type CLifeNode_TrainMove virtual table[19];
extern CFactory<CLifeNode_TrainMove,EFactoryType_LifeNode_TrainMove,ECageType_MissionNodes_Small> factorytype_lifenode_TrainMove;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
void CLifeNode_TrainMove::~CLifeNode_TrainMove(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_TrainMove, ILifeNode, 38>::Create();
void _GLOBAL_$I$DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_ActorControl_TrainMove_LifeNode_TrainMove.cppDCaaaa();

#endif // PROJECTS_DRIVER4_LIFE_NODES_ACTORCONTROL_TRAINMOVE_LIFENODE_TRAINMOVE_H
