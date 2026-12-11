// STATUS: PORTED intended: PC pointers (the hash table holds 4-byte pointers to a stack string on PS2; 1 trial each in PrepareDecompress/DecompressBlock differs only in those pointer bytes)
// bucket: auto   PS2 file: Projects/Shared-All/Source/CrossPlatform/Compression/LZW.cpp
// Bodies: python3 -I tools/agent.py body Projects/Shared-All/Source/CrossPlatform/Compression/LZW.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>
#include <stdint.h>

// The PS2 hash table (m_hash) holds 4096 32-bit pointers inside m_auiWorkBuffer (16400 bytes). PC pointers are 8
// bytes and would not fit, so each entry is stored as a 32-bit offset from p_dst_first (every entry points into the
// destination buffer), or LZW_START_STRING for the initial "start_string" entries (the PS2 points them at a stack copy
// of "123456789012345678").
static const uint32_t LZW_START_STRING = 0xffffffffu;
static const uint8 lzw_start_string[19] = { '1','2','3','4','5','6','7','8','9','0','1','2','3','4','5','6','7','8',0 };
static inline uint8 *lzw_hash_get(uint32_t *hash, uint32_t index, uint8 *p_dst_first) {
	uint32_t v = hash[index];
	return v == LZW_START_STRING ? (uint8 *)lzw_start_string : p_dst_first + v;
}
static inline void lzw_hash_set(uint32_t *hash, uint32_t index, uint8 *p, uint8 *p_dst_first) {
	hash[index] = (uint32_t)(p - p_dst_first);
}

