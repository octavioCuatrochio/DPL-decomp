// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Data/Text/SpoolableTextDataCoordinator.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Text/SpoolableTextDataCoordinator.cpp
#include "dpl.h"

// 0x165a28 CSpoolableTextDataCoordinator::NominateReleaseEntryID
uint16_t CSpoolableTextDataCoordinator::NominateReleaseEntryID(unsigned short unused0, ESpoolPriority unused1, bool unused2) {
	return 0xffff;
}

// 0x165a30 CSpoolableTextDataCoordinator::CancelNominatedRelease
void CSpoolableTextDataCoordinator::CancelNominatedRelease(unsigned short unused0, ESpoolPriority unused1, unsigned short unused2) {
	// empty in original
}

// 0x165a38 CSpoolableTextDataCoordinator::NowUnregisteringData
void CSpoolableTextDataCoordinator::NowUnregisteringData(unsigned short unused0, ESpoolPriority pendingLoadPriority, unsigned short unused2) {
	m_lastEntryID = 0xffff;
}

// 0x165a48 CSpoolableTextDataCoordinator::NowUnregisteringData
void CSpoolableTextDataCoordinator::NowUnregisteringData(unsigned short unused0) {
	m_lastEntryID = 0xffff;
}

// 0x165a58 CSpoolableTextDataCoordinator::RegistrationCompleted
void CSpoolableTextDataCoordinator::RegistrationCompleted(uint16_t entryID, ESpoolPriority unused1) {
	// asm: the FIRST argument (the PS2 entry ID, $5) is the one stored; dpl.h's parameter names are shifted.
	m_lastEntryID = entryID;
}

// 0x165a60 CSpoolableTextDataCoordinator::SetEntityPriority
void CSpoolableTextDataCoordinator::SetEntityPriority(unsigned short unused0, ESpoolPriority unused1) {
	// empty in original
}

// 0x165a68 CSpoolableTextDataCoordinator::ResetPreferredCycle
void CSpoolableTextDataCoordinator::ResetPreferredCycle() {
	// empty in original
}
