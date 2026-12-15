// STATUS: PORTED untested: 0x18d890(PS2 crashed on every random input) | untested asm-reviewed line by line 2026-12-12
// bucket: manual   PS2 file: Projects/Driver4/Life/LifeVisuals.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/LifeVisuals.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x18d7d0 CLifeVisuals::~CLifeVisuals
CLifeVisuals::~CLifeVisuals() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeVisuals *pToCopy;
	// struct CLifeVisuals *from;
	// struct CLifeVisuals *p;
	// int __in_chrg;
	CAutoPtr_IUserCommand_int_ piCommand;
	piCommand.m_pPointer = static_cast<IUserCommand *>(this);
	((CUserCommandProxy *)_7hamster_g_aSingletons[EObjectType_UserCommandProxy])->UnregisterCommand(piCommand);
	((IRenderer *)_7hamster_g_aSingletons[4])->DeleteViewport(m_piViewport);
}

// 0x18d890 CLifeVisuals::Initialise
struct CLifeVisuals *CLifeVisuals::Initialise(EPlayer ePlayer, bool bSuspendViewports) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeVisuals *pToCopy;
	// struct CLifeVisuals *from;
	// struct CLifeVisuals *p;
	// struct IDrawToViewport *from;
	m_ePlayer = ePlayer;
	m_bInMenu = false;
	m_nDrawCount = 0;
	IRenderer *renderer = (IRenderer *)_7hamster_g_aSingletons[4];
	renderer->SetRendererMode((ERendererMode)4);
	CAutoPtr_IDrawToViewport_int_ piDraw;
	piDraw.m_pPointer = static_cast<IDrawToViewport *>(this);
	m_piViewport = renderer->CreateViewport(piDraw);
	CPS2Viewport *viewport = (CPS2Viewport *)m_piViewport.m_pPointer;
	long aspect = ((CSystemConfig *)_7hamster_g_aSingletons[ESingletonType_SystemConfig])->GetDisplayAspect();
	float fHeight = 0.75f;
	if (aspect == 2) fHeight = 1.0f;
	viewport->SetViewportSize(1.0f, fHeight);
	viewport = (CPS2Viewport *)m_piViewport.m_pPointer;
	aspect = ((CSystemConfig *)_7hamster_g_aSingletons[ESingletonType_SystemConfig])->GetDisplayAspect();
	float fY = 0.125f;
	if (aspect == 2) fY = 0.0f;
	viewport->SetViewportPosition(0.0f, fY);
	CAutoPtr_IUserCommand_int_ piCommand;
	piCommand.m_pPointer = static_cast<IUserCommand *>(this);
	((CUserCommandProxy *)_7hamster_g_aSingletons[EObjectType_UserCommandProxy])->RegisterCommand(piCommand);
	Enable(!bSuspendViewports);
	IRenderer *r2 = (IRenderer *)_7hamster_g_aSingletons[4];
	r2->SetMoodPrivate(ERendererMood_ZoomSpeedAmount, &gs_LevelList.m_globalSettings.zoom.amount);
	r2->SetMoodPrivate(ERendererMood_ZoomColour, &gs_LevelList.m_globalSettings.zoom.colour);
	r2->SetMoodPrivate(ERendererMood_ZoomAmountOverride, &gs_LevelList.m_globalSettings.zoom.override);
	r2->SetMoodPrivate(ERendererMood_ZoomRadius, &gs_LevelList.m_globalSettings.zoom.radius);
	r2->SetMoodPrivate(ERendererMood_ZoomShape, &gs_LevelList.m_globalSettings.zoom.shape);
	r2->SetMoodPrivate(ERendererMood_ZoomSpeedThreshold, &gs_LevelList.m_globalSettings.zoom.threshold);
	m_piDriver = nullptr;
	Step();
	return this;
}

