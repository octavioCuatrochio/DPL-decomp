// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_CHARACTER_GETOUTOFVEHICLE_CHARACTERGETOUTOFVEHICLENODE_H
#define PROJECTS_DRIVER4_LIFE_NODES_CHARACTER_GETOUTOFVEHICLE_CHARACTERGETOUTOFVEHICLENODE_H

struct CAutoPtr<CLifeActor_Marker,int> {
	CLifeActor_Marker *m_pPointer;
	
	CAutoPtr<CLifeActor_Marker,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CLifeActor_Marker,int>& operator=();
	CLifeActor_Marker* operator->();
	CLifeActor_Marker* operator CLifeActor_Marker *();
	bool operator<();
};

extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern __vtbl_ptr_type Life::Node::Character::GetOutOfVehicle::Class::Life::Actor::Character::VehicleDoorCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::GetOutOfVehicle::Class::Life::Actor::Character::VehiclePtrCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::GetOutOfVehicle::Class::Life::Actor::Character::HeadingChangePerGameStepCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::GetOutOfVehicle::Class::Life::Actor::Character::HeadingCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::GetOutOfVehicle::Class::Life::Actor::Character::ConstrainPositionChangeCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::GetOutOfVehicle::Class::Life::Actor::Character::PositionChangePerGameStepCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::GetOutOfVehicle::Class::Life::Actor::Character::PositionCallBackClass virtual table[3];
extern __vtbl_ptr_type Life::Node::Character::GetOutOfVehicle::Class virtual table[19];
extern CFactory<Life::Node::Character::GetOutOfVehicle::Class,EFactoryType_CharacterGetOutOfVehicleLifeNode,ECageType_MissionNodes_Medium> Life::Node::Character::GetOutOfVehicle::factory;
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
void Life::Node::Character::GetOutOfVehicle::Class::~Class(int __in_chrg);
void ri::singleton<SLifeEventDebugging>::destroy_node();
creator_function_return_type hamster::CCagedObjectCreator<Life::Node::Character::GetOutOfVehicle::Class, ILifeNode, 39>::Create();
void ri_detail::singleton::delete_all();
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();
void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Character_GetOutOfVehicle_CharacterGetOutOfVehicleNode.cppZNaaaa();

#endif // PROJECTS_DRIVER4_LIFE_NODES_CHARACTER_GETOUTOFVEHICLE_CHARACTERGETOUTOFVEHICLENODE_H
