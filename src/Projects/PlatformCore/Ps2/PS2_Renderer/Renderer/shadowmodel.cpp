// STATUS: PORTED (addModel 0x3267c0 PS2-only, translated from asm)
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/shadowmodel.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/shadowmodel.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

static void smSetAD(union A_D *ad, uint64 data, uint64 addr) {
	ad->_anon0.data = data;
	ad->_anon0.addr = addr;
}
static uint128 smTag(uint64 lo, uint64 hi) { return ((uint128)hi << 64) | (uint128)lo; }
// a 32-bit register value as the 64-bit register holds it (sign-extended)
static uint64 smSext(unsigned int v) { return (uint64)(int64_t)(int32_t)v; }
static uint64 smFloatBits(float f) { uint32_t v; memcpy(&v, &f, 4); return v; }
// SCISSOR: [0, width-1] x [0, height-1]
static uint64 smScissor(unsigned int width, unsigned int height) {
	return (smSext(width - 1) << 16) | (smSext(height - 1) << 48);
}
// XYOFFSET centring the screen in the 4096x4096 primitive space
static uint64 smCentreOffset() {
	unsigned int offsetX = (0x800 - (screenWidth_g >> 1)) << 4;
	unsigned int offsetY = (0x800 - (screenHeight_g >> 1)) << 4;
	return smSext(offsetX) | ((uint64)offsetY << 32);
}


