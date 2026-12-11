// STATUS: PORTED untested: 0x328cd8 0x328ef0 0x3291c0 0x3295e8 0x329a70(PS2 crashes on random dmaBuffer) 0x329d90(in-place material pointer is random: PS2 crashes reading it); hand-reviewed twice
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/staticmodel.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/staticmodel.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_data.h"
#include "ps2_vu0_regs.h"
#include <cstring>

// dma.h addDmaNext + vif.h UNPACK (inlined in every add*Instance): takes (count*3+3)/4 + 1 qwords from the buffer
// as a NEXT tag, splices it after prev (whose next word sits after its tag, +qwc qwords when prev->id & 0x40),
// and writes the UNPACK V4-32 of `count` qwords to VU address vuInstanceAddress_m + 6.
static struct DmaEntry *smAddInstanceEntry(struct DmaBuffer *buffer, struct DmaEntry *prev, unsigned int count, unsigned int instanceVuAddr) {
	unsigned int dataSizeInQW = (count * 3 + 3) >> 2;
	struct DmaEntry *thisEntry = (struct DmaEntry *)buffer->firstEmpty;
	buffer->firstEmpty = (u_long128 *)((uint8 *)thisEntry + dataSizeInQW * 16 + 0x10);
	thisEntry->_anon0.refEntry.refTag.qwc = (uint16)dataSizeInQW;
	thisEntry->_anon0.refEntry.refTag.id = 0x20;
	uint8 *link = (uint8 *)prev;
	uint8 linkId = link[3];
	unsigned int offset = linkId & 0x10;
	if ((linkId & 0x40) != 0) offset = (offset + prev->_anon0.refEntry.refTag.qwc) & 0xff;
	uint32_t unpack = (instanceVuAddr + 6) | 0x4000 | ((count != 0x100 ? count : 0u) << 16) | 0x68000000;
	uint32_t nextEntry;
	memcpy(&nextEntry, link + offset + 4, 4);
	dpl_store32(link + offset + 4, thisEntry);
	thisEntry->_anon0.refEntry.refTag.p[1] = unpack;
	thisEntry->_anon0.refEntry.refTag.next = nextEntry;
	thisEntry->_anon0.refEntry.refTag.p[0] = 0;
	return thisEntry;
}

// subModelToWorld = (vf16..vf19, the instance-to-world matrix the draw path keeps in VU0) * subModelToInstance,
// packed as the VU wants it: columns 1..3, xyz only (vmr32 shuffles), into objectToWorld_m.
static void smSetObjectToWorld(struct VuInstance *instance, struct MAm4 *subModelToInstance) {
	float col[4][4];
	for (int c = 0; c < 4; c++) {
		const float *v = AP_F4(subModelToInstance->m_Matrix.col[c]);
		for (int l = 0; l < 4; l++) {
			float acc = g_vu0_vf[16][l] * v[0];
			acc = acc + g_vu0_vf[17][l] * v[1];
			acc = acc + g_vu0_vf[18][l] * v[2];
			col[c][l] = acc + g_vu0_vf[19][l] * v[3];
		}
	}
	float *m = instance->objectToWorld_m;
	m[0] = col[1][0]; m[1] = col[1][1]; m[2] = col[1][2]; m[3] = col[2][0];
	m[4] = col[2][1]; m[5] = col[2][2]; m[6] = col[3][0]; m[7] = col[3][1];
	m[8] = col[3][2];
}

// fields every instance shares after the matrix
static void smSetCommon(struct VuInstance *instance, unsigned int viewport, int alpha, unsigned int sizeInQW, const struct MAv4 &positionAndStScale) {
	instance->viewport_m = viewport * 0x1d | ((unsigned int)(alpha + 1) & 0x80);
	instance->sizeInQW_m = sizeInQW;
	const float *p = AP_F4(positionAndStScale.m_Vector);
	instance->positionScale_m[0] = p[0];
	instance->positionScale_m[1] = p[1];
	instance->positionScale_m[2] = p[2];
	instance->stScale_m = p[3];
}

// lighting mode (flags_m bits 3..5, jump table): reflective / emissive weights
static void smWeights(unsigned int flags, float *reflectiveWeight, float *emissiveWeight) {
	float reflective = 0.0f, emissive = 0.0f;
	switch ((flags & 0x38) >> 3) {
	case 1: reflective = 1.0f; emissive = 0.0f; break;
	case 2: reflective = 0.0f; emissive = renderer_g->moodSettings_m.emissiveAmount * 0.5f; break;
	case 3: reflective = 0.0f; emissive = 0.5f; break;
	case 4: reflective = 0.0f; emissive = noMoodLighting_g; break;
	default: break;
	}
	*reflectiveWeight = reflective;
	*emissiveWeight = emissive;
}

