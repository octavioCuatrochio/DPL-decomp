// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Simulation/Prop/PropDataWrapper.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Prop/PropDataWrapper.cpp
#include "dpl.h"
#include "ps2_data.h"
#include <string.h>
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2775b0 prop::CPropData::SetOverrides
void prop__CPropData::SetOverrides(struct Overrides &overrides) {
  byte bVar1;
  uint8_t uVar2;
  uint8_t fragment_type;
  uint8_t pad2;
  float mass;
  float break_strength;
  float destroy_strength;
  float *pfVar8;
  ulong uVar9;
  float *pfVar10;
  
  bVar1 = (this->m_overrides).m_overrides;
  if (bVar1 == 0) goto LAB_002776a8;
  if ((bVar1 & 1) == 0) {
    bVar1 = (this->m_overrides).m_overrides;
  }
  else {
    this->m_flags = &this->m_prop->m_flags;
    bVar1 = (this->m_overrides).m_overrides;
  }
  if ((bVar1 & 0x10) == 0) {
    bVar1 = (this->m_overrides).m_overrides;
  }
  else {
    this->m_fragment = &this->m_prop->m_fragment;
    bVar1 = (this->m_overrides).m_overrides;
  }
  if ((bVar1 & 2) == 0) {
LAB_00277658:
    AP_LNSET<0,1>(uVar9, (this->m_overrides).m_overrides);
    AP_LNSET<1,1>(uVar9, (this->m_overrides).m_prop_flags);
    AP_LNSET<2,1>(uVar9, (this->m_overrides).m_fragment_type);
    AP_LNSET<3,1>(uVar9, (this->m_overrides).pad);
    AP_LNSET<4,4>(uVar9, (this->m_overrides).m_mass);
  }
  else {
    bVar1 = this->m_prop->m_density;
    if (bVar1 == 1) {
      pfVar8 = &_4prop_g_mass_medium;
LAB_00277654:
      this->m_mass = pfVar8;
      goto LAB_00277658;
    }
    if (1 < bVar1) {
      if (bVar1 == 2) {
        pfVar8 = &_4prop_g_mass_heavy;
      }
      else {
        pfVar8 = &this->m_prop->m_unsmashed_mass;
        if (bVar1 != 3) {
          AP_LNSET<0,1>(uVar9, (this->m_overrides).m_overrides);
          AP_LNSET<1,1>(uVar9, (this->m_overrides).m_prop_flags);
          AP_LNSET<2,1>(uVar9, (this->m_overrides).m_fragment_type);
          AP_LNSET<3,1>(uVar9, (this->m_overrides).pad);
          AP_LNSET<4,4>(uVar9, (this->m_overrides).m_mass);
          goto LAB_0027765c;
        }
      }
      goto LAB_00277654;
    }
    if (bVar1 == 0) {
      pfVar8 = &_4prop_g_mass_light;
      goto LAB_00277654;
    }
    AP_LNSET<0,1>(uVar9, (this->m_overrides).m_overrides);
    AP_LNSET<1,1>(uVar9, (this->m_overrides).m_prop_flags);
    AP_LNSET<2,1>(uVar9, (this->m_overrides).m_fragment_type);
    AP_LNSET<3,1>(uVar9, (this->m_overrides).pad);
    AP_LNSET<4,4>(uVar9, (this->m_overrides).m_mass);
  }
LAB_0027765c:
  if ((uVar9 & 0xc) != 0) {
    uVar2 = this->m_prop->m_strength;
    if (uVar2 == '\0') {
      pfVar8 = &_4prop_g_break_threshold_tough;
      pfVar10 = &_4prop_g_destroy_threshold_tough;
    }
    else {
      if (uVar2 != '\x01') goto LAB_002776a8;
      pfVar8 = &_4prop_g_break_threshold_weak;
      pfVar10 = &_4prop_g_destroy_threshold_weak;
    }
    this->m_break = pfVar8;
    this->m_destroy = pfVar10;
  }
LAB_002776a8:
  uVar2 = overrides.m_prop_flags;
  fragment_type = overrides.m_fragment_type;
  pad2 = overrides.pad;
  mass = overrides.m_mass;
  break_strength = overrides.m_break_strength;
  destroy_strength = overrides.m_destroy_strength;
  (this->m_overrides).m_overrides = overrides.m_overrides;
  (this->m_overrides).m_prop_flags = uVar2;
  (this->m_overrides).m_fragment_type = fragment_type;
  (this->m_overrides).pad = pad2;
  (this->m_overrides).m_mass = mass;
  (this->m_overrides).m_break_strength = break_strength;
  (this->m_overrides).m_destroy_strength = destroy_strength;
  bVar1 = (this->m_overrides).m_overrides;
  if (bVar1 != 0) {
    if ((bVar1 & 1) != 0) {
      this->m_flags = &(this->m_overrides).m_prop_flags;
    }
    if (((this->m_overrides).m_overrides & 0x10) != 0) {
      this->m_fragment = &(this->m_overrides).m_fragment_type;
    }
    if (((this->m_overrides).m_overrides & 2) != 0) {
      this->m_mass = &(this->m_overrides).m_mass;
    }
    if (((this->m_overrides).m_overrides & 4) != 0) {
      this->m_break = &(this->m_overrides).m_break_strength;
    }
    if (((this->m_overrides).m_overrides & 8) != 0) {
      this->m_destroy = &(this->m_overrides).m_destroy_strength;
    }
  }
  return;
}

// 0x277738 prop::CPropData::Set
void prop__CPropData::Set(struct SDataHeader *header, struct SPropData *prop) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Overrides ovr;
  Overrides ovr;
  // PS2 only writes ovr.m_overrides; the other bytes are stack leftovers (the PS2 stack reads as zero here).
  memset(&ovr, 0, sizeof(ovr));
  
  this->m_header = header;
  this->m_prop = prop;
  ((MAm4 *)(&this->m_inertial_frame_to_model))->MAm4::invertRotateTranslate(prop->m_model_to_inertial_frame);
  (this->m_overrides).m_overrides = 0xff;
  ovr.m_overrides = '\0';
  this->SetOverrides(ovr);
  return;
}

// 0x277780 prop::CFragmentData::Set
void prop__CFragmentData::Set(struct SDataHeader *header, struct SFragmentData *fragment) {
  byte density;
  
  this->m_fragment = fragment;
  this->m_header = header;
  if ((uint32_t)((int)fragment->m_collision_type - 2) < 2u) {
    density = fragment->m_density;
    if (density == 1) {
      this->m_mass = &_4prop_g_mass_medium;
      return;
    }
    if (1 < density) {
      if (density == 2) {
        this->m_mass = &_4prop_g_mass_heavy;
        return;
      }
      if (density == 3) {
        this->m_mass = &dpl_ptr32<struct SMassProperties>(header->m_mass_properties)[(ushort)fragment->m_mass_properties_index].m_mass;
        return;
      }
      return;
    }
    if (density != 0) {
      return;
    }
  }
  this->m_mass = &_4prop_g_mass_light;
  return;
}

