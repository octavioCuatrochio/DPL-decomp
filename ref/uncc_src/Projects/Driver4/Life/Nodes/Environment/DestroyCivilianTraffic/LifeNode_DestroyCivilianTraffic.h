// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_ENVIRONMENT_DESTROYCIVILIANTRAFFIC_LIFENODE_DESTROYCIVILIANTRAFFIC_H
#define PROJECTS_DRIVER4_LIFE_NODES_ENVIRONMENT_DESTROYCIVILIANTRAFFIC_LIFENODE_DESTROYCIVILIANTRAFFIC_H

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type CLifeNode_DestroyCivilianTraffic virtual table[19];
extern CFactory<CLifeNode_DestroyCivilianTraffic,EFactoryType_LifeNode_DestroyCivilianTraffic,ECageType_MissionNodes_Small> factorytype_lifenode_DestroyCivilianTraffic;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern size_t boost::mpl::size_t<8>::value;

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
void CLifeNode_DestroyCivilianTraffic::~CLifeNode_DestroyCivilianTraffic(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_DestroyCivilianTraffic, ILifeNode, 38>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Environment_DestroyCivilianTraffic_LifeNode_DestroyCivilianTraffic.cppvxaaaa();

#endif // PROJECTS_DRIVER4_LIFE_NODES_ENVIRONMENT_DESTROYCIVILIANTRAFFIC_LIFENODE_DESTROYCIVILIANTRAFFIC_H
