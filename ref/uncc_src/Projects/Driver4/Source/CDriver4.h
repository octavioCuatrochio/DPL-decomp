// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SOURCE_CDRIVER4_H
#define PROJECTS_DRIVER4_SOURCE_CDRIVER4_H

struct IGame : IInterface {
	IGame& operator=();
	IGame();
	IGame();
	/* vtable[1] */ virtual IGame(IGame*, int, void);
	/* vtable[2] */ virtual void StartGame();
	/* vtable[3] */ virtual void EndGame();
};

extern CSingleton<CDriver4,ESingletonType_Game,ECageType_End> g_cDriver4;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type CDriver4 virtual table[5];
extern __vtbl_ptr_type CDriver4::IGame virtual table[5];
extern __vtbl_ptr_type ITimeFrame virtual table[5];
extern __vtbl_ptr_type IInterface virtual table[3];

creator_function_return_type hamster::CHamsterObjectCreator<CDriver4, IGame>::Create();
void CDriver4::~CDriver4(int __in_chrg);
void ITimeFrame::~ITimeFrame(int __in_chrg);
void void hamster::DeleteSingletonObjectVar<IState>(ESingletonType eSingletonType);
void _GLOBAL_$I$z__Projects_Driver4_Source_CDriver4.cppWHaaaa();

#endif // PROJECTS_DRIVER4_SOURCE_CDRIVER4_H
