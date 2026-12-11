// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Menu/MenuViewer.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Menu/MenuViewer.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1e7f90 CMenuViewer::CMenuViewer
CMenuViewer::CMenuViewer() {
	// vtable store has no PC equivalent (MenuInputs constructed as a member)
	IRenderer *renderer = (IRenderer *)_7hamster_g_aSingletons[4];
	struct CAutoPtr_IDrawToViewport_int_ drawTo;
	drawTo.m_pPointer = static_cast<IDrawToViewport *>(this);
	this->m_piViewport = renderer->CreateViewport2D(drawTo);
	CPS2Viewport *viewport = (CPS2Viewport *)this->m_piViewport.m_pPointer;
	ISystemConfig *systemConfig = (ISystemConfig *)_7hamster_g_aSingletons[8];
	viewport->SetViewportPosition(0.0f, systemConfig->GetDisplayAspect() == 2 ? 0.0f : 0.125f);
	viewport = (CPS2Viewport *)this->m_piViewport.m_pPointer;
	systemConfig = (ISystemConfig *)_7hamster_g_aSingletons[8];
	viewport->SetViewportSize(1.0f, systemConfig->GetDisplayAspect() == 2 ? 1.0f : 0.75f);
	this->m_piMenuGUI.m_pPointer = nullptr;
	IMouseControl *mouse = (IMouseControl *)_7hamster_g_aSingletons[0x12];
	mouse->RegisterViewport(this->m_piViewport);
}

// 0x1e80b0 CMenuViewer::~CMenuViewer
CMenuViewer::~CMenuViewer() {
	// vtable stores have no PC equivalent; the deleting-destructor "delete this" is C++'s job
	IMouseControl *mouse = (IMouseControl *)_7hamster_g_aSingletons[0x12];
	mouse->UnregisterViewport(this->m_piViewport);
	IRenderer *renderer = (IRenderer *)_7hamster_g_aSingletons[4];
	renderer->DeleteViewport2D(this->m_piViewport);
	this->m_piMenuGUI.m_pPointer = nullptr;
}

// 0x1e8160 CMenuViewer::Step
void CMenuViewer::Step() {
	if (this->m_piMenuGUI.m_pPointer == nullptr) {
		return;
	}
	struct SGetMenuNavigationHelper navHelper = {this->m_inputs};
	navHelper.actionWanted = 0;
	navHelper.index = 0x29a;
	this->m_piMenuGUI.m_pPointer->Step(navHelper);
	CPS2Viewport *viewport = (CPS2Viewport *)this->m_piViewport.m_pPointer;
	ISystemConfig *systemConfig = (ISystemConfig *)_7hamster_g_aSingletons[8];
	viewport->SetViewportPosition(0.0f, systemConfig->GetDisplayAspect() == 2 ? 0.0f : 0.125f);
	viewport = (CPS2Viewport *)this->m_piViewport.m_pPointer;
	systemConfig = (ISystemConfig *)_7hamster_g_aSingletons[8];
	viewport->SetViewportSize(1.0f, systemConfig->GetDisplayAspect() == 2 ? 1.0f : 0.75f);
	for (unsigned int n = 0; n != 9; n++) {
		this->m_inputs.inputs[n].was_pressed_ = this->m_inputs.inputs[n].input_.m_pPointer->IsPressed();
	}
}

// 0x1e82b8 CMenuViewer::SetDataPtr
void CMenuViewer::SetDataPtr(struct CAutoPtr_IMenuGUI_int_ piData) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CMenuViewer *pToCopy;
	// struct CMenuViewer *from;
	// struct CMenuViewer *p;
	// struct IDrawToViewport *from;
  IMenuGUI *pIVar1;
  
  (this->m_piMenuGUI).m_pPointer = piData.m_pPointer;
  if (piData.m_pPointer == (IMenuGUI *)0x0) {
    ((CPS2Viewport *)((this->m_piViewport).m_pPointer))->CPS2Viewport::SetDrawInterface(CAutoPtr_IDrawToViewport_int_{(decltype(CAutoPtr_IDrawToViewport_int_::m_pPointer))(0x0)});
  }
  else {
    ((CPS2Viewport *)((this->m_piViewport).m_pPointer))->CPS2Viewport::SetDrawInterface(CAutoPtr_IDrawToViewport_int_{(decltype(CAutoPtr_IDrawToViewport_int_::m_pPointer))(this)});
    pIVar1 = (this->m_piMenuGUI).m_pPointer;
    ((IMenuGUI *)(pIVar1))->SetDefaults();
  }
  return;
}

// 0x1e8318 CMenuViewer::Draw
void CMenuViewer::Draw(struct CAutoPtr_IViewport_int_ piViewport) {
	// PS2: if there is a menu GUI, it draws its screens to the viewport (virtual, vtable[9])
	IMenuGUI *pIVar1 = (this->m_piMenuGUI).m_pPointer;
	if (pIVar1 != 0) {
		pIVar1->DrawScreens(piViewport);
	}
}

// 0x1e8350 CMenuViewer::StepInputMaps
void CMenuViewer::StepInputMaps() {
  return;
}

