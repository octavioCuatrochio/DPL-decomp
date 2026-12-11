// STATUS: NOT STARTED

#ifndef PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_HASHTABLE_H
#define PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_HASHTABLE_H

struct HashTable {
private:
	HashEntry *table_m;
	unsigned int tableMask_m;
	
public:
	HashTable& operator=();
	HashTable(unsigned int tableBits);
	HashTable();
	unsigned int addEntry(char *key);
	unsigned int addEntry();
	int removeEntry(char *key);
	int removeEntry();
	int findEntry(char *key);
	int findEntry();
};

#endif // PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_HASHTABLE_H
