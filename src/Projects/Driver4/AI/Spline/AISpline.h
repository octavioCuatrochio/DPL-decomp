// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/AI/Spline/AISpline.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/AI/Spline/AISpline.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3da460 AI::Spline::LineClass::tangentDirectionUnit
struct MAv4 AI__Spline__LineClass::tangentDirectionUnit() {
	// tail call: the tangent of a straight line is its direction
	return this->directionUnit();
}

