// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Hamster/02.28_d4/Hamster/Framework/PS2/Framework_PS2.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Framework/PS2/Framework_PS2.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3c9850 CFramework_PS2::~CFramework_PS2
CFramework_PS2::~CFramework_PS2() {

  return;
}

// 0x3c9870 CFramework_PS2::SystemProcessing
bool CFramework_PS2::SystemProcessing(bool &unused0, bool &rbQuit) {
	// the PS2 writes the quit flag through the FIRST reference (the dpl.h name says unnamed)
	unused0 = this->m_bForceQuit;
	(void)rbQuit;
	return false;
}

// 0x3c9880 CFramework_PS2::ForceQuit
void CFramework_PS2::ForceQuit() {
  this->m_bForceQuit = true;
  return;
}

