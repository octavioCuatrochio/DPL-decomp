// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_CHARACTER_ATTACK_CHARACTERATTACKNODE_H
#define PROJECTS_DRIVER4_LIFE_NODES_CHARACTER_ATTACK_CHARACTERATTACKNODE_H

struct CAutoPtr<const CLifeActor_Character,int> {
	CLifeActor_Character *m_pPointer;
	
	CAutoPtr<const CLifeActor_Character,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const CLifeActor_Character,int>& operator=();
	CLifeActor_Character* operator->();
	CLifeActor_Character* operator CLifeActor_Character *();
	bool operator<();
};

extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern __vtbl_ptr_type Life::Node::Character::Attack::Class::Life::Actor::Character::TargetInaccuracyCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::Attack::Class::Life::Actor::Character::TargetPositionCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::Attack::Class::Life::Actor::Character::WeaponDrawnCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::Attack::Class::Life::Actor::Character::MeleeCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::Attack::Class::Life::Actor::Character::ShootIfWeaponDrawnCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::Attack::Class::Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::Attack::Class::Life::Actor::Character::CrouchCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::Attack::Class::Life::Actor::Character::PhysicsObjectTypesCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::Attack::Class::Life::Actor::Character::ConstrainPositionChangeCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::Attack::Class::Life::Actor::Character::PositionChangePerGameStepCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::Attack::Class virtual table[19];
extern CFactory<Life::Node::Character::Attack::Class,EFactoryType_CharacterAttackLifeNode,ECageType_MissionNodes_Medium> Life::Node::Character::Attack::factory;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node();
FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
deleter_node*& ri_detail::singleton::deleter_list_begin();
void Life::Node::Character::Attack::Class::~Class(int __in_chrg);
void ri::singleton<SLifeEventDebugging>::destroy_node();
creator_function_return_type hamster::CCagedObjectCreator<Life::Node::Character::Attack::Class, ILifeNode, 39>::Create();
void ri_detail::singleton::delete_all();
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();
void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Character_Attack_CharacterAttackNode.cppLDaaaa();

#endif // PROJECTS_DRIVER4_LIFE_NODES_CHARACTER_ATTACK_CHARACTERATTACKNODE_H
