// STATUS: PORTED untested: 0x33a228 0x33a4f0 0x33a6a8 0x33aa28 0x33ac98 0x33aef8 (PS2 crashes on random dmaBuffer/prev/material) | all untested asm-reviewed line by line 2026-12-12 (jump tables 0x44dbc0/0x44dbe0 checked)
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/carmodel.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/carmodel.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_data.h"
#include <cstring>

// dma.h addDmaNext + vif.h UNPACK (inlined in every add*Instance): takes (count*3+3)/4 + 1 qwords from the buffer
// as a NEXT tag, splices it after prev (whose next word sits after its tag, +qwc qwords when prev->id & 0x40),
// writes the UNPACK V4-32 of `count` qwords to VU address vuInstanceAddress_m + 6, and the instance's
// viewport (always | 0x80) and size.
static struct VuInstance *cmAddInstanceEntry(struct DmaBuffer *buffer, struct DmaEntry *prev, unsigned int count, unsigned int instanceVuAddr,
	unsigned int viewport, unsigned int sizeInQW, const struct MAv4 &positionAndStScale, struct DmaEntry **entryOut) {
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
	thisEntry->_anon0.refEntry.refTag.next = nextEntry;
	thisEntry->_anon0.refEntry.refTag.p[1] = unpack;
	struct VuInstance *instance = (struct VuInstance *)&thisEntry->_anon0.refEntry.nextTag;
	instance->viewport_m = viewport * 0x1d | 0x80;
	thisEntry->_anon0.refEntry.refTag.p[0] = 0;
	instance->sizeInQW_m = sizeInQW;
	const float *p = AP_F4(positionAndStScale.m_Vector);
	instance->positionScale_m[0] = p[0];
	instance->positionScale_m[1] = p[1];
	instance->positionScale_m[2] = p[2];
	instance->stScale_m = p[3];
	*entryOut = thisEntry;
	return instance;
}

// subModelToWorld (the instance's world transform) packed as the VU wants it: columns 1..3, xyz only (vmr32 shuffles)
static void cmSetObjectToWorld(struct VuInstance *instance, const struct MAm4 &m) {
	const float *c1 = AP_F4(m.m_Matrix.col[1]);
	const float *c2 = AP_F4(m.m_Matrix.col[2]);
	const float *c3 = AP_F4(m.m_Matrix.col[3]);
	float *o = instance->objectToWorld_m;
	o[0] = c1[0]; o[1] = c1[1]; o[2] = c1[2]; o[3] = c2[0];
	o[4] = c2[1]; o[5] = c2[2]; o[6] = c3[0]; o[7] = c3[1];
	o[8] = c3[2];
}

// damage zones (zeroed when the submodel has flag 1)
static void cmSetDamage(struct CarSubModel *self, float *damage1, float *damage2, struct SLinearMorphInstance *instance) {
	if ((self->flags_m & 1) != 0) {
		*damage1 = 0.0f;
		*damage2 = 0.0f;
	} else {
		*damage1 = instance->fZone1;
		*damage2 = instance->fZone2;
	}
}

// colour * tint, min.s(1.0, x)
static float cmClampTint(float colour, float tint) {
	float v = colour * tint;
	return 1.0f < v ? 1.0f : v;
}

static void cmSetLights(float *ambientColour, float *sunDirection, float *sunColour, struct SLitLinearMorphInstance *lit) {
	const float *amb = AP_F4(lit->ambColour.m_Vector);
	const float *aTint = AP_F4(ambientTint.m_Vector);
	ambientColour[0] = cmClampTint(amb[0], aTint[0]);
	ambientColour[1] = cmClampTint(amb[1], aTint[1]);
	ambientColour[2] = cmClampTint(amb[2], aTint[2]);
	const float *dir = AP_F4(lit->light.vDir.m_Vector);
	sunDirection[0] = 0.0f - dir[0];
	sunDirection[1] = 0.0f - dir[1];
	sunDirection[2] = 0.0f - dir[2];
	const float *col = AP_F4(lit->light.vColour.m_Vector);
	const float *sTint = AP_F4(sunTint.m_Vector);
	sunColour[0] = cmClampTint(col[0], sTint[0]);
	sunColour[1] = cmClampTint(col[1], sTint[1]);
	sunColour[2] = cmClampTint(col[2], sTint[2]);
}

