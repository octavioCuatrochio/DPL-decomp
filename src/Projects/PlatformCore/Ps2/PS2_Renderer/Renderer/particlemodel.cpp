// STATUS: PORTED untested: 0x324140(initBatch: garbage batch pointer) 0x3243f8(addModel: null material on random inputs) | untested asm-reviewed line by line 2026-12-12
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/particlemodel.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/particlemodel.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// cvt.w.s / VU ftoi: truncate toward zero, saturate out of range
static int32_t pmCvtW(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int32_t)0x80000000u;
	if (f != f) return 0x7fffffff;
	return (int32_t)f;
}
static void pmStore32(uint8 *at, uint32_t v) { memcpy(at, &v, 4); }
static void pmStore16(uint8 *at, uint32_t v) { uint16_t h = (uint16_t)v; memcpy(at, &h, 2); }
static uint32_t pmBits(float f) { uint32_t v; memcpy(&v, &f, 4); return v; }
static float pmLane(const struct MAv4 &v, int lane) { return AP_F4(v.m_Vector)[lane]; }

// 0x324140 initBatch
void initBatch(uint32 *batch, EParticleType particleType) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int i;
	if (particleType != EParticleType_Line && particleType != EParticleType_Quad) return;
	batch[0] = 0x1000106;
	batch[1] = 0x6c10c000;
	batch[0x42] = 0x6d108001;
	for (unsigned int i = 0; i < 16; i++) ((uint16 *)batch)[(0x112 + i * 8) / 2] = 0;
	batch[0x63] = 0x69108002;
	batch[0x7c] = 0x6e10c003;
	batch[0x8d] = 0x6e10c004;
	uint32 *end;
	if (particleType == EParticleType_Line) {
		batch[0x9e] = 0x60108005;
		end = batch + 0xaf;
	} else {
		batch[0x9e] = 0x6d10c005;
		end = batch + 0xbf;
	}
	end[0] = 0x4000010;
	end[2] = 0x1000101;
	end[1] = 0x17000000;
}

// 0x3242b0 ParticleModel::create
void ParticleModel::create(unsigned int numParticles, struct Material *material, EParticleType particleType) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int geometryUsed;
	// EParticleType particleType;
	// unsigned int i;
	unsigned int numBatches = (numParticles + 0xf) >> 4;
	this->material_m = dpl_word32(material);
	this->numParticles_m = numBatches << 4;
	this->numBatches_m = numBatches;
	this->particleType_m = particleType;
	// batches after the 4-byte-per-batch pointer table, 128-byte aligned
	this->geometry_m = dpl_word32((uint8 *)this + (((numBatches * 4 + 0xa7) >> 7) << 7));
	unsigned int batchSize = particleType == EParticleType_Line ? 0x2c8 : (particleType == EParticleType_Quad ? 0x308 : 0);
	this->lastFrame_m = 0xffff;
	this->rawGeometrySizeInQW_m = (this->numBatches_m * batchSize + 0xf) >> 4;
	for (unsigned int i = 0; i < this->numBatches_m; i++) {
		uint8 *batch = dpl_ptr32<uint8>(this->geometry_m) + i * batchSize;
		this->batch_m[i] = dpl_word32(batch);
		initBatch((uint32 *)batch, particleType);
	}
	unsigned int geometryUsed = this->numBatches_m * batchSize;
	memset(dpl_ptr32<uint8>(this->geometry_m) + geometryUsed, 0, (this->rawGeometrySizeInQW_m << 4) - geometryUsed);
}