// ShadowApplyPacketDay / ShadowApplyPacketNight share one layout and one init; only the stencil
// TEST value, the stencil source buffer, its FRAME PSM bits and the stencil ALPHA differ.
template <class Packet>
static void smInitShadowApply(Packet *pkt, uint64 stencilTest, bool night) {
	pkt->tag_m = smTag(0x10000000000081bcull, 0xe);
	unsigned int width = screenWidth_g;
	unsigned int height = screenHeight_g;
	uint64 tbw14 = (uint64)(width >> 6) << 14;
	// threshold1
	smSetAD(&pkt->threshold1.texflush_m, 0, 0x3f);
	smSetAD(&pkt->threshold1.dthe_m, 0, 0x45);
	smSetAD(&pkt->threshold1.zbuf_m, 0x101000000ull, 0x4e);
	smSetAD(&pkt->threshold1.clamp_m, (smSext(width - 1) << 14) | 0xa | (smSext(height - 1) << 34), 8);
	smSetAD(&pkt->threshold1.frame_m, ((uint64)(width >> 6) << 16) | 0x190 | 0xa000000, 0x4c);
	smSetAD(&pkt->threshold1.test_m, 0x3000f, 0x47);
	smSetAD(&pkt->threshold1.tex0_m, tbw14 | 0x3200 | 0xa00000 | 0x28000000ull | 0x280000000ull | 0x400000000ull
		| 0x1800000000ull, 6);
	smSetAD(&pkt->threshold1.tex1_m, 1, 0x14);
	smSetAD(&pkt->threshold1.texa_m, 0x8000008080ull, 0x3b);
	smSetAD(&pkt->threshold1.prim_m, 0x116, 0);
	smSetAD(&pkt->threshold1.rgba_m, ((uint64)0x3f800000u << 32) | 0x40000000u, 1);
	unsigned int width16 = width << 4;
	unsigned int height16 = height << 4;
	for (unsigned int k = 0; k < 20; k++) {
		unsigned int x0 = (k * width16) / 20, x1 = ((k + 1) * width16) / 20;
		struct UncolouredTexturedSpriteRegs &sp = pkt->threshold1.sprite_m[k];
		smSetAD(&sp.vertex[0].uv, (uint64)((x0 + 8) & 0xffff) | 0x80000, 3);
		smSetAD(&sp.vertex[0].xyz, (uint64)(x0 & 0xffff), 5);
		smSetAD(&sp.vertex[1].uv, (uint64)((x1 + 8) & 0xffff) | ((uint64)((height16 + 8) & 0xffff) << 16), 3);
		smSetAD(&sp.vertex[1].xyz, (uint64)(x1 & 0xffff) | ((uint64)(height16 & 0xffff) << 16), 5);
	}
	// filter
	width = screenWidth_g;
	smSetAD(&pkt->filter.texflush_m, 0, 0x3f);
	smSetAD(&pkt->filter.test_m, 0x30000, 0x47);
	smSetAD(&pkt->filter.tex0_m, ((uint64)(width >> 6) << 14) | 0x3200 | 0xa00000 | 0x28000000ull | 0x280000000ull
		| 0x400000000ull | 0x800000000ull, 6);
	smSetAD(&pkt->filter.tex1_m, 0x61, 0x14);
	smSetAD(&pkt->filter.alpha_m, (0xaa00ull << 23) | 0x64, 0x42);
	smSetAD(&pkt->filter.prim_m, 0x156, 0);
	smSetAD(&pkt->filter.rgba_m, (uint64)0x3f800000u << 32, 1);
	width16 = width << 4;
	for (unsigned int k = 0; k < 20; k++) {
		unsigned int x0 = (k * width16) / 20, x1 = ((k + 1) * width16) / 20;
		struct UncolouredTexturedSpriteRegs &sp = pkt->filter.horizontal_m[k];
		smSetAD(&sp.vertex[0].uv, (uint64)((x0 + 0x10) & 0xffff) | 0x80000, 3);
		smSetAD(&sp.vertex[0].xyz, (uint64)((x0 + 0x20) & 0xffff), 5);
		smSetAD(&sp.vertex[1].uv, (uint64)((x1 + 0x10) & 0xffff) | 0x28080000, 3);
		smSetAD(&sp.vertex[1].xyz, (uint64)((x0 + 0x20) & 0xffff), 5); // PS2 stores vertex 0's XYZ again
	}
	width16 = screenWidth_g << 4;
	for (unsigned int k = 0; k < 20; k++) {
		unsigned int x0 = (k * width16) / 20, x1 = ((k + 1) * width16) / 20;
		struct UncolouredTexturedSpriteRegs &sp = pkt->filter.vertical_m[k];
		smSetAD(&sp.vertex[0].uv, (uint64)((x0 + 8) & 0xffff) | 0x100000, 3);
		smSetAD(&sp.vertex[0].xyz, (uint64)(x0 & 0xffff) | 0x200000, 5);
		smSetAD(&sp.vertex[1].uv, (uint64)((x1 + 8) & 0xffff) | 0x28100000, 3);
		smSetAD(&sp.vertex[1].xyz, (uint64)(x1 & 0xffff) | 0x28200000, 5);
	}
	// threshold2
	height = screenHeight_g;
	smSetAD(&pkt->threshold2.texflush_m, 0, 0x3f);
	smSetAD(&pkt->threshold2.alpha_m, 0x80000000a1ull, 0x42);
	smSetAD(&pkt->threshold2.prim_m, 0x146, 0);
	smSetAD(&pkt->threshold2.rgba_m, ((uint64)0x3f800000u << 32) | 0x181818u, 1);
	width16 = screenWidth_g << 4;
	uint64 bottom = (uint64)((height << 4) & 0xffff) << 16;
	for (unsigned int k = 0; k < 20; k++) {
		unsigned int x0 = (k * width16) / 20, x1 = ((k + 1) * width16) / 20;
		smSetAD(&pkt->threshold2.sprite_m[k].vertex[0].xyz, (uint64)(x0 & 0xffff), 5);
		smSetAD(&pkt->threshold2.sprite_m[k].vertex[1].xyz, (uint64)(x1 & 0xffff) | bottom, 5);
	}
	// applyStencil
	smSetAD(&pkt->applyStencil.texflush_m, 0, 0x3f);
	smSetAD(&pkt->applyStencil.tex1_m, 1, 0x14);
	smSetAD(&pkt->applyStencil.texa_m, 0x8000008080ull, 0x3b);
	smSetAD(&pkt->applyStencil.test_m, stencilTest, 0x47);
	unsigned int buffer = night ? getFrameBufferAddress() : getLightingBufferAddress();
	width = screenWidth_g;
	smSetAD(&pkt->applyStencil.frame_m, (uint64)(buffer >> 11) | ((uint64)(width >> 6) << 16)
		| (night ? 0 : 0xa000000ull), 0x4c);
	smSetAD(&pkt->applyStencil.tex0_m, ((uint64)(width >> 6) << 14) | 0x3200 | 0xa00000 | 0x28000000ull
		| 0x280000000ull | 0x400000000ull | 0x1800000000ull, 6);
	smSetAD(&pkt->applyStencil.alpha_m, night ? 0x6aull : 0x8000000064ull, 0x42);
	smSetAD(&pkt->applyStencil.prim_m, 0x156, 0);
	smSetAD(&pkt->applyStencil.rgba_m, (uint64)0x3f800000u << 32, 1);
	width16 = width << 4;
	for (unsigned int k = 0; k < 20; k++) {
		unsigned int x0 = (k * width16) / 20, x1 = ((k + 1) * width16) / 20;
		struct UncolouredTexturedSpriteRegs &sp = pkt->applyStencil.sprite_m[k];
		smSetAD(&sp.vertex[0].uv, (uint64)((x0 + 8) & 0xffff) | 0x180000, 3);
		smSetAD(&sp.vertex[0].xyz, (uint64)(x0 & 0xffff), 5);
		smSetAD(&sp.vertex[1].uv, (uint64)((x1 + 8) & 0xffff) | 0x28180000, 3);
		smSetAD(&sp.vertex[1].xyz, (uint64)(x1 & 0xffff) | 0x28000000, 5);
	}
	// invert
	smSetAD(&pkt->invert.dthe_m, 0, 0x45);
	smSetAD(&pkt->invert.alpha_m, 0x80000000a4ull, 0x42);
	smSetAD(&pkt->invert.rgba_m, ((uint64)0x3f800000u << 32) | 0x80ffffffu, 1);
	unsigned int zBuffer = getZBufferAddress();
	width = screenWidth_g;
	height = screenHeight_g;
	smSetAD(&pkt->invert.frame_m, (uint64)(zBuffer >> 11) | ((uint64)(width >> 6) << 16) | 0x31000000ull, 0x4c);
	smSetAD(&pkt->invert.test_m, 0x33001, 0x47);
	smSetAD(&pkt->invert.scissor_m, smScissor(width, height), 0x40);
	smSetAD(&pkt->invert.xyoffset_m, 0, 0x18);
	smSetAD(&pkt->invert.prim_m, 0x146, 0);
	width16 = width << 4;
	bottom = (uint64)((height << 4) & 0xffff) << 16;
	for (unsigned int k = 0; k < 20; k++) {
		unsigned int x0 = (k * width16) / 20, x1 = ((k + 1) * width16) / 20;
		smSetAD(&pkt->invert.sprite_m[k].vertex[0].xyz, (uint64)(x0 & 0xffff) | 0x1000000000ull, 5);
		smSetAD(&pkt->invert.sprite_m[k].vertex[1].xyz, (uint64)(x1 & 0xffff) | bottom | 0x1000000000ull, 5);
	}
	smSetAD(&pkt->clamp_m, 0, 8);
	smSetAD(&pkt->scissor_m, smScissor(screenWidth_g, screenHeight_g), 0x40);
	smSetAD(&pkt->xyoffset_m, smCentreOffset(), 0x18);
	zBuffer = getZBufferAddress();
	smSetAD(&pkt->zbufRestore_m, (uint64)((zBuffer >> 11) | 0x1000000), 0x4e);
	smSetAD(&pkt->texa_m, 0, 0x3b);
}

