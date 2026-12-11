// STATUS: PORTED untested: 0x2b98f8(PS2 loops) 0x2b9cf0 0x2b9d90 0x2b9e30 0x2b9ed0 0x2b9f88 0x2ba040 0x2ba0f8 0x2ba1f0 0x2ba290 0x2ba408 0x2ba4d0 0x2bb978 0x2bb9b0 (PS2 null-font crashes on every trial; variadics pass va_list via va_start to IGameFont, reviewed vs asm twice). Load/Initialise/LoadFont/UnloadFont/GetFontFileName FAIL only via tester gap (same-file callee/DAT pointer 0xffffffff)
// note (retest 2026-12-11): GetFontFileName fixed (returns the "" literal). Remaining FAILs: Transform3DSpecTo2D ~1e-4 drift from the real ported CPS2Viewport::GetViewportPosition (PS2 truncating FPU), asm matches; Load/Initialise/LoadFont port crash on garbage OpenChunks state (tester state gap)
// bucket: manual   PS2 file: Projects/Hamster/02.28_d4/Hamster/Font/CFontManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Font/CFontManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2b98f8 CFontManager::CFontManager
CFontManager::CFontManager() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IChunkDataManager_int_ aManagers[2];
	// creator_function_return_type p;
	// (the four CFileChunker members are constructed by the C++ member initialisation)
	for (int i = 0; i < 4; i++) {
		m_fontList[i].nReferenceCount = 0;
	}
	m_eState = 0; // Idle
	IGameFont *gameFont = (IGameFont *)hamster__CreateObject(EFactoryType_Font);
	hamster__GetFactoryName(EFactoryType_Font);
	m_fontList[0].piGameFont = gameFont;
	CAutoPtr_IChunkDataManager_int_ aManagers[2];
	aManagers[0].m_pPointer = (struct IChunkDataManager *)_7hamster_g_aSingletons[4];
	aManagers[1].m_pPointer = (struct IChunkDataManager *)gameFont;
	IChunkBuffer *chunkBuffer = (IChunkBuffer *)hamster__CreateObject(EFactoryType_ChunkBuffer);
	hamster__GetFactoryName(EFactoryType_ChunkBuffer);
	m_fontList[0].piChunkBuffer = chunkBuffer;
	m_fontList[0].piChunkBuffer->Initialise(aManagers, aManagers + 2, 0x30000, CAutoPtr_IChunkMemoryPool_int_{nullptr});
	m_bInitialised = false;
}

// 0x2b9a08 CFontManager::Release
bool CFontManager::Release() {
	if (m_bInitialised == false) {
		return false;
	}
	if (m_hDefaultFont != -1) {
		m_fontList[m_hDefaultFont].piChunkBuffer->UnregisterData();
		m_eState = 2; // Unloading
		m_busyFont = m_hDefaultFont;
		while (!this->AreYouDoneYet()) {
		}
	}
	m_fontList[0].piChunkBuffer->UnregisterData();
	while (!m_fontList[0].piChunkBuffer->AreYouDoneYet()) {
		((CTaskManager *)_7hamster_g_aSingletons[9])->Step();
	}
	m_bInitialised = false;
	return true;
}

// 0x2b9b00 CFontManager::ChangeLanguage
void CFontManager::ChangeLanguage() {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
	((IRenderer *)(_7hamster_g_aSingletons[4]))->SetRendererMode((ERendererMode)(3));
	for (uint i = 0; i < 4; i++) {
		int refCount = m_fontList[i].nReferenceCount;
		if (0 < refCount) {
			this->Unload(i);
			while (((CTaskManager *)(_7hamster_g_aSingletons[9]))->AreYouDoneYet() == 0) {
				((CTaskManager *)(_7hamster_g_aSingletons[9]))->Step();
			}
			m_fontList[i].nReferenceCount = refCount;
		}
	}
	((IRenderer *)(_7hamster_g_aSingletons[4]))->SetRendererMode((ERendererMode)(2));
	for (uint i = 0; i < 4; i++) {
		int refCount = m_fontList[i].nReferenceCount;
		if (0 < refCount) {
			this->Load(i, m_fontList[i].szFilename);
			while (((CTaskManager *)(_7hamster_g_aSingletons[9]))->AreYouDoneYet() == 0) {
				((CTaskManager *)(_7hamster_g_aSingletons[9]))->Step();
			}
			m_fontList[i].nReferenceCount = refCount;
		}
	}
	((IRenderer *)(_7hamster_g_aSingletons[4]))->SetRendererMode((ERendererMode)(0));
}

