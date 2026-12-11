// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Data/Gadgets/GadgetHandler.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Gadgets/GadgetHandler.h
#include "dpl.h"

// 0x39c130 CGadgetHandler::~CGadgetHandler
CGadgetHandler::~CGadgetHandler() {
	// empty in original (only the vtable resets and optional delete, done by C++)
}

// 0x39c178 CGadgetHandler::AreYouDoneYet
bool CGadgetHandler::AreYouDoneYet() {
	return true;
}

// 0x39c180 CGadgetHandler::GetChunkID
uint32_t CGadgetHandler::GetChunkID() {
	return 0x54554c47;
}
