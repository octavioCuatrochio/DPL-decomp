// STATUS: PORTED untested: 0x325b98(initBatch: random inputs crash the PS2 side) | untested asm-reviewed line by line 2026-12-12
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/runtimemodel.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/runtimemodel.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_data.h"
#include <cstring>

// verticesPerBatch (inlined everywhere): 22 for geometry type 0, else 24
static unsigned int rmVerticesPerBatch(EStripType geomType) {
	int type = (int)geomType;
	if (type == 3 || type >= 4) return 0x18;
	return type != 0 ? 0x18 : 0x16;
}
// raw DMA memory word store
static void rmSt32(void *at, uint32_t v) { memcpy(at, &v, 4); }
// vftoi0: truncate toward zero, saturate
static int32_t rmFtoi0(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int32_t)0x80000000u;
	if (f != f) return 0x7fffffff;
	return (int32_t)f;
}

// 0x325b98 initBatch
void initBatch(uint32 *batch, EStripType geomType) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 *batchStart;
	// uint32 *batch;
	// unsigned int i;
	batch[0] = 0x6818c000;
	batch[0x49] = 0x6e188001;
	batch[0x62] = 0x6e18c002;
	batch[0x7b] = 0x6518c003;
	batch[0x94] = 0x4000018;
	batch[0x95] = 0x17000000;
	uint8 *flags = (uint8 *)batch + 0x12b;
	for (unsigned int i = 0; i < 0x18; i++, flags += 4) {
		bool draw;
		int type = (int)geomType;
		if (type == ST_LINE) draw = true;
		else if (type < 2) draw = type == ST_TRIANGLE ? i < 2 : true;
		else if (type == ST_TRIANGLE_LIST) draw = i % 3 < 2;
		else if (type == ST_QUAD_LIST) draw = (i & 3) < 2;
		else draw = true;
		*flags = draw ? 0x80 : 0;
	}
}

// 0x325c80 RuntimeModel::create
void RuntimeModel::create(unsigned int numVertices, struct Material *material, EStripType geomType) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int usedSize;
	// unsigned int numVertices;
	// EStripType geomType;
	// unsigned int result;
	// unsigned int verticesPerBatch;
	// unsigned int i;
	unsigned int verticesPerBatch = rmVerticesPerBatch(geomType);
	unsigned int numBatches = (numVertices + verticesPerBatch - 1) / verticesPerBatch;
	// geometry after the 4-byte-per-batch slot table, 128-byte aligned
	this->geometry_m = dpl_word32((uint8 *)this + ((numBatches * 4 + 0x10f) & ~0x7fu));
	this->lodInstance_m.initRuntimeModel(&this->subModel_m);
	this->model_m.initRuntimeModel(&this->lodInstance_m);
	verticesPerBatch = rmVerticesPerBatch(geomType);
	numBatches = (numVertices + verticesPerBatch - 1) / verticesPerBatch;
	this->subModel_m.initRuntimeModel(material, (numBatches * 600 + 0x17) >> 4, dpl_ptr32<uint8>(this->geometry_m), (int)geomType == 1);
	this->geomType_m = geomType;
	verticesPerBatch = rmVerticesPerBatch(geomType);
	numBatches = (numVertices + verticesPerBatch - 1) / verticesPerBatch;
	this->numBatches_m = (uint16)numBatches;
	this->numVertices_m = (uint16)((numBatches & 0xffff) * 0x18);
	rmSt32(dpl_ptr32<uint8>(this->geometry_m), 0x01000104);   // vif.h: STCYCL-style header
	for (unsigned int i = 0; i < this->numBatches_m; i++) {
		uint8 *batch = dpl_ptr32<uint8>(this->geometry_m) + i * 600 + 4;
		this->batch_m[i] = dpl_word32(batch);
		initBatch((uint32 *)batch, geomType);
	}
	unsigned int usedSize = (unsigned int)this->numBatches_m * 600;
	verticesPerBatch = rmVerticesPerBatch(geomType);
	numBatches = (numVertices + verticesPerBatch - 1) / verticesPerBatch;
	rmSt32(dpl_ptr32<uint8>(this->geometry_m) + usedSize + 4, 0x01000101);
	unsigned int end = ((numBatches * 600 + 0x17) >> 4) << 4;
	for (unsigned int i = usedSize + 8; i < end; i++) dpl_ptr32<uint8>(this->geometry_m)[i] = 0;
	this->model_m.emptyRuntimeModel_m = 1;
	this->model_m.presentLods_m = 0x1f;
}

