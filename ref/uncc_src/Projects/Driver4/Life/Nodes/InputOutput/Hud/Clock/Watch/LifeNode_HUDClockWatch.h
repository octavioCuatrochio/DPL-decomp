// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_INPUTOUTPUT_HUD_CLOCK_WATCH_LIFENODE_HUDCLOCKWATCH_H
#define PROJECTS_DRIVER4_LIFE_NODES_INPUTOUTPUT_HUD_CLOCK_WATCH_LIFENODE_HUDCLOCKWATCH_H

extern __vtbl_ptr_type CLifeNode_HUDClockWatch virtual table[19];
extern CFactory<CLifeNode_HUDClockWatch,EFactoryType_LifeNode_HUDClockWatch,ECageType_MissionNodes_Small> factorytype_lifenode_HUDClockWatch;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
void CLifeNode_HUDClockWatch::~CLifeNode_HUDClockWatch(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_HUDClockWatch, ILifeNode, 38>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_Hud_Clock_Watch_LifeNode_HUDClockWatch.cpppHaaaa();

#endif // PROJECTS_DRIVER4_LIFE_NODES_INPUTOUTPUT_HUD_CLOCK_WATCH_LIFENODE_HUDCLOCKWATCH_H