// 0x2b9cf0 CFontManager::Print
struct MAv2 CFontManager::Print(struct CAutoPtr_IViewport_int_ piView, struct FontSpecs &spec, uint32 textID, ...) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 dim;
	MAv2 dim;
	va_list ap;
	va_start(ap, textID);
	IGameFont *font = GetFontReady(spec);
	dim = font->Print(piView, textID, ap);
	va_end(ap);
	return dim;
}

// 0x2b9d90 CFontManager::Print
struct MAv2 CFontManager::Print(struct CAutoPtr_IViewport_int_ piView, struct FontSpecs &spec, char *szFormat, ...) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 dim;
	MAv2 dim;
	va_list ap;
	va_start(ap, szFormat);
	IGameFont *font = GetFontReady(spec);
	dim = font->Print(piView, szFormat, ap);
	va_end(ap);
	return dim;
}

// 0x2b9e30 CFontManager::Print
struct MAv2 CFontManager::Print(struct CAutoPtr_IViewport_int_ piView, struct FontSpecs &spec, UTF16 *szFormat, ...) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 dim;
	MAv2 dim;
	va_list ap;
	va_start(ap, szFormat);
	IGameFont *font = GetFontReady(spec);
	dim = font->Print(piView, szFormat, ap);
	va_end(ap);
	return dim;
}

// 0x2b9ed0 CFontManager::GetDimensions
struct MAv2 CFontManager::GetDimensions(bool bLineLooping, struct FontSpecs &spec, uint32 textID, ...) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 dim;
	MAv2 dim;
	dim.m_Vector.v[0] = 0.0f;
	dim.m_Vector.v[1] = 0.0f;
	va_list ap;
	va_start(ap, textID);
	IGameFont *font = GetFontReady(spec);
	dim = font->GetDimensions(bLineLooping, textID, ap);
	va_end(ap);
	return dim;
}

// 0x2b9f88 CFontManager::GetDimensions
struct MAv2 CFontManager::GetDimensions(bool bLineLooping, struct FontSpecs &spec, char *szFormat, ...) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 dim;
	MAv2 dim;
	dim.m_Vector.v[0] = 0.0f;
	dim.m_Vector.v[1] = 0.0f;
	va_list ap;
	va_start(ap, szFormat);
	IGameFont *font = GetFontReady(spec);
	dim = font->GetDimensions(bLineLooping, szFormat, ap);
	va_end(ap);
	return dim;
}

// 0x2ba040 CFontManager::GetDimensions
struct MAv2 CFontManager::GetDimensions(bool bLineLooping, struct FontSpecs &spec, UTF16 *szFormat, ...) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 dim;
	MAv2 dim;
	dim.m_Vector.v[0] = 0.0f;
	dim.m_Vector.v[1] = 0.0f;
	va_list ap;
	va_start(ap, szFormat);
	IGameFont *font = GetFontReady(spec);
	dim = font->GetDimensions(bLineLooping, szFormat, ap);
	va_end(ap);
	return dim;
}

// 0x2ba0f8 CFontManager::GetFontReady
struct IGameFont *CFontManager::GetFontReady(struct FontSpecs &spec) {
	// locals in the PS2 build (incl. inlined callees):
	// struct IGameFont *pFont;
	IGameFont *pFont = m_fontList[spec.fontType].piGameFont;
	pFont->SetTextType(spec.textType);
	pFont->SetPosition(spec.x, spec.y, spec.w);
	pFont->SetScaleXY(spec.xScale, spec.yScale);
	pFont->SetSpacing(spec.spacing);
	pFont->SetColour(spec.colour);
	pFont->SetJustify(spec.justify);
	pFont->SetFlags(spec.flags);
	return pFont;
}

