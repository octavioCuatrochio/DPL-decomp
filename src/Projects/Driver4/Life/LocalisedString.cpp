// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/LocalisedString.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/LocalisedString.cpp
#include "dpl.h"

// 0x18dd78 LocalisedString::LocalisedString
LocalisedString::LocalisedString() {
	m_missionID = -1;
	m_Index = -1;
	m_nonLocalisedText = nullptr;
}

// 0x18dd90 LocalisedString::LocalisedString
LocalisedString::LocalisedString(int index) {
	m_Index = index;
	m_missionID = -1;
	m_nonLocalisedText = nullptr;
}

// 0x18dda8 LocalisedString::LocalisedString
LocalisedString::LocalisedString(struct LocalisedString &other) {
	m_Index = other.m_Index;
	m_nonLocalisedText = other.m_nonLocalisedText;
	m_missionID = other.m_missionID;
}

// 0x18ddc8 LocalisedString::~LocalisedString
LocalisedString::~LocalisedString() {
	// empty in original (only the optional delete, done by C++)
}

// 0x18ddf0 LocalisedString::operator=
struct LocalisedString &LocalisedString::operator=(struct LocalisedString &other) {
	m_Index = other.m_Index;
	m_nonLocalisedText = other.m_nonLocalisedText;
	m_missionID = other.m_missionID;
	return *this;
}

// 0x18de10 LocalisedString::SetNonLocalisedString
void LocalisedString::SetNonLocalisedString(char *nonLocalisedString) {
	m_nonLocalisedText = nonLocalisedString;
}

// 0x18de18 LocalisedString::SetUTFString
void LocalisedString::SetUTFString(UTF16 *UTFString) {
	m_nonLocalisedText = (char *)UTFString;
	m_missionID = -2;
	m_Index = -2;
}

// 0x18de30 LocalisedString::SetMissionID
void LocalisedString::SetMissionID(int id) {
	m_missionID = id;
}

// 0x18de38 LocalisedString::GetMissionID
int LocalisedString::GetMissionID() {
	return m_missionID;
}

// 0x18de40 LocalisedString::GetTextID
uint32 LocalisedString::GetTextID() {
	return m_Index;
}

// 0x18de48 LocalisedString::IsValid
bool LocalisedString::IsValid() {
	if (m_Index < 0) {
		return false;
	}
	return m_missionID >= 0;
}

// 0x18de70 LocalisedString::operator==
bool LocalisedString::operator==(struct LocalisedString &other) {
	if (m_Index == -1) {
		return m_nonLocalisedText == other.m_nonLocalisedText;
	}
	return m_Index == other.m_Index;
}

// 0x18dea8 LocalisedString::GetNonLocalisedString
char *LocalisedString::GetNonLocalisedString() {
	return m_nonLocalisedText;
}

// 0x18deb0 LocalisedString::GetUTFString
UTF16 *LocalisedString::GetUTFString() {
	if (m_Index == -2 && m_missionID == -2) {
		return (UTF16 *)m_nonLocalisedText;
	}
	return nullptr;
}
