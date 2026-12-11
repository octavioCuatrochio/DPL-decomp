// STATUS: PARTIAL GetAngle matches asm but the tester reads its struct CAngle return from $v0 (stale vtable ptr 6.1e-39) instead of $f0; Step/ctor (which call it) PASS
// bucket: broken   PS2 file: Projects/Driver4/Visuals/Camera/CLookAround.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Visuals/Camera/CLookAround.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x29d828 CLookAround::Step
void CLookAround::Step(struct IInputMap *piInputMap) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAngle a;
	// struct CAngle &lhs;
	this->m_fPreviousHeading.m_fAngle = this->m_fHeading.m_value.m_fAngle;
	CAngle target = GetAngle(piInputMap);
	float diff = CAngle::MakeBetweenPiAndMinusPi(this->m_fPreviousHeading.m_fAngle - target.m_fAngle);
	this->m_bSwitch = 2.3561945f < __builtin_fabsf(diff);
	if (this->m_bSwitch) {
		this->m_fHeading.m_value.m_fAngle = target.m_fAngle;
		this->m_fHeading.m_target.m_fAngle = target.m_fAngle;
		this->m_fHeading.m_fFactor = 0.052f;
		this->m_fPreviousHeading.m_fAngle = target.m_fAngle;
	} else {
		this->m_fHeading.m_target.m_fAngle = target.m_fAngle;
		float a = CAngle::MakeBetweenPiAndMinusPi(this->m_fHeading.m_value.m_fAngle - target.m_fAngle);
		float b = CAngle::MakeBetweenPiAndMinusPi(a * this->m_fHeading.m_fFactor);
		this->m_fHeading.m_value.m_fAngle = CAngle::MakeBetweenPiAndMinusPi(this->m_fHeading.m_value.m_fAngle - b);
	}
}

// 0x29d908 CLookAround::CLookAround
CLookAround::CLookAround(struct IInputMap *piInputMap) {
	CAngle angle = GetAngle(piInputMap);
	this->m_fPreviousHeading.m_fAngle = angle.m_fAngle;
	this->m_fHeading.m_fFactor = 0.052f;
	this->m_fHeading.m_value.m_fAngle = angle.m_fAngle;
	this->m_fHeading.m_target.m_fAngle = angle.m_fAngle;
	this->m_bSwitch = false;
}

// 0x29d950 CLookAround::GetAngle
struct CAngle CLookAround::GetAngle(struct IInputMap *piInputMap) {
	// locals in the PS2 build (incl. inlined callees):
	// float fX;
	// float fY;
	float angle;
	if (piInputMap == nullptr) {
		angle = 0.0f;
	} else {
		float fX = piInputMap->GetValue((EInputAction)2);
		float fY = piInputMap->GetValue((EInputAction)3);
		if (fX == 0.0f && fY == 0.0f) angle = 0.0f;
		else angle = -maATan2(fX, fY);
	}
	CAngle result;
	result.m_fAngle = CAngle::MakeBetweenPiAndMinusPi(angle);
	return result;
}