// raw PS2 DMA memory (possibly unaligned for 16-bit / 32-bit words): little-endian like the EE
static inline void smSt32(uint8 *b, unsigned int off, uint32_t v) { memcpy(b + off, &v, 4); }
static inline uint32_t smLd32(const uint8 *b, unsigned int off) { uint32_t v; memcpy(&v, b + off, 4); return v; }
static inline void smSt16(uint8 *b, unsigned int off, uint16 v) { memcpy(b + off, &v, 2); }
static inline uint16 smLd16(const uint8 *b, unsigned int off) { uint16 v; memcpy(&v, b + off, 2); return v; }
// rows 1..3 of the world matrix at m, packed: VU0 vmr32/vmove shuffle (asm 0x3265d8)
//   qw +0x10 = (r1.x r1.y r1.z r2.x), qw +0x20 = (r2.y r2.z r3.x r3.y)
static inline void smRows(uint8 *e, const uint8 *m) {
	uint32_t r1[4], r2[4], r3[4];
	memcpy(r1, m + 0x10, 16); memcpy(r2, m + 0x20, 16); memcpy(r3, m + 0x30, 16);
	uint32_t q1[4] = {r1[0], r1[1], r1[2], r2[0]};
	uint32_t q2[4] = {r2[1], r2[2], r3[0], r3[1]};
	memcpy(e + 0x10, q1, 16); memcpy(e + 0x20, q2, 16);
}
// shadow colour / extrusion words of the instance (asm 0x326628 / 0x32671c)
static inline void smTail(uint8 *e, float extrusionLength, uint32_t vA, uint32_t vB) {
	uint32_t ext; memcpy(&ext, &extrusionLength, 4);
	smSt32(e, 0x64, ext);
	smSt32(e, 0x54, vA); smSt32(e, 0x60, vB);
	smSt32(e, 0x4c, vA); smSt32(e, 0x50, vA);
	smSt32(e, 0x58, vB); smSt32(e, 0x5c, vB);
}

