// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Hamster/02.28_d4/Hamster/AudioVideo/Movie/CSubtitles.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/AudioVideo/Movie/CSubtitles.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>

// 0x2a8b40 CSubtitles::Initialise
bool CSubtitles::Initialise(struct CAutoPtr_IGetMovieDetails_int_ piMovie, char *szSBN, char *szTXT) {
	// locals in the PS2 build (incl. inlined callees):
	// int size;
	// struct CSubtitles *pToCopy;
	// struct CSubtitles *from;
	// struct CSubtitles *p;
	// struct ITask *from;
  ELanguage EVar1;
  RI_HFILE iHandle;
  unsigned int _size;
  uint8 *lpData;
  long lVar2;
  
                    /* end of inlined section */
  if (this->m_bInitialised == false) {
    this->m_bInitialised = true;
    EVar1 = ((CSystemConfig *)(_7hamster_g_aSingletons[8]))->GetTextLanguage();
    this->m_eLanguage = EVar1;
    lVar2 = ((CTextManager *)(_7hamster_g_aSingletons[0xb]))->LoadText(szTXT);
    this->m_hText = (RI_HTEXT)lVar2;
    if (lVar2 != -1) {
      iHandle = fileOpen(szSBN,0);
      this->m_hFile = iHandle;
      if (iHandle != -1) {
        _size = fileSize(iHandle);
        lpData = (uint8 *)(memalign_dbg(0x40,_size,(char *)"z:/Projects/Hamster/02.28_d4/Hamster/AudioVideo/Movie/CSubtitles.cpp",0x76));
        this->m_pBuffer = lpData;
        if (lpData != (uint8 *)0x0) {
          this->m_bFreeBuffer = true;
          fileRead(this->m_hFile,lpData,_size);
          ((CTaskManager *)(_7hamster_g_aSingletons[9]))->AddTask(CAutoPtr_ITask_int_{(decltype(CAutoPtr_ITask_int_::m_pPointer))(this)});
          (this->m_piMovie).m_pPointer = piMovie.m_pPointer;
          return true;
        }
      }
    }
    (this->m_piMovie).m_pPointer = (IGetMovieDetails *)0x0;
  }
  return false;
}

// 0x2a8c80 CSubtitles::InitialiseFromMemory
bool CSubtitles::InitialiseFromMemory(struct CAutoPtr_IGetMovieDetails_int_ piMovie, void *pSBN, void *pTXT) {
	if (this->m_bInitialised != false) {
		return false;
	}
	this->m_bInitialised = true;
	this->m_eLanguage = ((CSystemConfig *)(_7hamster_g_aSingletons[8]))->GetTextLanguage();
	RI_HTEXT hText = ((CTextManager *)(_7hamster_g_aSingletons[0xb]))->LoadTextFromMemory((UTF16 *)pTXT);
	this->m_hText = hText;
	SBN_HEADER *pHeader = (SBN_HEADER *)pSBN;
	if (hText != -1 && pHeader->magic == 0xb308cf10u && pHeader->fVersion == 1.0f) {
		this->m_piMovie.m_pPointer = piMovie.m_pPointer;
		this->m_pBuffer = (uint8 *)pSBN;
		this->m_bFreeBuffer = false;
		for (int i = 0; i < 12; i++) {
			unsigned int offset = pHeader->offsets[i];
			if (offset == 0) {
				this->m_pSubtitles[i] = nullptr;
			} else {
				SBN_BLOCK *pBlock = (SBN_BLOCK *)(this->m_pBuffer + offset);
				this->m_pSubtitles[i] = pBlock;
				pBlock->iCurrentSub = 0;
			}
		}
		return true;
	}
	this->Release();
	return false;}

// 0x2a8dc0 CSubtitles::Release
bool CSubtitles::Release() {
	while (this->m_hFile != -1) {
		((CTaskManager *)(_7hamster_g_aSingletons[9]))->Step();
	}
	if (this->m_hText != -1) {
		((CTextManager *)(_7hamster_g_aSingletons[0xb]))->UnloadText(this->m_hText);
		this->m_hText = -1;
	}
	if (this->m_pBuffer != nullptr) {
		if (this->m_bFreeBuffer != false) {
			free_dbg(this->m_pBuffer);
		}
	}
	this->m_pBuffer = nullptr;
	for (int i = 0; i < 12; i++) {
		this->m_pSubtitles[i] = nullptr;
	}
	this->m_bInitialised = false;
	this->m_piMovie.m_pPointer = nullptr;
	return true;}

