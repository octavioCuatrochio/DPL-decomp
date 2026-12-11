// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Shared-D4/Include/CrossPlatform/Attractor/Components.h
// Bodies: python3 -I tools/agent.py body Projects/Shared-D4/Include/CrossPlatform/Attractor/Components.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x397a18 attractor::Base::GetType
EAttractorType attractor__Base::GetType() {
  return (EAttractorType)((uint)((ushort)this->m_flags >> 10));
}

