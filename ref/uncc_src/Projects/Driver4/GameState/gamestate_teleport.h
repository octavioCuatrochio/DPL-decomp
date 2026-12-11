// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_GAMESTATE_GAMESTATE_TELEPORT_H
#define PROJECTS_DRIVER4_GAMESTATE_GAMESTATE_TELEPORT_H

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type CGameState_Teleport virtual table[12];
extern __vtbl_ptr_type wipe::fade_from_colour virtual table[5];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<CGameState_Teleport,EStateType_Teleport,ECageType_End> state_teleport;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern size_t boost::mpl::size_t<2>::value;

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
fade_from_colour* hamster::CManualPtrImpl::ptr<wipe::fade_from_colour>::type CWipeManager::AddWipe<wipe::fade_from_colour>(fade_from_colour &val, EAddWipe eAddType, bool bSpeedDependent);
void wipe::fade_from_colour::~fade_from_colour(int __in_chrg);
void CGameState_Teleport::~CGameState_Teleport(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CGameState_Teleport, IState>::Create();
void _GLOBAL_$I$z__Projects_Driver4_GameState_gamestate_teleport.cpp2Haaaa();

#endif // PROJECTS_DRIVER4_GAMESTATE_GAMESTATE_TELEPORT_H
