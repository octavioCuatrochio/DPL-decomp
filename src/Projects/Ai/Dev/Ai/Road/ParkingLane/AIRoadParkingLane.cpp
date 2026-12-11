// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Ai/Dev/Ai/Road/ParkingLane/AIRoadParkingLane.cpp
// Bodies: python3 -I tools/agent.py body Projects/Ai/Dev/Ai/Road/ParkingLane/AIRoadParkingLane.cpp
#include "dpl.h"

// 0x30f960 AI::Road::ParkingLane::Class::import
void AI__Road__ParkingLane__Class::import(unsigned int base, struct OffsetClass *laneOffsetArray, struct AI__Road__Class *roadArray) {
    AI__Road__Lane__Class::import(base, laneOffsetArray, roadArray);
}

