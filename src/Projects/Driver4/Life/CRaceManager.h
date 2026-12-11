// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Life/CRaceManager.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/CRaceManager.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3a6970 CRaceManager::operator=
struct CRaceManager &CRaceManager::operator=(struct CRaceManager &_ctor_arg) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_vector_SBasicRacer_5_ri__fuz_container_failure_policy_ &rhs;
	// size_t size;
	// SRacer copy (PS2 also copies the padding byte at 0x1b)
	SRacer &dst = this->m_structMainRacer;
	SRacer &src = _ctor_arg.m_structMainRacer;
	dst.structBasicRacer.piActor.m_pPointer = src.structBasicRacer.piActor.m_pPointer;
	dst.structBasicRacer.fRaceProgress = src.structBasicRacer.fRaceProgress;
	dst.structBasicRacer.uiCurrentRaceLap = src.structBasicRacer.uiCurrentRaceLap;
	dst.structBasicRacer.uiCurrentCheckpoint = src.structBasicRacer.uiCurrentCheckpoint;
	dst.fCurrentLapTime = src.fCurrentLapTime;
	dst.fCurrentBestLapTime = src.fCurrentBestLapTime;
	dst.fCurrentPreviousLapTime = src.fCurrentPreviousLapTime;
	dst.uiCurrentRacePosition = src.uiCurrentRacePosition;
	dst.bFinished = src.bFinished;

	// fixed_vector<SBasicRacer,5>::operator= (inlined): clear (trivial destructors), copy size elements
	this->m_vecOpponentRacers.m_size = 0;
	for (int i = (int)_ctor_arg.m_vecOpponentRacers.m_size - 1, n = 0; i != -1; i--, n++) {
		this->m_vecOpponentRacers.m_array[n] = _ctor_arg.m_vecOpponentRacers.m_array[n];
	}
	this->m_vecOpponentRacers.m_size = _ctor_arg.m_vecOpponentRacers.m_size;

	// fixed_vector<CAutoPtr<ILifeActor>,31>::operator= (inlined)
	this->m_vecCheckpointActors.m_size = 0;
	for (int i = (int)_ctor_arg.m_vecCheckpointActors.m_size - 1, n = 0; i != -1; i--, n++) {
		this->m_vecCheckpointActors.m_array[n].m_pPointer = _ctor_arg.m_vecCheckpointActors.m_array[n].m_pPointer;
	}
	this->m_vecCheckpointActors.m_size = _ctor_arg.m_vecCheckpointActors.m_size;

	this->m_uiNumOfLaps = _ctor_arg.m_uiNumOfLaps;
	this->m_uiNumOfCheckpoints = _ctor_arg.m_uiNumOfCheckpoints;
	this->m_bRaceStarted = _ctor_arg.m_bRaceStarted;
	return *this;
}

