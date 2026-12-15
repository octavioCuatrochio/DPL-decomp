// STATUS: PORTED untested: 0x324e08 0x325190(addInstance/addLitInstance: PS2 crashes on random prev/buffer) 0x3257c0(addModel: null material) | asm-reviewed line by line 2026-12-12: 0x3257c0 0x324e08 0x325190
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/pedmodel.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/pedmodel.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <cstring>

static void pdSt32(void *at, uint32_t v) { memcpy(at, &v, 4); }

// dma.h (inlined): take dataSizeInQW+1 qwords from the buffer as a NEXT tag and splice it after prev, whose
// next word sits after its tag (+qwc qwords when prev->id & 0x40). Returns the new entry.
static struct DmaEntry *pdAddNext(struct DmaBuffer *buffer, struct DmaEntry *prev, unsigned int dataSizeInQW) {
	struct DmaEntry *thisEntry = (struct DmaEntry *)buffer->firstEmpty;
	buffer->firstEmpty = (u_long128 *)((uint8 *)thisEntry + dataSizeInQW * 16 + 0x10);
	thisEntry->_anon0.refEntry.refTag.qwc = (uint16)dataSizeInQW;
	thisEntry->_anon0.refEntry.refTag.id = 0x20;
	uint8 *link = (uint8 *)prev;
	uint8 linkId = link[3];
	unsigned int offset = linkId & 0x10;
	if ((linkId & 0x40) != 0) offset = (offset + prev->_anon0.refEntry.refTag.qwc) & 0xff;
	uint32_t nextEntry;
	memcpy(&nextEntry, link + offset + 4, 4);
	dpl_store32(link + offset + 4, thisEntry);
	thisEntry->_anon0.refEntry.refTag.next = nextEntry;
	return thisEntry;
}

// VU0 4x4 multiply: m * v (ACC = c0*x; += c1*y; += c2*z; + c3*w)
static void pdMulCol(const struct MAm4 &m, const float *v, float *out) {
	for (int l = 0; l < 4; l++) {
		float acc = AP_F4(m.m_Matrix.col[0])[l] * v[0];
		acc = acc + AP_F4(m.m_Matrix.col[1])[l] * v[1];
		acc = acc + AP_F4(m.m_Matrix.col[2])[l] * v[2];
		out[l] = acc + AP_F4(m.m_Matrix.col[3])[l] * v[3];
	}
}

// 0x324d48 disableAA
bool disableAA(struct MAm4 *instanceToWorld) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 objectToCamera;
	// struct MAm4 &rhs;
	// uint128_t m3;
	// uint128_t m2;
	// uint128_t m1;
	// uint128_t m0;
	// MAreal result;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float instanceToWorld_y;
  float instanceToWorld_z;
  float instanceToWorld_w;
  
                    /* inlined from z:/projects/maths/mamatricesFirst.h */
  fVar4 = AP_F4((instanceToWorld->m_Matrix).col[3])[0];
  instanceToWorld_y = AP_F4((instanceToWorld->m_Matrix).col[3])[1];
  instanceToWorld_z = AP_F4((instanceToWorld->m_Matrix).col[3])[2];
  instanceToWorld_w = AP_F4((instanceToWorld->m_Matrix).col[3])[3];
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
  fVar1 = AP_F4((worldToCamera_g->m_Matrix).col[0])[0] * fVar4 +
          AP_F4((worldToCamera_g->m_Matrix).col[1])[0] * instanceToWorld_y +
          AP_F4((worldToCamera_g->m_Matrix).col[2])[0] * instanceToWorld_z +
          AP_F4((worldToCamera_g->m_Matrix).col[3])[0] * instanceToWorld_w;
  fVar2 = AP_F4((worldToCamera_g->m_Matrix).col[0])[1] * fVar4 +
          AP_F4((worldToCamera_g->m_Matrix).col[1])[1] * instanceToWorld_y +
          AP_F4((worldToCamera_g->m_Matrix).col[2])[1] * instanceToWorld_z +
          AP_F4((worldToCamera_g->m_Matrix).col[3])[1] * instanceToWorld_w;
  fVar3 = AP_F4((worldToCamera_g->m_Matrix).col[0])[2] * fVar4 +
          AP_F4((worldToCamera_g->m_Matrix).col[1])[2] * instanceToWorld_y +
          AP_F4((worldToCamera_g->m_Matrix).col[2])[2] * instanceToWorld_z +
          AP_F4((worldToCamera_g->m_Matrix).col[3])[2] * instanceToWorld_w;
  fVar4 = AP_F4((worldToCamera_g->m_Matrix).col[0])[3] * fVar4 +
          AP_F4((worldToCamera_g->m_Matrix).col[1])[3] * instanceToWorld_y +
          AP_F4((worldToCamera_g->m_Matrix).col[2])[3] * instanceToWorld_z +
          AP_F4((worldToCamera_g->m_Matrix).col[3])[3] * instanceToWorld_w;
                    /* inlined from z:/projects/maths/mamatricesFirst.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/mamatricesFirst.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/mamatricesFirst.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* end of inlined section */
  return pedAADistance_g * pedAADistance_g <
         fVar1 * fVar1 + fVar2 * fVar2 + fVar3 * fVar3 + fVar4 * fVar4;
}

