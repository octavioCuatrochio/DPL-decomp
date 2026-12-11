// STATUS: NOT STARTED

#include "MenuGui.h"

struct SMenuProjectExpData {
	uint16 nVersion;
	uint8 nNumScreens;
	uint8 nDefaultScrIndex;
	uint16 bSpooling;
	uint16 nEffects;
};

struct CAutoPtr<CMenuScreen,int> {
	CMenuScreen *m_pPointer;
	
	CAutoPtr<CMenuScreen,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CMenuScreen,int>& operator=();
	CMenuScreen* operator->();
	CMenuScreen* operator CMenuScreen *();
	bool operator<();
};

struct fixed_vector<hamster::CAutoPtr<CMenuScreen,int>,64,ri::fuz_container_failure_policy> {
private:
	a4 m_array[64];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<CMenuScreen,int>,64,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<CMenuScreen,int>& at();
	CAutoPtr<CMenuScreen,int>& at();
	CAutoPtr<CMenuScreen,int>& operator[]();
	CAutoPtr<CMenuScreen,int>& operator[]();
	CAutoPtr<CMenuScreen,int>* begin();
	CAutoPtr<CMenuScreen,int>* begin();
	CAutoPtr<CMenuScreen,int>* end();
	CAutoPtr<CMenuScreen,int>* end();
	reverse_iterator<hamster::CAutoPtr<CMenuScreen,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<CMenuScreen,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<CMenuScreen,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<CMenuScreen,int> *> rend();
	CAutoPtr<CMenuScreen,int>& front();
	CAutoPtr<CMenuScreen,int>& front();
	CAutoPtr<CMenuScreen,int>& back();
	CAutoPtr<CMenuScreen,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<CMenuScreen,int>,64,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<CMenuScreen,int>* erase();
	CAutoPtr<CMenuScreen,int>* erase();
	void clear();
	CAutoPtr<CMenuScreen,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<CMenuScreen,int>* typed_array();
	CAutoPtr<CMenuScreen,int>* typed_array();
	CAutoPtr<CMenuScreen,int>* indexed_pointer();
	CAutoPtr<CMenuScreen,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct fixed_node<unsigned int,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	uint32 value;
};

struct fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[96];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static uint32& get_node_value(/* parameters unknown */);
	static uint32& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<unsigned int,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<unsigned int,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<unsigned int,32,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<unsigned int,32,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	uint32& front();
	uint32& front();
	uint32& back();
	uint32& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	void remove();
	void reverse();
	void splice();
private:
	fixed_list_node_pointers* get_front_ptr();
	void set_front_ptr();
	fixed_list_node_pointers* get_back_ptr();
	void set_back_ptr();
	fixed_list_node_pointers* get_end_ptr();
	fixed_list_node_pointers* get_end_ptr();
	void construct();
	static void validate_container_full(/* parameters unknown */);
};

enum EActionAfterDeactivateEffects {
	eActionAfterDeactivate_None = 0,
	eActionAfterDeactivate_AddScreen = 1,
	eActionAfterDeactivate_DropBack = 2
};

