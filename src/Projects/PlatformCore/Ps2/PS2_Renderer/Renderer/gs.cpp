// STATUS: PORTED (retest 2026-12-11: RESULT OK) untested: 0x333450 0x333c30 0x3342e0 0x334870 0x334a30 0x334d78 0x3353b0 (PS2 crashes on random input; reviewed vs asm)
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/gs.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/gs.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_hw.h"
#include "ps2_sdk.h"
#include "ps2_data.h"
#include <cstring>

// 64-bit GS register images (tGS_* bitfield structs) as raw words
static uint64 gsLd(const void *p) { uint64 v; memcpy(&v, p, 8); return v; }
static void gsSd(void *p, uint64 v) { memcpy(p, &v, 8); }
static uint32_t gsLw(const void *p) { uint32_t v; memcpy(&v, p, 4); return v; }
static void gsSw(void *p, uint32_t v) { memcpy(p, &v, 4); }

// the six display registers of displayRegisters[CSR.FIELD] (odd/even field set) to the GS, in the PS2's order
static void gsWriteDisplayRegs(const struct GSDisplayRegisters *regs) {
	dpl_hw_w64(0x12000080, gsLd(&regs->display1));   // DISPLAY1
	dpl_hw_w64(0x120000a0, gsLd(&regs->display2));   // DISPLAY2
	dpl_hw_w64(0x12000070, gsLd(&regs->dispfb1));    // DISPFB1
	dpl_hw_w64(0x12000090, gsLd(&regs->dispfb2));    // DISPFB2
	dpl_hw_w64(0x12000000, gsLd(&regs->pmode));      // PMODE
	dpl_hw_w64(0x12000020, gsLd(&regs->smode2));     // SMODE2
}

static void gsSetAD(union A_D *ad, uint64 data, uint64 addr) {
	ad->_anon0.data = data;
	ad->_anon0.addr = addr;
}
static uint128 gsTag(uint64 lo, uint64 hi) {
	return ((uint128)hi << 64) | (uint128)lo;
}
static uint64 gsFloatHigh(float f) { // float in the upper 32 bits (Q of RGBAQ)
	uint32_t b;
	memcpy(&b, &f, 4);
	return (uint64)b << 32;
}
// divu: division by zero leaves LO = -1 on the EE
static unsigned int gsDivu(unsigned int a, unsigned int b) {
	return b == 0 ? 0xffffffffu : a / b;
}
static const uint64 gsTex0Bits = 0x28000000ull | 0x280000000ull | 0x400000000ull;
// 20 full-screen textured strips: uv offset by half a texel (8 in 1/16 units)
static void gsTexturedStrips(struct UncolouredTexturedSpriteRegs *sprite, unsigned int width16, unsigned int height16) {
	uint64 vBottom = (uint64)((height16 + 8) & 0xffff) << 16;
	uint64 yBottom = (uint64)(height16 & 0xffff) << 16;
	for (unsigned int i = 0; i < 20; i++) {
		unsigned int x0 = (i * width16) / 20;
		unsigned int x1 = ((i + 1) * width16) / 20;
		gsSetAD(&sprite[i].vertex[0].uv, (uint64)((x0 + 8) & 0xffff) | 0x80000, 3);
		gsSetAD(&sprite[i].vertex[0].xyz, (uint64)(x0 & 0xffff), 5);
		gsSetAD(&sprite[i].vertex[1].uv, (uint64)((x1 + 8) & 0xffff) | vBottom, 3);
		gsSetAD(&sprite[i].vertex[1].xyz, (uint64)(x1 & 0xffff) | yBottom, 5);
	}
}

static uint64 gsScreenScissor(unsigned int width, unsigned int height) {
	return ((uint64)(int64_t)(int32_t)(width - 1) << 16) | ((uint64)(height - 1) << 48);
}
static uint64 gsCentreOffset(unsigned int width, unsigned int height) {
	uint32_t x = (0x800 - (width >> 1)) << 4;
	uint32_t y = (0x800 - (height >> 1)) << 4;
	return (uint64)(int64_t)(int32_t)x | ((uint64)y << 32);
}

