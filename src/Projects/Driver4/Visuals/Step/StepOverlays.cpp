// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Visuals/Step/StepOverlays.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Visuals/Step/StepOverlays.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2a44d8 visuals_step::StepOverlays
void visuals_step__StepOverlays(EPlayer ePlayer) {
	// locals in the PS2 build (incl. inlined callees):
	// struct COverheadMap *p;
	// struct COverheadMap *from;
  CAutoPtr_IOverheadMap_int_ piMap;
  void *this_;
  CLifeProgression *this_00;
  
  this_ = _7hamster_g_aSingletons[0x80];
  piMap.m_pPointer = (*(COverheadMap **)&((CGameOverlayManager *)(_7hamster_g_aSingletons[0x80]))->m_piOHMap.m_pPointer);
  if (piMap.m_pPointer != (COverheadMap *)0x0) {
    ((COverheadMap *)(piMap.m_pPointer))->COverheadMap::ResetItems();
    ((CTargetManager *)(_7hamster_g_aSingletons[0xb2]))->CTargetManager::AddTargetsToOverheadMap(piMap);
    ((AIFelonySystemFelonyManagerClass *)(_7hamster_g_aSingletons[0x2b]))->AddPatrolCharactersToMinimap();
    CLifeProgression &__rv731bbf = (GetLifeProgression());
    this_00 = &__rv731bbf;
    ((CLifeProgression *)(this_00))->CLifeProgression::SetupOverheadMapInfo();
  }
  ((CGameOverlayManager *)(this_))->CGameOverlayManager::Step();
  return;
}

