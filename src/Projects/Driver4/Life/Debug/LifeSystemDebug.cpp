// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Life/Debug/LifeSystemDebug.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Debug/LifeSystemDebug.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_sdk.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

// inlined copy of a string literal (with its NUL) into m_buffer
#define LIFEDEBUG_SETBUF(buf, lit) memcpy((buf), lit, sizeof(lit))

// inlined tail of every log writer: write m_buffer, remember the end, then write the closing tag
static void lifedebug_write_tail(CLifeDebug *self) {
	char *buf = self->m_buffer;
	int fd = self->m_fileHandle;
	int len = (int)strlen(buf);
	sceWrite(fd, buf, len);
	self->m_cp = sceLseek(self->m_fileHandle, 0, 2);
	LIFEDEBUG_SETBUF(buf, "</LifeLogOutput>\n");
	fd = self->m_fileHandle;
	len = (int)strlen(buf);
	sceWrite(fd, buf, len);
}

static int lifedebug_frame() {
	SLifeTime stime = ((CLifeEnvironment *)_7hamster_g_aSingletons[0xaf])->GetLifeTime();
	return (int)((float)stime.ticks * 0.008333334f); // 0x3c088889
}

// 0x1cc400 CLifeDebug::AddNodeDebugMessage
void CLifeDebug::AddNodeDebugMessage(uint64 uid, char *message, ...) {
	if (this->m_abortAnyMoreAttempts) return;
	int frame = lifedebug_frame();
	if (this->m_fileHandle < 0) return;
	sceLseek(this->m_fileHandle, this->m_cp, 0);
	char formatted_message[256];
	va_list args;
	va_start(args, message);
	int n = vsnprintf(formatted_message, 0x100, message, args);
	va_end(args);
	if (n == -1) {
		formatted_message[0] = '\0';
		strncat(formatted_message, message, 0x100);
	}
	sprintf(this->m_buffer,
	        "<NodeEvent>\r\n\t<Frame>%d</Frame>\r\n\t<UID>0x%08x%08x</UID>\r\n\t<Event>Debug</Event>\r\n\t<Detail>%s</Detail>\r\n</NodeEvent>\r\n",
	        frame, (int)uid, (int)((int64_t)uid >> 32), formatted_message);
	lifedebug_write_tail(this);
}

// 0x1cc5f8 CLifeDebug::CreateLogIfNecessary
void CLifeDebug::CreateLogIfNecessary(char *filename) {
	if (this->m_fileHandle >= 0) return;
	char file[256];
	snprintf(file, 0xfe, "host0:LifeSystemLogs\\%s.xml", filename);
	sceRemove(file);
	int fd = sceOpen(file, 0x202);
	this->m_fileHandle = fd;
	if (fd < 0) {
		this->m_abortAnyMoreAttempts = true;
		return;
	}
	char *buf = this->m_buffer;
	LIFEDEBUG_SETBUF(buf, "<?xml version=\"1.0\"?>\n");
	fd = this->m_fileHandle;
	sceWrite(fd, buf, (int)strlen(buf));
	LIFEDEBUG_SETBUF(buf, "<?xml-stylesheet type=\"text/xsl\" href=\"LifeLog.xsl\" ?>\n\n");
	fd = this->m_fileHandle;
	sceWrite(fd, buf, (int)strlen(buf));
	LIFEDEBUG_SETBUF(buf, "<LifeLogOutput>\n");
	fd = this->m_fileHandle;
	sceWrite(fd, buf, (int)strlen(buf));
	this->m_cp = sceLseek(this->m_fileHandle, 0, 2);
	LIFEDEBUG_SETBUF(buf, "</LifeLogOutput>\n");
	fd = this->m_fileHandle;
	sceWrite(fd, buf, (int)strlen(buf));
	this->m_abortAnyMoreAttempts = false;
}

