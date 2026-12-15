// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Hamster/02.28_d4/Hamster/AudioVideo/Common/PS2/RPCManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/AudioVideo/Common/PS2/RPCManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_sdk.h"

// 0x2a96a0 CRPCManager::GetClient
struct CRPCClient *CRPCManager::GetClient(uint32 requestID) {
	for (int i = 0; i < 4; i++) {
		CRPCClient *pClient = this->m_pClients[i];
		if (pClient == nullptr) {
			// new CRPCClient(requestID), constructor inlined
			pClient = (CRPCClient *)operator_new(sizeof(CRPCClient), (char *)"z:/Projects/Hamster/02.28_d4/Hamster/AudioVideo/Common/PS2/RPCManager.cpp", 0x32);
			pClient->m_lastRes = 0;
			pClient->m_bBlocked = false;
			pClient->m_pClientData = (sceSifClientData *)memalign_dbg(0x40, 0x28, (char *)"z:/Projects/Hamster/02.28_d4/Hamster/AudioVideo/Common/PS2/RPCClient.cpp", 0x1a);
			pClient->m_pSBuff = (uint8 *)memalign_dbg(0x40, 0x800, (char *)"z:/Projects/Hamster/02.28_d4/Hamster/AudioVideo/Common/PS2/RPCClient.cpp", 0x1b);
			pClient->m_requestID = requestID;
			do {
				sceSifBindRpc(pClient->m_pClientData, pClient->m_requestID, 0);
				// PS2: empty delay loop of 10000 iterations here (no side effects)
			} while (pClient->m_pClientData->serve == nullptr);
			this->m_pClients[i] = pClient;
			return pClient;
		}
		if (pClient->m_requestID == requestID) return pClient;
	}
	return nullptr;
}