// 0x3243f8 ParticleModel::addModel
void ParticleModel::addModel(struct DisplayList *displayList, struct SParticleGroupInstance *instance, unsigned int viewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct DmaBuffer *dmaBuffer;
	// struct Substance *substance;
	// unsigned int which;
	// unsigned int nContainerID;
	// struct Material *wantedMaterial;
	// struct DmaEntry *geometryEntry;
	struct Material *material = dpl_ptr32<struct Material>(material_m);
	struct Substance *substance;
	if (material->materialType_m == 1) substance = material->getAnimatedSubstance();
	else {
		unsigned int n = material->numSubstances_m;
		unsigned int which = (unsigned int)instance->whichSubstance;
		unsigned int index = n != 0 ? which % n : which; // divu: HI = rs when dividing by 0
		substance = dpl_ptr32<struct Substance>(dpl_ptr32<struct SubstanceReference>(material->_anon12.firstSubstanceReference_m)[index]._anon0.substance_m);
	}
	if ((instance->hMaterial.handle_m >> 16) != 0xffff) {
		struct Material *override = findMaterial(instance->hMaterial, nullptr);
		if (override != nullptr) {
			if (override->materialType_m == 1) substance = override->getAnimatedSubstance();
			else substance = dpl_ptr32<struct Substance>(dpl_ptr32<struct SubstanceReference>(override->_anon12.firstSubstanceReference_m)->_anon0.substance_m);
		}
	}
	uint16 frame = (uint16)displayList->renderer_m->frameNumber_m;
	struct DmaEntry *entry;
	if (lastFrame_m != frame || geometryEntry_m == 0 || (unsigned int)vuInstanceAddress_m + 0xe > 0x1fd) {
		entry = displayList->addSubstance(substance, 4, nullptr, 0.0f, nullptr);
		lastFrame_m = frame;
		vuInstanceAddress_m = 0xb3;
		geometryEntry_m = dpl_word32(addModelGeometry(entry, &displayList->dmaBuffer_m));
	} else {
		entry = dpl_ptr32<struct DmaEntry>(firstInstance_m);
	}
	firstInstance_m = dpl_word32(addInstance(entry, &displayList->dmaBuffer_m, instance, viewport));
}

// 0x324590 ParticleModel::addInstance
struct DmaEntry *ParticleModel::addInstance(struct DmaEntry *prev, struct DmaBuffer *dmaBuffer, struct SParticleGroupInstance *particleInstance, unsigned int viewport) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int instanceVuAddr;
	// struct DmaEntry *instanceEntry;
	// unsigned int destVUAddress;
	// unsigned int count;
	// struct DmaNextEntry *entry;
	// unsigned int viewport;
	// struct MAv4 positionAndStScale;
	// float alpha;
	// float time;
	const unsigned int count = 6;
	unsigned int instanceVuAddr = this->vuInstanceAddress_m;
	struct DmaEntry *instanceEntry = addDmaNext(dmaBuffer, prev, (count * 3 + 3) >> 2);
	unsigned int destVUAddress = instanceVuAddr + 6;
	// vif.h UNPACK V4-32: num = count (0x100 encodes as 0)
	uint32_t unpack = destVUAddress | 0x4000 | ((count == 0x100 ? 0u : count) << 16) | 0x68000000;
	uint8 *p = (uint8 *)instanceEntry;
	pmStore32(p + 0xc, unpack);
	pmStore32(p + 0x40, viewport * 0x1d | 0x80);
	pmStore32(p + 0x8, 0);
	pmStore32(p + 0x44, 0xc);
	const uint32_t one = 0x3f800000;   // vmaxw vf0, vf0w = (1,1,1,1)
	pmStore32(p + 0x34, one);
	pmStore32(p + 0x38, one);
	pmStore32(p + 0x3c, one);
	pmStore32(p + 0x48, one);
	pmStore32(p + 0x50, 0x43000000);   // 128.0f
	pmStore32(p + 0x48, pmBits(particleInstance->alpha));
	pmStore32(p + 0x4c, 0x43000000);
	pmStore32(p + 0x24, one);
	pmStore32(p + 0x54, pmBits(particleInstance->currentTime));
	pmStore32(p + 0x10, 0);
	pmStore32(p + 0x14, one);
	pmStore32(p + 0x18, 0);
	pmStore32(p + 0x1c, 0);
	pmStore32(p + 0x20, 0);
	pmStore32(p + 0x28, 0);
	pmStore32(p + 0x2c, 0);
	pmStore32(p + 0x30, 0);
	pmStore32(p + 0x58, 0);
	pmStore32(p + 0x5c, 0);
	this->numInstances_m = (uint8)(this->numInstances_m + 1);
	pmStore32(p + 0x8, (uint32_t)this->numInstances_m | 0x4000000);
	this->vuInstanceAddress_m = (uint16)(this->vuInstanceAddress_m + 0xc);
	return instanceEntry;
}

