// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/Environment/CopControl/LifeNode_CopControl.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Environment/CopControl/LifeNode_CopControl.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c8cc8 CLifeNode_CopControl::OnEnable
void CLifeNode_CopControl::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 numChasePursuers;
	// uint32 chasePursuerIndex;
	// struct CAutoPtr_AIChasePursuerClass_int_ chasePursuer;
	ICopCarAIManager *copCarAIManager = (ICopCarAIManager *)_7hamster_g_aSingletons[0x2a];
	AIFelonySystemFelonyManagerClass *felonyManager = (AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b];
	if ((uint32_t)(this->m_activity - 2) < 2) {
		uint32 chasePursuerIndex = 0;
		uint32 numChasePursuers = copCarAIManager->GetNumChasePursuers((AIFelonySystemChaseCarTypeEnum)0);
		if (numChasePursuers != 0) {
			while (true) {
				struct CAutoPtr_AIChasePursuerClass_int_ chasePursuer = copCarAIManager->GetChasePursuerPtr(chasePursuerIndex, (AIFelonySystemChaseCarTypeEnum)0);
				if (this->m_activity == 3) {
					copCarAIManager->StartChaseAI(chasePursuer, (AIFelonySystemChaseCarTypeEnum)0);
				} else {
					copCarAIManager->StopChaseAI(chasePursuer, (AIFelonySystemChaseCarTypeEnum)0);
				}
				chasePursuerIndex = chasePursuerIndex + 1;
				if (numChasePursuers <= chasePursuerIndex) break;
			}
		}
	} else if (this->m_activity != 1) {
		wireToFire = eWire_Success;
		enabled = false;
		return;
	} else {
		felonyManager->SetChaseCarMaxChasers((uint8)this->m_maxChasers, (AIFelonySystemPatrolCarTypeEnum)0);
		felonyManager->SetChaseCarArmourLevel(this->m_fImpactSoftness, (AIFelonySystemPatrolCarTypeEnum)0);
	}
	wireToFire = eWire_Success;
	enabled = false;
}

// 0x1c8f78 CLifeNode_CopControl::OnInitialise
void CLifeNode_CopControl::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetEnum((char *)"Max Chasers", *(((int *)&this->m_maxChasers)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetScalar((char *)"Impact Softness", *(((float *)&this->m_fImpactSoftness)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetEnum((char *)"Activity", *(((int *)&this->m_activity)));
  if (this->m_maxChasers == -3) {
    (*(uint32_t *)&this->m_maxChasers) = 3;
  }
  return;
}

// 0x1c8ff8 CLifeNode_CopControl::OnDisable
void CLifeNode_CopControl::OnDisable() {
  return;
}

// 0x1c9000 CLifeNode_CopControl::OnUpdate
int CLifeNode_CopControl::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  return 0x78;
}

