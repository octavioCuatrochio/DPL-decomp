// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Simulation/Audio/SuspensionSound.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Audio/SuspensionSound.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2211a8 CSuspensionSound::Update
void CSuspensionSound::Update(VEHICLE_SOUND_DATA data, VEHICLE_SOUND_DATA prevData) {
	// locals in the PS2 build (incl. inlined callees):
	// int side;
	// eWheelIndex wheel1;
	// eWheelIndex wheel2;
	// float diff;
	// float diff1;
	// float diff2;
	// MAreal x;
	// MAreal y;
	if (this->m_psSuspensionSpec == nullptr) return;
	this->m_position = data.v4Position;
	this->m_velocity = data.v4Velocity;
	for (int side = 0; side < 2; side++) {
		int wheel1 = (side != 0) ? 1 : 0;
		int wheel2 = (side != 0) ? 3 : 2;
		float diff1 = data.fSuspensionCompressions[wheel1] - prevData.fSuspensionCompressions[wheel1];
		float diff2 = data.fSuspensionCompressions[wheel2] - prevData.fSuspensionCompressions[wheel2];
		float diff = (diff2 < diff1) ? diff1 : diff2;  // max.s
		SSuspensionSpec *spec = this->m_psSuspensionSpec;
		if (spec->fThresholds[2] <= diff) {
			TriggerSuspension(side, 2);
		} else if (spec->fThresholds[1] <= diff) {
			TriggerSuspension(side, 1);
		} else if (spec->fThresholds[0] <= diff) {
			TriggerSuspension(side, 0);
		}
	}
}

// 0x221320 CSuspensionSound::Start
bool CSuspensionSound::Start(struct SVehicleSoundSpec *pVSpec, VEHICLE_SOUND_DATA data) {
	if (pVSpec == nullptr) return false;
	this->m_psSuspensionSpec = &pVSpec->ssSuspension;
	this->m_velocity = data.v4Velocity;
	this->m_position = data.v4Position;
	return true;
}

// 0x221380 CSuspensionSound::Stop
void CSuspensionSound::Stop() {
  ((COneTimeSound *)(this->m_cSuspension))->Stop();
  ((COneTimeSound *)(this->m_cSuspension + 1))->Stop();
  this->m_psSuspensionSpec = nullptr;
  return;
}

// 0x2213b8 CSuspensionSound::TriggerSuspension
void CSuspensionSound::TriggerSuspension(int side, int index) {
	SSuspensionSpec *spec = this->m_psSuspensionSpec;
	if (spec != nullptr && !(spec->iBank < 0) && !(spec->iSamples[index] < 0) && this->m_cSuspension[side].m_piChannel.m_pPointer == nullptr) {
		this->m_cSuspension[side].Trigger((int)spec->iBank, (int)spec->iSamples[index], 1.0f, (float)(int)spec->iVolume * 0.01f, this->m_position, this->m_velocity);
	}
}