// 0x3263a0 ShadowModel::addInstance
struct DmaEntry *ShadowModel::addInstance(struct DmaEntry *prev, struct DmaBuffer *dmaBuffer, void *parent_instance, struct MAv4 positionScale, unsigned int viewport, unsigned int which, float pushAmount, float offsetAmount, float extrusionLength) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int instanceVuAddr;
	// unsigned int instanceSizeInQW;
	// unsigned int instanceOffset;
	// unsigned int instanceLoadSizeInQW;
	// unsigned int numBones;
	// unsigned int boneLoadSizeInQW;
	// unsigned int lightColourIncrement;
	// unsigned int lightColourDecrement;
	// unsigned int colourIncrement;
	// unsigned int colourDecrement;
	// unsigned int invert;
	// struct DmaEntry *itopEntry;
	// struct DmaBuffer *buffer;
	// struct DmaEntry *prev;
	// unsigned int dataSizeInQW;
	// struct DmaEntry *thisEntry;
	// struct DmaEntry *link;
	// struct DmaEntry *result;
	// struct DmaEntry *nextEntry;
	// unsigned int destVUAddress;
	// unsigned int count;
	// struct VuSHInstance *instance;
	// unsigned int viewport;
	// unsigned int sizeInQW;
	// struct MAv4 positionAndStScale;
	// struct MAv4 m2;
	// struct MAv4 m1;
	// float length;
	// struct VuPedSHInstance *instance;
	// struct MAm4 *boneTransforms;
	// unsigned int bone;
	// The entry is built word by word in raw DMA memory (PS2 layout: DmaTag.next is a 32-bit word).
	auto &sm = shadowModels_m[which];
	uint8 type = sm.shadowGeometryType_m;
	unsigned int numBones = 0, boneQW = 0, instanceSize;
	if (type == 0) {
		instanceSize = 0xf;
	} else {
		if (type > 2) return nullptr;
		numBones = sm.numBones_m;
		boneQW = numBones << 2;
		instanceSize = numBones * 8 + 0xf;
	}
	unsigned int vuAddr = sm.vuInstanceAddress_m;
	unsigned int qwc = ((8u * 3 + 3) >> 2) + boneQW;            // 6 + 4 qwords per bone
	uint8 *e = (uint8 *)dmaBuffer->firstEmpty;
	dmaBuffer->firstEmpty = (u_long128 *)(e + (uint32_t)((qwc << 4) + 0x10));
	smSt16(e, 0, (uint16)qwc);
	e[3] = 0x20;
	// link into prev: the word after prev's last tag (ref tag, or the end of its next-tag payload)
	uint8 *p = (uint8 *)prev;
	uint8 id = p[3];
	unsigned int off = id & 0x10;
	if ((id & 0x40) != 0) off = (off + smLd16(p, 0)) & 0xff;
	uint32_t old = smLd32(p, off + 4);
	smSt32(p, off + 4, dpl_word32(e));
	smSt32(e, 4, old);
	smSt32(e, 0xc, (vuAddr + 6) | 0x4000 | (8u << 16) | 0x68000000);   // VIF UNPACK V4-32, 8 qwords
	smSt32(e, 8, 0);
	uint32_t w68, vA, vB;
	if (invertShadows_g == false) { w68 = 0; vA = 0xf8; vB = 8; }
	else { w68 = 0x80; vA = 8; vB = 0xf8; }
	uint32_t ps[4];
	memcpy(ps, &positionScale, 16);
	type = sm.shadowGeometryType_m;
	if (type == 1) {
		struct SPS2SimpleBonedInstance *inst = (struct SPS2SimpleBonedInstance *)parent_instance;
		const uint8 *m = (const uint8 *)&inst->mtxWorldTransform;
		smSt32(e, 0x44, instanceSize);
		smSt32(e, 0x40, viewport * 0x1d | 0x80);
		smSt32(e, 0x34, ps[0]); smSt32(e, 0x38, ps[1]); smSt32(e, 0x3c, ps[2]); smSt32(e, 0x48, ps[3]);
		smRows(e, m);
		smSt32(e, 0x30, smLd32(m, 0x38));
		smSt32(e, 0x68, w68);
		struct MAm4 *bones = inst->mtxBoneTransforms;
		for (unsigned int i = 0; i < numBones; i++)
			((struct VuPedSHInstance *)(e + 0x10))->setBoneToWorld(vuAddr, i, bones + i);
		smTail(e, extrusionLength, vA, vB);
	} else if (type == 0 || type == 2) {
		const uint8 *m = (const uint8 *)parent_instance;        // a world matrix at offset 0
		smSt32(e, 0x44, instanceSize);
		smSt32(e, 0x40, viewport * 0x1d | 0x80);
		smSt32(e, 0x34, ps[0]); smSt32(e, 0x38, ps[1]); smSt32(e, 0x3c, ps[2]); smSt32(e, 0x48, ps[3]);
		smRows(e, m);
		smSt32(e, 0x30, smLd32(m, 0x38));
		smSt32(e, 0x68, w68);
		// the headlights flag picks the same colour words either way (asm reads it all the same)
		volatile bool headLights = renderer_g->moodSettings_m.enableHeadLights;
		(void)headLights;
		smTail(e, extrusionLength, vA, vB);
	}
	uint8 *last = dpl_ptr32<uint8>(sm.lastInstance_m);
	if (sm.lastInstance_m == 0) {
		sm.lastInstance_m = dpl_word32(e);
		last = e;
	}
	sm.numInstances_m = sm.numInstances_m + 1;
	smSt32(last, 8, sm.numInstances_m | 0x04000000);
	sm.vuInstanceAddress_m = sm.vuInstanceAddress_m + instanceSize;
	return (struct DmaEntry *)e;
}

