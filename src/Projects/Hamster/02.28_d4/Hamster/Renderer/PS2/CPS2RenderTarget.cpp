// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Hamster/02.28_d4/Hamster/Renderer/PS2/CPS2RenderTarget.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Renderer/PS2/CPS2RenderTarget.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2c6638 CPS2RenderTarget::~CPS2RenderTarget
CPS2RenderTarget::~CPS2RenderTarget() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;

  if (this->actualRenderTarget_m != nullptr) {
    __builtin_delete(this->actualRenderTarget_m);
    this->actualRenderTarget_m = nullptr;
  }

  return;
}

// 0x2c66a0 CPS2RenderTarget::CaptureNextFrame
struct PI_MATERIAL_HANDLE CPS2RenderTarget::CaptureNextFrame() {
  return PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(0xcccccccc)};
}

// 0x2c66b0 CPS2RenderTarget::AreYouDoneYet
bool CPS2RenderTarget::AreYouDoneYet() {
  return true;
}

// 0x2c66b8 CPS2RenderTarget::ReleaseCapture
bool CPS2RenderTarget::ReleaseCapture() {
  return true;
}

