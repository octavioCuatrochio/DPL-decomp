// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_CHARACTER_PATH_ATTACK_CHARACTERPATHATTACKNODE_H
#define PROJECTS_DRIVER4_LIFE_NODES_CHARACTER_PATH_ATTACK_CHARACTERPATHATTACKNODE_H

extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern __vtbl_ptr_type Life::Node::Character::PathAttack::Class::Life::Actor::Character::PhysicsObjectTypesCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::PathAttack::Class::Life::Actor::Character::HeadingChangePerGameStepCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::PathAttack::Class::Life::Actor::Character::HeadingCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::PathAttack::Class::Life::Actor::Character::TargetInaccuracyCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::PathAttack::Class::Life::Actor::Character::TargetPositionCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::PathAttack::Class::Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::PathAttack::Class::Life::Actor::Character::ConstrainPositionChangeCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::PathAttack::Class::Life::Actor::Character::PositionChangePerGameStepCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::PathAttack::Class::Life::Actor::Character::PositionCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::PathAttack::Class virtual table[19];
extern CFactory<Life::Node::Character::PathAttack::Class,EFactoryType_CharacterPathAttackLifeNode,ECageType_MissionNodes_Medium> Life::Node::Character::PathAttack::factory;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

void Life::Node::Character::PathAttack::getAttackPosition(Enum distanceMode, MAv4 &actorCharacterPosition, MAv4 &attackActorCharacterPosition, Class &actorPath, Class &actorPathSection, MAv4 &returnAttackPosition, float &returnAttackActorPathParameter);
SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node();
FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
deleter_node*& ri_detail::singleton::deleter_list_begin();
float Life::Node::Character::PathAttack::randomDelayDistanceSquared(HamsterRandomClass &hamsterRandom);
void Life::Node::Character::PathAttack::Class::~Class(int __in_chrg);
void ri::singleton<SLifeEventDebugging>::destroy_node();
creator_function_return_type hamster::CCagedObjectCreator<Life::Node::Character::PathAttack::Class, ILifeNode, 39>::Create();
void ri_detail::singleton::delete_all();
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();
void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Character_Path_Attack_CharacterPathAttackNode.cpphFaaaa();

#endif // PROJECTS_DRIVER4_LIFE_NODES_CHARACTER_PATH_ATTACK_CHARACTERPATHATTACKNODE_H
