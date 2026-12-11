// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_D4/Hamster/Interfaces/IMemoryUnit.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/Interfaces/IMemoryUnit.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3aae28 MUEntry::operator==
bool MUEntry::operator==(struct MUEntry &rhs) {
	// PS2 asm: short-circuit order strcmp(name), strcmp(display), size, attributes, created, modified.
	// Each MUTime compare: sec (byte), min+hour and day+month (16-bit pairs = both bytes), year. reserved is not compared.
	if (strcmp(this->szFilename, rhs.szFilename) != 0) return false;
	if (strcmp(this->szDisplayname, rhs.szDisplayname) != 0) return false;
	if (this->size != rhs.size) return false;
	if (this->attributes != rhs.attributes) return false;
	if (this->created.sec != rhs.created.sec) return false;
	if (this->created.min_ != rhs.created.min_ || this->created.hour != rhs.created.hour) return false;
	if (this->created.day != rhs.created.day || this->created.month != rhs.created.month) return false;
	if (this->created.year != rhs.created.year) return false;
	if (this->modified.sec != rhs.modified.sec) return false;
	if (this->modified.min_ != rhs.modified.min_ || this->modified.hour != rhs.modified.hour) return false;
	if (this->modified.day != rhs.modified.day || this->modified.month != rhs.modified.month) return false;
	return this->modified.year == rhs.modified.year;
}

