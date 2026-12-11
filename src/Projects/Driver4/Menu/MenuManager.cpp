// STATUS: PORTED untested: 0x1e46c0(ctor: PS2 crashes on garbage singleton) 0x1e4b40 0x1e4ef8 0x1e5198 0x1e53b0 0x1e54e8 0x1e5570 0x1e55f8 0x1e5720 0x1e57e0 0x1e5878 0x1e5920 (mocked equal_range returns garbage nodes; reviewed vs asm) 0x1e56d0(tester: reference result). Tester gap: 0x1e5790 FAILs only when the mocked equal_range__c returns a null node (null + field offset)
// bucket: auto   PS2 file: Projects/Driver4/Menu/MenuManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Menu/MenuManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"
#include <cstdio>
#include <cstring>

namespace {
using MenuList = decltype(((CMenuManager *)nullptr)->m_menuMap.m_list);
using MenuNode = fuz_inline::node_t<MenuList>;

// Inlined in every caller: the BootUp / MemoryUnit / NameEntry menus (3..5) live in the Pause menu's slot.
static inline EMenu MenuKey(EMenu eMenuID) {
	if ((int)eMenuID < 6 && !((int)eMenuID < 3)) return EMenu_Pause;
	return eMenuID;
}

// fixed_map::find (inlined): equal_range, an empty range is end().
static inline struct fixed_list_node_pointers *FindMenu(CMenuManager *self, EMenu &key) {
	auto er = self->m_menuMap.equal_range(key);
	if (er.first.debug.ptr == er.second.debug.ptr) return &self->m_menuMap.m_list.m_end;
	return er.first.debug.ptr;
}
static inline struct fixed_list_node_pointers *FindMenuConst(CMenuManager *self, EMenu &key) {
	auto er = self->m_menuMap.equal_range__c(key);
	if (er.first.debug.ptr == er.second.debug.ptr) return &self->m_menuMap.m_list.m_end;
	return er.first.debug.ptr;
}

// The SMenuHelper of a map position (the PS2 does this on end() too: it reads past the sentinel).
static inline struct SMenuHelper &MenuHelperAt(struct fixed_list_node_pointers *p) {
	return fuz_inline::value<MenuNode>(p).second;
}

static inline hamster__CAutoPtr_IMouseEvent2D_int_ MouseObserver(IMenuGUI *gui) {
	// the IMouseEvent2D base of the GUI (null stays null); the CAutoPtr is a 4-byte opaque value in dpl.h
	IMouseEvent2D *observer = static_cast<IMouseEvent2D *>(gui);
	return (hamster__CAutoPtr_IMouseEvent2D_int_)(int)(intptr_t)observer;
}
} // namespace

// 0x1e46c0 CMenuManager::CMenuManager
CMenuManager::CMenuManager() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
	fuz_inline::init(this->m_menuMap.m_list);
	fuz_inline::init(this->m_loadingMenuIterators);
	this->m_menuLocale = (ELanguage)(int)((CProfileSettings *)_7hamster_g_aSingletons[ESingletonType_ProfileSettings])->m_current.sLocale.eTextLocale;
	IMenuViewer *viewer = (IMenuViewer *)hamster__CreateObject(EFactoryType_MenuViewer);
	hamster__GetFactoryName(EFactoryType_MenuViewer);
	this->m_piMenuViewer.m_pPointer = viewer;
	this->m_bUserInput = true;
	this->m_bDeactivating = false;
	this->m_eActiveMenuId = EMenu_None;
	this->m_nActiveTextId = 0;
	this->m_nDelayCount = 0;
	this->m_eDelayMenu = EMenu_None;
	this->m_szDelayTag = nullptr;
}

