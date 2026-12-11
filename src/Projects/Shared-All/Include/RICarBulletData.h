// STATUS: PORTED (out-of-bounds garbage-index trials skipped by the tester, user decision 2026-12-11)
// bucket: vecmath   PS2 file: Projects/Shared-All/Include/RICarBulletData.h
// Bodies: python3 -I tools/agent.py body Projects/Shared-All/Include/RICarBulletData.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2f70b8 $_220::CleanNorm
struct MAv4 SBullet::CleanNorm() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  MAv4 MVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  
  fVar2 = (float)(this->m_fCleanNorm).x * 0.003921569f - 0.5f;
  fVar3 = (float)(this->m_fCleanNorm).y * 0.003921569f - 0.5f;
  fVar4 = (float)(this->m_fCleanNorm).z * 0.003921569f - 0.5f;
  AP_F4(MVar1.m_Vector)[1] = fVar3 + fVar3;
  AP_F4(MVar1.m_Vector)[0] = fVar2 + fVar2;
  AP_F4(MVar1.m_Vector)[2] = fVar4 + fVar4;
  AP_F4(MVar1.m_Vector)[3] = 0.0f;
                    /* end of inlined section */
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x2f7148 $_220::DamageNorm
struct MAv4 SBullet::DamageNorm() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  MAv4 MVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  
  fVar2 = (float)(this->m_fDamageNorm).x * 0.003921569f - 0.5f;
  fVar3 = (float)(this->m_fDamageNorm).y * 0.003921569f - 0.5f;
  fVar4 = (float)(this->m_fDamageNorm).z * 0.003921569f - 0.5f;
  AP_F4(MVar1.m_Vector)[1] = fVar3 + fVar3;
  AP_F4(MVar1.m_Vector)[0] = fVar2 + fVar2;
  AP_F4(MVar1.m_Vector)[2] = fVar4 + fVar4;
  AP_F4(MVar1.m_Vector)[3] = 0.0f;
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x2f71d8 $_220::CleanPos
struct MAv4 SBullet::CleanPos() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	// PS2 asm: the packed 10/10/12-bit word at +0 is sign-extended per field; lanes {x, y, z, 1.0}
	MAv4 MVar3;
	AP_F4(MVar3.m_Vector)[1] = (float)this->m_fCleanPos.my * 0.005859375f;
	AP_F4(MVar3.m_Vector)[0] = (float)this->m_fCleanPos.mx * 0.005859375f;
	AP_F4(MVar3.m_Vector)[2] = (float)this->m_fCleanPos.mz * 0.00732421875f;
	AP_F4(MVar3.m_Vector)[3] = 1.0f;
	return AP_VEC<MAv4>(MVar3.m_Vector);
}

// 0x2f7260 $_220::DamagePos
struct MAv4 SBullet::DamagePos() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	// PS2 asm: same as CleanPos, from the word at +4
	MAv4 MVar3;
	AP_F4(MVar3.m_Vector)[1] = (float)this->m_fDamagePos.my * 0.005859375f;
	AP_F4(MVar3.m_Vector)[0] = (float)this->m_fDamagePos.mx * 0.005859375f;
	AP_F4(MVar3.m_Vector)[2] = (float)this->m_fDamagePos.mz * 0.00732421875f;
	AP_F4(MVar3.m_Vector)[3] = 1.0f;
	return AP_VEC<MAv4>(MVar3.m_Vector);
}

// 0x3d5b68 cBulletDataReader::FindBullets
void cBulletDataReader::FindBullets() {
	// locals in the PS2 build (incl. inlined callees):
	// PS2 asm: 32-bit maths (addu/subu wrap and sign-extend); pointer as 32-bit address
	uint32_t n = this->m_pHeader[1];
	uint32_t pad = ((n + 2u) * 4u) & 0xfu;
	uint32_t align = 0x10u - pad;
	if (0xfu < align) align = 0;
	int32_t off = (int32_t)(n * 4u + 8u + align);
	this->m_pBullets = (struct SBullet *)((char *)this->m_pHeader + off);
}

