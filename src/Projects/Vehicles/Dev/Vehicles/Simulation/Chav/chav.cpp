// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Vehicles/Dev/Vehicles/Simulation/Chav/chav.cpp
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/Simulation/Chav/chav.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>

// 0x2cac08 sCustomCar::Apply
void sCustomCar::Apply(struct cVehicleProperties *pProps, struct cVehicleProperties *pBase, bool ispremodded) {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
	// uint32 bit;
	// ePhysicalKitPart part;
	// float factor;
	// eTuningPart part;
	for (int i = 0; i < 6; i++) {
		uint32_t id = (uint32_t)TMtoVPID[i];
		if (id <= 0x124) pProps->m_TweakVals[id].data = pBase->m_TweakVals[id].data;
	}
	for (int i = 0; i < 10; i++) {
		uint32_t id = (uint32_t)KPPEtoVPID[i];
		if (id <= 0x124) pProps->m_TweakVals[id].data = pBase->m_TweakVals[id].data;
	}
	uint32_t perfFitted = pBase->m_TweakVals[0x10f].data;
	uint32_t modelFitted = pBase->m_TweakVals[0x110].data;
	uint32_t miscFitted = pBase->m_TweakVals[0x111].data;
	uint32_t modelAvail = pBase->m_TweakVals[0xf2].data;
	for (uint32_t i = 0; i < 0x19; i++) {
		eGarageOptionFlags part = (eGarageOptionFlags)(1u << (i & 31));
		uint32_t bit = 1u << (i & 31);
		if (perfFitted & bit) AddPart((eVPropID)0x10f, part);
		if ((modelFitted & bit) || (ispremodded && (modelAvail & bit))) AddPart((eVPropID)0x110, part);
		if (miscFitted & bit) AddPart((eVPropID)0x111, part);
	}
	for (uint32_t i = 0; i < 6; i++) {
		if (((this->KitParts >> (i & 31)) & 1) &&
		    !(pBase->m_TweakVals[(uint32_t)PKPtoVO3[i].set2].data & (1u << ((uint32_t)PKPtoVO3[i].GOF & 31)))) {
			for (int j = 0; j < 10; j++) {
				float factor = KPPEcoefficients[i][j];
				uint32_t id = (uint32_t)KPPEtoVPID[j];
				if (factor != 1.0f && id <= 0x124) {
					float v;
					memcpy(&v, &pProps->m_TweakVals[id].data, 4);
					v = v * factor;
					memcpy(&pProps->m_TweakVals[id].data, &v, 4);
				}
			}
		}
	}
	for (int i = 0; i < 6; i++) {
		uint32_t id = (uint32_t)TMtoVPID[i];
		if (((this->KitParts >> (((uint32_t)TMRequiredPart[i] + 6) & 31)) & 1) && id <= 0x124) {
			float v;
			memcpy(&v, &pProps->m_TweakVals[id].data, 4);
			v = v * this->tunables[i];
			memcpy(&pProps->m_TweakVals[id].data, &v, 4);
		}
	}
}

// 0x2caf60 sCustomCar::HasPart
bool sCustomCar::HasPart(eVPropID group, eGarageOptionFlags part) {
	uint32_t k = this->KitParts;
	switch ((uint32_t)group) {
	case eVProp_PerformancePartsAvailable:
		switch ((uint32_t)part) {
		case eGOF_BonnetRespray: return (k >> 2) & 1;
		case eGOF_Bonnet3: return (k >> 10) & 1;
		case eGOF_BulletproofTyres: return (k >> 11) & 1;
		case eGOF_FrontSpoiler2: return (k >> 1) & 1;
		case eGOF_Bonnet1: return (k >> 6) & 1;
		case eGOF_Bonnet2: return (k >> 9) & 1;
		case eGOF_FrontSpoilerRespray: return (k >> 3) & 1;
		case eGOF_PerformanceNitroKit: return (k >> 12) & 1;
		default: return false;
		}
	case eVProp_MiscOptionsAvailable:
		switch ((uint32_t)part) {
		case eGOF_Bonnet2: return (k >> 14) & 1;
		case eGOF_Bonnet1: return (k >> 4) & 1;
		case eGOF_Bonnet3: return (k >> 15) & 1;
		case eGOF_BulletproofTyres: return (k >> 13) & 1;
		default: return false;
		}
	case eVProp_ModelOptionsAvailable:
		if ((uint32_t)part == eGOF_PerformanceSkirts) return false;
		if ((int)part > 0x1000) {
			switch ((uint32_t)part) {
			case eGOF_Wheels1: return this->wheelversion == 0;
			case eGOF_Wheels2: return this->wheelversion == 1;
			case eGOF_Wheels3: return this->wheelversion == 2;
			case eGOF_Wheels4: return this->wheelversion == 3;
			case eGOF_Wheels5: return this->wheelversion == 4;
			case eGOF_Wheels6: return this->wheelversion == 5;
			default: return false;
			}
		}
		return false;
	default:
		return false;
	}
}

