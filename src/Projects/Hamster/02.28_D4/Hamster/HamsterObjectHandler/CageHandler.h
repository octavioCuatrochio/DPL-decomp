// STATUS: PORTED intended: PC sizes (remaining FAILs are only allocation sizes / raw bytes holding 8-byte pointers or vptrs; reviewed 2026-12-11)
// bucket: vecmath   PS2 file: Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/CageHandler.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/CageHandler.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x396f50 ChamferArc * hamster::CreateCageSlotObject<ChamferArc>
struct ChamferArc *ChamferArc___hamster__CreateCageSlotObject_ChamferArc_(ECageType eCage) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t2;
	// uint128_t t1;
  ChamferArc *pCVar1;
  
  pCVar1 = (ChamferArc *)(hamster__cage_detail__AllocateCageSlot(eCage));
  new ((void *)(pCVar1)) ChamferArc;
  pCVar1->ePavementPieceType = PavementPieceTypeNumberOf;
  AP_F4((pCVar1->m_v4TurnFulcrum).m_Vector)[0] = 0.0f;
  AP_F4((pCVar1->m_v4TurnFulcrum).m_Vector)[1] = 0.0f;
  AP_F4((pCVar1->m_v4TurnFulcrum).m_Vector)[2] = 0.0f;
  AP_F4((pCVar1->m_v4TurnFulcrum).m_Vector)[3] = 1.0f;
  pCVar1->m_rreciprocalLength = 0.0f;
  AP_F4((pCVar1->m_v4StartPosition).m_Vector)[0] = 0.0f;
  AP_F4((pCVar1->m_v4StartPosition).m_Vector)[1] = 0.0f;
  AP_F4((pCVar1->m_v4StartPosition).m_Vector)[2] = 0.0f;
  AP_F4((pCVar1->m_v4StartPosition).m_Vector)[3] = 1.0f;
  AP_F4((pCVar1->m_v4EndPosition).m_Vector)[0] = 0.0f;
  AP_F4((pCVar1->m_v4EndPosition).m_Vector)[1] = 0.0f;
  AP_F4((pCVar1->m_v4EndPosition).m_Vector)[2] = 0.0f;
  AP_F4((pCVar1->m_v4EndPosition).m_Vector)[3] = 1.0f;
  pCVar1->m_eTurnDirection = TurnDirectionClockwise;
  pCVar1->m_rRadius = 0.0f;
  pCVar1->m_rLength = 0.0f;
  return pCVar1;
}

// 0x3bde40 void hamster::DeleteCageSlotObject<AttractorManager>
void void_hamster__DeleteCageSlotObject_AttractorManager_(struct AttractorManager *ptr, ECageType eCage) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
	// ptr->~AttractorManager() inlined: ~DynamicMap (out of line), the two fixed_vectors of CAutoPtr have
	// trivial element destructors (the PS2 runs empty count loops over m_region / m_super_region)
	ptr->m_dynamic_map.~attractor__DynamicMap();
	hamster__cage_detail__FreeCageSlot(eCage, ptr);
}

