// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Overlays/IntegerArray.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Overlays/IntegerArray.cpp
#include <cmath>
#include "dpl.h"

// The PS2 FPU rounds each operation toward zero; the test compares the raw bytes.
static float ps2Round(double value) {
	float rounded = (float)value;
	double widened = (double)rounded;
	if ((value > 0.0 && widened > value) || (value < 0.0 && widened < value)) {
		rounded = nextafterf(rounded, 0.0f);
	}
	return rounded;
}

static float ps2Mul(float a, float b) {
	return ps2Round((double)a * (double)b);
}

static float ps2Add(float a, float b) {
	return ps2Round((double)a + (double)b);
}

// 0x1f7798 IntegerArray::IntegerArray
IntegerArray::IntegerArray(struct COverlays *pcOvl, int *pIDs, float fFactor, float fMax) {
	int *pId = pIDs;
	for (int i = 0; i < 5; ++i) {
		struct SGameOverlaySpec *spec = pcOvl->GetOverlay(*pId, 1);
		this->m_pOvl[i] = spec;
		if (spec == (struct SGameOverlaySpec *)0) {
			this->m_fBaseU[i] = 0.0f;
			this->m_fWidth[i] = 0.0f;
		} else {
			struct SGameOverlayGraphic *graphic = (struct SGameOverlayGraphic *)spec->buffer;
			this->m_fBaseU[i] = graphic->fU0;
			this->m_fWidth[i] = ps2Round((double)graphic->fU1 - (double)graphic->fU0);
		}
		pId = pId + 1;
	}
	this->m_fFactor = fFactor;
	this->m_fMax = fMax;
	this->m_fValue = 0.0f;
}

// 0x1f7880 IntegerArray::Initialise
void IntegerArray::Initialise(float value) {
	float clamped = (value < this->m_fMax) ? value : this->m_fMax;
	this->m_fValue = (0.0f < clamped) ? clamped : 0.0f;
}

// 0x1f7898 IntegerArray::AddValue
void IntegerArray::AddValue(float value) {
	float sum = this->m_fValue + value;
	float clamped = (sum < this->m_fMax) ? sum : this->m_fMax;
	this->m_fValue = (0.0f < clamped) ? clamped : 0.0f;
}

// 0x1f78b8 IntegerArray::SetValue
void IntegerArray::SetValue(float value) {
	float clamped = (value < this->m_fMax) ? value : this->m_fMax;
	this->m_fValue = (0.0f < clamped) ? clamped : 0.0f;
}

// 0x1f78d0 IntegerArray::Update
void IntegerArray::Update() {
	int value = (int)ps2Mul(this->m_fValue, this->m_fFactor);
	this->SetNumber(0, (value / 10000) % 10);
	this->SetNumber(1, (value / 1000) % 10);
	this->SetNumber(2, (value / 100) % 10);
	this->SetNumber(3, (value / 10) % 10);
	this->SetNumber(4, value % 10);
}

// 0x1f79c0 IntegerArray::SetNumber
void IntegerArray::SetNumber(int overlay, int number) {
	struct SGameOverlaySpec *spec = this->m_pOvl[overlay];
	if (spec != (struct SGameOverlaySpec *)0) {
		spec->enabled = 1;
		struct SGameOverlayGraphic *graphic = (struct SGameOverlayGraphic *)spec->buffer;
		float delta = ps2Mul((float)number, this->m_fWidth[overlay]);
		graphic->fU0 = ps2Add(this->m_fBaseU[overlay], delta);
		graphic->fU1 = ps2Add(graphic->fU0, this->m_fWidth[overlay]);
	}
}
