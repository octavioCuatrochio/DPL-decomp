// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Attractor/AttractorPredicate.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Attractor/AttractorPredicate.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3b0548 attractor::pred::IgnoreSmashed<SAttractorParticleEffect>::operator()
bool attractor__pred__IgnoreSmashed_SAttractorParticleEffect_::operator()(struct attractor__Base &a, float unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// struct attractor__Base &rhs;
	// PS2 asm: only attractors with flag bit 1 set are checked against the region's disabled bits.
	// The region id is the RegionId stored in the second attractor base (a + 8 bytes, at its m_position_z).
	attractor__Base *pa = &a;
	if (((uint16_t)pa->m_flags >> 1 & 1) == 0) {
		return true;
	}
	union RegionId region_id = ((attractor__RegionId *)&pa[1].m_position_z)->GetRegionId();
	uint16_t uVar1 = pa[1].m_flags;
	static_inst__Region *pRVar3;
	if (this->m_region == nullptr || region_id.xz != this->m_region->m_config.m_region_id.xz) {
		pRVar3 = ((StaticInstanceManager *)_7hamster_g_aSingletons[0x57])->GetRegion(region_id);
		this->m_region = pRVar3;
		pRVar3 = this->m_region;
	}
	else {
		pRVar3 = this->m_region;
	}
	return ((((pRVar3->m_instance_state).m_disabled.m_bits[uVar1 >> 5] >> (uVar1 & 0x1f)) & 1) ^ 1) != 0;
}