// 0x324708 ParticleModel::updateModel
void ParticleModel::updateModel(struct SUpdateParticle *data) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int numBatchesUsed;
	// unsigned int batchIndex;
	// unsigned int firstParticleIndex;
	// uint8 *batch;
	// float *position;
	// int16 *velocity;
	// int16 *acceleration;
	// int16 *size;
	// uint8 *initColour;
	// uint8 *finalColour;
	// unsigned int numParticles;
	// unsigned int numParticlesThisBatch;
	// struct SParticle *thisParticle;
	// EParticleType particleType;
	// unsigned int particle;
	// unsigned int offset;
	// unsigned int i;
	// struct MAv4 x;
	// int *ptr;
	// int16 *ptr;
	// int result;
	// MAreal dummy;
	// int8 *ptr;
	unsigned int first = (unsigned int)data->nFirstParticle;
	if ((int)numParticles_m < (int)(first + (unsigned int)data->nNumParticles)) __builtin_trap(); // PS2: break
	unsigned int k = first & 0xf;
	unsigned int batchSize = particleType_m == EParticleType_Line ? 0x2c8 : (particleType_m == EParticleType_Quad ? 0x308 : 0);
	rawGeometrySizeInQW_m = (((numParticles_m + 0xf) >> 4) * batchSize + 0xf) >> 4;
	unsigned int *slot = &batch_m[first >> 4]; // 32-bit batch pointers
	uint8 *b = dpl_ptr32<uint8>(*slot);
	struct SParticle *particle = data->pParticles;
	unsigned int count = (unsigned int)data->nNumParticles;
	uint8 *position = b + 8 + k * 16, *velocity = b + 0x10c + k * 8, *acceleration = b + 0x190 + k * 6;
	uint8 *startColour = b + 0x1f4 + k * 4, *endColour = b + 0x238 + k * 4, *size = b + 0x27c + k * 8;
	unsigned int inBatch = 0; // counts from 0 whatever k is (as on the PS2)
	for (unsigned int i = 0; i < count; i++, particle++) {
		pmStore32(position + 0, pmBits(pmLane(particle->initialPosition, 0)));
		pmStore32(position + 4, pmBits(pmLane(particle->initialPosition, 1)));
		pmStore32(position + 8, pmBits(pmLane(particle->initialPosition, 2)));
		inBatch++;
		pmStore32(position + 12, pmBits(particle->startingLife));
		position += 16;
		for (int lane = 0; lane < 3; lane++)
			pmStore16(velocity + lane * 2, (uint32_t)pmCvtW(pmLane(particle->initialVelocity, lane) * 32768.0f)); // vftoi15
		int life = (int16_t)pmCvtW(particle->endingLife - particle->startingLife);
		pmStore16(velocity + 6, (uint32_t)(life > 2 ? life : 2)); // pmaxw with 2
		velocity += 8;
		for (int lane = 0; lane < 3; lane++)
			pmStore16(acceleration + lane * 2, (uint32_t)pmCvtW(pmLane(particle->initialAcceleration, lane) * 1048576.0f));
		acceleration += 6;
		for (int lane = 0; lane < 4; lane++)
			startColour[lane] = (uint8)pmCvtW(pmLane(particle->startingColour, lane) * 128.0f);
		startColour += 4;
		for (int lane = 0; lane < 4; lane++)
			endColour[lane] = (uint8)pmCvtW(pmLane(particle->endingColour, lane) * 128.0f);
		endColour += 4;
		for (int lane = 0; lane < 4; lane++)
			pmStore16(size + lane * 2, (uint32_t)pmCvtW(pmLane(particle->startingEndingSize, lane) * 1024.0f));
		size += 8;
		if (inBatch >= 16) {
			slot++;
			inBatch = 0;
			b = dpl_ptr32<uint8>(*slot);
			size = b + 0x27c;
			position = b + 8;
			velocity = b + 0x10c;
			acceleration = b + 0x190;
			startColour = b + 0x1f4;
			endColour = b + 0x238;
		}
	}
}

