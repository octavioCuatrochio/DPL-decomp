// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MENU_CMENUELEMENT_BUTTON_H
#define PROJECTS_DRIVER4_MENU_CMENUELEMENT_BUTTON_H

struct SMenuButtonExpData {
	uint8 nAllowInteraction;
	SMenuUserInteractionExpData navigation[10];
	char strOnUpCmd[32];
	char strOnDownCmd[32];
	char strOnLeftCmd[32];
	char strOnRightCmd[32];
	char strOnClickCmd[32];
	char strReqStateMsg[32];
	char strMouseWheelUpMsg[32];
	char strMouseWheelDownMsg[32];
	char strOnExtra1Cmd[32];
	char strOnExtra2Cmd[32];
	SMenuRotateExpData RotatoryData;
};

struct SMenuRotateGameData {
	int nRotating;
	int nDirection;
	MAreal fTargetX;
	MAreal fTargetY;
	MAreal fSpeedX;
	MAreal fSpeedY;
};

struct fixed_vector<fuz::fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>,4,ri::fuz_container_failure_policy> {
private:
	a4 m_array[36];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<fuz::fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>,4,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>& at();
	fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>& at();
	fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>& operator[]();
	fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>& operator[]();
	fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>* begin();
	fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>* begin();
	fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>* end();
	fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>* end();
	reverse_iterator<fuz::fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy> *> rbegin();
	reverse_iterator<const fuz::fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy> *> rbegin();
	reverse_iterator<fuz::fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy> *> rend();
	reverse_iterator<const fuz::fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy> *> rend();
	fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>& front();
	fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>& front();
	fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>& back();
	fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>& back();
	void push_back();
	void pop_back();
	fixed_vector<fuz::fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>,4,ri::fuz_container_failure_policy>& operator=();
	void assign();
	fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>* erase();
	fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>* erase();
	void clear();
	fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>* typed_array();
	fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>* typed_array();
	fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>* indexed_pointer();
	fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CMenuElement_Button : CMenuElement_Base {
private:
	static uint BUTTON_ELEMENT_CONTAINER_SIZE;
	static uint NUM_OF_CONTAINERS_IN_BUTTON;
	uint m_nState;
	fixed_vector<fuz::fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>,4,ri::fuz_container_failure_policy> m_buttonStates;
	SMenuButtonExpData m_ExtraData;
	SMenuRotateGameData m_RotateGameData;
	bool m_mouseOverHighlight;
	
public:
	CMenuElement_Button& operator=();
	CMenuElement_Button();
	CMenuElement_Button();
	/* vtable[1] */ virtual CMenuElement_Button(CMenuElement_Button*, int, void);
	/* vtable[2] */ virtual void Draw(CAutoPtr<IViewport,int> piViewport, uint8 containerID);
	/* vtable[3] */ virtual void Serialise(char *&pBuffer, SMenuDataSizes *pDataSizes, IMenuGUI *pOwner);
	/* vtable[4] */ virtual void GetNewIndex(EInputAction eAction, SGetMenuNavigationHelper &rsHelper, bool bReverse);
	/* vtable[5] */ virtual void GetMouseActions(EMouseEvent mouseEvent, SGetMenuNavigationHelper &rsHelper);
	/* vtable[6] */ virtual void TurnOn();
	/* vtable[7] */ virtual void TurnOff();
	/* vtable[8] */ virtual void Disable();
	/* vtable[9] */ virtual void Highlight(bool highlight);
	/* vtable[12] */ virtual uint GetState();
	/* vtable[10] */ virtual void GetHotspot(MAreal &topX, MAreal &topY, MAreal &width, MAreal &height);
	/* vtable[11] */ virtual bool CheckHotspot(MAreal xpos, MAreal ypos);
	/* vtable[16] */ virtual void SetPosition(MAreal xPos, MAreal yPos);
	/* vtable[22] */ virtual void StopRotating();
	/* vtable[21] */ virtual bool IsRotating();
	/* vtable[18] */ virtual bool IsRotatoryItem();
	/* vtable[20] */ virtual bool GetRotatoryItemDrawFlag();
	/* vtable[19] */ virtual void SetRotatoryItemDrawFlag(bool bOn);
	/* vtable[23] */ virtual void RotateProcess();
	/* vtable[24] */ virtual void SetRotateData(MAreal x, MAreal y, int nDir, uint16 nStepX, uint16 nStepY);
	/* vtable[13] */ virtual void ResetToOriginalState(bool bResetRotatory, bool bSkipActivateStage);
	/* vtable[15] */ virtual void ResetElementsScale();
	/* vtable[30] */ virtual bool FadeStep(int nEffectNum, SMenuEffect *pEffect);
	/* vtable[26] */ virtual void ForceElementsWithinToDeactivateStage();
	/* vtable[28] */ virtual bool IsListbox();
	/* vtable[27] */ virtual void ListCtrlButtonPressed(EInputAction eAction);
private:
	void CheckNavigation(int index, SGetMenuNavigationHelper &rsHelper);
};

extern __vtbl_ptr_type CMenuElement_Button virtual table[32];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CMenuElement_Button::~CMenuElement_Button(int __in_chrg);

#endif // PROJECTS_DRIVER4_MENU_CMENUELEMENT_BUTTON_H
