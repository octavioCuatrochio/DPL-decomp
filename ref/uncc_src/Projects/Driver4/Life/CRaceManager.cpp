// STATUS: NOT STARTED

#include "CRaceManager.h"

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

CRaceManager* CRaceManager::CRaceManager() {
	SRacer *this;
	SBasicRacer *this;
	CAutoPtr<ILifeActor,int> *this;
	fixed_vector<SBasicRacer,5,ri::fuz_container_failure_policy> *this;
	CAutoPtr<ILifeActor,int> *this;
	size_t size;
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,31,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,31,ri::fuz_container_failure_policy> *this;
	size_t size;
}

CRaceManager* CRaceManager::CRaceManager(CAutoPtr<ILifeActor,int> piActor, fixed_vector<hamster::CAutoPtr<ILifeActor,int>,5,ri::fuz_container_failure_policy> vecOpponentsActors, fixed_vector<hamster::CAutoPtr<ILifeActor,int>,31,ri::fuz_container_failure_policy> vecCheckpointActors, uint16_t uiNumOfLaps, uint16_t uiNumOfCheckpoints) {
	SRacer *this;
	SBasicRacer *this;
	CAutoPtr<ILifeActor,int> *this;
	CAutoPtr<ILifeActor,int> *iterNumOfCheckpoints;
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,31,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,31,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,31,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,31,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,31,ri::fuz_container_failure_policy> *this;
	CAutoPtr<ILifeActor,int> &val;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,31,ri::fuz_container_failure_policy> *this;
	CAutoPtr<ILifeActor,int> &from;
	CAutoPtr<ILifeActor,int> *iterOpponents;
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,5,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,5,ri::fuz_container_failure_policy> *this;
	SBasicRacer structOpponentRacer;
	fixed_vector<SBasicRacer,5,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SBasicRacer,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,5,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,31,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,31,ri::fuz_container_failure_policy> *this;
	size_t size;
}

void CRaceManager::~CRaceManager(int __in_chrg) {
	size_t size;
	size_t size;
}

bool CRaceManager::StartRace() {
	CAutoPtr<ILifeActor,int> *this;
}

void CRaceManager::StopRace() {
	SBasicRacer *iterOpponents;
	fixed_vector<SBasicRacer,5,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SBasicRacer,5,ri::fuz_container_failure_policy> *this;
}

void CRaceManager::Update() {
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,31,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,31,ri::fuz_container_failure_policy> *this;
	SBasicRacer *iterOpponents;
	fixed_vector<SBasicRacer,5,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SBasicRacer,5,ri::fuz_container_failure_policy> *this;
}

MAreal CRaceManager::GetRaceProgress(SBasicRacer structRacer) {
	MAreal fRaceProgress;
	CAutoPtr<ILifeActor,int> piCheckpoint;
	CAutoPtr<const QueryGameInterface<IGetPosition>,int> piGetPosition;
	MAv4 pos;
	MAreal fMetersToCheckpoint;
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,31,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,31,ri::fuz_container_failure_policy> *this;
	CAutoPtr<ILifeActor,int> *this;
	QueryGameInterface<IGetPosition> *result;
	size_t index;
	size_t index;
	CAutoPtr<ILifeActor,int> *this;
	QueryGameInterface<IGetPosition> *result;
}

bool CRaceManager::IsInCheckpoint(CAutoPtr<ILifeActor,int> piActor, CAutoPtr<ILifeActor,int> piCheckpoint) {
	CAutoPtr<const QueryGameInterface<IGetPosition>,int> piGetPosition;
	MAv4 pos;
	QueryGameInterface<IGetPosition> *result;
}

bool CRaceManager::IsRaceStarted() {}

bool CRaceManager::IsMainRacerFinished() {}

uint16_t CRaceManager::GetCurrentRacePosition() {}

uint16_t CRaceManager::GetCurrentRaceLap() {}

MAreal CRaceManager::GetCurrentLapTime() {}

MAreal CRaceManager::GetCurrentBestLapTime() {}

void CRaceManager::SetCurrentBestLapTime(MAreal fNewBestTime) {}

MAreal CRaceManager::GetCurrentPreviousLapTime() {}