// (geometryType 7 or 10) -> bit 3 of localLight_m
static unsigned int smFadeAlphaBit(unsigned int geometryType) {
	return (geometryType == 7 || geometryType == 10) ? 1u : 0u;
}

// colour * tint, min.s(1.0, x)
static float smClampTint(float colour, float tint) {
	float v = colour * tint;
	return 1.0f < v ? 1.0f : v;
}

// ambient / sun (negated direction) / sun colour from an SLitStaticInstance
static void smSetLights(float *ambientColour, float *sunDirection, float *sunColour, struct SLitStaticInstance *lit) {
	const float *amb = AP_F4(lit->ambColour.m_Vector);
	const float *aTint = AP_F4(ambientTint.m_Vector);
	ambientColour[0] = smClampTint(amb[0], aTint[0]);
	ambientColour[1] = smClampTint(amb[1], aTint[1]);
	ambientColour[2] = smClampTint(amb[2], aTint[2]);
	const float *dir = AP_F4(lit->light.vDir.m_Vector);
	sunDirection[0] = 0.0f - dir[0];
	sunDirection[1] = 0.0f - dir[1];
	sunDirection[2] = 0.0f - dir[2];
	const float *col = AP_F4(lit->light.vColour.m_Vector);
	const float *sTint = AP_F4(sunTint.m_Vector);
	sunColour[0] = smClampTint(col[0], sTint[0]);
	sunColour[1] = smClampTint(col[1], sTint[1]);
	sunColour[2] = smClampTint(col[2], sTint[2]);
}

static void smFinish(struct StaticSubModel *self, struct DmaEntry *thisEntry, unsigned int sizeInQW) {
	self->numInstances_m = (uint8)(self->numInstances_m + 1);
	thisEntry->_anon0.refEntry.refTag.p[0] = (uint32_t)self->numInstances_m | 0x4000000;
	self->vuInstanceAddress_m = (uint16)(self->vuInstanceAddress_m + sizeInQW);
}

// 0x328cd8 StaticSubModel::addInstance
struct DmaEntry *StaticSubModel::addInstance(struct MAm4 *subModelToInstance, void *parent_instance, struct DmaEntry *prev, struct DmaBuffer *dmaBuffer, struct MAv4 positionAndStScale, unsigned int viewport, int alpha, bool fadeTest) {
	// locals in the PS2 build (incl. inlined callees):
	// bool fadeTest;
	// unsigned int instanceVuAddr;
	// unsigned int instanceSizeInQW;
	// unsigned int instanceOffset;
	// unsigned int instanceLoadSizeInQW;
	// struct VuDLInstance *instance;
	// struct MAm4 subModelToWorld;
	// struct DmaBuffer *buffer;
	// struct DmaEntry *prev;
	// struct DmaEntry *thisEntry;
	// struct DmaEntry *link;
	// struct DmaEntry *result;
	// struct DmaEntry *nextEntry;
	// unsigned int destVUAddress;
	// unsigned int count;
	// struct MAm4 &rhs;
	// unsigned int viewport;
	// unsigned int alpha;
	// unsigned int sizeInQW;
	// struct MAv4 positionAndStScale;
	// bool fadeAlpha;
	(void)parent_instance;
	const unsigned int instanceSizeInQW = 0xe;
	struct DmaEntry *thisEntry = smAddInstanceEntry(dmaBuffer, prev, 6, this->vuInstanceAddress_m);
	struct VuDLInstance *instance = (struct VuDLInstance *)&thisEntry->_anon0.refEntry.nextTag;
	smSetObjectToWorld(instance, subModelToInstance);
	smSetCommon(instance, viewport, alpha, instanceSizeInQW, positionAndStScale);
	instance->alpha_m = (uint32)alpha;
	instance->localLight_m = ((unsigned int)fadeTest << 2) | (smFadeAlphaBit(this->geometryType_m) << 3);
	instance->qwalign_m[0] = 0;
	instance->qwalign_m[1] = 0;
	instance->prim_m = (this->flags_m & 2) != 0 ? 1 : 4;
	smFinish(this, thisEntry, instanceSizeInQW);
	return thisEntry;
}