// 0x325ef8 RuntimeModel::update
void RuntimeModel::update(struct SUpdateModel *data) {
	// locals in the PS2 build (incl. inlined callees):
	// float brightness;
	// unsigned int verticesPerBatch;
	// struct MAv4 minPosition;
	// struct MAv4 maxPosition;
	// unsigned int numVertices;
	// EStripType geomType;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv4 result;
	// float x;
	// float y;
	// float z;
	// unsigned int batchIndex;
	// uint32 *batch;
	// int32 *position;
	// int8 *normal;
	// uint8 *colour;
	// uint16 *st;
	// unsigned int currentVertex;
	// unsigned int numVerticesUsed;
	// struct SStripVertexPNTC *thisVertex;
	// unsigned int i;
	// int *ptr;
	// long128 tmp1;
	// long128 tmp0;
	// struct MAv4 x;
	// int8 *ptr;
	// int16 *ptr;
	// unsigned int value;
	if ((int)this->numVertices_m < data->nNumVertices) return;
	float brightness = dpl_ptr32<struct Material>(this->subModel_m._anon0.material_m)->materialType_m == 2 ? 255.0f : 128.0f;
	this->model_m.emptyRuntimeModel_m = (uint8)((unsigned int)data->nNumVertices == 0);
	unsigned int verticesPerBatch = rmVerticesPerBatch(this->geomType_m);
	unsigned int numBatches = ((unsigned int)data->nNumVertices + verticesPerBatch - 1) / verticesPerBatch;
	verticesPerBatch = rmVerticesPerBatch(this->geomType_m);
	float minPosition[4] = { 1000000.0f, 1000000.0f, 1000000.0f, 1.0f };
	float maxPosition[4] = { 0.0f - 1000000.0f, 0.0f - 1000000.0f, 0.0f - 1000000.0f, (1.0f - 1.0f) - 1.0f };
	const float positionScale[4] = { 65536.0f, 65536.0f, 65536.0f, 0.0f };
	const float normalScale[4] = { 127.0f, 127.0f, 127.0f, 0.0f };
	const float colourScale[4] = { brightness, brightness, brightness, 128.0f };
	const float stScale[2] = { 4096.0f, 4096.0f };
	unsigned int batchIndex = 0;
	for (; batchIndex < numBatches; batchIndex++) {
		unsigned int currentVertex = batchIndex * verticesPerBatch;
		uint8 *batch = dpl_ptr32<uint8>(this->batch_m[batchIndex]);
		unsigned int numVerticesUsed = 0;
		uint8 *position = batch + 4;
		uint8 *normal = batch + 0x128;
		uint8 *colour = batch + 0x18c;
		uint8 *st = batch + 0x1f0;
		if (currentVertex < (unsigned int)data->nNumVertices) {
			struct SStripVertexPNTC *thisVertex = data->pVertices + currentVertex;
			for (unsigned int i = 0;;) {
				// unaligned qword at pos: (pos.x, pos.y, pos.z, normal.x)
				float v[4] = { thisVertex->pos[0], thisVertex->pos[1], thisVertex->pos[2], thisVertex->normal[0] };
				for (int l = 0; l < 4; l++) {
					maxPosition[l] = maxPosition[l] > v[l] ? maxPosition[l] : v[l];   // vmax
					minPosition[l] = minPosition[l] < v[l] ? minPosition[l] : v[l];   // vmini
				}
				int32_t pi[3];
				for (int l = 0; l < 3; l++) pi[l] = rmFtoi0(v[l] * positionScale[l]);
				int32_t ni[3];
				for (int l = 0; l < 3; l++) ni[l] = rmFtoi0(thisVertex->normal[l] * normalScale[l]);
				rmSt32(position + 4, (uint32_t)pi[1]);
				rmSt32(position + 8, (uint32_t)pi[2]);
				rmSt32(position + 0, (uint32_t)pi[0]);
				normal[1] = (uint8)ni[1];
				normal[2] = (uint8)ni[2];
				normal[0] = (uint8)ni[0];
				int32_t ci[4];
				for (int l = 0; l < 4; l++) ci[l] = rmFtoi0(thisVertex->colour[l] * colourScale[l]);
				colour[1] = (uint8)ci[1];
				colour[2] = (uint8)ci[2];
				int32_t si[2];
				for (int l = 0; l < 2; l++) si[l] = rmFtoi0(thisVertex->uv[l] * stScale[l]);
				colour[3] = (uint8)ci[3];
				colour[0] = (uint8)ci[0];
				uint16_t s0 = (uint16_t)si[0], s1 = (uint16_t)si[1];
				memcpy(st + 0, &s0, 2);
				memcpy(st + 2, &s1, 2);
				position += 0xc;
				normal += 4;
				colour += 4;
				st += 4;
				thisVertex++;
				currentVertex++;
				i++;
				numVerticesUsed++;
				if (i >= 0x18) break;
				if (!(currentVertex < (unsigned int)data->nNumVertices)) break;
			}
		}
		if (numVerticesUsed == 0) numVerticesUsed = 1;
		rmSt32(batch + 0x250, numVerticesUsed | 0x04000000);
	}
	for (unsigned int i = numBatches; i < this->numBatches_m; i++)
		rmSt32(dpl_ptr32<uint8>(this->batch_m[i]) + 0x250, 0x04000001);
	struct MAv4 minV, maxV;
	AP_SET4(minV.m_Vector, minPosition[0], minPosition[1], minPosition[2], minPosition[3]);
	AP_SET4(maxV.m_Vector, maxPosition[0], maxPosition[1], maxPosition[2], maxPosition[3]);
	this->model_m.setBoundingBox(minV, maxV);
}

// 0x3262f0 runtimeModelSize
unsigned int runtimeModelSize(unsigned int numVertices, EStripType geomType) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int numVertices;
	// EStripType geomType;
	// unsigned int result;
	// unsigned int verticesPerBatch;
	unsigned int verticesPerBatch = rmVerticesPerBatch(geomType);
	unsigned int numBatches = (numVertices + verticesPerBatch - 1) / verticesPerBatch;   // divu
	return ((numBatches * 4 + 0x10f) & 0xffffff80u) + ((numBatches * 600 + 0x17) & 0xfffffff0u);
}

// 0x326390 RuntimeModel::resetLastFrame
void RuntimeModel::resetLastFrame() {
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/model.h */
  (this->subModel_m).lastFrame_m = 0xff;
  return;
}

