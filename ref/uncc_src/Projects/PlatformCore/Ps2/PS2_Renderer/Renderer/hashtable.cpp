// STATUS: NOT STARTED

#include "hashtable.h"

struct HashEntry {
	union {
		int intValue;
		char *stringValue;
	} value;
	uint8 occupied;
	uint8 deleted;
};

unsigned int HashTable::addEntry(int key) {
	unsigned int k;
	int key;
}

unsigned int HashTable::addEntry(char *key) {
	unsigned int k;
	uint32 result;
	char *a;
}

int HashTable::findEntry(int key) {
	unsigned int startK;
	unsigned int k;
	int key;
}

int HashTable::findEntry(char *key) {
	unsigned int startK;
	unsigned int k;
	uint32 result;
	char *a;
	char *b;
}

HashTable* HashTable::HashTable(unsigned int tableBits) {
	unsigned int numEntries;
	unsigned int i;
}

int HashTable::removeEntry(int key) {
	unsigned int k;
}

int HashTable::removeEntry(char *key) {
	unsigned int k;
}