// 0x2ba1f0 CFontManager::DebugPrint
struct MAv2 CFontManager::DebugPrint(struct CAutoPtr_IViewport_int_ piView, struct FontSpecs &spec, char *szString, ...) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 dim;
	MAv2 dim;
	va_list ap;
	va_start(ap, szString);
	IGameFont *font = GetFontReady(spec);
	dim = static_cast<IDebugGameFont *>(font)->DebugPrint(piView, szString, ap);
	va_end(ap);
	return dim;
}

// 0x2ba290 CFontManager::DebugPrint
struct MAv2 CFontManager::DebugPrint(struct CAutoPtr_IViewport_int_ piView, struct FontSpecs &spec, UTF16 *szString, ...) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 dim;
	MAv2 dim;
	va_list ap;
	va_start(ap, szString);
	IGameFont *font = GetFontReady(spec);
	dim = static_cast<IDebugGameFont *>(font)->DebugPrint(piView, szString, ap);
	va_end(ap);
	return dim;
}

// 0x2ba330 CFontManager::Transform3DSpecTo2D
void CFontManager::Transform3DSpecTo2D(struct CAutoPtr_IViewport_int_ piView, struct FontSpecs &spec) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 outPosition;
	// MAreal x;
	// MAreal y;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
	auto *spec__p = &spec;
  EJustify EVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  ulong uVar4;
  MAv4 worldPosition;
  float z;
  MAv4 outPosition;
  memset(&outPosition, 0, sizeof(outPosition)); // PS2: stack slot (a mocked callee leaves it untouched)
  
  uVar2 = spec__p->x;
  uVar3 = spec__p->y;
  AP_F4(worldPosition.m_Vector)[1] = BITCAST(float,uVar3);
  AP_F4(worldPosition.m_Vector)[0] = BITCAST(float,uVar2);
  uVar4 = SUB168(ZEXT416(0x3f800000),0) << 0x20 | (ulong)BITCAST(uint,spec__p->w);
  AP_F4(worldPosition.m_Vector)[2] = BITCAST(float,(int)uVar4);
  AP_F4(worldPosition.m_Vector)[3] = BITCAST(float,(int)(uVar4 >> 0x20));
  ((CPS2Viewport *)(piView.m_pPointer))->CPS2Viewport::GetViewportPosition(outPosition, worldPosition);
  EVar1 = spec__p->justify;
  if (EVar1 == EJustify_Right) {
    z = AP_F4(outPosition.m_Vector)[0] - 1.0f;
    spec__p->w = 1.0f;
    spec__p->y = AP_F4(outPosition.m_Vector)[1];
  }
  else {
    if (((int)EVar1 < 2) || (EVar1 != EJustify_Centered)) {
      spec__p->w = 1.0f;
      spec__p->x = AP_F4(outPosition.m_Vector)[0];
      spec__p->y = AP_F4(outPosition.m_Vector)[1];
      return;
    }
    z = AP_F4(outPosition.m_Vector)[0] - 0.5f;
    spec__p->w = 1.0f;
    spec__p->y = AP_F4(outPosition.m_Vector)[1];
  }
  spec__p->x = z;
  return;
}

// 0x2ba408 CFontManager::DebugPrint3D
void CFontManager::DebugPrint3D(struct CAutoPtr_IViewport_int_ piView, struct FontSpecs &spec, char *szString, ...) {
	// locals in the PS2 build (incl. inlined callees):
	// struct FontSpecs threeDeeSpec;
	va_list ap;
	va_start(ap, szString);
	FontSpecs threeDeeSpec = spec;
	Transform3DSpecTo2D(piView, threeDeeSpec);
	IGameFont *font = GetFontReady(threeDeeSpec);
	static_cast<IDebugGameFont *>(font)->DebugPrint(piView, szString, ap);
	va_end(ap);
}

