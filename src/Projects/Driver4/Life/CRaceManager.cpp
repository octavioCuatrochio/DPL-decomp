// STATUS: PARTIAL tester? 0x182ed8 GetRaceProgress and 0x1830e8 IsInCheckpoint: 2 of ~220 trials each "PS2 returns normally, port crash 11" (suspected wild interface pointer from random input dereferenced natively, same as AreaWatchNode); asm followed line by line. Others PASS.
// bucket: vecmath   PS2 file: Projects/Driver4/Life/CRaceManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/CRaceManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"


// Distance of piActor from a zone checkpoint: zone QueryInterface(Zone), actor QueryInterface(GetPosition),
// actor GetPosition(), zone GetDistanceFrom(pos). (asm order; the actor's result is the IQueryActorInterface
// subobject of QueryGameInterface<IGetPosition>.)
static float race_zone_distance(ILifeActor *actor, ILifeActor *checkpoint) {
	IQueryActorInterface *pZone = checkpoint->QueryInterface(EActorInterface_Zone).m_pPointer;
	IQueryActorInterface *pActor = actor->QueryInterface(EActorInterface_GetPosition).m_pPointer;
	QueryGameInterface_IGetPosition_ *pGetPos = (pActor == nullptr) ? nullptr : static_cast<QueryGameInterface_IGetPosition_ *>(pActor);
	MAv4 pos = pGetPos->GetPosition();
	return static_cast<IZone *>(pZone)->GetDistanceFrom(pos);
}

// 0x1827d0 CRaceManager::CRaceManager
CRaceManager::CRaceManager() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
  bool bVar1;
  size_t sVar2;
  int iVar3;
  
  (this->m_vecOpponentRacers).m_size = 0;
  (this->m_structMainRacer).structBasicRacer.uiCurrentRaceLap = 1;
  (this->m_vecCheckpointActors).m_size = 0;
  this->m_bRaceStarted = false;
  this->m_uiNumOfLaps = 0;
  this->m_uiNumOfCheckpoints = 0;
  (this->m_structMainRacer).structBasicRacer.piActor.m_pPointer = nullptr;
  (this->m_structMainRacer).structBasicRacer.fRaceProgress = 0.0f;
  (this->m_structMainRacer).structBasicRacer.uiCurrentCheckpoint = 0;
  (this->m_structMainRacer).uiCurrentRacePosition = 0;
  (this->m_structMainRacer).fCurrentLapTime = 0.0f;
  (this->m_structMainRacer).fCurrentBestLapTime = 0.0f;
  (this->m_structMainRacer).fCurrentPreviousLapTime = 0.0f;
  (this->m_structMainRacer).bFinished = false;
  sVar2 = (this->m_vecOpponentRacers).m_size;
  if (sVar2 == 0) {
    (this->m_vecOpponentRacers).m_size = 0;
  }
  else {
    iVar3 = sVar2 - 2;
    do {
      bVar1 = iVar3 != -1;
      iVar3 = iVar3 + -1;
    } while (bVar1);
    (this->m_vecOpponentRacers).m_size = 0;
  }
  sVar2 = (this->m_vecCheckpointActors).m_size;
  if (sVar2 == 0) {
    (this->m_vecCheckpointActors).m_size = 0;
  }
  else {
    iVar3 = sVar2 - 2;
    do {
      bVar1 = iVar3 != -1;
      iVar3 = iVar3 + -1;
    } while (bVar1);
    (this->m_vecCheckpointActors).m_size = 0;
  }
}