// 0x2cb210 sCustomCar::AddPart
void sCustomCar::AddPart(eVPropID group, eGarageOptionFlags part) {
  uint uVar1;
  
  if (group == eVProp_ModelOptionsFitted) {
    if (part != eGOF_BonnetRespray) {
      if (0x20 < (int)part) {
        if (part != eGOF_FrontBumperRespray) {
          if (0x100 < (int)part) {
            if (part == eGOF_SideSkirts2) {
              uVar1 = this->KitParts;
            }
            else if ((int)part < 0x10001) {
              if (part != eGOF_SideSkirts1) {
                return;
              }
              uVar1 = this->KitParts;
            }
            else {
              if (part != eGOF_SideSkirts3) {
                return;
              }
              uVar1 = this->KitParts;
            }
            goto LAB_002cb390;
          }
          if (part != eGOF_FrontSpoilerRespray) {
            if (part != eGOF_PerformanceNitroKit) {
              return;
            }
            uVar1 = this->KitParts;
            goto LAB_002cb3b0;
          }
        }
        uVar1 = this->KitParts;
        goto LAB_002cb3b0;
      }
      if (part == eGOF_Bonnet3) goto LAB_002cb4ec;
      if ((int)part < 5) {
        if (2 < (int)part) {
          return;
        }
        if ((int)part < 1) {
          return;
        }
        uVar1 = this->KitParts;
        goto LAB_002cb4f0;
      }
      if (part != eGOF_BulletproofTyres) {
        if (part != eGOF_FrontSpoiler2) {
          return;
        }
        uVar1 = this->KitParts;
        goto LAB_002cb3a0;
      }
    }
  }
  else {
    if (0x110 < (uint)group) {
      if (group != eVProp_MiscOptionsFitted) {
        return;
      }
      if (part == eGOF_Bonnet2) {
        this->KitParts = this->KitParts | 0x4000;
        return;
      }
      if ((int)part < 3) {
        if (part == eGOF_Bonnet1) {
          this->KitParts = this->KitParts | 0x10;
          return;
        }
        return;
      }
      if (part == eGOF_Bonnet3) {
        this->KitParts = this->KitParts | 0x8000;
        return;
      }
      if (part == eGOF_BulletproofTyres) {
        this->KitParts = this->KitParts | 0x2000;
        return;
      }
      return;
    }
    if (group != eVProp_PerformancePartsFitted) {
      return;
    }
    if (part == eGOF_PerformanceNitroKit) {
      this->KitParts = this->KitParts | 0x1000;
      return;
    }
    if ((int)part < 0x81) {
      if (part == eGOF_BulletproofTyres) {
        this->KitParts = this->KitParts | 0x800;
        return;
      }
      if (8 < (int)part) {
        if (part == eGOF_BonnetRespray) {
          this->KitParts = this->KitParts | 4;
          return;
        }
        if ((int)part < 0x21) {
          if (part == eGOF_FrontSpoiler2) {
            this->KitParts = this->KitParts | 2;
            return;
          }
          return;
        }
        if (part == eGOF_FrontSpoilerRespray) {
          this->KitParts = this->KitParts | 8;
          return;
        }
        return;
      }
      if (part == eGOF_Bonnet2) {
        this->KitParts = this->KitParts | 0x200;
        return;
      }
      if ((int)part < 3) {
        if (part == eGOF_Bonnet1) {
          this->KitParts = this->KitParts | 0x40;
          return;
        }
        return;
      }
      if (part == eGOF_Bonnet3) {
        this->KitParts = this->KitParts | 0x400;
        return;
      }
      return;
    }
    if (part == eGOF_FrontBumper3) {
LAB_002cb4ec:
      uVar1 = this->KitParts;
LAB_002cb4f0:
      this->KitParts = uVar1 | 0x20;
      return;
    }
    if ((int)part < 0x801) {
      return;
    }
    if (part != eGOF_PerformanceFSpoiler) {
      if ((int)part < 0x2001) {
        if (part != eGOF_PerformanceSkirts) {
          return;
        }
        uVar1 = this->KitParts;
LAB_002cb390:
        this->KitParts = uVar1 | 1;
        return;
      }
      if (part != eGOF_PerformanceRSpoiler) {
        return;
      }
      uVar1 = this->KitParts;
LAB_002cb3b0:
      this->KitParts = uVar1 | 0x100;
      return;
    }
  }
  uVar1 = this->KitParts;
LAB_002cb3a0:
  this->KitParts = uVar1 | 0x80;
  return;
}

// 0x2cbd08 sCustomCar::Reset
void sCustomCar::Reset() {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
  sCustomCar *psVar1;
  float *pfVar2;
  uint i;
  float fVar4;
  
                    /* end of inlined section */
  this->version = 4;
  i = 0;
  pfVar2 = tunable_limits[0] + 2;
  psVar1 = this;
  do {
    psVar1 = (sCustomCar *)psVar1->tunables;
    fVar4 = *pfVar2;
    i = i + 1;
    pfVar2 = pfVar2 + 3;
    *(float *)psVar1 = fVar4;
  } while (i < 6);
  this->nitro = 0.0f;
  this->KitParts = 0;
  this->wheelversion = '\0';
  this->paintjob = '\0';
  memset(this->panelcolour,0,0x3c);
  memset(this->panelversion,0,0x14);
  return;
}