// 0x333198 GSInitPacket::init
void GSInitPacket::init() {
	// locals in the PS2 build (incl. inlined callees):
	// uint64 tag;
	// uint64 low;
	this->tag_m = gsTag(0x1000000000008016ull, 0xe);
	gsSetAD(&this->alpha2, 0x8000000062ull, 0x43);
	gsSetAD(&this->clamp1, 0, 0x08);
	gsSetAD(&this->clamp2, 0, 0x09);
	gsSetAD(&this->colclamp, 1, 0x46);
	gsSetAD(&this->dimx, 0x6475203175643120ull, 0x44);
	gsSetAD(&this->dthe, 1, 0x45);
	gsSetAD(&this->fba1, 0, 0x4a);
	gsSetAD(&this->fba2, 0, 0x4b);
	unsigned int width = screenWidth_g;
	gsSetAD(&this->frame1, (uint64)(gsPrivate_g.frameBufferAddr >> 11) | ((uint64)(width >> 6) << 16) | 0xa000000, 0x4c);
	unsigned int height = screenHeight_g;
	gsSetAD(&this->frame2, (uint64)(gsPrivate_g.frameBufferAddr >> 11) | ((uint64)(width >> 6) << 16) | 0xa000000, 0x4d);
	gsSetAD(&this->pabe, 0, 0x49);
	gsSetAD(&this->scanmsk, 0, 0x22);
	gsSetAD(&this->scissor1, gsScreenScissor(width, height), 0x40);
	gsSetAD(&this->prmodecont, 1, 0x1a);
	gsSetAD(&this->scissor2, 0x1ff000001ff0000ull, 0x41);
	gsSetAD(&this->test1, 0x5360d, 0x47);
	gsSetAD(&this->test2, 0x30000, 0x48);
	gsSetAD(&this->xyoffset1, gsCentreOffset(width, height), 0x18);
	gsSetAD(&this->xyoffset2, 0, 0x19);
	gsSetAD(&this->zbuf1, (uint64)(gsPrivate_g.zBufferAddr >> 11) | 0x1000000, 0x4e);
	gsSetAD(&this->trxpos, 0, 0x51);
	gsSetAD(&this->zbuf2, (uint64)(gsPrivate_g.zBufferAddr >> 11) | 0x1000000 | 0x100000000ull, 0x4f);
}

// 0x333450 ClearScreenPacket::init
void ClearScreenPacket::init() {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int clearSize;
	// uint64 tag;
	// uint64 low;
	// unsigned int i;
	unsigned int width = screenWidth_g;
	// clear frame + lighting buffer as one tall frame of the screen width
	unsigned int clearHeight = gsDivu(gsPrivate_g.frameBufferSize + gsPrivate_g.lightingBufferSize, width);
	this->tag_m = gsTag(0x1000000000008036ull, 0xe);
	gsSetAD(&this->test, 0x30000, 0x47);
	gsSetAD(&this->frame, (uint64)(gsPrivate_g.frameBufferAddr >> 11) | ((uint64)(width >> 6) << 16), 0x4c);
	gsSetAD(&this->zbuf, (uint64)(gsPrivate_g.zBufferAddr >> 11), 0x4e);
	gsSetAD(&this->xyoffset, 0, 0x18);
	gsSetAD(&this->dthe, 0, 0x45);
	gsSetAD(&this->fba, 0, 0x4a);
	gsSetAD(&this->prim, 0x106, 0);
	gsSetAD(&this->rgba, gsFloatHigh(1.0f), 1);
	gsSetAD(&this->scissor, ((uint64)(int64_t)(int32_t)(width - 1) << 16) | ((uint64)(clearHeight - 1) << 48), 0x40);
	uint64 bottom = (uint64)((clearHeight << 4) & 0xffff) << 16;
	unsigned int width16 = width << 4;
	for (unsigned int i = 0; i < 20; i++) {
		gsSetAD(&this->sprite[i].vertex[0].xyz, (uint64)((i * width16) / 20 & 0xffff), 5);
		gsSetAD(&this->sprite[i].vertex[1].xyz, (uint64)(((i + 1) * width16) / 20 & 0xffff) | bottom, 5);
	}
	width = screenWidth_g;
	gsSetAD(&this->frameRestore, (uint64)(gsPrivate_g.frameBufferAddr >> 11) | ((uint64)(width >> 6) << 16) | 0xa000000, 0x4c);
	unsigned int height = screenHeight_g;
	gsSetAD(&this->zbufRestore, (uint64)(gsPrivate_g.zBufferAddr >> 11) | 0x1000000, 0x4e);
	gsSetAD(&this->scissorRestore, gsScreenScissor(width, height), 0x40);
	gsSetAD(&this->fbaRestore, 0, 0x4a);
	gsSetAD(&this->xyoffsetRestore, gsCentreOffset(width, height), 0x18);
}

// 0x3336d0 ClearVRAMPacket::init
void ClearVRAMPacket::init() {
	// locals in the PS2 build (incl. inlined callees):
	// uint64 tag;
	// uint64 low;
	this->tag_m = gsTag(0x1000000000008010ull, 0xe);
	gsSetAD(&this->fba, 0, 0x4a);
	gsSetAD(&this->pabe, 0, 0x49);
	gsSetAD(&this->prmodecont, 1, 0x1a);
	gsSetAD(&this->scanmsk, 0, 0x22);
	gsSetAD(&this->dthe, 0, 0x45);
	gsSetAD(&this->zbuf, (uint64)(gsPrivate_g.zBufferAddr >> 11) | 0x1000000 | 0x100000000ull, 0x4e);
	gsSetAD(&this->test, 0x30000, 0x47);
	gsSetAD(&this->xyoffset, 0, 0x18);
	gsSetAD(&this->frame, 0x100000, 0x4c);
	gsSetAD(&this->scissor, 0x3ff000003ff0000ull, 0x40);
	gsSetAD(&this->prim, 0x106, 0);
	gsSetAD(&this->rgba, gsFloatHigh(1.0f), 1);
	gsSetAD(&this->sprite.vertex[0].xyz, 0, 5);
	gsSetAD(&this->sprite.vertex[1].xyz, 0x40004000, 5);
	gsSetAD(&this->finish, 0, 0x61);
	gsSetAD(&this->signal, 0, 0x60);
}

