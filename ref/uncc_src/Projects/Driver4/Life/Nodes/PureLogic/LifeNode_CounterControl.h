// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_PURELOGIC_LIFENODE_COUNTERCONTROL_H
#define PROJECTS_DRIVER4_LIFE_NODES_PURELOGIC_LIFENODE_COUNTERCONTROL_H

extern __vtbl_ptr_type CLifeNode_CounterControl virtual table[19];
extern CFactory<CLifeNode_CounterControl,EFactoryType_LifeNode_CounterControl,ECageType_MissionNodes_Small> factory_lifenode_countercontrol;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
void CLifeNode_CounterControl::~CLifeNode_CounterControl(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_CounterControl, ILifeNode, 38>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_PureLogic_LifeNode_CounterControl.cppROaaaa();

#endif // PROJECTS_DRIVER4_LIFE_NODES_PURELOGIC_LIFENODE_COUNTERCONTROL_H