struct CMenuGui : IMenuGUI {
	bool m_bLoadedToSuperRegion;
private:
	fixed_vector<hamster::CAutoPtr<CMenuScreen,int>,64,ri::fuz_container_failure_policy> m_ScreensList;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> m_ScreenIndexStackList;
	uint8 m_nContainerId;
	SMouseHelper m_mouseHelper;
	uint32 m_nCurScreenIndex;
	bool m_bSpooling;
	MAreal m_fFrameTime;
	bool m_bSkipDropbackAfterSetScreen;
	CAutoPtr<IViewport,int> m_piViewport;
	uint32 m_nNumScreens;
	uint32 m_nNumScreens2;
	uint32 m_nNumIcons;
	uint32 m_nNumIcons2;
	uint32 m_nNumTextBoxes;
	uint32 m_nNumTextBoxes2;
	uint32 m_nNumButtons;
	uint32 m_nNumButtons2;
	uint32 m_nNumMovies;
	uint32 m_nNumMovies2;
	uint32 m_nNumProgressBars;
	uint32 m_nNumProgressBars2;
	uint32 m_nNumListboxes;
	uint32 m_nNumListboxes2;
	uint32 m_nNumCheckboxes;
	uint32 m_nNumCheckboxes2;
	uint32 m_nNumAdvTextBoxes;
	uint32 m_nNumAdvTextBoxes2;
	CMenuScreen *m_pScreenMem;
	CMenuScreen *m_pBaseScreenMem;
	CMenuElement_Icon *m_pIconMem;
	CMenuElement_Icon *m_pBaseIconMem;
	CMenuElement_Textbox *m_pTextMem;
	CMenuElement_Textbox *m_pBaseTextMem;
	CMenuElement_Button *m_pButtonMem;
	CMenuElement_Button *m_pBaseButtonMem;
	CMenuElement_Movie *m_pMovieMem;
	CMenuElement_Movie *m_pBaseMovieMem;
	CMenuElement_Progress *m_pProgressMem;
	CMenuElement_Progress *m_pBaseProgressMem;
	CMenuElement_Listbox *m_pListboxMem;
	CMenuElement_Listbox *m_pBaseListboxMem;
	CMenuElement_Checkbox *m_pCheckboxMem;
	CMenuElement_Checkbox *m_pBaseCheckboxMem;
	CMenuElement_AdvTextbox *m_pAdvTextboxMem;
	CMenuElement_AdvTextbox *m_pBaseAdvTextboxMem;
	SMenuEffect *m_pEffectMem;
	SMenuEffect *m_pBaseEffectMem;
	uint32 m_nNumEffects;
	EActionAfterDeactivateEffects m_eActionAfterDeactivate;
	uint32 m_nNextScreenIndex;
	
public:
	CMenuGui& operator=();
	CMenuGui(int __in_chrg);
	CMenuGui();
	/* vtable[1] */ virtual CMenuGui(CMenuGui*, int, void);
	void ReleaseAllMemory();
	void AllocateMemoryForElements();
	bool AllocateMemoryForEffectsExpData(uint32 nNumEffects);
	void ReleaseMemoryForEffectsExpData();
	/* vtable[1] */ virtual void RegisterData();
	/* vtable[2] */ virtual void RegisterData();
	/* vtable[3] */ virtual void UnRegisterData();
	/* vtable[8] */ virtual void Step(SGetMenuNavigationHelper &rNavHelper);
	/* vtable[2] */ virtual void MouseEvent(EMouseEvent mouseEvent, MAreal x, MAreal y);
	/* vtable[10] */ virtual void SetDefaults();
	/* vtable[9] */ virtual void DrawScreens(CAutoPtr<IViewport,int> piViewport);
	/* vtable[11] */ virtual bool SetScreen(char *strName);
	/* vtable[13] */ virtual bool AddScreen(char *scrName, bool bSkipDeactivateEffects);
	/* vtable[15] */ virtual void DropBack(bool bSkipDeactivateEffects);
	/* vtable[12] */ virtual char* GetScreenTag();
	/* vtable[16] */ virtual uint32 GetScreenStackDepth();
	/* vtable[7] */ virtual MAreal GetFrameTime();
	/* vtable[14] */ virtual void SetActiveButton(uint32 index);
	/* vtable[17] */ virtual uint32 GetActiveButton();
	/* vtable[6] */ virtual void SetLoadedToSuperRegionFlag(bool bFlag);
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
	/* vtable[28] */ virtual SMenuEffect* GetEffectMemory(int32 nIndex);
private:
	void ClearVariables();
	void ParseDataFile(char *&pBuffer, SMenuDataSizes *pDataSizes);
	void ParseButtonData(char *&pBuffer, SMenuDataSizes *pDataSizes);
	void AddScreenToStack(uint32 scrIndex, bool bSkipDeactivateEffects);
	void DrawMouse(CAutoPtr<IViewport,int> piViewport);
	bool DeactivateStageStep();
};