// GS registers for the two env-map passes
static void cmSetEnvMap(unsigned int *envMap1TEX0, unsigned int *envMap2TEX0, uint32 *envMapAlpha, unsigned int *alphaRegOut,
	unsigned int *testRegOut, int envmapAlpha, uint64 alphaReg, uint64 testReg) {
	uint64 tex01 = getEnvMapTEX0(0);
	uint64 tex02 = getEnvMapTEX0(1);
	envMap1TEX0[0] = (unsigned int)tex01;
	envMap2TEX0[0] = (unsigned int)tex02;
	envMap1TEX0[1] = (unsigned int)(tex01 >> 32);
	*envMapAlpha = (unsigned int)envmapAlpha & 0xff;
	envMap2TEX0[1] = (unsigned int)(tex02 >> 32);
	alphaRegOut[0] = (unsigned int)alphaReg;
	alphaRegOut[1] = (unsigned int)(alphaReg >> 32);
	testRegOut[0] = (unsigned int)testReg;
	testRegOut[1] = (unsigned int)(testReg >> 32);
}

// 0x33a228 CarSubModel::addLitInstance
struct DmaEntry *CarSubModel::addLitInstance(void *par_instance, struct DmaEntry *prev, struct DmaBuffer *dmaBuffer, struct MAv4 positionAndStScale, unsigned int viewport, int alpha) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int instanceVuAddr;
	// unsigned int instanceOffset;
	// unsigned int instanceSizeInQW;
	// unsigned int instanceLoadSizeInQW;
	// struct VuLitCarInstance *instance;
	// struct MAm4 subModelToWorld;
	// struct DmaBuffer *buffer;
	// struct DmaEntry *prev;
	// struct DmaEntry *thisEntry;
	// struct DmaEntry *link;
	// struct DmaEntry *result;
	// struct DmaEntry *nextEntry;
	// unsigned int destVUAddress;
	// unsigned int count;
	// unsigned int viewport;
	// unsigned int sizeInQW;
	// struct MAv4 positionAndStScale;
	// float damage1;
	// float damage2;
	// unsigned int alpha;
	// struct MAv4 m2;
	// struct MAv4 m1;
	// struct MAv4 tint;
	// struct MAv4 src;
	// struct MAv4 sunDirection;
	struct SLitLinearMorphInstance *lit = (struct SLitLinearMorphInstance *)par_instance;
	const unsigned int instanceSizeInQW = 0x10;
	struct DmaEntry *thisEntry;
	struct VuLitCarInstance *instance = (struct VuLitCarInstance *)cmAddInstanceEntry(dmaBuffer, prev, 0xa, this->vuInstanceAddress_m,
		viewport, instanceSizeInQW, positionAndStScale, &thisEntry);
	struct MAm4 subModelToWorld = lit->mtxWorldTransform;
	instance->localLight_m = (int)lit->eConfig == 1 ? 2 : 1;
	cmSetDamage(this, &instance->damage1_m, &instance->damage2_m, lit);
	instance->alpha_m = (uint32)alpha;
	cmSetObjectToWorld(instance, subModelToWorld);
	cmSetLights(instance->ambientColour_m, instance->sunDirection_m, instance->sunColour_m, lit);
	instance->qwalign_m[1] = 0;
	instance->qwalign_m[0] = 0;
	this->vuInstanceAddress_m = (uint16)(this->vuInstanceAddress_m + instanceSizeInQW);
	return thisEntry;
}

