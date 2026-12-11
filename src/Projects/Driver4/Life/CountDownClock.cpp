// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/CountDownClock.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/CountDownClock.cpp
#include "dpl.h"

// Game time in seconds: frame counter * (1/120) (0x3c088889).
static float GameSeconds() {
	CGameTime *time = (CGameTime *)_7hamster_g_aSingletons[ESingletonType_Time];
	return (float)time->m_nGameFrame * 0.008333334f;
}

// 0x182530 CCountdownClock::Initialise
void CCountdownClock::Initialise() {
	float now = GameSeconds();
	m_bPaused = true;
	m_bPersisted = false;
	m_bEnabled = false;
	m_bCountUp = false;
	m_bTimeIsUpFlushed = false;
	m_fReferenceTime = now;
}

// 0x182570 CCountdownClock::Enable
void CCountdownClock::Enable(bool bEnable) {
	m_bEnabled = bEnable;
}

// 0x182578 CCountdownClock::IsEnabled
bool CCountdownClock::IsEnabled() {
	return m_bEnabled != false;
}

// 0x182590 CCountdownClock::Pause
void CCountdownClock::Pause(bool bPause) {
	if (m_bPaused != bPause) {
		float fCurrTime = GetTime();
		m_bPaused = bPause;
		if (bPause) {
			m_fReferenceTime = fCurrTime;
		} else if (!m_bCountUp) {
			m_fReferenceTime = fCurrTime + GameSeconds();
		} else {
			m_fReferenceTime = fCurrTime - GameSeconds();
		}
	}
}

// 0x182638 CCountdownClock::CountUp
void CCountdownClock::CountUp(bool bCountUp) {
	if (m_bCountUp != bCountUp) {
		float fCurrTime = GetTime();
		m_bCountUp = bCountUp;
		if (!m_bPaused) {
			if (bCountUp) {
				m_fReferenceTime = fCurrTime - GameSeconds();
			} else {
				m_fReferenceTime = fCurrTime + GameSeconds();
			}
		}
	}
}

// 0x1826d8 CCountdownClock::GetTime
float CCountdownClock::GetTime() {
	return GetTime(GameSeconds());
}

// 0x182710 CCountdownClock::GetTime
float CCountdownClock::GetTime(float fGameTime) {
	if (m_bPaused) {
		return m_fReferenceTime;
	}
	if (!m_bCountUp) {
		return m_fReferenceTime - fGameTime;
	}
	return m_fReferenceTime + fGameTime;
}

// 0x182740 CCountdownClock::SetTime
void CCountdownClock::SetTime(float fTime) {
	m_bTimeIsUpFlushed = false;
	if (m_bPaused) {
		m_fReferenceTime = fTime;
	} else if (!m_bCountUp) {
		m_fReferenceTime = fTime + GameSeconds();
	} else {
		m_fReferenceTime = fTime - GameSeconds();
	}
}
