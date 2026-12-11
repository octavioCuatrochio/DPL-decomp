// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Data/Text/SpoolingTextModule.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Text/SpoolingTextModule.h
#include "dpl.h"

// 0x39bd38 SpoolingTextModule::~SpoolingTextModule
SpoolingTextModule::~SpoolingTextModule() {
	// empty in original (only the vtable reset and optional delete, done by C++)
}

// 0x39bd68 SpoolingTextModule::GetChunkID
uint32 SpoolingTextModule::GetChunkID() {
	return 0x54434f4c;
}
