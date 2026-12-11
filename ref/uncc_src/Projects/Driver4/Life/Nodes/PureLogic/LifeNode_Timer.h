// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_PURELOGIC_LIFENODE_TIMER_H
#define PROJECTS_DRIVER4_LIFE_NODES_PURELOGIC_LIFENODE_TIMER_H

extern __vtbl_ptr_type CLifeNode_Timer virtual table[19];
extern CFactory<CLifeNode_Timer,EFactoryType_LifeNode_Timer,ECageType_MissionNodes_Small> factory_timerNode;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CLifeNode_Timer::~CLifeNode_Timer(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_Timer, ILifeNode, 38>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_PureLogic_LifeNode_Timer.cpp3Gaaaa();

#endif // PROJECTS_DRIVER4_LIFE_NODES_PURELOGIC_LIFENODE_TIMER_H
