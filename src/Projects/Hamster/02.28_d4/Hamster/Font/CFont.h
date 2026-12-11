// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Hamster/02.28_d4/Hamster/Font/CFont.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Font/CFont.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3c8460 CGameFont::Release
void CGameFont::Release() {
  return;
}

// 0x3c8468 CGameFont::SetColour
void CGameFont::SetColour(struct MAv4 colour) {
  AP_COPY4((this->fontColour).m_Vector, colour.m_Vector);
  return;
}

// 0x3c8470 CGameFont::SetJustify
void CGameFont::SetJustify(EJustify justify) {
  this->justifyMode = justify;
  return;
}

// 0x3c8478 CGameFont::SetScale
void CGameFont::SetScale(float scale) {
  this->fXScaleFactor = scale;
  this->fYScaleFactor = scale;
  return;
}

// 0x3c8488 CGameFont::SetScaleXY
void CGameFont::SetScaleXY(float xScale, float yScale) {
  this->fYScaleFactor = yScale;
  this->fXScaleFactor = xScale;
  return;
}

// 0x3c8498 CGameFont::SetFlags
void CGameFont::SetFlags(uint32 flags) {
  this->fontFlags = flags;
  return;
}

// 0x3c84a0 CGameFont::SetTextType
void CGameFont::SetTextType(RI_HTEXT handle) {
  this->hText = handle;
  return;
}

// 0x3c84a8 CGameFont::SetSpacing
void CGameFont::SetSpacing(float spacing) {
  this->fSpacing = spacing;
  return;
}

// 0x3c84b0 CGameFont::GetFontWidth
int32 CGameFont::GetFontWidth() {
  return this->iFixedWidth;
}

// 0x3c84b8 CGameFont::GetFontHeight
int32 CGameFont::GetFontHeight() {
  return this->iFontHeight;
}

// 0x3c84c0 CGameFont::RegisterData
void CGameFont::RegisterData(struct CFileChunker *unused0, unsigned int unused1) {
  return;
}

