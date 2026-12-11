// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_D4/Hamster/Debug/CUserCommandProxy.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/Debug/CUserCommandProxy.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>

// 0x2bc158 CUserCommandProxy::UnregisterCommand
void CUserCommandProxy::UnregisterCommand(struct CAutoPtr_IUserCommand_int_ piCommand) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
	// struct IUserCommand **from;
	// size_t size;
	// std::find over the registered commands, then shift the tail down one slot.
	auto &v = this->m_contTargets;
	uint32 size = v.m_size;
	uint32 index = 0;
	while (index != size && v.m_array[index] != piCommand.m_pPointer) {
		index++;
	}
	if (index != v.m_size) {
		int32_t remaining = (int32_t)(v.m_size - index) - 2;
		uint32 dst = index;
		while (remaining != -1) {
			v.m_array[dst] = v.m_array[dst + 1];
			dst++;
			remaining--;
		}
	}
	v.m_size = v.m_size - 1;}

// 0x2bc218 CUserCommandProxy::IssueCommand
void CUserCommandProxy::IssueCommand(char *szCommand, struct CAutoPtr_IUserCommand_int_ unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// struct quick_fixed_string_255_ strParameters;
	// size_t nFirstWhitespace;
	// struct quick_fixed_string_255_ strCommand;
	// size_t result;
	// size_t size;
	// struct quick_fixed_string_255_ result;
	// size_t index;
	// size_t extra;
	// buf[0] stands for the byte just below strParameters on the PS2 stack (read when no whitespace is found).
	char buf[257];
	buf[0] = 0;
	char *params = buf + 1;
	char command[256];
	char result[256];
	strcpy(params, szCommand);
	uint64_t split = strcspn(params, " \t");
	uint64_t len = strlen(params);
	uint64_t nFirstWhitespace = 0xffffffffffffffffull;
	if (split != len) {
		nFirstWhitespace = split;
	}
	result[0] = '\0';
	uint64_t n = nFirstWhitespace;
	if (strlen(params) < nFirstWhitespace) {
		n = strlen(params);
	}
	memcpy(result, params, n);
	result[n] = '\0';
	strcpy(command, result);
	uint32 skip = (uint32)strspn(params + (int32_t)(uint32)nFirstWhitespace, " \t");
	uint32 pos = (uint32)nFirstWhitespace + skip;
	uint32 plen = (uint32)strlen(params);
	uint32 limit = 0xffffffffu;
	if (pos != plen) {
		limit = pos;
	}
	uint32 total = (uint32)strlen(params);
	uint32 start = total;
	if (!(total < limit)) {
		start = limit;
	}
	uint32 rest = total - start;
	memmove(params, params + start, rest);
	params[rest] = '\0';
	// transform(..., RI_tolower): newlib _ctype_ upper-case flag = A-Z
	for (char *c = command; c != command + strlen(command); c++) {
		if (*c >= 'A' && *c <= 'Z') {
			*c = (char)(*c + 0x20);
		}
	}
	// &IUserCommand::ProcessCommand as the GCC 2 member-pointer constant at 0x44ab88: {delta 0, index 3
	// (virtual), delta2 0}
	dpl_anon_1 f;
	memset(&f, 0, sizeof(f));
	f.__delta = 0;
	f.__index = 3;
	f.__pfn_or_delta2.__delta2 = 0;
	arg_1_ a1;
	boost___bi__bind_t_void__boost___mfi__mf2_void__IUserCommand__char____char_____boost___bi__list_av_3_boost__arg_1___char____char_____type__boost__bind_void__IUserCommand__char____char____boost__arg_1___char____char___(f, a1, command, params);
	uint32 count = this->m_contTargets.m_size;
	for (uint32 i = 0; i < count; i++) {
		this->m_contTargets.m_array[i]->ProcessCommand(command, params);
	}}

// 0x2bd658 CUserCommandProxy::Initialise
void CUserCommandProxy::Initialise() {
                    /* end of inlined section */
  return;
}

// 0x2bd660 CUserCommandProxy::RegisterCommand
void CUserCommandProxy::RegisterCommand(struct CAutoPtr_IUserCommand_int_ piCommand) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
	this->m_contTargets.m_array[this->m_contTargets.m_size] = piCommand.m_pPointer;
	this->m_contTargets.m_size = this->m_contTargets.m_size + 1;}

// 0x3c8988 CUserCommandProxy::~CUserCommandProxy
CUserCommandProxy::~CUserCommandProxy() {

  return;
}