struct SHamsterObject_OnHeap<CMenuGui,hamster::EFactoryType,EFactoryType_MenuGui,IMenuGUI> {
	SHamsterObject_OnHeap<CMenuGui,hamster::EFactoryType,EFactoryType_MenuGui,IMenuGUI>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CMenuGui,hamster::EFactoryType,EFactoryType_MenuGui,IMenuGUI>,hamster::SHamsterObject_InCage<CMenuGui,hamster::EFactoryType,EFactoryType_MenuGui,IMenuGUI,ECageType_End> > : SHamsterObject_OnHeap<CMenuGui,hamster::EFactoryType,EFactoryType_MenuGui,IMenuGUI> {
};

struct CHamsterObject<CMenuGui,hamster::EFactoryType,EFactoryType_MenuGui,IMenuGUI,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CMenuGui,hamster::EFactoryType,EFactoryType_MenuGui,IMenuGUI>,hamster::SHamsterObject_InCage<CMenuGui,hamster::EFactoryType,EFactoryType_MenuGui,IMenuGUI,ECageType_End> > {
};

struct CFactory<CMenuGui,EFactoryType_MenuGui,ECageType_End> : CHamsterObject<CMenuGui,hamster::EFactoryType,EFactoryType_MenuGui,IMenuGUI,ECageType_End> {
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<unsigned int,fuz::fixed_list_node_pointers> *data;
};

struct fixed_list_iterator<fuz::fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	uint32& operator*();
	uint32* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<unsigned int, 32, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

bool g_bMenuGone = false;

__vtbl_ptr_type CMenuGui::IMouseEvent2D virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuGui::~CMenuGui,
		/* .__delta2 = */ 9640
	},
	/* [2] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuGui::MouseEvent,
		/* .__delta2 = */ 17904
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CMenuGui::IChunkDataModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuGui::RegisterData,
		/* .__delta2 = */ 17936
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuGui::RegisterData,
		/* .__delta2 = */ 15160
	},
	/* [3] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuGui::UnRegisterData,
		/* .__delta2 = */ 17944
	},
	/* [4] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::AreYouDoneYet,
		/* .__delta2 = */ -72
	},
	/* [5] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::GetChunkID,
		/* .__delta2 = */ -17408
	},
	/* [6] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuGui::~CMenuGui,
		/* .__delta2 = */ 9640
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CMenuGui virtual table[30] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuGui::~CMenuGui,
		/* .__delta2 = */ 9640
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::CreateModule,
		/* .__delta2 = */ -17392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::DeleteModule,
		/* .__delta2 = */ -17376
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataManager::ModuleActive,
		/* .__delta2 = */ -31024
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataManager::ModuleInactive,
		/* .__delta2 = */ -31016
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuGui::SetLoadedToSuperRegionFlag,
		/* .__delta2 = */ 17120
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuGui::GetFrameTime,
		/* .__delta2 = */ 17160
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuGui::Step,
		/* .__delta2 = */ 14096
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuGui::DrawScreens,
		/* .__delta2 = */ 17584
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuGui::SetDefaults,
		/* .__delta2 = */ 17496
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuGui::SetScreen,
		/* .__delta2 = */ 12960
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuGui::GetScreenTag,
		/* .__delta2 = */ 17128
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuGui::AddScreen,
		/* .__delta2 = */ 17664
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuGui::SetActiveButton,
		/* .__delta2 = */ 17824
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuGui::DropBack,
		/* .__delta2 = */ 13824
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuGui::GetScreenStackDepth,
		/* .__delta2 = */ 17152
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuGui::GetActiveButton,
		/* .__delta2 = */ 17864
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuGui::ResetScreen,
		/* .__delta2 = */ 17976
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuGui::GetScreenMemory,
		/* .__delta2 = */ 17168
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuGui::GetIconMemory,
		/* .__delta2 = */ 17200
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuGui::GetTextMemory,
		/* .__delta2 = */ 17232
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuGui::GetButtonMemory,
		/* .__delta2 = */ 17264
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuGui::GetMovieMemory,
		/* .__delta2 = */ 17296
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuGui::GetProgressMemory,
		/* .__delta2 = */ 17328
	},
	/* [25] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuGui::GetListboxMemory,
		/* .__delta2 = */ 17360
	},
	/* [26] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuGui::GetCheckboxMemory,
		/* .__delta2 = */ 17392
	},
	/* [27] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuGui::GetAdvTextboxMemory,
		/* .__delta2 = */ 17424
	},
	/* [28] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuGui::GetEffectMemory,
		/* .__delta2 = */ 17456
	},
	/* [29] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IChunkDataModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataModule::RegisterData,
		/* .__delta2 = */ -28840
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataModule::~IChunkDataModule,
		/* .__delta2 = */ -28008
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CMenuGui,EFactoryType_MenuGui,ECageType_End> factory_menu;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CMenuGui::ClearVariables() {}

CMenuGui* CMenuGui::CMenuGui(int __in_chrg) {
	IMenuGUI *this;
	IChunkDataReceiverTemplate<IChunkDataModule> *this;
	IChunkDataManager *this;
	IInterface *this;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
}

void CMenuGui::~CMenuGui(int __in_chrg) {
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	size_t size;
	IMenuGUI *this;
	IChunkDataReceiverTemplate<IChunkDataModule> *this;
	IChunkDataManager *this;
	IInterface *this;
}

void CMenuGui::ReleaseAllMemory() {
	CMenuScreen *this;
	size_t size;
}

void CMenuGui::AllocateMemoryForElements() {}