// 0x324e08 PedSubModel::addInstance
struct DmaEntry *PedSubModel::addInstance(void *parent_instance, struct DmaEntry *prev, struct DmaBuffer *dmaBuffer, struct MAv4 positionAndStScale, unsigned int viewport, unsigned int numBones) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int instanceVuAddr;
	// unsigned int instanceSizeInQW;
	// unsigned int instanceOffset;
	// unsigned int instanceLoadSizeInQW;
	// struct VuPedInstance *instance;
	// struct MAm4 *instanceToWorld;
	// struct MAm4 subModelToWorld;
	// struct MAm4 *boneToObject;
	// struct DmaBuffer *buffer;
	// struct DmaEntry *prev;
	// unsigned int dataSizeInQW;
	// struct DmaEntry *thisEntry;
	// struct DmaEntry *link;
	// struct DmaEntry *result;
	// struct DmaEntry *nextEntry;
	// unsigned int destVUAddress;
	// unsigned int count;
	// unsigned int viewport;
	// unsigned int sizeInQW;
	// ELodType lhs;
	// float alpha;
	// struct MAv4 positionAndStScale;
	// unsigned int numBones;
	// unsigned int i;
	// struct MAm4 boneToWorld;
	// uint128_t m3;
	// uint128_t m2;
	// uint128_t m1;
	// uint128_t m0;
	struct SPS2SimpleBonedInstance *parent = (struct SPS2SimpleBonedInstance *)parent_instance;
	unsigned int instanceVuAddr = this->vuInstanceAddress_m;
	if (numBones > 0x20 && this->geometryType_m != 2) numBones = 0x20;
	unsigned int instanceSizeInQW;
	if (this->geometryType_m == 2 && numBones < 0x19) instanceSizeInQW = numBones * 16 + 0xf;
	else instanceSizeInQW = numBones * 8 + 0xf;
	struct DmaEntry *thisEntry = pdAddNext(dmaBuffer, prev, numBones * 3 + 5);
	unsigned int destVUAddress = instanceVuAddr + 6;
	const unsigned int count = 6;   // vif.h UNPACK V4-32, num 0x100 encodes as 0
	uint32_t unpack = destVUAddress | 0x4000 | ((count == 0x100 ? 0u : count) << 16) | 0x68000000;
	thisEntry->_anon0.refEntry.refTag.p[0] = 0;
	struct VuPedInstance *instance = (struct VuPedInstance *)&thisEntry->_anon0.refEntry.nextTag;
	instance->localLight_m = 0;
	thisEntry->_anon0.refEntry.refTag.p[1] = unpack;
	if (disableAA(&parent->mtxWorldTransform)) instance->viewport_m = viewport * 0x1d;
	else instance->viewport_m = viewport * 0x1d | 0x80;
	instance->sizeInQW_m = instanceSizeInQW;
	float alpha = 1.0f;
	if (((unsigned int)parent->eLOD & 0x80) != 0) alpha = parent->alpha;
	instance->alpha_m = alpha;
	const float *pos = AP_F4(positionAndStScale.m_Vector);
	instance->positionScale_m[0] = pos[0];
	instance->positionScale_m[1] = pos[1];
	instance->positionScale_m[2] = pos[2];
	instance->stScale_m = pos[3];
	if (this->geometryType_m != 2) instance->numBones_m = numBones;
	else if (numBones < 0x19) instance->numBones_m = numBones * 2;
	else instance->numBones_m = numBones;
	struct MAm4 subModelToWorld = parent->mtxWorldTransform;
	struct MAm4 *boneToObject = parent->mtxBoneTransforms;
	bool newFormat = numBones < 0x19;
	for (unsigned int i = 0; i < numBones; i++, boneToObject++) {
		struct MAm4 boneToWorld;
		for (int c = 0; c < 4; c++) {
			float v[4];
			memcpy(v, &boneToObject->m_Matrix.col[c], 16);
			pdMulCol(subModelToWorld, v, AP_F4(boneToWorld.m_Matrix.col[c]));
		}
		if (this->geometryType_m == 2) instance->setBoneToWorld(destVUAddress, i, &boneToWorld, newFormat);
		else instance->setBoneToWorld(destVUAddress, i, &boneToWorld, false);
	}
	instance->qwalign_m[1] = 0;
	instance->qwalign_m[0] = 0;
	this->numInstances_m = (uint8)(this->numInstances_m + 1);
	thisEntry->_anon0.refEntry.refTag.p[0] = (uint32_t)this->numInstances_m | 0x4000000;
	this->vuInstanceAddress_m = (uint16)(this->vuInstanceAddress_m + instanceSizeInQW);
	return thisEntry;
}

