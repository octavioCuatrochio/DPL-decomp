// STATUS: PORTED untested: 0x1ed738(GetCharactersCanBeFitted: PS2 crashed on every random input; reviewed twice vs asm) 0x1ed870(DoScrolling: PS2 crashed on every random input; reviewed twice vs asm)
// bucket: vecmath   PS2 file: Projects/Driver4/Menu/CMenuElement_Textbox.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Menu/CMenuElement_Textbox.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>

// 0x1ed738 CMenuElement_Textbox::GetCharactersCanBeFitted
uint16 CMenuElement_Textbox::GetCharactersCanBeFitted(struct FontSpecs &spec, UTF16 *utfText) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 v2Dim;
	// unsigned short tmp[256];
	// int nCount;
	CFontManager *pFonts = (CFontManager *)_7hamster_g_aSingletons[ESingletonType_FontManager];
	unsigned short tmp[256];
	memset(tmp, 0, sizeof(tmp));
	int len = 0;
	if (utfText[0] != 0) {
		const UTF16 *scan = utfText + 1;
		do {
			len = len + 1;
		} while (*scan++ != 0);
	}
	int remaining = len + 1;
	int limit = remaining;
	while (true) {
		int prev = limit;
		limit = limit - 1;   // number of characters to try this round
		if (!(prev > 0)) {
			return 0;
		}
		// copy at most `limit` characters
		unsigned short *dest = tmp;
		const UTF16 *src = utfText;
		unsigned short ch = *src;
		if (ch != 0 && limit > 0) {
			int budget = limit - 1;
			while (true) {
				*dest = ch;
				src = src + 1;
				ch = *src;
				dest = dest + 1;
				if (ch == 0) break;
				int test = budget;
				budget = budget - 1;
				if (!(test > 0)) break;
			}
		}
		*dest = 0;
		MAv2 v2Dim = pFonts->GetDimensions(false, spec, (UTF16 *)tmp);
		if (!(spec.w < v2Dim.m_Vector.v[0])) {
			return (uint16)limit;
		}
	}
}

// 0x1ed870 CMenuElement_Textbox::DoScrolling
UTF16 *CMenuElement_Textbox::DoScrolling(struct FontSpecs &specs) {
	// locals in the PS2 build (incl. inlined callees):
	// UTF16 *utfText;
	// unsigned short utfDisplay[256];
	// float fOriginalX;
	// int i;
	// unsigned short tmp[2];
	// struct MAv2 v2Dim;
	unsigned short *utfDisplay = CMenuElement_Textbox__DoScrolling__utfDisplay;
	int len = 0;
	uint32 textFileID = ((IMenuManager *)_7hamster_g_aSingletons[ESingletonType_MenuManager])->GetTextFileID();
	UTF16 *utfText = ((ITextManager *)_7hamster_g_aSingletons[ESingletonType_TextManager])->GetString(textFileID, this->m_ExtraData.nStringIndex);
	CFontManager *pFonts = (CFontManager *)_7hamster_g_aSingletons[ESingletonType_FontManager];
	while (utfText[len] != 0) {
		len = len + 1;
	}
	// first character (the PS2 copy loop stops after one character)
	{
		const UTF16 *src = utfText + this->m_ScrollData.nFirstCharPos;
		unsigned short *dest = utfDisplay;
		if (*src != 0) {
			*dest = *src;
			dest = dest + 1;
		}
		*dest = 0;
	}
	for (int i = 1; i < len; i++) {
		int idx = (int)this->m_ScrollData.nFirstCharPos + i;
		const UTF16 *src = (idx < len) ? utfText + idx : utfText + (idx - len);
		unsigned short *dest = utfDisplay + i;
		if (*src != 0) {
			*dest = *src;
			dest = dest + 1;
		}
		*dest = 0;
	}
	uint16 fitted = this->GetCharactersCanBeFitted(specs, utfDisplay);
	utfDisplay[fitted] = 0;
	uint16 timer = this->m_ScrollData.nTimer;
	this->m_ScrollData.nTimer = timer - 1;
	if (timer == 0) {
		this->m_ScrollData.nTimer = this->m_ExtraData.nScrollSpeed;
		if (this->m_ScrollData.eState == eScrollState_Idle) {
			this->m_ScrollData.eState = eScrollState_Left;
		} else {
			unsigned short tmp[2];
			tmp[0] = utfDisplay[0];
			tmp[1] = 0;
			MAv2 v2Dim = pFonts->GetDimensions(false, specs, (UTF16 *)tmp);
			float newX = this->m_OffsetData.fX - 0.0025f;
			float remaining = CMenuElement_Textbox__DoScrolling__fOriginalX - newX;
			this->m_OffsetData.fX = newX;
			if (v2Dim.m_Vector.v[0] <= remaining) {
				uint8 first = this->m_ScrollData.nFirstCharPos + 1;
				this->m_ScrollData.nFirstCharPos = first;
				this->m_OffsetData.fX = newX + v2Dim.m_Vector.v[0];
				if (!((int)first < len)) {
					this->m_ScrollData.nFirstCharPos = 0;
				}
			}
		}
	}
	return utfDisplay;
}

