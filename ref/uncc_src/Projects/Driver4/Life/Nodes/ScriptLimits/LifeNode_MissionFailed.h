// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_SCRIPTLIMITS_LIFENODE_MISSIONFAILED_H
#define PROJECTS_DRIVER4_LIFE_NODES_SCRIPTLIMITS_LIFENODE_MISSIONFAILED_H

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type CLifeNode_MissionFailed virtual table[19];
extern __vtbl_ptr_type wipe::fade_from_colour virtual table[5];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CFactory<CLifeNode_MissionFailed,EFactoryType_LifeNode_MissionFailed,ECageType_MissionNodes_Medium> factory_lifenode_missionfailed;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern size_t boost::mpl::size_t<2>::value;

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
fade_from_colour* hamster::CManualPtrImpl::ptr<wipe::fade_from_colour>::type CWipeManager::AddWipe<wipe::fade_from_colour>(fade_from_colour &val, EAddWipe eAddType, bool bSpeedDependent);
void wipe::fade_from_colour::~fade_from_colour(int __in_chrg);
void CLifeNode_MissionFailed::~CLifeNode_MissionFailed(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_MissionFailed, ILifeNode, 39>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ScriptLimits_LifeNode_MissionFailed.cppwyaaaa();

#endif // PROJECTS_DRIVER4_LIFE_NODES_SCRIPTLIMITS_LIFENODE_MISSIONFAILED_H