// 0x325190 PedSubModel::addLitInstance
struct DmaEntry *PedSubModel::addLitInstance(void *parent_instance, struct DmaEntry *prev, struct DmaBuffer *dmaBuffer, struct MAv4 positionAndStScale, unsigned int viewport, unsigned int numBones) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int instanceVuAddr;
	// unsigned int instanceSizeInQW;
	// unsigned int instanceOffset;
	// unsigned int instanceLoadSizeInQW;
	// struct VuLitPedInstance *instance;
	// struct MAm4 *instanceToWorld;
	// struct MAm4 subModelToWorld;
	// struct MAm4 *boneToObject;
	// struct DmaBuffer *buffer;
	// struct DmaEntry *prev;
	// unsigned int dataSizeInQW;
	// struct DmaEntry *thisEntry;
	// struct DmaEntry *link;
	// struct DmaEntry *result;
	// struct DmaEntry *nextEntry;
	// unsigned int destVUAddress;
	// unsigned int count;
	// unsigned int viewport;
	// unsigned int sizeInQW;
	// ELodType lhs;
	// float alpha;
	// struct MAv4 positionAndStScale;
	// unsigned int numBones;
	// unsigned int i;
	// struct MAm4 boneToWorld;
	// uint128_t m3;
	// uint128_t m2;
	// uint128_t m1;
	// uint128_t m0;
	// struct MAv4 tint;
	// struct MAv4 src;
	// struct MAv4 sunDirection;
	struct SPS2LitSimpleBonedInstance *parent = (struct SPS2LitSimpleBonedInstance *)parent_instance;
	unsigned int instanceVuAddr = this->vuInstanceAddress_m;
	if (numBones > 0x20 && this->geometryType_m != 2) numBones = 0x20;
	unsigned int instanceSizeInQW;
	if (this->geometryType_m == 2 && numBones < 0x19) instanceSizeInQW = numBones * 16 + 0xf;
	else instanceSizeInQW = numBones * 8 + 0xf;
	struct DmaEntry *thisEntry = pdAddNext(dmaBuffer, prev, numBones * 3 + 7);
	unsigned int destVUAddress = instanceVuAddr + 6;
	const unsigned int count = 9;   // vif.h UNPACK V4-32, num 0x100 encodes as 0
	uint32_t unpack = destVUAddress | 0x4000 | ((count == 0x100 ? 0u : count) << 16) | 0x68000000;
	thisEntry->_anon0.refEntry.refTag.p[1] = unpack;
	struct VuLitPedInstance *instance = (struct VuLitPedInstance *)&thisEntry->_anon0.refEntry.nextTag;
	thisEntry->_anon0.refEntry.refTag.p[0] = 0;
	instance->localLight_m = (int)parent->eConfig == 1 ? 2 : 1;
	if (disableAA(&parent->mtxWorldTransform)) instance->viewport_m = viewport * 0x1d;
	else instance->viewport_m = viewport * 0x1d | 0x80;
	instance->sizeInQW_m = instanceSizeInQW;
	float alpha = 1.0f;
	if (((unsigned int)parent->eLOD & 0x80) != 0) alpha = parent->alpha;
	instance->alpha_m = alpha;
	const float *pos = AP_F4(positionAndStScale.m_Vector);
	instance->positionScale_m[0] = pos[0];
	instance->positionScale_m[1] = pos[1];
	instance->positionScale_m[2] = pos[2];
	instance->stScale_m = pos[3];
	if (this->geometryType_m != 2) instance->numBones_m = numBones;
	else if (numBones < 0x19) instance->numBones_m = numBones * 2;
	else instance->numBones_m = numBones;
	struct MAm4 subModelToWorld = parent->mtxWorldTransform;
	struct MAm4 *boneToObject = parent->mtxBoneTransforms;
	bool newFormat = numBones < 0x19;
	for (unsigned int i = 0; i < numBones; i++, boneToObject++) {
		struct MAm4 boneToWorld;
		for (int c = 0; c < 4; c++) {
			float v[4];
			memcpy(v, &boneToObject->m_Matrix.col[c], 16);
			pdMulCol(subModelToWorld, v, AP_F4(boneToWorld.m_Matrix.col[c]));
		}
		if (this->geometryType_m == 2) instance->setBoneToWorld(destVUAddress, i, &boneToWorld, newFormat);
		else instance->setBoneToWorld(destVUAddress, i, &boneToWorld, false);
	}
	// lights: colour * tint clamped to 1 (min.s 1.0, x), sun direction negated
	const float *ambient = AP_F4(parent->ambientColour.m_Vector);
	const float *aTint = AP_F4(ambientTint.m_Vector);
	float v;
	v = ambient[0] * aTint[0]; instance->ambientColour_m[0] = 1.0f < v ? 1.0f : v;
	v = ambient[1] * aTint[1]; instance->ambientColour_m[1] = 1.0f < v ? 1.0f : v;
	v = ambient[2] * aTint[2]; instance->ambientColour_m[2] = 1.0f < v ? 1.0f : v;
	const float *sunDir = AP_F4(parent->sunDirection.m_Vector);
	instance->sunDirection_m[0] = 0.0f - sunDir[0];
	instance->sunDirection_m[1] = 0.0f - sunDir[1];
	instance->sunDirection_m[2] = 0.0f - sunDir[2];
	const float *sunC = AP_F4(parent->sunColour.m_Vector);
	const float *sTint = AP_F4(sunTint.m_Vector);
	v = sunC[0] * sTint[0]; instance->sunColour_m[0] = 1.0f < v ? 1.0f : v;
	v = sunC[1] * sTint[1]; instance->sunColour_m[1] = 1.0f < v ? 1.0f : v;
	v = sunC[2] * sTint[2]; instance->sunColour_m[2] = 1.0f < v ? 1.0f : v;
	instance->qwalign_m[0] = 0;
	this->numInstances_m = (uint8)(this->numInstances_m + 1);
	thisEntry->_anon0.refEntry.refTag.p[0] = (uint32_t)this->numInstances_m | 0x4000000;
	this->vuInstanceAddress_m = (uint16)(this->vuInstanceAddress_m + instanceSizeInQW);
	return thisEntry;
}