// 0x328ef0 StaticSubModel::addD4Instance
struct DmaEntry *StaticSubModel::addD4Instance(struct MAm4 *subModelToInstance, void *parent_instance, struct DmaEntry *prev, struct DmaBuffer *dmaBuffer, struct MAv4 positionAndStScale, unsigned int viewport, int alpha, bool fadeTest) {
	// locals in the PS2 build (incl. inlined callees):
	// bool fadeTest;
	// unsigned int instanceVuAddr;
	// unsigned int instanceSizeInQW;
	// unsigned int instanceOffset;
	// unsigned int instanceLoadSizeInQW;
	// struct VuD4DLInstance *instance;
	// struct MAm4 subModelToWorld;
	// float reflectiveWeight;
	// float emissiveWeight;
	// struct DmaBuffer *buffer;
	// struct DmaEntry *prev;
	// struct DmaEntry *thisEntry;
	// struct DmaEntry *link;
	// struct DmaEntry *result;
	// struct DmaEntry *nextEntry;
	// unsigned int destVUAddress;
	// unsigned int count;
	// struct MAm4 &rhs;
	// unsigned int viewport;
	// unsigned int alpha;
	// unsigned int sizeInQW;
	// struct MAv4 positionAndStScale;
	// bool fadeAlpha;
	// float reflective;
	// float emissive;
	// struct MAv4 x;
	(void)parent_instance;
	const unsigned int instanceSizeInQW = 0x12;
	struct DmaEntry *thisEntry = smAddInstanceEntry(dmaBuffer, prev, 8, this->vuInstanceAddress_m);
	struct VuD4DLInstance *instance = (struct VuD4DLInstance *)&thisEntry->_anon0.refEntry.nextTag;
	smSetObjectToWorld(instance, subModelToInstance);
	smSetCommon(instance, viewport, alpha, instanceSizeInQW, positionAndStScale);
	instance->alpha_m = (uint32)alpha;
	instance->localLight_m = ((unsigned int)fadeTest << 2) | (smFadeAlphaBit(this->geometryType_m) << 3);
	smWeights(this->flags_m, &instance->reflectiveWeight_m, &instance->emissiveWeight_m);
	instance->stTransform1_m[0] = AP_F4(stTransform_g.m_Matrix.col[0])[0];
	instance->stTransform1_m[1] = AP_F4(stTransform_g.m_Matrix.col[0])[1];
	instance->stTransform2_m[0] = AP_F4(stTransform_g.m_Matrix.col[2])[0];
	instance->stTransform2_m[1] = AP_F4(stTransform_g.m_Matrix.col[2])[1];
	instance->prim_m = (this->flags_m & 2) != 0 ? 1 : 4;
	smFinish(this, thisEntry, instanceSizeInQW);
	return thisEntry;
}

// 0x3291c0 StaticSubModel::addD4LitInstance
struct DmaEntry *StaticSubModel::addD4LitInstance(struct MAm4 *subModelToInstance, void *parent_instance, struct DmaEntry *prev, struct DmaBuffer *dmaBuffer, struct MAv4 positionAndStScale, unsigned int viewport, int alpha, bool fadeTest) {
	// locals in the PS2 build (incl. inlined callees):
	// bool fadeTest;
	// unsigned int instanceVuAddr;
	// unsigned int instanceSizeInQW;
	// unsigned int instanceOffset;
	// unsigned int instanceLoadSizeInQW;
	// struct VuD4LitDLInstance *instance;
	// struct MAm4 subModelToWorld;
	// float reflectiveWeight;
	// float emissiveWeight;
	// struct DmaBuffer *buffer;
	// struct DmaEntry *prev;
	// struct DmaEntry *thisEntry;
	// struct DmaEntry *link;
	// struct DmaEntry *result;
	// struct DmaEntry *nextEntry;
	// unsigned int destVUAddress;
	// unsigned int count;
	// struct MAm4 &rhs;
	// unsigned int viewport;
	// unsigned int alpha;
	// unsigned int sizeInQW;
	// struct MAv4 positionAndStScale;
	// bool fadeAlpha;
	// float reflective;
	// float emissive;
	// struct MAv4 x;
	// struct MAv4 tint;
	// struct MAv4 src;
	struct SLitStaticInstance *lit = (struct SLitStaticInstance *)parent_instance;
	const unsigned int instanceSizeInQW = 0x12;
	struct DmaEntry *thisEntry = smAddInstanceEntry(dmaBuffer, prev, 0xb, this->vuInstanceAddress_m);
	struct VuD4LitDLInstance *instance = (struct VuD4LitDLInstance *)&thisEntry->_anon0.refEntry.nextTag;
	smSetObjectToWorld(instance, subModelToInstance);
	smSetCommon(instance, viewport, alpha, instanceSizeInQW, positionAndStScale);
	unsigned int lightMode = (int)lit->eConfig == 1 ? 2 : 1;
	instance->localLight_m = ((unsigned int)fadeTest << 2) | (smFadeAlphaBit(this->geometryType_m) << 3) | lightMode;
	instance->alpha_m = (uint32)alpha;
	smWeights(this->flags_m, &instance->reflectiveWeight_m, &instance->emissiveWeight_m);
	instance->stTransform1_m[0] = AP_F4(stTransform_g.m_Matrix.col[0])[0];
	instance->stTransform1_m[1] = AP_F4(stTransform_g.m_Matrix.col[0])[1];
	instance->qwalign_m[0] = 0;
	instance->qwalign_m[1] = 0;
	instance->qwalign_m[2] = 0;
	instance->stTransform2_m[1] = AP_F4(stTransform_g.m_Matrix.col[2])[1];
	instance->stTransform2_m[0] = AP_F4(stTransform_g.m_Matrix.col[2])[0];
	smSetLights(instance->ambientColour_m, instance->sunDirection_m, instance->sunColour_m, lit);
	instance->prim_m = (this->flags_m & 2) != 0 ? 1 : 4;
	smFinish(this, thisEntry, instanceSizeInQW);
	return thisEntry;
}

