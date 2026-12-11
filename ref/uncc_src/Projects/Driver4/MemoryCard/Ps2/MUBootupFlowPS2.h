// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MEMORYCARD_PS2_MUBOOTUPFLOWPS2_H
#define PROJECTS_DRIVER4_MEMORYCARD_PS2_MUBOOTUPFLOWPS2_H

struct IMemoryUnitFlow : IInterface {
	IMemoryUnitFlow& operator=();
	IMemoryUnitFlow();
	IMemoryUnitFlow();
	/* vtable[1] */ virtual IMemoryUnitFlow(IMemoryUnitFlow*, int, void);
	/* vtable[2] */ virtual void Initialise();
	/* vtable[3] */ virtual bool Step();
	/* vtable[4] */ virtual void Release();
	/* vtable[5] */ virtual bool WasDataLoaded();
};

extern __vtbl_ptr_type CMUBootupFlow virtual table[3];
extern __vtbl_ptr_type CMUBootupFlow::IUserCommand virtual table[4];
extern __vtbl_ptr_type CMUBootupFlow::IMemoryUnitFlow virtual table[7];
extern CSingleton<CMUBootupFlow,ESingletonType_MUBootupFlow,ECageType_End> singleton_MUBootupFlow;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

creator_function_return_type hamster::CHamsterObjectCreator<CMUBootupFlow, IMemoryUnitFlow>::Create();
void CMUBootupFlow::~CMUBootupFlow(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_MemoryCard_Ps2_MUBootupFlowPS2.cpppzaaaa();

#endif // PROJECTS_DRIVER4_MEMORYCARD_PS2_MUBOOTUPFLOWPS2_H