// 0x1e47b0 CMenuManager::~CMenuManager
CMenuManager::~CMenuManager() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IMenuViewer_int_ &rpiObject;
	// struct void_hamster__SHamsterDelete d;
	// struct CAutoPtr_IMenuViewer_int_ &r;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// int __in_chrg;
	void_hamster__SHamsterDelete d;
	d(this->m_piMenuViewer.m_pPointer);
	// the m_loadingMenuIterators destructor walks the list doing nothing (trivial elements);
	// m_menuMap's destructor (0x3abce8) runs after this body, as on the PS2.
}

// 0x1e4870 CMenuManager::Step
void CMenuManager::Step(EMenu eMenuID) {
	// locals in the PS2 build (incl. inlined callees):
	// EMenu eMenuID;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	if (this->m_nDelayCount > 0) {
		int32 count = this->m_nDelayCount - 1;
		this->m_nDelayCount = count;
		if (count > 0) return;
		this->SetScreen(this->m_eDelayMenu, this->m_szDelayTag, 0);   // vtable[24]
		this->m_szDelayTag = nullptr;
		this->m_nDelayCount = 0;
		this->m_eDelayMenu = EMenu_None;
	}
	EMenu key = MenuKey(eMenuID);
	struct fixed_list_node_pointers *pos = FindMenu(this, key);
	IMenuViewer *viewer = MenuHelperAt(pos).m_piViewer.m_pPointer;
	if (viewer != nullptr) viewer->Step();
}

// 0x1e4950 CMenuManager::AreYouDoneYet
bool CMenuManager::AreYouDoneYet() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ itMenus;
	// bool bAllDone;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct fixed_list_node_pointers *ptrs;
	// struct void_hamster__SHamsterDelete d;
	// struct fixed_list_node_pointers *prev;
	// struct fixed_list_node_pointers *next;
	using LoadNode = fuz_inline::node_t<decltype(this->m_loadingMenuIterators)>;
	struct fixed_list_node_pointers *end = &this->m_loadingMenuIterators.m_end;
	struct fixed_list_node_pointers *it = this->m_loadingMenuIterators.m_end.next;
	bool bAllDone = true;
	while (it != end) {
		struct SMenuHelper &helper = MenuHelperAt(fuz_inline::value<LoadNode>(it).debug.ptr);
		if (!helper.m_piChunkBuffer.m_pPointer->AreYouDoneYet()) {
			it = it->next;
			bAllDone = false;
			continue;
		}
		if (helper.m_bLoading) {
			helper.m_piChunkBuffer.m_pPointer->Activate();
		} else {
			void_hamster__SHamsterDelete d;
			d(helper.m_piChunkBuffer.m_pPointer);
			// m_menuMap.erase(*it), inlined
			struct fixed_list_node_pointers *mapPos = fuz_inline::value<LoadNode>(it).debug.ptr;
			IMenuGUI *gui = helper.m_piMenuGui.m_pPointer;
			struct fixed_list_node_pointers *prev = mapPos->prev;
			struct fixed_list_node_pointers *next = mapPos->next;
			prev->next = next;
			next->prev = prev;
			MenuHelperAt(mapPos).m_fileChunker.~CFileChunker();
			mapPos->prev = this->m_menuMap.m_list.m_allocator.m_next_free;
			this->m_menuMap.m_list.m_allocator.m_next_free = mapPos;
			this->m_menuMap.m_list.m_allocator.m_num_freed = this->m_menuMap.m_list.m_allocator.m_num_freed + 1;
			this->m_menuMap.m_list.m_allocator.m_size = this->m_menuMap.m_list.m_allocator.m_size - 1;
			void_hamster__SHamsterDelete d2;
			d2(gui);
		}
		struct fixed_list_node_pointers *next = it->next;
		fuz_inline::erase(this->m_loadingMenuIterators, it);
		it = next;
	}
	return bAllDone;
}

// 0x1e4ac8 CMenuManager::IsLoaded
bool CMenuManager::IsLoaded(EMenu eMenuID) {
	// locals in the PS2 build (incl. inlined callees):
	// EMenu eMenuID;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	EMenu key = MenuKey(eMenuID);
	return FindMenu(this, key) != &this->m_menuMap.m_list.m_end;
}

