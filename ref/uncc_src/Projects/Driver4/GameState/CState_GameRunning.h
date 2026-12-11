// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_GAMESTATE_CSTATE_GAMERUNNING_H
#define PROJECTS_DRIVER4_GAMESTATE_CSTATE_GAMERUNNING_H

// warning: multiple differing types with the same name (descriptor not equal)
typedef int32 difference;

// warning: multiple differing types with the same name (descriptor not equal)
struct difference {
private:
	difference difference_;
};

struct CAutoPtr<ILoop,int> {
	CLoop *m_pPointer;
	
	CAutoPtr<ILoop,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ILoop,int>& operator=();
	CLoop* operator->();
	CLoop* operator CLoop *();
	bool operator<();
};

extern bool g_bNewGameRequestCreate;
extern bool g_bMissionFailed;
extern bool g_bGameReloading;
extern bool g_bDisallowPauseMenuOnly;
extern int32 g_nDeadMoneyCount;
extern bool g_bNoController;
extern bool g_bNoContScrFromDeathCam;
extern bool g_bGamePaused;
extern bool g_bFinishJumpToGarage;
extern size_t g_num_initial_characters;
extern bool g_bOverRideAutoZeroCost;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern char ri_detail::temp_string::buffer_container<char, ri_detail::temp_string::default_string_context>::buffer[256];
extern __wchar_t ri_detail::temp_string::buffer_container<wchar_t, ri_detail::temp_string::default_string_context>::buffer[256];
extern __vtbl_ptr_type CState_GameRunning::IUserCommand virtual table[4];
extern __vtbl_ptr_type CState_GameRunning virtual table[9];
extern __vtbl_ptr_type SpeedDependentTimeFrame virtual table[5];
extern __vtbl_ptr_type ITimeFrame virtual table[5];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<CState_GameRunning,EStateType_GameRunning,ECageType_End> g_cState_GameRunning;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern size_t boost::mpl::size_t<8>::value;

void SetGameSpeedMultiplier(float speed);
void CState_GameRunning::~CState_GameRunning(int __in_chrg);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void ITimeFrame::~ITimeFrame(int __in_chrg);
void SpeedDependentTimeFrame::~SpeedDependentTimeFrame(int __in_chrg);
void HackyTimeframeUpdater(difference diff);
void void ri::chain::unlink<ITimeFrame, ri::chain::impl::DefaultGroupId>(link<ITimeFrame,ri::chain::impl::DefaultGroupId> &what);
void void hamster::SHamsterDelete::operator()<CLoop>(CLoop *pPointer);
void void hamster::DeleteSingletonObjectVar<CLifeSystem>(ESingletonType eSingletonType);
creator_function_return_type hamster::CHamsterObjectCreator<CState_GameRunning, IState>::Create();
void _GLOBAL_$I$z__Projects_Driver4_GameState_CState_GameRunning.cppqGaaaa();

#endif // PROJECTS_DRIVER4_GAMESTATE_CSTATE_GAMERUNNING_H
