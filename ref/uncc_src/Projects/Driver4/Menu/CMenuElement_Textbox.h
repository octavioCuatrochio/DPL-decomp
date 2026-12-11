// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MENU_CMENUELEMENT_TEXTBOX_H
#define PROJECTS_DRIVER4_MENU_CMENUELEMENT_TEXTBOX_H

struct SMenuTextExpData {
	uint16 nStringIndex;
	uint8 nFontIndex;
	uint8 nJustify;
	MAreal fXScale;
	MAreal fYScale;
	MAreal fSpacing;
	int16 nScrollType;
	int16 nScrollSpeed;
	char strReqValueMsg[32];
	char strReqTextMsg[32];
};

struct SMenuTextScroll {
	EScrollState eState;
	UTF16 *utfString;
	uint16 nTimer;
	uint16 nPrefix;
	uint8 nFirstCharPos;
};

struct CMenuElement_Textbox : CMenuElement_Base {
	SMenuTextExpData m_ExtraData;
	SMenuElementOffsetData m_OffsetData;
private:
	SMenuTextScroll m_ScrollData;
	
public:
	CMenuElement_Textbox& operator=();
	CMenuElement_Textbox();
	CMenuElement_Textbox();
	/* vtable[1] */ virtual CMenuElement_Textbox(CMenuElement_Textbox*, int, void);
	/* vtable[2] */ virtual void Draw(CAutoPtr<IViewport,int> piViewport);
	/* vtable[3] */ virtual void Serialise(char *&pBuffer, SMenuDataSizes *pDataSizes, IMenuGUI *pOwner);
	/* vtable[16] */ virtual void SetPosition(MAreal xPos, MAreal yPos);
	/* vtable[14] */ virtual void Reset(bool bSkipActivateStage);
	/* vtable[25] */ virtual void ButtonTextMonitoring(uint nState);
private:
	bool IsStringFitted(FontSpecs &spec, UTF16 *utfText);
	bool IsStringFitted();
	uint16 GetCharactersCanBeFitted(FontSpecs &spec, UTF16 *utfText);
	uint16 GetCharactersCanBeFitted();
	UTF16* DoScrolling(FontSpecs &specs);
	void ResetScrollData();
};

extern __vtbl_ptr_type CMenuElement_Textbox virtual table[31];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CMenuElement_Textbox::~CMenuElement_Textbox(int __in_chrg);

#endif // PROJECTS_DRIVER4_MENU_CMENUELEMENT_TEXTBOX_H