// 0x1e4b40 CMenuManager::LoadMenu
void CMenuManager::LoadMenu(char *szMenuFilename, EMenu eMenuID, bool bLoadToSuperregion) {
	// locals in the PS2 build (incl. inlined callees):
	// char szFilename[128];
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____bool_ insertionResult;
	// struct SMenuHelper &rMenuHelper;
	// struct CAutoPtr_IChunkDataManager_int_ aManagers[2];
	// uint8 cid;
	// EMenu eMenuID;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// creator_function_return_type p;
	// struct fixed_node_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_node_pointers_ *to;
	// void *place;
	// struct fixed_list_node_pointers *ptrs;
	// struct IMenuGUI *p;
	// struct IChunkDataManager *from;
	// struct CMenuManager *pToCopy;
	// struct CMenuManager *from;
	// struct CMenuManager *p;
	char szFilename[128];
	EMenu key = MenuKey(eMenuID);
	this->m_menuMap.equal_range(key);   // result unused (overwritten by insert's)
	sprintf(szFilename, "LANG:%s.TXT", szMenuFilename);
	this->m_nActiveTextId = (uint32)((ITextManager *)_7hamster_g_aSingletons[ESingletonType_TextManager])->LoadText(szFilename);
	sprintf(szFilename, "TERR:%s.MEC", szMenuFilename);
	IMenuGUI *gui = (IMenuGUI *)hamster__CreateObject(EFactoryType_MenuGui);
	hamster__GetFactoryName(EFactoryType_MenuGui);

	struct fixed_list_node_pointers *inserted;
	{
		// m_menuMap.insert(make_pair(key, SMenuHelper())): the default SMenuHelper leaves m_textID, m_bLoading and
		// m_szMenuFilename uninitialised on the PS2 (copied as garbage); zero here.
		struct SMenuHelper defaultHelper;
		defaultHelper.m_piChunkBuffer.m_pPointer = nullptr;
		defaultHelper.m_piMenuGui.m_pPointer = nullptr;
		defaultHelper.m_piViewer.m_pPointer = nullptr;
		defaultHelper.m_textID = 0;
		defaultHelper.m_bLoading = false;
		memset(defaultHelper.m_szMenuFilename, 0, sizeof defaultHelper.m_szMenuFilename);
		struct pair_const_EMenu_CMenuManager__SMenuHelper_ val{key, defaultHelper};
		inserted = this->m_menuMap.insert(val).first.debug.ptr;
	}   // ~CFileChunker of val, then of defaultHelper
	this->itLoadingOrUnloading.debug.ptr = inserted;

	// m_loadingMenuIterators.push_back(itLoadingOrUnloading), inlined (no capacity check)
	{
		struct fixed_list_node_pointers *node = this->m_loadingMenuIterators.m_allocator.m_next_free;
		auto *loadNode = fuz_inline::node_of<fuz_inline::node_t<decltype(this->m_loadingMenuIterators)>>(node);
		if (this->m_loadingMenuIterators.m_allocator.m_num_freed != 0) {
			loadNode->value.debug.ptr = inserted;
			this->m_loadingMenuIterators.m_allocator.m_next_free = node->prev;
			this->m_loadingMenuIterators.m_allocator.m_num_freed = this->m_loadingMenuIterators.m_allocator.m_num_freed - 1;
		} else {
			loadNode->value.debug.ptr = inserted;
			this->m_loadingMenuIterators.m_allocator.m_next_free = fuz_inline::links(loadNode + 1);
		}
		this->m_loadingMenuIterators.m_allocator.m_size = this->m_loadingMenuIterators.m_allocator.m_size + 1;
		node->prev = this->m_loadingMenuIterators.m_end.prev;
		node->next = &this->m_loadingMenuIterators.m_end;
		this->m_loadingMenuIterators.m_end.prev->next = node;
		this->m_loadingMenuIterators.m_end.prev = node;
	}

	struct SMenuHelper &rMenuHelper = MenuHelperAt(this->itLoadingOrUnloading.debug.ptr);
	rMenuHelper.m_piMenuGui.m_pPointer = gui;
	rMenuHelper.m_bLoading = true;
	rMenuHelper.m_textID = this->m_nActiveTextId;
	strcpy(rMenuHelper.m_szMenuFilename, szMenuFilename);
	rMenuHelper.m_fileChunker.OpenChunks(szFilename);

	struct CAutoPtr_IChunkDataManager_int_ aManagers[2];
	aManagers[0].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[4];
	aManagers[1].m_pPointer = static_cast<IChunkDataManager *>(rMenuHelper.m_piMenuGui.m_pPointer);
	IChunkBuffer *buffer = (IChunkBuffer *)hamster__CreateObject(EFactoryType_ChunkBuffer);
	hamster__GetFactoryName(EFactoryType_ChunkBuffer);
	rMenuHelper.m_piChunkBuffer.m_pPointer = buffer;
	memorylogging_opentag((char *)"Chunk Buffer: Menu chunk");
	struct CAutoPtr_IChunkMemoryPool_int_ heap;
	heap.m_pPointer = bLoadToSuperregion ? static_cast<IChunkMemoryPool *>(&gLoadToSR) : nullptr;
	rMenuHelper.m_piChunkBuffer.m_pPointer->Initialise(&aManagers[0], &aManagers[2], 0, heap);
	memorylogging_closetag();
	uint32 cid = (this->m_menuMap.m_list.m_allocator.m_size + 0x23) & 0xff;
	if (cid >= 0x28) cid = (cid + 6) & 0xff;
	rMenuHelper.m_piChunkBuffer.m_pPointer->RegisterData(cid, rMenuHelper.m_fileChunker, 0);
	aManagers[0].m_pPointer = nullptr;
	aManagers[1].m_pPointer = nullptr;
	rMenuHelper.m_piMenuGui.m_pPointer->SetLoadedToSuperRegionFlag(bLoadToSuperregion);
	((ITaskManager *)_7hamster_g_aSingletons[ESingletonType_TaskManager])->AddTask(CAutoPtr_ITask_int_{static_cast<ITask *>(this)});
}

