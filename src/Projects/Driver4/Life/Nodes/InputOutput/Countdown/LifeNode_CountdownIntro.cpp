// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/InputOutput/Countdown/LifeNode_CountdownIntro.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/InputOutput/Countdown/LifeNode_CountdownIntro.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c0e70 CLifeNode_CountdownIntro::~CLifeNode_CountdownIntro
CLifeNode_CountdownIntro::~CLifeNode_CountdownIntro() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeNode_CountdownIntro *pToCopy;
	// struct CLifeNode_CountdownIntro *from;
	// struct CLifeNode_CountdownIntro *p;
	// struct ILifeEntity *from;
  ILifePlayer *pIVar1;
  bool bVar3;

  bVar3 = ((BaseLifeNode *)((BaseLifeNode *)this))->BaseLifeNode::IsEnabled();
  if (bVar3) {
    ((CLifeEntityManager *)(_7hamster_g_aSingletons[0xa6]))->CLifeEntityManager::UnregisterRender(CAutoPtr_ILifeEntity_int_{(decltype(CAutoPtr_ILifeEntity_int_::m_pPointer))(this)});
    ((CGameOverlay *)((*(CGameOverlay **)&((CGameOverlayManager *)(_7hamster_g_aSingletons[0x80]))->m_piGameOverlay.m_pPointer)))->CGameOverlay::SetRaceLampState(-1)
    ;
    ((COneTimeSound *)(&this->m_cSoundChannel))->COneTimeSound::Stop();
    pIVar1 = (this->m_piPlayer).m_pPointer;
    (pIVar1)->Enable();
  }

  return;
}

// 0x1c0f18 CLifeNode_CountdownIntro::OnDisable
void CLifeNode_CountdownIntro::OnDisable() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeNode_CountdownIntro *pToCopy;
	// struct CLifeNode_CountdownIntro *from;
	// struct CLifeNode_CountdownIntro *p;
	// struct ILifeEntity *from;
  ILifePlayer *pIVar1;
  bool bVar3;
  
  ((CLifeEntityManager *)(_7hamster_g_aSingletons[0xa6]))->CLifeEntityManager::UnregisterRender(CAutoPtr_ILifeEntity_int_{(decltype(CAutoPtr_ILifeEntity_int_::m_pPointer))(this)})
  ;
  bVar3 = (this)->IsEnabled();
  if (bVar3) {
    ((CLifeEntityManager *)(_7hamster_g_aSingletons[0xa6]))->CLifeEntityManager::UnregisterRender(CAutoPtr_ILifeEntity_int_{(decltype(CAutoPtr_ILifeEntity_int_::m_pPointer))(this)});
    ((CGameOverlay *)((*(CGameOverlay **)&((CGameOverlayManager *)(_7hamster_g_aSingletons[0x80]))->m_piGameOverlay.m_pPointer)))->CGameOverlay::SetRaceLampState(-1)
    ;
    ((COneTimeSound *)(&this->m_cSoundChannel))->COneTimeSound::Stop();
    pIVar1 = (this->m_piPlayer).m_pPointer;
    (pIVar1)->Enable();
  }
  return;
}

