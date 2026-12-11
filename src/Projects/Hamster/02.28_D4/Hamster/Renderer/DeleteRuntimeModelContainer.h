// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_D4/Hamster/Renderer/DeleteRuntimeModelContainer.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/Renderer/DeleteRuntimeModelContainer.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3acf98 CDeleteRuntimeModelContainer::~CDeleteRuntimeModelContainer
CDeleteRuntimeModelContainer::~CDeleteRuntimeModelContainer() {

  return;
}

// 0x3acfc8 CDeleteRuntimeModelContainer::AreYouDoneYet
bool CDeleteRuntimeModelContainer::AreYouDoneYet() {
	// locals in the PS2 build (incl. inlined callees):
	// bool bDone;
	// PS2 asm: ask the container; when done, the renderer (singleton 4) deletes the container and this object is
	// deleted through its (deleting) destructor
	bool bDone = this->m_piContainer.m_pPointer->AreYouDoneYet();
	if (bDone) {
		((IRenderer *)_7hamster_g_aSingletons[4])->DeleteModelContainer(this->m_piContainer);
		delete this;
	}
	return bDone;
}

