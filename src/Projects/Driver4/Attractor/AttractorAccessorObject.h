// STATUS: PORTED note: AddResult crashes natively on ~7 trials: virtual call through the tester-built ICollector& m_collector (native vptr not set for that object); one vtable call like asm
// bucket: manual   PS2 file: Projects/Driver4/Attractor/AttractorAccessorObject.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Attractor/AttractorAccessorObject.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x38f0e8 attractor::AccessorObject<attractor::pred::AlwaysTrue>::AddResult
void attractor__AccessorObject_attractor__pred__AlwaysTrue_::AddResult(struct attractor__Base &attractor, float distSq) {
	auto *attractor__p = &attractor;
  (this->m_collector).AddResult(*(attractor__p), distSq);
  return;
}

// 0x3b0190 attractor::AccessorObject<attractor::pred::IgnoreSmashed<SAttractorTrafficLight> >::AddResult
void attractor__AccessorObject_attractor__pred__IgnoreSmashed_SAttractorTrafficLight___::AddResult(struct attractor__Base &attractor, float distSq) {
	// PS2 asm: predicate inlined. Region id is at attractor + 0xa, disabled-bit index at attractor + 0xc.
	attractor__Base *pa = &attractor;
	bool bAccept;
	if (((uint16_t)pa->m_flags >> 1 & 1) == 0) {
		bAccept = true;
	}
	else {
		union RegionId region_id = ((attractor__RegionId *)&pa[1].m_position_y)->GetRegionId();
		static_inst__Region *pRVar4 = this->m_pred.m_region;
		uint16_t uVar1 = pa[1].m_position_z;
		if (pRVar4 == nullptr || region_id.xz != pRVar4->m_config.m_region_id.xz) {
			pRVar4 = ((StaticInstanceManager *)_7hamster_g_aSingletons[0x57])->GetRegion(region_id);
			this->m_pred.m_region = pRVar4;
			pRVar4 = this->m_pred.m_region;
		}
		else {
			pRVar4 = this->m_pred.m_region;
		}
		bAccept = (((pRVar4->m_instance_state).m_disabled.m_bits[uVar1 >> 5] >> (uVar1 & 0x1f)) & 1) ^ 1;
	}
	if (bAccept) {
		(this->m_collector).AddResult(*pa, distSq);
	}
}

// 0x3b1318 attractor::AccessorObject<attractor::pred::IgnoreSmashed<SAttractorParticleEffect> >::AddResult
void attractor__AccessorObject_attractor__pred__IgnoreSmashed_SAttractorParticleEffect___::AddResult(struct attractor__Base &attractor, float distSq) {
	auto *attractor__p = &attractor;
  bool bVar2;
  
  bVar2 = (&this->m_pred)->operator()(*(attractor__p), distSq);
  if (bVar2) {
    (this->m_collector).AddResult(*(attractor__p), distSq);
  }
  return;
}

// 0x3bae50 attractor::AccessorObject<attractor::pred::IgnoreSmashed<SAttractorStreetLight> >::AddResult
void attractor__AccessorObject_attractor__pred__IgnoreSmashed_SAttractorStreetLight___::AddResult(struct attractor__Base &attractor, float distSq) {
	// PS2 asm: predicate inlined. Region id is at attractor + 0xa, disabled-bit index at attractor + 0xc.
	attractor__Base *pa = &attractor;
	bool bAccept;
	if (((uint16_t)pa->m_flags >> 1 & 1) == 0) {
		bAccept = true;
	}
	else {
		union RegionId region_id = ((attractor__RegionId *)&pa[1].m_position_y)->GetRegionId();
		static_inst__Region *pRVar4 = this->m_pred.m_region;
		uint16_t uVar1 = pa[1].m_position_z;
		if (pRVar4 == nullptr || region_id.xz != pRVar4->m_config.m_region_id.xz) {
			pRVar4 = ((StaticInstanceManager *)_7hamster_g_aSingletons[0x57])->GetRegion(region_id);
			this->m_pred.m_region = pRVar4;
			pRVar4 = this->m_pred.m_region;
		}
		else {
			pRVar4 = this->m_pred.m_region;
		}
		bAccept = (((pRVar4->m_instance_state).m_disabled.m_bits[uVar1 >> 5] >> (uVar1 & 0x1f)) & 1) ^ 1;
	}
	if (bAccept) {
		(this->m_collector).AddResult(*pa, distSq);
	}
}

