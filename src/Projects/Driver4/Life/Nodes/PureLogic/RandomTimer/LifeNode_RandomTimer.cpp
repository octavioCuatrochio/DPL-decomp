// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/PureLogic/RandomTimer/LifeNode_RandomTimer.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/PureLogic/RandomTimer/LifeNode_RandomTimer.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"

// 0x1b2fc8 CLifeNode_RandomTimer::OnEnable
void CLifeNode_RandomTimer::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal offset;
	bool bEnabled = this->IsEnabled();
	HamsterRandomClass *hamsterRandom = (HamsterRandomClass *)_7hamster_g_aSingletons[0xae];
	if (!bEnabled) {
		uint32 random = fuz_inline::hamster_uint32(*hamsterRandom);
		MAreal offset = (this->m_maxInterval - this->m_minInterval) * (float)(random % 100);
		this->m_duration = this->m_minInterval + offset * 0.01f;
		this->m_referenceTime = (float)((CGameTime *)(_7hamster_g_aSingletons[ESingletonType_Time]))->m_nGameFrame * 0.008333334f;
	}
}

// 0x1b3140 CLifeNode_RandomTimer::OnInitialise
void CLifeNode_RandomTimer::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// int flags;
  int flags = 0;
  
  this->m_minInterval = -1.0f;
  this->m_maxInterval = -1.0f;
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetScalar((char *)"Minimum Interval", this->m_minInterval);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetScalar((char *)"Maximum Interval", this->m_maxInterval);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetFlags((char *)"Flags", flags);
  this->m_bSingleShot = (bool)((byte)flags & 1);
  return;
}

// 0x1b31d0 CLifeNode_RandomTimer::OnDisable
void CLifeNode_RandomTimer::OnDisable() {
  return;
}

// 0x1b31d8 CLifeNode_RandomTimer::OnUpdate
int CLifeNode_RandomTimer::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  float fVar1;
  
  fVar1 = (float)((CGameTime *)(_7hamster_g_aSingletons[ESingletonType_Time]))->m_nGameFrame * 0.008333334f;
  if (this->m_duration + this->m_referenceTime < fVar1) {
    if (this->m_bSingleShot == false) {
      this->m_referenceTime = fVar1;
    }
    else {
      enabled = false;
    }
    wireToFire = eWire_Success;
  }
  return 1;
}