// 0x1828a8 CRaceManager::CRaceManager
CRaceManager::CRaceManager(struct CAutoPtr_ILifeActor_int_ piActor, struct fixed_vector_hamster__CAutoPtr_ILifeActor_int__5_ri__fuz_container_failure_policy_ vecOpponentsActors, struct fixed_vector_hamster__CAutoPtr_ILifeActor_int__31_ri__fuz_container_failure_policy_ vecCheckpointActors, uint16_t uiNumOfLaps, uint16_t uiNumOfCheckpoints) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ *iterNumOfCheckpoints;
	// size_t index;
	// struct CAutoPtr_ILifeActor_int_ &val;
	// struct CAutoPtr_ILifeActor_int_ &from;
	// struct CAutoPtr_ILifeActor_int_ *iterOpponents;
	// struct SBasicRacer structOpponentRacer;
	// size_t size;
	this->m_uiNumOfLaps = uiNumOfLaps;
	this->m_uiNumOfCheckpoints = uiNumOfCheckpoints;
	m_vecOpponentRacers.m_size = 0;
	m_vecCheckpointActors.m_size = 0;
	m_bRaceStarted = false;
	// copy the checkpoint actors (inlined fixed_vector push_back loop; re-reads the source size each pass)
	if (&vecCheckpointActors.m_array[0] != &vecCheckpointActors.m_array[(uint32_t)vecCheckpointActors.m_size]) {
		CAutoPtr_ILifeActor_int_ *it = &vecCheckpointActors.m_array[0];
		do {
			m_vecCheckpointActors.m_array[(uint32_t)m_vecCheckpointActors.m_size] = *it;
			m_vecCheckpointActors.m_size = m_vecCheckpointActors.m_size + 1;
			it++;
		} while (it != &vecCheckpointActors.m_array[(uint32_t)vecCheckpointActors.m_size]);
	}
	m_structMainRacer.structBasicRacer.piActor.m_pPointer = piActor.m_pPointer;
	m_structMainRacer.structBasicRacer.uiCurrentRaceLap = 1;
	m_structMainRacer.structBasicRacer.fRaceProgress = 0.0f;
	m_structMainRacer.structBasicRacer.uiCurrentCheckpoint = 0;
	m_structMainRacer.uiCurrentRacePosition = 0;
	m_structMainRacer.fCurrentLapTime = 0.0f;
	m_structMainRacer.fCurrentBestLapTime = 0.0f;
	m_structMainRacer.fCurrentPreviousLapTime = 0.0f;
	m_structMainRacer.bFinished = false;
	if (&vecOpponentsActors.m_array[0] != &vecOpponentsActors.m_array[(uint32_t)vecOpponentsActors.m_size]) {
		CAutoPtr_ILifeActor_int_ *it = &vecOpponentsActors.m_array[0];
		do {
			SBasicRacer structOpponentRacer;
			structOpponentRacer.piActor.m_pPointer = it->m_pPointer;
			structOpponentRacer.fRaceProgress = 0.0f;
			structOpponentRacer.uiCurrentRaceLap = 1;
			structOpponentRacer.uiCurrentCheckpoint = 0;
			m_vecOpponentRacers.m_array[(uint32_t)m_vecOpponentRacers.m_size] = structOpponentRacer;
			m_vecOpponentRacers.m_size = m_vecOpponentRacers.m_size + 1;
			it++;
		} while (it != &vecOpponentsActors.m_array[(uint32_t)vecOpponentsActors.m_size]);
	}
	// PS2: the by-value vector parameters' destructors (empty loops)
}

// 0x182a40 CRaceManager::~CRaceManager
CRaceManager::~CRaceManager() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
  bool bVar1;
  size_t sVar2;
  void *this_00;
  int iVar3;
  
  this_00 = _7hamster_g_aSingletons[ESingletonType_CountdownClock];
  if (this->m_bRaceStarted != false) {
    ((CCountdownClock *)(_7hamster_g_aSingletons[ESingletonType_CountdownClock]))->CountUp(false);
    ((CCountdownClock *)(this_00))->SetTime(0.0f);
    ((CCountdownClock *)(this_00))->Enable(false);
  }
  sVar2 = (this->m_vecCheckpointActors).m_size;
  if (sVar2 != 0) {
    iVar3 = sVar2 - 2;
    do {
      bVar1 = iVar3 != -1;
      iVar3 = iVar3 + -1;
    } while (bVar1);
  }
  sVar2 = (this->m_vecOpponentRacers).m_size;
  if (sVar2 != 0) {
    for (iVar3 = sVar2 - 2; iVar3 != -1; iVar3 = iVar3 + -1) {
    }
  }
  return;
}

// 0x182b38 CRaceManager::StartRace
bool CRaceManager::StartRace() {
  void *this_00;
  bool isEnabled;
  
  this_00 = _7hamster_g_aSingletons[ESingletonType_CountdownClock];
  isEnabled = ((CCountdownClock *)(_7hamster_g_aSingletons[ESingletonType_CountdownClock]))->IsEnabled();
  if (isEnabled) {
    this->m_bRaceStarted = false;
  }
  else {
    if ((this->m_structMainRacer).structBasicRacer.piActor.m_pPointer != nullptr) {
      ((CCountdownClock *)(this_00))->Enable(true);
      ((CCountdownClock *)(this_00))->SetTime(0.0f);
      ((CCountdownClock *)(this_00))->CountUp(true);
      ((CCountdownClock *)(this_00))->Pause(false);
      this->m_bRaceStarted = true;
      this->Update();
      return true;
    }
    this->m_bRaceStarted = false;
  }
  return false;
}

