// STATUS: PORTED untested: 0x2af688(PS2 crashed on every input) | untested asm-reviewed line by line 2026-12-12
// bucket: platform   PS2 file: Projects/Hamster/02.28_d4/Hamster/AudioVideo/Common/PS2/RPCClient.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/AudioVideo/Common/PS2/RPCClient.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_sdk.h"

// 0x2af3c0 CRPCClient::CRPCClient
CRPCClient::CRPCClient(uint32 requestID) {
	this->m_lastRes = 0;
	this->m_bBlocked = false;
	this->m_pClientData = (sceSifClientData *)memalign_dbg(0x40, 0x28, (char *)"z:/Projects/Hamster/02.28_d4/Hamster/AudioVideo/Common/PS2/RPCClient.cpp", 0x1a);
	this->m_pSBuff = (uint8 *)memalign_dbg(0x40, 0x800, (char *)"z:/Projects/Hamster/02.28_d4/Hamster/AudioVideo/Common/PS2/RPCClient.cpp", 0x1b);
	this->m_requestID = requestID;
	do {
		sceSifBindRpc(this->m_pClientData, this->m_requestID, 0);
		// PS2: empty delay loop of 10000 iterations here (no side effects)
	} while (this->m_pClientData->serve == nullptr);
}

// 0x2af4a0 CRPCClient::Send
int CRPCClient::Send(ERPCMode mode, uint32 command, void *sendData, uint32 sendSize, void *recvData, uint32 recvSize) {
  int sendIt;
  
  this->WaitForCompletion();
  sendIt = this->SendIt(mode, command, sendData, sendSize, recvData, recvSize);
  return sendIt;
}

// 0x2af530 CRPCClient::SendIt
int CRPCClient::SendIt(ERPCMode mode, uint32 command, void *sendData, uint32 sendSize, void *recvData, uint32 recvSize) {
	uint32 flags = (uint32)mode & 1; // eRPC_NOWAIT -> SIF_RPCM_NOWAIT
	if (((uint32)mode & 0x80) != 0) flags = flags | 2; // eRPC_NOWBDC -> SIF_RPCM_NOWBDC
	uint32 ssize = 0;
	if (sendData != nullptr) ssize = sendSize;
	if (recvData == nullptr) recvData = this->m_pSBuff;
	this->m_bBlocked = true;
	if (recvSize == 0) recvSize = 0x10;
	while (sceSifCallRpc(this->m_pClientData, command, flags, sendData, (int)ssize, recvData, (int)recvSize, CRPCClient::rpc_end_func, (void *)this) < 0) {
	}
	if (mode != eRPC_WAIT) return 1;
	return this->m_lastRes;
}

// 0x2af638 CRPCClient::WaitForCompletion
void CRPCClient::WaitForCompletion() {
	while (sceSifCheckStatRpc(this->m_pClientData) != 0) {
	}
}

// 0x2af688 CRPCClient::rpc_end_func
void CRPCClient::rpc_end_func(void *p) {
	// RPC completion callback: p is the client
	CRPCClient *client = (CRPCClient *)p;
	client->m_bBlocked = false;
	client->m_lastRes = *(int *)client->m_pSBuff; // the IOP's result word at the start of the send buffer
}

