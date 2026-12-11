// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MENU_MENUGUI_H
#define PROJECTS_DRIVER4_MENU_MENUGUI_H

enum EMouseEvent {
	EMouseEvent_LButtonDown = 0,
	EMouseEvent_LButtonUp = 1,
	EMouseEvent_LButtonDblClk = 2,
	EMouseEvent_MButtonDown = 3,
	EMouseEvent_MButtonUp = 4,
	EMouseEvent_MButtonDblClk = 5,
	EMouseEvent_RButtonDown = 6,
	EMouseEvent_RButtonUp = 7,
	EMouseEvent_RButtonDblClk = 8,
	EMouseEvent_WheelScrollUp = 9,
	EMouseEvent_WheelScrollDown = 10,
	EMouseEvent_LButtonDragStart = 11,
	EMouseEvent_MButtonDragStart = 12,
	EMouseEvent_RButtonDragStart = 13,
	EMouseEvent_DragEnd = 14,
	EMouseEvent_LDown = 0,
	EMouseEvent_MDown = 1,
	EMouseEvent_RDown = 2,
	EMouseEvent_LUp = 3,
	EMouseEvent_MUp = 4,
	EMouseEvent_RUp = 5,
	EMouseEvent_LDblClick = 6,
	EMouseEvent_MDblClick = 7,
	EMouseEvent_RDblClick = 8,
	EMouseEvent_WheelUp = 9,
	EMouseEvent_WheelDown = 10,
	EMouseEvent_Move = 11
};

struct SMenuElementOffsetData {
	MAreal fX;
	MAreal fY;
};

struct CMenuElement_Movie : CMenuElement_Base {
	SMenuElementOffsetData m_OffsetData;
	
	CMenuElement_Movie& operator=();
	CMenuElement_Movie();
	CMenuElement_Movie();
	/* vtable[1] */ virtual CMenuElement_Movie(CMenuElement_Movie*, int, void);
	/* vtable[2] */ virtual void Draw(CAutoPtr<IViewport,int> piViewport);
	/* vtable[3] */ virtual void Serialise(char *&pBuffer, SMenuDataSizes *pDataSizes, IMenuGUI *pOwner);
};

struct SMenuDataSizes {
	uint32 nProject;
	uint32 nScreen;
	uint32 nBaseElement;
	uint32 nTextElement;
	uint32 nIconElement;
	uint32 nButtonElement;
	uint32 nMovieElement;
	uint32 nProgressElement;
	uint32 nListboxElement;
	uint32 nCheckboxElement;
	uint32 nAdvTextboxElement;
};

extern bool g_bMenuGone;
extern __vtbl_ptr_type CMenuGui::IMouseEvent2D virtual table[4];
extern __vtbl_ptr_type CMenuGui::IChunkDataModule virtual table[8];
extern __vtbl_ptr_type CMenuGui virtual table[30];
extern __vtbl_ptr_type IChunkDataModule virtual table[8];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CFactory<CMenuGui,EFactoryType_MenuGui,ECageType_End> factory_menu;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CMenuGui::~CMenuGui(int __in_chrg);
CMenuElement_Button* CMenuElement_Button * PlacementConstructObjects<CMenuElement_Button>(size_t num);
void IChunkDataModule::~IChunkDataModule(int __in_chrg);
void void PlacementDeleteObjects<CMenuElement_AdvTextbox>(CMenuElement_AdvTextbox *base, size_t num);
void void PlacementDeleteObjects<CMenuElement_Checkbox>(CMenuElement_Checkbox *base, size_t num);
void void PlacementDeleteObjects<CMenuElement_Listbox>(CMenuElement_Listbox *base, size_t num);
void void PlacementDeleteObjects<CMenuElement_Progress>(CMenuElement_Progress *base, size_t num);
void void PlacementDeleteObjects<CMenuElement_Movie>(CMenuElement_Movie *base, size_t num);
void void PlacementDeleteObjects<CMenuElement_Button>(CMenuElement_Button *base, size_t num);
void void PlacementDeleteObjects<CMenuElement_Textbox>(CMenuElement_Textbox *base, size_t num);
void void PlacementDeleteObjects<CMenuElement_Icon>(CMenuElement_Icon *base, size_t num);
void void PlacementDeleteObjects<CMenuScreen>(CMenuScreen *base, size_t num);
CMenuScreen* CMenuScreen * PlacementConstructObjects<CMenuScreen>(size_t num);
CMenuElement_Icon* CMenuElement_Icon * PlacementConstructObjects<CMenuElement_Icon>(size_t num);
CMenuElement_Textbox* CMenuElement_Textbox * PlacementConstructObjects<CMenuElement_Textbox>(size_t num);
CMenuElement_Movie* CMenuElement_Movie * PlacementConstructObjects<CMenuElement_Movie>(size_t num);
CMenuElement_Progress* CMenuElement_Progress * PlacementConstructObjects<CMenuElement_Progress>(size_t num);
CMenuElement_Listbox* CMenuElement_Listbox * PlacementConstructObjects<CMenuElement_Listbox>(size_t num);
CMenuElement_Checkbox* CMenuElement_Checkbox * PlacementConstructObjects<CMenuElement_Checkbox>(size_t num);
CMenuElement_AdvTextbox* CMenuElement_AdvTextbox * PlacementConstructObjects<CMenuElement_AdvTextbox>(size_t num);
creator_function_return_type hamster::CHamsterObjectCreator<CMenuGui, IMenuGUI>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Menu_MenuGui.cppWxaaaa();

#endif // PROJECTS_DRIVER4_MENU_MENUGUI_H
