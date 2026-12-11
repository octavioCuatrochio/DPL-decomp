// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_INPUTOUTPUT_TUTORIAL_LIFENODE_TUTORIALMESSAGE_H
#define PROJECTS_DRIVER4_LIFE_NODES_INPUTOUTPUT_TUTORIAL_LIFENODE_TUTORIALMESSAGE_H

extern float g_TutorialForcedAlpha;
extern CLifeNode_TutorialMessage *g_TutTextChain;
extern float g_TutSimSpeed;
extern float m_animCounter;
extern float m_animCounter2;
extern float m_animCounter3;
extern bool m_animInc;
extern bool m_animInc2;
extern __vtbl_ptr_type CLifeNode_TutorialMessage::ITimeFrame virtual table[5];
extern __vtbl_ptr_type CLifeNode_TutorialMessage virtual table[19];
extern __vtbl_ptr_type ITimeFrame virtual table[5];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CFactory<CLifeNode_TutorialMessage,EFactoryType_LifeNode_TutorialMessage,ECageType_MissionNodes_Medium> factorytype_lifenode_TutorialMessage;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CLifeNode_TutorialMessage::~CLifeNode_TutorialMessage(int __in_chrg);
void ITimeFrame::~ITimeFrame(int __in_chrg);
void life_node_tutorialText::ResetTutorialTextChain();
void void ri::chain::unlink<ITimeFrame, ri::chain::impl::DefaultGroupId>(link<ITimeFrame,ri::chain::impl::DefaultGroupId> &what);
creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_TutorialMessage, ILifeNode, 39>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_Tutorial_LifeNode_TutorialMessage.cppDJaaaa();

#endif // PROJECTS_DRIVER4_LIFE_NODES_INPUTOUTPUT_TUTORIAL_LIFENODE_TUTORIALMESSAGE_H
