// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Simulation/Characters/CCharacterRendering.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Characters/CCharacterRendering.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3b48e0 SBonedInstanceWrapper::SBonedInstanceWrapper
SBonedInstanceWrapper::SBonedInstanceWrapper() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t2;
	// uint128_t t1;
  // PS2: an empty 22-step loop (the trivial MAm4 array constructor) runs first; nothing observable.
  (this->bonedInstance).hModel.handle_m = 0xcccccccc;
  AP_SET4((this->bonedInstance).colour.m_Vector, 1.0f, 1.0f, 1.0f, 0.0f);
  (this->bonedInstance).roomMask = 1;
  (this->bonedInstance).distanceFromCamera = 0.0f;
  (this->bonedInstance).fScale = 1.0f;
  (this->bonedInstance).nNumBones = 0x16;
  (this->bonedInstance).whichSubstance = 0;
  (this->bonedInstance).pBoneTransforms = this->mtxTransforms;
}