// 0x1e4ef8 CMenuManager::UnLoadMenu
void CMenuManager::UnLoadMenu(EMenu eMenuID) {
	// locals in the PS2 build (incl. inlined callees):
	// EMenu eMenuID;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ &val;
	// struct fixed_node_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_node_pointers_ *to;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ &from;
	// void *place;
	// struct fixed_list_node_pointers *ptrs;
	// struct CMenuManager *pToCopy;
	// struct CMenuManager *from;
	// struct CMenuManager *p;
	g_bMenuGone = true;
	EMenu key = MenuKey(eMenuID);
	this->itLoadingOrUnloading.debug.ptr = FindMenu(this, key);

	// m_loadingMenuIterators.push_back(itLoadingOrUnloading), inlined (no capacity check)
	{
		struct fixed_list_node_pointers *node = this->m_loadingMenuIterators.m_allocator.m_next_free;
		auto *loadNode = fuz_inline::node_of<fuz_inline::node_t<decltype(this->m_loadingMenuIterators)>>(node);
		if (this->m_loadingMenuIterators.m_allocator.m_num_freed != 0) {
			loadNode->value.debug.ptr = this->itLoadingOrUnloading.debug.ptr;
			this->m_loadingMenuIterators.m_allocator.m_next_free = node->prev;
			this->m_loadingMenuIterators.m_allocator.m_num_freed = this->m_loadingMenuIterators.m_allocator.m_num_freed - 1;
		} else {
			loadNode->value.debug.ptr = this->itLoadingOrUnloading.debug.ptr;
			this->m_loadingMenuIterators.m_allocator.m_next_free = fuz_inline::links(loadNode + 1);
		}
		this->m_loadingMenuIterators.m_allocator.m_size = this->m_loadingMenuIterators.m_allocator.m_size + 1;
		node->prev = this->m_loadingMenuIterators.m_end.prev;
		node->next = &this->m_loadingMenuIterators.m_end;
		this->m_loadingMenuIterators.m_end.prev->next = node;
		this->m_loadingMenuIterators.m_end.prev = node;
	}

	struct SMenuHelper &rMenuHelper = MenuHelperAt(this->itLoadingOrUnloading.debug.ptr);
	rMenuHelper.m_piChunkBuffer.m_pPointer->Deactivate();
	rMenuHelper.m_piChunkBuffer.m_pPointer->UnregisterData();
	rMenuHelper.m_bLoading = false;
	((ITextManager *)_7hamster_g_aSingletons[ESingletonType_TextManager])->UnloadText((RI_HTEXT)rMenuHelper.m_textID);
	((ITaskManager *)_7hamster_g_aSingletons[ESingletonType_TaskManager])->AddTask(CAutoPtr_ITask_int_{static_cast<ITask *>(this)});
}