// 0x3295e8 StaticSubModel::addD4LitInstanceWithGif
struct DmaEntry *StaticSubModel::addD4LitInstanceWithGif(struct MAm4 *subModelToInstance, void *parent_instance, struct DmaEntry *prev, struct DmaBuffer *dmaBuffer, struct MAv4 positionAndStScale, unsigned int viewport, int alpha, bool fadeTest, unsigned int reg, uint64 data, bool noDirectionalAmbient) {
	struct SLitStaticInstance *lit = (struct SLitStaticInstance *)parent_instance;
	const unsigned int instanceSizeInQW = 0x14;
	struct DmaEntry *thisEntry = smAddInstanceEntry(dmaBuffer, prev, 0xe, this->vuInstanceAddress_m);
	struct VuD4LitDLInstanceWithGif *gifInstance = (struct VuD4LitDLInstanceWithGif *)&thisEntry->_anon0.refEntry.nextTag;
	smSetObjectToWorld(gifInstance, subModelToInstance);
	// GIF tag (A+D, 1 register) + its data, sent by the microprogram
	gifInstance->gifTag_m[1] = 0x10000000;
	gifInstance->gifTag_m[2] = 0xe;
	gifInstance->gifData_m[0] = (unsigned int)(data & 0xffffffffu);
	gifInstance->gifData_m[1] = (unsigned int)(data >> 32);
	gifInstance->gifTag_m[0] = 0x8001;
	gifInstance->gifData_m[2] = reg;
	smSetCommon(gifInstance, viewport, alpha, instanceSizeInQW, positionAndStScale);
	unsigned int lightMode = (int)lit->eConfig == 1 ? 2 : 1;
	gifInstance->localLight_m = ((unsigned int)fadeTest << 2) | (smFadeAlphaBit(this->geometryType_m) << 3) | lightMode
		| ((unsigned int)noDirectionalAmbient << 4) | 0x20;
	gifInstance->alpha_m = (uint32)alpha;
	smWeights(this->flags_m, &gifInstance->reflectiveWeight_m, &gifInstance->emissiveWeight_m);
	gifInstance->stTransform1_m[0] = AP_F4(stTransform_g.m_Matrix.col[0])[0];
	gifInstance->stTransform1_m[1] = AP_F4(stTransform_g.m_Matrix.col[0])[1];
	gifInstance->qwalign_m[0] = 0;
	gifInstance->qwalign_m[1] = 0;
	gifInstance->stTransform2_m[1] = AP_F4(stTransform_g.m_Matrix.col[2])[1];
	gifInstance->stTransform2_m[0] = AP_F4(stTransform_g.m_Matrix.col[2])[0];
	smSetLights(gifInstance->ambientColour_m, gifInstance->sunDirection_m, gifInstance->sunColour_m, lit);
	gifInstance->prim_m = (this->flags_m & 2) != 0 ? 0x21 : 0x24;
	smFinish(this, thisEntry, instanceSizeInQW);
	return thisEntry;
	// locals in the PS2 build (incl. inlined callees):
	// bool fadeTest;
	// unsigned int reg;
	// uint64 data;
	// bool noDirectionalAmbient;
	// unsigned int instanceVuAddr;
	// unsigned int instanceSizeInQW;
	// unsigned int instanceOffset;
	// unsigned int instanceLoadSizeInQW;
	// struct VuD4LitDLInstanceWithGif *instance;
	// struct MAm4 subModelToWorld;
	// float reflectiveWeight;
	// float emissiveWeight;
	// struct DmaBuffer *buffer;
	// struct DmaEntry *prev;
	// struct DmaEntry *thisEntry;
	// struct DmaEntry *link;
	// struct DmaEntry *result;
	// struct DmaEntry *nextEntry;
	// unsigned int destVUAddress;
	// unsigned int count;
	// struct MAm4 &rhs;
	// unsigned int viewport;
	// unsigned int alpha;
	// unsigned int sizeInQW;
	// struct MAv4 positionAndStScale;
	// bool fadeAlpha;
	// float reflective;
	// float emissive;
	// struct MAv4 x;
	// struct MAv4 tint;
	// struct MAv4 src;
}