// 0x2ba4d0 CFontManager::DebugPrint3D
void CFontManager::DebugPrint3D(struct CAutoPtr_IViewport_int_ piView, struct FontSpecs &spec, UTF16 *szString, ...) {
	// locals in the PS2 build (incl. inlined callees):
	// struct FontSpecs threeDeeSpec;
	va_list ap;
	va_start(ap, szString);
	FontSpecs threeDeeSpec = spec;
	Transform3DSpecTo2D(piView, threeDeeSpec);
	IGameFont *font = GetFontReady(threeDeeSpec);
	static_cast<IDebugGameFont *>(font)->DebugPrint(piView, szString, ap);
	va_end(ap);
}

// 0x2ba598 CFontManager::Load
bool CFontManager::Load(uint font, char *szFilename) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SReferenceCountedFontInnards &riGameFont;
	// struct CAutoPtr_IChunkDataManager_int_ aManagers[2];
	// creator_function_return_type p;
	// struct CFontManager *pToCopy;
	// struct CFontManager *from;
	// struct CFontManager *p;
	SReferenceCountedFontInnards *riGameFont = &m_fontList[font];
	if (!riGameFont->fileChunker.OpenChunks(szFilename)) {
		return false;
	}
	if (font - 1 < 3) {
		CAutoPtr_IChunkDataManager_int_ aManagers[2];
		IGameFont *gameFont = (IGameFont *)hamster__CreateObject(EFactoryType_Font);
		hamster__GetFactoryName(EFactoryType_Font);
		riGameFont->piGameFont = gameFont;
		aManagers[0].m_pPointer = (struct IChunkDataManager *)_7hamster_g_aSingletons[4];
		aManagers[1].m_pPointer = (struct IChunkDataManager *)gameFont;
		IChunkBuffer *chunkBuffer = (IChunkBuffer *)hamster__CreateObject(EFactoryType_ChunkBuffer);
		hamster__GetFactoryName(EFactoryType_ChunkBuffer);
		riGameFont->piChunkBuffer = chunkBuffer;
		chunkBuffer->Initialise(aManagers, aManagers + 2, 0, CAutoPtr_IChunkMemoryPool_int_{nullptr});
	}
	strcpy(riGameFont->szFilename, szFilename);
	riGameFont->nReferenceCount = 1;
	riGameFont->piChunkBuffer->RegisterData(font + 0x28, riGameFont->fileChunker, 0);
	m_eState = 1; // Loading
	m_busyFont = font;
	CAutoPtr_ITask_int_ task;
	task.m_pPointer = static_cast<ITask *>(this);
	((ITaskManager *)_7hamster_g_aSingletons[9])->AddTask(task);
	return true;
}

// 0x2ba708 CFontManager::Unload
bool CFontManager::Unload(uint font) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CFontManager *pToCopy;
	// struct CFontManager *from;
	// struct CFontManager *p;
	m_fontList[font].piChunkBuffer->Deactivate();
	m_fontList[font].piChunkBuffer->UnregisterData();
	m_busyFont = font;
	m_eState = 2; // Unloading
	CAutoPtr_ITask_int_ task;
	task.m_pPointer = static_cast<ITask *>(this);
	((ITaskManager *)_7hamster_g_aSingletons[9])->AddTask(task);
	return true;
}

// 0x2bb5c8 CFontManager::~CFontManager
CFontManager::~CFontManager() {
	// locals in the PS2 build (incl. inlined callees):
	// struct IChunkBuffer *piObject;
	// struct IGameFont *piObject;
	// uint32 i;
	// int __in_chrg;
	void_hamster__SHamsterDelete d;
	d(m_fontList[0].piChunkBuffer);
	d(m_fontList[0].piGameFont);
	// the four CFileChunker members are destroyed by C++ (the PS2 calls ~CFileChunker explicitly, last to first)
}

// 0x2bb6c0 CFontManager::Initialise
bool CFontManager::Initialise(char *szFilename) {
  bool bVar1;
  RI_HFONT loadFont;
  
  bVar1 = false;
  if (this->m_bInitialised == false) {
    this->m_bInitialised = true;
    this->m_eState = Idle;
    this->m_busyFont = -1;
    if (szFilename == nullptr) {
      this->m_hDefaultFont = -1;
      bVar1 = true;
    }
    else {
      loadFont = (this)->LoadFont(szFilename);
      this->m_hDefaultFont = loadFont;
      while (bVar1 = (this)->AreYouDoneYet(), !bVar1) {
      }
      bVar1 = true;
    }
  }
  return bVar1;
}