// 0x1cc820 CLifeDebug::WriteSummaryEvent
void CLifeDebug::WriteSummaryEvent(struct SLifeEventFingerprint &fingerprint) {
	if (this->m_abortAnyMoreAttempts) return;
	if (this->m_fileHandle < 0) return;
	sceLseek(this->m_fileHandle, this->m_cp, 0);
	char szStructureFingerprint[33];
	char szNodePropFingerprint[33];
	char szActorPropFingerprint[33];
	char szThisByte[3];
	szStructureFingerprint[0] = '\0';
	szNodePropFingerprint[0] = '\0';
	szActorPropFingerprint[0] = '\0';
	for (int i = 0; i < 16; i++) {
		sprintf(szThisByte, "%02X", fingerprint.m_pStructureKey[i]);
		strcat(szStructureFingerprint, szThisByte);
		sprintf(szThisByte, "%02X", fingerprint.m_pNodePropertiesKey[i]);
		strcat(szNodePropFingerprint, szThisByte);
		sprintf(szThisByte, "%02X", fingerprint.m_pActorPropertiesKey[i]);
		strcat(szActorPropFingerprint, szThisByte);
	}
	sprintf(this->m_buffer,
	        "<Summary>\r\n\t<MissionID>%d</MissionID>\r\n\t<StructureFingerprint>0x%s</StructureFingerprint>\r\n\t<NodePropertiesFingerprint>0x%s</NodePropertiesFingerprint>\r\n\t<ActorPropertiesFingerprint>0x%s</ActorPropertiesFingerprint>\r\n</Summary>\r\n",
	        (int)fingerprint.m_eventID, szStructureFingerprint, szNodePropFingerprint, szActorPropFingerprint);
	lifedebug_write_tail(this);
}

// 0x1cca18 CLifeDebug::CLifeDebug
CLifeDebug::CLifeDebug() {
  this->m_abortAnyMoreAttempts = true;
  this->m_fileHandle = -1;
  this->m_hLogFile = -1;
  this->m_cp = 0;
}


// 0x1cca38 CLifeDebug::~CLifeDebug
CLifeDebug::~CLifeDebug() {
	if (this->m_fileHandle >= 0) {
		sceClose(this->m_fileHandle);
	}
	// __in_chrg & 1 -> __builtin_delete: done by C++ delete
}

// 0x1cca88 CLifeDebug::Initialise
void CLifeDebug::Initialise(int mission_id, struct SLifeEventFingerprint &fingerprint) {
	// locals in the PS2 build (incl. inlined callees):
	// char filename[128];
	auto *fingerprint__p = &fingerprint;
  char filename [128];
  
  sprintf(filename,(char *)"%03d",mission_id);
  this->CreateLogIfNecessary(filename);
  this->WriteSummaryEvent(*(fingerprint__p));
  return;
}

// 0x1ccae0 CLifeDebug::Release
void CLifeDebug::Release() {
	if (this->m_fileHandle >= 0) {
		sceClose(this->m_fileHandle);
	}
	this->m_fileHandle = -1;
	this->m_abortAnyMoreAttempts = true;
	this->m_hLogFile = -1;
	this->m_cp = 0;
}

// 0x1ccb30 CLifeDebug::AddNodeLogMessage
void CLifeDebug::AddNodeLogMessage(uint64 uid, char *detail, char *event) {
	if (this->m_abortAnyMoreAttempts) return;
	int frame = lifedebug_frame();
	if (this->m_fileHandle < 0) return;
	sceLseek(this->m_fileHandle, this->m_cp, 0);
	sprintf(this->m_buffer,
	        "<NodeEvent>\r\n\t<Frame>%d</Frame>\r\n\t<UID>0x%08x%08x</UID>\r\n\t<Event>%s</Event>\r\n\t<Detail>%s</Detail>\r\n</NodeEvent>\r\n",
	        frame, (int)uid, (int)((int64_t)uid >> 32), event, detail);
	lifedebug_write_tail(this);
}

// 0x1cccb8 CLifeDebug::AddActorLogMessage
void CLifeDebug::AddActorLogMessage(uint64 uid, char *detail, char *event) {
	if (this->m_abortAnyMoreAttempts) return;
	int frame = lifedebug_frame();
	if (this->m_fileHandle < 0) return;
	sceLseek(this->m_fileHandle, this->m_cp, 0);
	sprintf(this->m_buffer,
	        "<ActorEvent>\r\n\t<Frame>%d</Frame>\r\n\t<UID>0x%08x%08x</UID>\r\n\t<Event>%s</Event>\r\n\t<Detail>%s</Detail>\r\n</ActorEvent>\r\n",
	        frame, (int)uid, (int)((int64_t)uid >> 32), event, detail);
	lifedebug_write_tail(this);
}

// 0x1cce40 CLifeDebug::AddCounterLogMessage
void CLifeDebug::AddCounterLogMessage(char *name, char *event, int value) {
	if (this->m_abortAnyMoreAttempts) return;
	int frame = lifedebug_frame();
	if (this->m_fileHandle < 0) return;
	sceLseek(this->m_fileHandle, this->m_cp, 0);
	sprintf(this->m_buffer,
	        "<CounterEvent>\r\n\t<Frame>%d</Frame>\r\n\t<Name>%s</Name>\r\n\t<Event>%s</Event>\r\n\t<Value>%d</Value>\r\n</CounterEvent>\r\n",
	        frame, name, event, value);
	lifedebug_write_tail(this);
}
