// STATUS: NOT STARTED

#include "AISearchPathFinderCellMapDecompressor.h"

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CompressedMap::decompressRow(unsigned int row, UncompressedMapRow *buffer) {
	uint8 *inputPtr;
	unsigned int x;
	uint32 *bufferPtr;
	uint32 currentWord;
	uint32 currentBit;
	unsigned int count;
	unsigned int value;
	unsigned int i;
	unsigned int value1;
	unsigned int value2;
}

unsigned int CompressedMapManager::readBits(CompressedMap *map, unsigned int x, unsigned int y) {
	unsigned int line;
	bool allocated;
	CompressedMapPOD *pod;
	CompressedMap *this;
	CompressedMapManager *this;
	CompressedMap *map;
	unsigned int y;
	unsigned int *line;
	unsigned int row;
	CompressedMap *this;
	CompressedMapManager *this;
	CompressedMap *this;
	CompressedMapManager *this;
	CompressedMap *map;
	unsigned int i;
	CompressedMap *this;
	unsigned int row;
	UncompressedMapRow *this;
	unsigned int x;
	uint8 *d;
	uint32 b;
	unsigned int byte;
}

unsigned int UncompressedMapRow::readBits(unsigned int x) {
	unsigned int byte;
	uint32 b;
	uint8 *d;
}

uint32* UncompressedMapRow::getDataPtr() {}

void UncompressedMapRow::writeBits(unsigned int x, unsigned int data) {
	unsigned int byte;
}

bool UncompressedMapRow::isIdentical(UncompressedMapRow *rhs) {
	uint colIndex;
}

uint8 UncompressedMapRow::getElement(unsigned int elementIndex) {}

void UncompressedMapRow::read(FILE *file) {}

void UncompressedMapRow::write(FILE *file) {}

void UncompressedMapRow::print() {
	unsigned int i;
	unsigned int i;
}

CompressedMap* CompressedMap::CompressedMap() {}

void CompressedMap::emit(unsigned int value) {}

bool CompressedMap::rowsIdentical(unsigned int a, unsigned int b, unsigned int bLength) {
	unsigned int aLength;
	uint8 *aPtr;
	uint8 *bPtr;
}

void CompressedMap::~CompressedMap(int __in_chrg) {}

void CompressedMap::copyFromPOD(CompressedMapPOD &source) {
	uint count;
}

void CompressedMap::copyIntoPOD(CompressedMapPOD &destination) {
	uint count;
}

void CompressedMap::setPOD(CompressedMapPOD *inPOD) {
	uint count;
}

void CompressedMap::read(FILE *file) {
	unsigned int here;
	unsigned int end;
}

void CompressedMap::write(FILE *file) {}

void CompressedMap::print() {
	unsigned int i;
}

uint8 CompressedMap::getCacheInfo(unsigned int row) {}

void CompressedMap::setCacheInfo(unsigned int row, uint8 data) {}

CompressedMapManager* CompressedMapManager::CompressedMapManager() {
	unsigned int i;
}

unsigned int CompressedMapManager::oldestLine() {}

bool CompressedMapManager::allocateLine(CompressedMap *map, unsigned int y, unsigned int *line) {
	CompressedMap *this;
	unsigned int row;
}

void CompressedMapManager::invalidateMap(CompressedMap *map) {
	unsigned int i;
}
