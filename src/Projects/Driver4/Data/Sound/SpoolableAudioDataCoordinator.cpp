// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Data/Sound/SpoolableAudioDataCoordinator.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Sound/SpoolableAudioDataCoordinator.cpp
#include "dpl.h"

// 0x164498 CSpoolableAudioDataCoordinator::NominateReleaseEntryID
uint16_t CSpoolableAudioDataCoordinator::NominateReleaseEntryID(unsigned short unused0, ESpoolPriority unused1, bool unused2) {
	if (!m_bRequired) {
		return m_lastEntryID;
	}
	return 0xffff;
}

// 0x1644b8 CSpoolableAudioDataCoordinator::CancelNominatedRelease
void CSpoolableAudioDataCoordinator::CancelNominatedRelease(unsigned short unused0, ESpoolPriority unused1, unsigned short unused2) {
	// empty in original
}

// 0x1644c0 CSpoolableAudioDataCoordinator::NowUnregisteringData
void CSpoolableAudioDataCoordinator::NowUnregisteringData(unsigned short unused0, ESpoolPriority pendingLoadPriority, unsigned short unused2) {
	m_bRequired = false;
	m_lastEntryID = 0xffff;
}

// 0x1644d0 CSpoolableAudioDataCoordinator::NowUnregisteringData
void CSpoolableAudioDataCoordinator::NowUnregisteringData(unsigned short unused0) {
	m_bRequired = false;
	m_lastEntryID = 0xffff;
}

// 0x1644e0 CSpoolableAudioDataCoordinator::RegistrationCompleted
void CSpoolableAudioDataCoordinator::RegistrationCompleted(uint16_t entryID, ESpoolPriority prio) {
	m_lastEntryID = entryID;
	m_bRequired = prio == ESpoolPriority_Required;
}

// 0x1644f8 CSpoolableAudioDataCoordinator::SetEntityPriority
void CSpoolableAudioDataCoordinator::SetEntityPriority(unsigned short unused0, ESpoolPriority unused1) {
	// empty in original
}

// 0x164500 CSpoolableAudioDataCoordinator::ResetPreferredCycle
void CSpoolableAudioDataCoordinator::ResetPreferredCycle() {
	// empty in original
}
