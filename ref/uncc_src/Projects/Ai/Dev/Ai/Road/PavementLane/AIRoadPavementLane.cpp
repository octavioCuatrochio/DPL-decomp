// STATUS: NOT STARTED

#include "AIRoadPavementLane.h"

Class *AI::Road::PavementLane::theArray = NULL;
ConnectorClass *AI::Road::PavementLane::theConnectorArray = NULL;
Class *AI::Road::PavementLane::theJunctionExitArray = NULL;

ConnectorClass* AI::Road::PavementLane::ConnectorClass::ConnectorClass(short unsigned int index, AIExtremityEnum extremity) {}

void AI::Road::PavementLane::ConnectorClass::import(Class *array) {}

Class* AI::Road::PavementLane::ConnectorClass::ptr() {}

AIExtremityEnum AI::Road::PavementLane::ConnectorClass::extremity() {}

Class* AI::Road::PavementLane::Class::Class(Class &lane, unsigned char *connectorArraySizeArray, short unsigned int *connectorIndexArray, short unsigned int *continiousJunctionExitIndexArray, short unsigned int *crossingJunctionExitIndexArray) {}

void AI::Road::PavementLane::Class::import(unsigned int base, OffsetClass *laneOffsetArray, Class *roadArray, Class *array, ConnectorClass *connectorArray, Class *junctionExitArray) {
	unsigned int extremityIndex;
	unsigned char connectorIndex;
	Class *array;
}

unsigned char AI::Road::PavementLane::Class::connectorArraySize(AIExtremityEnum extremity) {}

ConnectorClass* AI::Road::PavementLane::Class::connectorArray(AIExtremityEnum extremity) {}

ConnectorClass& AI::Road::PavementLane::Class::connector(AIExtremityEnum extremity, unsigned char index) {}

Class* AI::Road::PavementLane::Class::continiousJunctionExitPtr(AIExtremityEnum extremity) {}

Class* AI::Road::PavementLane::Class::crossingJunctionExitPtr(AIExtremityEnum extremity) {}
