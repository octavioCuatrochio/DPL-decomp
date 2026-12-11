// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Menu/CMenuElement_Checkbox.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Menu/CMenuElement_Checkbox.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1ebfc0 CMenuElement_Checkbox::Draw
void CMenuElement_Checkbox::Draw(struct CAutoPtr_IViewport_int_ piViewport, uint8 containerID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SSpriteInstance SpriteInst;
	// struct Sprite spr;
	// unsigned int values[4];
	// int32 *pValues;
	// unsigned int containerId;
  uint16 uVar1;
  CMenuEffects *pCEffects;
  unsigned int *pValues;
  long strcmp2;
  char *pcVar5;
  SSpriteInstance SpriteInst;
  Sprite spr;
  unsigned int values [4];
  
  SpriteInst.materialID.handle_m = 0xcccccccc;
  pcVar5 = (this->m_ExtraData).strReqValueMsg;
  SpriteInst.whichSubstance = 0;
  memset(values,0,0x10);
  strcmp2 = strcmp(pcVar5,(char *)"<NoAction>");
  if (strcmp2 != 0) {
    pValues = (unsigned int *)((CGameMenuLink *)(_7hamster_g_aSingletons[ESingletonType_GameMenuLink]))->GetMenuValues(pcVar5);
    values[0] = *pValues;
    values[1] = pValues[1];
    values[2] = pValues[2];
    values[3] = pValues[3];
  }
  pCEffects = this->m_pCEffects;
  spr.topLeftU = 0.0f;
  spr.bottomRightU = 1.0f;
  spr.topLeftV = 0.0f;
  spr.bottomRightV = 1.0f;
  spr.sizeX = (this->m_BaseExpData).fSizeX;
  if (pCEffects != nullptr) {
    spr.sizeX = spr.sizeX * (pCEffects->m_BaseEffCurData).fScale;
  }
  spr.sizeY = (this->m_BaseExpData).fSizeY;
  if (pCEffects != nullptr) {
    spr.sizeY = spr.sizeY * (pCEffects->m_BaseEffCurData).fScale;
  }
  spr.positionX = (this->m_BaseExpData).fTopLeftX + ((this->m_BaseExpData).fSizeX - spr.sizeX) * 0.5f
  ;
  spr.positionY = (this->m_BaseExpData).fTopLeftY + ((this->m_BaseExpData).fSizeY - spr.sizeY) * 0.5f
  ;
  if (values[0] == 0) {
    uVar1 = (this->m_ExtraData).nTextureIndex2;
    AP_COPY4(spr.colour.m_Vector, (this->m_ExtraData).v4Colour2.m_Vector);
  }
  else {
    uVar1 = (this->m_ExtraData).nTextureIndex1;
    AP_COPY4(spr.colour.m_Vector, (this->m_BaseExpData).v4Colour.m_Vector);
  }
  AP_LNSET<2,1>(SpriteInst.materialID.handle_m, containerID);
  AP_LNSET<0,2>(SpriteInst.materialID.handle_m, uVar1);
  AP_LNSET<3,1>(SpriteInst.materialID.handle_m, 0);
  if (this->m_pCEffects != nullptr) {
    AP_F4(spr.colour.m_Vector)[3] =
         AP_F4(spr.colour.m_Vector)[3] * AP_F4((this->m_pCEffects->m_BaseEffCurData).v4Colour.m_Vector)[3];
  }
  SpriteInst.sprites = &spr;
  SpriteInst.numSprites = 1;
  ((CPS2Viewport *)(piViewport.m_pPointer))->AddSpriteInstance(&SpriteInst);
  return;
}

// 0x1ec160 CMenuElement_Checkbox::~CMenuElement_Checkbox
CMenuElement_Checkbox::~CMenuElement_Checkbox() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;

  (((CMenuElement_Base *)this))->CMenuElement_Base::ReleaseEffectsMemory();

  return;
}

// 0x1ec1b8 CMenuElement_Checkbox::Serialise
void CMenuElement_Checkbox::Serialise(char *&pBuffer, struct SMenuDataSizes *pDataSizes, struct IMenuGUI *pOwner) {
	auto *pBuffer__p = &pBuffer;
  (this->m_OffsetData).fX = 0.0f;
  (this->m_OffsetData).fY = 0.0f;
  ((CMenuElement_Base *)((CMenuElement_Base *)this))->CMenuElement_Base::Serialise(*(pBuffer__p), pDataSizes, pOwner);
  ReadMenuData(&this->m_ExtraData, pDataSizes->nCheckboxElement, 0x40, *pBuffer__p);
  ((CMenuElement_Base *)((CMenuElement_Base *)this))->CMenuElement_Base::FillBackupData('\0');
  ((CMenuElement_Base *)((CMenuElement_Base *)this))->CMenuElement_Base::AllocateEffectsMemoryAndInit();
  return;
}

// 0x1ec228 CMenuElement_Checkbox::SetPosition
void CMenuElement_Checkbox::SetPosition(MAreal xPos, MAreal yPos) {
  float fVar1;
  
  fVar1 = (this->m_OffsetData).fY;
  (this->m_BaseExpData).fTopLeftX = xPos + (this->m_OffsetData).fX;
  (this->m_BaseExpData).fTopLeftY = yPos + fVar1;
  return;
}

// 0x1ec248 CMenuElement_Checkbox::Reset
void CMenuElement_Checkbox::Reset(bool bSkipActivateStage) {
  (((CMenuElement_Base *)this))->CMenuElement_Base::RestoreBackupPosition();
  if (this->m_pCEffects != nullptr) {
    ((CMenuEffects *)(this->m_pCEffects))->Reset(bSkipActivateStage);
  }
  return;
}

