// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MENU_CMENUELEMENT_LISTBOX_H
#define PROJECTS_DRIVER4_MENU_CMENUELEMENT_LISTBOX_H

struct SMenuListboxExpData {
	MAv4 v4SelColour;
	char strName[8];
	uint8 nNumToDisplay;
	uint8 nFontIndex;
	uint8 nJustify;
	uint8 pad;
	MAreal fXScale;
	MAreal fYScale;
	MAreal fSpacing;
};

struct SelectionList {
	UTF16 *string;
};

struct CMenuElement_Listbox : CMenuElement_Base {
	SMenuListboxExpData m_ExtraData;
	SMenuElementOffsetData m_OffsetData;
	void (*m_OnSelect)(/* parameters unknown */);
	unsigned int m_NameHash;
	static CMenuElement_Listbox *m_Head;
	CMenuElement_Listbox *m_Next;
	CMenuElement_Listbox *m_Last;
	CMenuElement_Listbox *m_SyncList;
	int m_nNumElements;
	SelectionList m_Selections[30];
	int m_nSelectedElement;
	int m_nHighLitedIndex;
	int m_nListOffset;
	
	CMenuElement_Listbox& operator=();
	CMenuElement_Listbox();
	CMenuElement_Listbox();
	/* vtable[1] */ virtual CMenuElement_Listbox(CMenuElement_Listbox*, int, void);
	/* vtable[2] */ virtual void Draw(CAutoPtr<IViewport,int> piViewport, uint8 containerID);
	/* vtable[3] */ virtual void Serialise(char *&pBuffer, SMenuDataSizes *pDataSizes, IMenuGUI *pOwner);
	/* vtable[16] */ virtual void SetPosition(MAreal xPos, MAreal yPos);
	/* vtable[14] */ virtual void Reset(bool bSkipActivateStage);
	/* vtable[27] */ virtual void ListCtrlButtonPressed(EInputAction eAction);
	/* vtable[28] */ virtual bool IsListbox(char *strListName);
	/* vtable[29] */ virtual bool IsListbox();
	int Add(UTF16 *selectionString);
	void Clear();
	static void LinkListBox(/* parameters unknown */);
	static CMenuElement_Listbox* FindListControl(/* parameters unknown */);
	int GetSelectedIndex();
private:
	static unsigned int GetHash(/* parameters unknown */);
	int GetNextIndexInList(int nCur);
	void OnSelect();
};

extern CMenuElement_Listbox *CMenuElement_Listbox::m_Head;
extern __vtbl_ptr_type CMenuElement_Listbox virtual table[31];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CMenuElement_Listbox::~CMenuElement_Listbox(int __in_chrg);

#endif // PROJECTS_DRIVER4_MENU_CMENUELEMENT_LISTBOX_H