// 0x3267c0 ShadowModel::addModel
void ShadowModel::addModel(struct DisplayList *displayList, void *parent_instance, uint16 modelHandle, unsigned int viewport, unsigned int which, float pushAmount, float offsetAmount, float extrusionLength) {
	// locals in the PS2 build (incl. inlined callees):
	// struct DmaBuffer *dmaBuffer;
	// struct Substance *substance;
	// struct DmaEntry *geometryEntry;
	// unsigned int instanceSize;
	// unsigned int thisFrame;
	// struct DmaEntry *prev;
	// uint16 modelHandle;
	// unsigned int which;
	// MAreal x;
	// MAreal y;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
	auto &sm = shadowModels_m[which];
	if (sm.rawGeometry.rawGeometry_m == 0) return;
	struct DmaBuffer *dmaBuffer = &displayList->dmaBuffer_m;
	struct Material *material = getShadowMaterial();
	struct Substance *substance;
	if (material->materialType_m == 1) substance = material->getAnimatedSubstance();
	else substance = dpl_ptr32<struct Substance>(dpl_ptr32<struct SubstanceReference>(material->_anon12.firstSubstanceReference_m)->_anon0.substance_m);
	uint8 type = sm.shadowGeometryType_m;
	unsigned int instanceSize = 0;                     // qwords one instance takes in VU memory
	if (type == 1) instanceSize = 0xff;
	else if (type == 0 || type == 2) instanceSize = 0xf;
	unsigned int thisFrame = displayList->renderer_m->frameNumber_m;
	struct DmaEntry *prev;
	if (sm.lastFrame_m == thisFrame && sm.geometry_m != 0 && !(0x1fdu < sm.vuInstanceAddress_m + instanceSize * 2)) {
		prev = dpl_ptr32<struct DmaEntry>(sm.firstInstance_m);   // geometry already sent this frame: append
	} else {
		struct DmaEntry *geometryEntry = displayList->addSubstance(substance, 1, nullptr, 0.0f, nullptr);
		prev = geometryEntry;
		sm.lastFrame_m = thisFrame;
		sm.vuInstanceAddress_m = 0xb3;
		sm.numInstances_m = 0;
		sm.vuInstanceAddress_m = 0xb3;
		sm.lastInstance_m = 0;
		uint8 *ref = (uint8 *)addDmaRef(dmaBuffer, geometryEntry, dpl_ptr32<u_long128>(sm.rawGeometry.rawGeometry_m), sm.rawGeometrySizeInQW_m);
		type = sm.shadowGeometryType_m;
		if (type == 1) smSt32(ref, 8, (0x2718u >> 3) | 0x14000000);          // VIF MSCAL: boned shadow microprogram
		else if (type == 0 || type == 2) smSt32(ref, 8, (0x1938u >> 3) | 0x14000000);
		smSt32(ref, 0xc, 0x17000000);                                          // VIF MSCNT
		smSt32(ref, 0x18, modelHandle);
		smSt32(ref, 0x1c, 0x10000000);
		sm.geometry_m = dpl_word32(ref);
	}
	struct MAv4 positionScale;
	uint32_t ps[4];
	memcpy(ps, sm.positionScale_m, 12);
	ps[3] = 0;                                                              // 0.0f
	memcpy(&positionScale, ps, 16);
	sm.firstInstance_m = dpl_word32(addInstance(prev, dmaBuffer, parent_instance, positionScale, viewport, which, pushAmount, offsetAmount, extrusionLength));
}