// 0x333860 CopyScreenPacket::init
void CopyScreenPacket::init() {
	// locals in the PS2 build (incl. inlined callees):
	// uint64 tag;
	// uint64 low;
	// unsigned int i;
	// int screenX;
	// int displayX;
	// int u;
	// int x;
	// int v;
	unsigned int width = screenWidth_g;
	unsigned int height = screenHeight_g;
	this->tag_m = gsTag(0x1000000000008064ull, 0xe);
	gsSetAD(&this->scissor1, gsScreenScissor(width, height), 0x40);
	gsSetAD(&this->colclamp, 1, 0x46);
	gsSetAD(&this->clamp, 0, 0x08);
	gsSetAD(&this->xyoffset, 0, 0x18);
	gsSetAD(&this->dthe, 1, 0x45);
	gsSetAD(&this->dimx, 0x213465713025746ull, 0x44);
	gsSetAD(&this->tex1, 1, 0x14);
	gsSetAD(&this->texflush, 0, 0x3f);
	gsSetAD(&this->frame, (uint64)(gsPrivate_g.displayBufferAddr >> 11) | ((uint64)(gsPrivate_g.displayWidth >> 6) << 16) | 0xa000000, 0x4c);
	gsSetAD(&this->alpha, 0x8000000064ull, 0x42);
	gsSetAD(&this->test, 0x30000, 0x47);
	gsSetAD(&this->zbuf, (uint64)(gsPrivate_g.zBufferAddr >> 11), 0x4e);
	gsSetAD(&this->tex0, (uint64)(gsPrivate_g.frameBufferAddr >> 6) | ((uint64)(width >> 6) << 14) | gsTex0Bits, 6);
	gsSetAD(&this->prim, 0x156, 0);
	gsSetAD(&this->rgba, gsFloatHigh(1.0f) | 0x80808080u, 1);
	// sample the render target, write the display buffer
	unsigned int width16 = width << 4;
	for (unsigned int i = 0; i < 20; i++) {
		unsigned int u0 = i * (width16 / 20);
		unsigned int du = width16 / 20;
		unsigned int dx = (gsPrivate_g.displayWidth << 4) / 20;
		unsigned int x0 = i * dx;
		gsSetAD(&this->sprite[i].vertex[0].uv, (uint64)((u0 + 8) & 0xffff) | 0x80000, 3);
		gsSetAD(&this->sprite[i].vertex[0].xyz, (uint64)(x0 & 0xffff), 5);
		gsSetAD(&this->sprite[i].vertex[1].uv,
		        (uint64)((u0 + du + 8) & 0xffff) | ((uint64)(((gsPrivate_g.displayHeight << 4) + 8) & 0xffff) << 16), 3);
		gsSetAD(&this->sprite[i].vertex[1].xyz,
		        (uint64)((x0 + dx) & 0xffff) | ((uint64)((gsPrivate_g.displayHeight << 4) & 0xffff) << 16), 5);
	}
	scanmsk_g = 1 - scanmsk_g;
	gsSetAD(&this->clampRestore, 0, 0x08);
	width = screenWidth_g;
	height = screenHeight_g;
	gsSetAD(&this->frameRestore, (uint64)(gsPrivate_g.frameBufferAddr >> 11) | ((uint64)(width >> 6) << 16) | 0xa000000, 0x4c);
	gsSetAD(&this->signal, 0, 0x60);
	gsSetAD(&this->xyoffsetRestore, gsCentreOffset(width, height), 0x18);
	gsSetAD(&this->finish, 0, 0x61);
}

