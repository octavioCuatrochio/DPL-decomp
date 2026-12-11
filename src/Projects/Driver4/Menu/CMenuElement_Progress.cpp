// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Menu/CMenuElement_Progress.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Menu/CMenuElement_Progress.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1ecc68 CMenuElement_Progress::Draw
void CMenuElement_Progress::Draw(struct CAutoPtr_IViewport_int_ piViewport, uint8 containerID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SSpriteInstance SpriteInst;
	// struct SSpriteInstance backSpriteInst;
	// struct Sprite spr;
	// struct Sprite backSpr;
	// float values[2];
	// MAreal *pValues;
	// unsigned int containerId;
	// MAreal fPercentPerPart;
	// MAreal fBarValue;
	// uint8 nFullToDraw;
	// int i;
	// MAreal fRemainPercent;
  byte bVar1;
  uint8 uVar2;
  float *pValues;
  CMenuEffects *pCVar4;
  CMenuEffects *pCVar5;
  long strcmp2;
  CMenuEffects *pCVar7;
  char *pcVar8;
  int iVar9;
  uint uVar10;
  float fVar11;
  float fVar12;
  SSpriteInstance SpriteInst;
  SSpriteInstance backSpriteInst;
  Sprite spr;
  Sprite backSpr;
  float values [2];
  
  pcVar8 = (this->m_ExtraData).strReqValueMsg;
  backSpriteInst.materialID.handle_m = 0xcccccccc;
  SpriteInst.materialID.handle_m = 0xcccccccc;
  SpriteInst.whichSubstance = 0;
  backSpriteInst.whichSubstance = 0;
  memset(values,0,8);
  strcmp2 = strcmp(pcVar8,(char *)"<NoAction>");
  if (strcmp2 != 0) {
    pValues = (float *)((CGameMenuLink *)(_7hamster_g_aSingletons[ESingletonType_GameMenuLink]))->GetMenuFloatValues(pcVar8);
    values[0] = *pValues;
    values[1] = pValues[1];
  }
  bVar1 = (this->m_ExtraData).nBackAlpha;
  if (bVar1 != 0) {
    AP_COPY3(backSpr.colour.m_Vector, (this->m_BaseExpData).v4Colour.m_Vector);
    AP_LNSET<2,1>(backSpriteInst.materialID.handle_m, containerID);
    AP_LNSET<0,2>(backSpriteInst.materialID.handle_m, (this->m_ExtraData).nTextureIndex);
    AP_LNSET<3,1>(backSpriteInst.materialID.handle_m, 0);
    AP_F4(backSpr.colour.m_Vector)[3] = (float)bVar1 * 0.003921569f;
    backSpriteInst.numSprites = 1;
    backSpr.bottomRightV = 1.0f;
    backSpr.topLeftU = 0.0f;
    backSpr.topLeftV = 0.0f;
    backSpr.bottomRightU = 1.0f;
    if (this->m_pCEffects != nullptr) {
      AP_F4(backSpr.colour.m_Vector)[3] =
           AP_F4((this->m_pCEffects->m_BaseEffCurData).v4Colour.m_Vector)[3] * AP_F4(backSpr.colour.m_Vector)[3];
    }
  }
  pCVar7 = (CMenuEffects *)&(this->m_BaseExpData).v4Colour;
  pCVar5 = this->m_pCEffects;
  AP_LNSET<2,1>(SpriteInst.materialID.handle_m, containerID);
  AP_LNSET<0,2>(SpriteInst.materialID.handle_m, (this->m_ExtraData).nTextureIndex);
  AP_LNSET<3,1>(SpriteInst.materialID.handle_m, 0);
  SpriteInst.numSprites = 1;
  pCVar4 = pCVar7;
  if (pCVar5 != nullptr) {
    pCVar4 = pCVar5;
  }
  AP_COPY4(spr.colour.m_Vector, (pCVar4->m_BaseEffCurData).v4Colour.m_Vector);
  spr.topLeftU = 0.0f;
  spr.topLeftV = 0.0f;
  spr.bottomRightU = 1.0f;
  spr.bottomRightV = 1.0f;
  if ((this->m_ExtraData).nParts != '\x01') {
    fVar11 = (100.0f / (float)(this->m_ExtraData).nParts) * 0.01f;
    uVar10 = (int)((values[0] * 0.01f) / fVar11) & 0xff;
    if ((this->m_ExtraData).nBackAlpha != '\0') {
      backSpr.positionX = (this->m_BaseExpData).fTopLeftX;
      backSpr.positionY = (this->m_BaseExpData).fTopLeftY;
    }
    pCVar5 = this->m_pCEffects;
    spr.sizeX = (this->m_BaseExpData).fSizeX;
    if (pCVar5 != nullptr) {
      pCVar7 = pCVar5;
    }
    AP_COPY4(spr.colour.m_Vector, (pCVar7->m_BaseEffCurData).v4Colour.m_Vector);
    if (pCVar5 != nullptr) {
      spr.sizeX = spr.sizeX * (pCVar5->m_BaseEffCurData).fScale;
    }
    spr.sizeY = (this->m_BaseExpData).fSizeY;
    if (pCVar5 != nullptr) {
      spr.sizeY = spr.sizeY * (pCVar5->m_BaseEffCurData).fScale;
    }
    spr.positionX = (this->m_BaseExpData).fTopLeftX;
    spr.positionY = (this->m_BaseExpData).fTopLeftY;
    spr.bottomRightV = 1.0f;
    spr.topLeftU = 0.0f;
    spr.topLeftV = 0.0f;
    spr.bottomRightU = 1.0f;
    if (((this->m_ExtraData).nBackAlpha != '\0') && (iVar9 = 0, (this->m_ExtraData).nParts != '\0'))
    {
      fVar12 = 0.0015625f;
      bVar1 = (this->m_ExtraData).nDirection;
      do {
        if (bVar1 == 1) {
          backSpr.positionX =
               (this->m_BaseExpData).fTopLeftX +
               (spr.sizeX + (float)(this->m_ExtraData).nGap * fVar12) * (float)iVar9;
LAB_001ed20c:
          pCVar5 = this->m_pCEffects;
        }
        else {
          if (1 < bVar1) {
            if (bVar1 == 2) {
              backSpr.positionY =
                   (this->m_BaseExpData).fTopLeftY +
                   (spr.sizeY + (float)(this->m_ExtraData).nGap * 0.0020833334f) * (float)iVar9;
            }
            else {
              if (bVar1 != 3) {
                pCVar5 = this->m_pCEffects;
                goto LAB_001ed210;
              }
              backSpr.positionY =
                   (this->m_BaseExpData).fTopLeftY -
                   (spr.sizeY + (float)(this->m_ExtraData).nGap * 0.0020833334f) * (float)iVar9;
            }
            goto LAB_001ed20c;
          }
          if (bVar1 == 0) {
            backSpr.positionX =
                 (this->m_BaseExpData).fTopLeftX -
                 (spr.sizeX + (float)(this->m_ExtraData).nGap * fVar12) * (float)iVar9;
            goto LAB_001ed20c;
          }
          pCVar5 = this->m_pCEffects;
        }
LAB_001ed210:
        backSpr.sizeX = (this->m_BaseExpData).fSizeX;
        if (pCVar5 != nullptr) {
          backSpr.sizeX = backSpr.sizeX * (pCVar5->m_BaseEffCurData).fScale;
        }
        backSpr.sizeY = (this->m_BaseExpData).fSizeY;
        if (pCVar5 != nullptr) {
          backSpr.sizeY = backSpr.sizeY * (pCVar5->m_BaseEffCurData).fScale;
        }
        backSpriteInst.sprites = &backSpr;
        ((CPS2Viewport *)(piViewport.m_pPointer))->AddSpriteInstance(&backSpriteInst);
        iVar9 = iVar9 + 1;
        if ((int)(uint)(this->m_ExtraData).nParts <= iVar9) break;
        bVar1 = (this->m_ExtraData).nDirection;
      } while( true );
    }
    iVar9 = 0;
    if (uVar10 != 0) {
      fVar12 = 0.0015625f;
      bVar1 = (this->m_ExtraData).nDirection;
      while( true ) {
        if (bVar1 == 1) {
          spr.positionX =
               (this->m_BaseExpData).fTopLeftX +
               (spr.sizeX + (float)(this->m_ExtraData).nGap * fVar12) * (float)iVar9;
        }
        else if (bVar1 < 2) {
          if (bVar1 == 0) {
            spr.positionX =
                 (this->m_BaseExpData).fTopLeftX -
                 (spr.sizeX + (float)(this->m_ExtraData).nGap * fVar12) * (float)iVar9;
          }
        }
        else if (bVar1 == 2) {
          spr.positionY =
               (this->m_BaseExpData).fTopLeftY +
               (spr.sizeY + (float)(this->m_ExtraData).nGap * 0.0020833334f) * (float)iVar9;
        }
        else if (bVar1 == 3) {
          spr.positionY =
               (this->m_BaseExpData).fTopLeftY -
               (spr.sizeY + (float)(this->m_ExtraData).nGap * 0.0020833334f) * (float)iVar9;
        }
        iVar9 = iVar9 + 1;
        SpriteInst.sprites = &spr;
        ((CPS2Viewport *)(piViewport.m_pPointer))->AddSpriteInstance(&SpriteInst);
        if ((int)uVar10 <= iVar9) break;
        bVar1 = (this->m_ExtraData).nDirection;
      }
    }
    if ((this->m_ExtraData).nParts <= uVar10) {
      return;
    }
    fVar12 = (float)uVar10;
    fVar11 = (values[0] * 0.01f - fVar12 * fVar11) * (float)(this->m_ExtraData).nParts;
    if (fVar11 == 0.0f) {
      return;
    }
    bVar1 = (this->m_ExtraData).nDirection;
    if (bVar1 == 1) {
      spr.positionX =
           (this->m_BaseExpData).fTopLeftX +
           (spr.sizeX + (float)(this->m_ExtraData).nGap * 0.0015625f) * fVar12;
      spr.sizeX = spr.sizeX * fVar11;
      spr.bottomRightU = fVar11;
    }
    else if (bVar1 < 2) {
      if (bVar1 == 0) {
        spr.topLeftU = 1.0f - fVar11;
        spr.positionX =
             ((this->m_BaseExpData).fTopLeftX - (spr.sizeX + (float)(this->m_ExtraData).nGap * 0.0015625f) * fVar12) +
             ((this->m_BaseExpData).fSizeX - spr.sizeX * fVar11);
        spr.sizeX = spr.sizeX * fVar11;
      }
    }
    else {
      if (bVar1 == 2) {
        spr.positionY =
             (this->m_BaseExpData).fTopLeftY +
             (spr.sizeY + (float)(this->m_ExtraData).nGap * 0.0020833334f) * fVar12;
        spr.bottomRightV = fVar11;
      }
      else {
        if (bVar1 != 3) goto LAB_001ed5b0;
        spr.topLeftV = 1.0f - fVar11;
        spr.positionY =
             ((this->m_BaseExpData).fTopLeftY - (spr.sizeY + (float)(this->m_ExtraData).nGap * 0.0020833334f) * fVar12) +
             ((this->m_BaseExpData).fSizeY - spr.sizeY * fVar11);
      }
      spr.sizeY = spr.sizeY * fVar11;
    }
LAB_001ed5b0:
    SpriteInst.sprites = &spr;
    ((CPS2Viewport *)(piViewport.m_pPointer))->AddSpriteInstance(&SpriteInst);
    return;
  }
  if ((this->m_ExtraData).nBackAlpha == '\0') {
    bVar1 = (this->m_ExtraData).nDirection;
  }
  else {
    backSpr.positionX = (this->m_BaseExpData).fTopLeftX;
    backSpr.positionY = (this->m_BaseExpData).fTopLeftY;
    backSpr.sizeX = (this->m_BaseExpData).fSizeX;
    if (pCVar5 != nullptr) {
      backSpr.sizeX = backSpr.sizeX * (pCVar5->m_BaseEffCurData).fScale;
    }
    backSpr.sizeY = (this->m_BaseExpData).fSizeY;
    if (pCVar5 != nullptr) {
      backSpr.sizeY = backSpr.sizeY * (pCVar5->m_BaseEffCurData).fScale;
    }
    bVar1 = (this->m_ExtraData).nDirection;
  }
  if (bVar1 == 1) {
    spr.positionX = (this->m_BaseExpData).fTopLeftX;
    spr.positionY = (this->m_BaseExpData).fTopLeftY;
    pCVar5 = this->m_pCEffects;
    spr.sizeX = (this->m_BaseExpData).fSizeX * values[0] * 0.01f;
    if (pCVar5 != nullptr) {
      spr.sizeX = spr.sizeX * (pCVar5->m_BaseEffCurData).fScale;
    }
    spr.sizeY = (this->m_BaseExpData).fSizeY;
  }
  else if (bVar1 < 2) {
    if (bVar1 != 0) {
      uVar2 = (this->m_ExtraData).nBackAlpha;
      goto LAB_001ecfbc;
    }
    fVar11 = (this->m_BaseExpData).fSizeX;
    spr.positionY = (this->m_BaseExpData).fTopLeftY;
    pCVar5 = this->m_pCEffects;
    spr.sizeX = fVar11 * values[0] * 0.01f;
    spr.positionX = (this->m_BaseExpData).fTopLeftX + fVar11 * (100.0f - values[0]) * 0.01f;
    if (pCVar5 != nullptr) {
      spr.sizeX = spr.sizeX * (pCVar5->m_BaseEffCurData).fScale;
    }
    spr.sizeY = (this->m_BaseExpData).fSizeY;
  }
  else if (bVar1 == 2) {
    spr.positionX = (this->m_BaseExpData).fTopLeftX;
    spr.positionY = (this->m_BaseExpData).fTopLeftY;
    pCVar5 = this->m_pCEffects;
    spr.sizeX = (this->m_BaseExpData).fSizeX;
    if (pCVar5 != nullptr) {
      spr.sizeX = spr.sizeX * (pCVar5->m_BaseEffCurData).fScale;
    }
    spr.sizeY = (this->m_BaseExpData).fSizeY * values[0] * 0.01f;
  }
  else {
    if (bVar1 != 3) {
      uVar2 = (this->m_ExtraData).nBackAlpha;
      goto LAB_001ecfbc;
    }
    fVar11 = (this->m_BaseExpData).fSizeY;
    spr.positionX = (this->m_BaseExpData).fTopLeftX;
    pCVar5 = this->m_pCEffects;
    spr.sizeX = (this->m_BaseExpData).fSizeX;
    spr.positionY = (this->m_BaseExpData).fTopLeftY + fVar11 * (100.0f - values[0]) * 0.01f;
    if (pCVar5 != nullptr) {
      spr.sizeX = spr.sizeX * (pCVar5->m_BaseEffCurData).fScale;
    }
    spr.sizeY = fVar11 * values[0] * 0.01f;
  }
  if (pCVar5 != nullptr) {
    spr.sizeY = spr.sizeY * (pCVar5->m_BaseEffCurData).fScale;
  }
  uVar2 = (this->m_ExtraData).nBackAlpha;
LAB_001ecfbc:
  if (uVar2 != '\0') {
    backSpriteInst.sprites = &backSpr;
    ((CPS2Viewport *)(piViewport.m_pPointer))->AddSpriteInstance(&backSpriteInst);
  }
  SpriteInst.sprites = &spr;
  ((CPS2Viewport *)(piViewport.m_pPointer))->AddSpriteInstance(&SpriteInst);
  return;
}

