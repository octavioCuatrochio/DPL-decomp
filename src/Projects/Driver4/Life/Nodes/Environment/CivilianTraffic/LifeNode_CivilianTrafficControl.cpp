// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/Environment/CivilianTraffic/LifeNode_CivilianTrafficControl.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Environment/CivilianTraffic/LifeNode_CivilianTrafficControl.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c9028 CLifeNode_CivilianTrafficControl::OnInitialise
void CLifeNode_CivilianTrafficControl::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SAssetDensity assetDensities;
	// bool newSystem;
	// uint i;
	// char propString[32];
	// char valueString[32];
	// int iValue;
	// MAreal fValue;
  int *piVar1;
  bool newSystem;
  float *pfVar3;
  uint8_t *puVar4;
  uint16_t *puVar5;
  uint uVar6;
  int iVar7;
  float fVar8;
  SAssetDensity assetDensities;
  char propString [32];
  char valueString [32];
  int iValue;
  MAreal fValue;
  
  (*(uint32_t *)&this->m_vehicleTypeCount) = 0;
  (*(uint32_t *)&this->m_parkedTrafficDensity) = 0x40000000;
  (*(uint32_t *)&this->m_activeTrafficDensity) = 0x40000000;
  assetDensities.m_size = 0;
  newSystem = ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetAssetDensitys((char *)"Asset Densities", assetDensities);
  uVar6 = 0;
  (*(uint *)&this->m_vehicleTypeCount) = assetDensities.m_size;
  if (assetDensities.m_size != 0) {
    puVar5 = ((uint16_t *)&this->m_vehicleIds[0]);
    pfVar3 = assetDensities.m_densities;
    puVar4 = ((uint8_t *)&this->m_density[0]);
    do {
      fVar8 = *pfVar3;
      uVar6 = uVar6 + 1;
      piVar1 = (int *)(pfVar3 + -0x14);
      pfVar3 = pfVar3 + 1;
      *puVar5 = (short)*piVar1;
      puVar5 = puVar5 + 1;
      *puVar4 = (char)(int)(fVar8 * 100.0f);
      puVar4 = puVar4 + 1;
    } while (uVar6 < assetDensities.m_size);
  }
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetScalar((char *)"Active Traffic Density", *(((float *)&this->m_activeTrafficDensity)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetScalar((char *)"Parked Traffic Density", *(((float *)&this->m_parkedTrafficDensity)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetScalar((char *)"Litter Density", *(((float *)&this->m_litterDensity)));
  if (!newSystem) {
    ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetInteger((char *)"Vehicle Type Count", *(((int *)&this->m_vehicleTypeCount)));
    ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetInteger((char *)"Asset Densities", *(((int *)&this->m_vehicleTypeCount)));
    if (0 < this->m_vehicleTypeCount) {
      puVar5 = ((uint16_t *)&this->m_vehicleIds[0]);
      puVar4 = ((uint8_t *)&this->m_density[0]);
      iVar7 = 1;
      do {
        sprintf(propString,(char *)"Vehicle Type %02d",iVar7);
        sprintf(valueString,(char *)"Vehicle Density %02d",iVar7);
        ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetInteger(propString, iValue);
        ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetScalar(valueString, fValue);
        *puVar5 = (uint16_t)iValue;
        puVar5 = puVar5 + 1;
        *puVar4 = (char)(int)(fValue * 100.0f);
        newSystem = iVar7 < this->m_vehicleTypeCount;
        puVar4 = puVar4 + 1;
        iVar7 = iVar7 + 1;
      } while (newSystem);
    }
  }
  return;
}

// 0x1c9238 CLifeNode_CivilianTrafficControl::OnEnable
void CLifeNode_CivilianTrafficControl::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	LitterDensityEvent litter_event;
	if (!this->IsEnabled()) {
		((CLifeSystem *)(_7hamster_g_aSingletons[ESingletonType_LifeSystem]))->SetPopulationDensity(EDT_TRAFFIC, this->m_activeTrafficDensity);
		((CLifeSystem *)(_7hamster_g_aSingletons[ESingletonType_LifeSystem]))->SetPopulationDensity(EDT_PARKED, this->m_parkedTrafficDensity);
		litter_event.density = this->m_litterDensity;
		_Q310fuz_detail5eventt10list_entry1Z18LitterDensityEvent_end.next->fuz_event_receiver_call(litter_event);
		if (0 < this->m_vehicleTypeCount) {
			((SpoolableResourceManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager]))->NewPreferedEntities(SpooledPackageType_Vehicles, (SpooledEntryID *)this->m_vehicleIds, this->m_density, (uint8_t)this->m_vehicleTypeCount);
		}
		enabled = false;
		wireToFire = eWire_Success;
	}
}

// 0x1c9448 CLifeNode_CivilianTrafficControl::OnDisable
void CLifeNode_CivilianTrafficControl::OnDisable() {
  return;
}

// 0x1c9450 CLifeNode_CivilianTrafficControl::OnUpdate
int CLifeNode_CivilianTrafficControl::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  return 0x78;
}

