// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/Environment/CopDifficultyControl/LifeNode_CopDifficultyControl.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Environment/CopDifficultyControl/LifeNode_CopDifficultyControl.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1cb690 CLifeNode_CopDifficultyControl::OnEnable
void CLifeNode_CopDifficultyControl::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
  int difficulty;
  uint32_t uVar2;
  
  difficulty = this->m_difficulty;
  if (difficulty == 2) {
    uVar2 = 1;
LAB_001cb6fc:
    (*(uint32_t *)&((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->m_current.sGameSettings.uGameDifficulty) = uVar2;
  }
  else if (difficulty < 3) {
    if (difficulty != 1) {
      wireToFire = eWire_Success;
      goto LAB_001cb708;
    }
    (*(uint32_t *)&((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->m_current.sGameSettings.uGameDifficulty) = 0;
  }
  else {
    uVar2 = 3;
    if (difficulty != 3) {
      if (difficulty != 4) {
        wireToFire = eWire_Success;
        goto LAB_001cb708;
      }
      goto LAB_001cb6fc;
    }
    (*(uint32_t *)&((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->m_current.sGameSettings.uGameDifficulty) = 2;
  }
  wireToFire = eWire_Success;
LAB_001cb708:
  enabled = false;
  return;
}

// 0x1cb750 CLifeNode_CopDifficultyControl::OnInitialise
void CLifeNode_CopDifficultyControl::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
  (*(uint32_t *)&this->m_difficulty) = 0;
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetEnum((char *)"Difficulty Level", *(((int *)&this->m_difficulty)));
  return;
}

// 0x1cb780 CLifeNode_CopDifficultyControl::OnDisable
void CLifeNode_CopDifficultyControl::OnDisable() {
  return;
}

// 0x1cb788 CLifeNode_CopDifficultyControl::OnUpdate
int CLifeNode_CopDifficultyControl::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  return 0x78;
}

