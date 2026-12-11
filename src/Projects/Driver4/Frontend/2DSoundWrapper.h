// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Frontend/2DSoundWrapper.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Frontend/2DSoundWrapper.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3ac670 C2DSoundWrapper::SoundCallback
void C2DSoundWrapper::SoundCallback(ESoundCallbackCause cause, int param) {
	// param is the C2DSoundWrapper registered with the channel (pointer passed as a 32-bit int)
	if (cause == CAUSE_ENDOFSAMPLE) {
		C2DSoundWrapper *wrapper = (C2DSoundWrapper *)(intptr_t)param;
		wrapper->m_piChannel.m_pPointer = nullptr;
	}
}

// 0x3ac680 C2DSoundWrapper::Stop
void C2DSoundWrapper::Stop() {
	CSoundChannel *channel = (this->m_piChannel).m_pPointer;
	if (channel != nullptr) {
		channel->Release();
		(this->m_piChannel).m_pPointer = nullptr;
	}
}

