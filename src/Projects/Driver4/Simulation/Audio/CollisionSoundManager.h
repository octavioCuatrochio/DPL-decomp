// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Simulation/Audio/CollisionSoundManager.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Audio/CollisionSoundManager.h
#include "dpl.h"

// 0x3b2d98 CScrapeSound::Stop
void CScrapeSound::Stop() {
	if (m_channel.m_piChannel.m_pPointer != nullptr) {
		m_channel.Stop();
		m_alive = 0;
	}
}
