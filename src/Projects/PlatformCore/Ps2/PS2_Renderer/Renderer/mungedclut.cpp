// STATUS: PORTED untested: 0x337540(addMunger: PS2 crashes on random inputs, findEntry garbage / null privateData) | 0x337540 asm-reviewed line by line 2026-12-12
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/mungedclut.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/mungedclut.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_data.h"
#include <cstring>

// cvt.w.s / vftoi0: truncate toward zero, saturate out of range
static int32_t mcCvtW(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int32_t)0x80000000u;
	if (f != f) return 0x7fffffff;
	return (int32_t)f;
}

// 0x337378 MungedCluts::findEntry
struct MungedClutInfo *MungedCluts::findEntry(struct Substance *substance, struct MAv4 colour, float damage, unsigned int *vramAddress, bool *fill) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int substanceIndex;
	// bool found;
	// struct MungedSubstanceInfo *substanceInfo;
	// unsigned int best;
	// float bestDistance;
	// float thisDistance;
	// unsigned int i;
	// uint128 tmp3;
	// uint128 tmp2;
	// uint128 tmp;
	// MAreal dummy;
	// float damageA;
	// float damageB;
	// float damageDifference;
	// MAreal result;
	bool found = false;
	unsigned int substanceIndex = 0;
	if (numMungedSubstances_m != 0) {
		while (true) {
			if (substances_m[substanceIndex].substance == substance) found = true;
			else substanceIndex++;
			if (substanceIndex >= numMungedSubstances_m || found) break;
		}
	}
	if (substanceIndex >= 15) substanceIndex = 0;
	struct MungedSubstanceInfo *info = &substances_m[substanceIndex];
	if (substanceIndex >= numMungedSubstances_m) {
		numMungedSubstances_m = numMungedSubstances_m + 1;
		info->numMungedCluts = 0;
		info->substance = substance;
		info->vramAddress = (uint16)(*vramAddress >> 4);
	}
	*vramAddress = (unsigned int)info->vramAddress << 4;
	*fill = false;
	unsigned int best = 0;
	float bestDistance = 1000000.0f;
	float distance = 1000000.0f;
	const float oneOn127 = 0.007874016f; // 0x3c010204
	for (unsigned int i = 0; i < info->numMungedCluts; i++) {
		struct MungedClutInfo &clut = info->clutInfo[i];
		uint32 packed = clut.colour.colour_m;
		float d[4];
		for (int lane = 0; lane < 4; lane++) {
			float c = (float)(int8_t)(uint8_t)(packed >> (lane * 8)) * oneOn127;
			float diff = AP_F4(colour.m_Vector)[lane] - c;
			d[lane] = diff * diff;
		}
		float damageDiff = damage - clut.damage;
		distance = ((d[0] + d[1]) + d[2]) + d[3] + damageDiff * damageDiff;
		if (distance < 0.001f) {
			best = i;
			*fill = false;
			break;
		}
		if (distance < bestDistance) {
			best = i;
			bestDistance = distance;
		}
	}
	if (0.001f <= distance && info->numMungedCluts < 12) {
		best = info->numMungedCluts;
		info->numMungedCluts = (uint16)(info->numMungedCluts + 1);
		*fill = true;
	}
	return &info->clutInfo[best];
}

