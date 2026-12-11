// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MENU_MENUMANAGER_H
#define PROJECTS_DRIVER4_MENU_MENUMANAGER_H

enum EMenu {
	EMenu_None = 0,
	EMenu_Frontend = 1,
	EMenu_Pause = 2,
	EMenu_BootUp = 3,
	EMenu_MemoryUnit = 4,
	EMenu_NameEntry = 5,
	EMenu_VEdit = 6,
	EMenu_Online = 7,
	EMenu_TRPause = 8,
	EMenu_NumberOf = 9
};

struct IMenuManager : IInterface {
	IMenuManager& operator=();
	IMenuManager();
	IMenuManager();
	/* vtable[1] */ virtual IMenuManager(IMenuManager*, int, void);
	/* vtable[2] */ virtual void EnableInput();
	/* vtable[3] */ virtual void Step();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual void ChangeMenuLanguage();
	/* vtable[6] */ virtual bool IsMenuExisted();
	/* vtable[7] */ virtual bool IsLoaded();
	/* vtable[8] */ virtual void LoadMenu();
	/* vtable[9] */ virtual void UnLoadMenu();
	/* vtable[10] */ virtual void ActivateMenu();
	/* vtable[11] */ virtual void DeActivateMenu();
	/* vtable[12] */ virtual bool IsScreenDeactivating();
	/* vtable[13] */ virtual void SetScreenDeactivating();
	/* vtable[14] */ virtual EMenu GetActiveMenuID();
	/* vtable[15] */ virtual uint32 GetTextFileID();
	/* vtable[16] */ virtual char* GetScreenTag();
	/* vtable[17] */ virtual char* GetActiveMenuFilename();
	/* vtable[18] */ virtual uint32 GetScreenStackDepth();
	/* vtable[19] */ virtual bool GetInputState();
	/* vtable[20] */ virtual void SetActiveButton();
	/* vtable[21] */ virtual uint32 GetActiveButton();
	/* vtable[22] */ virtual void ResetScreen();
	/* vtable[23] */ virtual void DropBack();
	/* vtable[24] */ virtual bool SetScreen();
	/* vtable[25] */ virtual bool AddScreen();
	/* vtable[26] */ virtual CAutoPtr<IMenuGUI,int> GetGUIPointer();
};

struct IMouseEvent2D : IInterface {
	IMouseEvent2D& operator=();
	IMouseEvent2D();
	IMouseEvent2D();
	/* vtable[1] */ virtual IMouseEvent2D(IMouseEvent2D*, int, void);
	/* vtable[2] */ virtual void MouseEvent();
};

struct IMenuGUI : IChunkDataReceiverTemplate<IChunkDataModule>, IMouseEvent2D {
	IMenuGUI& operator=();
	IMenuGUI();
	IMenuGUI();
	/* vtable[1] */ virtual IMenuGUI(IMenuGUI*, int, void);
	/* vtable[6] */ virtual void SetLoadedToSuperRegionFlag();
	/* vtable[7] */ virtual MAreal GetFrameTime();
	/* vtable[8] */ virtual void Step();
	/* vtable[9] */ virtual void DrawScreens();
	/* vtable[10] */ virtual void SetDefaults();
	/* vtable[11] */ virtual bool SetScreen();
	/* vtable[12] */ virtual char* GetScreenTag();
	/* vtable[13] */ virtual bool AddScreen();
	/* vtable[14] */ virtual void SetActiveButton();
	/* vtable[15] */ virtual void DropBack();
	/* vtable[16] */ virtual uint32 GetScreenStackDepth();
	/* vtable[17] */ virtual uint32 GetActiveButton();
	/* vtable[18] */ virtual void ResetScreen();
	/* vtable[19] */ virtual CMenuScreen* GetScreenMemory();
	/* vtable[20] */ virtual CMenuElement_Icon* GetIconMemory();
	/* vtable[21] */ virtual CMenuElement_Textbox* GetTextMemory();
	/* vtable[22] */ virtual CMenuElement_Button* GetButtonMemory();
	/* vtable[23] */ virtual CMenuElement_Movie* GetMovieMemory();
	/* vtable[24] */ virtual CMenuElement_Progress* GetProgressMemory();
	/* vtable[25] */ virtual CMenuElement_Listbox* GetListboxMemory();
	/* vtable[26] */ virtual CMenuElement_Checkbox* GetCheckboxMemory();
	/* vtable[27] */ virtual CMenuElement_AdvTextbox* GetAdvTextboxMemory();
	/* vtable[28] */ virtual SMenuEffect* GetEffectMemory();
};

struct CAutoPtr<IMenuGUI,int> {
	IMenuGUI *m_pPointer;
	
	CAutoPtr<IMenuGUI,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IMenuGUI,int>& operator=();
	IMenuGUI* operator->();
	IMenuGUI* operator IMenuGUI *();
	bool operator<();
};

struct IMenuViewer : IDrawToViewport {
	IMenuViewer& operator=();
	IMenuViewer();
	IMenuViewer();
	/* vtable[1] */ virtual IMenuViewer(IMenuViewer*, int, void);
	/* vtable[3] */ virtual void SetDataPtr();
	/* vtable[4] */ virtual void Step();
	/* vtable[5] */ virtual void StepInputMaps();
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<pair<const EMenu,CMenuManager::SMenuHelper>,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_node_pointers> *data;
};

extern __vtbl_ptr_type CMenuManager::ITask virtual table[4];
extern __vtbl_ptr_type CMenuManager virtual table[28];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<CMenuManager,ESingletonType_MenuManager,ECageType_End> singlerton_menuManager;
extern LoadSR gLoadToSR;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type LoadSR virtual table[5];

void CMenuManager::~CMenuManager(int __in_chrg);
void fuz::fixed_map<EMenu, CMenuManager::SMenuHelper, 6, less<EMenu>, ri::fuz_container_failure_policy>::~fixed_map(int __in_chrg);
pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<EMenu, CMenuManager::SMenuHelper, 6, less<EMenu>, ri::fuz_container_failure_policy>::equal_range(EMenu &key);
pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> fuz::fixed_map<EMenu, CMenuManager::SMenuHelper, 6, less<EMenu>, ri::fuz_container_failure_policy>::insert(pair<const EMenu,CMenuManager::SMenuHelper> &val);
pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<EMenu, CMenuManager::SMenuHelper, 6, less<EMenu>, ri::fuz_container_failure_policy>::equal_range(EMenu &key);
void void hamster::SHamsterDelete::operator()<IMenuViewer>(IMenuViewer *pPointer);
void void hamster::SHamsterDelete::operator()<IChunkBuffer>(IChunkBuffer *pPointer);
void void hamster::SHamsterDelete::operator()<IMenuGUI>(IMenuGUI *pPointer);
creator_function_return_type hamster::CHamsterObjectCreator<CMenuManager, IMenuManager>::Create();
void LoadSR::~LoadSR(int __in_chrg);
fixed_list_node_pointers* fuz::fixed_node_allocator<pair<EMenu, CMenuManager::SMenuHelper>, 6, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(pair<const EMenu,CMenuManager::SMenuHelper> &val);
void _GLOBAL_$I$z__Projects_Driver4_Menu_MenuManager.cppzHaaaa();

#endif // PROJECTS_DRIVER4_MENU_MENUMANAGER_H
