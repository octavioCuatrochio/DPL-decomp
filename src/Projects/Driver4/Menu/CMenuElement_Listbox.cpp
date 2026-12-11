// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Menu/CMenuElement_Listbox.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Menu/CMenuElement_Listbox.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>

// 0x1ec520 CMenuElement_Listbox::ListCtrlButtonPressed
void CMenuElement_Listbox::ListCtrlButtonPressed(EInputAction eAction) {
	// locals in the PS2 build (incl. inlined callees):
	// int nCur;
	// int32 nOffset;
  CMenuElement_Listbox *SyncList;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  
  SyncList = this->m_SyncList;
  if (SyncList != nullptr) {
    (SyncList)->ListCtrlButtonPressed(eAction);
  }
  iVar2 = this->m_nHighLitedIndex;
  if (eAction == EInputAction_Menu_Down) {
    uVar3 = (uint)(this->m_ExtraData).nNumToDisplay;
    if ((int)uVar3 < this->m_nNumElements) {
      iVar5 = iVar2 + 1;
      if ((int)(uVar3 - 1) < iVar2 + 1) {
        iVar2 = this->m_nListOffset + 1;
        if (iVar2 < (int)(uVar3 - 1)) {
          this->m_nListOffset = iVar2;
        }
        iVar5 = (this->m_ExtraData).nNumToDisplay - 1;
      }
    }
    else {
      iVar4 = this->m_nNumElements + -1;
      iVar5 = iVar2 + 1;
      if (iVar4 < iVar2 + 1) {
        iVar5 = iVar4;
      }
    }
  }
  else {
    if (6 < (int)eAction) {
      if (eAction == EInputAction_Menu_Select) {
        this->OnSelect();
        return;
      }
      return;
    }
    if (eAction != EInputAction_Menu_Up) {
      return;
    }
    if (-1 < iVar2 + -1) {
      this->m_nHighLitedIndex = iVar2 + -1;
      return;
    }
    iVar2 = this->m_nListOffset + -1;
    this->m_nListOffset = iVar2;
    if (iVar2 < 0) {
      this->m_nListOffset = 0;
    }
    iVar5 = 0;
  }
  this->m_nHighLitedIndex = iVar5;
  return;
}

// 0x1ec638 CMenuElement_Listbox::Draw
void CMenuElement_Listbox::Draw(struct CAutoPtr_IViewport_int_ piViewport, uint8 containerID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct FontSpecs specs;
	// MAreal fRowHeight;
	// int nDisplayCount;
	// int nToDisplay;
	// int nDisplayingItemStart;
	// uint128_t t2;
	// uint128_t t1;
	CFontManager *pFonts = (CFontManager *)(_7hamster_g_aSingletons[10]);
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
	if (0 < this->m_nNumElements) {
		specs.fontType = 0;
		specs.textType = ((CMenuManager *)(_7hamster_g_aSingletons[0x4f]))->GetTextFileID();
		specs.w = this->m_BaseExpData.fSizeX;
		specs.x = this->m_BaseExpData.fTopLeftX;
		CMenuEffects *pEffects = this->m_pCEffects;
		specs.justify = (EJustify)this->m_ExtraData.nJustify;
		specs.xScale = this->m_ExtraData.fXScale;
		if (pEffects != nullptr) {
			specs.xScale = specs.xScale * pEffects->m_BaseEffCurData.fScale;
		}
		specs.yScale = this->m_ExtraData.fYScale;
		if (pEffects != nullptr) {
			specs.yScale = specs.yScale * pEffects->m_BaseEffCurData.fScale;
		}
		uint8 nToDisplay = this->m_ExtraData.nNumToDisplay;
		int i = 0;
		float fSizeY = this->m_BaseExpData.fSizeY;
		int nCur = this->m_nListOffset - 1;
		if (nToDisplay != 0) {
			do {
				float fi = (float)i;
				const MAv4 *pColour = &this->m_BaseExpData.v4Colour;
				if (this->m_nHighLitedIndex == i) {
					pColour = &this->m_ExtraData.v4SelColour;
				}
				i = i + 1;
				specs.y = this->m_BaseExpData.fTopLeftY + fi * (fSizeY / (float)nToDisplay);
				specs.colour = *pColour;
				nCur = this->GetNextIndexInList(nCur);
				pFonts->Print(piViewport, specs, this->m_Selections[nCur].string);
			} while (i < this->m_nNumElements && i < (int)this->m_ExtraData.nNumToDisplay);
		}
	}
}

// 0x1ec820 CMenuElement_Listbox::~CMenuElement_Listbox
CMenuElement_Listbox::~CMenuElement_Listbox() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
                    /* end of inlined section */

  if (this->m_Next != nullptr) {
    this->m_Next->m_Last = this->m_Last;
  }
  if (this->m_Last != nullptr) {
    this->m_Last->m_Next = this->m_Next;
  }
  if (_20CMenuElement_Listbox_m_Head == this) {
    _20CMenuElement_Listbox_m_Head = this->m_Next;
  }
  (((CMenuElement_Base *)this))->CMenuElement_Base::ReleaseEffectsMemory();

  return;
}

