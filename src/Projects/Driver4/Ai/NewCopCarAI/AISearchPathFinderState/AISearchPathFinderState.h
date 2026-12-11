// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Ai/NewCopCarAI/AISearchPathFinderState/AISearchPathFinderState.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/NewCopCarAI/AISearchPathFinderState/AISearchPathFinderState.h
#include "dpl.h"

// 0x38f838 AISearchPathFinderStateClass::GetPositionVector
struct AIVector2FloatClass &AISearchPathFinderStateClass::GetPositionVector() {
	return m_PositionVector;
}

// 0x38f840 AISearchPathFinderStateClass::GetRegionIndex
int32 AISearchPathFinderStateClass::GetRegionIndex() {
	return m_uiRegionIndex;
}

// 0x38f848 AISearchPathFinderStateClass::GetCellMapCoords
AIVector2U32Class AISearchPathFinderStateClass::GetCellMapCoords() {
	return m_CellMapCoords;
}

// 0x38f860 AISearchPathFinderStateClass::GetHeightLevel
uint8 AISearchPathFinderStateClass::GetHeightLevel() {
	return m_uiHeightLevel;
}

// 0x38f868 AISearchPathFinderStateClass::GetHeadingDirection
uint8 AISearchPathFinderStateClass::GetHeadingDirection() {
	return m_uiHeadingDirection;
}

// 0x38f870 AISearchPathFinderStateClass::GetParentTurning
int8 AISearchPathFinderStateClass::GetParentTurning() {
	return m_iParentTurning;
}

// 0x38f878 AISearchPathFinderStateClass::GetPortalIndex
uint8 AISearchPathFinderStateClass::GetPortalIndex() {
	return m_ui8PortalIndex;
}