// 0x182bd0 CRaceManager::StopRace
void CRaceManager::StopRace() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SBasicRacer *iterOpponents;
	// size_t index;
	bool started = this->IsRaceStarted();
	CCountdownClock *clock = (CCountdownClock *)_7hamster_g_aSingletons[ESingletonType_CountdownClock];
	if (started) {
		clock->Pause(true);
		clock->CountUp(false);
		clock->SetTime(0.0f);
		clock->Enable(false);
		m_structMainRacer.structBasicRacer.fRaceProgress = 0.0f;
		m_structMainRacer.structBasicRacer.uiCurrentRaceLap = 1;
		m_bRaceStarted = false;
		m_structMainRacer.structBasicRacer.uiCurrentCheckpoint = 0;
		m_structMainRacer.uiCurrentRacePosition = 0;
		m_structMainRacer.bFinished = false;
		for (SBasicRacer *iterOpponents = &m_vecOpponentRacers.m_array[0]; iterOpponents != &m_vecOpponentRacers.m_array[(uint32_t)m_vecOpponentRacers.m_size]; iterOpponents++) {
			iterOpponents->fRaceProgress = 0.0f;
			iterOpponents->uiCurrentRaceLap = 1;
			iterOpponents->uiCurrentCheckpoint = 0;
		}
	}
}

// 0x182cb8 CRaceManager::Update
void CRaceManager::Update() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SBasicRacer *iterOpponents;
	// size_t index;
	bool started = this->IsRaceStarted();
	CCountdownClock *clock = (CCountdownClock *)_7hamster_g_aSingletons[ESingletonType_CountdownClock];
	if (!started) return;
	m_structMainRacer.fCurrentLapTime = clock->GetTime();
	if (this->IsInCheckpoint(m_structMainRacer.structBasicRacer.piActor, m_vecCheckpointActors.m_array[m_structMainRacer.structBasicRacer.uiCurrentCheckpoint])) {
		uint16_t cp = m_structMainRacer.structBasicRacer.uiCurrentCheckpoint;
		if (cp < m_uiNumOfCheckpoints) {
			m_structMainRacer.structBasicRacer.uiCurrentCheckpoint = cp + 1;
		} else {
			float best = m_structMainRacer.fCurrentBestLapTime;
			m_structMainRacer.structBasicRacer.uiCurrentCheckpoint = 0;
			m_structMainRacer.structBasicRacer.uiCurrentRaceLap = m_structMainRacer.structBasicRacer.uiCurrentRaceLap + 1;
			float lapTime = m_structMainRacer.fCurrentLapTime;
			if (best == 0.0f || lapTime < best) {
				m_structMainRacer.fCurrentBestLapTime = m_structMainRacer.fCurrentLapTime;
			}
			m_structMainRacer.fCurrentLapTime = 0.0f;
			m_structMainRacer.fCurrentPreviousLapTime = lapTime;
			clock->SetTime(m_structMainRacer.fCurrentLapTime);
			if (m_uiNumOfLaps < m_structMainRacer.structBasicRacer.uiCurrentRaceLap) {
				m_structMainRacer.bFinished = true;
			}
		}
	}
	m_structMainRacer.structBasicRacer.fRaceProgress = this->GetRaceProgress(m_structMainRacer.structBasicRacer);
	m_structMainRacer.uiCurrentRacePosition = 1;
	if (&m_vecOpponentRacers.m_array[0] != &m_vecOpponentRacers.m_array[(uint32_t)m_vecOpponentRacers.m_size]) {
		SBasicRacer *iterOpponents = &m_vecOpponentRacers.m_array[0];
		do {
			if (this->IsInCheckpoint(iterOpponents->piActor, m_vecCheckpointActors.m_array[iterOpponents->uiCurrentCheckpoint])) {
				uint16_t cp = iterOpponents->uiCurrentCheckpoint;
				if (cp < m_uiNumOfCheckpoints) {
					iterOpponents->uiCurrentCheckpoint = cp + 1;
				} else {
					uint16_t lap = iterOpponents->uiCurrentRaceLap;
					iterOpponents->uiCurrentCheckpoint = 0;
					iterOpponents->uiCurrentRaceLap = lap + 1;
				}
			}
			iterOpponents->fRaceProgress = this->GetRaceProgress(*iterOpponents);
			if (m_structMainRacer.structBasicRacer.fRaceProgress < iterOpponents->fRaceProgress) {
				m_structMainRacer.uiCurrentRacePosition = m_structMainRacer.uiCurrentRacePosition + 1;
			}
			iterOpponents++;
		} while (iterOpponents != &m_vecOpponentRacers.m_array[(uint32_t)m_vecOpponentRacers.m_size]);
	}
}