// 0x333c30 LightingPacket::init
void LightingPacket::init() {
	// locals in the PS2 build (incl. inlined callees):
	// uint64 tag;
	// uint64 low;
	// unsigned int i;
	// int u;
	// int v;
	this->tag_m = gsTag(0x1000000000008109ull, 0xe);
	gsSetAD(&this->scissor1, gsScreenScissor(screenWidth_g, screenHeight_g), 0x40);
	if (whichBuffer_g == 1) gsSetAD(&this->alpha, 0x800000006aull, 0x42);
	else if (whichBuffer_g == 2) gsSetAD(&this->alpha, 0x80000000a8ull, 0x42);
	else gsSetAD(&this->alpha, 0x8000000068ull, 0x42);
	gsSetAD(&this->fba, 0, 0x4a);
	gsSetAD(&this->colclamp, 1, 0x46);
	gsSetAD(&this->test, 0x31001, 0x47);
	gsSetAD(&this->xyoffset, 0, 0x18);
	gsSetAD(&this->dthe, 1, 0x45);
	gsSetAD(&this->dimx, 0x3232101032321010ull, 0x44);
	// modulate the frame buffer by the lighting buffer
	unsigned int width = screenWidth_g;
	gsSetAD(&this->applyLighting.frame,
	        (uint64)(gsPrivate_g.frameBufferAddr >> 11) | ((uint64)(gsPrivate_g.displayWidth >> 6) << 16) | 0xa000000, 0x4c);
	gsSetAD(&this->applyLighting.tex1, 1, 0x14);
	gsSetAD(&this->applyLighting.tex0,
	        (uint64)(gsPrivate_g.lightingBufferAddr >> 6) | ((uint64)(width >> 6) << 14) | 0xa00000 | gsTex0Bits, 6);
	gsSetAD(&this->applyLighting.prim, 0x156, 0);
	gsSetAD(&this->applyLighting.rgba, gsFloatHigh(1.0f) | 0x808080, 1);
	gsTexturedStrips(this->applyLighting.sprite, width << 4, screenHeight_g << 4);
	// copy the frame into texture buffer 0
	gsSetAD(&this->copyFrame.frame,
	        (uint64)(gsPrivate_g.textureBufferAddr[0][0] >> 11) | ((uint64)(gsPrivate_g.displayWidth >> 6) << 16) | 0xa000000, 0x4c);
	width = screenWidth_g;
	gsSetAD(&this->copyFrame.tex0,
	        (uint64)(gsPrivate_g.frameBufferAddr >> 6) | ((uint64)(width >> 6) << 14) | 0xa00000 | gsTex0Bits, 6);
	gsSetAD(&this->copyFrame.dthe, 0, 0x45);
	gsSetAD(&this->copyFrame.prim, 0x116, 0);
	gsSetAD(&this->copyFrame.rgba, gsFloatHigh(1.0f) | 0x808080, 1);
	gsTexturedStrips(this->copyFrame.sprite, width << 4, screenHeight_g << 4);
	// and back again
	gsSetAD(&this->copyFrameBack.frame,
	        (uint64)(gsPrivate_g.frameBufferAddr >> 11) | ((uint64)(gsPrivate_g.displayWidth >> 6) << 16), 0x4c);
	width = screenWidth_g;
	gsSetAD(&this->copyFrameBack.tex0,
	        (uint64)(gsPrivate_g.textureBufferAddr[0][0] >> 6) | ((uint64)(width >> 6) << 14) | 0xa00000 | gsTex0Bits, 6);
	gsSetAD(&this->copyFrameBack.dthe, 0, 0x45);
	gsSetAD(&this->copyFrameBack.prim, 0x116, 0);
	gsSetAD(&this->copyFrameBack.rgba, gsFloatHigh(1.0f) | 0x808080, 1);
	gsTexturedStrips(this->copyFrameBack.sprite, width << 4, screenHeight_g << 4);
	width = screenWidth_g;
	unsigned int height = screenHeight_g;
	gsSetAD(&this->xyoffsetRestore, gsCentreOffset(width, height), 0x18);
	gsSetAD(&this->frameRestore, (uint64)(gsPrivate_g.frameBufferAddr >> 11) | ((uint64)(width >> 6) << 16), 0x4c);
}

// 0x3342e0 PreLightingPacket::init
void PreLightingPacket::init() {
	// locals in the PS2 build (incl. inlined callees):
	// uint64 tag;
	// uint64 low;
	// unsigned int i;
	// int u;
	// int v;
	unsigned int width = screenWidth_g;
	unsigned int height = screenHeight_g;
	this->tag_m = gsTag(0x10000000000080deull, 0xe);
	gsSetAD(&this->scissor1, gsScreenScissor(width, height), 0x40);
	gsSetAD(&this->alpha, 0x8000000068ull, 0x42);
	gsSetAD(&this->colclamp, 1, 0x46);
	gsSetAD(&this->test, 0x31001, 0x47);
	gsSetAD(&this->xyoffset, 0, 0x18);
	gsSetAD(&this->dimx, 0x213465713025746ull, 0x44);
	gsSetAD(&this->dthe, 1, 0x45);
	// copy the frame into texture buffer 0
	gsSetAD(&this->copyFrame.frame,
	        (uint64)(gsPrivate_g.textureBufferAddr[0][0] >> 11) | ((uint64)(gsPrivate_g.displayWidth >> 6) << 16) | 0xa000000, 0x4c);
	gsSetAD(&this->copyFrame.dthe, 1, 0x45);
	gsSetAD(&this->copyFrame.tex0, (uint64)(gsPrivate_g.frameBufferAddr >> 6) | ((uint64)(width >> 6) << 14) | gsTex0Bits, 6);
	gsSetAD(&this->copyFrame.prim, 0x116, 0);
	gsSetAD(&this->copyFrame.rgba, gsFloatHigh(1.0f) | 0x808080, 1);
	gsTexturedStrips(this->copyFrame.sprite, width << 4, height << 4);
	// and back again
	gsSetAD(&this->copyFrameBack.frame,
	        (uint64)(gsPrivate_g.frameBufferAddr >> 11) | ((uint64)(gsPrivate_g.displayWidth >> 6) << 16) | 0xa000000, 0x4c);
	width = screenWidth_g;
	gsSetAD(&this->copyFrameBack.tex0,
	        (uint64)(gsPrivate_g.textureBufferAddr[0][0] >> 6) | ((uint64)(width >> 6) << 14) | 0xa00000 | gsTex0Bits, 6);
	gsSetAD(&this->copyFrameBack.dthe, 0, 0x45);
	gsSetAD(&this->copyFrameBack.prim, 0x116, 0);
	gsSetAD(&this->copyFrameBack.rgba, gsFloatHigh(1.0f) | 0x808080, 1);
	gsTexturedStrips(this->copyFrameBack.sprite, width << 4, screenHeight_g << 4);
	// clear the lighting buffer to 0
	gsSetAD(&this->clearLighting.frame,
	        (uint64)(gsPrivate_g.lightingBufferAddr >> 11) | ((uint64)(gsPrivate_g.displayWidth >> 6) << 16) | 0xa000000, 0x4c);
	gsSetAD(&this->clearLighting.prim, 6, 0);
	gsSetAD(&this->clearLighting.rgba, gsFloatHigh(1.0f), 1);
	{
		uint64 bottom = (uint64)((screenHeight_g << 4) & 0xffff) << 16;
		unsigned int width16 = screenWidth_g << 4;
		for (unsigned int i = 0; i < 20; i++) {
			gsSetAD(&this->clearLighting.sprite[i].vertex[0].xyz, (uint64)((i * width16) / 20 & 0xffff), 5);
			gsSetAD(&this->clearLighting.sprite[i].vertex[1].xyz, (uint64)(((i + 1) * width16) / 20 & 0xffff) | bottom, 5);
		}
	}
	width = screenWidth_g;
	height = screenHeight_g;
	gsSetAD(&this->xyoffsetRestore, gsCentreOffset(width, height), 0x18);
	gsSetAD(&this->frameRestore, (uint64)(gsPrivate_g.frameBufferAddr >> 11) | ((uint64)(width >> 6) << 16), 0x4c);
}

