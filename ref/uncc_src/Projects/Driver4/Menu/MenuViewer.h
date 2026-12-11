// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MENU_MENUVIEWER_H
#define PROJECTS_DRIVER4_MENU_MENUVIEWER_H

struct ContiguousActionArray<EInputAction_Menu_Up,EInputAction_Pause_MapOrientation,ESingletonType_InputManager_Frontend> {
	static EInputAction begin;
	static EInputAction end;
private:
	static unsigned int size;
	Input inputs[9];
	
public:
	ContiguousActionArray<EInputAction_Menu_Up,EInputAction_Pause_MapOrientation,ESingletonType_InputManager_Frontend>& operator=();
	ContiguousActionArray();
	ContiguousActionArray();
	void Step();
	Input& operator[]();
	void Reconnect();
};

struct MenuInputs : ContiguousActionArray<EInputAction_Menu_Up,EInputAction_Pause_MapOrientation,ESingletonType_InputManager_Frontend> {
};

extern __vtbl_ptr_type CMenuViewer virtual table[7];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CFactory<CMenuViewer,EFactoryType_MenuViewer,ECageType_End> factory_menu_viewer;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CMenuViewer::~CMenuViewer(int __in_chrg);
MenuInputs* MenuInputs::MenuInputs();
creator_function_return_type hamster::CHamsterObjectCreator<CMenuViewer, IMenuViewer>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Menu_MenuViewer.cppBsaaaa();

#endif // PROJECTS_DRIVER4_MENU_MENUVIEWER_H
