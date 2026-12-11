// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Animation/02.12/Animation/src/animId.cpp
// Bodies: python3 -I tools/agent.py body Projects/Animation/02.12/Animation/src/animId.cpp
#include "dpl.h"

// 0x37eea0 AnimLib::Id::Id
AnimLib__Id::AnimLib__Id() {
	// empty in original: the default constructor leaves m_hashedName uninitialised.
}

// 0x37eea8 AnimLib::Id::Id
AnimLib__Id::AnimLib__Id(char *source) {
	// Four byte accumulators: character i is added to accumulator byte (i & 3), wrapping at 8 bits.
	uint8_t bytes[4] = {0, 0, 0, 0};
	const unsigned char *p = (const unsigned char *)source;
	unsigned int i = 0;
	unsigned char c = p[0];
	while (c != 0) {
		unsigned int slot = i & 3;
		bytes[slot] = (uint8_t)(bytes[slot] + c);
		i++;
		p++;
		c = p[0];
	}
	// PS2 stores the four bytes little-endian.
	this->m_hashedName = (uint32_t)bytes[0] | ((uint32_t)bytes[1] << 8) |
	                     ((uint32_t)bytes[2] << 16) | ((uint32_t)bytes[3] << 24);
}

// 0x37ef08 AnimLib::Id::Id
AnimLib__Id::AnimLib__Id(uint32 hash_code) {
	this->m_hashedName = hash_code;
}

// 0x37ef20 AnimLib::Id::operator=
struct AnimLib__Id &AnimLib__Id::operator=(struct AnimLib__Id &other) {
	if (this != &other) {
		this->m_hashedName = other.m_hashedName;
	}
	return *this;
}

// 0x37ef40 AnimLib::Id::operator unsigned int
AnimLib__Id::operator uint32() {
	return this->m_hashedName;
}

// 0x37ef48 AnimLib::Id::operator<
bool AnimLib__Id::operator<(struct AnimLib__Id &other) {
	return this->m_hashedName < other.m_hashedName;
}

// 0x37ef58 AnimLib::Id::operator>
bool AnimLib__Id::operator>(struct AnimLib__Id &other) {
	return other.m_hashedName < this->m_hashedName;
}

// 0x37ef68 AnimLib::Id::operator==
bool AnimLib__Id::operator==(struct AnimLib__Id &other) {
	return this->m_hashedName == other.m_hashedName;
}

// 0x37ef80 AnimLib::Id::~Id
AnimLib__Id::~AnimLib__Id() {
	// empty in original: the PS2 code only frees `this` when (__in_chrg & 1), which C++ `delete` does.
}
