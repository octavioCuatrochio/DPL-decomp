// STATUS: PORTED
// note (retest 2026-12-11, ticked per policy): FAILs = PC object sizes passed to operator new (PS2 20/8, PC 40/24) and the heap bytes that follow
// bucket: platform   PS2 file: Projects/Hamster/02.28_d4/Hamster/Renderer/PS2/CPS2Renderer.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Renderer/PS2/CPS2Renderer.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2c4d68 CPS2Renderer::CPS2Renderer
CPS2Renderer::CPS2Renderer() {
	// locals in the PS2 build (incl. inlined callees):
	// struct IRendererMovie *renderer;
  PS2Renderer *pPVar1;
  
                    /* end of inlined section */

  this->drawifreadyEnabled_m = true;
  this->rendererMode_m = RM_NUM;

  pPVar1 = (PS2Renderer *)(operator_new(sizeof(PS2Renderer),(char *)"z:/Projects/Hamster/02.28_d4/Hamster/Renderer/PS2/CPS2Renderer.cpp",0x19));
  pPVar1 = new ((void *)(pPVar1)) PS2Renderer();
  this->actualRenderer_m = pPVar1;
  (this->movieDecoder_m).movieBuffer_m = 0;
  (this->movieDecoder_m).renderer_m = (IRendererMovie *)this;
}

// 0x2c4de8 CPS2Renderer::CreateModelContainer
struct CAutoPtr_IModelContainer_int_ CPS2Renderer::CreateModelContainer(EModelContainer type, void *data) {
	// locals in the PS2 build (incl. inlined callees):
	// struct PS2ModelContainer *modelContainer;
	// EModelContainer containerType;
	struct PS2ModelContainer *modelContainer = nullptr;
	if (type == MC_RUNTIMEGEOM) {
		modelContainer = this->actualRenderer_m->createRuntimeModelContainer((struct SRTModel *)data);
	}
	else if ((int)type < 2) {
		if (type == MC_SPOOLED) {
			modelContainer = this->actualRenderer_m->createModelContainer();
		}
	}
	else if (type == MC_PARTICLE) {
		modelContainer = this->actualRenderer_m->createParticleModelContainer();
	}
	// inlined CPS2ModelContainer constructor
	CPS2ModelContainer *wrapper = new (operator_new(sizeof(CPS2ModelContainer), (char *)"z:/Projects/Hamster/02.28_d4/Hamster/Renderer/PS2/CPS2Renderer.cpp", 0x6d)) CPS2ModelContainer();
	wrapper->type_m = type;
	wrapper->actualModelContainer_m = nullptr;
	wrapper->drawToModelContainer_m.m_pPointer = nullptr;
	wrapper->SetActualModelContainer(modelContainer); // vtable[17]
	return CAutoPtr_IModelContainer_int_{wrapper};
}

// 0x2c66c0 CPS2Renderer::~CPS2Renderer
CPS2Renderer::~CPS2Renderer() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
  void *p;
  
                    /* end of inlined section */

  if (this->actualRenderer_m != nullptr) {
    __builtin_delete(this->actualRenderer_m);
  }
  p = (this->movieDecoder_m).movieBuffer_m;
  this->actualRenderer_m = nullptr;
  if (p != 0) {
    free_dbg(p);
  }

  return;
}

// 0x2c6750 CPS2Renderer::Initialise
bool CPS2Renderer::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// EDisplayMode displayMode;
	// RendererDisplayMode realDisplayMode;
  long displayMode2;
  RendererDisplayMode displayMode;
  
  displayMode2 = ((CSystemConfig *)(_7hamster_g_aSingletons[ESingletonType_SystemConfig]))->GetDisplayMode();
  if (displayMode2 < 3) {
    displayMode = DM_PAL;
    if ((displayMode2 < 1) && (displayMode2 == 0)) {
      displayMode = DM_NTSC;
    }
  }
  else {
    displayMode = DM_PAL;
    if (displayMode2 == 3) {
      displayMode = DM_480P;
    }
  }
  ((PS2Renderer *)(this->actualRenderer_m))->initialise(displayMode);
  return true;
}