// 0x18dab0 CLifeVisuals::ProcessCommand
void CLifeVisuals::ProcessCommand(char *szCommand, char *szParameters) {
  CPS2Viewport *pCVar1;
  long lVar2;
  CAutoPtr_IDrawToViewport_int_ piDrawToViewport;
  float fVar3;
  
  lVar2 = strcmp(szCommand,(char *)"suspendvisuals");
  if (lVar2 == 0) {
    lVar2 = strcmp(szParameters,(char *)"false");
    piDrawToViewport.m_pPointer = nullptr;
    if (lVar2 != 0) {
      piDrawToViewport.m_pPointer = (IDrawToViewport *)this;
    }
    ((CPS2Viewport *)((this->m_piViewport).m_pPointer))->SetDrawInterface(piDrawToViewport);
    ((CLifeSystemCommentLog *)(_7hamster_g_aSingletons[ESingletonType_LifeCommentLog]))->Enable(lVar2 != 0);
  }
  else {
    lVar2 = strcmp(szCommand,(char *)"ingamemenu_enter");
    if (lVar2 == 0) {
      ((CPS2Viewport *)((this->m_piViewport).m_pPointer))->SetMotionBlur(0.0f);
      this->m_bInMenu = true;
    }
    else {
      lVar2 = strcmp(szCommand,(char *)"ingamemenu_leave");
      if (lVar2 == 0) {
        this->m_bInMenu = false;
      }
      else {
        lVar2 = strcasecmp(szCommand,(char *)"update_viewports");
        if (lVar2 == 0) {
          pCVar1 = (this->m_piViewport).m_pPointer;
          lVar2 = ((CSystemConfig *)(_7hamster_g_aSingletons[ESingletonType_SystemConfig]))->GetDisplayAspect();
          fVar3 = 0.125f;
          if (lVar2 == 2) {
            fVar3 = 0.0f;
          }
          pCVar1->SetViewportPosition(0.0f, fVar3);
          pCVar1 = (this->m_piViewport).m_pPointer;
          lVar2 = ((CSystemConfig *)(_7hamster_g_aSingletons[ESingletonType_SystemConfig]))->GetDisplayAspect();
          fVar3 = 0.75f;
          if (lVar2 == 2) {
            fVar3 = 1.0f;
          }
          pCVar1->SetViewportSize(1.0f, fVar3);
        }
      }
    }
  }
  return;
}

// 0x18dc60 CLifeVisuals::Step
void CLifeVisuals::Step() {
  visuals_step__StepSound();
  visuals_step__StepOverlays(this->m_ePlayer);
  return;
}

// 0x18dc90 CLifeVisuals::Enable
void CLifeVisuals::Enable(bool bEnable) {
  CAutoPtr_IDrawToViewport_int_ piDrawToViewport;
  
  piDrawToViewport.m_pPointer = nullptr;
  if (bEnable) {
    piDrawToViewport.m_pPointer = (IDrawToViewport *)this;
  }
  ((CPS2Viewport *)((this->m_piViewport).m_pPointer))->SetDrawInterface(piDrawToViewport);
  ((CLifeSystemCommentLog *)(_7hamster_g_aSingletons[ESingletonType_LifeCommentLog]))->Enable(bEnable);
  return;
}

// 0x18dcd8 CLifeVisuals::Draw
void CLifeVisuals::Draw(struct CAutoPtr_IViewport_int_ piViewport) {
  unsigned int uVar1;
  
  if ((this->m_nDrawCount != 4) && (uVar1 = this->m_nDrawCount + 1, this->m_nDrawCount = uVar1, uVar1 == 4)) {
    ((IRenderer *)(_7hamster_g_aSingletons[4]))->SetRendererMode((ERendererMode)(0));
  }
  visuals_draw__DrawMission(piViewport.m_pPointer,false,this->m_bInMenu,false);
  return;
}

// 0x18dd50 CLifeVisuals::Notify
void CLifeVisuals::Notify(ENotification unused0, EDetails unused1, struct CAutoPtr_ICharacter_int_ unused2, EVehicleDoor unused3) {
  return;
}

