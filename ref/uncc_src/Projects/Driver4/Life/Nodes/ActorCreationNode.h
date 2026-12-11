// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_ACTORCREATIONNODE_H
#define PROJECTS_DRIVER4_LIFE_NODES_ACTORCREATIONNODE_H

enum eNodeFireWire {
	eWire_OldMethod_Used = -2,
	eWire_None = -1,
	eWire_Success = 0,
	eWire_Fail = 1
};

extern __vtbl_ptr_type CActorCreationNode virtual table[19];
extern CFactory<CActorCreationNode,EFactoryType_ActorCreationLifeNode,ECageType_MissionNodes_Small> factory_actorCreationLifeNode;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CActorCreationNode::~CActorCreationNode(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CActorCreationNode, ILifeNode, 38>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ActorCreationNode.cppqFaaaa();

#endif // PROJECTS_DRIVER4_LIFE_NODES_ACTORCREATIONNODE_H