// 0x2c67d0 CPS2Renderer::Release
void CPS2Renderer::Release() {
  ((PS2Renderer *)(this->actualRenderer_m))->release();
  return;
}

// 0x2c67f0 CPS2Renderer::DrawIfReady
void CPS2Renderer::DrawIfReady() {
	if (this->drawifreadyEnabled_m == true) {
		if (this->rendererMode_m == RM_MOVIE) {
			this->actualRenderer_m->drawIfReady(MovieCallbackFunction, &this->movieDecoder_m);
		}
		else {
			this->actualRenderer_m->drawIfReady(nullptr, nullptr);
		}
	}
}

// 0x2c6848 CPS2Renderer::DeleteModelContainer
void CPS2Renderer::DeleteModelContainer(struct CAutoPtr_IModelContainer_int_ &piModelContainer) {
	// locals in the PS2 build (incl. inlined callees):
	// struct PS2ModelContainer *modelContainer;
	// struct IModelContainer *p;
	IModelContainer *p = piModelContainer.m_pPointer;
	struct PS2ModelContainer *modelContainer = ((CPS2ModelContainer *)p)->GetActualModelContainer(); // vtable[18]
	if (p != nullptr) {
		delete p; // deleting destructor (vtable[6], flag 3)
	}
	this->actualRenderer_m->deleteModelContainer(modelContainer);
}

// 0x2c68c0 CPS2Renderer::CreateViewport
struct CAutoPtr_IViewport_int_ CPS2Renderer::CreateViewport(struct CAutoPtr_IDrawToViewport_int_ drawToViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CPS2Viewport *viewportWrapper;
	// struct CPS2Viewport *pToCopy;
	// struct CPS2Viewport *from;
	// struct CPS2Viewport *p;
	// CViewport *from;
	CPS2Viewport *viewportWrapper = new (operator_new(sizeof(CPS2Viewport), (char *)"z:/Projects/Hamster/02.28_d4/Hamster/Renderer/PS2/CPS2Renderer.cpp", 0x86)) CPS2Viewport();
	struct PS2Viewport *viewport = this->actualRenderer_m->createViewport(CPS2Viewport::Draw, viewportWrapper);
	viewportWrapper->SetActualViewport(viewport);
	viewportWrapper->SetDrawInterface(drawToViewport);
	return CAutoPtr_IViewport_int_{(CViewport *)viewportWrapper};
}

// 0x2c6948 CPS2Renderer::DeleteViewport
void CPS2Renderer::DeleteViewport(struct CAutoPtr_IViewport_int_ &piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CPS2Viewport *pViewportWrapper;
	// struct PS2Viewport *viewport;
	// struct CAutoPtr_IViewport_int_ &rcpToCopy;
	// struct CAutoPtr_IViewport_int_ &from;
  CPS2Viewport *pViewportWrapper;
  PS2Viewport *viewport;
  
  pViewportWrapper = ((CPS2Viewport *)(piViewport.m_pPointer))->GetPointer();
  piViewport.m_pPointer = nullptr;
  viewport = pViewportWrapper->GetActualViewport();
  if (pViewportWrapper != nullptr) {
    delete pViewportWrapper;
  }
  ((PS2Renderer *)(this->actualRenderer_m))->deleteViewport(viewport);
  return;
}

// 0x2c69b8 CPS2Renderer::CreateViewport2D
struct CAutoPtr_IViewport_int_ CPS2Renderer::CreateViewport2D(struct CAutoPtr_IDrawToViewport_int_ drawToViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CPS2Viewport *viewportWrapper;
	// struct CPS2Viewport *pToCopy;
	// struct CPS2Viewport *from;
	// struct CPS2Viewport *p;
	// CViewport *from;
	CPS2Viewport *viewportWrapper = new (operator_new(sizeof(CPS2Viewport), (char *)"z:/Projects/Hamster/02.28_d4/Hamster/Renderer/PS2/CPS2Renderer.cpp", 0xa0)) CPS2Viewport();
	struct PS2Viewport *viewport = this->actualRenderer_m->createViewport2D(CPS2Viewport::Draw, viewportWrapper);
	viewportWrapper->SetActualViewport(viewport);
	viewportWrapper->SetDrawInterface(drawToViewport);
	return CAutoPtr_IViewport_int_{(CViewport *)viewportWrapper};
}

