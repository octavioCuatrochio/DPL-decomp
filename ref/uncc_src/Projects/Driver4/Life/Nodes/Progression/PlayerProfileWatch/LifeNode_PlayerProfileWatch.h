// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_PROGRESSION_PLAYERPROFILEWATCH_LIFENODE_PLAYERPROFILEWATCH_H
#define PROJECTS_DRIVER4_LIFE_NODES_PROGRESSION_PLAYERPROFILEWATCH_LIFENODE_PLAYERPROFILEWATCH_H

extern __vtbl_ptr_type CLifeNode_PlayerProfileWatch virtual table[19];
extern CFactory<CLifeNode_PlayerProfileWatch,EFactoryType_LifeNode_PlayerProfileWatch,ECageType_MissionNodes_Small> factorytype_lifenode_PlayerProfileWatch;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
void CLifeNode_PlayerProfileWatch::~CLifeNode_PlayerProfileWatch(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_PlayerProfileWatch, ILifeNode, 38>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Progression_PlayerProfileWatch_LifeNode_PlayerProfileWatch.cppiAaaaa();

#endif // PROJECTS_DRIVER4_LIFE_NODES_PROGRESSION_PLAYERPROFILEWATCH_LIFENODE_PLAYERPROFILEWATCH_H
