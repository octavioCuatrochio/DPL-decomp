// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MAINSTATE_CCONTROLLERSTATETREE_H
#define PROJECTS_DRIVER4_MAINSTATE_CCONTROLLERSTATETREE_H

extern __vtbl_ptr_type CControllerStateTree virtual table[16];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<CControllerStateTree,ESingletonType_ControllerStateTree,ECageType_End> singleton_ControllerStateTree;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

CControllerStateTree* CControllerStateTree::CControllerStateTree();
void CControllerStateTree::~CControllerStateTree(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CControllerStateTree, IState>::Create();
void _GLOBAL_$I$z__Projects_Driver4_MainState_CControllerStateTree.cpppKaaaa();

#endif // PROJECTS_DRIVER4_MAINSTATE_CCONTROLLERSTATETREE_H