// 0x2c6a40 CPS2Renderer::DeleteViewport2D
void CPS2Renderer::DeleteViewport2D(struct CAutoPtr_IViewport_int_ &piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CPS2Viewport *pViewportWrapper;
	// struct PS2Viewport *viewport;
	// struct CAutoPtr_IViewport_int_ &rcpToCopy;
	// struct CAutoPtr_IViewport_int_ &from;
  CPS2Viewport *pViewportWrapper;
  PS2Viewport *viewport;
  
  pViewportWrapper = ((CPS2Viewport *)(piViewport.m_pPointer))->GetPointer();
  piViewport.m_pPointer = nullptr;
  viewport = pViewportWrapper->GetActualViewport();
  if (pViewportWrapper != nullptr) {
    delete pViewportWrapper;
  }
  ((PS2Renderer *)(this->actualRenderer_m))->deleteViewport(viewport);
  return;
}

// 0x2c6ab0 CPS2Renderer::CreateModule
struct CAutoPtr_IChunkDataModule_int_ CPS2Renderer::CreateModule() {
  CAutoPtr_IModelContainer_int_ CVar1;
  
  CVar1 = (this)->CreateModelContainer(MC_SPOOLED, 0);
  return CAutoPtr_IChunkDataModule_int_{(decltype(CAutoPtr_IChunkDataModule_int_::m_pPointer))((IChunkDataModule *)CVar1.m_pPointer)};
}

// 0x2c6ae0 CPS2Renderer::DeleteModule
void CPS2Renderer::DeleteModule(struct CAutoPtr_IChunkDataModule_int_ &module) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IModelContainer_int_ piModelContainer;
	// struct CAutoPtr_IChunkDataModule_int_ &rcpToCopy;
	// struct CAutoPtr_IChunkDataModule_int_ &from;
	// struct IChunkDataModule *p;
	auto *module__p = &module;
  CAutoPtr_IModelContainer_int_ piModelContainer;
  
  piModelContainer.m_pPointer = (IModelContainer *)module__p->m_pPointer;
  module__p->m_pPointer = (IChunkDataModule *)0x0;
  (this)->DeleteModelContainer(piModelContainer);
  return;
}

// 0x2c6b20 CPS2Renderer::OhMyGod
void *CPS2Renderer::OhMyGod(uint size) {
  void *borrowRendererMemory2;
  
  borrowRendererMemory2 = ((PS2Renderer *)(this->actualRenderer_m))->borrowRendererMemory(size);
  return borrowRendererMemory2;
}

// 0x2c6b40 CPS2Renderer::WereAllDoomed
void CPS2Renderer::WereAllDoomed(void *block) {
  ((PS2Renderer *)(this->actualRenderer_m))->returnRendererMemory(block);
  return;
}

// 0x2c6b60 CPS2Renderer::CreateRenderTarget
struct CAutoPtr_IRenderTarget_int_ CPS2Renderer::CreateRenderTarget(struct SRenderTarget *data) {
	// locals in the PS2 build (incl. inlined callees):
	// struct PS2RenderTarget *actualRenderTarget;
	// struct PS2RenderTarget *target;
	struct PS2RenderTarget *target = this->actualRenderer_m->createRenderTarget(data);
	// inlined CPS2RenderTarget constructor
	CPS2RenderTarget *wrapper = new (operator_new(sizeof(CPS2RenderTarget), (char *)"z:/Projects/Hamster/02.28_d4/Hamster/Renderer/PS2/CPS2Renderer.cpp", 0xd1)) CPS2RenderTarget();
	wrapper->actualRenderTarget_m = target;
	return CAutoPtr_IRenderTarget_int_{wrapper};
}

