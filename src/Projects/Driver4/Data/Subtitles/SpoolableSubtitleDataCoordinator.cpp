// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Data/Subtitles/SpoolableSubtitleDataCoordinator.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Subtitles/SpoolableSubtitleDataCoordinator.cpp
#include "dpl.h"

// 0x166290 CSpoolableSubtitleDataCoordinator::NominateReleaseEntryID
uint16_t CSpoolableSubtitleDataCoordinator::NominateReleaseEntryID(unsigned short unused0, ESpoolPriority unused1, bool unused2) {
	return this->m_lastEntryID;
}

// 0x166298 CSpoolableSubtitleDataCoordinator::CancelNominatedRelease
void CSpoolableSubtitleDataCoordinator::CancelNominatedRelease(unsigned short unused0, ESpoolPriority unused1, unsigned short unused2) {
	// empty in original
}

// 0x1662a0 CSpoolableSubtitleDataCoordinator::NowUnregisteringData
void CSpoolableSubtitleDataCoordinator::NowUnregisteringData(unsigned short unused0, ESpoolPriority pendingLoadPriority, unsigned short unused2) {
	this->m_lastEntryID = (uint16_t)-1;
}

// 0x1662b0 CSpoolableSubtitleDataCoordinator::NowUnregisteringData
void CSpoolableSubtitleDataCoordinator::NowUnregisteringData(unsigned short unused0) {
	this->m_lastEntryID = (uint16_t)-1;
}

// 0x1662c0 CSpoolableSubtitleDataCoordinator::RegistrationCompleted
void CSpoolableSubtitleDataCoordinator::RegistrationCompleted(uint16_t entryID, ESpoolPriority unused1) {
	// asm 0x1662c4 stores the FIRST argument (a5); the mangled name is (unsigned short, ESpoolPriority), dpl.h param names are misleading
	this->m_lastEntryID = entryID;
}

// 0x1662c8 CSpoolableSubtitleDataCoordinator::SetEntityPriority
void CSpoolableSubtitleDataCoordinator::SetEntityPriority(unsigned short unused0, ESpoolPriority unused1) {
	// empty in original
}

// 0x1662d0 CSpoolableSubtitleDataCoordinator::ResetPreferredCycle
void CSpoolableSubtitleDataCoordinator::ResetPreferredCycle() {
	// empty in original
}