// 0x2a8eb8 CSubtitles::Draw
void CSubtitles::Draw(struct CAutoPtr_IViewport_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SMovieDetails md;
	// uint32 line;
	// struct SBN_BLOCK *pBlock;
	// float begin;
	// float end;
  IGetMovieDetails *pIVar1;
  SBN_BLOCK *pBlock;
  uint iCurrentSub2;
  uint32 iCurrentSub3;
  bool bVar5;
  SBN_BLOCK **ppSVar6;
  uint32 line;
  float fVar7;
  SMovieDetails md;
  memset(&md, 0, sizeof(md));  // PS2: stack garbage, filled by GetMovieDetails
  
  md.materialHandle.handle_m = 0xcccccccc;
  if (((this->m_pBuffer != nullptr) && (pIVar1 = (this->m_piMovie).m_pPointer, pIVar1 != nullptr)) && (bVar5 = (pIVar1)->GetMovieDetails(&md), bVar5)) {
    line = 0;
    fVar7 = this->FrameToTime(md.currentFrame);
    ppSVar6 = this->m_pSubtitles;
    this->m_fCurrentTime = fVar7;
    do {
      pBlock = *ppSVar6;
      if (pBlock != nullptr) {
        iCurrentSub2 = pBlock->iCurrentSub;
        if (iCurrentSub2 < pBlock->nSubtitles) {
          if ((this->m_fCurrentTime <= pBlock->subtitles[iCurrentSub2].fEnd) || (pBlock->iCurrentSub = iCurrentSub2 + 1, iCurrentSub2 + 1 < pBlock->nSubtitles)) {
            iCurrentSub3 = pBlock->iCurrentSub;
            fVar7 = this->m_fCurrentTime;
            if ((pBlock->subtitles[iCurrentSub3].fBegin - 1e-05f <= fVar7) && (fVar7 <= pBlock->subtitles[iCurrentSub3].fEnd + 1e-05f)) {
              this->AddSubtitle(piViewport, pBlock->subtitles + iCurrentSub3, line, fVar7);
            }
          }
        }
      }
      line = line + 1;
      ppSVar6 = ppSVar6 + 1;
    } while (line < 0xc);
  }
  return;
}

