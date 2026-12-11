// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_ACTORCONTROL_PROPS_PROPCONTROL_LIFENODE_PROPCONTROL_H
#define PROJECTS_DRIVER4_LIFE_NODES_ACTORCONTROL_PROPS_PROPCONTROL_LIFENODE_PROPCONTROL_H

extern __vtbl_ptr_type CLifeNode_PropControl virtual table[19];
extern CFactory<CLifeNode_PropControl,EFactoryType_LifeNode_PropControl,ECageType_MissionNodes_Small> factorytype_lifenode_PropControl;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
void CLifeNode_PropControl::~CLifeNode_PropControl(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_PropControl, ILifeNode, 38>::Create();
void _GLOBAL_$I$DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_ActorControl_Props_PropControl_LifeNode_PropControl.cppYsaaaa();

#endif // PROJECTS_DRIVER4_LIFE_NODES_ACTORCONTROL_PROPS_PROPCONTROL_LIFENODE_PROPCONTROL_H
