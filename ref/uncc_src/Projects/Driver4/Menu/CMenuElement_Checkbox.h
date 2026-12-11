// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MENU_CMENUELEMENT_CHECKBOX_H
#define PROJECTS_DRIVER4_MENU_CMENUELEMENT_CHECKBOX_H

struct SMenuCheckboxExpData {
	MAv4 v4Colour2;
	uint16 nTextureIndex1;
	uint16 nTextureIndex2;
	char strReqValueMsg[32];
};

struct CMenuElement_Checkbox : CMenuElement_Base {
	SMenuCheckboxExpData m_ExtraData;
	SMenuElementOffsetData m_OffsetData;
	
	CMenuElement_Checkbox& operator=();
	CMenuElement_Checkbox();
	CMenuElement_Checkbox();
	/* vtable[1] */ virtual CMenuElement_Checkbox(CMenuElement_Checkbox*, int, void);
	/* vtable[2] */ virtual void Draw(CAutoPtr<IViewport,int> piViewport, uint8 containerID);
	/* vtable[3] */ virtual void Serialise(char *&pBuffer, SMenuDataSizes *pDataSizes, IMenuGUI *pOwner);
	/* vtable[16] */ virtual void SetPosition(MAreal xPos, MAreal yPos);
	/* vtable[14] */ virtual void Reset(bool bSkipActivateStage);
};

extern __vtbl_ptr_type CMenuElement_Checkbox virtual table[31];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CMenuElement_Checkbox::~CMenuElement_Checkbox(int __in_chrg);

#endif // PROJECTS_DRIVER4_MENU_CMENUELEMENT_CHECKBOX_H
