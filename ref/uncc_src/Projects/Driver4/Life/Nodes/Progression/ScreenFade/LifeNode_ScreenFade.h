// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_PROGRESSION_SCREENFADE_LIFENODE_SCREENFADE_H
#define PROJECTS_DRIVER4_LIFE_NODES_PROGRESSION_SCREENFADE_LIFENODE_SCREENFADE_H

extern int g_ScriptScreenFadeCount;
extern __vtbl_ptr_type fade_node_wipe virtual table[5];
extern __vtbl_ptr_type CLifeNode_ScreenFade virtual table[19];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CFactory<CLifeNode_ScreenFade,EFactoryType_LifeNode_ScreenFade,ECageType_MissionNodes_Small> factorytype_lifenode_ScreenFade;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

fade_node_wipe* hamster::CManualPtrImpl::ptr<fade_node_wipe>::type CWipeManager::AddWipe<fade_node_wipe>(fade_node_wipe &val, EAddWipe eAddType, bool bSpeedDependent);
void CLifeNode_ScreenFade::~CLifeNode_ScreenFade(int __in_chrg);
void fade_node_wipe::~fade_node_wipe(int __in_chrg);
fade_node_wipe* hamster::CManualPtrImpl::ptr<fade_node_wipe>::type CWipeManager::AddSpeedDependentWipe<fade_node_wipe>(fade_node_wipe &val, EAddWipe eAddType);
creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_ScreenFade, ILifeNode, 38>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Progression_ScreenFade_LifeNode_ScreenFade.cppJFaaaa();

#endif // PROJECTS_DRIVER4_LIFE_NODES_PROGRESSION_SCREENFADE_LIFENODE_SCREENFADE_H