// 0x1e5088 CMenuManager::ChangeMenuLanguage
void CMenuManager::ChangeMenuLanguage() {
	// locals in the PS2 build (incl. inlined callees):
	// ELanguage &__y;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ itMenu;
	// char szFilename[64];
	// RI_HTEXT hText;
	ITextManager *textManager = (ITextManager *)_7hamster_g_aSingletons[ESingletonType_TextManager];
	int locale = (int)((CProfileSettings *)_7hamster_g_aSingletons[ESingletonType_ProfileSettings])->m_current.sLocale.eTextLocale;
	if (locale == (int)this->m_menuLocale) return;
	this->m_menuLocale = (ELanguage)locale;
	char szFilename[64];
	for (struct fixed_list_node_pointers *itMenu = this->m_menuMap.m_list.m_end.next; itMenu != &this->m_menuMap.m_list.m_end;
	     itMenu = itMenu->next) {
		struct SMenuHelper &helper = MenuHelperAt(itMenu);
		sprintf(szFilename, "LANG:%s.TXT", helper.m_szMenuFilename);
		RI_HTEXT hText = textManager->LoadText(szFilename);
		if (hText != -1) {
			if (this->m_nActiveTextId == helper.m_textID) this->m_nActiveTextId = (uint32)hText;
			textManager->UnloadText((RI_HTEXT)helper.m_textID);
			helper.m_textID = (uint32)hText;
		}
	}
}

// 0x1e5198 CMenuManager::ActivateMenu
void CMenuManager::ActivateMenu(EMenu eMenuID) {
	// locals in the PS2 build (incl. inlined callees):
	// EMenu eMenuID;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// struct IMenuGUI *p;
	EMenu key = MenuKey(eMenuID);
	struct SMenuHelper &helper = MenuHelperAt(FindMenu(this, key));
	IMenuViewer *viewer = this->m_piMenuViewer.m_pPointer;
	this->m_eActiveMenuId = key;
	helper.m_piViewer.m_pPointer = viewer;
	viewer->SetDataPtr(helper.m_piMenuGui);
	this->m_nActiveTextId = helper.m_textID;
	((IMouseControl *)_7hamster_g_aSingletons[EObjectType_MouseControl])->RegisterObserver(MouseObserver(helper.m_piMenuGui.m_pPointer));
	this->m_piMenuViewer.m_pPointer->StepInputMaps();
}

