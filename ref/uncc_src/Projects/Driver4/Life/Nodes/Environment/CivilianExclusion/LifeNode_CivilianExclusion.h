// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_ENVIRONMENT_CIVILIANEXCLUSION_LIFENODE_CIVILIANEXCLUSION_H
#define PROJECTS_DRIVER4_LIFE_NODES_ENVIRONMENT_CIVILIANEXCLUSION_LIFENODE_CIVILIANEXCLUSION_H

extern __vtbl_ptr_type CLifeNode_CivilianExclusion virtual table[19];
extern CFactory<CLifeNode_CivilianExclusion,EFactoryType_LifeNode_CivilianExclusion,ECageType_MissionNodes_Medium> factorytype_lifenode_CilvilianExclusion;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
void CLifeNode_CivilianExclusion::~CLifeNode_CivilianExclusion(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_CivilianExclusion, ILifeNode, 39>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Environment_CivilianExclusion_LifeNode_CivilianExclusion.cpp1Haaaa();

#endif // PROJECTS_DRIVER4_LIFE_NODES_ENVIRONMENT_CIVILIANEXCLUSION_LIFENODE_CIVILIANEXCLUSION_H
