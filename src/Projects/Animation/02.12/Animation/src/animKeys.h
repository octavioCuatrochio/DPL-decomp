// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Animation/02.12/Animation/src/animKeys.h
// Bodies: python3 -I tools/agent.py body Projects/Animation/02.12/Animation/src/animKeys.h
#include "dpl.h"
#include "vu0_vec.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3c6788 AnimLib::nLerp
struct MAq AnimLib__nLerp(struct MAq &lhs, struct MAq &rhs, MAreal by) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAq result;
	// MAreal normR;
	// MAreal result;
	// MAreal dummy;
	// MAreal t;
	// MAreal s;
	auto *lhs__p = &lhs;
	auto *rhs__p = &rhs;
  MAq MVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  
  fVar2 = AP_F4(lhs__p->m_Quaternion)[0];
  fVar7 = AP_F4(lhs__p->m_Quaternion)[1];
  fVar8 = AP_F4(lhs__p->m_Quaternion)[2];
  fVar9 = AP_F4(lhs__p->m_Quaternion)[3];
  fVar3 = AP_F4(rhs__p->m_Quaternion)[0];
  fVar4 = AP_F4(rhs__p->m_Quaternion)[1];
  fVar5 = AP_F4(rhs__p->m_Quaternion)[2];
  fVar6 = AP_F4(rhs__p->m_Quaternion)[3];
  if (fVar2 * fVar3 + fVar7 * fVar4 + fVar8 * fVar5 + fVar9 * fVar6 < 0.0f) {
    fVar3 = (fVar3 * -1.0f * by - fVar2 * by) + fVar2 * 1.0f;
    fVar4 = (fVar4 * -1.0f * by - fVar7 * by) + fVar7 * 1.0f;
    fVar5 = (fVar5 * -1.0f * by - fVar8 * by) + fVar8 * 1.0f;
    fVar6 = (fVar6 * -1.0f * by - fVar9 * by) + fVar9 * 1.0f;
  }
  else {
    fVar3 = (fVar3 * by - fVar2 * by) + fVar2 * 1.0f;
    fVar4 = (fVar4 * by - fVar7 * by) + fVar7 * 1.0f;
    fVar5 = (fVar5 * by - fVar8 * by) + fVar8 * 1.0f;
    fVar6 = (fVar6 * by - fVar9 * by) + fVar9 * 1.0f;
  }
  fVar2 = vu0_rsqrt(1.0f, fVar3 * fVar3 + fVar4 * fVar4 + fVar5 * fVar5 + fVar6 * fVar6);
  AP_F4(MVar1.m_Quaternion)[0] = fVar3 * fVar2;
  AP_F4(MVar1.m_Quaternion)[1] = fVar4 * fVar2;
  AP_F4(MVar1.m_Quaternion)[2] = fVar5 * fVar2;
  AP_F4(MVar1.m_Quaternion)[3] = fVar6 * fVar2;
  return AP_VEC<MAq>(MVar1.m_Quaternion);
}

