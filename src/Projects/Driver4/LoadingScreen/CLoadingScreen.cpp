// STATUS: PORTED untested: 0x1d7b80 Initialise (tester: reference result; reviewed vs asm). Ball table = the PS2 global _14CLoadingScreen_m_ballPositions
// bucket: manual   PS2 file: Projects/Driver4/LoadingScreen/CLoadingScreen.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/LoadingScreen/CLoadingScreen.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

short _14CLoadingScreen_m_ballPositions[16][2] = {{319, 50}, {372, 64}, {417, 104}, {447, 163}, {458, 234}, {447, 304}, {417, 363}, {372, 403}, {319, 417}, {267, 403}, {222, 363}, {192, 304}, {181, 234}, {192, 163}, {222, 104}, {267, 64}};

// 0x1d79c8 CLoadingScreen::CLoadingScreen
CLoadingScreen::CLoadingScreen() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t2;
	// uint128_t t1;
  bool bVar1;
  int iVar2;

  AP_SET4((this->m_fontSpecs).colour.m_Vector, 1.0f, 1.0f, 1.0f, 1.0f);
  (this->m_fontSpecs).w = -1.0f;
  (this->m_fontSpecs).yScale = 1.0f;
  (this->m_ballInstance).materialID.handle_m = 0xcccccccc;
  (this->m_fontSpecs).fontType = 0;
  (this->m_fontSpecs).textType = 0;
  (this->m_fontSpecs).x = 0.0f;
  (this->m_fontSpecs).y = 0.0f;
  (this->m_fontSpecs).xScale = 1.0f;
  (this->m_fontSpecs).spacing = 0.0f;
  (this->m_fontSpecs).justify = EJustify_Left;
  (this->m_fontSpecs).flags = 0;
  (this->m_bgInstance).materialID.handle_m = 0xcccccccc;
  (this->m_bgInstance).whichSubstance = 0;
  (this->m_ballInstance).whichSubstance = 0;
  iVar2 = 0xe;
  do {
    bVar1 = iVar2 != -1;
    iVar2 = iVar2 + -1;
  } while (bVar1);
  (this->m_piChunkBuffer).m_pPointer = nullptr;
}

// 0x1d7a90 CLoadingScreen::~CLoadingScreen
CLoadingScreen::~CLoadingScreen() {
	// locals in the PS2 build (incl. inlined callees):
	// struct void_hamster__SHamsterDelete d;
	// int __in_chrg;
  IChunkBuffer *pIVar1;
  bool bVar3;
  void_hamster__SHamsterDelete d;

  this->Deactivate();
  ((IRenderer *)(_7hamster_g_aSingletons[4]))->SetRendererMode((ERendererMode)(3));
  pIVar1 = (this->m_piChunkBuffer).m_pPointer;
  (pIVar1)->Deactivate();
  pIVar1 = (this->m_piChunkBuffer).m_pPointer;
  (pIVar1)->UnregisterData();
  pIVar1 = (this->m_piChunkBuffer).m_pPointer;
  do {
    bVar3 = (pIVar1)->AreYouDoneYet();
    pIVar1 = (this->m_piChunkBuffer).m_pPointer;
  } while (!bVar3);
  d = void_hamster__SHamsterDelete();
  (&d)->operator()(pIVar1);

  return;
}

// 0x1d7b80 CLoadingScreen::Initialise
void CLoadingScreen::Initialise(char *szFilename) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IChunkDataManager_int_ aManager;
	// creator_function_return_type p;
	// struct CLoadingScreen *pToCopy;
	// struct CLoadingScreen *from;
	// struct CLoadingScreen *p;
	// uint128_t t1;
	// uint128_t t2;
	// uint i;
	CAutoPtr_IChunkDataManager_int_ aManager;
	aManager.m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[EObjectType_MainRenderer];
	void *genericStrings = _7hamster_g_aSingletons[ESingletonType_GenericStringManager];
	if (m_fileChunker.OpenChunks(szFilename)) {
		IChunkBuffer *chunkBuffer = (IChunkBuffer *)hamster__CreateObject(EFactoryType_ChunkBuffer);
		hamster__GetFactoryName(EFactoryType_ChunkBuffer);
		m_piChunkBuffer.m_pPointer = chunkBuffer;
		CAutoPtr_IChunkMemoryPool_int_ noHeap;
		noHeap.m_pPointer = nullptr;
		chunkBuffer->Initialise(&aManager, &aManager + 1, 0, noHeap);
		m_piChunkBuffer.m_pPointer->RegisterData(m_fileChunker, 0);
		CAutoPtr_ITask_int_ task;
		task.m_pPointer = static_cast<ITask *>(this);
		((ITaskManager *)_7hamster_g_aSingletons[ESingletonType_TaskManager])->AddTask(task);
		m_bgSprite.positionX = 0.0f;
		float zero = m_bgSprite.positionX;
		float black[4] = {zero, zero, zero, 1.0f};
		memcpy(&m_bgSprite.colour, black, 16);
		m_bgInstance.numSprites = 1;
		m_bgInstance.materialID.handle_m = 0x2c0004;
		m_bgSprite.topLeftV = zero;
		m_bgInstance.sprites = &m_bgSprite;
		m_ballInstance.numSprites = 0x10;
		m_ballInstance.sprites = m_ballSprites;
		m_ballInstance.materialID.handle_m = 0x380000;
		m_bgSprite.positionY = 0.0f;
		m_bgSprite.sizeX = 1.0f;
		m_bgSprite.sizeY = 1.0f;
		m_bgSprite.topLeftU = zero;
		m_bgSprite.bottomRightU = 1.0f;
		m_bgSprite.bottomRightV = 1.0f;
		uint32 i = 0;
		do {
			Sprite &ball = m_ballSprites[i];
			ball.positionX = (float)(int)(short)_14CLoadingScreen_m_ballPositions[i][0] * 0.0015625f;
			ball.sizeX = 0.0f;
			ball.sizeY = 0.0f;
			float white[4] = {1.0f, 1.0f, 1.0f, 1.0f};
			memcpy(&ball.colour, white, 16);
			ball.topLeftU = 0.0f;
			ball.topLeftV = 0.0f;
			ball.bottomRightU = 1.0f;
			ball.bottomRightV = 1.0f;
			ball.positionY = (float)(int)(short)_14CLoadingScreen_m_ballPositions[i][1] * 0.0020833334f;
			i = i + 1;
		} while (i < m_ballInstance.numSprites);
		m_fontSpecs.fontType = 0;
		float whiteFont[4] = {1.0f, 1.0f, 1.0f, 1.0f};
		memcpy(&m_fontSpecs.colour, whiteFont, 16);
		m_fontSpecs.textType = ((CGenericStringManager *)genericStrings)->GetHandle(EGenericTextID_MU);
		m_iTextID = 3;
		m_fontSpecs.y = 0.45f;
		m_fontSpecs.yScale = 1.0f;
		m_fontSpecs.justify = EJustify_Centered;
		m_fontSpecs.x = 0.0f;
		m_fontSpecs.w = 1.0f;
		m_fontSpecs.xScale = 1.0f;
		m_fontSpecs.flags = 0;
		m_fScale = 0.0f;
		m_bLoaded = false;
		m_bActive = false;
	}
}