// 0x33a4f0 CarSubModel::addUnlitInstance
struct DmaEntry *CarSubModel::addUnlitInstance(void *par_instance, struct DmaEntry *prev, struct DmaBuffer *dmaBuffer, struct MAv4 positionAndStScale, unsigned int viewport, int alpha) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int instanceVuAddr;
	// unsigned int instanceOffset;
	// unsigned int instanceSizeInQW;
	// unsigned int instanceLoadSizeInQW;
	// struct VuCarInstance *instance;
	// struct MAm4 subModelToWorld;
	// struct DmaBuffer *buffer;
	// struct DmaEntry *prev;
	// struct DmaEntry *thisEntry;
	// struct DmaEntry *link;
	// struct DmaEntry *result;
	// struct DmaEntry *nextEntry;
	// unsigned int destVUAddress;
	// unsigned int count;
	// unsigned int viewport;
	// unsigned int sizeInQW;
	// struct MAv4 positionAndStScale;
	// float damage1;
	// float damage2;
	// unsigned int alpha;
	// struct MAv4 m2;
	// struct MAv4 m1;
	struct SLinearMorphInstance *morph = (struct SLinearMorphInstance *)par_instance;
	const unsigned int instanceSizeInQW = 0xf;
	struct DmaEntry *thisEntry;
	struct VuCarInstance *instance = (struct VuCarInstance *)cmAddInstanceEntry(dmaBuffer, prev, 7, this->vuInstanceAddress_m,
		viewport, instanceSizeInQW, positionAndStScale, &thisEntry);
	struct MAm4 subModelToWorld = morph->mtxWorldTransform;
	instance->localLight_m = 0;
	cmSetDamage(this, &instance->damage1_m, &instance->damage2_m, morph);
	instance->alpha_m = (uint32)alpha;
	cmSetObjectToWorld(instance, subModelToWorld);
	instance->qwalign_m[2] = 0;
	instance->qwalign_m[0] = 0;
	instance->qwalign_m[1] = 0;
	this->vuInstanceAddress_m = (uint16)(this->vuInstanceAddress_m + instanceSizeInQW);
	return thisEntry;
}

// 0x33a6a8 CarSubModel::addShinyLitInstance
struct DmaEntry *CarSubModel::addShinyLitInstance(void *par_instance, struct DmaEntry *prev, struct DmaBuffer *dmaBuffer, struct MAv4 positionAndStScale, unsigned int viewport, int alpha, int envmapAlpha, uint64 alphaReg, uint64 testReg) {
	// locals in the PS2 build (incl. inlined callees):
	// uint64 alphaReg;
	// uint64 testReg;
	// unsigned int instanceVuAddr;
	// unsigned int instanceOffset;
	// unsigned int instanceSizeInQW;
	// unsigned int instanceLoadSizeInQW;
	// struct VuShinyLitCarInstance *instance;
	// struct MAm4 subModelToWorld;
	// struct DmaBuffer *buffer;
	// struct DmaEntry *prev;
	// struct DmaEntry *thisEntry;
	// struct DmaEntry *link;
	// struct DmaEntry *result;
	// struct DmaEntry *nextEntry;
	// unsigned int destVUAddress;
	// unsigned int count;
	// unsigned int viewport;
	// unsigned int sizeInQW;
	// struct MAv4 positionAndStScale;
	// float damage1;
	// float damage2;
	// unsigned int alpha;
	// struct MAv4 m2;
	// struct MAv4 m1;
	// struct MAv4 tint;
	// struct MAv4 src;
	// struct MAv4 x;
	// uint64 tex01;
	// uint64 tex02;
	// uint64 alpha;
	// uint64 test;
	struct SLitLinearMorphInstance *lit = (struct SLitLinearMorphInstance *)par_instance;
	const unsigned int instanceSizeInQW = 0x14;
	struct DmaEntry *thisEntry;
	struct VuShinyLitCarInstance *instance = (struct VuShinyLitCarInstance *)cmAddInstanceEntry(dmaBuffer, prev, 0xe, this->vuInstanceAddress_m,
		viewport, instanceSizeInQW, positionAndStScale, &thisEntry);
	struct MAm4 subModelToWorld = lit->mtxWorldTransform;
	instance->localLight_m = (int)lit->eConfig == 1 ? 2 : 1;
	cmSetDamage(this, &instance->damage1_m, &instance->damage2_m, lit);
	instance->alpha_m = (uint32)alpha;
	cmSetObjectToWorld(instance, subModelToWorld);
	cmSetLights(instance->ambientColour_m, instance->sunDirection_m, instance->sunColour_m, lit);
	cmSetEnvMap(instance->envMap1TEX0_m, instance->envMap2TEX0_m, &instance->envMapAlpha_m, instance->envMapALPHAReg_m,
		instance->envMapTESTReg_m, envmapAlpha, alphaReg, testReg);
	instance->qwalign_m[1] = 0;
	instance->qwalign_m[0] = 0;
	this->vuInstanceAddress_m = (uint16)(this->vuInstanceAddress_m + instanceSizeInQW);
	return thisEntry;
}

