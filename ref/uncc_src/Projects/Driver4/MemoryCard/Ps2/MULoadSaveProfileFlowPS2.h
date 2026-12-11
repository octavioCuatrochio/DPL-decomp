// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MEMORYCARD_PS2_MULOADSAVEPROFILEFLOWPS2_H
#define PROJECTS_DRIVER4_MEMORYCARD_PS2_MULOADSAVEPROFILEFLOWPS2_H

extern __vtbl_ptr_type CMULoadSaveProfileFlow virtual table[3];
extern __vtbl_ptr_type CMULoadSaveProfileFlow::IUserCommand virtual table[4];
extern __vtbl_ptr_type CMULoadSaveProfileFlow::IMemoryUnitFlow virtual table[7];
extern CSingleton<CMULoadSaveProfileFlow,ESingletonType_MULoadSaveProfileFlow,ECageType_End> singleton_MULoadSaveProfileFlow;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CMULoadSaveProfileFlow::~CMULoadSaveProfileFlow(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CMULoadSaveProfileFlow, IMemoryUnitFlow>::Create();
void _GLOBAL_$I$z__Projects_Driver4_MemoryCard_Ps2_MULoadSaveProfileFlowPS2.cpp1taaaa();

#endif // PROJECTS_DRIVER4_MEMORYCARD_PS2_MULOADSAVEPROFILEFLOWPS2_H