// 0x325650 PedSubModel::addModelGeometry
struct DmaEntry *PedSubModel::addModelGeometry(struct DmaEntry *prev, struct DmaBuffer *dmaBuffer) {
	// locals in the PS2 build (incl. inlined callees):
	// struct DmaEntry *geometryEntry;
	// struct DmaNextEntry *entry;
	// unsigned int addr;
	this->vuInstanceAddress_m = 0xb3;
	this->numInstances_m = 0;
	if (this->geometryType_m == 2) {
		struct DmaEntry *entry = addDmaNext(dmaBuffer, prev, 1);
		uint8 *p = (uint8 *)entry;
		pdSt32(p + 0x8, 0x300023e);
		pdSt32(p + 0xc, 0x20000e1);
		pdSt32(p + 0x10, 0x13000000);
		pdSt32(p + 0x14, 0);
		pdSt32(p + 0x18, 0);
		pdSt32(p + 0x1c, 0);
		prev = entry;
	}
	struct DmaEntry *geometryEntry = addDmaRef(dmaBuffer, prev, dpl_ptr32<u_long128>(this->_anon12.rawGeometry_m), this->rawGeometrySizeInQW_m);
	uint8 *g = (uint8 *)geometryEntry;
	unsigned int addr = vuRenderers_g[this->geometryType_m];
	pdSt32(g + 0xc, 0x17000000);
	pdSt32(g + 0x18, 0);
	pdSt32(g + 0x8, addr | 0x14000000);   // MSCAL addr
	pdSt32(g + 0x1c, 0x10000000);
	if (this->geometryType_m != 2) return geometryEntry;
	struct DmaEntry *entry = addDmaNext(dmaBuffer, geometryEntry, 2);
	uint8 *p = (uint8 *)entry;
	pdSt32(p + 0x8, 0x30001fe);
	pdSt32(p + 0xc, 0x2000101);
	pdSt32(p + 0x10, 0x13000000);
	pdSt32(p + 0x14, 0x20000000);
	pdSt32(p + 0x18, 0x3f3f3f3f);
	pdSt32(p + 0x1c, 0xae | 0x14000 | 0x60000000 | 0x10000000);
	pdSt32(p + 0x20, 0x37f);
	pdSt32(p + 0x24, 0);
	pdSt32(p + 0x28, 0);
	pdSt32(p + 0x2c, 0);
	return entry;
}