// 0x1e5298 CMenuManager::DeActivateMenu
void CMenuManager::DeActivateMenu(EMenu eMenuID) {
	// locals in the PS2 build (incl. inlined callees):
	// EMenu eMenuID;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// struct IMenuGUI *p;
	EMenu key = MenuKey(eMenuID);
	struct SMenuHelper &helper = MenuHelperAt(FindMenu(this, key));
	if (key != this->m_eActiveMenuId) return;
	((IMenuScreenLoader *)_7hamster_g_aSingletons[ESingletonType_MenuScreenLoader])->UnloadMaterials(nullptr, true);
	((IMouseControl *)_7hamster_g_aSingletons[EObjectType_MouseControl])->UnregisterObserver(MouseObserver(helper.m_piMenuGui.m_pPointer));
	struct CAutoPtr_IMenuGUI_int_ none;
	none.m_pPointer = nullptr;
	helper.m_piViewer.m_pPointer->SetDataPtr(none);
	helper.m_piViewer.m_pPointer = nullptr;
	this->m_eDelayMenu = EMenu_None;
	this->m_eActiveMenuId = EMenu_None;
	this->m_nDelayCount = 0;
	this->m_szDelayTag = nullptr;
}

// 0x1e53b0 CMenuManager::GetScreenTag
char *CMenuManager::GetScreenTag(EMenu eMenuID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	EMenu key = MenuKey(eMenuID);
	return MenuHelperAt(FindMenuConst(this, key)).m_piMenuGui.m_pPointer->GetScreenTag();
}

// 0x1e5438 CMenuManager::SetScreen
bool CMenuManager::SetScreen(EMenu eMenuID, char *strName, int32 nFrameDelay) {
	// locals in the PS2 build (incl. inlined callees):
	// EMenu eMenuID;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	if (nFrameDelay > 0) {
		this->m_szDelayTag = strName;
		this->m_nDelayCount = nFrameDelay;
		this->m_eDelayMenu = eMenuID;
		return false;
	}
	EMenu key = MenuKey(eMenuID);
	return MenuHelperAt(FindMenu(this, key)).m_piMenuGui.m_pPointer->SetScreen(strName);
}

// 0x1e54e8 CMenuManager::GetActiveButton
uint32 CMenuManager::GetActiveButton(EMenu eMenuID) {
	// locals in the PS2 build (incl. inlined callees):
	// EMenu eMenuID;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	EMenu key = MenuKey(eMenuID);
	return MenuHelperAt(FindMenu(this, key)).m_piMenuGui.m_pPointer->GetActiveButton();
}

// 0x1e5570 CMenuManager::GetScreenStackDepth
uint32 CMenuManager::GetScreenStackDepth(EMenu eMenuID) {
	// locals in the PS2 build (incl. inlined callees):
	// EMenu eMenuID;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	EMenu key = MenuKey(eMenuID);
	return MenuHelperAt(FindMenu(this, key)).m_piMenuGui.m_pPointer->GetScreenStackDepth();
}

// 0x1e55f8 CMenuManager::ResetScreen
void CMenuManager::ResetScreen(EMenu eMenuID) {
	// locals in the PS2 build (incl. inlined callees):
	// EMenu eMenuID;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	EMenu key = MenuKey(eMenuID);
	MenuHelperAt(FindMenu(this, key)).m_piMenuGui.m_pPointer->ResetScreen();
}

// 0x1e56c0 CMenuManager::EnableInput
void CMenuManager::EnableInput(bool bEnable) {
  this->m_bUserInput = bEnable;
  return;
}

// 0x1e56d0 CMenuManager::IsMenuExisted
bool CMenuManager::IsMenuExisted(char *szMenuFilename) {
	// locals in the PS2 build (incl. inlined callees):
	// char szFilename[128];
	// RI_HFILE cfile;
  RI_HFILE iHandle;
  char szFilename [128];

                    /* end of inlined section */
  sprintf(szFilename,(char *)"TERR:%s.MEC",szMenuFilename);
  iHandle = fileOpen(szFilename,0);
  if (iHandle != -1) {
    fileClose(iHandle);
  }
  return iHandle != -1;
}

