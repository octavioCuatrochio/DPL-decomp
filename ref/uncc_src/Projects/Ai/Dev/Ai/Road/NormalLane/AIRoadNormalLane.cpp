// STATUS: NOT STARTED

#include "AIRoadNormalLane.h"

Class *AI::Road::NormalLane::theArray = NULL;
ConnectorClass *AI::Road::NormalLane::theConnectorArray = NULL;
Class *AI::Road::NormalLane::theJunctionExitArray = NULL;

ConnectorClass* AI::Road::NormalLane::ConnectorClass::ConnectorClass(short unsigned int index, AIExtremityEnum extremity) {}

void AI::Road::NormalLane::ConnectorClass::import(Class *array) {}

Class* AI::Road::NormalLane::ConnectorClass::ptr() {}

AIExtremityEnum AI::Road::NormalLane::ConnectorClass::extremity() {}

Class* AI::Road::NormalLane::Class::Class(Class &lane, unsigned char connectorArraySize, short unsigned int connectorIndex, unsigned char junctionExitArraySize, short unsigned int junctionExitIndex, bool culDeSac) {}

void AI::Road::NormalLane::Class::import(unsigned int base, OffsetClass *laneOffsetArray, Class *roadArray, Class *junctionExitArray, short unsigned int *junctionExitIndexArray, Class *array, ConnectorClass *connectorArray) {
	unsigned char connectorIndex;
	Class *array;
	unsigned char junctionExitIndex;
}

unsigned char AI::Road::NormalLane::Class::connectorArraySize() {}

ConnectorClass* AI::Road::NormalLane::Class::connectorArray() {}

ConnectorClass& AI::Road::NormalLane::Class::connector(unsigned char index) {}

Class* AI::Road::NormalLane::Class::junctionExitArray() {}

Class& AI::Road::NormalLane::Class::junctionExit(unsigned char index) {}

bool AI::Road::NormalLane::Class::culDeSac() {}
