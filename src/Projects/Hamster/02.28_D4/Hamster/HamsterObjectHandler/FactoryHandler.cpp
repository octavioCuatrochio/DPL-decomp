// STATUS: PORTED untested: 0x2a51d8(PS2 hangs on random input) | untested asm-reviewed line by line 2026-12-12
// bucket: auto   PS2 file: Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/FactoryHandler.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/FactoryHandler.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2a51d8 hamster::CreateObject
creator_function_return_type hamster__CreateObject(EFactoryType eFactoryID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct memory_tracker hamster_mem_tracker_object;
	// enum_integral_type e;
	// enum_integral_type id;
	// creator_function_return_type result;
	// wrapper_creator_function_type *iWrapper;
	// size_t index;
	char *name = hamster__GetFactoryName(eFactoryID);
	memorylogging_opentag(char___ri__temp_string_c_hamster__memory_tracker_((char *)"Hamster factory - %s", name));
	auto &handler = ri__singleton_hamster__CWrappableObjectHandler_hamster__EFactoryType__0__334_____get();
	creators_type *creators = &handler.m_creators[eFactoryID];
	void *result = (void *)creators->leaf();
	size_t count = creators->wrappers.m_size;   // PS2 computes the end pointer once, after leaf() (asm 0x2a5234)
	for (size_t i = 0; i < count; i++) {
		result = ((void *(*)(void *))creators->wrappers.m_array[i])(result);
	}
	memorylogging_closetag();
	return (creator_function_return_type)result;
}

// 0x2a5298 hamster::RegisterObject
void hamster__RegisterObject(leaf_creator_function_type pCreator, EFactoryType eFactoryID) {
	// locals in the PS2 build (incl. inlined callees):
	// leaf_creator_function_type p;
	// enum_integral_type e;
	// enum_integral_type id;
	// leaf_creator_function_type pCreator;
	// singleton get() returns a reference: bind it, never copy the handler
	auto &handler = ri__singleton_hamster__CWrappableObjectHandler_hamster__EFactoryType__0__334_____get();
	handler.m_creators[eFactoryID].leaf = pCreator;
}

