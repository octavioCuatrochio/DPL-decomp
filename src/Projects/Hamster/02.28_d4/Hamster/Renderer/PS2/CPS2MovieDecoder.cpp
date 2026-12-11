// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Hamster/02.28_d4/Hamster/Renderer/PS2/CPS2MovieDecoder.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Renderer/PS2/CPS2MovieDecoder.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_sdk.h"

// 0x2c6568 CPS2MovieDecoder::SetNextMovieFrameInterface
void CPS2MovieDecoder::SetNextMovieFrameInterface(struct CAutoPtr_INextMovieFrame_int_ piNextMovieFrame) {
                    /* end of inlined section */
  (this->nextMovieFrame_m).m_pPointer = piNextMovieFrame.m_pPointer;
  return;
}

// 0x2c6570 CPS2MovieDecoder::GetMovieBufferMemory
void *CPS2MovieDecoder::GetMovieBufferMemory(struct SMovieInfo *pSMovieInfo) {
	this->movieInfo_m = *pSMovieInfo; // 0x14-byte copy
	if (this->movieBuffer_m == nullptr) {
		this->movieBuffer_m = memalign_dbg(0x40, this->movieInfo_m.allocationSize + 0x3f, (char *)"z:/Projects/Hamster/02.28_d4/Hamster/Renderer/PS2/CPS2MovieDecoder.cpp", 0x12);
		FlushCache(0);
	}
	return this->movieBuffer_m;
}

// 0x2c65f0 CPS2MovieDecoder::DecodeMovieFrame
struct PI_MATERIAL_HANDLE CPS2MovieDecoder::DecodeMovieFrame(void *pData, uint32 nDataSize) {
  (this->renderer_m)->DecodeMovieFrame(pData, nDataSize, &this->movieInfo_m);
  return PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(0xfffe0000)};
}