bool CMenuGui::AllocateMemoryForEffectsExpData(uint32 nNumEffects) {}

bool CMenuGui::SetScreen(char *strName) {
	CAutoPtr<CMenuScreen,int> pScreen;
	fixed_vector<hamster::CAutoPtr<CMenuScreen,int>,64,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CMenuScreen,int>,64,ri::fuz_container_failure_policy> *this;
	uint32 i;
	size_t index;
	size_t index;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
}

void CMenuGui::AddScreenToStack(uint32 scrIndex, bool bSkipDeactivateEffects) {
	CAutoPtr<CMenuScreen,int> pScreen;
	size_t index;
	size_t index;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<unsigned int,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<unsigned int,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<unsigned int,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	uint32 index;
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
}

void CMenuGui::DropBack(bool bSkipDeactivateEffects) {
	CAutoPtr<CMenuScreen,int> pScreen;
	fixed_vector<hamster::CAutoPtr<CMenuScreen,int>,64,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CMenuScreen,int>,64,ri::fuz_container_failure_policy> *this;
	int index;
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
}

void CMenuGui::Step(SGetMenuNavigationHelper &rNavHelper) {
	size_t index;
	size_t index;
}

bool CMenuGui::DeactivateStageStep() {
	CAutoPtr<CMenuScreen,int> pScreen;
	fixed_vector<hamster::CAutoPtr<CMenuScreen,int>,64,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CMenuScreen,int>,64,ri::fuz_container_failure_policy> *this;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_list<unsigned int,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	int32 index;
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
}

void CMenuGui::RegisterData(uint32 containerID, CFileChunker *pChunker, uint32 nChunk) {
	char *pChunkData;
	SMenuProjectExpData m_ProjExpData;
	SMenuDataSizes dataSizes;
	char *pHold;
	uint sc;
	uint32 scrCounter;
	fixed_vector<hamster::CAutoPtr<CMenuScreen,int>,64,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CMenuScreen,int>,64,ri::fuz_container_failure_policy> *this;
}

void CMenuGui::ParseDataFile(char *&pBuffer, SMenuDataSizes *pDataSizes) {
	SMenuScreenExpData screenData;
	uint32 numContainers;
	uint8 elementCode;
	uint32 i;
	uint32 numElements;
	uint32 elementCnt;
}

void CMenuGui::ParseButtonData(char *&pBuffer, SMenuDataSizes *pDataSizes) {
	SMenuBaseExpData baseData;
	uint32 numContainers;
	uint8 elementCode;
	uint32 i;
	uint32 numElements;
	uint32 elementCnt;
}

