// STATUS: PORTED (~LitterManager FAIL only on m_nChunkID: PS2 stores 4-byte vtable address into it (PS2 4276184 vs port 10); inherent pointer-size artefact, unregister_receiver calls match asm)
// bucket: auto   PS2 file: Projects/Driver4/Simulation/LitterManager/LitterManager.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/LitterManager/LitterManager.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3bca38 LitterManager::~LitterManager
LitterManager::~LitterManager() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
	// vtable stores have no PC equivalent; the element-destroy loops over the litter containers are empty (trivial elements)
	void_fuz_detail__event__unregister_receiver_LifePlayerCreationEvent_(this->fuz__event_receiver_LitterManager__LifePlayerCreationEvent_::m_fuz_event_list_entry);
	void_fuz_detail__event__unregister_receiver_LitterDensityEvent_(this->fuz__event_receiver_LitterManager__LitterDensityEvent_::m_fuz_event_list_entry);
}