// 0x1edb50 CMenuElement_Textbox::ButtonTextMonitoring
void CMenuElement_Textbox::ButtonTextMonitoring(uint nState) {
	// locals in the PS2 build (incl. inlined callees):
	// struct FontSpecs specs;
	// struct MAv2 v2Dim;
	if (this->m_ExtraData.nScrollType == 0) {
		return;
	}
	FontSpecs specs;
	memset(&specs, 0, sizeof(specs));
	AP_SET4(specs.colour.m_Vector, 1.0f, 1.0f, 1.0f, 1.0f);
	specs.w = -1.0f;
	specs.yScale = 1.0f;
	specs.textType = 0;
	specs.x = 0.0f;
	specs.y = 0.0f;
	specs.xScale = 1.0f;
	specs.spacing = 0.0f;
	specs.justify = (EJustify)0;
	specs.flags = 0;
	specs.fontType = 0;
	specs.textType = (RI_HTEXT)((IMenuManager *)_7hamster_g_aSingletons[ESingletonType_MenuManager])->GetTextFileID();
	specs.x = this->m_BaseExpData.fTopLeftX;
	specs.w = this->m_BaseExpData.fSizeX;
	specs.y = this->m_BaseExpData.fTopLeftY;
	CMenuEffects *pEffects = this->m_pCEffects;
	specs.justify = (EJustify)this->m_ExtraData.nJustify;
	specs.xScale = this->m_ExtraData.fXScale;
	if (pEffects != nullptr) {
		specs.xScale = specs.xScale * pEffects->m_BaseEffCurData.fScale;
	}
	specs.yScale = this->m_ExtraData.fYScale;
	const MAv4 *pColour = &this->m_BaseExpData.v4Colour;
	if (pEffects != nullptr) {
		specs.yScale = specs.yScale * pEffects->m_BaseEffCurData.fScale;
		pColour = &pEffects->m_BaseEffCurData.v4Colour;
	}
	specs.spacing = this->m_ExtraData.fSpacing;
	AP_COPY4(specs.colour.m_Vector, pColour->m_Vector);
	if (pEffects != nullptr) {
		specs.spacing = specs.spacing + pEffects->m_BaseEffCurData.fSpacing;
	}
	CFontManager *pFonts = (CFontManager *)_7hamster_g_aSingletons[ESingletonType_FontManager];
	MAv2 v2Dim = pFonts->GetDimensions(false, specs, (uint32)this->m_ExtraData.nStringIndex);
	if (specs.w <= v2Dim.m_Vector.v[0]) {
		if (nState == 0) {
			this->m_ScrollData.utfString = this->DoScrolling(specs);
		} else {
			this->ResetScrollData();
		}
	} else {
		this->m_ScrollData.utfString = nullptr;
	}
}

