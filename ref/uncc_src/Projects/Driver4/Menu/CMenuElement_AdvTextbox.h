// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MENU_CMENUELEMENT_ADVTEXTBOX_H
#define PROJECTS_DRIVER4_MENU_CMENUELEMENT_ADVTEXTBOX_H

struct SMenuAdvTextExpData {
	short unsigned int nStringIndex[12];
	uint8 nFontIndex;
	uint8 nJustify;
	MAreal fXScale;
	MAreal fYScale;
	MAreal fSpacing;
	char strReqValueMsg[32];
	char strReqTextMsg[32];
};

struct CMenuElement_AdvTextbox : CMenuElement_Base {
	SMenuAdvTextExpData m_ExtraData;
	SMenuElementOffsetData m_OffsetData;
	
	CMenuElement_AdvTextbox& operator=();
	CMenuElement_AdvTextbox();
	CMenuElement_AdvTextbox();
	/* vtable[1] */ virtual CMenuElement_AdvTextbox(CMenuElement_AdvTextbox*, int, void);
	/* vtable[2] */ virtual void Draw(CAutoPtr<IViewport,int> piViewport);
	/* vtable[3] */ virtual void Serialise(char *&pBuffer, SMenuDataSizes *pDataSizes, IMenuGUI *pOwner);
	/* vtable[16] */ virtual void SetPosition(MAreal xPos, MAreal yPos);
	/* vtable[14] */ virtual void Reset(bool bSkipActivateStage);
};

extern __vtbl_ptr_type CMenuElement_AdvTextbox virtual table[31];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CMenuElement_AdvTextbox::~CMenuElement_AdvTextbox(int __in_chrg);

#endif // PROJECTS_DRIVER4_MENU_CMENUELEMENT_ADVTEXTBOX_H