// 0x2b61d0 CLzw::Decompress
void CLzw::Decompress(uint8 *p_src_first, uint32 src_len, uint8 *p_dst_first, uint32 *p_dst_len) {
	// locals in the PS2 build (incl. inlined callees):
	// uint8 *pTempBuffer[2];
	// uint32 uiWorkSize;
	// uint32 uiReadOffset;
	// uint uiCurrentBuffer;
	// uint uiNextBuffer;
	// struct READSTUFF bufferdata[2];
	// uint32 uiUnread;
	// size_t &__a;
	// size_t &__b;
	// unsigned long long copy_length;
	// uint32 uiStart;
	// uint __tmp;
  uint uVar1;
  uint8 *p_src_first_00;
  uint8 **ppuVar2;
  bool bVar3;
  uint32 *puVar4;
  uint8 *puVar5;
  uint32 uVar6;
  uint *puVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  uint8 auStack_1fb00 [64768];
  uint8 auStack_fe00 [64768];
  uint8 *pTempBuffer [2];
  READSTUFF bufferdata [2];
  uint32 uStack_c0;
  uint auStack_bc [2];
  uint auStack_b4 [3];
  uint auStack_a8 [3];
  uint uStack_9c;
  uint uStack_98;
  uint8 *puStack_94;
  uint8 *puStack_90;
  uint32 *puStack_8c;
  uint uiCurrentBuffer;
  uint *puStack_84;
  uint *puStack_80;
  uint8 **ppuStack_7c;
  
  auStack_b4[0] = src_len;
  puStack_94 = p_src_first;
  puStack_90 = p_dst_first;
  puStack_8c = p_dst_len;
  bVar3 = this->PrepareDecompress(p_src_first, src_len, p_dst_first, p_dst_len);
  if (bVar3) {
    pTempBuffer[0] = auStack_fe00;
    iVar9 = (int)((char *)(this->m_p_src) - (char *)(puStack_94));
    auStack_b4[0] = auStack_b4[0] - iVar9;
    pTempBuffer[1] = auStack_1fb00;
    auStack_bc[0] = auStack_b4[0];
    puVar4 = auStack_bc;
    if (0xfcff < auStack_b4[0]) {
      puVar4 = &uStack_c0;
    }
    uStack_c0 = 0xfd00;
    uVar6 = *puVar4;
    uiCurrentBuffer = 0;
    bufferdata[0].uiWorkSize = uVar6;
    memcpy(auStack_fe00,puStack_94 + iVar9,uVar6);
    bufferdata[0].src = pTempBuffer[0];
    bufferdata[0].src_max16 = pTempBuffer[0] + uVar6 + -0x20;
    bufferdata[0].src_post = pTempBuffer[0] + uVar6;
    iVar9 = iVar9 + 0xfce0;
    bufferdata[0].bFinal = auStack_b4[0] < 0xfd01;
    auStack_bc[1] = 0xfce0;
    puVar7 = auStack_b4;
    if (0xfcdf < auStack_b4[0]) {
      puVar7 = auStack_bc + 1;
    }
    auStack_b4[1] = 0xfd00;
    auStack_b4[0] = auStack_b4[0] - *puVar7;
    ppuStack_7c = &bufferdata[0].src_post;
    puStack_84 = &uStack_9c;
    puStack_80 = &uStack_98;
    uVar10 = 1;
    while( true ) {
      uStack_9c = 0xfd00;
      uStack_98 = auStack_b4[0];
      puVar7 = puStack_80;
      if (0xfcff < auStack_b4[0]) {
        puVar7 = puStack_84;
      }
      if (*puVar7 != 0) {
        memcpy(pTempBuffer[uVar10],puStack_94 + iVar9,*puVar7);
      }
      uVar1 = uiCurrentBuffer;
      bVar3 = bufferdata[uiCurrentBuffer].bFinal;
      puVar5 = bufferdata[uiCurrentBuffer].src_max16;
      p_src_first_00 = bufferdata[uiCurrentBuffer].src;
      uVar6 = bufferdata[uiCurrentBuffer].uiWorkSize;
      this->m_p_src_post = ppuStack_7c[uiCurrentBuffer * 5];
      this->m_p_src_max16 = puVar5;
      this->m_p_src = p_src_first_00;
      uVar6 = this->DecompressBlock(p_src_first_00, uVar6, puStack_90, puStack_8c, bVar3);
      if (bufferdata[uVar1].bFinal != false) break;
      memset(pTempBuffer[uiCurrentBuffer],0x37,0xfd00);
      ppuVar2 = ppuStack_7c;
      iVar8 = 0x20 - uVar6;
      auStack_a8[0] = auStack_b4[0] - iVar8;
      auStack_b4[2] = 0xfd00U - iVar8;
      puVar7 = auStack_a8;
      if (0xfd00U - iVar8 <= auStack_b4[0] - iVar8) {
        puVar7 = auStack_b4 + 2;
      }
      uVar1 = *puVar7;
      bufferdata[uVar10].uiWorkSize = uVar1;
      bufferdata[uVar10].src = pTempBuffer[uVar10] + iVar8;
      puVar5 = pTempBuffer[uVar10] + iVar8 + uVar1;
      ppuVar2[uVar10 * 5] = puVar5;
      bufferdata[uVar10].src_max16 = puVar5 + -0x20;
      bufferdata[uVar10].bFinal = auStack_b4[0] < 0xfd01;
      uVar1 = uiCurrentBuffer;
      if (auStack_b4[0] < 0xfd01) {
        auStack_b4[0] = 0;
        iVar9 = 0;
      }
      else {
        auStack_a8[2] = auStack_b4[0] - iVar8;
        auStack_a8[1] = 0xfce0;
        iVar9 = iVar9 + 0xfce0;
        puVar7 = auStack_a8 + 2;
        if (0xfcdf < auStack_b4[0] - iVar8) {
          puVar7 = auStack_a8 + 1;
        }
        auStack_b4[0] = auStack_b4[0] - *puVar7;
      }
      uiCurrentBuffer = uVar10;
      uVar10 = uVar1;
    }
  }
  return;
}

// 0x2b64f8 CLzw::PrepareDecompress
bool CLzw::PrepareDecompress(uint8 *p_src_first, uint32 src_len, uint8 *p_dst_first, uint32 *p_dst_len) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned char start_string_18_buf1[19];
	// unsigned int i;
	this->m_p_src_max16 = p_src_first + src_len - 0x20;
	this->m_cycle = 0;
	this->m_p_src = p_src_first + 0xc;
	this->m_p_dst = p_dst_first;
	this->m_p_src_post = p_src_first + src_len;
	uint32_t *hash = (uint32_t *)(((uintptr_t)(this->m_auiWorkBuffer + 3)) & ~(uintptr_t)3);
	this->m_hash = (uint8 **)hash;
	this->m_control = 1;
	this->m_literals = 0;
	if (*p_src_first == 1) {
		memcpy(p_dst_first, p_src_first + 0xc, src_len - 0xc);
		*p_dst_len = src_len - 0xc;
		return false;
	}
	for (uint i = 0; i < 0x1000; i++) hash[i] = LZW_START_STRING;
	return true;
}

