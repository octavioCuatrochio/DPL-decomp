// STATUS: PORTED untested: 0x2b0cd8(PS2 crashes on every input: CreateObject mock) 0x2b36e0(PS2 spins in the sceSifRebootIop retry loop: SDK returns 0) -- note: dpl.h IMemoryUnitProtectionPS2::SetDirectory should be (char *szProductCode, char *szDirectory) at PS2 vtable[32]; called through CMemoryUnitPS2 | asm-reviewed line by line 2026-12-12: 0x2b36e0 0x2b0cd8
// bucket: platform   PS2 file: Projects/Hamster/02.28_d4/Hamster/Devices/PS2/MCProtection.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Devices/PS2/MCProtection.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_sdk.h"
#include "ps2_data.h"
#include "ps2_libc.h"
#include <new>
#include <string.h>

static uint32 bcd(unsigned char v) {
	return (uint32)(v >> 4) * 10 + (v & 0xf);
}

// inlined: seconds since year 0 of a BCD clock (approximate: 365-day years, no leap days).
// The original sums months[1..month-1] (not months[0..month-2]); kept.
static uint32 clockSeconds(struct sceCdCLOCK &c, uint32 extraDays) {
	static const unsigned char months[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31}; // 0x44a680
	uint32 month = bcd(c.month);
	uint32 days = bcd(c.day) + extraDays;
	for (uint32 i = 1; i < month; i++) {
		// PS2 reads past the 12-entry stack array for month > 12 (invalid BCD date): stack garbage, not reproduced
		days += i < 12 ? months[i] : 0;
	}
	return bcd(c.minute) * 0x3c + bcd(c.second) + bcd(c.hour) * 0xe10 + days * 0x15180 + bcd(c.year) * 0x1e13380;
}

