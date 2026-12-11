// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/FrameWork/ScriptedCounter.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/FrameWork/ScriptedCounter.cpp
#include "dpl.h"

// 0x1a67a0 ScriptedCounter::ScriptedCounter
ScriptedCounter::ScriptedCounter() {
	m_pCounter = nullptr;
}

// 0x1a67b0 ScriptedCounter::ScriptedCounter
ScriptedCounter::ScriptedCounter(struct ScriptedCounter &other) {
	m_pCounter = other.m_pCounter;
}

// 0x1a67c0 ScriptedCounter::~ScriptedCounter
ScriptedCounter::~ScriptedCounter() {
	// empty in original
}

// 0x1a67e8 ScriptedCounter::ScriptedCounter
ScriptedCounter::ScriptedCounter(struct InternalScriptCounter *pCounter) {
	m_pCounter = pCounter;
}

// 0x1a67f8 ScriptedCounter::operator=
struct ScriptedCounter &ScriptedCounter::operator=(struct ScriptedCounter &other) {
	m_pCounter = other.m_pCounter;
	return *this;
}

// 0x1a6808 ScriptedCounter::Add
void ScriptedCounter::Add(int value) {
	if (m_pCounter != nullptr) {
		m_pCounter->value = (short)((uint16_t)m_pCounter->value + (uint32_t)value);
	}
}

// 0x1a6828 ScriptedCounter::SetValue
void ScriptedCounter::SetValue(int value) {
	if (m_pCounter != nullptr) {
		m_pCounter->value = (short)value;
	}
}

// 0x1a6840 ScriptedCounter::GetValue
int ScriptedCounter::GetValue() {
	if (m_pCounter == nullptr) {
		return 0;
	}
	return m_pCounter->value;
}

// 0x1a6860 ScriptedCounter::GetNameIndex
int ScriptedCounter::GetNameIndex() {
	if (m_pCounter == nullptr) {
		return -1;
	}
	return m_pCounter->nameIndex;
}
