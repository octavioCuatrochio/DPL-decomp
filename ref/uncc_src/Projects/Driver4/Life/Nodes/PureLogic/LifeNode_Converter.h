// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_PURELOGIC_LIFENODE_CONVERTER_H
#define PROJECTS_DRIVER4_LIFE_NODES_PURELOGIC_LIFENODE_CONVERTER_H

extern __vtbl_ptr_type CLifeNode_Converter virtual table[19];
extern CFactory<CLifeNode_Converter,EFactoryType_LifeNode_Converter,ECageType_MissionNodes_Small> factory_lifenode_converter;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CLifeNode_Converter::~CLifeNode_Converter(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_Converter, ILifeNode, 38>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_PureLogic_LifeNode_Converter.cpp5Eaaaa();

#endif // PROJECTS_DRIVER4_LIFE_NODES_PURELOGIC_LIFENODE_CONVERTER_H