// 0x1edcf0 CMenuElement_Textbox::Draw
void CMenuElement_Textbox::Draw(struct CAutoPtr_IViewport_int_ piViewport, unsigned char unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int values[4];
	// struct FontSpecs specs;
	// int32 *pValues;
	// struct SMenuTextPair *pMTP;
	// struct MAv2 v2Dim;
	uint32 values[4];
	FontSpecs specs;
	CFontManager *pFonts = (CFontManager *)_7hamster_g_aSingletons[ESingletonType_FontManager];
	memset(values, 0, 0x10);
	memset(&specs, 0, sizeof(specs));
	AP_SET4(specs.colour.m_Vector, 1.0f, 1.0f, 1.0f, 1.0f);
	specs.w = -1.0f;
	specs.yScale = 1.0f;
	specs.textType = 0;
	specs.x = 0.0f;
	specs.y = 0.0f;
	specs.xScale = 1.0f;
	specs.spacing = 0.0f;
	specs.justify = (EJustify)0;
	specs.flags = 0;
	specs.fontType = 0;
	specs.textType = (RI_HTEXT)((IMenuManager *)_7hamster_g_aSingletons[ESingletonType_MenuManager])->GetTextFileID();
	specs.x = this->m_BaseExpData.fTopLeftX;
	specs.y = this->m_BaseExpData.fTopLeftY;
	specs.w = this->m_BaseExpData.fSizeX;
	CMenuEffects *pCEffects = this->m_pCEffects;
	specs.justify = (EJustify)this->m_ExtraData.nJustify;
	specs.xScale = this->m_ExtraData.fXScale;
	if (pCEffects != nullptr) specs.xScale = specs.xScale * pCEffects->m_BaseEffCurData.fScale;
	specs.yScale = this->m_ExtraData.fYScale;
	if (pCEffects != nullptr) specs.yScale = specs.yScale * pCEffects->m_BaseEffCurData.fScale;
	AP_COPY4(specs.colour.m_Vector, this->m_BaseExpData.v4Colour.m_Vector);
	specs.spacing = this->m_ExtraData.fSpacing;
	if (pCEffects != nullptr) specs.spacing = specs.spacing + pCEffects->m_BaseEffCurData.fSpacing;
	if (pCEffects != nullptr) AP_F4(specs.colour.m_Vector)[3] = AP_F4(pCEffects->m_BaseEffCurData.v4Colour.m_Vector)[3] * AP_F4(specs.colour.m_Vector)[3];
	if (strcmp(this->m_ExtraData.strReqValueMsg, "<NoAction>") != 0) {
		int32 *pValues = ((IGameMenuLink *)_7hamster_g_aSingletons[ESingletonType_GameMenuLink])->GetMenuValues(this->m_ExtraData.strReqValueMsg);
		values[0] = pValues[0];
		values[1] = pValues[1];
		values[2] = pValues[2];
		values[3] = pValues[3];
	}
	// every Print below passes values[0..3] as varargs for the text's format (as the PS2 calls do)
	bool drawScrollText = false;
	if (strcmp(this->m_ExtraData.strReqTextMsg, "<NoAction>") != 0) {
		SMenuTextPair *pMTP = ((IGameMenuLink *)_7hamster_g_aSingletons[ESingletonType_GameMenuLink])->GetMenuText(this->m_ExtraData.strReqTextMsg);
		if (pMTP->szText != nullptr) {
			pFonts->Print(piViewport, specs, pMTP->szText, values[0], values[1], values[2], values[3]);
			return;
		}
		if (pMTP->szDebugText != nullptr) {
			pFonts->Print(piViewport, specs, pMTP->szDebugText, values[0], values[1], values[2], values[3]);
			return;
		}
	}
	if (this->m_ExtraData.nScrollType > 0) {
		MAv2 v2Dim = pFonts->GetDimensions(false, specs, (uint32)this->m_ExtraData.nStringIndex);
		drawScrollText = (specs.w <= v2Dim.m_Vector.v[0]);
	}
	if (!drawScrollText) {
		pFonts->Print(piViewport, specs, (uint32)this->m_ExtraData.nStringIndex, values[0], values[1], values[2], values[3]);
		return;
	}
	UTF16 *utfString = this->m_ScrollData.utfString;
	if (utfString == nullptr) {
		return;
	}
	if (*utfString == 0) {
		return;
	}
	pFonts->Print(piViewport, specs, utfString, values[0], values[1], values[2], values[3]);
}

// 0x1ee0e8 CMenuElement_Textbox::~CMenuElement_Textbox
CMenuElement_Textbox::~CMenuElement_Textbox() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;

  (((CMenuElement_Base *)this))->CMenuElement_Base::ReleaseEffectsMemory();

  return;
}

// 0x1ee140 CMenuElement_Textbox::Serialise
void CMenuElement_Textbox::Serialise(char *&pBuffer, struct SMenuDataSizes *pDataSizes, struct IMenuGUI *pOwner) {
	auto *pBuffer__p = &pBuffer;
  (this->m_OffsetData).fX = 0.0f;
  (this->m_OffsetData).fY = 0.0f;
  ((CMenuElement_Base *)((CMenuElement_Base *)this))->CMenuElement_Base::Serialise(*(pBuffer__p), pDataSizes, pOwner);
  ReadMenuData(&this->m_ExtraData, pDataSizes->nTextElement, 0x54, *pBuffer__p);
  ((CMenuElement_Base *)((CMenuElement_Base *)this))->CMenuElement_Base::FillBackupData('\0');
  ((CMenuElement_Base *)((CMenuElement_Base *)this))->CMenuElement_Base::AllocateEffectsMemoryAndInit();
  this->ResetScrollData();
  return;
}

// 0x1ee1b8 CMenuElement_Textbox::SetPosition
void CMenuElement_Textbox::SetPosition(MAreal xPos, MAreal yPos) {
  float fVar1;
  
  fVar1 = (this->m_OffsetData).fY;
  (this->m_BaseExpData).fTopLeftX = xPos + (this->m_OffsetData).fX;
  (this->m_BaseExpData).fTopLeftY = yPos + fVar1;
  return;
}

// 0x1ee1d8 CMenuElement_Textbox::Reset
void CMenuElement_Textbox::Reset(bool bSkipActivateStage) {
  (((CMenuElement_Base *)this))->CMenuElement_Base::RestoreBackupPosition();
  if (this->m_pCEffects != nullptr) {
    ((CMenuEffects *)(this->m_pCEffects))->Reset(bSkipActivateStage);
  }
  this->ResetScrollData();
  return;
}

// 0x1ee228 CMenuElement_Textbox::ResetScrollData
void CMenuElement_Textbox::ResetScrollData() {
  (this->m_ScrollData).utfString = nullptr;
  (this->m_ScrollData).nTimer = 0xf;
  (this->m_ScrollData).nFirstCharPos = '\0';
  (this->m_ScrollData).nPrefix = 0;
  (this->m_ScrollData).eState = eScrollState_Idle;
  (this->m_OffsetData).fX = 0.0f;
  return;
}