// 0x33aa28 CarSubModel::addShinyUnlitInstance
struct DmaEntry *CarSubModel::addShinyUnlitInstance(void *par_instance, struct DmaEntry *prev, struct DmaBuffer *dmaBuffer, struct MAv4 positionAndStScale, unsigned int viewport, int alpha, int envmapAlpha, uint64 alphaReg, uint64 testReg) {
	// locals in the PS2 build (incl. inlined callees):
	// uint64 alphaReg;
	// uint64 testReg;
	// unsigned int instanceVuAddr;
	// unsigned int instanceOffset;
	// unsigned int instanceSizeInQW;
	// unsigned int instanceLoadSizeInQW;
	// struct VuShinyCarInstance *instance;
	// struct MAm4 subModelToWorld;
	// struct DmaBuffer *buffer;
	// struct DmaEntry *prev;
	// struct DmaEntry *thisEntry;
	// struct DmaEntry *link;
	// struct DmaEntry *result;
	// struct DmaEntry *nextEntry;
	// unsigned int destVUAddress;
	// unsigned int count;
	// unsigned int viewport;
	// unsigned int sizeInQW;
	// struct MAv4 positionAndStScale;
	// float damage1;
	// float damage2;
	// unsigned int alpha;
	// struct MAv4 m2;
	// struct MAv4 m1;
	// uint64 tex01;
	// uint64 tex02;
	// uint64 alpha;
	// uint64 test;
	struct SLinearMorphInstance *morph = (struct SLinearMorphInstance *)par_instance;
	const unsigned int instanceSizeInQW = 0x14;
	struct DmaEntry *thisEntry;
	struct VuShinyCarInstance *instance = (struct VuShinyCarInstance *)cmAddInstanceEntry(dmaBuffer, prev, 0xe, this->vuInstanceAddress_m,
		viewport, instanceSizeInQW, positionAndStScale, &thisEntry);
	struct MAm4 subModelToWorld = morph->mtxWorldTransform;
	instance->localLight_m = 0;
	cmSetDamage(this, &instance->damage1_m, &instance->damage2_m, morph);
	instance->alpha_m = (uint32)alpha;
	cmSetObjectToWorld(instance, subModelToWorld);
	cmSetEnvMap(instance->envMap1TEX0_m, instance->envMap2TEX0_m, &instance->envMapAlpha_m, instance->envMapALPHAReg_m,
		instance->envMapTESTReg_m, envmapAlpha, alphaReg, testReg);
	instance->qwalign_m[1] = 0;
	instance->qwalign_m[0] = 0;
	this->vuInstanceAddress_m = (uint16)(this->vuInstanceAddress_m + instanceSizeInQW);
	return thisEntry;
}

// 0x33ac98 CarSubModel::addInstance
struct DmaEntry *CarSubModel::addInstance(void *par_instance, struct DmaEntry *prev, struct DmaBuffer *dmaBuffer, struct MAv4 positionAndStScale, unsigned int viewport, bool localLights, int alpha, unsigned int shiny) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int shiny;
	// struct DmaEntry *instanceEntry;
	struct DmaEntry *instanceEntry = nullptr;
	// shiny 1: additive env map; shiny 2: blended env map (GS ALPHA / TEST register values)
	const uint64 alphaReg1 = ((uint64)0x8000 << 24) | 0x88;
	const uint64 testReg1 = 0x50000;
	const uint64 alphaReg2 = 0x48;
	const uint64 testReg2 = 0x51001;
	int envAlpha1 = (int)(carEnvMapAlpha_g << 1);
	if (0x80 < envAlpha1) envAlpha1 = 0x80;   // pminw (signed)
	if (localLights) {
		switch (shiny) {
		case 0: case 3: case 4:
			instanceEntry = addLitInstance(par_instance, prev, dmaBuffer, positionAndStScale, viewport, alpha);
			break;
		case 1:
			instanceEntry = addShinyLitInstance(par_instance, prev, dmaBuffer, positionAndStScale, viewport, alpha, envAlpha1, alphaReg1, testReg1);
			break;
		case 2:
			instanceEntry = addShinyLitInstance(par_instance, prev, dmaBuffer, positionAndStScale, viewport, alpha, (int)carEnvMapAlpha_g, alphaReg2, testReg2);
			break;
		default: break;
		}
	} else {
		switch (shiny) {
		case 0: case 3: case 4:
			instanceEntry = addUnlitInstance(par_instance, prev, dmaBuffer, positionAndStScale, viewport, alpha);
			break;
		case 1:
			instanceEntry = addShinyUnlitInstance(par_instance, prev, dmaBuffer, positionAndStScale, viewport, alpha, envAlpha1, alphaReg1, testReg1);
			break;
		case 2:
			instanceEntry = addShinyUnlitInstance(par_instance, prev, dmaBuffer, positionAndStScale, viewport, alpha, (int)carEnvMapAlpha_g, alphaReg2, testReg2);
			break;
		default: break;
		}
	}
	this->numInstances_m = (uint8)(this->numInstances_m + 1);
	instanceEntry->_anon0.refEntry.refTag.p[0] = (uint32_t)this->numInstances_m | 0x4000000;
	return instanceEntry;
}