// 0x1ec8b8 CMenuElement_Listbox::Serialise
void CMenuElement_Listbox::Serialise(char *&pBuffer, struct SMenuDataSizes *pDataSizes, struct IMenuGUI *pOwner) {
	auto *pBuffer__p = &pBuffer;
  unsigned int uVar1;
  
  (this->m_OffsetData).fX = 0.0f;
  (this->m_OffsetData).fY = 0.0f;
  ((CMenuElement_Base *)((CMenuElement_Base *)this))->CMenuElement_Base::Serialise(*(pBuffer__p), pDataSizes, pOwner);
  ReadMenuData(&this->m_ExtraData, pDataSizes->nListboxElement, 0x30, *pBuffer__p);
  ((CMenuElement_Base *)((CMenuElement_Base *)this))->CMenuElement_Base::FillBackupData('\0');
  this->m_Last = (CMenuElement_Listbox *)0x0;
  this->m_Next = _20CMenuElement_Listbox_m_Head;
  _20CMenuElement_Listbox_m_Head = this;
  this->m_SyncList = (CMenuElement_Listbox *)0x0;
  this->m_OnSelect = (void (*)())((uint8_t *)0x0);
  uVar1 = GetHash((this->m_ExtraData).strName);
  this->m_nSelectedElement = 0;
  this->m_nHighLitedIndex = 0;
  this->m_nListOffset = 0;
  this->m_NameHash = uVar1;
  memset(this->m_Selections,0,0x78);
  this->m_nNumElements = 0;
  ((CMenuElement_Base *)((CMenuElement_Base *)this))->CMenuElement_Base::AllocateEffectsMemoryAndInit();
  return;
}

// 0x1ec978 CMenuElement_Listbox::IsListbox
bool CMenuElement_Listbox::IsListbox(char *strListName) {
  unsigned int hash;
  
  hash = GetHash(strListName);
  return hash == this->m_NameHash;
}

// 0x1ec9c0 CMenuElement_Listbox::SetPosition
void CMenuElement_Listbox::SetPosition(MAreal xPos, MAreal yPos) {
  float fVar1;
  
  fVar1 = (this->m_OffsetData).fY;
  (this->m_BaseExpData).fTopLeftX = xPos + (this->m_OffsetData).fX;
  (this->m_BaseExpData).fTopLeftY = yPos + fVar1;
  return;
}

// 0x1ec9e0 CMenuElement_Listbox::Reset
void CMenuElement_Listbox::Reset(bool bSkipActivateStage) {
  (((CMenuElement_Base *)this))->CMenuElement_Base::RestoreBackupPosition();
  if (this->m_pCEffects != nullptr) {
    ((CMenuEffects *)(this->m_pCEffects))->Reset(bSkipActivateStage);
  }
  return;
}

// 0x1eca28 CMenuElement_Listbox::GetHash
unsigned int CMenuElement_Listbox::GetHash(char *_string) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int h;
	// unsigned int g;
	// char *str;
	// int __x;
	uint32 s1 = 0;
	uint32 s2 = 0;
	// newlib _ctype_ lower-case flag (0x2) = a-z; chars are signed
	const char *str = _string;
	if (*str != 0) {
		while (true) {
			int32_t c = (int8_t)*str;
			uint32 v = (uint32)c;
			// islower(c) = _ctype_[c + 1] & 2; a negative char reads the rodata bytes just before newlib's
			// _ctype_ (0x44f0b1..0x44f130): these are the values with bit 1 set there
			static const signed char kNegLower[] = {-121, -119, -115, -114, -113, -107, -103, -97, -92, -90, -85, -82,
				-73, -71, -65, -63, -57, -55, -49, -47, -41, -40, -38, -36, -34, -33, -31, -30, -24, -21, -20, -18, -17,
				-14, -13, -12, -11, -7};
			bool lower = (c >= 'a' && c <= 'z');
			if (c < 0) {
				for (signed char n : kNegLower) lower |= (c == n);
			}
			if (lower) {
				v = (uint32)(c - 0x20);
			}
			s1 += v;
			s2 += s1;
			str++;
			if (*str == 0) {
				break;
			}
		}
	}
	return s1 | (s2 << 16);}

// 0x1eca88 CMenuElement_Listbox::OnSelect
void CMenuElement_Listbox::OnSelect() {
	if (this->m_OnSelect != nullptr) {
		((void (*)(int))(this->m_OnSelect))(this->m_nHighLitedIndex);
	}}

// 0x1ecab0 CMenuElement_Listbox::GetNextIndexInList
int CMenuElement_Listbox::GetNextIndexInList(int nCur) {
  int iVar1;
  
  iVar1 = nCur + 1;
  if (this->m_nNumElements <= iVar1) {
    iVar1 = 0;
  }
  return iVar1;
}

