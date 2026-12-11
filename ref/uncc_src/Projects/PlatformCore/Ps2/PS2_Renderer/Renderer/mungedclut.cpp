// STATUS: NOT STARTED

#include "mungedclut.h"

float mungeWeights_g[8];

MungedClutInfo* MungedCluts::findEntry(Substance *substance, MAv4 colour, float damage, unsigned int *vramAddress, bool *fill) {
	unsigned int substanceIndex;
	bool found;
	MungedSubstanceInfo *substanceInfo;
	unsigned int best;
	float bestDistance;
	float thisDistance;
	unsigned int i;
	uint128 tmp3;
	uint128 tmp2;
	uint128 tmp;
	MAreal dummy;
	MungedCluts *this;
	float damageA;
	float damageB;
	float damageDifference;
	MAreal result;
}

DmaEntry* MungedCluts::addMunger(DmaBuffer *buffer, unsigned int vramAddress, Substance *substance, MAv4 colour, float damage, unsigned int routineSet, bool *isNew) {
	bool fill;
	MungedClutInfo *clutInfo;
	uint128 tmp2;
	MAreal dummy;
	float data;
	float data;
	MAv4 *this;
	float data;
	float data;
	float data;
	MAv4 *this;
	Substance *this;
	Substance *this;
	unsigned int routineSet;
	unsigned int which;
	SubstancePrivateData *this;
	uint32 result;
	DmaBuffer *buffer;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *result;
	DmaEntry *nextEntry;
}

void MungedCluts::init() {}

float MungedCluts::distance(MAv4 colourA, float damageA, MAv4 colourB, float damageB) {
	float damageDifference;
	MAreal result;
}
