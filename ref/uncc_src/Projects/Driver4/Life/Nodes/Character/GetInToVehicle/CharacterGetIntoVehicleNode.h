// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_CHARACTER_GETINTOVEHICLE_CHARACTERGETINTOVEHICLENODE_H
#define PROJECTS_DRIVER4_LIFE_NODES_CHARACTER_GETINTOVEHICLE_CHARACTERGETINTOVEHICLENODE_H

struct CAutoPtr<CLifeActor_Vehicle,int> {
	CLifeActor_Vehicle *m_pPointer;
	
	CAutoPtr<CLifeActor_Vehicle,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CLifeActor_Vehicle,int>& operator=();
	CLifeActor_Vehicle* operator->();
	CLifeActor_Vehicle* operator CLifeActor_Vehicle *();
	bool operator<();
};

// warning: multiple differing types with the same name (enum constant not equal)
enum Enum {
	above = 0,
	below = 1,
	numberOf = 2
};

// warning: multiple differing types with the same name (enum constant not equal)
enum Enum {
	above = 0,
	middle = 1,
	below = 2,
	numberOf = 3
};

// warning: multiple differing types with the same name (enum constant not equal)
enum Enum {
	northNorthEast = 0,
	eastNorthEast = 1,
	eastSouthEast = 2,
	southSouthEast = 3,
	southSouthWest = 4,
	westSouthWest = 5,
	westNorthWest = 6,
	northNorthWest = 7,
	numberOf = 8
};

// warning: multiple differing types with the same name (enum constant not equal)
enum Enum {
	lineAAboveB = 0,
	lineABelowB = 1,
	lineBAboveA = 2,
	lineBBelowA = 3,
	numberOf = 4
};

// warning: multiple differing types with the same name (enum constant not equal)
enum Enum {
	A = 0,
	B = 1,
	numberOf = 2
};

extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type Life::Node::Character::GetInToVehicle::Class::Life::Actor::Character::PhysicsObjectTypesCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::GetInToVehicle::Class::Life::Actor::Character::VehicleDoorCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::GetInToVehicle::Class::Life::Actor::Character::VehiclePtrCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::GetInToVehicle::Class::Life::Actor::Character::HeadingChangePerGameStepCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::GetInToVehicle::Class::Life::Actor::Character::HeadingCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::GetInToVehicle::Class::Life::Actor::Character::ConstrainPositionChangeCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::GetInToVehicle::Class::Life::Actor::Character::PositionChangePerGameStepCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::GetInToVehicle::Class::Life::Actor::Character::PositionCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::GetInToVehicle::Class virtual table[19];
extern CFactory<Life::Node::Character::GetInToVehicle::Class,EFactoryType_CharacterGetInToVehicleLifeNode,ECageType_MissionNodes_Medium> Life::Node::Character::GetInToVehicle::factory;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

void Life::Node::Character::GetInToVehicle::wedge(MAv2 &position, float gradient, Enum &returnRelativeToLineA, Enum &returnRelativeToLineB, Enum &returnRelativeToXAxis, Enum &returnRelativeToZAxis, Enum &returnOctant);
float Life::Node::Character::GetInToVehicle::distanceFromBox(MAv2 &position, MAv2 &halfSize);
bool Life::Node::Character::GetInToVehicle::intersects(MAv2 &positionA, MAv2 &positionB, MAv2 &size);
SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node();
FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
deleter_node*& ri_detail::singleton::deleter_list_begin();
Enum Life::Node::Character::GetInToVehicle::Line::fromExtremityPoint(Enum extremityPoint);
void Life::Node::Character::GetInToVehicle::region(MAv2 &position, MAv2 &halfSize, Enum &returnXRegion, Enum &returnZRegion);
void Life::Node::Character::GetInToVehicle::Class::~Class(int __in_chrg);
void ri::singleton<SLifeEventDebugging>::destroy_node();
creator_function_return_type hamster::CCagedObjectCreator<Life::Node::Character::GetInToVehicle::Class, ILifeNode, 39>::Create();
void ri_detail::singleton::delete_all();
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();
void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Character_GetInToVehicle_CharacterGetIntoVehicleNode.cppwFaaaa();

#endif // PROJECTS_DRIVER4_LIFE_NODES_CHARACTER_GETINTOVEHICLE_CHARACTERGETINTOVEHICLENODE_H
