// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MENU_GAMEMENULINK_H
#define PROJECTS_DRIVER4_MENU_GAMEMENULINK_H

enum EMenuState {
	eMenuState_On = 0,
	eMenuState_Off = 1,
	eMenuState_Disabled = 2
};

struct SMenuTextPair {
	UTF16 *szText;
	char *szDebugText;
};

extern __vtbl_ptr_type CGameMenuLink virtual table[18];
extern CSingleton<CGameMenuLink,ESingletonType_GameMenuLink,ECageType_End> singlerton_gameMenuLink;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CGameMenuLink::~CGameMenuLink(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CGameMenuLink, IGameMenuLink>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Menu_GameMenuLink.cpp4Daaaa();

#endif // PROJECTS_DRIVER4_MENU_GAMEMENULINK_H