// 0x326ac8 PreShadowPacket::init
void PreShadowPacket::init() {
	// locals in the PS2 build (incl. inlined callees):
	// uint64 tag;
	// uint64 low;
	// unsigned int i;
	tag_m = smTag(0x1000000000008039ull, 0xe);
	smSetAD(&texflush_m, 0, 0x3f);
	smSetAD(&colclamp_m, 0, 0x46);
	smSetAD(&clamp_m, 0, 8);
	smSetAD(&fba_m, 0, 0x4a);
	smSetAD(&invert.dthe_m, 0, 0x45);
	smSetAD(&invert.alpha_m, 0x80000000a4ull, 0x42);
	smSetAD(&invert.rgba_m, ((uint64)0x3f800000u << 32) | 0x80ffffffu, 1);
	unsigned int zBuffer = getZBufferAddress();
	smSetAD(&invert.frame_m, (uint64)(zBuffer >> 11) | ((uint64)(screenWidth_g >> 6) << 16) | 0x31000000ull
		| 0xff00000000000000ull, 0x4c);
	smSetAD(&invert.zbuf_m, 0x3a000190, 0x4e);
	smSetAD(&invert.test_m, 0x30000, 0x47);
	smSetAD(&invert.scissor_m, smScissor(screenWidth_g, screenHeight_g), 0x40);
	smSetAD(&invert.xyoffset_m, 0, 0x18);
	smSetAD(&invert.prim_m, 0x146, 0);
	unsigned int width16 = screenWidth_g << 4;
	uint64 bottom = (uint64)((screenHeight_g << 4) & 0xffff) << 16;
	for (unsigned int i = 0; i < 20; i++) {
		smSetAD(&invert.sprite_m[i].vertex[0].xyz, (uint64)(((i * width16) / 20) & 0xffff) | 0x1000000000ull, 5);
		smSetAD(&invert.sprite_m[i].vertex[1].xyz, (uint64)((((i + 1) * width16) / 20) & 0xffff) | bottom | 0x1000000000ull, 5);
	}
	zBuffer = getZBufferAddress();
	smSetAD(&zbuf_m, (uint64)((zBuffer >> 11) | 0x1000000) | 0x100000000ull, 0x4e);
	smSetAD(&texflush2_m, 0, 0x3f);
	smSetAD(&xyoffset_m, smCentreOffset(), 0x18);
	smSetAD(&scissor_m, smScissor(screenWidth_g, screenHeight_g), 0x40);
}

// 0x326da8 ShadowBiasPacket::init
void ShadowBiasPacket::init() {
	// locals in the PS2 build (incl. inlined callees):
	// uint64 tag;
	// uint64 low;
	// unsigned int i;
	tag_m = smTag(0x1000000000008033ull, 0xe);
	smSetAD(&texflush_m, 0, 0x3f);
	smSetAD(&colclamp_m, 1, 0x46);
	smSetAD(&subtractBias.frame_m, ((uint64)(screenWidth_g >> 6) << 16) | 0x190 | 0xa000000, 0x4c);
	smSetAD(&subtractBias.zbuf_m, 0x101000000ull, 0x4e);
	smSetAD(&subtractBias.xyoffset_m, 0, 0x18);
	smSetAD(&subtractBias.scissor_m, smScissor(screenWidth_g, screenHeight_g), 0x40);
	smSetAD(&subtractBias.dthe_m, 0, 0x45);
	smSetAD(&subtractBias.test_m, 0x31001, 0x47);
	smSetAD(&subtractBias.prim_m, 0x46, 0);
	smSetAD(&subtractBias.alpha_m, 0x80000000a1ull, 0x42);
	smSetAD(&subtractBias.rgba_m, ((uint64)0x3f800000u << 32) | 0x808080u, 1);
	unsigned int width16 = screenWidth_g << 4;
	uint64 bottom = (uint64)((screenHeight_g << 4) & 0xffff) << 16;
	for (unsigned int i = 0; i < 20; i++) {
		smSetAD(&subtractBias.sprite_m[i].vertex[0].xyz, (uint64)(((i * width16) / 20) & 0xffff), 5);
		smSetAD(&subtractBias.sprite_m[i].vertex[1].xyz, (uint64)((((i + 1) * width16) / 20) & 0xffff) | bottom, 5);
	}
}

