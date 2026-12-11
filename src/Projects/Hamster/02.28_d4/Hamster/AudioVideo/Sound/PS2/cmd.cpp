// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Hamster/02.28_d4/Hamster/AudioVideo/Sound/PS2/cmd.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/AudioVideo/Sound/PS2/cmd.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <cstdarg>

// 0x2ad398 CCmdPacket::AddCommand
void CCmdPacket::AddCommand(int cmd, ...) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
	// int prmCnt;
	// int *pt;
	// bits 16..23 of cmd = command length in words (cmd itself + the extra int arguments)
	uint32 length = (cmd >> 16) & 0xff;
	int extra = (int)length - 1;
	if (this->m_bInitialised == false) {
		return;
	}
	if (!(this->m_sdb[this->m_index].bufferPos + extra + 1 < 0x200)) {
		this->Step(); // buffer full: flush it to the IOP
	}
	struct SSifDataBuffer &sdb = this->m_sdb[this->m_index];
	int32 *buffer = sdb.pBuffer; // PS2 writes through the uncached mirror (| 0x20000000)
	buffer[sdb.bufferPos] = cmd;
	sdb.bufferPos = sdb.bufferPos + 1;
	if (0 < extra) {
		va_list ap;
		va_start(ap, cmd);
		for (int i = 0; i < extra; i++) {
			struct SSifDataBuffer &cur = this->m_sdb[this->m_index];
			buffer[cur.bufferPos] = va_arg(ap, int);
			cur.bufferPos = cur.bufferPos + 1;
		}
		va_end(ap);
	}
	this->m_sdb[this->m_index].cmdCount = this->m_sdb[this->m_index].cmdCount + 1;
}

// 0x2ad4f8 CCmdPacket::Step
int8 *CCmdPacket::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// int32 *pt;
	// void *sendData;
	// void *recvData;
	if (this->m_bInitialised == false) {
		return nullptr;
	}
	// header: byte size of the packet, command count
	struct SSifDataBuffer &sdb = this->m_sdb[this->m_index];
	sdb.pBuffer[0] = sdb.bufferPos << 2;
	sdb.pBuffer[1] = this->m_sdb[this->m_index].cmdCount;
	CRPCClient *client = this->m_pRPCClient;
	int8 *status = this->m_pSoundStatus[this->m_index];
	int32 *sendData = this->m_sdb[this->m_index].pBuffer;
	client->WaitForCompletion();
	client->SendIt((ERPCMode)(eRPC_NOWBDC | eRPC_NOWAIT), 0x1000000, sendData, 0x800, status, 0xc0);
	// double buffering: switch to the other buffer
	this->m_index = 1 - this->m_index;
	this->m_sdb[this->m_index].bufferPos = 2;
	this->m_sdb[this->m_index].cmdCount = 0;
	return this->m_pSoundStatus[1 - this->m_index]; // PS2: | 0x20000000 (uncached mirror)
}

