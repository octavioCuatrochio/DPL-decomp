// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Overlays/PagerIcon.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Overlays/PagerIcon.cpp
#include "dpl.h"
#include <cstring>

// writes the w (alpha) lane of a 128-bit vector
static void setAlpha(MAv4 &colour, float alpha) {
	std::memcpy(reinterpret_cast<char *>(&colour.m_Vector) + 3 * sizeof(float), &alpha, sizeof(float));
}

// 0x1f91d0 PagerIcon::Activate
void PagerIcon::Activate() {
	if (m_pPagerSpec != nullptr && m_pPagerGraphic != nullptr) {
		m_pPagerSpec->enabled = 1;
		setAlpha(m_pPagerGraphic->vColour, 1.0f);
		m_fPagerStartTime = (float)((CGameTime *)_7hamster_g_aSingletons[ESingletonType_Time])->m_nGameFrame * 0.008333334f;
		((CRumble *)_7hamster_g_aSingletons[ESingletonType_Rumble])->SetCopAware(EPlayer1);
		if (((IInitialisationData *)_7hamster_g_aSingletons[ESingletonType_InitialisationData])->GetEra() == Then) {
			m_cSound.Trigger(0xb4, 0, 1.0f, 1.0f);
		} else {
			m_cSound.Trigger(0xb5, 0, 1.0f, 1.0f);
		}
	}
}

// 0x1f92b0 PagerIcon::Initialise
void PagerIcon::Initialise(struct COverlays *pcOverlays, int *pIDs) {
	m_pPagerSpec = pcOverlays->GetOverlay(*pIDs, 1);
	m_pPagerGraphic = pcOverlays->GetOverlayGraphic(*pIDs);
	m_fFlashValue = 0.0f;
	m_fPagerStartTime = 0.0f;
}

// 0x1f9318 PagerIcon::Update
void PagerIcon::Update() {
	if (m_pPagerSpec != nullptr && m_pPagerSpec->enabled != 0) {
		float elapsed = (float)((CGameTime *)_7hamster_g_aSingletons[ESingletonType_Time])->m_nGameFrame * 0.008333334f - m_fPagerStartTime;
		if (5.0f <= elapsed) {
			Deactivate();
		}
	}
}

// 0x1f9388 PagerIcon::UpdateDraw
void PagerIcon::UpdateDraw() {
	if (m_pPagerGraphic != nullptr) {
		float value = m_fFlashValue + 0.1f;
		m_fFlashValue = value;
		if (1.0f <= value) {
			m_fFlashValue = value - 2.0f;
		}
		setAlpha(m_pPagerGraphic->vColour, __builtin_fabsf(m_fFlashValue));
	}
}

// 0x1f93f0 PagerIcon::Deactivate
void PagerIcon::Deactivate() {
	if (m_pPagerGraphic != nullptr) {
		m_pPagerSpec->enabled = 0;
	}
}
