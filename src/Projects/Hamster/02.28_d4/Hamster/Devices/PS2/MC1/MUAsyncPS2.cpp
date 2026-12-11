// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Hamster/02.28_d4/Hamster/Devices/PS2/MC1/MUAsyncPS2.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Devices/PS2/MC1/MUAsyncPS2.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_sdk.h"
#include <string.h>

// 0x2b2ef0 CMUAsynchronous::Update
int CMUAsynchronous::Update() {
	int cmd = 0;
	int res;
	ECmd command = this->m_cmd.command;
	if (command == MU_CMD_None) return -1;
	if (command == MU_CMD_Wait) {
		res = 0;
	} else {
		res = sceMcSync(1, &cmd, &this->m_lastRes);
		if (res != 1) return res;
	}
	// state machine of the queued command (res is 1 here unless the command was MU_CMD_Wait)
	switch (this->m_cmd.command) {
	case MU_CMD_None:
		this->m_lastRes = 0;
		break;
	case MU_CMD_CreateDir:
		if (this->m_lastRes != 0 && this->m_lastRes != -4) {
			this->m_cmd.command = MU_CMD_Wait;
			break;
		}
		this->m_cmd.command = MU_CMD_SetFileInfo;
		while (sceMcSetFileInfo(this->m_port, this->m_slot, this->m_pSys->m_path, &this->m_pSys->m_attr, 4) != 0) {
		}
		res = 0;
		break;
	case MU_CMD_SetFileInfo:
		if (this->m_lastRes != 0) {
			this->m_cmd.command = MU_CMD_Wait;
			break;
		}
		this->m_cmd.command = MU_CMD_OpenWrite;
		while (sceMcOpen(this->m_port, this->m_slot, this->m_cmd.szFilename, 0x202) != 0) {
		}
		res = 0;
		break;
	case MU_CMD_OpenRead:
		if (this->m_lastRes < 0) {
			this->m_cmd.command = MU_CMD_Wait;
			break;
		}
		this->m_cmd.handle = this->m_lastRes;
		this->m_cmd.command = MU_CMD_Read;
		this->m_bReadWriteSuccess = false;
		while (sceMcRead(this->m_cmd.handle, this->m_cmd.address, this->m_cmd.length) != 0) {
		}
		res = 0;
		break;
	case MU_CMD_OpenWrite:
		if (this->m_lastRes < 0) {
			this->m_cmd.command = MU_CMD_Wait;
			break;
		}
		this->m_cmd.handle = this->m_lastRes;
		this->m_cmd.command = MU_CMD_Write;
		this->m_bReadWriteSuccess = false;
		while (sceMcWrite(this->m_cmd.handle, this->m_cmd.address, this->m_cmd.length) != 0) {
		}
		res = 0;
		break;
	case MU_CMD_Read:
	case MU_CMD_Write:
		if (this->m_lastRes < 0) {
			this->m_cmd.command = MU_CMD_Wait;
			break;
		}
		this->m_bReadWriteSuccess = (this->m_lastRes == this->m_cmd.length);
		this->m_cmd.address = nullptr;
		this->m_cmd.command = MU_CMD_Close;
		this->m_cmd.length = 0;
		while (sceMcClose(this->m_cmd.handle) != 0) {
		}
		return 0;
	case MU_CMD_Close:
		this->m_lastRes = this->m_bReadWriteSuccess ? 0 : -3;
		this->m_cmd.handle = -1;
		this->m_cmd.command = MU_CMD_Wait;
		break;
	case MU_CMD_Rename:
	case MU_CMD_Delete:
	case MU_CMD_Format:
		this->m_cmd.command = MU_CMD_Wait;
		break;
	default:
		break;
	}
	return res;
}

// 0x2b46c8 CMUAsynchronous::ReadFile
int CMUAsynchronous::ReadFile(char *szFilename, void *pData, uint32 length) {
	if (this->m_cmd.command == MU_CMD_None) {
		for (int tries = 0; tries < 0xb; ) {
			int res = sceMcOpen(this->m_port, this->m_slot, szFilename, 1);
			tries = tries + 1;
			if (res == 0) {
				this->m_cmd.length = (int)length;
				this->m_cmd.command = MU_CMD_OpenRead;
				this->m_cmd.address = pData;
				return 0;
			}
		}
	}
	return -5;
}

// 0x2b4768 CMUAsynchronous::WriteFile
int CMUAsynchronous::WriteFile(char *szFilename, void *pData, uint32 length) {
	if (this->m_cmd.command == MU_CMD_None) {
		for (int tries = 0; tries < 0xb; ) {
			int res = sceMcMkdir(this->m_port, this->m_slot, this->m_pSys->m_path);
			tries = tries + 1;
			if (res == 0) {
				this->m_cmd.address = pData;
				this->m_cmd.length = (int)length;
				this->m_cmd.command = MU_CMD_CreateDir;
				strcpy(this->m_cmd.szFilename, szFilename);
				return 0;
			}
		}
	}
	return -5;
}

// 0x2b4810 CMUAsynchronous::RenameFile
int CMUAsynchronous::RenameFile(char *szOldName, char *szNewName) {
	if (this->m_cmd.command == MU_CMD_None) {
		for (int tries = 0; tries < 0xb; ) {
			int res = sceMcRename(this->m_port, this->m_slot, szOldName, szNewName);
			tries = tries + 1;
			if (res == 0) {
				this->m_cmd.command = MU_CMD_Rename;
				return 0;
			}
		}
	}
	return -5;
}

// 0x2b4898 CMUAsynchronous::DeleteFile
int CMUAsynchronous::DeleteFile(char *szFilename) {
	if (this->m_cmd.command == MU_CMD_None) {
		for (int tries = 0; tries < 0xb; ) {
			int res = sceMcDelete(this->m_port, this->m_slot, szFilename);
			tries = tries + 1;
			if (res == 0) {
				this->m_cmd.command = MU_CMD_Delete;
				return 0;
			}
		}
	}
	return -5;
}

// 0x2b4910 CMUAsynchronous::Format
int CMUAsynchronous::Format() {
	if (this->m_cmd.command == MU_CMD_None) {
		for (int tries = 0; tries < 0xb; ) {
			int res = sceMcFormat(this->m_port, this->m_slot);
			tries = tries + 1;
			if (res == 0) {
				this->m_cmd.command = MU_CMD_Format;
				return 0;
			}
		}
	}
	return -5;
}

// 0x2b4978 CMUAsynchronous::GetResult
int CMUAsynchronous::GetResult() {
  if ((this->m_cmd).command == MU_CMD_Wait) {
    (this->m_cmd).command = MU_CMD_None;
  }
  return this->m_lastRes;
}

