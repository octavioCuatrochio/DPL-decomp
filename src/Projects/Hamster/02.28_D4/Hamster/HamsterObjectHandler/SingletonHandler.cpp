// STATUS: PORTED untested: 0x2a5358(PS2 hang on random input) | untested asm-reviewed line by line 2026-12-12
// bucket: auto   PS2 file: Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/SingletonHandler.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/SingletonHandler.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2a5358 hamster::CreateObject
creator_function_return_type hamster__CreateObject(ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// struct memory_tracker hamster_mem_tracker_object;
	// ESingletonType e;
	// enum_integral_type e;
	// enum_integral_type id;
	// creator_function_return_type result;
	// wrapper_creator_function_type *iWrapper;
	// size_t index;
	memorylogging_opentag(char___ri__temp_string_c_hamster__memory_tracker_((char *)"Hamster singleton - %s", _7hamster_g_aSingletonNames[eSingletonType]));
	auto &handler = ri__singleton_hamster__CWrappableObjectHandler_hamster__ESingletonType__0__199_____get();
	creators_type *creators = &handler.m_creators[eSingletonType];
	void *result = (void *)creators->leaf();
	for (size_t i = 0; i < creators->wrappers.m_size; i++) {
		result = ((void *(*)(void *))creators->wrappers.m_array[i])(result);
	}
	memorylogging_closetag();
	return (creator_function_return_type)result;
}

// 0x2a5420 hamster::RegisterObject
void hamster__RegisterObject(leaf_creator_function_type pCreator, ESingletonType eSingletonType) {
	// locals in the PS2 build (incl. inlined callees):
	// leaf_creator_function_type p;
	// enum_integral_type e;
	// enum_integral_type id;
	// leaf_creator_function_type pCreator;
  // get() returns the singleton by reference: bind it, don't copy it
  CWrappableObjectHandler_hamster__ESingletonType_ESingletonType_Game_199_ &handler =
      ri__singleton_hamster__CWrappableObjectHandler_hamster__ESingletonType__0__199_____get();
  handler.m_creators[eSingletonType].leaf = pCreator;
  return;
}

