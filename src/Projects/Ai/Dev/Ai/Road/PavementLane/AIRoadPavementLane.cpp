// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Ai/Dev/Ai/Road/PavementLane/AIRoadPavementLane.cpp
// Bodies: python3 -I tools/agent.py body Projects/Ai/Dev/Ai/Road/PavementLane/AIRoadPavementLane.cpp
#include "dpl.h"

// 0x30f6c0 AI::Road::PavementLane::ConnectorClass::ptr
// same signature as 0x30f198 (AI::Road::NormalLane::ConnectorClass::ptr): GCC emits several copies of ctors/dtors; port it once there.

// 0x30f6e0 AI::Road::PavementLane::ConnectorClass::extremity
// same signature as 0x30c9e8 (AI::Road::ConnectorClass::extremity): GCC emits several copies of ctors/dtors; port it once there.

// 0x30f6f8 AI::Road::PavementLane::Class::import
void AI__Road__PavementLane__Class::import(unsigned int base, struct OffsetClass *laneOffsetArray, struct AI__Road__Class *roadArray, struct AI__Road__PavementLane__Class *array, struct AI__Road__ConnectorClass *connectorArray, struct AI__Road__PavementLane__Junction__Exit__Class *junctionExitArray) {
	_Q32AI4Road12PavementLane_theConnectorArray = connectorArray;
	_Q32AI4Road12PavementLane_theJunctionExitArray = junctionExitArray;
	AI__Road__Lane__Class::import(base, laneOffsetArray, roadArray);
	for (int extremity = 0; extremity < 2; ++extremity) {
		unsigned char index = 0;
		if (this->m_connectorArraySizeArray[extremity] != 0) {
			do {
				this->connector((AIExtremityEnum)extremity, index);
				index = (unsigned char)(index + 1);
				_Q32AI4Road12PavementLane_theArray = array;
			} while (index < this->m_connectorArraySizeArray[extremity]);
		}
		if (this->m_continiousJunctionExitIndexArray[extremity] != 0xffff) {
			struct AI__Road__PavementLane__Junction__Exit__Class *exitPtr = this->continiousJunctionExitPtr((AIExtremityEnum)extremity);
			exitPtr->import(base, array);
		}
		if (this->m_crossingJunctionExitIndexArray[extremity] != 0xffff) {
			struct AI__Road__PavementLane__Junction__Exit__Class *exitPtr = this->crossingJunctionExitPtr((AIExtremityEnum)extremity);
			exitPtr->import(base, array);
		}
	}
}

// 0x30f858 AI::Road::PavementLane::Class::connectorArraySize
unsigned char AI__Road__PavementLane__Class::connectorArraySize(AIExtremityEnum extremity) {
	return this->m_connectorArraySizeArray[extremity];
}

// 0x30f868 AI::Road::PavementLane::Class::connector
struct AI__Road__ConnectorClass &AI__Road__PavementLane__Class::connector(AIExtremityEnum extremity, unsigned char index) {
	return _Q32AI4Road12PavementLane_theConnectorArray[(unsigned short)this->m_connectorIndexArray[extremity] + (unsigned int)index];
}

// 0x30f898 AI::Road::PavementLane::Class::continiousJunctionExitPtr
struct AI__Road__PavementLane__Junction__Exit__Class *AI__Road__PavementLane__Class::continiousJunctionExitPtr(AIExtremityEnum extremity) {
	if (this->m_continiousJunctionExitIndexArray[extremity] == 0xffff) {
		return (struct AI__Road__PavementLane__Junction__Exit__Class *)0x0;
	}
	return _Q32AI4Road12PavementLane_theJunctionExitArray + (unsigned short)this->m_continiousJunctionExitIndexArray[extremity];
}

// 0x30f8d0 AI::Road::PavementLane::Class::crossingJunctionExitPtr
struct AI__Road__PavementLane__Junction__Exit__Class *AI__Road__PavementLane__Class::crossingJunctionExitPtr(AIExtremityEnum extremity) {
	if (this->m_crossingJunctionExitIndexArray[extremity] == 0xffff) {
		return (struct AI__Road__PavementLane__Junction__Exit__Class *)0x0;
	}
	return _Q32AI4Road12PavementLane_theJunctionExitArray + (unsigned short)this->m_crossingJunctionExitIndexArray[extremity];
}