// 0x1ed5f8 CMenuElement_Progress::~CMenuElement_Progress
CMenuElement_Progress::~CMenuElement_Progress() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;

  (((CMenuElement_Base *)this))->CMenuElement_Base::ReleaseEffectsMemory();

  return;
}

// 0x1ed650 CMenuElement_Progress::Serialise
void CMenuElement_Progress::Serialise(char *&pBuffer, struct SMenuDataSizes *pDataSizes, struct IMenuGUI *pOwner) {
	auto *pBuffer__p = &pBuffer;
  (this->m_OffsetData).fX = 0.0f;
  (this->m_OffsetData).fY = 0.0f;
  (this->m_ExtraData).nParts = '\x01';
  ((CMenuElement_Base *)((CMenuElement_Base *)this))->CMenuElement_Base::Serialise(*(pBuffer__p), pDataSizes, pOwner);
  ReadMenuData(&this->m_ExtraData, pDataSizes->nProgressElement, 0x26, *pBuffer__p);
  ((CMenuElement_Base *)((CMenuElement_Base *)this))->CMenuElement_Base::FillBackupData('\0');
  ((CMenuElement_Base *)((CMenuElement_Base *)this))->CMenuElement_Base::AllocateEffectsMemoryAndInit();
  return;
}

// 0x1ed6c8 CMenuElement_Progress::SetPosition
void CMenuElement_Progress::SetPosition(MAreal xPos, MAreal yPos) {
  float fVar1;
  
  fVar1 = (this->m_OffsetData).fY;
  (this->m_BaseExpData).fTopLeftX = xPos + (this->m_OffsetData).fX;
  (this->m_BaseExpData).fTopLeftY = yPos + fVar1;
  return;
}

// 0x1ed6e8 CMenuElement_Progress::Reset
void CMenuElement_Progress::Reset(bool bSkipActivateStage) {
  (((CMenuElement_Base *)this))->CMenuElement_Base::RestoreBackupPosition();
  if (this->m_pCEffects != nullptr) {
    ((CMenuEffects *)(this->m_pCEffects))->Reset(bSkipActivateStage);
  }
  return;
}