// 0x3257c0 PedSubModel::addModel
void PedSubModel::addModel(struct DisplayList *displayList, void *parent_instance, struct MAv4 positionAndStScale, unsigned int viewport, unsigned int numBones, bool localLights) {
	// locals in the PS2 build (incl. inlined callees):
	// struct DmaBuffer *dmaBuffer;
	// unsigned int whichSubstance;
	// float scale;
	// float oldStScale;
	// struct Substance *substance;
	// MAreal s;
	// MAreal dummy;
	// unsigned int which;
	// struct DmaEntry *geometryEntry;
	// uint thisFrame;
	struct SPS2SimpleBonedInstance *instance = (struct SPS2SimpleBonedInstance *)parent_instance;
	struct DmaBuffer *dmaBuffer = &displayList->dmaBuffer_m;
	float scale = instance->scale;
	struct MAv4 scaled = positionAndStScale;
	AP_F4(scaled.m_Vector)[0] = AP_F4(positionAndStScale.m_Vector)[0] * scale;
	AP_F4(scaled.m_Vector)[1] = AP_F4(positionAndStScale.m_Vector)[1] * scale;
	AP_F4(scaled.m_Vector)[2] = AP_F4(positionAndStScale.m_Vector)[2] * scale;
	struct Material *material = dpl_ptr32<struct Material>(_anon0.material_m);
	struct Substance *substance;
	if (material->materialType_m == 1) substance = material->getAnimatedSubstance();
	else {
		unsigned int n = material->numSubstances_m;
		unsigned int which = instance->whichSubstance;
		unsigned int index = n != 0 ? which % n : which; // divu: HI = rs when dividing by 0
		substance = dpl_ptr32<struct Substance>(dpl_ptr32<struct SubstanceReference>(material->_anon12.firstSubstanceReference_m)[index]._anon0.substance_m);
	}
	uint8 frame = (uint8)displayList->renderer_m->frameNumber_m;
	struct DmaEntry *entry = displayList->addSubstance(substance, vuRendererSets_g[geometryType_m], nullptr, 0.0f, nullptr);
	lastFrame_m = frame;
	vuInstanceAddress_m = 0xb3;
	addModelGeometry(entry, dmaBuffer);
	if (localLights) firstInstance_m = dpl_word32(addLitInstance(parent_instance, entry, dmaBuffer, scaled, viewport, numBones));
	else firstInstance_m = dpl_word32(addInstance(parent_instance, entry, dmaBuffer, scaled, viewport, numBones));
}

