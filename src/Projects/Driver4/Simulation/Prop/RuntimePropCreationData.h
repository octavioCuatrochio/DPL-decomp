// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Simulation/Prop/RuntimePropCreationData.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Prop/RuntimePropCreationData.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x396880 prop::ICallbackReceiver::~ICallbackReceiver
prop__ICallbackReceiver::~prop__ICallbackReceiver() {
	// empty in original
}

// 0x3968b0 prop::ICallbackReceiver::OnRuntimePropCreate
void prop__ICallbackReceiver::OnRuntimePropCreate(struct Handle unused0, void *unused1) {
	// empty in original
}

// 0x3968b8 prop::ICallbackReceiver::OnRuntimePropBehaviourChange
void prop__ICallbackReceiver::OnRuntimePropBehaviourChange(struct Handle unused0, struct Overrides &unused1, void *unused2) {
	// empty in original
}

// 0x3968c0 prop::ICallbackReceiver::OnRuntimePropDelete
void prop__ICallbackReceiver::OnRuntimePropDelete(struct Handle unused0, void *unused1) {
	// empty in original
}

// 0x3968c8 prop::ICallbackReceiver::OnRuntimePropCollision
bool prop__ICallbackReceiver::OnRuntimePropCollision(struct Handle unused0, struct RuntimeInstSmashData &unused1, void *unused2) {
  return true;
}

// 0x3968d0 prop::ICallbackReceiver::OnRuntimePropSmashed
void prop__ICallbackReceiver::OnRuntimePropSmashed(struct Handle unused0, struct RuntimeInstSmashData &unused1, void *unused2) {
	// empty in original
}

// 0x3b6a30 prop::IFindRuntimeProps::~IFindRuntimeProps
prop__IFindRuntimeProps::~prop__IFindRuntimeProps() {
	// empty in original
}

