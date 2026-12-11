// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MENU_MENUSCREEN_H
#define PROJECTS_DRIVER4_MENU_MENUSCREEN_H

struct SMenuScreenExpData {
	char strScreenTag[8];
	int32 nBackgroundTextureIndex;
	uint32 nDefaultButtonIndex;
	uint8 bKeepOffStack;
	char strActivateMsg[32];
	char strCancelMsg[32];
	uint8 bClearStack;
	uint8 bDisableDropBack;
	uint8 nRotateItems;
	uint8 nRotateStepsX;
	uint8 nRotateStepsY;
	uint8 nRotateMode;
	uint8 nActivateEffectsFlag;
	int16 nMaterialChunkIndex;
};

struct SMouseHelper {
	bool haveEvent;
	EMouseEvent mouseEvent;
	float xPos;
	float yPos;
};

struct SDisableChecks {
	EInputAction eAction;
	uint32 nCount;
	bool bRotatoryMode;
	bool bAutoDropback;
};

struct fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,64,ri::fuz_container_failure_policy> {
private:
	a4 m_array[64];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,64,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<CMenuElement_Base,int>& at();
	CAutoPtr<CMenuElement_Base,int>& at();
	CAutoPtr<CMenuElement_Base,int>& operator[]();
	CAutoPtr<CMenuElement_Base,int>& operator[]();
	CAutoPtr<CMenuElement_Base,int>* begin();
	CAutoPtr<CMenuElement_Base,int>* begin();
	CAutoPtr<CMenuElement_Base,int>* end();
	CAutoPtr<CMenuElement_Base,int>* end();
	reverse_iterator<hamster::CAutoPtr<CMenuElement_Base,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<CMenuElement_Base,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<CMenuElement_Base,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<CMenuElement_Base,int> *> rend();
	CAutoPtr<CMenuElement_Base,int>& front();
	CAutoPtr<CMenuElement_Base,int>& front();
	CAutoPtr<CMenuElement_Base,int>& back();
	CAutoPtr<CMenuElement_Base,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,64,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<CMenuElement_Base,int>* erase();
	CAutoPtr<CMenuElement_Base,int>* erase();
	void clear();
	CAutoPtr<CMenuElement_Base,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<CMenuElement_Base,int>* typed_array();
	CAutoPtr<CMenuElement_Base,int>* typed_array();
	CAutoPtr<CMenuElement_Base,int>* indexed_pointer();
	CAutoPtr<CMenuElement_Base,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CMenuScreen {
	bool m_bSpoolMode;
	bool m_bSkipSetActiveButton;
	uint32 m_nButtonCount;
private:
	fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,64,ri::fuz_container_failure_policy> m_menuElements;
	SMenuScreenExpData m_ExpData;
	SMouseHelper m_mouseData;
	uint32 m_nSelectedButtonIndex;
	bool m_bAllowMouseSelect;
	SDisableChecks m_DisableChecks;
	
public:
	CMenuScreen& operator=();
	CMenuScreen();
	CMenuScreen();
	CMenuScreen(CMenuScreen*, int, void);
	void Serialise(char *&pBuffer, SMenuDataSizes *pDataSizes, IMenuGUI *pOwner);
	void Draw(CAutoPtr<IViewport,int> piViewport, uint8 containerID);
	void Step(SGetMenuNavigationHelper &rsHelper);
	void Activate(bool bActivateDefaultButton);
	void DeActivate(bool bSkipDeactivateEffects);
	void SetActiveButton(uint32 index);
	uint32 GetActiveButton();
	void ResetElements(bool bSkipActivateStage);
	void ResetButtons(bool bSkipActivateStage, bool bResetRotatory, bool bResetDefaultButton);
	bool IsAllDeactivateEffectsFinished();
	bool KeepOffStack();
	bool DisableDropBack();
	bool ClearStack();
	char* GetTag();
	bool TriggerActivateEffecsOnCurrentScreen();
	bool TriggerActivateEffecsOnPreviousScreen();
	bool TriggerActivateEffecsOnNextScreen();
private:
	void ActivateDefaultButton();
	bool CheckMenuElementIndex();
	bool ProcessMouse(SGetMenuNavigationHelper &rsHelper);
	bool IsMenuButtonPressed(EInputAction eInputAction, SGetMenuNavigationHelper &rsHelper);
	bool WorkoutNextButton(EInputAction action, SGetMenuNavigationHelper &rsHelper);
	int32 GetEndOfListIndex(EInputAction action, SGetMenuNavigationHelper &rsHelper, uint32 nCurIndex, uint32 nTotalItems);
	void StartRotatingItems(EInputAction action, SGetMenuNavigationHelper &rsHelper);
	void StopRotataryItemsMovement();
	bool IsNextButtonRotatoryItem(EInputAction action, SGetMenuNavigationHelper &rsHelper);
	bool IsNextButtonDrawFlagOn(EInputAction action, SGetMenuNavigationHelper &rsHelper);
	void ResetDisableChecksVars();
	void AdvanceDisabledSelectedButton(SGetMenuNavigationHelper &rsHelper);
	bool GetNextButtonForDisableChecks(EInputAction action, SGetMenuNavigationHelper &rsHelper);
};

struct SGetMenuNavigationHelper {
	MenuInputs &inputs;
	SMouseHelper mouseHelper;
	uint32 actionWanted;
	int32 index;
	char *message;
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_MENU_MENUSCREEN_H
