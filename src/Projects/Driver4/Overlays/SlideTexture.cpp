// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Overlays/SlideTexture.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Overlays/SlideTexture.cpp
#include "dpl.h"

// 0x1fae50 SlideTexture::Update
void SlideTexture::Update() {
	if (m_pGraphic == nullptr) {
		return;
	}
	float value = m_fValue.value;
	float target = m_fValue.target;
	if (value < target) {
		value = value + m_fValue.incStep;
		m_fValue.value = value;
		if (target < value) {
			m_fValue.value = target;
		}
	} else if (target < value) {
		value = value - m_fValue.decStep;
		m_fValue.value = value;
		if (value < target) {
			m_fValue.value = target;
		}
	}
	if (m_fValue.value < m_fValue.minVal) {
		m_fValue.value = m_fValue.minVal;
	} else if (m_fValue.maxVal < m_fValue.value) {
		m_fValue.value = m_fValue.maxVal;
	}
	float u = m_fValue.value * 0.0064453124f;
	m_pGraphic->fU0 = m_fBaseU + u;
	m_pGraphic->fU1 = m_pGraphic->fU0 + m_fWidth;
}

// 0x1faf20 SlideTexture::SlideTexture
SlideTexture::SlideTexture(struct COverlays *pcOvl, int id, float fMax) {
	m_fValue.target = 0.0f;
	m_fValue.value = 0.0f;
	m_fValue.incStep = 0.0f;
	m_fValue.decStep = 0.0f;
	m_fValue.maxVal = 0.0f;
	m_fValue.minVal = 0.0f;
	m_pGraphic = pcOvl->GetOverlayGraphic(id);
	if (m_pGraphic == nullptr) {
		m_fBaseU = 0.0f;
		m_fWidth = 0.0f;
	} else {
		m_fBaseU = -0.015625f;
		m_fWidth = m_pGraphic->fU1 - m_pGraphic->fU0;
	}
	m_fValue.maxVal = fMax;
	m_fValue.decStep = 4.0f;
	m_fValue.target = 0.0f;
	m_fValue.value = 0.0f;
	m_fValue.incStep = 4.0f;
	m_fValue.minVal = 0.0f;
}

// 0x1fafd8 SlideTexture::Initialise
void SlideTexture::Initialise(float value) {
	if (value < m_fValue.minVal) {
		m_fValue.target = m_fValue.minVal;
	} else if (m_fValue.maxVal < value) {
		m_fValue.target = m_fValue.maxVal;
	} else {
		m_fValue.target = value;
	}
	m_fValue.value = m_fValue.target;
}

// 0x1fb010 SlideTexture::SetValue
void SlideTexture::SetValue(float value) {
	if (value < m_fValue.minVal) {
		m_fValue.target = m_fValue.minVal;
	} else if (m_fValue.maxVal < value) {
		m_fValue.target = m_fValue.maxVal;
	} else {
		m_fValue.target = value;
	}
}
