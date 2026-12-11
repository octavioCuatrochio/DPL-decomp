// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Ai/NewCopCarAI/AISearchPathFinderState/AISearchPathFinderState.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/NewCopCarAI/AISearchPathFinderState/AISearchPathFinderState.cpp
#include "dpl.h"

// 0x12aa10 AISearchPathFinderStateClass::GetHeadingDirectionUnitVector
struct AIVector2FloatClass AISearchPathFinderStateClass::GetHeadingDirectionUnitVector() {
	struct AIVector2FloatClass result;
	switch (m_uiHeadingDirection) {
	case 0:
		result.m_s = -0.8660254f;
		result.m_t = 0.5f;
		break;
	case 1:
		result.m_s = -0.8660254f;
		result.m_t = -0.5f;
		break;
	case 2:
		result.m_s = 0.0f;
		result.m_t = -1.0f;
		break;
	case 3:
		result.m_s = 0.8660254f;
		result.m_t = -0.5f;
		break;
	case 4:
		result.m_s = 0.8660254f;
		result.m_t = 0.5f;
		break;
	case 5:
		result.m_s = 0.0f;
		result.m_t = 1.0f;
		break;
	default:
		result.m_s = 0.0f;
		result.m_t = 0.0f;
		break;
	}
	return result;
}

// 0x12aae0 AISearchPathFinderStateClass::GetHeadingDirectionAngle
MAreal AISearchPathFinderStateClass::GetHeadingDirectionAngle() {
	switch (m_uiHeadingDirection) {
	case 0:
		return -1.0471976f;
	case 1:
		return -2.0943952f;
	case 2:
		return 3.1415927f;
	case 3:
		return 2.0943952f;
	case 4:
		return 1.0471976f;
	case 5:
		return 0.0f;
	default:
		return -10.0f;
	}
}

// 0x12ab88 AISearchPathFinderStateClass::operator=
struct AISearchPathFinderStateClass &AISearchPathFinderStateClass::operator=(struct AISearchPathFinderStateClass &rhs) {
	m_PositionVector.m_s = rhs.m_PositionVector.m_s;
	m_PositionVector.m_t = rhs.m_PositionVector.m_t;
	unsigned int t = rhs.m_CellMapCoords.m_t;
	m_CellMapCoords.m_s = rhs.m_CellMapCoords.m_s;
	m_CellMapCoords.m_t = t;
	m_uiRegionIndex = rhs.m_uiRegionIndex;
	m_uiHeightLevel = rhs.m_uiHeightLevel;
	m_uiHeadingDirection = rhs.m_uiHeadingDirection;
	m_iParentTurning = rhs.m_iParentTurning;
	m_ui8PortalIndex = rhs.m_ui8PortalIndex;
	return *this;
}
