// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/Environment/PedestrianDensity/LifeNode_PedestrianDensity.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Environment/PedestrianDensity/LifeNode_PedestrianDensity.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1ca040 CLifeNode_PedestrianDensity::OnInitialise
void CLifeNode_PedestrianDensity::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SAssetDensity assetDensities;
	// uint i;
	// int iValue;
	// MAreal fValue;
	// char propString[32];
	// char valueString[32];
  int *piVar1;
  bool bVar2;
  uint16_t *puVar3;
  float *pfVar4;
  uint8_t *puVar5;
  uint uVar6;
  int iVar7;
  float fVar8;
  SAssetDensity assetDensities;
  char propString [32];
  char valueString [32];
  int iValue;
  MAreal fValue;
  
  (*(uint32_t *)&this->m_pedDensity) = 0;
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetScalar((char *)"Pedestrian Density", *(((float *)&this->m_pedDensity)));
  assetDensities.m_size = 0;
  bVar2 = ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetAssetDensitys((char *)"Asset Densities", assetDensities);
  if (bVar2) {
    uVar6 = 0;
    (*(uint *)&this->m_characterTypeCount) = assetDensities.m_size;
    if (assetDensities.m_size != 0) {
      puVar5 = ((uint8_t *)&this->m_characterDensityPercentages[0]);
      puVar3 = ((uint16_t *)&this->m_characterIDs[0]);
      pfVar4 = assetDensities.m_densities;
      do {
        fVar8 = *pfVar4;
        uVar6 = uVar6 + 1;
        piVar1 = (int *)(pfVar4 + -0x14);
        pfVar4 = pfVar4 + 1;
        *puVar3 = (short)*piVar1;
        puVar3 = puVar3 + 1;
        *puVar5 = (char)(int)(fVar8 * 100.0f);
        puVar5 = puVar5 + 1;
      } while (uVar6 < assetDensities.m_size);
    }
  }
  else {
    ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetInteger((char *)"Character Type Count", *(((int *)&this->m_characterTypeCount)));
    if (0 < this->m_characterTypeCount) {
      puVar3 = ((uint16_t *)&this->m_characterIDs[0]);
      puVar5 = ((uint8_t *)&this->m_characterDensityPercentages[0]);
      iVar7 = 1;
      do {
        iValue = 0;
        fValue = 0.0f;
        sprintf(propString,(char *)"Character Type %02d",iVar7);
        sprintf(valueString,(char *)"Ped Density %02d",iVar7);
        ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetInteger(propString, iValue);
        ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetScalar(valueString, fValue);
        *puVar3 = (uint16_t)iValue;
        puVar3 = puVar3 + 1;
        *puVar5 = (char)(int)(fValue * 100.0f);
        bVar2 = iVar7 < this->m_characterTypeCount;
        puVar5 = puVar5 + 1;
        iVar7 = iVar7 + 1;
      } while (bVar2);
    }
  }
  return;
}

// 0x1ca340 CLifeNode_PedestrianDensity::OnEnable
void CLifeNode_PedestrianDensity::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
  bool isEnabled;
  
  isEnabled = (this)->IsEnabled();
  if (!isEnabled) {
    ((SpoolableResourceManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager]))->NewPreferedEntities(SpooledPackageType_CharacterSkins, this->m_characterIDs, this->m_characterDensityPercentages, (uint8_t)this->m_characterTypeCount);
    ((CCharacterCategoryManager *)(_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager]))->ApplyPriorityList(this->m_characterIDs, this->m_characterDensityPercentages, (uint)(byte)this->m_characterTypeCount);
    ((CLifeSystem *)(_7hamster_g_aSingletons[ESingletonType_LifeSystem]))->SetPopulationDensity(EDT_PEDESTRIAN, this->m_pedDensity);
    enabled = false;
    wireToFire = eWire_Success;
  }
  return;
}

// 0x1ca400 CLifeNode_PedestrianDensity::OnDisable
void CLifeNode_PedestrianDensity::OnDisable() {
  return;
}

// 0x1ca408 CLifeNode_PedestrianDensity::OnUpdate
int CLifeNode_PedestrianDensity::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  return 0x78;
}