// 0x2b0cd8 MemCardProtection
// Copy protection: the memory card file "PADDING" (0x6ec38 bytes) holds a table of machines (IOP machine ID,
// first-use and last-use clock) and an encrypted IOP module; the check passes on a known machine within the
// allowed number of days, or adds this machine while there are free slots. Raw offsets below are into that
// PS2 data blob (byte layout of the file), not structure fields.
bool MemCardProtection() {
	bool success = false;
	CGamepad *pGamepad = (CGamepad *)hamster__CreateObject(ESingletonType_Gamepad);
	_7hamster_g_aSingletons[0x20] = pGamepad;
	IMemoryUnitProtectionPS2 *pMemory = (IMemoryUnitProtectionPS2 *)(IMemoryUnit *)hamster__CreateObject(ESingletonType_MemoryUnit);
	_7hamster_g_aSingletons[0x21] = (IMemoryUnit *)pMemory;
	struct sceCdCLOCK clock;
	memset(&clock, 0, sizeof(clock));
	sceCdReadClock(&clock);
	// CGamepad::Initialise inlined
	if (pGamepad->bInitialised == false) {
		sceDbcInit();
		scePad2Init(0);
		for (int i = 0; i < 2; i++) {
			void *mem = operator_new(sizeof(CPS2Controller), (char *)"z:/Projects/Hamster/02.28_d4/Hamster/Devices/PS2/CDevicePS2.cpp", 0x2d);
			pGamepad->pPads[i] = new (mem) CPS2Controller((uint8)i, 0);
		}
		pGamepad->bInitialised = true;
	}
	pMemory->Initialise(EMemoryUnitMode_MCProtectionSystem);
	// PS2 vtable[32]: SetDirectory(szProductCode, szDirectory), declared by CMemoryUnitPS2 in dpl.h
	static_cast<CMemoryUnitPS2 *>(pMemory)->SetDirectory((char *)"BESCES-99999", (char *)"PADDING");
	int tries = 0;
	for (;;) {
		// CGamepad::Update inlined
		if (pGamepad->bInitialised) {
			MemCardProtection__padDelay = (MemCardProtection__padDelay + 1) & 3;
			for (uint8 i = 0; i < 2; i++) {
				pGamepad->pPads[i]->Update(MemCardProtection__padDelay, pGamepad->padState[i]);
			}
		}
		pMemory->Update();
		if (pMemory->IsPresent() && pMemory->IsFormatted()) {
			while (pMemory->IsBusy()) pMemory->Update();
			break;
		}
		if (tries == 10000) return false; // PS2 returns without releasing the singletons
		tries = tries + 1;
		// PS2: empty delay loop of 10000 iterations
	}
	pMemory->ClearChanged();
	while (pMemory->IsBusy()) pMemory->Update();
	if (pMemory->GetBlocksFree() != 0 || pMemory->GetFreeEntries() != 0x5b) {
		void_hamster__DeleteSingletonObjectVar_IMemoryUnit_(ESingletonType_MemoryUnit);
		void_hamster__DeleteSingletonObjectVar_CGamepad_(ESingletonType_Gamepad);
		return false;
	}
	uint8 *buffer = (uint8 *)memalign_dbg(0x40, 0x6ec38, (char *)"z:/Projects/Hamster/02.28_d4/Hamster/Devices/PS2/MCProtection.cpp", 0x98);
	if (buffer == nullptr) {
		void_hamster__DeleteSingletonObjectVar_IMemoryUnit_(ESingletonType_MemoryUnit);
		void_hamster__DeleteSingletonObjectVar_CGamepad_(ESingletonType_Gamepad);
		return false;
	}
	if (pMemory->ReadFile((char *)"PADDING", buffer, 0x6ec38)) {
		while (!pMemory->HasIOCompleted()) pMemory->Update();
		uint32 magic, crc;
		memcpy(&magic, buffer, 4);
		memcpy(&crc, buffer + 0x6ec34, 4);
		uint8 nMachines = buffer[0x5dfcb];
		uint8 maxMachines = buffer[0x5dfcd];
		if (pMemory->GetResult() && magic == 0x6789931a &&
		    GetCRC((char *)buffer, 0x6ec38, (char *)(buffer + 0x6ec34), 4) == crc &&
		    nMachines < 5 && maxMachines < 5 && !(maxMachines < nMachines) && buffer[0x5dfc8] < 0x3d) {
			success = true;
			bool found = false;
			// machine table: 0x18-byte entries at 0x5dfd0 {first-use clock, machine ID, last-use clock}
			for (int i = 0; i < (int)buffer[0x5dfcb]; i++) {
				uint8 *entry = buffer + 0x5dfd0 + i * 0x18;
				uint64 id;
				memcpy(&id, entry + 8, 8);
				if (machineID[0] == id) {
					found = true;
					struct sceCdCLOCK first, last;
					memcpy(&first, entry, 8);
					if (!(-1 < TimeCompare(clock, first))) success = false;
					memcpy(&last, entry + 0x10, 8);
					if (!(-1 < TimeCompare(clock, last))) success = false;
					memcpy(&first, entry, 8);
					int expired = TimeCompare(clock, first, (uint32)buffer[0x5dfc8]);
					memcpy(entry + 0x10, &clock, 8);
					if (!(expired < 1)) success = false;
					break;
				}
			}
			if (success && !found) {
				uint8 n = buffer[0x5dfcb];
				if (!(n < buffer[0x5dfcd])) success = false;
				if (success) {
					buffer[0x5dfcb] = (uint8)(n + 1);
					uint8 *entry = buffer + 0x5dfd0 + (int)n * 0x18;
					memcpy(entry + 8, &machineID[0], 8);
					memcpy(entry + 0x10, &clock, 8);
					memcpy(entry, entry + 0x10, 8);
				}
			}
			if (success) {
				// re-randomise the padding around the payload, then write the file back
				ps2_srand((unsigned int)clock.second + (unsigned int)clock.minute + (unsigned int)clock.hour);
				for (uint32 i = 0; i < 0x27800; i++) buffer[4 + i] = (uint8)ps2_rand();
				for (uint32 i = 0; i < 0x167bc; i++) buffer[0x27808 + i] = (uint8)ps2_rand();
				for (uint32 i = 0; i < 0x8004; i++) buffer[0x5e030 + i] = (uint8)ps2_rand();
				crc = GetCRC((char *)buffer, 0x6ec38, (char *)(buffer + 0x6ec34), 4);
				memcpy(buffer + 0x6ec34, &crc, 4);
				success = pMemory->WriteFile((char *)"PADDING", buffer, 0x6ec38);
				if (success) {
					int32 moduleOffset, moduleSize;
					memcpy(&moduleOffset, buffer + 0x27804, 4);
					memcpy(&moduleSize, buffer + 0x3dfc4, 4);
					LoadModuleBuffer(buffer + moduleOffset, moduleSize);
					// PS2: empty delay loop of 10000 iterations
				}
			}
		}
	}
	if (!success) {
		pMemory->Format();
	}
	free_dbg(buffer);
	void_hamster__DeleteSingletonObjectVar_IMemoryUnit_(ESingletonType_MemoryUnit);
	void_hamster__DeleteSingletonObjectVar_CGamepad_(ESingletonType_Gamepad);
	return success;
}

