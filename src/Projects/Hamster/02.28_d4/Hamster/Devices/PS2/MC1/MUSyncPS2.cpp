// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Hamster/02.28_d4/Hamster/Devices/PS2/MC1/MUSyncPS2.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Devices/PS2/MC1/MUSyncPS2.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_sdk.h"

// 0x2b3120 CMUSynchronous::WriteFile
int CMUSynchronous::WriteFile(char *szFilename, void *pData, uint32 length) {
	int cmd = 0;
	int wrote = 0;
	int tries = 0;
	while (sceMcMkdir(this->m_port, this->m_slot, this->m_pSys->m_path) != 0) {
		tries = tries + 1;
		if (!(tries < 0xb)) return -5;
	}
	sceMcSync(0, &cmd, &this->m_lastRes);
	if (this->m_lastRes == 0 || this->m_lastRes == -4) { // created, or already exists
		while (sceMcSetFileInfo(this->m_port, this->m_slot, this->m_pSys->m_path, &this->m_pSys->m_attr, 4) != 0) {
		}
		sceMcSync(0, &cmd, &this->m_lastRes);
		if (this->m_lastRes == 0) {
			while (sceMcOpen(this->m_port, this->m_slot, szFilename, 0x202) != 0) {
			}
			sceMcSync(0, &cmd, &this->m_lastRes);
			int fd = this->m_lastRes;
			if (-1 < fd) {
				while (sceMcWrite(fd, pData, length) != 0) {
				}
				sceMcSync(0, &cmd, &wrote);
				while (sceMcClose(fd) != 0) {
				}
				sceMcSync(0, &cmd, &this->m_lastRes);
				if (this->m_lastRes == 0) {
					this->m_lastRes = wrote;
				}
			}
		}
	}
	this->m_status = 1;
	return this->m_lastRes;
}

// 0x2b4990 CMUSynchronous::ReadFile
int CMUSynchronous::ReadFile(char *szFilename, void *pData, uint32 length) {
	int cmd = 0;
	int read = 0;
	int tries = 0;
	for (;;) {
		int res = sceMcOpen(this->m_port, this->m_slot, szFilename, 1);
		tries = tries + 1;
		if (res == 0) break;
		if (10 < tries) return -5;
	}
	sceMcSync(0, &cmd, &this->m_lastRes);
	int fd = this->m_lastRes;
	if (-1 < fd) {
		while (sceMcRead(fd, pData, length) != 0) {
		}
		sceMcSync(0, &cmd, &read);
		while (sceMcClose(fd) != 0) {
		}
		sceMcSync(0, &cmd, &this->m_lastRes);
		if (this->m_lastRes == 0) {
			this->m_lastRes = read;
		}
	}
	this->m_status = 1;
	return this->m_lastRes;
}

// 0x2b4ab0 CMUSynchronous::RenameFile
int CMUSynchronous::RenameFile(char *szOldName, char *szNewName) {
	int cmd = 0;
	int tries = 0;
	for (;;) {
		int res = sceMcRename(this->m_port, this->m_slot, szOldName, szNewName);
		tries = tries + 1;
		if (res == 0) break;
		if (10 < tries) return -5;
	}
	sceMcSync(0, &cmd, &this->m_lastRes);
	this->m_status = 1;
	return this->m_lastRes;
}

// 0x2b4b48 CMUSynchronous::DeleteFile
int CMUSynchronous::DeleteFile(char *szFilename) {
	int cmd = 0;
	int tries = 0;
	for (;;) {
		int res = sceMcDelete(this->m_port, this->m_slot, szFilename);
		tries = tries + 1;
		if (res == 0) break;
		if (10 < tries) return -5;
	}
	sceMcSync(0, &cmd, &this->m_lastRes);
	this->m_status = 1;
	return this->m_lastRes;
}

// 0x2b4bd0 CMUSynchronous::Format
int CMUSynchronous::Format() {
	int cmd = 0;
	int tries = 0;
	for (;;) {
		int res = sceMcFormat(this->m_port, this->m_slot);
		tries = tries + 1;
		if (res == 0) break;
		if (10 < tries) return -5;
	}
	sceMcSync(0, &cmd, &this->m_lastRes);
	this->m_status = 1;
	return this->m_lastRes;
}

// 0x2b4c48 CMUSynchronous::Update
int CMUSynchronous::Update() {
  if (this->m_status == 1) {
    this->m_status = -1;
    return 1;
  }
  return -1;
}

