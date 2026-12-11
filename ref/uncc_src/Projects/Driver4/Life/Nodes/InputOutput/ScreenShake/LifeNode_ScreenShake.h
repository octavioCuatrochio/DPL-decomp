// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_INPUTOUTPUT_SCREENSHAKE_LIFENODE_SCREENSHAKE_H
#define PROJECTS_DRIVER4_LIFE_NODES_INPUTOUTPUT_SCREENSHAKE_LIFENODE_SCREENSHAKE_H

extern __vtbl_ptr_type CLifeNode_ScreenShake virtual table[19];
extern CFactory<CLifeNode_ScreenShake,EFactoryType_LifeNode_ScreenShake,ECageType_MissionNodes_Small> factorytype_lifenode_ScreenShake;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
void CLifeNode_ScreenShake::~CLifeNode_ScreenShake(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_ScreenShake, ILifeNode, 38>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_ScreenShake_LifeNode_ScreenShake.cppczaaaa();

#endif // PROJECTS_DRIVER4_LIFE_NODES_INPUTOUTPUT_SCREENSHAKE_LIFENODE_SCREENSHAKE_H