// 0x2b1458 TimeCompare
int TimeCompare(struct sceCdCLOCK current, struct sceCdCLOCK time) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned char months[12];
	// uint32 year1;
	// uint32 month1;
	// uint32 days1;
	// uint32 hour1;
	// uint32 minute1;
	// uint32 second1;
	// uint32 year2;
	// uint32 month2;
	// uint32 days2;
	// uint32 hour2;
	// uint32 minute2;
	// uint32 second2;
	// uint32 time1;
	// uint32 time2;
	// uint32 i;
	uint32 time1 = clockSeconds(current, 0);
	uint32 time2 = clockSeconds(time, 0);
	return time1 < time2 ? -1 : 1;
}

// 0x2b16b0 TimeCompare
int TimeCompare(struct sceCdCLOCK current, struct sceCdCLOCK time, uint32 days) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned char months[12];
	// uint32 year1;
	// uint32 month1;
	// uint32 days1;
	// uint32 hour1;
	// uint32 minute1;
	// uint32 second1;
	// uint32 year2;
	// uint32 month2;
	// uint32 days2;
	// uint32 hour2;
	// uint32 minute2;
	// uint32 second2;
	// uint32 time1;
	// uint32 time2;
	// uint32 i;
	uint32 time1 = clockSeconds(current, 0);
	uint32 time2 = clockSeconds(time, days);
	return time2 < time1 ? 1 : -1;
}

// 0x2b36e0 GetMachineID
void GetMachineID(char *szIopImageName) {
	void *mem = operator_new(sizeof(CRPCClient), (char *)"z:/Projects/Hamster/02.28_d4/Hamster/Devices/PS2/MCProtection.cpp", 0x55);
	CRPCClient *pClient = new (mem) CRPCClient(0x27f81031);
	machineID[0] = 0;
	FlushCache(0);
	pClient->Send(eRPC_WAIT, 0x7e000000, nullptr, 0, machineID, 0x10);
	if (pClient != nullptr) {
		__builtin_delete(pClient);
	}
	// reboot the IOP with the game's image
	while (sceSifRebootIop(szIopImageName) == 0) {
	}
	while (sceSifSyncIop() == 0) {
	}
	sceSifInitRpc(0);
	sceSifInitIopHeap();
	sceCdInit(0);
	sceCdMmode(2);
	sceFsReset();
}

// 0x2b37d8 LoadModuleBuffer
bool LoadModuleBuffer(void *buffer, int length) {
	void *ioppt = sceSifAllocIopHeap(length);
	if (ioppt == nullptr) return false;
	struct sceSifDmaData sd;
	sd.data = dpl_word32(buffer);
	sd.addr = dpl_word32(ioppt);
	sd.size = (unsigned int)length;
	sd.mode = 0;
	while (sceSifSetDma(&sd, 1) == 0) {
	}
	sceSifLoadModuleBuffer(ioppt, 0, 0);
	sceSifFreeIopHeap(ioppt);
	return true;
}

// 0x2b3870 GetCRC
uint32 GetCRC(char *buffer, int size, char *skipme, int skipsize) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 crcval;
	// additive checksum, skipping [skipme, skipme + skipsize).
	// Inside the skipped range the PS2 does not advance the pointer: the remaining count just runs down.
	uint32 crcval = 0x1c880d5f;
	for (int count = size - 1; size != 0 && count != -1; count--) {
		if (buffer < skipme || !(buffer < skipme + skipsize)) {
			crcval = crcval - 1 + (int)(signed char)*buffer;
			buffer++;
		}
	}
	return crcval;
}

