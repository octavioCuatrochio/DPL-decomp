// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_ACTORCONTROL_ACTORSET_LIFENODE_ACTORSET_H
#define PROJECTS_DRIVER4_LIFE_NODES_ACTORCONTROL_ACTORSET_LIFENODE_ACTORSET_H

extern __vtbl_ptr_type CLifeNode_ActorSet virtual table[19];
extern CFactory<CLifeNode_ActorSet,EFactoryType_LifeNode_ActorSet,ECageType_MissionNodes_Small> factorytype_lifenode_ActorSet;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CLifeNode_ActorSet::~CLifeNode_ActorSet(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_ActorSet, ILifeNode, 38>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ActorControl_ActorSet_LifeNode_ActorSet.cppjxaaaa();

#endif // PROJECTS_DRIVER4_LIFE_NODES_ACTORCONTROL_ACTORSET_LIFENODE_ACTORSET_H
