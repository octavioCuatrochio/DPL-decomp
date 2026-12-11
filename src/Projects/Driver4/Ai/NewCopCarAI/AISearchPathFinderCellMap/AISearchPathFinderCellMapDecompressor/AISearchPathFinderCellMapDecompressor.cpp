// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Ai/NewCopCarAI/AISearchPathFinderCellMap/AISearchPathFinderCellMapDecompressor/AISearchPathFinderCellMapDecompressor.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/NewCopCarAI/AISearchPathFinderCellMap/AISearchPathFinderCellMapDecompressor/AISearchPathFinderCellMapDecompressor.cpp
#include "dpl.h"
#include "ps2_libc.h"
#include <stdlib.h>
#include <string.h>

// 0x12a5e0 CompressedMap::decompressRow
void CompressedMap::decompressRow(unsigned int row, struct UncompressedMapRow *buffer) {
	const unsigned char *inputPtr = this->pPOD_m->data_m + this->pPOD_m->rowOffsets_m[row];
	uint32_t *out = (uint32_t *)buffer->data_m;
	uint32_t currentWord = 0;
	unsigned int currentBit = 0;
	unsigned int i = 0;
	while (true) {
		unsigned char byte = *inputPtr;
		unsigned int count = (unsigned int)(byte >> 3);
		if (count < 0x18) {
			// Run: repeat the low 3 bits (count + 2) times.
			unsigned int value = byte & 7;
			unsigned int n = count + 2;
			for (unsigned int k = 0; k < n; k++) {
				if (currentBit < 0x1d) {
					currentWord |= value << currentBit;
					currentBit += 3;
				} else {
					currentWord |= value << currentBit;
					*out = currentWord;
					out++;
					currentWord = value >> (32 - currentBit);
					currentBit -= 0x1d;
				}
				i++;
			}
			inputPtr++;
		} else {
			// Two literal 3-bit values: bits 5..3 then bits 2..0.
			unsigned int value1 = (count & 7);
			unsigned int value2 = byte & 7;
			if (currentBit < 0x1d) {
				currentWord |= value1 << currentBit;
				currentBit += 3;
			} else {
				currentWord |= value1 << currentBit;
				*out = currentWord;
				out++;
				currentWord = value1 >> (32 - currentBit);
				currentBit -= 0x1d;
			}
			if (currentBit < 0x1d) {
				currentWord |= value2 << currentBit;
				currentBit += 3;
			} else {
				currentWord |= value2 << currentBit;
				*out = currentWord;
				out++;
				currentWord = value2 >> (32 - currentBit);
				currentBit -= 0x1d;
			}
			i += 2;
			inputPtr++;
		}
		if (i >= 0x140) {
			break;
		}
	}
	if (currentBit != 0) {
		*out = currentWord;
	}
}

// 0x12a778 CompressedMapManager::readBits
unsigned int CompressedMapManager::readBits(struct CompressedMap *map, unsigned int x, unsigned int y) {
	if (map->pPOD_m == (struct CompressedMapPOD *)0) {
		return 0;
	}
	unsigned int line = map->cacheTags_m[y];
	bool allocated = false;
	if (this->mapCache_m[line] != map || this->rowNumberCache_m[line] != y) {
		int r = ps2_rand();   // the PS2 newlib generator (the host rand() differs)
		line = (unsigned int)(r % 256);
		allocated = true;
	}
	if (this->mapCache_m[line] == map && this->podCache_m[line] != map->pPOD_m) {
		for (unsigned int i = 0; i < 0x100; i++) {
			if (this->mapCache_m[i] == map) {
				this->mapCache_m[i] = (struct CompressedMap *)0;
			}
		}
	}
	this->podCache_m[line] = map->pPOD_m;
	this->mapCache_m[line] = map;
	this->rowNumberCache_m[line] = y;
	if (allocated) {
		map->decompressRow(y, &this->rowCache_m[line]);
		map->cacheTags_m[y] = (unsigned char)line;
	}
	unsigned int bitIndex = x * 3;
	uint32_t word;
	memcpy(&word, (const unsigned char *)&this->rowCache_m[line] + (bitIndex >> 3), 4);
	return (word >> (bitIndex & 7)) & 7;
}

// 0x12a940 CompressedMap::CompressedMap
CompressedMap::CompressedMap() {
	this->pPOD_m = (struct CompressedMapPOD *)0;
	this->outputOffset_m = 0;
}

// 0x12a958 CompressedMap::~CompressedMap
CompressedMap::~CompressedMap() {
	// empty in original: frees `this` when (__in_chrg & 1), which C++ `delete` does.
}

// 0x12a988 CompressedMap::setPOD
void CompressedMap::setPOD(struct CompressedMapPOD *inPOD) {
	this->pPOD_m = inPOD;
	for (unsigned int count = 0; count < 0x140; count++) {
		this->cacheTags_m[count] = 0;
	}
	this->outputOffset_m = 0;
}

// 0x12a9d0 CompressedMapManager::CompressedMapManager
CompressedMapManager::CompressedMapManager() {
	for (unsigned int i = 0; i < 0x100; i++) {
		this->mapCache_m[i] = (struct CompressedMap *)0;
	}
}