// 0x329a70 StaticSubModel::addLitInstance
struct DmaEntry *StaticSubModel::addLitInstance(struct MAm4 *subModelToInstance, void *parent_instance, struct DmaEntry *prev, struct DmaBuffer *dmaBuffer, struct MAv4 positionAndStScale, unsigned int viewport, int alpha, bool fadeTest) {
	// locals in the PS2 build (incl. inlined callees):
	// bool fadeTest;
	// unsigned int instanceVuAddr;
	// unsigned int instanceSizeInQW;
	// unsigned int instanceOffset;
	// unsigned int instanceLoadSizeInQW;
	// struct VuLitDLInstance *instance;
	// struct MAm4 subModelToWorld;
	// struct DmaBuffer *buffer;
	// struct DmaEntry *prev;
	// struct DmaEntry *thisEntry;
	// struct DmaEntry *link;
	// struct DmaEntry *result;
	// struct DmaEntry *nextEntry;
	// unsigned int destVUAddress;
	// unsigned int count;
	// struct MAm4 &rhs;
	// unsigned int viewport;
	// unsigned int alpha;
	// unsigned int sizeInQW;
	// struct MAv4 positionAndStScale;
	// bool fadeAlpha;
	// struct MAv4 tint;
	// struct MAv4 src;
	// struct MAv4 x;
	struct SLitStaticInstance *lit = (struct SLitStaticInstance *)parent_instance;
	const unsigned int instanceSizeInQW = 0x10;
	struct DmaEntry *thisEntry = smAddInstanceEntry(dmaBuffer, prev, 9, this->vuInstanceAddress_m);
	struct VuLitDLInstance *instance = (struct VuLitDLInstance *)&thisEntry->_anon0.refEntry.nextTag;
	smSetObjectToWorld(instance, subModelToInstance);
	smSetCommon(instance, viewport, alpha, instanceSizeInQW, positionAndStScale);
	unsigned int lightMode = (int)lit->eConfig == 1 ? 2 : 1;
	instance->localLight_m = ((unsigned int)fadeTest << 2) | lightMode;
	instance->alpha_m = (uint32)alpha;
	instance->qwalign_m[0] = 0;
	smSetLights(instance->ambientColour_m, instance->sunDirection_m, instance->sunColour_m, lit);
	instance->prim_m = (this->flags_m & 2) != 0 ? 1 : 4;
	smFinish(this, thisEntry, instanceSizeInQW);
	return thisEntry;
}

// addModel builds SLitStaticInstance copies in its own stack frame. The PS2 compiler gave the '+' copy (sp+0x60) and
// the later copies (sp+0x20) overlapping slots, and the later copies read from the '+' one (a dangling pointer in
// the original source), so the frame is kept as raw bytes at the PS2 sp offsets: the overlap behaves as on the PS2.
static_assert(offsetof(struct SLitStaticInstance, colour) == 0x40, "SLitStaticInstance layout");
static_assert(offsetof(struct SLitStaticInstance, whichSubstance) == 0x50, "SLitStaticInstance layout");
static_assert(offsetof(struct SLitStaticInstance, eLOD) == 0x60, "SLitStaticInstance layout");
static_assert(offsetof(struct SLitStaticInstance, ambColour) == 0x70, "SLitStaticInstance layout");
static_assert(offsetof(struct SLitStaticInstance, light) == 0x80, "SLitStaticInstance layout");
static_assert(offsetof(struct SLitStaticInstance, eConfig) == 0xa0, "SLitStaticInstance layout");

static inline void smW32(uint8 *p, unsigned int off, uint32_t v) { memcpy(p + off, &v, 4); }
static inline uint32_t smR32(const uint8 *p, unsigned int off) { uint32_t v; memcpy(&v, p + off, 4); return v; }
static inline void smWF4(uint8 *p, unsigned int off, float x, float y, float z, float w) {
	float v[4] = { x, y, z, w };
	memcpy(p + off, v, 16);
}
static inline void smCopy16(uint8 *dst, unsigned int dOff, const uint8 *src, unsigned int sOff) {
	uint8 t[16];
	memcpy(t, src + sOff, 16);
	memcpy(dst + dOff, t, 16);
}