// 0x1d7e00 CLoadingScreen::Draw
void CLoadingScreen::Draw(struct CAutoPtr_IViewport_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// float scale;
	// uint i;
	// MAreal x;
	if (m_bLoaded != false) {
		float scale = m_fScale + 0.5f;
		m_fScale = scale;
		if (36.0f <= scale) m_fScale = scale - 72.0f;
		float phase = -m_fScale;
		for (uint32 i = 0; i < m_ballInstance.numSprites; i++) {
			Sprite &ball = m_ballSprites[i];
			float ph = fabsf(phase);
			phase = phase + 4.5f;
			float size = 44.0f - ph;
			ball.positionX = ((float)(int)(short)_14CLoadingScreen_m_ballPositions[i][0] - size * 0.5f) * 0.0015625f;
			ball.sizeX = size * 0.0015625f;
			ball.sizeY = size * 0.0020833334f;
			ball.positionY = ((float)(int)(short)_14CLoadingScreen_m_ballPositions[i][1] - size * 0.5f) * 0.0020833334f;
			if (36.0f <= phase) phase = phase - 72.0f;
		}
		piViewport.m_pPointer->AddSpriteInstance(&m_bgInstance);
		piViewport.m_pPointer->AddSpriteInstance(&m_ballInstance);
		((IFontManager *)_7hamster_g_aSingletons[ESingletonType_FontManager])->Print(piViewport, m_fontSpecs, (uint32)m_iTextID);
	}
}

// 0x1d7fd8 CLoadingScreen::AreYouDoneYet
bool CLoadingScreen::AreYouDoneYet() {
  IChunkBuffer *pIVar1;
  bool areYouDoneYet;
  char cVar4;
  
                    /* end of inlined section */
  cVar4 = this->m_bLoaded;
  if ((bool)cVar4 == false) {
    pIVar1 = (this->m_piChunkBuffer).m_pPointer;
    areYouDoneYet = (pIVar1)->AreYouDoneYet();
    if (areYouDoneYet) {
      pIVar1 = (this->m_piChunkBuffer).m_pPointer;
      (pIVar1)->Activate();
      ((CFileChunker *)(&this->m_fileChunker))->CloseChunks();
      this->m_bLoaded = true;
      cVar4 = this->m_bLoaded;
    }
    else {
      cVar4 = this->m_bLoaded;
    }
  }
  return (bool)cVar4;
}

// 0x1d8050 CLoadingScreen::Activate
void CLoadingScreen::Activate(bool bRelocating) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLoadingScreen *pToCopy;
	// struct CLoadingScreen *from;
	// struct CLoadingScreen *p;
	// struct IDrawToViewport *from;
  int iVar1;
  
  if (this->m_bActive == false) {
    iVar1 = 3;
    if (bRelocating) {
      iVar1 = 4;
    }
    this->m_bActive = true;
    this->m_iTextID = iVar1;
    ((CGenericViewport *)(_7hamster_g_aSingletons[0x7f]))->RegisterViewport(CAutoPtr_IDrawToViewport_int_{(decltype(CAutoPtr_IDrawToViewport_int_::m_pPointer))(this)});
  }
  return;
}

// 0x1d80b0 CLoadingScreen::Deactivate
void CLoadingScreen::Deactivate() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLoadingScreen *pToCopy;
	// struct CLoadingScreen *from;
	// struct CLoadingScreen *p;
	// struct IDrawToViewport *from;
  if (this->m_bActive != false) {
    this->m_bActive = false;
    ((CGenericViewport *)(_7hamster_g_aSingletons[0x7f]))->UnregisterViewport(CAutoPtr_IDrawToViewport_int_{(decltype(CAutoPtr_IDrawToViewport_int_::m_pPointer))(this)});
  }
  return;
}

