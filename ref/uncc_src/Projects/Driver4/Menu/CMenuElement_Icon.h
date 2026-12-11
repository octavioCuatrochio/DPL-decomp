// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MENU_CMENUELEMENT_ICON_H
#define PROJECTS_DRIVER4_MENU_CMENUELEMENT_ICON_H

struct SMenuIconExpData {
	uint16 nTextureIndex;
};

struct CMenuElement_Icon : CMenuElement_Base {
	SMenuIconExpData m_ExtraData;
	SMenuElementOffsetData m_OffsetData;
	
	CMenuElement_Icon& operator=();
	CMenuElement_Icon();
	CMenuElement_Icon();
	/* vtable[1] */ virtual CMenuElement_Icon(CMenuElement_Icon*, int, void);
	/* vtable[2] */ virtual void Draw(CAutoPtr<IViewport,int> piViewport, uint8 containerID);
	/* vtable[3] */ virtual void Serialise(char *&pBuffer, SMenuDataSizes *pDataSizes, IMenuGUI *pOwner);
	/* vtable[16] */ virtual void SetPosition(MAreal xPos, MAreal yPos);
	/* vtable[14] */ virtual void Reset(bool bSkipActivateStage);
};

extern __vtbl_ptr_type CMenuElement_Icon virtual table[31];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CMenuElement_Icon::~CMenuElement_Icon(int __in_chrg);

#endif // PROJECTS_DRIVER4_MENU_CMENUELEMENT_ICON_H
