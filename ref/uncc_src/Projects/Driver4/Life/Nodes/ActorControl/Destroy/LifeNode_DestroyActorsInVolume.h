// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_ACTORCONTROL_DESTROY_LIFENODE_DESTROYACTORSINVOLUME_H
#define PROJECTS_DRIVER4_LIFE_NODES_ACTORCONTROL_DESTROY_LIFENODE_DESTROYACTORSINVOLUME_H

struct QueryGameInterface<IGetPosition> : IGetPosition, IQueryActorInterface {
};

extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern __vtbl_ptr_type CLifeNode_DestroyActorsInVolume virtual table[19];
extern CFactory<CLifeNode_DestroyActorsInVolume,EFactoryType_LifeNode_DestroyActorsInVolume,ECageType_MissionNodes_Small> factorytype_lifenode_DestroyActorsInVolume;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern size_t boost::mpl::size_t<8>::value;
extern SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node();
deleter_node*& ri_detail::singleton::deleter_list_begin();
void CLifeNode_DestroyActorsInVolume::~CLifeNode_DestroyActorsInVolume(int __in_chrg);
void ri::singleton<SLifeEventDebugging>::destroy_node();
creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_DestroyActorsInVolume, ILifeNode, 38>::Create();
void ri_detail::singleton::delete_all();
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();
void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ActorControl_Destroy_LifeNode_DestroyActorsInVolume.cppLLaaaa();

#endif // PROJECTS_DRIVER4_LIFE_NODES_ACTORCONTROL_DESTROY_LIFENODE_DESTROYACTORSINVOLUME_H
