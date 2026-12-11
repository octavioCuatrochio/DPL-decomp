// STATUS: NOT STARTED

#ifndef PROJECTS_HAMSTER_02_28_D4_HAMSTER_TIMER_SOURCE_TIMER_H
#define PROJECTS_HAMSTER_02_28_D4_HAMSTER_TIMER_SOURCE_TIMER_H

extern CSingleton<CGameTime,ESingletonType_Time,ECageType_End> singleton_Time;
extern CFactory<CFPSCounter,EObjectType_FPSCounter,ECageType_End> g_cFPSCounter;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type CFPSCounter virtual table[7];
extern __vtbl_ptr_type IInterface virtual table[3];

creator_function_return_type hamster::CHamsterObjectCreator<CGameTime, CGameTime>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CFPSCounter, IFPSCounter>::Create();
void CFPSCounter::~CFPSCounter(int __in_chrg);
void _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_Timer_Source_Timer.cppTzaaaa();

#endif // PROJECTS_HAMSTER_02_28_D4_HAMSTER_TIMER_SOURCE_TIMER_H