// 0x2c6bb0 CPS2Renderer::DeleteRenderTarget
void CPS2Renderer::DeleteRenderTarget(struct CAutoPtr_IRenderTarget_int_ &wrapper) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IRenderTarget_int_ &rcpToCopy;
	// struct CAutoPtr_IRenderTarget_int_ &from;
	// struct IRenderTarget *p;
	// struct CAutoPtr_IRenderTarget_int_ &r;
  IRenderTarget *p;
  
  this->actualRenderer_m->deleteRenderTarget(((CPS2RenderTarget *)wrapper.m_pPointer)->actualRenderTarget_m);
  p = wrapper.m_pPointer;
  if (p != nullptr) {
    delete (p);
  }
  return;
}

// 0x2c6c00 CPS2Renderer::SetMoodPrivate
void CPS2Renderer::SetMoodPrivate(ERendererMood mood_id, void *pData) {
	this->actualRenderer_m->setMood((EPS2_RendererMood)mood_id, pData);
}

// 0x2c6c20 CPS2Renderer::SetGameTime
void CPS2Renderer::SetGameTime(float gameTime) {
  ((PS2Renderer *)(this->actualRenderer_m))->setGameTime(gameTime);
  return;
}

// 0x2c6c40 CPS2Renderer::TheyThinkItsAllOver
struct CAutoPtr_IViewport_int_ CPS2Renderer::TheyThinkItsAllOver(struct CAutoPtr_IDrawToViewport_int_ unused0) {
	// locals in the PS2 build (incl. inlined callees):
	// struct PS2Viewport *result;
	// struct CPS2Viewport *wrapper;
	// struct CPS2Viewport *pToCopy;
	// struct CPS2Viewport *from;
	// struct CPS2Viewport *p;
	// CViewport *from;
  PS2Viewport *pPVar1;
  CViewport *pCVar2;
  
  pPVar1 = ((PS2Renderer *)((*(PS2Renderer **)&this->actualRenderer_m)))->PS2Renderer::theSkyIsFalling();
  pCVar2 = (CViewport *)0x0;
  if (pPVar1 != (PS2Viewport *)0x0) {
    pCVar2 = (CViewport *)(pPVar1->drawFunctionData_m);
  }
  return CAutoPtr_IViewport_int_{(decltype(CAutoPtr_IViewport_int_::m_pPointer))(pCVar2)};
}

// 0x2c6c70 CPS2Renderer::GetNumberDebugOptions
unsigned int CPS2Renderer::GetNumberDebugOptions() {
  unsigned int numberDebugOptions;
  
  numberDebugOptions = ((PS2Renderer *)(this->actualRenderer_m))->getNumberDebugOptions();
  return numberDebugOptions;
}

// 0x2c6c90 CPS2Renderer::GetDebugOptionName
char *CPS2Renderer::GetDebugOptionName(unsigned int index) {
  char *debugOptionName;
  
  debugOptionName = ((PS2Renderer *)(this->actualRenderer_m))->getDebugOptionName(index);
  return debugOptionName;
}

// 0x2c6cb0 CPS2Renderer::GetDebugOptionMin
int CPS2Renderer::GetDebugOptionMin(unsigned int index) {
  int debugOptionMin;
  
  debugOptionMin = ((PS2Renderer *)(this->actualRenderer_m))->getDebugOptionMin(index);
  return debugOptionMin;
}

// 0x2c6cd0 CPS2Renderer::GetDebugOptionMax
int CPS2Renderer::GetDebugOptionMax(unsigned int index) {
  int debugOptionMax;
  
  debugOptionMax = ((PS2Renderer *)(this->actualRenderer_m))->getDebugOptionMax(index);
  return debugOptionMax;
}

// 0x2c6cf0 CPS2Renderer::GetDebugOptionValue
int CPS2Renderer::GetDebugOptionValue(unsigned int index) {
  int debugOptionValue;
  
  debugOptionValue = ((PS2Renderer *)(this->actualRenderer_m))->getDebugOptionValue(index);
  return debugOptionValue;
}