// 0x334870 sendToGS
void sendToGS(struct GifPacket *packet) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 endTime;
	// uint32 timeout;
	// unsigned int flg;
	// unsigned int nloop;
	// unsigned int nreg;
	// PS2 order (asm 0x334884-0x3348b0): Count, first D2_CHCR read, Count (= now), then the wait loop
	uint32_t startTime = AP_COP0_COUNT();
	uint32_t chcr = dpl_hw_r32(0x1000a000);
	uint32_t now = AP_COP0_COUNT();
	if ((chcr & 0x100) != 0) {
		while ((dpl_hw_r32(0x1000a000) & 0x100) != 0) {   // D2_CHCR.STR: wait for the GIF channel
		}
	}
	dpl_hw_w64(0x12001000, 1);                          // CSR: clear SIGNAL/FINISH
	// GifPacket::getSizeInQW (inlined)
	uint64 tag = (uint64)packet->tag_m;
	unsigned int flg = (unsigned int)(tag >> 58) & 1;
	unsigned int nloop = (unsigned int)tag & 0x7fff;
	unsigned int nreg = (unsigned int)(tag >> 60);
	if (nreg == 0) nreg = 16;
	unsigned int size;
	if (flg == 0) size = nloop * nreg + 1;
	else if (flg == 1) size = ((nloop * nreg) >> 1) + 1;
	else size = 0;
	dpl_hw_w32(0x1000a020, size);                       // D2_QWC
	dpl_hw_w32(0x1000a010, dpl_word32(packet));         // D2_MADR
	dpl_hw_w32(0x1000a000, 0x101);                      // D2_CHCR: start
	const uint32_t timeout = 1000000;
	if ((dpl_hw_r64(0x12001000) & 1) == 0 && now - startTime < timeout) {
		for (;;) {   // wait for CSR.FINISH, or the timeout
			now = AP_COP0_COUNT();
			bool inTime = now - startTime < timeout;
			if ((dpl_hw_r64(0x12001000) & 1) != 0) break;
			if (!inTime) break;
		}
	}
	if (timeout < now - startTime && enableTimeoutTrigger_g) {
		TRIGGER_PA();
		dpl_hw_w64(0x12001000, 1);
		return;
	}
	dpl_hw_w64(0x12001000, 1);
	while ((dpl_hw_r32(0x1000a000) & 0x100) != 0) {
	}
}

