// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_SCRIPTLIMITS_LIFENODE_MISSIONSTART_H
#define PROJECTS_DRIVER4_LIFE_NODES_SCRIPTLIMITS_LIFENODE_MISSIONSTART_H

extern __vtbl_ptr_type CLifeNode_MissionStart virtual table[19];
extern CFactory<CLifeNode_MissionStart,EFactoryType_LifeNode_MissionStart,ECageType_MissionNodes_Small> factory_missionStartNode;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern size_t boost::mpl::size_t<2>::value;

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
void CLifeNode_MissionStart::~CLifeNode_MissionStart(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_MissionStart, ILifeNode, 38>::Create();
void _GLOBAL_$I$DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_ScriptLimits_LifeNode_MissionStart.cppuFaaaa();

#endif // PROJECTS_DRIVER4_LIFE_NODES_SCRIPTLIMITS_LIFENODE_MISSIONSTART_H
