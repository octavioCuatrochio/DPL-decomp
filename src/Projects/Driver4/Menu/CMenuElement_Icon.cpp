// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Menu/CMenuElement_Icon.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Menu/CMenuElement_Icon.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1ec290 CMenuElement_Icon::Draw
void CMenuElement_Icon::Draw(struct CAutoPtr_IViewport_int_ piViewport, uint8 containerID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SSpriteInstance inst;
	// struct Sprite spr;
	// int i;
	// unsigned int containerId;
	Sprite spr;
	SSpriteInstance inst;
	spr.colour = m_BaseExpData.v4Colour;
	CMenuEffects *effects = m_pCEffects;
	inst.whichSubstance = 0;
	spr.sizeX = m_BaseExpData.fSizeX;
	if (effects != nullptr) spr.sizeX = spr.sizeX * effects->m_BaseEffCurData.fScale;
	spr.sizeY = m_BaseExpData.fSizeY;
	if (effects != nullptr) spr.sizeY = spr.sizeY * effects->m_BaseEffCurData.fScale;
	inst.sprites = &spr;
	spr.positionX = m_BaseExpData.fTopLeftX + (m_BaseExpData.fSizeX - spr.sizeX) * 0.5f;
	spr.bottomRightU = 1.0f;
	spr.positionY = m_BaseExpData.fTopLeftY + (m_BaseExpData.fSizeY - spr.sizeY) * 0.5f;
	spr.topLeftU = 0.0f;
	spr.topLeftV = 0.0f;
	spr.bottomRightV = 1.0f;
	if (effects != nullptr) {
		float colour[4];
		memcpy(colour, &spr.colour, 16);
		float effColour[4];
		memcpy(effColour, &effects->m_BaseEffCurData.v4Colour, 16);
		colour[3] = effColour[3] * colour[3];
		memcpy(&spr.colour, colour, 16);
		if (effects->m_pCurEffect != nullptr) {
			for (int i = 0; i < 2; i++) {
				unsigned short type = effects->m_pCurEffect->nType[i];
				if (type >= 0x13) {
					if (type < 0x15) spr.positionX = spr.positionX + effects->m_fOffsetData[0];
					else if (type < 0x17) spr.positionY = spr.positionY + effects->m_fOffsetData[1];
				}
			}
		}
	}
	inst.numSprites = 1;
	inst.materialID.handle_m = ((uint32)containerID << 16) | m_ExtraData.nTextureIndex;
	piViewport.m_pPointer->AddSpriteInstance(&inst);
}

// 0x1ec3f0 CMenuElement_Icon::~CMenuElement_Icon
CMenuElement_Icon::~CMenuElement_Icon() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;

  (((CMenuElement_Base *)this))->CMenuElement_Base::ReleaseEffectsMemory();

  return;
}

// 0x1ec448 CMenuElement_Icon::Serialise
void CMenuElement_Icon::Serialise(char *&pBuffer, struct SMenuDataSizes *pDataSizes, struct IMenuGUI *pOwner) {
	auto *pBuffer__p = &pBuffer;
  (this->m_OffsetData).fX = 0.0f;
  (this->m_OffsetData).fY = 0.0f;
  ((CMenuElement_Base *)((CMenuElement_Base *)this))->CMenuElement_Base::Serialise(*(pBuffer__p), pDataSizes, pOwner);
  ReadMenuData(&this->m_ExtraData, pDataSizes->nIconElement, 2, *pBuffer__p);
  ((CMenuElement_Base *)((CMenuElement_Base *)this))->CMenuElement_Base::FillBackupData('\0');
  ((CMenuElement_Base *)((CMenuElement_Base *)this))->CMenuElement_Base::AllocateEffectsMemoryAndInit();
  return;
}

// 0x1ec4b8 CMenuElement_Icon::SetPosition
void CMenuElement_Icon::SetPosition(MAreal xPos, MAreal yPos) {
  float fVar1;
  
  fVar1 = (this->m_OffsetData).fY;
  (this->m_BaseExpData).fTopLeftX = xPos + (this->m_OffsetData).fX;
  (this->m_BaseExpData).fTopLeftY = yPos + fVar1;
  return;
}

// 0x1ec4d8 CMenuElement_Icon::Reset
void CMenuElement_Icon::Reset(bool bSkipActivateStage) {
  (((CMenuElement_Base *)this))->CMenuElement_Base::RestoreBackupPosition();
  if (this->m_pCEffects != nullptr) {
    ((CMenuEffects *)(this->m_pCEffects))->Reset(bSkipActivateStage);
  }
  return;
}