// 0x326f80 ShadowGToAPacket::init
void ShadowGToAPacket::init() {
	// locals in the PS2 build (incl. inlined callees):
	// uint64 tag;
	// uint64 low;
	// unsigned int i;
	tag_m = smTag(0x100000000000812eull, 0xe);
	smSetAD(&copyGToA.texflush, 0, 0x3f);
	smSetAD(&copyGToA.scissor, smScissor(screenWidth_g, screenHeight_g * 2), 0x40);
	unsigned int zBuffer = getZBufferAddress();
	unsigned int width = screenWidth_g;
	smSetAD(&copyGToA.frame, (uint64)(zBuffer >> 11) | ((uint64)(width >> 6) << 16) | 0x2000000ull | 0x3fff00000000ull, 0x4c);
	smSetAD(&copyGToA.dthe, 0, 0x45);
	smSetAD(&copyGToA.fba, 0, 0x4a);
	smSetAD(&copyGToA.test, 0x31001, 0x47);
	smSetAD(&copyGToA.texa, 0x8000000000ull, 0x3b);
	smSetAD(&copyGToA.tex0, ((uint64)(width >> 6) << 14) | 0x3200 | 0x200000 | 0x28000000ull | 0x280000000ull
		| 0x400000000ull | 0x800000000ull, 6);
	smSetAD(&copyGToA.tex1, 1, 0x14);
	smSetAD(&copyGToA.prim, 0x16, 0);
	smSetAD(&copyGToA.rgba_m, ((uint64)0x3f800000u << 32) | 0x80808080u, 1);
	unsigned int strips = width >> 4;
	unsigned int height = screenHeight_g;
	uint64 topT = smFloatBits(1.0f / 2048.0f) << 32; // 0x3a000000
	float bottomT = ((float)height + 0.5f) * (1.0f / 1024.0f);
	uint64 bottom = (uint64)((height << 4) & 0xffff) << 16;
	for (unsigned int k = 0; k < strips; k++) {
		struct UncolouredTexturedSpriteRegs &sprite = copyGToA.sprite[k];
		smSetAD(&sprite.vertex[0].xyz, (uint64)((0x80 + k * 0x100) & 0xffff), 5);
		float s0 = ((float)(k * 16) + 0.5f) * (1.0f / 1024.0f);
		smSetAD(&sprite.vertex[0].uv, smFloatBits(s0) | topT, 2);
		float s1 = ((float)(8 + k * 16) + 0.5f) * (1.0f / 1024.0f);
		smSetAD(&sprite.vertex[1].uv, smFloatBits(s1) | (smFloatBits(bottomT) << 32), 2);
		smSetAD(&sprite.vertex[1].xyz, (uint64)((0x100 + k * 0x100) & 0xffff) | bottom, 5);
	}
	smSetAD(&loadClut.bitbltbuf, 0x13ffc00000000ull, 0x50);
	smSetAD(&loadClut.trxreg, 0x1000000010ull, 0x52);
	smSetAD(&loadClut.trxdir, 0, 0x53);
	for (unsigned int i = 0; i < 128; i++) {
		uint64 word;
		memcpy(&word, shadowClut_g + i * 8, 8);
		smSetAD(&loadClut.data[i], word, 0x54);
	}
}

// 0x327388 ShadowApplyPacketDay::init
void ShadowApplyPacketDay::init() {
	// locals in the PS2 build (incl. inlined callees):
	// uint64 tag;
	// uint64 low;
	// unsigned int i;
	// int u;
	// int v;
	// int x;
	smInitShadowApply(this, 0x3040b, false);
}

// 0x327d20 ShadowApplyPacketNight::init
void ShadowApplyPacketNight::init() {
	// locals in the PS2 build (incl. inlined callees):
	// uint64 tag;
	// uint64 low;
	// unsigned int i;
	// int u;
	// int v;
	// int x;
	smInitShadowApply(this, 0x31001, true);
}

