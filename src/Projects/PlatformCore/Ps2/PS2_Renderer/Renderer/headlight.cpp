// STATUS: PARTIAL tester/dpl.h: ShadowModel::shadowModels_m unnamed struct compared as raw PS2 bytes
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/headlight.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/headlight.cpp
#include "dpl.h"
#include "vu0_vec.h"   // vu0_rsqrt: the PS2 rsqrt rounds the root to a float first
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// cvt.w.s: truncate toward zero, saturate out of range
static int32_t hlCvtW(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int32_t)0x80000000u;
	if (f != f) return 0x7fffffff;
	return (int32_t)f;
}

// 0x322708 HeadLightModel::init
void HeadLightModel::init() {
	for (int i = 0; i < 2; i++) {
		auto &sm = this->shadowModels_m[i];
		sm.rawGeometrySizeInQW_m = 0x17;
		sm.geometry_m = 0;
		sm.firstInstance_m = 0;
		sm.lastInstance_m = 0;
		sm.lastFrame_m = 0xffffffffu;
		sm.vuInstanceAddress_m = 0;
		sm.numInstances_m = 0;
		sm.pad_m = 0;
		sm.shadowGeometryType_m = 0;
		sm.numBones_m = 0;
		sm.positionScale_m[0] = BITCAST(float, 0x391d4952u);
		sm.positionScale_m[1] = BITCAST(float, 0x391d4952u);
		sm.positionScale_m[2] = BITCAST(float, 0x3a200140u);
		sm.rawGeometry.rawGeometry_m = dpl_word32(&headLightGeometry_g);
	}
}

// 0x322790 initHeadLightGeometry
void initHeadLightGeometry() {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int cone;
	// float baseRadius;
	// float topRadius;
	// float baseLength;
	// float topLength;
	// unsigned int i;
	// float angle;
	// MAreal x;
	// float result;
	// int128_t vec1;
	// unsigned int positionIndex0;
	// unsigned int positionIndex1;
	// unsigned int positionIndex2;
	// struct MAv4 normal;
	// uint128_t t1;
	// uint128_t t2;
	for (int i = 0; i < 5; i++) {
		headLightModels_g[i].init();
		lastUsedTime_g[i] = 0;
		angles_g[i] = -1.0f;
		lengths_g[i] = -1.0f;
	}
	float truncation = coneTruncation_g;
	float length = maxConeLength;
	float radius = maxConeRadius;
	float truncatedLength = length * truncation;
	float truncatedRadius = radius * truncation;
	int32_t lengthInt = hlCvtW(length);
	const float sixth = BITCAST(float, 0x3f060a92u); // pi / 6
	unsigned int cone = 0;
	do {
		struct HeadLightConeGeometry &g = headLightGeometry_g.cone[cone];
		g.positionIndicesUnpack = 0x6a14c000;
		g.adjacentIndicesUnpack = 0x6a14c01a;
		g.normalsUnpack = 0x69148034;
		g.positionsUnpack = 0x6d0c804e;
		g.itop = 0x04000014;
		g.mscnt = 0x17000000;
		g.pad[0] = 0;
		g.pad[1] = 0;
		// far ring (6 points at the full cone length) then near ring (truncated)
		for (unsigned int j = 0; j < 6; j++) {
			float angle = ((float)j + (float)j) * sixth;
			g.positions[j][0] = (short)hlCvtW(radius * vu0_sin(angle));
			g.positions[j][2] = (short)lengthInt;
			g.positions[j][3] = 0;
			g.positions[j][1] = (short)hlCvtW(radius * vu0_cos(angle));
		}
		int32_t truncatedLengthInt = hlCvtW(truncatedLength);
		for (unsigned int j = 0; j < 6; j++) {
			float angle = ((float)j + (float)j) * sixth;
			g.positions[6 + j][0] = (short)hlCvtW(truncatedRadius * vu0_sin(angle));
			g.positions[6 + j][2] = (short)truncatedLengthInt;
			g.positions[6 + j][3] = 0;
			g.positions[6 + j][1] = (short)hlCvtW(truncatedRadius * vu0_cos(angle));
		}
		for (unsigned int t = 0; t < 20; t++) {
			g.adjacentIndices[t][0] = 0x19;
			g.adjacentIndices[t][1] = 0x19;
			g.adjacentIndices[t][2] = 0x19;
		}
		// side quads: two triangles per segment
		for (unsigned int i = 0; i < 6; i++) {
			unsigned int next = (i + 1) % 6;
			g.positionIndices[2 * i][0] = (unsigned char)i;
			g.positionIndices[2 * i][1] = (unsigned char)(next + 6);
			g.positionIndices[2 * i][2] = (unsigned char)next;
			g.positionIndices[2 * i + 1][0] = (unsigned char)i;
			g.positionIndices[2 * i + 1][1] = (unsigned char)(i + 6);
			g.positionIndices[2 * i + 1][2] = (unsigned char)(next + 6);
		}
		// end caps as fans
		for (unsigned int t = 0; t < 4; t++) {
			g.positionIndices[12 + t][1] = (unsigned char)(t + 1);
			g.positionIndices[12 + t][2] = (unsigned char)(t + 2);
			g.positionIndices[12 + t][0] = 0;
		}
		for (unsigned int t = 0; t < 4; t++) {
			g.positionIndices[16 + t][1] = (unsigned char)(8 + t);
			g.positionIndices[16 + t][2] = (unsigned char)(7 + t);
			g.positionIndices[16 + t][0] = 6;
		}
		// face normals, normalised on VU0, stored as 1.15 fixed point
		for (unsigned int t = 0; t < 20; t++) {
			const short *pa = g.positions[g.positionIndices[t][0]];
			const short *pb = g.positions[g.positionIndices[t][1]];
			const short *pc = g.positions[g.positionIndices[t][2]];
			float a[3] = {(float)pa[0], (float)pa[1], (float)pa[2]};
			float b[3] = {(float)pb[0], (float)pb[1], (float)pb[2]};
			float c[3] = {(float)pc[0], (float)pc[1], (float)pc[2]};
			float e1[3], e2[3], n[3];
			for (int k = 0; k < 3; k++) {
				e1[k] = vu0_sub(b[k], a[k]);
				e2[k] = vu0_sub(c[k], b[k]);
			}
			n[0] = vu0_sub(vu0_mul(e1[1], e2[2]), vu0_mul(e2[1], e1[2]));
			n[1] = vu0_sub(vu0_mul(e1[2], e2[0]), vu0_mul(e2[2], e1[0]));
			n[2] = vu0_sub(vu0_mul(e1[0], e2[1]), vu0_mul(e2[0], e1[1]));
			float lengthSq = vu0_add(vu0_add(vu0_mul(n[0], n[0]), vu0_mul(n[1], n[1])), vu0_mul(n[2], n[2]));
			float q = vu0_rsqrt(1.0f, lengthSq);
			for (int k = 0; k < 3; k++) n[k] = vu0_mul(n[k], q);
			g.normals[t][0] = (short)hlCvtW(n[0] * BITCAST(float, 0x46fffe00u));
			g.normals[t][1] = (short)hlCvtW(n[1] * BITCAST(float, 0x46fffe00u));
			g.normals[t][2] = (short)hlCvtW(n[2] * BITCAST(float, 0x46fffe00u));
		}
		cone++;
	} while (cone < 1);
}