// 0x334a30 setDisplayRegs
void setDisplayRegs() {
	// locals in the PS2 build (incl. inlined callees):
	// struct sceGsDispEnv gsDispEnv;
	struct sceGsDispEnv gsDispEnv;
	if (renderer_g->displayMode_m == 2) {
		sceGsSetDefDispEnv(&gsDispEnv, 10, (short)gsPrivate_g.displayWidth, (short)gsPrivate_g.displayHeight, 0, 0);
	} else {   // interlaced: half height
		sceGsSetDefDispEnv(&gsDispEnv, 10, (short)gsPrivate_g.displayWidth, (short)((int32_t)(gsPrivate_g.displayHeight << 15) >> 16), 0, 0);
	}
	uint64 display = gsLd(&gsDispEnv.display);
	unsigned int dx = (unsigned int)display & 0xfff;
	unsigned int dy = (unsigned int)((int64_t)(display << 20) >> 32) & 0x7ff;
	gsPrivate_g.xOffsetBase1 = (int)dx;
	gsPrivate_g.yOffsetBase1 = (int)dy;
	gsPrivate_g.xOffsetBase0 = (int)dx;
	gsPrivate_g.yOffsetBase0 = (int)dy;
	struct GSDisplayRegisters *regs = &gsPrivate_g.displayRegisters[0];
	gsSd(&regs->dispfb1, gsLd(&gsDispEnv.dispfb));
	gsSd(&regs->dispfb2, gsLd(&gsDispEnv.dispfb));
	gsSd(&regs->display1, gsLd(&gsDispEnv.display));
	gsSd(&regs->display2, gsLd(&gsDispEnv.display));
	gsSd(&regs->pmode, gsLd(&gsDispEnv.pmode));
	gsSd(&regs->smode2, gsLd(&gsDispEnv.smode2));
	uint64 display1 = gsLd(&regs->display1);
	uint64 fbp = (gsPrivate_g.displayBufferAddr >> 11) & 0x1ff;
	uint64 pmode = (gsLd(&regs->pmode) | 1 | 2 | 0x20) & ~(uint64)0x80;   // EN1 | EN2 | MMOD, AMOD = 0
	uint64 dh = (uint64)((((unsigned int)(display1 >> 44) & 0x7ff) - 1) & 0x7ff) << 44;
	uint64 dispfb1 = (((gsLd(&regs->dispfb1) & ~(uint64)0x1ff) | fbp) & 0xffc007ffffffffffull) | 0x80000000000ull;   // DBY = 1
	uint64 dispfb2 = ((gsLd(&regs->dispfb2) & ~(uint64)0x1ff) | fbp) & 0xffc007ffffffffffull;
	display1 = (display1 & 0xff800fffffffffffull) | dh;
	dispfb2 &= 0xfffff800ffffffffull;   // DBX = 0
	dispfb1 &= 0xfffff800ffffffffull;
	uint64 smode2 = gsLd(&regs->smode2) & ~(uint64)2;   // FFMD = 0
	gsSd(&regs->pmode, pmode);
	gsPrivate_g.xOffsetBase1 = gsPrivate_g.xOffsetBase1 + 1;
	((uint8 *)&regs->pmode)[1] = 0x80;   // ALP
	gsSd(&regs->smode2, smode2);
	gsSd(&regs->dispfb1, dispfb1);
	gsSd(&regs->dispfb2, dispfb2);
	gsSd(&regs->display1, display1);
	gsPrivate_g.displayRegisters[1] = gsPrivate_g.displayRegisters[0];
	unsigned int field = (unsigned int)(dpl_hw_r64(0x12001000) >> 13) & 1;   // CSR.FIELD
	gsWriteDisplayRegs(&gsPrivate_g.displayRegisters[field]);
	dpl_hw_w32(0x10003010, 4);   // GIF_MODE: IMT
}