// 0x3286a8 ShadowSubstanceRegs::init
void ShadowSubstanceRegs::init() {
	// locals in the PS2 build (incl. inlined callees):
	// uint64 low;
	smSetAD(&alpha, 0x8000000068ull, 0x42);
	smSetAD(&frame, ((uint64)(screenWidth_g >> 6) << 16) | 0x190 | 0xa000000, 0x4c);
	smSetAD(&test, 0x51001, 0x47);
}

// 0x328718 initShadows
void initShadows() {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int i;
	// int j;
	// int result;
	bool changed = shadowClutScale != prevShadowClutScale
		|| (int)renderer_g->moodSettings_m.enableHeadLights != (int)prevEnableHeadLights
		|| prevEnableHorizontalFilter_g != 0 || prevEnableVerticalFilter_g != 1
		|| prevFilterXOffset != 0x10 || prevFilterYOffset != 0x10 || prevThreshold2Value != 0x18
		|| prevApplyXOffset != 8 || prevApplyYOffset != 0x18 || renderer_g->displayModeChanged_m;
	if (!changed) return;
	prevShadowClutScale = shadowClutScale;
	prevEnableVerticalFilter_g = 1;
	prevEnableHeadLights = renderer_g->moodSettings_m.enableHeadLights;
	prevFilterYOffset = 0x10;
	prevApplyXOffset = 8;
	prevApplyYOffset = 0x18;
	prevFilterXOffset = 0x10;
	prevThreshold2Value = 0x18;
	prevEnableHorizontalFilter_g = 0;
	preShadowPacket_g.init();
	shadowBiasPacket_g.init();
	shadowGToAPacket_g.init();
	shadowApplyPacketDay_g.init();
	shadowApplyPacketNight_g.init();
	shadowSubstanceRegs_g.init();
	// CLUT in CSM1 order (bits 3 and 4 of the index swapped): a ramp for the first 64 entries, then 0
	int scale = shadowClutScale;
	int level = 0;
	for (unsigned int i = 0; i < 0x40; i++) {
		unsigned int index = ((i & 0xe7) | ((i & 8) << 1) | ((i & 0x10) >> 1)) * 4;
		uint8 value = (uint8)(level < 0xff ? level : 0xff); // pminw (signed)
		shadowClut_g[index] = value;
		shadowClut_g[index + 1] = value;
		shadowClut_g[index + 2] = value;
		shadowClut_g[index + 3] = value;
		level += scale;
	}
	for (unsigned int i = 0x40; i < 0x100; i++) {
		unsigned int index = ((i & 0xe7) | ((i & 8) << 1) | ((i & 0x10) >> 1)) * 4;
		shadowClut_g[index] = 0;
		shadowClut_g[index + 1] = 0;
		shadowClut_g[index + 2] = 0;
		shadowClut_g[index + 3] = 0;
	}
}

// 0x328c48 ShadowModel::resolvePointers
void ShadowModel::resolvePointers() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 offset;
	for (int i = 0; i < 2; i++) {
		uint32 offset = shadowModels_m[i].rawGeometry.rawGeometryOffset_m;
		if (offset != 0) shadowModels_m[i].rawGeometry.rawGeometry_m = dpl_reloc32(this, offset);
	}
}

// 0x328c70 getPreShadowPacket
struct GifPacket *getPreShadowPacket() {
  return (GifPacket *)&preShadowPacket_g;
}

// 0x328c80 getShadowBiasPacket
struct GifPacket *getShadowBiasPacket() {
  return (GifPacket *)&shadowBiasPacket_g;
}

// 0x328c98 getShadowApplyPacket
struct GifPacket *getShadowApplyPacket() {
                    /* inlined from z:/projects/shared-all/include/ps2/renderer.h */
                    /* end of inlined section */
  if ((renderer_g->moodSettings_m).enableHeadLights == false) {
    return (GifPacket *)&shadowApplyPacketDay_g;
  }
  return (GifPacket *)&shadowApplyPacketNight_g;
}

// 0x328cc0 getShadowSubstanceRegs
u_long128 *getShadowSubstanceRegs() {
  return (u_long128 *)((uint16 *)&shadowSubstanceRegs_g);
}

// 0x328cd0 getNumShadowSubstanceRegs
unsigned int getNumShadowSubstanceRegs() {
  return 3;
}

