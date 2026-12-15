// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Menu/CMenuElement_AdvTextbox.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Menu/CMenuElement_AdvTextbox.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1ea028 CMenuElement_AdvTextbox::Draw
void CMenuElement_AdvTextbox::Draw(struct CAutoPtr_IViewport_int_ piViewport, unsigned char unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int values[4];
	// struct FontSpecs specs;
	// uint128_t t2;
	// uint128_t t1;
	// int32 *pValues;
  uint32 values[4];
  FontSpecs specs;
  IFontManager *fontManager = (IFontManager *)_7hamster_g_aSingletons[ESingletonType_FontManager];
  memset(values, 0, 0x10);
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
  specs.x = m_BaseExpData.fTopLeftX;
  specs.w = m_BaseExpData.fSizeX;
  specs.y = m_BaseExpData.fTopLeftY;
  CMenuEffects *pCEffects = m_pCEffects;
  specs.justify = (EJustify)m_ExtraData.nJustify;
  specs.xScale = m_ExtraData.fXScale;
  if (pCEffects != nullptr) specs.xScale = specs.xScale * pCEffects->m_BaseEffCurData.fScale;
  specs.yScale = m_ExtraData.fYScale;
  if (pCEffects != nullptr) specs.yScale = specs.yScale * pCEffects->m_BaseEffCurData.fScale;
  AP_COPY4(specs.colour.m_Vector, m_BaseExpData.v4Colour.m_Vector);
  specs.spacing = m_ExtraData.fSpacing;
  if (pCEffects != nullptr) specs.spacing = specs.spacing + pCEffects->m_BaseEffCurData.fSpacing;
  if (pCEffects != nullptr) AP_F4(specs.colour.m_Vector)[3] = AP_F4(pCEffects->m_BaseEffCurData.v4Colour.m_Vector)[3] * AP_F4(specs.colour.m_Vector)[3];
  if (strcmp(m_ExtraData.strReqValueMsg, "<NoAction>") != 0) {
    int32 *pValues = ((IGameMenuLink *)_7hamster_g_aSingletons[ESingletonType_GameMenuLink])->GetMenuValues(m_ExtraData.strReqValueMsg);
    values[0] = pValues[0];
    values[1] = pValues[1];
    values[2] = pValues[2];
    values[3] = pValues[3];
  }
  // the text's format reads values[0..3] (passed as varargs, as the PS2 call does)
  fontManager->Print(piViewport, specs, m_ExtraData.nStringIndex[values[0]], values[0], values[1], values[2], values[3]);
}

// 0x1ea1f8 CMenuElement_AdvTextbox::~CMenuElement_AdvTextbox
CMenuElement_AdvTextbox::~CMenuElement_AdvTextbox() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;

  (((CMenuElement_Base *)this))->CMenuElement_Base::ReleaseEffectsMemory();

  return;
}

// 0x1ea250 CMenuElement_AdvTextbox::Serialise
void CMenuElement_AdvTextbox::Serialise(char *&pBuffer, struct SMenuDataSizes *pDataSizes, struct IMenuGUI *pOwner) {
	auto *pBuffer__p = &pBuffer;
  (this->m_OffsetData).fX = 0.0f;
  (this->m_OffsetData).fY = 0.0f;
  ((CMenuElement_Base *)((CMenuElement_Base *)this))->CMenuElement_Base::Serialise(*(pBuffer__p), pDataSizes, pOwner);
  ReadMenuData(&this->m_ExtraData, pDataSizes->nAdvTextboxElement, 0x68, *pBuffer__p);
  ((CMenuElement_Base *)((CMenuElement_Base *)this))->CMenuElement_Base::FillBackupData('\0');
  ((CMenuElement_Base *)((CMenuElement_Base *)this))->CMenuElement_Base::AllocateEffectsMemoryAndInit();
  return;
}

// 0x1ea2c0 CMenuElement_AdvTextbox::SetPosition
void CMenuElement_AdvTextbox::SetPosition(MAreal xPos, MAreal yPos) {
  float fVar1;
  
  fVar1 = (this->m_OffsetData).fY;
  (this->m_BaseExpData).fTopLeftX = xPos + (this->m_OffsetData).fX;
  (this->m_BaseExpData).fTopLeftY = yPos + fVar1;
  return;
}

// 0x1ea2e0 CMenuElement_AdvTextbox::Reset
void CMenuElement_AdvTextbox::Reset(bool bSkipActivateStage) {
  (((CMenuElement_Base *)this))->CMenuElement_Base::RestoreBackupPosition();
  if (this->m_pCEffects != nullptr) {
    ((CMenuEffects *)(this->m_pCEffects))->Reset(bSkipActivateStage);
  }
  return;
}