// 0x2bb748 CFontManager::LoadFont
RI_HFONT CFontManager::LoadFont(char *szFilename) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 i;
  bool load;
  long lVar2;
  int *piVar3;
  int *piVar4;
  uint uVar5;
  uint uVar6;
  char *pcVar7;
  
  piVar3 = &this->m_fontList[0].nReferenceCount;
  uVar6 = 0;
  pcVar7 = this->m_fontList[0].szFilename;
  piVar4 = piVar3;
  while ((*piVar4 < 1 || (lVar2 = strcasecmp(pcVar7,szFilename), lVar2 != 0))) {
    uVar6 = uVar6 + 1;
    pcVar7 = pcVar7 + 0x1ee0;
    piVar4 = piVar4 + 0x7b8;
    if (3 < uVar6) {
      uVar6 = 0;
      do {
        if (*piVar3 == 0) {
          load = this->Load(uVar6, szFilename);
          uVar5 = 0xffffffff;
          if (load) {
            uVar5 = uVar6;
          }
          return uVar5;
        }
        uVar6 = uVar6 + 1;
        piVar3 = piVar3 + 0x7b8;
      } while (uVar6 < 4);
      return -1;
    }
  }
  *piVar4 = *piVar4 + 1;
  this->m_busyFont = uVar6;
  return uVar6;
}

// 0x2bb838 CFontManager::UnloadFont
void CFontManager::UnloadFont(RI_HFONT hFont) {
  int iVar1;
  int *piVar2;
  
  piVar2 = &this->m_fontList[hFont].nReferenceCount;
  iVar1 = *piVar2 + -1;
  *piVar2 = iVar1;
  if (iVar1 == 0) {
    this->Unload(hFont);
  }
  return;
}

// 0x2bb878 CFontManager::GetFontFileName
char *CFontManager::GetFontFileName(RI_HFONT hFont) {
  if (this->m_fontList[hFont].nReferenceCount < 1) {
    return (char *)""; // 0x452900 = "" (empty string literal)
  }
  return this->m_fontList[hFont].szFilename;
}

// 0x2bb8a8 CFontManager::AreYouDoneYet
bool CFontManager::AreYouDoneYet() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SReferenceCountedFontInnards &rFontInnards;
	// bool bDone;
	// struct IChunkBuffer *piObject;
	// struct IGameFont *piObject;
	if (m_eState == 0) { // Idle
		m_busyFont = -1;
		return true;
	}
	SReferenceCountedFontInnards *rFontInnards = &m_fontList[m_busyFont];
	bool bDone = rFontInnards->piChunkBuffer->AreYouDoneYet();
	if (bDone) {
		if (m_eState == 2) { // Unloading
			if (m_busyFont != 0) {
				void_hamster__SHamsterDelete d;
				d(rFontInnards->piChunkBuffer);
				d(rFontInnards->piGameFont);
			}
			rFontInnards->fileChunker.Release();
			rFontInnards->nReferenceCount = 0;
			m_busyFont = -1;
			m_eState = 0;
		} else {
			m_eState = 0;
		}
	}
	return bDone;
}

// 0x2bb978 CFontManager::GetFontWidth
uint32 CFontManager::GetFontWidth(RI_HFONT hFont) {
	// locals in the PS2 build (incl. inlined callees):
	// struct IGameFont *pFont;
  IGameFont *pFont;
  uint32 fontWidth;
  
  pFont = this->m_fontList[hFont].piGameFont;
  fontWidth = pFont->GetFontWidth();
  return fontWidth;
}

// 0x2bb9b0 CFontManager::GetFontHeight
uint32 CFontManager::GetFontHeight(RI_HFONT hFont) {
	// locals in the PS2 build (incl. inlined callees):
	// struct IGameFont *pToCopy;
	// struct IGameFont *from;
	// struct IGameFont *p;
  IGameFont *piGameFont2;
  uint32 fontHeight;
  
  piGameFont2 = this->m_fontList[hFont].piGameFont;
  fontHeight = piGameFont2->GetFontHeight();
  return fontHeight;
}

