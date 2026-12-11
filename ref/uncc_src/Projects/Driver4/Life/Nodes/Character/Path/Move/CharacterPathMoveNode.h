// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_CHARACTER_PATH_MOVE_CHARACTERPATHMOVENODE_H
#define PROJECTS_DRIVER4_LIFE_NODES_CHARACTER_PATH_MOVE_CHARACTERPATHMOVENODE_H

extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type Life::Node::Character::PathMove::Class::Life::Actor::Character::PhysicsObjectTypesCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::PathMove::Class::Life::Actor::Character::TargetPositionCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::PathMove::Class::Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::PathMove::Class::Life::Actor::Character::HeadingChangePerGameStepCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::PathMove::Class::Life::Actor::Character::HeadingCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::PathMove::Class::Life::Actor::Character::ConstrainPositionChangeCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::PathMove::Class::Life::Actor::Character::PositionChangePerGameStepCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::PathMove::Class::Life::Actor::Character::PositionCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::PathMove::Class virtual table[19];
extern CFactory<Life::Node::Character::PathMove::Class,EFactoryType_CharacterPathMoveLifeNode,ECageType_MissionNodes_Medium> Life::Node::Character::PathMove::factory;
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
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
deleter_node*& ri_detail::singleton::deleter_list_begin();
void Life::Node::Character::PathMove::Class::~Class(int __in_chrg);
void ri::singleton<SLifeEventDebugging>::destroy_node();
creator_function_return_type hamster::CCagedObjectCreator<Life::Node::Character::PathMove::Class, ILifeNode, 39>::Create();
void ri_detail::singleton::delete_all();
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();
void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Character_Path_Move_CharacterPathMoveNode.cpperaaaa();

#endif // PROJECTS_DRIVER4_LIFE_NODES_CHARACTER_PATH_MOVE_CHARACTERPATHMOVENODE_H
