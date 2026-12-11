// STATUS: NOT STARTED

#include "animId.h"

uint32 AnimLib::Id::ClipNameHasher(char *str) {
	int i;
	uint32 hc;
}

Id* AnimLib::Id::Id() {}

Id* AnimLib::Id::Id(char *source) {
	Id *this;
	char *str;
	uint32 hc;
	int i;
}

Id* AnimLib::Id::Id(uint32 hash_code) {}

Id& AnimLib::Id::operator=(char *other) {
	Id *this;
	char *str;
	uint32 hc;
	int i;
}

Id& AnimLib::Id::operator=(Id &other) {}

uint32 AnimLib::Id::operator unsigned int() {}

char* AnimLib::Id::operator char *() {
	static char asciiHashedName[16];
}

char* AnimLib::Id::c_str() {
	static char asciiHashedName[16];
}

bool AnimLib::Id::operator<(Id &other) {}

bool AnimLib::Id::operator>(Id &other) {}

bool AnimLib::Id::operator==(Id &other) {}

void AnimLib::Id::~Id(int __in_chrg) {}
