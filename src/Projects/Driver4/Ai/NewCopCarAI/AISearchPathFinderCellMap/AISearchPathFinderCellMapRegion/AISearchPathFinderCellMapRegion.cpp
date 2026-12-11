// STATUS: PORTED
// bucket: broken   PS2 file: Projects/Driver4/Ai/NewCopCarAI/AISearchPathFinderCellMap/AISearchPathFinderCellMapRegion/AISearchPathFinderCellMapRegion.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/NewCopCarAI/AISearchPathFinderCellMap/AISearchPathFinderCellMapRegion/AISearchPathFinderCellMapRegion.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x12a2b0 AISearchPathFinderCellMapRegionClass::GetCellMapCoordsFromPositionVector
bool AISearchPathFinderCellMapRegionClass::GetCellMapCoordsFromPositionVector(struct AIVector2FloatClass &positionVectorToCheck, AIVector2U32Class &returnCoords) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AIVector2FloatClass &positionVectorToCheck;
	// int inOffsetRow;
	// MAreal s;
	// MAreal t;
	// MAreal x;
  bool bVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  
  fVar2 = positionVectorToCheck.m_s;
  fVar4 = (this->m_RegionPositionVector).m_s;
  bVar1 = false;
  if (fVar4 <= fVar2) {
    if (fVar4 + 768.0f <= fVar2) {
      bVar1 = false;
    }
    else {
      fVar3 = (this->m_RegionPositionVector).m_t;
      fVar2 = (float)((int)((fVar2 - fVar4) * 0.41666666f) & 1) * 1.2f;
      bVar1 = false;
      if ((fVar3 + fVar2 <= positionVectorToCheck.m_t) && (bVar1 = false, positionVectorToCheck.m_t < fVar3 + 768.0f + fVar2)) {
        bVar1 = true;
      }
    }
  }
  if (bVar1) {
    fVar4 = floorf((positionVectorToCheck.m_s - (this->m_RegionPositionVector).m_s) * 0.41666666f);
    fVar2 = floorf((positionVectorToCheck.m_t - (this->m_RegionPositionVector).m_t) * 0.41666666f - (float)(returnCoords.m_s & 1) * 0.5f);
    fVar2 = BITCAST(float,BITCAST(int,fVar2) * (uint)(0.0f <= fVar2));
    fVar4 = BITCAST(float,BITCAST(int,fVar4) * (uint)(0.0f <= fVar4));
    returnCoords.m_t =
         (int)(BITCAST(float,(uint)(319.0f < fVar2) * 0x439f8000 | BITCAST(int,fVar2) * (uint)(319.0f >= fVar2)));
    returnCoords.m_s =
         (int)(BITCAST(float,(uint)(319.0f < fVar4) * 0x439f8000 | BITCAST(int,fVar4) * (uint)(319.0f >= fVar4)));
  }
  return bVar1;
}

// 0x12a458 AISearchPathFinderCellMapRegionClass::AISearchPathFinderCellMapRegionClass
AISearchPathFinderCellMapRegionClass::AISearchPathFinderCellMapRegionClass() {
  this->m_iRegionIndex = -1;
  (this->m_RegionPositionVector).m_t = 999999.0f;
  (this->m_RegionPositionVector).m_s = 999999.0f;
  this->m_psAssociatedCellMap = nullptr;
}

// 0x12a480 AISearchPathFinderCellMapRegionClass::SetRegionPositionVector
void AISearchPathFinderCellMapRegionClass::SetRegionPositionVector(struct AIVector2FloatClass &inRegionPosition) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AIVector2FloatClass &rhs;
  (this->m_RegionPositionVector).m_s = inRegionPosition.m_s;
  (this->m_RegionPositionVector).m_t = inRegionPosition.m_t;
  return;
}

// 0x12a498 AISearchPathFinderCellMapRegionClass::SetRegionIndex
void AISearchPathFinderCellMapRegionClass::SetRegionIndex(int inRegionIndex) {
  this->m_iRegionIndex = inRegionIndex;
  return;
}

// 0x12a4a0 AISearchPathFinderCellMapRegionClass::SetAssociatedCellMap
void AISearchPathFinderCellMapRegionClass::SetAssociatedCellMap(struct CompressedMap &inAssociatedCellMap) {
  this->m_psAssociatedCellMap = (&inAssociatedCellMap);
  return;
}

// 0x12a4b0 AISearchPathFinderCellMapRegionClass::GetRegionIndex
int AISearchPathFinderCellMapRegionClass::GetRegionIndex() {
  return this->m_iRegionIndex;
}

// 0x12a4b8 AISearchPathFinderCellMapRegionClass::GetAssociatedCellMap
struct CompressedMap *AISearchPathFinderCellMapRegionClass::GetAssociatedCellMap() {
  return this->m_psAssociatedCellMap;
}

// 0x12a4d0 AISearchPathFinderCellMapRegionClass::GetPositionVectorFromCellMapCoords
bool AISearchPathFinderCellMapRegionClass::GetPositionVectorFromCellMapCoords(AIVector2U32Class &coordsToCheck, struct AIVector2FloatClass &returnPositionVector) {
  returnPositionVector.m_s =
       (this->m_RegionPositionVector).m_s + ((float)coordsToCheck.m_s + 0.5f) * 2.4f;
  returnPositionVector.m_t =
       (this->m_RegionPositionVector).m_t +
       ((float)coordsToCheck.m_t + (float)((coordsToCheck.m_s & 1) + 1) * 0.5f) * 2.4f;
  return true;
}

