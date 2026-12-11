// STATUS: PORTED untested: 0x1a6678(GetCounter: PS2 crashes on every random input - unaligned 4-byte load at 0x1/0xffffffff; reviewed twice against asm: unsigned bounds check index < m_pRawData[0], ScriptedCounter(pCounter) then copy-ctor into the return slot then dtor, else default-ctor)
// bucket: auto   PS2 file: Projects/Driver4/Life/FrameWork/ScriptCounterCollection.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/FrameWork/ScriptCounterCollection.cpp
#include "dpl.h"

// 0x1a6608 CScriptCounterCollection::Reset
void CScriptCounterCollection::Reset() {
	if (this->m_pRawData == (void *)0) {
		return;
	}
	struct InternalScriptCounterListHeader *header = (struct InternalScriptCounterListHeader *)this->m_pRawData;
	struct InternalScriptCounter *iterator = (struct InternalScriptCounter *)((char *)this->m_pRawData + 4);
	struct InternalScriptCounter *end = (struct InternalScriptCounter *)((char *)this->m_pRawData + header->count * 4 + 4);
	while (iterator != end) {
		iterator->value = 0;
		iterator = iterator + 1;
	}
}

// 0x1a6678 CScriptCounterCollection::GetCounter
struct ScriptedCounter CScriptCounterCollection::GetCounter(size_t index) {
	if (index < (size_t)*(uint32 *)this->m_pRawData) {
		struct InternalScriptCounter *pCounter = (struct InternalScriptCounter *)((char *)this->m_pRawData + index * 4 + 4);
		struct ScriptedCounter counter(pCounter);
		// Returning a reference forces the copy-constructor call the PS2 build makes.
		return static_cast<struct ScriptedCounter &>(counter);
	}
	return ScriptedCounter();
}

// 0x1a6738 CScriptCounterCollection::~CScriptCounterCollection
CScriptCounterCollection::~CScriptCounterCollection() {
	// empty in original: the PS2 body only deletes `this` when (__in_chrg & 1); C++ emits that.
}

// 0x1a6760 CScriptCounterCollection::Initialise
void CScriptCounterCollection::Initialise(void *pData, size_t length) {
	this->m_DataLength = length;
	this->m_pRawData = pData;
}

// 0x1a6770 CScriptCounterCollection::Release
void CScriptCounterCollection::Release() {
	this->m_pRawData = (void *)0;
}
