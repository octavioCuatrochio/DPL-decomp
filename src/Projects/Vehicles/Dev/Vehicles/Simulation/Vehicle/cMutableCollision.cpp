// STATUS: PORTED
// note (retest 2026-12-11, ticked per OOB/PC-size policy; code matches asm): remaining FAILs are tester/PC-layout gaps: tester: InitialiseBaseShape m_CopySpace[4..7] (32-bit primitives word = this+0x10 via dpl_store32): PS2 0x01000010 port 0x400027d0 (port address not mapped back; trial arg0 0x1000000, pCol 0x10016d0 count=1 prims 0x1001ae0); asm matches port; other 7 functions PASS
// bucket: manual   PS2 file: Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/cMutableCollision.cpp
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/cMutableCollision.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_data.h"
#include "vu0_math.h"
#include <string.h>

// 0x2e2c00 cMutableCollisionShape::Update
void cMutableCollisionShape::Update(PHobject *pPhys) {
	// locals in the PS2 build (incl. inlined callees):
	// struct hack_PHprimitive *pPrim;
	// struct MAv4 newsize;
	// MAreal x;
	// MAreal y;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
	// int i;
	// struct MAv4 pbox[8];
	// MAreal result;
	// m_CopySpace is a PS2-layout PHcollisionModel (count@0, 32-bit primitives word@4, radius@8) + prims@0x10.
	if (m_pOverride != nullptr) {
		return;
	}
	uint32_t origCount = m_OriginalCount;
	int32_t count;
	memcpy(&count, m_CopySpace, 4);
	if ((uint32_t)count == origCount) {
		return;
	}
	float *prims = dpl_load32<float>(m_CopySpace + 4);
	float newsize[4] = {m_Bounds[0], m_Bounds[1], m_Bounds[2], 1.0f};
	const float *bi = (const float *)&m_BITrans;
	int32_t i = (int32_t)origCount;
	if (i < count) {
		do {
			PHprimitive *prim = (PHprimitive *)(prims + (uint32_t)i * 0x18);
			unsigned char type = phCMPrimitiveGetType(prim);
			if (type == 0) {
				const float *pf = (const float *)prim;
				float x = pf[0], y = pf[1], z = pf[2];
				float pbox[8][4] = {
					{x, y, z, 1.0f},   {-x, y, z, 1.0f},   {x, y, -z, 1.0f},   {-x, y, -z, 1.0f},
					{x, -y, z, 1.0f},  {-x, -y, z, 1.0f},  {x, -y, -z, 1.0f},  {-x, -y, -z, 1.0f},
				};
				const float *pm = pf + 4;   // primitive transform (4 rows)
				for (int k = 0; k < 8; k++) {
					float *v = pbox[k];
					float t[4], u[4];
					for (int c = 0; c < 4; c++) {
						float acc = vu0_mul(pm[0 + c], v[0]);
						acc = vu0_add(acc, vu0_mul(pm[4 + c], v[1]));
						acc = vu0_add(acc, vu0_mul(pm[8 + c], v[2]));
						t[c] = vu0_add(acc, vu0_mul(pm[12 + c], v[3]));
					}
					for (int c = 0; c < 4; c++) {
						float acc = vu0_mul(bi[0 + c], t[0]);
						acc = vu0_add(acc, vu0_mul(bi[4 + c], t[1]));
						acc = vu0_add(acc, vu0_mul(bi[8 + c], t[2]));
						u[c] = vu0_add(acc, vu0_mul(bi[12 + c], t[3]));
					}
					for (int c = 0; c < 4; c++) {
						v[c] = u[c];
					}
					for (int c = 0; c < 3; c++) {
						float a = __builtin_fabsf(u[c]);
						// max.s a, newsize
						newsize[c] = (a > newsize[c]) ? a : newsize[c];
					}
					newsize[3] = 1.0f;
				}
			}
			i++;
			memcpy(&count, m_CopySpace, 4);
		} while (i < count);
	}
	prims[0] = newsize[0];
	prims[1] = newsize[1];
	prims[2] = newsize[2];
	newsize[3] = 0.0f;   // vsub.w vf2, vf0, vf0
	float sq0 = vu0_mul(newsize[0], newsize[0]);
	float sq1 = vu0_mul(newsize[1], newsize[1]);
	float sq2 = vu0_mul(newsize[2], newsize[2]);
	float sq3 = vu0_mul(newsize[3], newsize[3]);
	float sum = vu0_add(vu0_add(vu0_add(sq0, sq1), sq2), sq3);
	float radius = __builtin_sqrtf(sum);
	memcpy(m_CopySpace + 8, &radius, 4);
	phObjectModelSet(pPhys, reinterpret_cast<PHcollisionModel *>(this));
}

// 0x2e2fb0 cMutableCollisionShape::cMutableCollisionShape
cMutableCollisionShape::cMutableCollisionShape() {
  bool bVar1;
  int iVar2;
  
  iVar2 = 4;
  do {
    bVar1 = iVar2 != -1;
    iVar2 = iVar2 + -1;
  } while (bVar1);
  this->m_pOverride = nullptr;
}