// 0x2c6d10 CPS2Renderer::SetDebugOptionValue
void CPS2Renderer::SetDebugOptionValue(unsigned int index, int value) {
  ((PS2Renderer *)(this->actualRenderer_m))->setDebugOptionValue(index, value);
  return;
}

// 0x2c6d30 CPS2Renderer::SetRendererMode
bool CPS2Renderer::SetRendererMode(ERendererMode mode) {
  this->rendererMode_m = mode;
  ((PS2Renderer *)(this->actualRenderer_m))->setMovieMode(mode == RM_MOVIE);
  ((PS2Renderer *)(this->actualRenderer_m))->setRendererMode(mode);
  return true;
}

// 0x2c6d80 CPS2Renderer::GetRendererMode
ERendererMode CPS2Renderer::GetRendererMode() {
  return this->rendererMode_m;
}

// 0x2c6d88 CPS2Renderer::CreateMovieDecoder
struct CAutoPtr_IMovieDecoder_int_ CPS2Renderer::CreateMovieDecoder(struct CAutoPtr_INextMovieFrame_int_ nextFrame) {
  (this->movieDecoder_m).nextMovieFrame_m.m_pPointer = nextFrame.m_pPointer;
  return CAutoPtr_IMovieDecoder_int_{(decltype(CAutoPtr_IMovieDecoder_int_::m_pPointer))((IMovieDecoder *)&this->movieDecoder_m)};
}

// 0x2c6d98 CPS2Renderer::DeleteMovieDecoder
void CPS2Renderer::DeleteMovieDecoder(struct CAutoPtr_IMovieDecoder_int_ &decoder) {
  (this->movieDecoder_m).nextMovieFrame_m.m_pPointer = nullptr;
  return;
}

// 0x2c6da0 CPS2Renderer::DecodeMovieFrame
void CPS2Renderer::DecodeMovieFrame(void *data, unsigned int dataSize, struct SMovieInfo *movieInfo) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SPS2MovieInstance instance;
  SPS2MovieInstance instance;
  
  instance.width = movieInfo->videoWidth;
  instance.height = movieInfo->videoHeight;
  instance.frameData = data;
  instance.frameDataSize = dataSize;
  ((PS2Renderer *)(this->actualRenderer_m))->addMovieFrame(&instance);
  return;
}

// 0x2c6dd8 CPS2Renderer::GetBoundingBox
void CPS2Renderer::GetBoundingBox(PI_MODEL_HANDLE hModel, struct MAv4 *result) {
  ((PS2Renderer *)(this->actualRenderer_m))->getBoundingBox(hModel, result);
  return;
}

// 0x2c6df8 CPS2Renderer::GetLightingMode
ERendererLightingMode CPS2Renderer::GetLightingMode(PI_MODEL_HANDLE hModel) {
  ERendererLightingMode EVar1;
  
  EVar1 = (ERendererLightingMode)(((PS2Renderer *)(this->actualRenderer_m))->PS2Renderer::getLightingMode(hModel));
  return EVar1;
}

// 0x2c6e18 CPS2Renderer::SetLightingMode
void CPS2Renderer::SetLightingMode(PI_MODEL_HANDLE hModel, ERendererLightingMode mode) {
  ((PS2Renderer *)(this->actualRenderer_m))->setLightingMode(hModel, mode);
  return;
}

// 0x2c7360 MovieCallbackFunction
void MovieCallbackFunction(void *callbackData) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CPS2MovieDecoder *pToCopy;
	// struct CPS2MovieDecoder *from;
	// struct CPS2MovieDecoder *p;
	// struct IMovieDecoder *from;
	CPS2MovieDecoder *decoder = (CPS2MovieDecoder *)callbackData;
	INextMovieFrame *next = decoder->nextMovieFrame_m.m_pPointer;
	if (next != nullptr) {
		next->NextMovieFrame(CAutoPtr_IMovieDecoder_int_{(IMovieDecoder *)decoder}); // vtable[2]
	}
}

