// STATUS: PORTED
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/vuinstance.h
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/vuinstance.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// VIF UNPACK tag for one bone: (addr | FLG 0x4000 | NUM << 16 | V4-32 command 0x68000000); NUM 0x100 would be 0.
static uint32 viBoneUnpack(unsigned int addr, unsigned int num) {
	if ((num ^ 0x100) == 0) num = 0;
	return addr | 0x4000u | (num << 16) | 0x68000000u;
}

// Small ped bone: unpack tag, then columns 1..3 (xyz) of boneToWorld, then two zero words.
static void viSetSmallBone(struct SmallPedBoneInstance *b, unsigned int instanceAddr, unsigned int bone, struct MAm4 *boneToWorld, bool newFormat) {
	unsigned int boneSize = newFormat ? (bone * 2) * 8 : bone * 8;
	b->unpack_m = viBoneUnpack(boneSize + instanceAddr + 9 + 1, 4 - 1);
	for (int c = 0; c < 3; c++)
		for (int lane = 0; lane < 3; lane++) b->boneToWorld_m[c * 3 + lane] = AP_F4(boneToWorld->m_Matrix.col[c + 1])[lane];
	b->qwalign_m[0] = 0;
	b->qwalign_m[1] = 0;
}

// 0x325938 VuPedInstance::setBoneToWorld
void VuPedInstance::setBoneToWorld(unsigned int instanceAddr, unsigned int bone, struct MAm4 *boneToWorld, bool newFormat) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int boneLoadSize;
	// unsigned int boneSize;
	// unsigned int boneOffset;
	// unsigned int destVUAddress;
	// unsigned int count;
	// struct MAv4 x;
	// int *ptr;
	viSetSmallBone(&bones_m[(int32_t)bone], instanceAddr, bone, boneToWorld, newFormat);
}

// 0x325a68 VuLitPedInstance::setBoneToWorld
void VuLitPedInstance::setBoneToWorld(unsigned int instanceAddr, unsigned int bone, struct MAm4 *boneToWorld, bool newFormat) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int boneLoadSize;
	// unsigned int boneSize;
	// unsigned int boneOffset;
	// unsigned int destVUAddress;
	// unsigned int count;
	// struct MAv4 x;
	// int *ptr;
	viSetSmallBone(&bones_m[(int32_t)bone], instanceAddr, bone, boneToWorld, newFormat);
}

// 0x328960 VuPedSHInstance::setBoneToWorld
void VuPedSHInstance::setBoneToWorld(unsigned int instanceAddr, unsigned int bone, struct MAm4 *boneToWorld) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 boneToWorldPrime;
	// struct MAm4 positionScale;
	// struct MAm4 positionScalePrime;
	// unsigned int destVUAddress;
	// unsigned int count;
	// struct MAm4 &rhs;
	// uint128_t m3;
	// uint128_t m2;
	// uint128_t m1;
	// uint128_t m0;
	struct PedBoneInstance *b = &bones_m[(int32_t)bone];
	b->unpack_m = viBoneUnpack(instanceAddr + 0xf + bone * 8, 4);
	// S = diag(positionScale, 1), inverse = diag(1/positionScale, 1); bone = inverse * boneToWorld * S (VU0, x+y+z+w order)
	float s[3] = { positionScale_m[0], positionScale_m[1], positionScale_m[2] };
	float inv[3] = { 1.0f / s[0], 1.0f / s[1], 1.0f / s[2] };
	float scale[4][4] = { { s[0], 0, 0, 0 }, { 0, s[1], 0, 0 }, { 0, 0, s[2], 0 }, { 0, 0, 0, 1.0f } };
	float inverse[4][4] = { { inv[0], 0, 0, 0 }, { 0, inv[1], 0, 0 }, { 0, 0, inv[2], 0 }, { 0, 0, 0, 1.0f } };
	float t[4][4];
	for (int c = 0; c < 4; c++) {
		const float *v = AP_F4(boneToWorld->m_Matrix.col[c]);
		for (int lane = 0; lane < 4; lane++)
			t[c][lane] = inverse[0][lane] * v[0] + inverse[1][lane] * v[1] + inverse[2][lane] * v[2] + inverse[3][lane] * v[3];
	}
	for (int c = 0; c < 4; c++) {
		float r[4];
		for (int lane = 0; lane < 4; lane++)
			r[lane] = t[0][lane] * scale[c][0] + t[1][lane] * scale[c][1] + t[2][lane] * scale[c][2] + t[3][lane] * scale[c][3];
		for (int lane = 0; lane < 3; lane++) b->boneToWorld_m[c * 3 + lane] = r[lane];
	}
	b->qwalign_m[0] = 0;
	b->qwalign_m[1] = 0;
	b->qwalign_m[2] = 0;
}