// 0x2e2fe8 cMutableCollisionShape::~cMutableCollisionShape
cMutableCollisionShape::~cMutableCollisionShape() {
  return;
}

// 0x2e3010 cMutableCollisionShape::InitialiseBaseShape
void cMutableCollisionShape::InitialiseBaseShape(struct PHcollisionModel *pCol) {
	// locals in the PS2 build (incl. inlined callees):
	// struct hack_PHprimitive *pPrims;
	if (pCol->count < 0x11) {
		m_pOverride = nullptr;
		// PS2 copies the 16-byte header (count, primitives word, boundingRadius, flag) into m_CopySpace
		int32_t cnt = pCol->count;
		memcpy(m_CopySpace, &cnt, 4);
		dpl_store32(m_CopySpace + 4, dpl_ptr32<struct PHprimitive>(pCol->primitives));
		memcpy(m_CopySpace + 8, &pCol->boundingRadius, 4);
		memcpy(m_CopySpace + 12, &pCol->flag, 4);
		uint32_t count32;
		memcpy(&count32, m_CopySpace, 4);
		m_OriginalCount = count32;
		if (count32 > 0x10) {
			m_OriginalCount = 0x10;
		}
		memcpy(m_CopySpace + 0x10, dpl_ptr32<struct PHprimitive>(pCol->primitives), (size_t)(uint32_t)(m_OriginalCount * 0x60));
		uint32_t origCount = m_OriginalCount;
		float b0, b1, b2;
		memcpy(&b0, m_CopySpace + 0x10, 4);
		memcpy(&b1, m_CopySpace + 0x14, 4);
		memcpy(&b2, m_CopySpace + 0x18, 4);
		dpl_store32(m_CopySpace + 4, m_CopySpace + 0x10);
		memcpy(m_CopySpace, &origCount, 4);
		m_Bounds[0] = b0;
		m_Bounds[1] = b1;
		m_Bounds[2] = b2;
		m_Bounds[3] = 1.0f;
		m_BITrans.invertRotateTranslate(*reinterpret_cast<MAm4 *>(m_CopySpace + 0x20));
	} else {
		m_pOverride = pCol;
	}
}

// 0x2e30e8 cMutableCollisionShape::ResetExtraPrims
void cMutableCollisionShape::ResetExtraPrims() {
  if (this->m_pOverride == nullptr) {
    *(uint *)this->m_CopySpace = this->m_OriginalCount;
  }
  return;
}

// 0x2e3108 cMutableCollisionShape::AddPrimitive
void cMutableCollisionShape::AddPrimitive(struct PHprimitive *pPrim, struct MAm4 &trans, MAv4ref vel, MAv4ref avel) {
	// locals in the PS2 build (incl. inlined callees):
	// struct hack_PHprimitive *pNewPrim;
	// uint mover;
	if (m_pOverride != nullptr) {
		return;
	}
	int32_t count;
	memcpy(&count, m_CopySpace, 4);
	if (count >= 0x10) {
		return;
	}
	uint8_t *elem = dpl_load32<uint8_t>(m_CopySpace + 4) + (int32_t)((uint32_t)count * 0x60);
	memcpy(elem, pPrim, 0x60);
	MAm4 prod = trans.operator*(*reinterpret_cast<MAm4 *>(elem + 0x10));
	memcpy(elem + 0x10, &prod, 0x40);
	uint32_t mover = (uint32_t)count - m_OriginalCount;
	if (mover < 6) {
		m_RelativeMotion[mover].avel = avel;
		m_RelativeMotion[mover].vel = vel;
	}
	count = count + 1;
	memcpy(m_CopySpace, &count, 4);
}

// 0x2e31f0 cMutableCollisionShape::GetPhysicsModel
struct PHcollisionModel *cMutableCollisionShape::GetPhysicsModel() {
  cMutableCollisionShape *pcVar1;
  
  pcVar1 = (cMutableCollisionShape *)this->m_pOverride;
  if ((cMutableCollisionShape *)this->m_pOverride == nullptr) {
    pcVar1 = this;
  }
  return (PHcollisionModel *)pcVar1;
}

// 0x2e3200 cMutableCollisionShape::GetRelativeMotion
bool cMutableCollisionShape::GetRelativeMotion(uint primitive, struct MAv4 &pos, struct MAv4 &vel, struct MAv4 &avel) {
	// locals in the PS2 build (incl. inlined callees):
	// struct hack_PHprimitive *pPrim;
	// uint index;
	if (primitive < m_OriginalCount || m_pOverride != nullptr || primitive >= m_OriginalCount + 6) {
		return false;
	}
	const uint8_t *prim = dpl_load32<uint8_t>(m_CopySpace + 4) + (int32_t)(primitive * 0x60);
	memcpy(&pos, prim + 0x40, 16);
	uint32_t index = primitive - m_OriginalCount;
	vel = m_RelativeMotion[index].vel;
	avel = m_RelativeMotion[index].avel;
	return true;
}