// 0x1c0fb0 CLifeNode_CountdownIntro::OnUpdate
int CLifeNode_CountdownIntro::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeNode_CountdownIntro *pToCopy;
	// struct CLifeNode_CountdownIntro *from;
	// struct CLifeNode_CountdownIntro *p;
	// struct ILifeEntity *from;
	auto *enabled__p = &enabled;
	auto *wireToFire__p = &wireToFire;
  CGameOverlay *this_00;
  int iVar2;
  ILifePlayer *pIVar3;
  COneTimeSound *this_01;
  
  this_00 = (*(CGameOverlay **)&((CGameOverlayManager *)(_7hamster_g_aSingletons[0x80]))->m_piGameOverlay.m_pPointer);
  switch(this->m_iUpdateCount) {
  case 0:
    pIVar3 = (this->m_piPlayer).m_pPointer;
    (pIVar3)->Disable();
    if (this_00 != (CGameOverlay *)0x0) {
      ((CGameOverlay *)(this_00))->CGameOverlay::SetRaceLampState(3);
    }
    if ((this->m_eEra != Then) && (this->m_eEra != Now)) {
      iVar2 = this->m_iUpdateCount;
      goto LAB_001c11ac;
    }
    goto LAB_001c10c0;
  case 1:
    if (this_00 != (CGameOverlay *)0x0) {
      iVar2 = 2;
LAB_001c108c:
      ((CGameOverlay *)(this_00))->CGameOverlay::SetRaceLampState(iVar2);
    }
    goto LAB_001c1094;
  case 2:
    if (this_00 != (CGameOverlay *)0x0) {
      iVar2 = 1;
      goto LAB_001c108c;
    }
LAB_001c1094:
    ((COneTimeSound *)(&this->m_cSoundChannel))->COneTimeSound::Stop();
    if ((this->m_eEra == Then) || (this->m_eEra == Now)) {
LAB_001c10c0:
      ((COneTimeSound *)(&this->m_cSoundChannel))->COneTimeSound::Trigger(6, 0, 1.0f, 1.0f);
      iVar2 = this->m_iUpdateCount;
    }
    else {
      iVar2 = this->m_iUpdateCount;
    }
    goto LAB_001c11ac;
  case 3:
    if (this_00 != (CGameOverlay *)0x0) {
      ((CGameOverlay *)(this_00))->CGameOverlay::SetRaceLampState(0);
    }
    this_01 = &this->m_cSoundChannel;
    ((COneTimeSound *)(this_01))->COneTimeSound::Stop();
    if (this->m_eEra == Then) {
      ((COneTimeSound *)(this_01))->COneTimeSound::Trigger(6, 1, 1.0f, 1.0f);
      pIVar3 = (this->m_piPlayer).m_pPointer;
    }
    else if (this->m_eEra == Now) {
      ((COneTimeSound *)(this_01))->COneTimeSound::Trigger(6, 1, 1.0f, 1.0f);
      pIVar3 = (this->m_piPlayer).m_pPointer;
    }
    else {
      pIVar3 = (this->m_piPlayer).m_pPointer;
    }
    (pIVar3)->Enable();
    *wireToFire__p = eWire_Success;
    break;
  case 4:
    if (this_00 != (CGameOverlay *)0x0) {
      ((CGameOverlay *)(this_00))->CGameOverlay::SetRaceLampState(-1);
    }
    ((CLifeEntityManager *)(_7hamster_g_aSingletons[0xa6]))->CLifeEntityManager::UnregisterRender(CAutoPtr_ILifeEntity_int_{(decltype(CAutoPtr_ILifeEntity_int_::m_pPointer))(this)});
    ((COneTimeSound *)(&this->m_cSoundChannel))->COneTimeSound::Stop();
    *enabled__p = false;
    break;
  default:
    ((CLifeEntityManager *)(_7hamster_g_aSingletons[0xa6]))->CLifeEntityManager::UnregisterRender(CAutoPtr_ILifeEntity_int_{(decltype(CAutoPtr_ILifeEntity_int_::m_pPointer))(this)});
    *enabled__p = false;
  }
  iVar2 = this->m_iUpdateCount;
LAB_001c11ac:
  this->m_iUpdateCount = iVar2 + 1;
  return 0x78;
}

// 0x1c1218 CLifeNode_CountdownIntro::OnInitialise
void CLifeNode_CountdownIntro::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
  ILifePlayer *player;
  EType__10_7258 era;
  
  player = (ILifePlayer *)((CLifeSystem *)(_7hamster_g_aSingletons[ESingletonType_LifeSystem]))->GetPlayer(EPlayer1);
  (this->m_piPlayer).m_pPointer = player;
  era = ((CInitialisationData *)(_7hamster_g_aSingletons[ESingletonType_InitialisationData]))->GetEra();
  this->m_eEra = era;
  return;
}

// 0x1c1278 CLifeNode_CountdownIntro::OnEnable
void CLifeNode_CountdownIntro::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeNode_CountdownIntro *pToCopy;
	// struct CLifeNode_CountdownIntro *from;
	// struct CLifeNode_CountdownIntro *p;
	// struct ILifeEntity *from;
	auto *enabled__p = &enabled;
	auto *wireToFire__p = &wireToFire;
  bool bVar1;
  
  bVar1 = (this)->IsEnabled();
  if (!bVar1) {
    this->m_iUpdateCount = 0;
    *enabled__p = true;
    if ((*(CGameOverlay **)&((CGameOverlayManager *)(_7hamster_g_aSingletons[0x80]))->m_piGameOverlay.m_pPointer) != (CGameOverlay *)0x0) {
      ((CGameOverlay *)((*(CGameOverlay **)&((CGameOverlayManager *)(_7hamster_g_aSingletons[0x80]))->m_piGameOverlay.m_pPointer)))->CGameOverlay::SetRaceLampState(4);
    }
    ((CLifeEntityManager *)(_7hamster_g_aSingletons[0xa6]))->CLifeEntityManager::RegisterRender(CAutoPtr_ILifeEntity_int_{(decltype(CAutoPtr_ILifeEntity_int_::m_pPointer))(this)})
    ;
  }
  return;
}

// 0x1c12f8 CLifeNode_CountdownIntro::Render
void CLifeNode_CountdownIntro::Render(struct CAutoPtr_IViewport_Draw_int_ viewport) {
  if ((*(CGameOverlay **)&((CGameOverlayManager *)(_7hamster_g_aSingletons[ESingletonType_GameOverlayManager]))->m_piGameOverlay.m_pPointer) != nullptr) {
    ((CGameOverlay *)((*(CGameOverlay **)&((CGameOverlayManager *)(_7hamster_g_aSingletons[ESingletonType_GameOverlayManager]))->m_piGameOverlay.m_pPointer)))->CGameOverlay::DrawRaceLamps(viewport);
  }
  return;
}