// 0x322e40 getHeadLightModel
struct ShadowModel *getHeadLightModel(float angle, float length) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int currentFrame; unsigned int earliestTime; unsigned int oldestModel; float xyScale;
	initHeadLightGeometry();
	length = ((length + coneTruncation_g * length) + extraDisplacement_g) + extraConeLength_g;
	unsigned int currentFrame = renderer_g->frameNumber_m;
	unsigned int earliestTime = currentFrame;
	unsigned int oldestModel = 0;
	for (unsigned int i = 0; i < 5; i++) {
		if (angles_g[i] == angle && lengths_g[i] == length) {
			lastUsedTime_g[i] = currentFrame;
			return &headLightModels_g[i];
		}
		if (!(earliestTime < lastUsedTime_g[i])) {
			earliestTime = lastUsedTime_g[i];
			oldestModel = i;
		}
	}
	angles_g[oldestModel] = angle;
	lengths_g[oldestModel] = length;
	float halfAngle = angle * 0.5f;
	const float scale = BITCAST(float, 0x38000100u);
	for (int k = 0; k < 2; k++) {
		float sinHalf = maSin(halfAngle);
		float cosHalf = maCos(halfAngle);
		float tanHalf = sinHalf / cosHalf;
		auto &sm = headLightModels_g[oldestModel].shadowModels_m[k];
		sm.positionScale_m[2] = length * scale;
		float xyScale = (length * tanHalf) * scale;
		sm.positionScale_m[1] = xyScale;
		sm.positionScale_m[0] = xyScale;
	}
	return &headLightModels_g[oldestModel];
}

// 0x323028 getHeadLightTruncationLength
float getHeadLightTruncationLength(float length) {
  return coneTruncation_g * length + extraDisplacement_g;
}