// 0x1e5720 CMenuManager::GetGUIPointer
struct CAutoPtr_IMenuGUI_int_ CMenuManager::GetGUIPointer(EMenu eMenuID) {
	// locals in the PS2 build (incl. inlined callees):
	// EMenu eMenuID;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	EMenu key = MenuKey(eMenuID);
	struct CAutoPtr_IMenuGUI_int_ result;
	result.m_pPointer = MenuHelperAt(FindMenu(this, key)).m_piMenuGui.m_pPointer;
	return result;
}

// 0x1e5790 CMenuManager::GetActiveMenuFilename
char *CMenuManager::GetActiveMenuFilename() {
	// locals in the PS2 build (incl. inlined callees):
	// struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// the key is m_eActiveMenuId itself (no slot mapping)
	return MenuHelperAt(FindMenuConst(this, this->m_eActiveMenuId)).m_szMenuFilename;
}

// 0x1e57e0 CMenuManager::DropBack
void CMenuManager::DropBack(EMenu eMenuID, bool bSkipDeactivateEffects) {
	// locals in the PS2 build (incl. inlined callees):
	// EMenu eMenuID;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	EMenu key = MenuKey(eMenuID);
	MenuHelperAt(FindMenu(this, key)).m_piMenuGui.m_pPointer->DropBack(bSkipDeactivateEffects);
}

// 0x1e5878 CMenuManager::AddScreen
bool CMenuManager::AddScreen(EMenu eMenuID, char *scrName, bool bSkipDeactivateEffects) {
	// locals in the PS2 build (incl. inlined callees):
	// EMenu eMenuID;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	EMenu key = MenuKey(eMenuID);
	return MenuHelperAt(FindMenu(this, key)).m_piMenuGui.m_pPointer->AddScreen(scrName, bSkipDeactivateEffects);
}

// 0x1e5920 CMenuManager::SetActiveButton
void CMenuManager::SetActiveButton(EMenu eMenuID, uint32 nIndex) {
	// locals in the PS2 build (incl. inlined callees):
	// EMenu eMenuID;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	EMenu key = MenuKey(eMenuID);
	MenuHelperAt(FindMenu(this, key)).m_piMenuGui.m_pPointer->SetActiveButton(nIndex);
}

// 0x1e59b8 CMenuManager::IsScreenDeactivating
bool CMenuManager::IsScreenDeactivating() {
  return this->m_bDeactivating;
}

// 0x1e59c8 CMenuManager::SetScreenDeactivating
void CMenuManager::SetScreenDeactivating(bool bDeactivatingState) {
  this->m_bDeactivating = bDeactivatingState;
  return;
}

// 0x3abd70 CMenuManager::GetActiveMenuID
EMenu CMenuManager::GetActiveMenuID() {
  return this->m_eActiveMenuId;
}

// 0x3abd80 CMenuManager::GetTextFileID
uint32 CMenuManager::GetTextFileID() {
  return this->m_nActiveTextId;
}

// 0x3abd90 CMenuManager::GetInputState
bool CMenuManager::GetInputState() {
  return this->m_bUserInput;
}

// 0x3ac248 LoadSR::~LoadSR
LoadSR::~LoadSR() {

  return;
}

// 0x3ac278 LoadSR::mymalloc
void *LoadSR::mymalloc(size_t nAlloc, size_t align) {
  void *superRegionBufferAlignedAlloc;

  superRegionBufferAlignedAlloc = ((SpoolManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolManager]))->SuperRegionBufferAlignedAlloc(align, nAlloc);
  return superRegionBufferAlignedAlloc;
}

// 0x3ac2a8 LoadSR::myfree
void LoadSR::myfree(void *pData) {
  ((SpoolManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolManager]))->SuperRegionBufferAlignedFree(pData);
  return;
}