// SLitStaticInstance(SStaticInstance &) as inlined: defaults, then the SStaticInstance part copied from src
// (colour and distanceFromCamera keep the defaults), in the PS2 store order.
static void smCopyLit(uint8 *dst, const uint8 *src) {
	smW32(dst, 0x54, 0xccccccccu);                  // hModel default
	smW32(dst, 0x50, 0);                            // whichSubstance
	smW32(dst, 0x58, 1);                            // roomMask
	smWF4(dst, 0x40, 1.0f, 1.0f, 1.0f, 0.0f);       // colour
	smW32(dst, 0x5c, 0);                            // distanceFromCamera = 0.0f
	smW32(dst, 0x60, smR32(src, 0x60));             // eLOD
	smW32(dst, 0x64, smR32(src, 0x64));             // fAlpha
	smW32(dst, 0x54, smR32(src, 0x54));             // hModel
	smCopy16(dst, 0x00, src, 0x00);                 // mtxWorldTransform
	smCopy16(dst, 0x10, src, 0x10);
	smCopy16(dst, 0x20, src, 0x20);
	smCopy16(dst, 0x30, src, 0x30);
	smW32(dst, 0x58, smR32(src, 0x58));             // roomMask
	smW32(dst, 0x50, smR32(src, 0x50));             // whichSubstance
}

// currentViewport_g world-to-screen of pos; behind the camera -> fog 0xff << 56, else getFogValue(z / w * 16)
static uint64 smFogAt(const float *pos) {
	struct MAm4 &worldToScreen = currentViewport_g->getWorldToScreen();
	float r[4];
	for (int l = 0; l < 4; l++) {
		float acc = AP_F4(worldToScreen.m_Matrix.col[0])[l] * pos[0];
		acc = acc + AP_F4(worldToScreen.m_Matrix.col[1])[l] * pos[1];
		acc = acc + AP_F4(worldToScreen.m_Matrix.col[2])[l] * pos[2];
		r[l] = acc + AP_F4(worldToScreen.m_Matrix.col[3])[l] * pos[3];
	}
	if (r[3] < 0.0f) return 0xff00000000000000ull;
	return getFogValue((r[2] / r[3]) * 16.0f);
}

// vftoi0 (truncate, saturating) then vitof0
static float smTruncF(float v) {
	int32_t i;
	if (v >= 2147483648.0f) i = 0x7fffffff;
	else if (v <= -2147483648.0f) i = (int32_t)0x80000000u;
	else i = (int32_t)v;
	return (float)i;
}