CMenuElement_Button* CMenuElement_Button * PlacementConstructObjects<CMenuElement_Button>(size_t num) {
	CMenuElement_Button *base;
	size_t i;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void IChunkDataManager::ModuleActive() {}

void IChunkDataManager::ModuleInactive() {}

void IChunkDataModule::RegisterData() {}

void IChunkDataModule::~IChunkDataModule(int __in_chrg) {
	SDataModule *this;
}

void CMenuGui::ReleaseMemoryForEffectsExpData() {}

void CMenuGui::SetLoadedToSuperRegionFlag(bool bFlag) {}

char* CMenuGui::GetScreenTag() {
	size_t index;
	size_t index;
}

uint32 CMenuGui::GetScreenStackDepth() {}

MAreal CMenuGui::GetFrameTime() {}

CMenuScreen* CMenuGui::GetScreenMemory() {}

CMenuElement_Icon* CMenuGui::GetIconMemory() {}

CMenuElement_Textbox* CMenuGui::GetTextMemory() {}

CMenuElement_Button* CMenuGui::GetButtonMemory() {}

CMenuElement_Movie* CMenuGui::GetMovieMemory() {}

CMenuElement_Progress* CMenuGui::GetProgressMemory() {}

CMenuElement_Listbox* CMenuGui::GetListboxMemory() {}

CMenuElement_Checkbox* CMenuGui::GetCheckboxMemory() {}

CMenuElement_AdvTextbox* CMenuGui::GetAdvTextboxMemory() {}

SMenuEffect* CMenuGui::GetEffectMemory(int32 nIndex) {
	SMenuEffect *pBase;
	int32 i;
}

void CMenuGui::SetDefaults() {
	size_t index;
	size_t index;
}

void CMenuGui::DrawScreens(CAutoPtr<IViewport,int> piViewport) {
	size_t index;
	size_t index;
}

bool CMenuGui::AddScreen(char *scrName, bool bSkipDeactivateEffects) {
	uint32 i;
	size_t index;
	size_t index;
}

void CMenuGui::SetActiveButton(uint32 index) {
	size_t index;
	size_t index;
}

uint32 CMenuGui::GetActiveButton() {
	size_t index;
	size_t index;
}

void CMenuGui::MouseEvent(EMouseEvent mouseEvent, MAreal x, MAreal y) {}

void CMenuGui::DrawMouse(CAutoPtr<IViewport,int> piViewport) {}

void CMenuGui::RegisterData() {}

void CMenuGui::UnRegisterData() {}

void CMenuGui::ResetScreen() {
	fixed_vector<hamster::CAutoPtr<CMenuScreen,int>,64,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CMenuScreen,int>,64,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
}

void void PlacementDeleteObjects<CMenuElement_AdvTextbox>(CMenuElement_AdvTextbox *base, size_t num) {
	CMenuElement_AdvTextbox *item;
	size_t i;
}

void void PlacementDeleteObjects<CMenuElement_Checkbox>(CMenuElement_Checkbox *base, size_t num) {
	CMenuElement_Checkbox *item;
	size_t i;
}

void void PlacementDeleteObjects<CMenuElement_Listbox>(CMenuElement_Listbox *base, size_t num) {
	CMenuElement_Listbox *item;
	size_t i;
}

void void PlacementDeleteObjects<CMenuElement_Progress>(CMenuElement_Progress *base, size_t num) {
	CMenuElement_Progress *item;
	size_t i;
}

void void PlacementDeleteObjects<CMenuElement_Movie>(CMenuElement_Movie *base, size_t num) {
	CMenuElement_Movie *item;
	size_t i;
}

void void PlacementDeleteObjects<CMenuElement_Button>(CMenuElement_Button *base, size_t num) {
	CMenuElement_Button *item;
	size_t i;
}

void void PlacementDeleteObjects<CMenuElement_Textbox>(CMenuElement_Textbox *base, size_t num) {
	CMenuElement_Textbox *item;
	size_t i;
}

void void PlacementDeleteObjects<CMenuElement_Icon>(CMenuElement_Icon *base, size_t num) {
	CMenuElement_Icon *item;
	size_t i;
}

void void PlacementDeleteObjects<CMenuScreen>(CMenuScreen *base, size_t num) {
	CMenuScreen *item;
	size_t i;
	CMenuScreen *this;
	size_t size;
}

CMenuScreen* CMenuScreen * PlacementConstructObjects<CMenuScreen>(size_t num) {
	CMenuScreen *base;
	size_t i;
	void *place;
}

CMenuElement_Icon* CMenuElement_Icon * PlacementConstructObjects<CMenuElement_Icon>(size_t num) {
	CMenuElement_Icon *base;
	size_t i;
}

CMenuElement_Textbox* CMenuElement_Textbox * PlacementConstructObjects<CMenuElement_Textbox>(size_t num) {
	CMenuElement_Textbox *base;
	size_t i;
}

CMenuElement_Movie* CMenuElement_Movie * PlacementConstructObjects<CMenuElement_Movie>(size_t num) {
	CMenuElement_Movie *base;
	size_t i;
}

CMenuElement_Progress* CMenuElement_Progress * PlacementConstructObjects<CMenuElement_Progress>(size_t num) {
	CMenuElement_Progress *base;
	size_t i;
}

CMenuElement_Listbox* CMenuElement_Listbox * PlacementConstructObjects<CMenuElement_Listbox>(size_t num) {
	CMenuElement_Listbox *base;
	size_t i;
}

CMenuElement_Checkbox* CMenuElement_Checkbox * PlacementConstructObjects<CMenuElement_Checkbox>(size_t num) {
	CMenuElement_Checkbox *base;
	size_t i;
}

CMenuElement_AdvTextbox* CMenuElement_AdvTextbox * PlacementConstructObjects<CMenuElement_AdvTextbox>(size_t num) {
	CMenuElement_AdvTextbox *base;
	size_t i;
}

bool IChunkDataReceiverTemplate<IChunkDataModule>::AreYouDoneYet() {}

uint32 IChunkDataReceiverTemplate<IChunkDataModule>::GetChunkID() {
	CChunkDataReceiver *this;
}

CAutoPtr<IChunkDataModule,int> IChunkDataReceiverTemplate<IChunkDataModule>::CreateModule() {}

void IChunkDataReceiverTemplate<IChunkDataModule>::DeleteModule() {}

creator_function_return_type hamster::CHamsterObjectCreator<CMenuGui, IMenuGUI>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Menu_MenuGui.cppWxaaaa() {}
