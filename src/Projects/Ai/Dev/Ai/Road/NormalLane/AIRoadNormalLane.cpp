// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Ai/Dev/Ai/Road/NormalLane/AIRoadNormalLane.cpp
// Bodies: python3 -I tools/agent.py body Projects/Ai/Dev/Ai/Road/NormalLane/AIRoadNormalLane.cpp
#include "dpl.h"

// 0x30f198 AI::Road::NormalLane::ConnectorClass::ptr
struct AI__Road__NormalLane__Class *AI__Road__ConnectorClass::ptr__c() {
	return _Q32AI4Road10NormalLane_theArray + ((unsigned short)this->m_indexAndExtremity & 0x7fff);
}

// 0x30f1b8 AI::Road::NormalLane::ConnectorClass::extremity
// same signature as 0x30c9e8 (AI::Road::ConnectorClass::extremity): GCC emits several copies of ctors/dtors; port it once there.

// 0x30f1d0 AI::Road::NormalLane::Class::import
void AI__Road__NormalLane__Class::import(unsigned int base, struct OffsetClass *laneOffsetArray, struct AI__Road__Class *roadArray, struct AI__Road__NormalLane__Junction__Exit__Class *junctionExitArray, unsigned short *junctionExitIndexArray, struct AI__Road__NormalLane__Class *array, struct AI__Road__ConnectorClass *connectorArray) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned char connectorIndex;
	// struct AI__Road__NormalLane__Class *array;
	// unsigned char junctionExitIndex;
	_Q32AI4Road10NormalLane_theConnectorArray = connectorArray;
	_Q32AI4Road10NormalLane_theJunctionExitArray = junctionExitArray;
	AI__Road__Lane__Class::import(base, laneOffsetArray, roadArray);
	unsigned char size = this->connectorArraySize();
	if (size != 0) {
		unsigned char connectorIndex = 0;
		do {
			this->connector(connectorIndex);
			connectorIndex = (unsigned char)(connectorIndex + 1);
			_Q32AI4Road10NormalLane_theArray = array;
		} while (connectorIndex < size);
	}
	if (this->m_junctionExitArraySize != 0) {
		unsigned char junctionExitIndex = 0;
		do {
			struct AI__Road__NormalLane__Junction__Exit__Class &this_00 = this->junctionExit(junctionExitIndex);
			this_00.import(base, junctionExitArray, junctionExitIndexArray, array);
			junctionExitIndex = (unsigned char)(junctionExitIndex + 1);
		} while (junctionExitIndex < this->m_junctionExitArraySize);
	}
}

// 0x30f2d8 AI::Road::NormalLane::Class::connectorArraySize
unsigned char AI__Road__NormalLane__Class::connectorArraySize() {
	return this->m_connectorArraySizeAndCulDeSac & 0x7f;
}

// 0x30f2e8 AI::Road::NormalLane::Class::connectorArray
struct AI__Road__ConnectorClass *AI__Road__NormalLane__Class::connectorArray() {
	return _Q32AI4Road10NormalLane_theConnectorArray + this->m_connectorIndex;
}

// 0x30f300 AI::Road::NormalLane::Class::connector
struct AI__Road__ConnectorClass &AI__Road__NormalLane__Class::connector(unsigned char index) {
	return _Q32AI4Road10NormalLane_theConnectorArray[this->m_connectorIndex + index];
}

// 0x30f328 AI::Road::NormalLane::Class::junctionExitArray
struct AI__Road__NormalLane__Junction__Exit__Class *AI__Road__NormalLane__Class::junctionExitArray() {
	return _Q32AI4Road10NormalLane_theJunctionExitArray + this->m_junctionExitIndex;
}

// 0x30f348 AI::Road::NormalLane::Class::junctionExit
struct AI__Road__NormalLane__Junction__Exit__Class &AI__Road__NormalLane__Class::junctionExit(unsigned char index) {
	return _Q32AI4Road10NormalLane_theJunctionExitArray[this->m_junctionExitIndex + index];
}

// 0x30f370 AI::Road::NormalLane::Class::culDeSac
bool AI__Road__NormalLane__Class::culDeSac() {
	return (this->m_connectorArraySizeAndCulDeSac >> 7) != 0;
}