// 0x329d90 StaticSubModel::addModel
void StaticSubModel::addModel(struct DisplayList *displayList, struct MAm4 *subModelToInstance, void *instance, struct MAv4 positionAndStScale, unsigned int viewport, bool localLights, int alpha, bool fadeTest) {
	// locals in the PS2 build (incl. inlined callees):
	// bool fadeTest;
	// struct DmaBuffer *dmaBuffer;
	// unsigned int whichSubstance;
	// struct Substance *substance;
	// uint64 fogValue;
	// unsigned int which;
	// struct SLitStaticInstance litInstance;
	// struct MAv4 screenPosition;
	// uint128_t t2;
	// uint128_t t1;
	// float distance;
	// MAreal dummy;
	// float treeRange;
	// float treeOffset;
	// float colourVariation;
	// float brightnessVariation;
	// MAreal result;
	// MAreal x;
	// MAreal y;
	// MAreal z;
	// struct DmaEntry *geometryEntry;
	// uint8 thisFrame;
	// unsigned int instanceSize;
	// struct DmaEntry *displayListStart;
	// struct DmaEntry *displayListEnd;
	// unsigned int lastFrame;
	// struct DmaEntry *prev;
	// unsigned int addr;
	struct DmaBuffer *dmaBuffer = &displayList->dmaBuffer_m;
	unsigned int whichSubstance = (unsigned int)((struct SInstanceBase *)instance)->whichSubstance;
	struct Material *material = dpl_ptr32<struct Material>(this->_anon0.material_m);
	struct Substance *substance;
	if (material->materialType_m == 1) substance = material->getAnimatedSubstance();
	else {
		unsigned int n = material->numSubstances_m;
		unsigned int index = n != 0 ? whichSubstance % n : whichSubstance;   // divu: HI = rs when dividing by 0
		substance = dpl_ptr32<struct Substance>(dpl_ptr32<struct SubstanceReference>(material->_anon12.firstSubstanceReference_m)[index]._anon0.substance_m);
	}
	// stTransform_g = identity (vmr32 shuffles of vf0)
	AP_SET4(stTransform_g.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(stTransform_g.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(stTransform_g.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
	AP_SET4(stTransform_g.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
	if ((substance->flags_m & 3) == 3) {   // scrolling substance
		float speed = substanceScrollSpeed_g * 60.0f;
		float rate = (float)(int)(substance->flags_m & 0xf0) * BITCAST(float, 0x3b888889u);   // 1/240
		float t = renderer_g->gameTime_m * speed;
		float scroll = fmodf(t * rate, 1.0f);
		AP_F4(stTransform_g.m_Matrix.col[2])[0] = 1.0f - scroll;
	}
	// the PS2 stack frame region holding the SLitStaticInstance copies (sp+0x20 and sp+0x60, overlapping)
	alignas(16) uint8 frame[0x110];
	memset(frame, 0, sizeof frame);
	uint8 *litA = frame + 0x60;
	uint8 *litB = frame + 0x20;
	uint64 data = 0;
	void *parent = instance;
	if (substance->bin_m == 0x2b) {
		smCopyLit(litA, (const uint8 *)parent);
		smW32(litA, 0xa0, 1);   // eConfig
		float pos[4];
		memcpy(pos, litA + 0x30, 16);
		data = smFogAt(pos);
		struct PS2Viewport *vp = currentViewport_g;
		parent = litA;
		localLights = true;
		smCopy16(litA, 0x70, (const uint8 *)&vp->ambientColour_m, 0);   // ambColour
		const float *lc = AP_F4(vp->lightColours_m[0].m_Vector);
		float brightness = vp->brightness_m;
		smWF4(litA, 0x90, lc[0] * brightness, lc[1] * brightness, lc[2] * brightness, lc[3] * brightness);   // light.vColour
		smCopy16(litA, 0x80, (const uint8 *)&vp->lightDirections_m[0], 0);   // light.vDir
	}
	if (substance->bin_m == 0x29) {
		smCopyLit(litB, (const uint8 *)parent);
		smW32(litB, 0xa0, 1);   // eConfig
		float pos[4];
		memcpy(pos, litB + 0x30, 16);
		data = smFogAt(pos);
		parent = litB;
		localLights = true;
		smWF4(litB, 0x90, 0.0f, 0.0f, 0.0f, 0.0f);   // light.vColour
		smCopy16(litB, 0x70, (const uint8 *)&renderer_g->moodSettings_m.treeWallColour, 0);   // ambColour
		smWF4(litB, 0x80, 0.0f, 0.0f, 0.0f, 0.0f);   // light.vDir
	} else if ((((const uint8 *)binProperties_g)[substance->bin_m * 2 + 1] & 1) != 0) {   // tree lighting
		smCopyLit(litB, (const uint8 *)parent);
		float pos[4];
		memcpy(pos, litB + 0x30, 16);
		smW32(litB, 0xa0, 1);   // eConfig
		struct PS2Viewport *vp = renderer_g->currentViewport_m;
		float ambient[4], lightDir[4], sunColour[4], toCamera[4];
		memcpy(ambient, AP_F4(vp->ambientColour_m.m_Vector), 16);
		memcpy(lightDir, AP_F4(vp->lightDirections_m[0].m_Vector), 16);
		float brightness = vp->brightness_m;
		const float *cam = AP_F4(vp->cameraPosition_m.m_Vector);
		for (int l = 0; l < 4; l++) toCamera[l] = cam[l] - pos[l];
		const float *lc = AP_F4(vp->lightColours_m[0].m_Vector);
		for (int l = 0; l < 4; l++) sunColour[l] = lc[l] * brightness;
		data = smFogAt(pos);
		float len2 = toCamera[0] * toCamera[0];
		len2 = len2 + toCamera[1] * toCamera[1];
		len2 = len2 + toCamera[2] * toCamera[2];
		len2 = len2 + toCamera[3] * toCamera[3];
		float q = 1.0f / sqrtf(len2);   // vrsqrt
		float dot = lightDir[0] * (toCamera[0] * q);
		dot = dot + lightDir[1] * (toCamera[1] * q);
		dot = dot + lightDir[2] * (toCamera[2] * q);
		dot = dot + lightDir[3] * (toCamera[3] * q);
		float px = pos[0] * BITCAST(float, 0x40490fdbu);   // pi
		float frac = fabsf(px - smTruncF(px));
		struct RendererMoodSettings &mood = renderer_g->moodSettings_m;
		float light = mood.treeOffset + mood.treeRange * dot;
		parent = litB;
		localLights = true;
		smWF4(litB, 0x80, 0.0f, 0.0f, 0.0f, 0.0f);   // light.vDir
		light = light < 0.0f ? 0.0f : light;   // max.s(light, 0)
		float bv = mood.treeBrightnessVariation * frac;
		float cv = mood.treeColourVariation * frac;
		float mix[4] = { 0.0f + bv, cv + bv, cv + bv, 0.0f + 0.0f };
		float colour[4], amb[4];
		for (int l = 0; l < 4; l++) {
			float sun = sunColour[l] * light;
			colour[l] = sun - sun * mix[l];
			amb[l] = ambient[l] - ambient[l] * mix[l];
		}
		smWF4(litB, 0x90, colour[0], colour[1], colour[2], colour[3]);   // light.vColour
		smWF4(litB, 0x70, amb[0], amb[1], amb[2], amb[3]);               // ambColour
	}
	if ((this->flags_m & 0x38) >> 3 == 4) {   // no mood lighting: unlit copy
		smCopyLit(litB, (const uint8 *)parent);
		localLights = true;
		smWF4(litB, 0x70, 0.0f, 0.0f, 0.0f, 0.0f);   // ambColour
		parent = litB;
		smW32(litB, 0xa0, 0);   // eConfig
		smWF4(litB, 0x90, 0.0f, 0.0f, 0.0f, 0.0f);   // light.vColour (light.vDir is left as is)
	}
	uint8 thisFrame = (uint8)displayList->renderer_m->frameNumber_m;
	unsigned int geometryType = this->geometryType_m;
	unsigned int instanceSize;
	if (geometryType == 8) instanceSize = 0;   // PS2: break 1 (trap) here
	else if (geometryType < 8 || geometryType > 10) instanceSize = 0xe;
	else instanceSize = 0x12;
	uint32_t first = this->firstInstance_m;
	uint8 lastFrame = this->lastFrame_m;
	if (first != 0 && lastFrame == thisFrame) {
		uint32_t start = dpl_word32(dmaBuffer->bufferStart);
		uint32_t end = dpl_word32(dmaBuffer->bufferEnd);
		if (!(start < first) || !(first < end)) this->firstInstance_m = 0;
	}
	subModelSubstance = substance;
	struct DmaEntry *prev = nullptr;
	bool reuse = false;
	if (whichSubstance == 0 && lastFrame == thisFrame) {
		uint32_t cur = this->firstInstance_m;
		if (cur != 0 && !(0x1fdu < (unsigned int)this->vuInstanceAddress_m + instanceSize)) {
			prev = dpl_ptr32<struct DmaEntry>(cur);
			reuse = true;
		}
	}
	if (!reuse) {
		prev = displayList->addSubstance(substance, vuRendererSets_g[this->geometryType_m], nullptr, 0.0f, nullptr);
		this->lastFrame_m = thisFrame;
		this->numInstances_m = 0;
		this->vuInstanceAddress_m = 0xb3;
		struct DmaEntry *geometryEntry = addDmaRef(dmaBuffer, prev, dpl_ptr32<u_long128>(this->_anon12.rawGeometry_m), this->rawGeometrySizeInQW_m);
		unsigned int addr = vuRenderers_g[this->geometryType_m];
		geometryEntry->_anon0.refEntry.nextTag.p[1] = 0x10000000;
		geometryEntry->_anon0.refEntry.refTag.p[1] = 0x17000000;
		geometryEntry->_anon0.refEntry.refTag.p[0] = addr | 0x14000000;   // MSCAL
		geometryEntry->_anon0.refEntry.nextTag.p[0] = 0;
	}
	struct DmaEntry *entry;
	if (localLights) {
		if ((unsigned int)this->geometryType_m - 9 < 2) {
			uint8 bin = substance->bin_m;
			if ((((const uint8 *)binProperties_g)[bin * 2 + 1] & 1) != 0 || bin == 0x29 || bin == 0x2b)
				entry = addD4LitInstanceWithGif(subModelToInstance, parent, prev, dmaBuffer, positionAndStScale, viewport, alpha, fadeTest, 10, data, true);
			else
				entry = addD4LitInstance(subModelToInstance, parent, prev, dmaBuffer, positionAndStScale, viewport, alpha, fadeTest);
		} else {
			entry = addLitInstance(subModelToInstance, parent, prev, dmaBuffer, positionAndStScale, viewport, alpha, fadeTest);
		}
	} else if ((unsigned int)this->geometryType_m - 9 < 2) {
		entry = addD4Instance(subModelToInstance, parent, prev, dmaBuffer, positionAndStScale, viewport, alpha, fadeTest);
	} else {
		entry = addInstance(subModelToInstance, parent, prev, dmaBuffer, positionAndStScale, viewport, alpha, fadeTest);
	}
	this->firstInstance_m = dpl_word32(entry);
	if (whichSubstance != 0) {
		this->firstInstance_m = 0;
		this->lastFrame_m = 0xff;
	}
}

// 0x32a7e8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.

// 0x32a868 _GLOBAL_$I$z__Projects_PlatformCore_Ps2_PS2_Renderer_Renderer_staticmodel.cpp2jbaaa
void _GLOBAL__I_z__Projects_PlatformCore_Ps2_PS2_Renderer_Renderer_staticmodel_cpp2jbaaa() {
	// __static_initialization_and_destruction_0(1, 0xffff) inlined: stTransform_g = identity
	float *m = AP_F4(stTransform_g);
	for (int i = 0; i < 16; i++) m[i] = (i % 5 == 0) ? 1.0f : 0.0f;
}