// 0x182ed8 CRaceManager::GetRaceProgress
MAreal CRaceManager::GetRaceProgress(struct SBasicRacer structRacer) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal fRaceProgress;
	// struct CAutoPtr_ILifeActor_int_ piCheckpoint;
	// struct CAutoPtr_const_QueryGameInterface_IGetPosition__int_ piGetPosition;
	// struct MAv4 pos;
	// MAreal fMetersToCheckpoint;
	// struct QueryGameInterface_IGetPosition_ *result;
	// size_t index;
	ILifeActor *piActor = structRacer.piActor.m_pPointer;
	uint32_t cur = structRacer.uiCurrentCheckpoint;
	ILifeActor *cp = m_vecCheckpointActors.m_array[cur].m_pPointer;
	float fRaceProgress = (float)(int)(((uint32_t)m_uiNumOfCheckpoints + 1) * ((uint32_t)structRacer.uiCurrentRaceLap - 1) + cur);
	float fMetersToCheckpoint = race_zone_distance(piActor, cp);
	if (fMetersToCheckpoint <= 1.0f) {
		fRaceProgress = fRaceProgress + 1.0f;
		ILifeActor *next;
		if (structRacer.uiCurrentCheckpoint < m_uiNumOfCheckpoints) {
			next = m_vecCheckpointActors.m_array[structRacer.uiCurrentCheckpoint + 1].m_pPointer;
		} else {
			next = m_vecCheckpointActors.m_array[0].m_pPointer;
		}
		fMetersToCheckpoint = race_zone_distance(piActor, next);
	}
	if (1.0f < fMetersToCheckpoint) {
		return fRaceProgress + 1.0f / fMetersToCheckpoint;
	}
	return fRaceProgress + 1.0f;
}

// 0x1830e8 CRaceManager::IsInCheckpoint
bool CRaceManager::IsInCheckpoint(struct CAutoPtr_ILifeActor_int_ piActor, struct CAutoPtr_ILifeActor_int_ piCheckpoint) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_QueryGameInterface_IGetPosition__int_ piGetPosition;
	// struct MAv4 pos;
	// struct QueryGameInterface_IGetPosition_ *result;
	float dist = race_zone_distance(piActor.m_pPointer, piCheckpoint.m_pPointer);
	return dist <= 0.0f;
}

// 0x1831a0 CRaceManager::IsRaceStarted
bool CRaceManager::IsRaceStarted() {
  return this->m_bRaceStarted;
}

// 0x1831a8 CRaceManager::IsMainRacerFinished
bool CRaceManager::IsMainRacerFinished() {
  return (this->m_structMainRacer).bFinished;
}

// 0x1831b0 CRaceManager::GetCurrentRacePosition
uint16_t CRaceManager::GetCurrentRacePosition() {
  return (this->m_structMainRacer).uiCurrentRacePosition;
}

// 0x1831b8 CRaceManager::GetCurrentRaceLap
uint16_t CRaceManager::GetCurrentRaceLap() {
  return (this->m_structMainRacer).structBasicRacer.uiCurrentRaceLap;
}

// 0x1831c0 CRaceManager::GetCurrentLapTime
MAreal CRaceManager::GetCurrentLapTime() {
  return (this->m_structMainRacer).fCurrentLapTime;
}

// 0x1831c8 CRaceManager::GetCurrentBestLapTime
MAreal CRaceManager::GetCurrentBestLapTime() {
  return (this->m_structMainRacer).fCurrentBestLapTime;
}

// 0x1831d0 CRaceManager::SetCurrentBestLapTime
void CRaceManager::SetCurrentBestLapTime(MAreal fNewBestTime) {
  (this->m_structMainRacer).fCurrentBestLapTime = fNewBestTime;
  return;
}

// 0x1831d8 CRaceManager::GetCurrentPreviousLapTime
MAreal CRaceManager::GetCurrentPreviousLapTime() {
  return (this->m_structMainRacer).fCurrentPreviousLapTime;
}

