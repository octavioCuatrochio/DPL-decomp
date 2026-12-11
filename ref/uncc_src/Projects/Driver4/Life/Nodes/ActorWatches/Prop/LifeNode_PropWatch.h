// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_ACTORWATCHES_PROP_LIFENODE_PROPWATCH_H
#define PROJECTS_DRIVER4_LIFE_NODES_ACTORWATCHES_PROP_LIFENODE_PROPWATCH_H

extern __vtbl_ptr_type CLifeNode_PropWatch virtual table[19];
extern CFactory<CLifeNode_PropWatch,EFactoryType_LifeNode_PropWatch,ECageType_MissionNodes_Small> factorytype_lifenode_PropWatch;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
void CLifeNode_PropWatch::~CLifeNode_PropWatch(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_PropWatch, ILifeNode, 38>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ActorWatches_Prop_LifeNode_PropWatch.cpp0xaaaa();

#endif // PROJECTS_DRIVER4_LIFE_NODES_ACTORWATCHES_PROP_LIFENODE_PROPWATCH_H