// 0x334d78 initGS
void initGS(struct PS2Renderer *renderer) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int y;
	// unsigned int i;
	// uint64 tag;
	// uint64 low;
	sceGsResetPath();
	sceDmaReset(1);
	unsigned int screenPixels = screenWidth_g * (((screenHeight_g + 0x3f) >> 6) << 6);
	unsigned int displayPixels = displayWidth_g * (((displayHeight_g + 0x3f) >> 6) << 6);
	unsigned int displayBufferSize = (((displayPixels >> 1) + 0x7ff) >> 11) << 11;
	unsigned int frameBufferSize = (((screenPixels >> 1) + 0x7ff) >> 11) << 11;
	unsigned int lightingBufferAddr = displayBufferSize + frameBufferSize;
	gsPrivate_g.zBufferSize = ((screenPixels + 0x7ff) >> 11) << 11;
	gsPrivate_g.zBufferAddr = lightingBufferAddr + frameBufferSize;
	gsPrivate_g.renderTargetHeight = 0x100;
	gsPrivate_g.displayWidth = displayWidth_g;
	gsPrivate_g.displayHeight = displayHeight_g;
	gsPrivate_g.renderTargetWidth = 0x100;
	gsPrivate_g.zShotTempBuffer = nullptr;
	gsPrivate_g.displayBufferSize = displayBufferSize;
	gsPrivate_g.renderTargetBufferSize = 0;
	gsPrivate_g.frameBufferSize = frameBufferSize;
	gsPrivate_g.lightingBufferSize = frameBufferSize;
	gsPrivate_g.displayBufferAddr = 0;
	gsPrivate_g.renderTargetBufferAddr = displayBufferSize;
	gsPrivate_g.frameBufferAddr = displayBufferSize;
	gsPrivate_g.lightingBufferAddr = lightingBufferAddr;
	for (unsigned int i = 0; i < 0x5b; i++) {
		gsPrivate_g.textureBufferSizeInWords[i][0] = 0x38000;
		gsPrivate_g.textureBufferSizeInWords[i][1] = 0x50000;
		gsPrivate_g.textureBufferAddr[i][0] = gsPrivate_g.zBufferAddr + gsPrivate_g.zBufferSize;
		gsPrivate_g.textureBufferAddr[i][1] = gsPrivate_g.lightingBufferAddr + gsPrivate_g.lightingBufferSize;
	}
	gsPrivate_g.vsyncCounter = 0;
	gsPrivate_g.renderer = renderer;
	gsPrivate_g.xOffset = 0;
	gsPrivate_g.yOffset = 0;
	gsPrivate_g.backgroundRed = 0;
	gsPrivate_g.backgroundGreen = 0;
	gsPrivate_g.backgroundBlue = 0;
	int mode = (int)renderer->displayMode_m;
	if (mode == 1) sceGsResetGraph(0, 1, 3, 1);          // PAL, interlaced, field
	else if (mode == 0) sceGsResetGraph(0, 1, 2, 1);     // NTSC
	else if (mode == 2) sceGsResetGraph(0, 0, 0x50, 1);  // 480p
	setDisplayRegs();
	gsPrivate_g.vsyncHandlerID = AddIntcHandler(2, vsyncHandler, 0);   // INTC_VBLANK_S
	EnableIntc(2);
	// GrabVRAMRegs: a GS->host transfer of the display buffer
	struct GrabVRAMRegs *grab = &gsPrivate_g.grabVRAM;
	uint64 bitbltbuf = (uint64)(gsPrivate_g.displayBufferAddr >> 6) | ((uint64)(gsPrivate_g.displayWidth >> 6) << 16) | 0xa000000;
	uint64 trxreg = (uint64)gsPrivate_g.displayWidth | ((uint64)gsPrivate_g.displayHeight << 32);
	grab->direct = 0x50000006;
	grab->giftag = gsTag(0x1000000000008005ull, 0xe);
	grab->finish.a_d = gsTag(1, 0x61);
	grab->bitbltbuf.a_d = gsTag(bitbltbuf, 0x50);
	grab->trxpos.a_d = gsTag(0, 0x51);
	grab->trxreg.a_d = gsTag(trxreg, 0x52);
	grab->trxdir.a_d = gsTag(1, 0x53);
	grab->flusha = 0x13000000;
	grab->nop[0] = 0;
	grab->nop[1] = 0;
	gsPrivate_g.clearScreen.init();
	gsPrivate_g.copyScreen.init();
	gsPrivate_g.initGS.init();
	gsPrivate_g.clearVRAM.init();
	gsPrivate_g.lighting.init();
	gsPrivate_g.preLighting.init();
	FlushCache(0);
	sendToGS((struct GifPacket *)&gsPrivate_g.clearVRAM);
}

// 0x335070 vsyncHandler
int vsyncHandler(int cause) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 now;
	uint32 now = AP_COP0_COUNT();
	inInterrupt_g = true;
	if (3000000 < now - lastVSyncTime_g) {   // skip a spurious second interrupt
		gsPrivate_g.renderer->vsyncHandler();
		uint64 csr = dpl_hw_r64(0x12001000);
		uint64 fbp = (gsPrivate_g.displayBufferAddr >> 11) & 0x1ff;
		struct GSDisplayRegisters *regs = gsPrivate_g.displayRegisters;
		gsSd(&regs[0].dispfb1, (gsLd(&regs[0].dispfb1) & ~(uint64)0x1ff) | fbp);
		gsSd(&regs[0].dispfb2, (gsLd(&regs[0].dispfb2) & ~(uint64)0x1ff) | fbp);
		gsSd(&regs[1].dispfb1, (gsLd(&regs[1].dispfb1) & ~(uint64)0x1ff) | fbp);
		gsSd(&regs[1].dispfb2, (gsLd(&regs[1].dispfb2) & ~(uint64)0x1ff) | fbp);
		struct GSDisplayRegisters *field = &regs[(csr >> 13) & 1];   // CSR.FIELD
		uint32_t display2 = gsLw(&field->display2);
		uint32_t display1 = (gsLw(&field->display1) & 0xfffff000) | ((uint32_t)(gsPrivate_g.xOffsetBase0 + gsPrivate_g.xOffset) & 0xfff);
		gsSw(&field->display1, display1);
		gsSw(&field->display1, (display1 & 0xff800fff) | (((uint32_t)(gsPrivate_g.yOffsetBase0 + gsPrivate_g.yOffset) & 0x7ff) << 12));
		display2 = (display2 & 0xfffff000) | ((uint32_t)(gsPrivate_g.xOffsetBase1 + gsPrivate_g.xOffset) & 0xfff);
		gsSw(&field->display2, display2);
		gsSw(&field->display2, (display2 & 0xff800fff) | (((uint32_t)(gsPrivate_g.yOffsetBase1 + gsPrivate_g.yOffset) & 0x7ff) << 12));
		gsWriteDisplayRegs(field);
		inInterrupt_g = false;
	}
	lastVSyncTime_g = now;
	dpl_hw_sync();
	EI();
	return 0;
}

// 0x335278 getFullDIMX
uint64 getFullDIMX() {
  return 0x213465713025746;
}

// 0x3352a0 getHalfDIMX
uint64 getHalfDIMX() {
  return 0x3232101032321010;
}

