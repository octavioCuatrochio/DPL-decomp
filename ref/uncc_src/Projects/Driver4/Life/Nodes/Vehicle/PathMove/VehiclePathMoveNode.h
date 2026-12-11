// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_VEHICLE_PATHMOVE_VEHICLEPATHMOVENODE_H
#define PROJECTS_DRIVER4_LIFE_NODES_VEHICLE_PATHMOVE_VEHICLEPATHMOVENODE_H

struct CAutoPtr<const Life::Actor::Path::Class,int> {
	Class *m_pPointer;
	
	CAutoPtr<const Life::Actor::Path::Class,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const Life::Actor::Path::Class,int>& operator=();
	Class* operator->();
	Class* operator Life::Actor::Path::Class *();
	bool operator<();
};

extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type Life::Node::Vehicle::PathMove::Class virtual table[19];
extern CFactory<Life::Node::Vehicle::PathMove::Class,EFactoryType_VehiclePathMoveLifeNode,ECageType_MissionNodes_Medium> Life::Node::Vehicle::PathMove::factory;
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
creator_function_return_type hamster::CCagedObjectCreator<Life::Node::Vehicle::PathMove::Class, ILifeNode, 39>::Create();
deleter_node*& ri_detail::singleton::deleter_list_begin();
void Life::Node::Vehicle::PathMove::Class::~Class(int __in_chrg);
void ri::singleton<SLifeEventDebugging>::destroy_node();
void ri_detail::singleton::delete_all();
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();
void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Vehicle_PathMove_VehiclePathMoveNode.cppnwaaaa();

#endif // PROJECTS_DRIVER4_LIFE_NODES_VEHICLE_PATHMOVE_VEHICLEPATHMOVENODE_H