// 0x33ae28 CarSubModel::addModelGeometry
struct DmaEntry *CarSubModel::addModelGeometry(struct DmaEntry *prev, struct DmaBuffer *dmaBuffer, unsigned int shiny) {
	// locals in the PS2 build (incl. inlined callees):
	// struct DmaEntry *geometryEntry;
	// unsigned int addr;
	this->numInstances_m = 0;
	this->vuInstanceAddress_m = 0xb3;
	struct DmaEntry *geometryEntry = addDmaRef(dmaBuffer, prev, dpl_ptr32<u_long128>(this->_anon12.rawGeometry_m), this->rawGeometrySizeInQW_m);
	unsigned int addr;
	if (shiny != 0) addr = (this->geometryType_m == 0xc ? 0x24f8u : 0x2ed8u) >> 3;   // shiny microprograms
	else addr = vuRenderers_g[this->geometryType_m];
	geometryEntry->_anon0.refEntry.refTag.p[0] = addr | 0x14000000;   // MSCAL
	geometryEntry->_anon0.refEntry.refTag.p[1] = 0x17000000;
	geometryEntry->_anon0.refEntry.nextTag.p[1] = 0x10000000;
	geometryEntry->_anon0.refEntry.nextTag.p[0] = 0;
	return geometryEntry;
}

// 0x33aef8 CarSubModel::addModel
void CarSubModel::addModel(struct DisplayList *displayList, void *instance, struct MAv4 positionAndStScale, unsigned int viewport, bool localLights, int alpha) {
	// locals in the PS2 build (incl. inlined callees):
	// struct DmaBuffer *dmaBuffer;
	// unsigned int whichSubstance;
	// struct Substance *substance;
	// unsigned int which;
	// EEnvMapType shiny;
	// struct DmaEntry *geometryEntry;
	// uint8 thisFrame;
	// bool isNew;
	// float damage;
	// struct MAv4 colour;
	struct SLinearMorphInstance *morph = (struct SLinearMorphInstance *)instance;
	struct DmaBuffer *dmaBuffer = &displayList->dmaBuffer_m;
	struct Material *material = dpl_ptr32<struct Material>(this->_anon0.material_m);
	struct Substance *substance;
	if (material->materialType_m == 1) substance = material->getAnimatedSubstance();
	else {
		unsigned int n = material->numSubstances_m;
		unsigned int which = (unsigned int)morph->whichSubstance;
		unsigned int index = n != 0 ? which % n : which;   // divu: HI = rs when dividing by 0
		substance = dpl_ptr32<struct Substance>(dpl_ptr32<struct SubstanceReference>(material->_anon12.firstSubstanceReference_m)[index]._anon0.substance_m);
	}
	unsigned int shiny = (unsigned int)substance->numTextures_m >> 5;
	if (substance->bin_m == 0x27) localLights = false;
	uint8 thisFrame = (uint8)displayList->renderer_m->frameNumber_m;
	struct MAv4 colour = morph->colour;
	float damage = (morph->fZone1 + morph->fZone1) * 0.5f;
	bool isNew;
	struct DmaEntry *entry = displayList->addSubstance(substance, vuRendererSets_g[this->geometryType_m], &colour, damage, &isNew);
	this->lastFrame_m = thisFrame;
	this->vuInstanceAddress_m = 0xb3;
	isNew = true;
	(void)isNew;
	addModelGeometry(entry, dmaBuffer, shiny);
	this->firstInstance_m = dpl_word32(addInstance(instance, entry, dmaBuffer, positionAndStScale, viewport, localLights, alpha, shiny));
}