// 0x3352c8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.

// 0x335318 GifPacket::getSizeInQW
unsigned int GifPacket::getSizeInQW() {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int nreg;
	// unsigned int nloop;
	// unsigned int flg;
	uint64 tag = (uint64)this->tag_m;
	unsigned int flg = (unsigned int)(tag >> 58) & 1;
	unsigned int nloop = (unsigned int)tag & 0x7fff;
	unsigned int nreg = (unsigned int)(tag >> 60);
	if (nreg == 0) nreg = 16;
	if (flg == 0) return nloop * nreg + 1;           // PACKED: one qword per register
	if (flg == 1) return ((nloop * nreg) >> 1) + 1;  // REGLIST: two registers per qword
	return 0;
}

// 0x335378 removeGSInterrupts
void removeGSInterrupts() {
	RemoveIntcHandler(2, gsPrivate_g.vsyncHandlerID);
	DisableIntc(2);
}

// 0x3353a8 reinitGS
void reinitGS() {
  return;
}

// 0x3353b0 copyToDisplayBuffer
void copyToDisplayBuffer() {
  sendToGS((GifPacket *)&gsPrivate_g.copyScreen);
  gsPrivate_g.gotNewDisplay = true;
  return;
}

// 0x3353e8 getTextureBufferSizeInWords
unsigned int getTextureBufferSizeInWords(unsigned int bin) {
  return gsPrivate_g.textureBufferSizeInWords[bin][gsPrivate_g.movieMode];
}

// 0x335410 getTextureBufferAddress
unsigned int getTextureBufferAddress(unsigned int bin) {
	// 32-bit address arithmetic on the PS2: the index wraps like a signed int
	int32_t index = (int32_t)(bin * 2 + gsPrivate_g.movieMode);
	return (&gsPrivate_g.textureBufferAddr[0][0])[index];
}

// 0x335438 setGSMovieMode
void setGSMovieMode(bool movieMode) {
  gsPrivate_g.movieMode = movieMode;
  return;
}

// 0x335448 reserveVram
unsigned int reserveVram(unsigned int bin, unsigned int numWords) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int result;
  unsigned int uVar1;
  unsigned int *puVar2;
  unsigned int *puVar3;
  
  uVar1 = gsPrivate_g.textureBufferAddr[bin][0];
  puVar3 = gsPrivate_g.textureBufferAddr[bin] + 1;
  puVar2 = gsPrivate_g.textureBufferSizeInWords[bin] + 1;
  gsPrivate_g.textureBufferAddr[bin][0] = uVar1 + numWords;
  *puVar3 = *puVar3 + numWords;
  gsPrivate_g.textureBufferSizeInWords[bin][0] =
       gsPrivate_g.textureBufferSizeInWords[bin][0] - numWords;
  *puVar2 = *puVar2 - numWords;
  return uVar1;
}

// 0x3354a8 getFrameBufferAddress
unsigned int getFrameBufferAddress() {
  return gsPrivate_g.frameBufferAddr;
}

// 0x3354b8 getZBufferAddress
unsigned int getZBufferAddress() {
  return gsPrivate_g.zBufferAddr;
}

// 0x3354c8 getLightingBufferAddress
unsigned int getLightingBufferAddress() {
  return gsPrivate_g.lightingBufferAddr;
}

// 0x3354d8 getDisplayBufferAddress
unsigned int getDisplayBufferAddress() {
  return gsPrivate_g.displayBufferAddr;
}

// 0x3354e8 getInitGSPacket
struct GifPacket *getInitGSPacket() {
  return (GifPacket *)&gsPrivate_g;
}

// 0x3354f8 getClearScreenPacket
struct GifPacket *getClearScreenPacket() {
  return (GifPacket *)&gsPrivate_g.clearScreen;
}

// 0x335518 getLightingPacket
struct GifPacket *getLightingPacket() {
  return (GifPacket *)&gsPrivate_g.lighting;
}

// 0x335528 getPreLightingPacket
struct GifPacket *getPreLightingPacket() {
  return (GifPacket *)&gsPrivate_g.preLighting;
}

// 0x335548 getUntexturedPRIM
uint64 getUntexturedPRIM(unsigned int primType) {
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/gifsupport.h
                        */
                    /* end of inlined section */
  return (long)(int)primType | 200;
}

// 0x335568 getShadowPRIM
uint64 getShadowPRIM() {
  return 0x4c;
}

// 0x335578 setGSOffset
void setGSOffset(int x, int y) {
  gsPrivate_g.yOffset = y;
  gsPrivate_g.xOffset = x;
  return;
}

// 0x335590 _GLOBAL_$I$z__Projects_PlatformCore_Ps2_PS2_Renderer_Renderer_gs.cpptLaaaa
void _GLOBAL__I_z__Projects_PlatformCore_Ps2_PS2_Renderer_Renderer_gs_cpptLaaaa() {
	// inlined static initialisation (0x3352c8, initialize = 1, priority 0xffff)
	gsSetAD(&copyrgb, gsFloatHigh(1.0f) | 0x80848484u, 1);
}

