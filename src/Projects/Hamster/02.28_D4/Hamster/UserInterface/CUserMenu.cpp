// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_D4/Hamster/UserInterface/CUserMenu.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/UserInterface/CUserMenu.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3c9700 CUserMenu_Sub::~CUserMenu_Sub
CUserMenu_Sub::~CUserMenu_Sub() {

  return;
}

// 0x3c9730 CUserMenu_Sub::CreateSubMenu
struct CAutoPtr_IUserMenu_int_ CUserMenu_Sub::CreateSubMenu(char *unused0) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
  IUserMenu *pIVar1;
  
  pIVar1 = (IUserMenu *)(hamster__CreateObject(EObjectType_UserSubmenu));
  hamster__GetFactoryName(EObjectType_UserSubmenu);
  return CAutoPtr_IUserMenu_int_{(decltype(CAutoPtr_IUserMenu_int_::m_pPointer))(pIVar1)};
}

// 0x3c9768 CUserMenu_Sub::DeleteSubMenu
void CUserMenu_Sub::DeleteSubMenu(struct CAutoPtr_IUserMenu_int_ &menu) {
	// locals in the PS2 build (incl. inlined callees):
	// struct void_hamster__SHamsterDelete d;
  void_hamster__SHamsterDelete d;
  
  d = void_hamster__SHamsterDelete();
  (&d)->operator()(menu.m_pPointer);
  return;
}

// 0x3c9790 CUserMenu_Sub::CreateMenuItem
void CUserMenu_Sub::CreateMenuItem(char *unused0, char *unused1, hamster__CAutoPtr_IUserMenuItem_int_ unused2) {
  return;
}

// 0x3c9798 CUserMenu_Sub::DeleteMenuItem
void CUserMenu_Sub::DeleteMenuItem(char *unused0) {
  return;
}

// 0x3c97a0 CUserMenu_Main::~CUserMenu_Main
CUserMenu_Main::~CUserMenu_Main() {

  return;
}

// 0x3c97d0 CUserMenu_Main::Initialise
void CUserMenu_Main::Initialise() {
  return;
}

// 0x3c97d8 CUserMenu_Main::SetOSControlInterface
void CUserMenu_Main::SetOSControlInterface(hamster__CAutoPtr_IUserMainMenu_OSControl_int_ unused0) {
  return;
}

// 0x3c97e0 CUserMenu_Main::CreateSubMenu
struct CAutoPtr_IUserMenu_int_ CUserMenu_Main::CreateSubMenu(char *unused0) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
  IUserMenu *pIVar1;
  
  pIVar1 = (IUserMenu *)(hamster__CreateObject(EObjectType_UserSubmenu));
  hamster__GetFactoryName(EObjectType_UserSubmenu);
  return CAutoPtr_IUserMenu_int_{(decltype(CAutoPtr_IUserMenu_int_::m_pPointer))(pIVar1)};
}

// 0x3c9818 CUserMenu_Main::DeleteSubMenu
void CUserMenu_Main::DeleteSubMenu(struct CAutoPtr_IUserMenu_int_ &menu) {
	// locals in the PS2 build (incl. inlined callees):
	// struct void_hamster__SHamsterDelete d;
  void_hamster__SHamsterDelete d;
  
  d = void_hamster__SHamsterDelete();
  (&d)->operator()(menu.m_pPointer);
  return;
}

// 0x3c9840 CUserMenu_Main::CreateMenuItem
void CUserMenu_Main::CreateMenuItem(char *unused0, char *unused1, hamster__CAutoPtr_IUserMenuItem_int_ unused2) {
  return;
}

// 0x3c9848 CUserMenu_Main::DeleteMenuItem
void CUserMenu_Main::DeleteMenuItem(char *unused0) {
  return;
}