// 0x2b6668 CLzw::DecompressBlock
uint32 CLzw::DecompressBlock(uint8 *p_src_first, uint32 src_len, uint8 *p_dst_first, uint32 *p_dst_len, bool bFinalBlock) {
	// locals in the PS2 build (incl. inlined callees):
	// uint8 *p;
	// unsigned int lenmt;
	// uint8 *p_ziv;
	// unsigned int index;
	// uint8 *r;
	uint32_t *hash = (uint32_t *)this->m_hash;
	for (;;) {
		uint8 *limit = bFinalBlock ? this->m_p_src_post : this->m_p_src_max16;
		if (limit <= this->m_p_src) break;
		uint control = this->m_control;
		if (control == 1) {
			uint8 *src = this->m_p_src;
			uint8 b0 = *src;
			this->m_p_src = src + 1;
			this->m_control = b0 | 0x10000;
			uint8 b1 = src[1];
			this->m_p_src = src + 2;
			this->m_control = b0 | 0x10000 | ((uint)b1 << 8);
			control = this->m_control;
		}
		uint8 *src = this->m_p_src;
		if ((control & 1) == 0) {
			uint8 *dst = this->m_p_dst;
			*dst = *src;
			this->m_p_src = src + 1;
			this->m_p_dst = dst + 1;
			this->m_literals = this->m_literals + 1;
			if (this->m_literals == 3) {
				uint cycle = this->m_cycle;
				lzw_hash_set(hash, ((((uint)dst[-2] << 8 ^ (uint)dst[-1] << 4 ^ (uint)*dst) * 0x9e5f) & 0xff0) + cycle, dst - 2, p_dst_first);
				this->m_cycle = (cycle + 1) & 0xf;
				this->m_literals = 2;
			}
		} else {
			uint8 b0 = *src;
			uint8 *dst = this->m_p_dst;
			this->m_p_src = src + 1;
			uint high = (b0 & 0xf0) << 4;
			uint low = src[1];
			this->m_p_src = src + 2;
			int count = (b0 & 0xf) - 1;
			uint8 *from = lzw_hash_get(hash, high | low, p_dst_first);
			*dst = *from;
			this->m_p_dst = dst + 1;
			dst[1] = from[1];
			this->m_p_dst = dst + 2;
			uint8 *next = from + 3;
			dst[2] = from[2];
			this->m_p_dst = dst + 3;
			if (count != -1) {
				do {
					uint8 *d = this->m_p_dst;
					count = count - 1;
					uint8 v = *next;
					next = next + 1;
					*d = v;
					this->m_p_dst = d + 1;
				} while (count != -1);
			}
			uint8 *start = dst - this->m_literals;
			if (this->m_literals != 0) {
				uint cycle = this->m_cycle;
				lzw_hash_set(hash, ((((uint)start[0] << 8 ^ (uint)start[1] << 4 ^ (uint)start[2]) * 0x9e5f) & 0xff0) + cycle, start, p_dst_first);
				uint cycle2 = (cycle + 1) & 0xf;
				this->m_cycle = cycle2;
				if (this->m_literals == 2) {
					lzw_hash_set(hash, ((((uint)start[1] << 8 ^ (uint)start[2] << 4 ^ (uint)start[3]) * 0x9e5f) & 0xff0) + cycle2, start + 1, p_dst_first);
					this->m_cycle = (cycle2 + 1) & 0xf;
				}
				this->m_literals = 0;
			}
			uint cycle = this->m_cycle;
			lzw_hash_set(hash, (high | (low & 0xfffffff0u)) + cycle, dst, p_dst_first);
			this->m_cycle = (cycle + 1) & 0xf;
		}
		this->m_control = this->m_control >> 1;
	}
	*p_dst_len = (uint32)(this->m_p_dst - p_dst_first);
	return (uint32)(this->m_p_src_post - this->m_p_src);
}

// 0x2b72d0 CLzw::CLzw
CLzw::CLzw() {
                    /* end of inlined section */
	// empty in original once C++ sets the vtables and runs base/member constructors and destructors itself
}

// 0x2b72d8 CLzw::~CLzw
CLzw::~CLzw() {
  return;
}

// 0x2b7300 CLzw::GetUnpackedSize
uint32 CLzw::GetUnpackedSize(uint8 *p_src_first) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 uiret;
  
  return *(uint32 *)(p_src_first + 4);
}

// 0x2b7320 CLzw::GetPackedSize
uint32 CLzw::GetPackedSize(uint8 *p_src_first) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 uiret;
  
  return *(uint32 *)(p_src_first + 8);
}

