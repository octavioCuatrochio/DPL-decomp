// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MENU_CMENUELEMENT_BASE_H
#define PROJECTS_DRIVER4_MENU_CMENUELEMENT_BASE_H

struct CMenuElement_Base {
	SMenuBaseExpData m_BaseExpData;
	SMenuExpBackupData m_BackupData;
	CAutoPtr<IMenuGUI,int> m_pGui;
	CMenuEffects *m_pCEffects;
	__vtbl_ptr_type *$vf25415;
	
	CMenuElement_Base& operator=();
	CMenuElement_Base();
	CMenuElement_Base();
	/* vtable[1] */ virtual CMenuElement_Base(CMenuElement_Base*, int, void);
	/* vtable[2] */ virtual void Draw(CAutoPtr<IViewport,int> piViewport, uint8 containerID);
	/* vtable[3] */ virtual void Serialise(char *&pBuffer, SMenuDataSizes *pDataSizes, IMenuGUI *pOwner);
	/* vtable[4] */ virtual void GetNewIndex();
	/* vtable[5] */ virtual void GetMouseActions();
	/* vtable[6] */ virtual void TurnOn();
	/* vtable[7] */ virtual void TurnOff();
	/* vtable[8] */ virtual void Disable();
	/* vtable[9] */ virtual void Highlight();
	/* vtable[10] */ virtual void GetHotspot();
	/* vtable[11] */ virtual bool CheckHotspot();
	/* vtable[12] */ virtual uint GetState();
	/* vtable[13] */ virtual void ResetToOriginalState(bool bResetRotatory, bool bSkipActivateStage);
	/* vtable[14] */ virtual void Reset(bool bSkipActivateStage);
	/* vtable[15] */ virtual void ResetElementsScale();
	/* vtable[16] */ virtual void SetPosition();
	/* vtable[17] */ virtual void GetPosition(MAreal &xPos, MAreal &yPos);
	/* vtable[18] */ virtual bool IsRotatoryItem();
	/* vtable[19] */ virtual void SetRotatoryItemDrawFlag();
	/* vtable[20] */ virtual bool GetRotatoryItemDrawFlag();
	/* vtable[21] */ virtual bool IsRotating();
	/* vtable[22] */ virtual void StopRotating();
	/* vtable[23] */ virtual void RotateProcess();
	/* vtable[24] */ virtual void SetRotateData();
	/* vtable[25] */ virtual void ButtonTextMonitoring();
	/* vtable[26] */ virtual void ForceElementsWithinToDeactivateStage();
	/* vtable[27] */ virtual void ListCtrlButtonPressed(EInputAction eAction);
	/* vtable[28] */ virtual bool IsListbox(char *strListName);
	/* vtable[29] */ virtual bool IsListbox();
	void ReleaseEffectsMemory();
	void AllocateEffectsMemoryAndInit();
	void FillBackupData(uint8 nFlag);
	void RestoreBackupPosition();
};

extern __vtbl_ptr_type CMenuElement_Base virtual table[31];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CMenuElement_Base::~CMenuElement_Base(int __in_chrg);
void ReadMenuData(void *pDest, uint32 dataSize, char *&pBuffer);
void ReadMenuData(void *pDest, uint32 wantedLoadSize, uint32 dataSize, char *&pBuffer);
CMenuEffects* CMenuEffects * PlacementConstructObjects<CMenuEffects>(size_t num);
void void PlacementDeleteObjects<CMenuEffects>(CMenuEffects *base, size_t num);

#endif // PROJECTS_DRIVER4_MENU_CMENUELEMENT_BASE_H