// 0x2a9010 CSubtitles::AddSubtitle
void CSubtitles::AddSubtitle(struct CAutoPtr_IViewport_int_ piViewport, struct SUBTITLE *pSub, uint32 line, float time) {
	// locals in the PS2 build (incl. inlined callees):
	// int lang;
	// struct FontSpecs fs;
	// int effects;
	// struct MAv2 dimensions;
	// uint128_t t2;
	// uint128_t t1;
	// float factor;
	// struct SSpriteInstance instance;
	// struct Sprite sprite;
	uint32 flags = pSub->uTextID_Effects_Justification_Language;
	if (this->m_bEnabled == false && ((flags >> 0x15) & 1) == 0) {
		return;
	}
	switch (this->m_eLanguage) {
	case eLanguage_English:
		if ((flags & 1) == 0) {
			return;
		}
		break;
	case eLanguage_French:
		if ((flags & 0x2) == 0) return;
		break;
	case eLanguage_German:
		if ((flags & 0x4) == 0) return;
		break;
	case eLanguage_Spanish:
		if ((flags & 0x8) == 0) return;
		break;
	case eLanguage_Italian:
		if ((flags & 0x10) == 0) return;
		break;
	case eLanguage_Portuguese:
		if ((flags & 0x20) == 0) return;
		break;
	case eLanguage_Japanese:
		if ((flags & 0x40) == 0) return;
		break;
	case eLanguage_Taiwanese:
		if ((flags & 0x100) == 0) return;
		break;
	case eLanguage_Chinese:
		if ((flags & 0x80) == 0) return;
		break;
	case eLanguage_Korean:
		if ((flags & 0x200) == 0) return;
		break;
	case eLanguage_Other1:
		if ((flags & 0x400) == 0) return;
		break;
	case eLanguage_Other2:
		if ((flags & 0x800) == 0) return;
		break;
	case eLanguage_Other3:
		if ((flags & 0x1000) == 0) return;
		break;
	case eLanguage_Other4:
		if ((flags & 0x2000) == 0) return;
		break;
	default:
		break;
	}
	FontSpecs fs;
	memset(&fs, 0, sizeof(fs));
	AP_SET4(fs.colour.m_Vector, 1.0f, 1.0f, 1.0f, 1.0f);
	fs.yScale = 1.0f;
	fs.x = 0.075f;
	fs.xScale = 1.0f;
	fs.w = -1.0f;
	fs.fontType = 0;
	fs.textType = 0;
	fs.y = 0.0f;
	fs.spacing = 0.0f;
	fs.justify = EJustify_Left;
	fs.flags = 0;
	fs.y = this->GetY(line);
	float *pColour = AP_F4(fs.colour.m_Vector);
	pColour[0] = (float)pSub->fgColour.r * 0.003921569f;
	pColour[1] = (float)pSub->fgColour.g * 0.003921569f;
	pColour[2] = (float)pSub->fgColour.b * 0.003921569f;
	pColour[3] = (float)pSub->fgColour.a * 0.003921569f;
	fs.xScale = pSub->xScale;
	fs.yScale = pSub->yScale;
	fs.textType = this->m_hText;
	fs.w = 0.85f;
	fs.fontType = 0;
	uint32 justification = (flags >> 0xe) & 3;
	if (justification == 1) {
		fs.justify = EJustify_Right;
	} else if (justification == 2) {
		fs.justify = EJustify_Centered;
	} else {
		fs.justify = EJustify_Left;
	}
	uint32 effects = (flags >> 0x10) & 0x1f;
	if (effects != 0) {
		float factor = (time - pSub->fBegin) / (pSub->fEnd - pSub->fBegin);
		factor = factor > 0.0f ? factor : 0.0f;
		factor = factor < 1.0f ? factor : 1.0f;
		if ((effects & 1) != 0) {
			if ((effects & 4) != 0) {
				fs.x = fs.x + (1.0f - factor);
			} else {
				fs.x = fs.x + (factor + -1.0f);
			}
		} else if ((effects & 2) != 0) {
			if ((effects & 4) != 0) {
				fs.x = fs.x + factor;
			} else {
				fs.x = fs.x - factor;
			}
		}
		if ((effects & 8) != 0) {
			pColour[3] = pColour[3] * factor;
		} else if ((effects & 0x10) != 0) {
			pColour[3] = pColour[3] * (1.0f - factor);
		}
	}
	MAv2 dimensions = ((CFontManager *)(_7hamster_g_aSingletons[10]))->Print(piViewport, fs, (uint32)(flags >> 0x16));
	if (this->m_bDrawTextBox != false) {
		Sprite sprite;
		SSpriteInstance instance;
		float xPos;
		if (fs.justify == EJustify_Right) {
			xPos = (fs.x + fs.w) - dimensions.m_Vector.v[0];
		} else if (fs.justify == EJustify_Centered) {
			xPos = fs.x + (fs.w - dimensions.m_Vector.v[0]) * 0.5f;
		} else {
			xPos = fs.x;
		}
		instance.whichSubstance = 0;
		instance.materialID.handle_m = 0xffff0037;
		instance.numSprites = 1;
		instance.sprites = &sprite;
		sprite.positionX = xPos - 0.0125f;
		sprite.positionY = fs.y;
		sprite.sizeX = dimensions.m_Vector.v[0] + 0.025f;
		sprite.sizeY = dimensions.m_Vector.v[1];
		sprite.topLeftU = 0.0f;
		sprite.topLeftV = 0.0f;
		sprite.bottomRightU = 1.0f;
		sprite.bottomRightV = 1.0f;
		AP_SET4(sprite.colour.m_Vector, 0.0f, 0.0f, 0.0f, 0.5f);
		((CPS2Viewport *)piViewport.m_pPointer)->AddSpriteInstance(&instance);
	}}

// 0x2ae7e8 CSubtitles::~CSubtitles
CSubtitles::~CSubtitles() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;

  this->Release();

  return;
}

// 0x2ae840 CSubtitles::AreYouDoneYet
bool CSubtitles::AreYouDoneYet() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SBN_HEADER *pHeader;
	if (fileIsBusy(this->m_hFile)) {
		return false;
	}
	fileClose(this->m_hFile);
	SBN_HEADER *pHeader = (SBN_HEADER *)this->m_pBuffer;
	this->m_hFile = -1;
	if (pHeader->magic == 0xb308cf10u && pHeader->fVersion == 1.0f) {
		for (int i = 0; i < 12; i++) {
			unsigned int offset = pHeader->offsets[i];
			if (offset == 0) {
				this->m_pSubtitles[i] = nullptr;
			} else {
				SBN_BLOCK *pBlock = (SBN_BLOCK *)(this->m_pBuffer + offset);
				this->m_pSubtitles[i] = pBlock;
				pBlock->iCurrentSub = 0;
			}
		}
		return true;
	}
	this->Release();
	return true;}

// 0x2ae910 CSubtitles::FrameToTime
float CSubtitles::FrameToTime(int frame) {
  return (float)frame * 0.04f;
}

// 0x2ae930 CSubtitles::GetY
float CSubtitles::GetY(uint32 line) {
	// locals in the PS2 build (incl. inlined callees):
	// float ystep;
  return (float)line * 0.07083334f + 0.075f;
}