// 0x337540 MungedCluts::addMunger
struct DmaEntry *MungedCluts::addMunger(struct DmaBuffer *buffer, unsigned int vramAddress, struct Substance *substance, struct MAv4 colour, float damage, unsigned int routineSet, bool *isNew) {
	// locals in the PS2 build (incl. inlined callees):
	// bool fill;
	// struct MungedClutInfo *clutInfo;
	// uint128 tmp2;
	// MAreal dummy;
	// float data;
	// unsigned int routineSet;
	// unsigned int which;
	// uint32 result;
	// struct DmaBuffer *buffer;
	// struct DmaEntry *thisEntry;
	// struct DmaEntry *link;
	// struct DmaEntry *result;
	// struct DmaEntry *nextEntry;
	bool fill;
	struct MungedClutInfo *clutInfo = findEntry(substance, colour, damage, &vramAddress, &fill);
	if (isNew != nullptr) *isNew = fill;
	if (!fill) return clutInfo->mungerEntry;
	// vftoi0(colour * 127) then ppach/ppacb: low byte of each lane
	uint32 packed = 0;
	for (int lane = 0; lane < 4; lane++)
		packed |= (uint32)(uint8_t)mcCvtW(AP_F4(colour.m_Vector)[lane] * 127.0f) << (lane * 8);
	uint8 damageWeight = (uint8)mcCvtW((damage + 2.0f) * 64.0f);
	clutInfo->colour.colour_m = packed;
	clutInfo->damage = damage;
	clutInfo->weights[0].data_m = damageWeight;
	const float *c = AP_F4(colour.m_Vector);
	unsigned int type = substance->numTextures_m & 0x1f;
	if (type == 4) {
		clutInfo->weights[0].data_m = 0xc0;
		clutInfo->weights[1].data_m = (uint8)mcCvtW((c[0] + 2.0f) * 64.0f);
		clutInfo->weights[2].data_m = (uint8)mcCvtW((c[1] + 2.0f) * 64.0f);
		clutInfo->weights[3].data_m = (uint8)mcCvtW((c[2] + 2.0f) * 64.0f);
		clutInfo->weights[4].data_m = (uint8)mcCvtW((1.0f - ((c[0] + c[1]) + c[2]) + 2.0f) * 64.0f);
	} else if (type < 5) {
		if (type == 2) {
			clutInfo->weights[2].data_m = damageWeight;
			clutInfo->weights[1].data_m = (uint8)mcCvtW(((1.0f - damage) + 2.0f) * 64.0f);
		}
	} else if (type == 8) {
		float undamaged = 1.0f - damage;
		clutInfo->weights[1].data_m = (uint8)mcCvtW((undamaged * c[0] + 2.0f) * 64.0f);
		clutInfo->weights[2].data_m = (uint8)mcCvtW((undamaged * c[1] + 2.0f) * 64.0f);
		clutInfo->weights[3].data_m = (uint8)mcCvtW((undamaged * c[2] + 2.0f) * 64.0f);
		clutInfo->weights[4].data_m = (uint8)mcCvtW((undamaged * (1.0f - ((c[0] + c[1]) + c[2])) + 2.0f) * 64.0f);
		clutInfo->weights[5].data_m = (uint8)mcCvtW((damage * c[0] + 2.0f) * 64.0f);
		clutInfo->weights[6].data_m = (uint8)mcCvtW((damage * c[1] + 2.0f) * 64.0f);
		clutInfo->weights[7].data_m = (uint8)mcCvtW((damage * c[2] + 2.0f) * 64.0f);
		clutInfo->weights[8].data_m = (uint8)mcCvtW((damage * (1.0f - ((c[0] + c[1]) + c[2])) + 2.0f) * 64.0f);
	}
	struct SubstancePrivateData *privateData = dpl_ptr32<struct SubstancePrivateData>(substance->privateData_m);
	// dma.h addDmaRefNext-style packet: 14 qwords taken from the buffer
	struct DmaEntry *thisEntry = (struct DmaEntry *)buffer->firstEmpty;
	uint32 routineAddr = (uint32)privateData->routineSetsHigh[routineSet] << 20 | (uint32)privateData->routineSetsLow[routineSet] << 4;
	buffer->firstEmpty = buffer->firstEmpty + 14;
	thisEntry->_anon0.refEntry.refTag.qwc = 0xd;
	thisEntry->_anon0.refEntry.refTag.id = 0x20;
	// the routine set's tag (28-bit PS2 address): its next word sits after the tag (+qwc qwords for id&0x40)
	unsigned char *link = dpl_ptr32<unsigned char>(routineAddr);
	uint8 linkId = link[3];
	unsigned int offset = linkId & 0x10;
	if ((linkId & 0x40) != 0) {
		uint16_t linkQwc;
		memcpy(&linkQwc, link, 2);
		offset = (offset + linkQwc) & 0xff;
	}
	uint32 nextEntry;
	memcpy(&nextEntry, link + offset + 4, 4);
	dpl_store32(link + offset + 4, thisEntry);
	thisEntry->_anon0.refEntry.refTag.next = nextEntry;
	thisEntry->_anon0.refEntry.refTag.p[1] = 0x6c0c40b3;   // VIF: 0xb3 | 0xc4000 | 0x6c000000
	thisEntry->_anon0.refEntry.refTag.p[0] = 0;
	clutInfo->mungerEntry = thisEntry;
	substance->fillMungerPacket((struct MungerPacket *)&thisEntry->_anon0.refEntry.nextTag, clutInfo->weights, vramAddress);
	return clutInfo->mungerEntry;
}

// 0x3378e0 MungedCluts::init
void MungedCluts::init() {
  this->numMungedSubstances_m = 0;
  return;
}

