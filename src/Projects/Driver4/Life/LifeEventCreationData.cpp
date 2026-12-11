// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/LifeEventCreationData.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/LifeEventCreationData.cpp
#include <cstdint>
#include "dpl.h"

// 0x185508 CLifeEventCreationData::Initialise
struct ILifeEventCreationData *CLifeEventCreationData::Initialise(struct CBinaryStream &bs) {
	// The stream advances whichever cursor is in use: `cursor` if non-null, else `constCursor`.
	uint8 **active = bs.cursor == nullptr ? &bs.constCursor : &bs.cursor;
	*active = (uint8 *)(((uintptr_t)*active + 1) & ~(uintptr_t)1);

	// Header: uint16 size, one unused byte, uint8 alignment.
	const uint8 *src = bs.cursor != nullptr ? bs.cursor : bs.constCursor;
	uint8 header[4] = { src[0], src[1], src[2], src[3] };
	if (bs.cursor == nullptr) {
		bs.constCursor += 4;
	} else {
		bs.cursor += 4;
	}
	uint8 alignment = header[3];
	if (alignment != 0) {
		active = bs.cursor == nullptr ? &bs.constCursor : &bs.cursor;
		*active = (uint8 *)(((uintptr_t)*active + alignment - 1) & (0 - (uintptr_t)alignment));
	}
	m_pData = bs.cursor != nullptr ? bs.cursor : bs.constCursor;
	unsigned int size = (unsigned int)header[0] | ((unsigned int)header[1] << 8);
	if (bs.cursor == nullptr) {
		bs.constCursor += size;
	} else {
		bs.cursor += size;
	}
	m_nSize = size;
	return this;
}

// 0x185618 CLifeEventCreationData::LoadCreationData
void *CLifeEventCreationData::LoadCreationData() {
	return m_pData;
}

// 0x185620 CLifeEventCreationData::GetCreationDataSize
unsigned int CLifeEventCreationData::GetCreationDataSize() {
	return m_nSize;
}

// 0x39f948 CLifeEventCreationData::~CLifeEventCreationData
CLifeEventCreationData::~CLifeEventCreationData() {
	// empty in original (only the vtable reset and optional delete, done by C++)
}
