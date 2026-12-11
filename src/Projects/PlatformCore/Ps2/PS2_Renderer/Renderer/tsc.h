// STATUS: PORTED
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x338a90 Substance::getVramAddress
unsigned int Substance::getVramAddress() {
                    /* end of inlined section */
  return (uint)(ushort)dpl_ptr32<struct SubstancePrivateData>(this->privateData_m)->vramAddress << 0xb;
}