// 0x3249b0 ParticleModel::updateModel
void ParticleModel::updateModel(struct SUpdateLineParticle *data) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int numBatchesUsed;
	// unsigned int batchIndex;
	// unsigned int firstParticleIndex;
	// uint8 *batch;
	// float *position;
	// int16 *velocity;
	// int16 *acceleration;
	// uint8 *initColour;
	// uint8 *finalColour;
	// float *length;
	// unsigned int numParticles;
	// unsigned int numParticlesThisBatch;
	// struct SLineParticle *thisParticle;
	// EParticleType particleType;
	// unsigned int particle;
	// unsigned int offset;
	// unsigned int i;
	unsigned int first = (unsigned int)data->nFirstParticle;
	if ((int)numParticles_m < (int)(first + (unsigned int)data->nNumParticles)) __builtin_trap(); // PS2: break
	unsigned int k = first & 0xf;
	unsigned int batchSize = particleType_m == EParticleType_Line ? 0x2c8 : (particleType_m == EParticleType_Quad ? 0x308 : 0);
	rawGeometrySizeInQW_m = (((numParticles_m + 0xf) >> 4) * batchSize + 0xf) >> 4;
	unsigned int *slot = &batch_m[first >> 4]; // 32-bit batch pointers
	uint8 *b = dpl_ptr32<uint8>(*slot);
	struct SLineParticle *particle = data->pLineParticles;
	unsigned int count = (unsigned int)data->nNumParticles;
	uint8 *position = b + 8 + k * 16, *velocity = b + 0x10c + k * 8, *acceleration = b + 0x190 + k * 6;
	uint8 *startColour = b + 0x1f4 + k * 4, *endColour = b + 0x238 + k * 4, *length = b + 0x27c + k * 4;
	unsigned int inBatch = 0; // counts from 0 whatever k is (as on the PS2)
	for (unsigned int i = 0; i < count; i++, particle++) {
		inBatch++;
		pmStore32(position + 0, pmBits(pmLane(particle->initialPosition, 0)));
		pmStore32(position + 4, pmBits(pmLane(particle->initialPosition, 1)));
		pmStore32(position + 8, pmBits(pmLane(particle->initialPosition, 2)));
		pmStore32(position + 12, pmBits(particle->startingLife));
		position += 16;
		for (int lane = 0; lane < 3; lane++)
			pmStore16(velocity + lane * 2, (uint32_t)pmCvtW(pmLane(particle->initialVelocity, lane) * 32768.0f));
		pmStore16(velocity + 6, (uint32_t)pmCvtW(particle->endingLife - particle->startingLife));
		velocity += 8;
		for (int lane = 0; lane < 3; lane++)
			pmStore16(acceleration + lane * 2, (uint32_t)pmCvtW(pmLane(particle->initialAcceleration, lane) * 1048576.0f));
		acceleration += 6;
		for (int lane = 0; lane < 4; lane++)
			startColour[lane] = (uint8)pmCvtW(pmLane(particle->startingColour, lane) * 128.0f);
		startColour += 4;
		for (int lane = 0; lane < 4; lane++)
			endColour[lane] = (uint8)pmCvtW(pmLane(particle->endingColour, lane) * 128.0f);
		endColour += 4;
		pmStore32(length, pmBits(particle->length));
		length += 4;
		if (inBatch >= 16) {
			slot++;
			inBatch = 0;
			b = dpl_ptr32<uint8>(*slot);
			length = b + 0x27c;
			position = b + 8;
			velocity = b + 0x10c;
			acceleration = b + 0x190;
			startColour = b + 0x1f4;
			endColour = b + 0x238;
		}
	}
}

// 0x324c60 ParticleModel::getSize
unsigned int ParticleModel::getSize(unsigned int numParticles, EParticleType particleType) {
	// locals in the PS2 build (incl. inlined callees):
	// EParticleType particleType;
	// unsigned int result;
  int iVar1;
  uint uVar2;
  
  uVar2 = numParticles + 0xf >> 4;
  if (particleType == EParticleType_Line) {
    iVar1 = 0x2c8;
  }
  else if (particleType == EParticleType_Quad) {
    iVar1 = 0x308;
  }
  else {
    iVar1 = 0;
  }
  return (uVar2 * 4 + 0xa7 & 0xffffff80) + (uVar2 * iVar1 + 0xf & 0xfffffff0);
}

// 0x324cb0 ParticleModel::addModelGeometry
struct DmaEntry *ParticleModel::addModelGeometry(struct DmaEntry *prev, struct DmaBuffer *dmaBuffer) {
	// locals in the PS2 build (incl. inlined callees):
	// struct DmaEntry *geometryEntry;
	this->numInstances_m = 0;
	this->vuInstanceAddress_m = 0xb3;
	struct DmaEntry *geometryEntry = addDmaRef(dmaBuffer, prev, dpl_ptr32<u_long128>(this->batch_m[0]), this->rawGeometrySizeInQW_m);
	uint8 *p = (uint8 *)geometryEntry;
	// VIF MSCAL to the particle microprogram (0x2648 line / 0x2118 quad, in 8-byte units)
	if (this->particleType_m == EParticleType_Line) pmStore32(p + 0x8, (0x2648 >> 3) | 0x14000000);
	else if (this->particleType_m == EParticleType_Quad) pmStore32(p + 0x8, (0x2118 >> 3) | 0x14000000);
	pmStore32(p + 0xc, 0x17000000);
	pmStore32(p + 0x1c, 0x10000000);
	pmStore32(p + 0x18, 0);
	return geometryEntry;
}

