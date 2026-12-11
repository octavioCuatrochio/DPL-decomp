// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MEMORYCARD_PS2_CSTATE_MUBOOTUPPS2_H
#define PROJECTS_DRIVER4_MEMORYCARD_PS2_CSTATE_MUBOOTUPPS2_H

struct CStateImpl<IState> : IState {
private:
	CAutoPtr<IStateHandler,int> m_piParentStateHandler;
	
public:
	CStateImpl<IState>& operator=();
	CStateImpl();
	CStateImpl();
	/* vtable[1] */ virtual CStateImpl(CStateImpl<IState>*, int, void);
	/* vtable[2] */ virtual IStateHandler* GetParentStateHandler();
	/* vtable[3] */ virtual void SetParentStateHandler(CAutoPtr<IStateHandler,int> piParentStateHandler);
	/* vtable[5] */ virtual void OnEnterState();
	/* vtable[6] */ virtual void OnLeaveState();
	/* vtable[4] */ virtual void Step();
	/* vtable[7] */ virtual bool CheckForStateChange();
};

extern __vtbl_ptr_type CState_MUBootup::IUserCommand virtual table[4];
extern __vtbl_ptr_type CState_MUBootup virtual table[9];
extern CSingleton<CState_MUBootup,EStateType_MUBootUp,ECageType_End> singleton_State_MUBootup;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CState_MUBootup::~CState_MUBootup(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CState_MUBootup, IState>::Create();
void void hamster::DeleteSingletonObjectVar<IMemoryUnitFlow>(ESingletonType eSingletonType);
void _GLOBAL_$I$z__Projects_Driver4_MemoryCard_Ps2_CState_MUBootupPS2.cpptsaaaa();

#endif // PROJECTS_DRIVER4_MEMORYCARD_PS2_CSTATE_MUBOOTUPPS2_H
