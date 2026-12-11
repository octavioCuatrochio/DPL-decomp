// STATUS: PORTED untested: 0x1e2260(GetMenuText: PS2 crashes on every input - g_aSingletons[0x10] null/garbage; reviewed twice: zero sText then proxy->IssueCommand(szMessage, null), return &sText) 0x1e22b0(GetMenuState: same crashes; reviewed twice: store state, IssueCommand, return state) 0x1e2300(GetMenuValues: same; zero nValues[3,0,1,2], IssueCommand, return nValues) 0x1e23c8(GetMenuFloatValues: same; zero fValue[1,0], IssueCommand, return fValue)
// bucket: auto   PS2 file: Projects/Driver4/Menu/GameMenuLink.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Menu/GameMenuLink.cpp
#include "dpl.h"

// 0x1e2258 CGameMenuLink::Initialise
void CGameMenuLink::Initialise() {
	// empty in original
}

// 0x1e2260 CGameMenuLink::GetMenuText
struct SMenuTextPair *CGameMenuLink::GetMenuText(char *szMessage) {
	this->m_sItemState.sText.szDebugText = (char *)0;
	this->m_sItemState.sText.szText = (UTF16 *)0;
	struct CUserCommandProxy *proxy = (struct CUserCommandProxy *)_7hamster_g_aSingletons[0x10];
	struct CAutoPtr_IUserCommand_int_ command;
	command.m_pPointer = (struct IUserCommand *)0;
	proxy->IssueCommand(szMessage, command);
	return &this->m_sItemState.sText;
}

// 0x1e22b0 CGameMenuLink::GetMenuState
EMenuState CGameMenuLink::GetMenuState(EMenuState currentState, char *szMessage) {
	this->m_sItemState.eState = currentState;
	struct CUserCommandProxy *proxy = (struct CUserCommandProxy *)_7hamster_g_aSingletons[0x10];
	struct CAutoPtr_IUserCommand_int_ command;
	command.m_pPointer = (struct IUserCommand *)0;
	proxy->IssueCommand(szMessage, command);
	return this->m_sItemState.eState;
}

// 0x1e2300 CGameMenuLink::GetMenuValues
int32 *CGameMenuLink::GetMenuValues(char *szMessage) {
	this->m_sItemState.nValues[3] = 0;
	this->m_sItemState.nValues[0] = 0;
	this->m_sItemState.nValues[1] = 0;
	this->m_sItemState.nValues[2] = 0;
	struct CUserCommandProxy *proxy = (struct CUserCommandProxy *)_7hamster_g_aSingletons[0x10];
	struct CAutoPtr_IUserCommand_int_ command;
	command.m_pPointer = (struct IUserCommand *)0;
	proxy->IssueCommand(szMessage, command);
	return this->m_sItemState.nValues;
}

// 0x1e2358 CGameMenuLink::SetState
void CGameMenuLink::SetState(EMenuState eState) {
	this->m_sItemState.eState = eState;
}

// 0x1e2360 CGameMenuLink::GetState
EMenuState CGameMenuLink::GetState() {
	return this->m_sItemState.eState;
}

// 0x1e2368 CGameMenuLink::SetText
void CGameMenuLink::SetText(UTF16 *szText) {
	this->m_sItemState.sText.szText = szText;
	this->m_sItemState.sText.szDebugText = (char *)0;
}

// 0x1e2378 CGameMenuLink::SetDebugText
void CGameMenuLink::SetDebugText(char *szText) {
	this->m_sItemState.sText.szDebugText = szText;
	this->m_sItemState.sText.szText = (UTF16 *)0;
}

// 0x1e2388 CGameMenuLink::SetValue
void CGameMenuLink::SetValue(int32 nValue) {
	this->m_sItemState.nValues[0] = nValue;
}

// 0x1e2390 CGameMenuLink::SetValue
void CGameMenuLink::SetValue(int32 nValue1, int32 nValue2) {
	this->m_sItemState.nValues[1] = nValue2;
	this->m_sItemState.nValues[0] = nValue1;
}

// 0x1e23a0 CGameMenuLink::SetValue
void CGameMenuLink::SetValue(int32 nValue1, int32 nValue2, int32 nValue3) {
	this->m_sItemState.nValues[2] = nValue3;
	this->m_sItemState.nValues[0] = nValue1;
	this->m_sItemState.nValues[1] = nValue2;
}

// 0x1e23b0 CGameMenuLink::SetValue
void CGameMenuLink::SetValue(int32 nValue1, int32 nValue2, int32 nValue3, int32 nValue4) {
	this->m_sItemState.nValues[3] = nValue4;
	this->m_sItemState.nValues[0] = nValue1;
	this->m_sItemState.nValues[1] = nValue2;
	this->m_sItemState.nValues[2] = nValue3;
}

// 0x1e23c8 CGameMenuLink::GetMenuFloatValues
MAreal *CGameMenuLink::GetMenuFloatValues(char *szMessage) {
	this->m_sItemState.fValue[1] = 0.0f;
	this->m_sItemState.fValue[0] = 0.0f;
	struct CUserCommandProxy *proxy = (struct CUserCommandProxy *)_7hamster_g_aSingletons[0x10];
	struct CAutoPtr_IUserCommand_int_ command;
	command.m_pPointer = (struct IUserCommand *)0;
	proxy->IssueCommand(szMessage, command);
	return this->m_sItemState.fValue;
}

// 0x1e2418 CGameMenuLink::SetFloatValue
void CGameMenuLink::SetFloatValue(MAreal fValue) {
	this->m_sItemState.fValue[0] = fValue;
}

// 0x1e2420 CGameMenuLink::SetFloatValue
void CGameMenuLink::SetFloatValue(MAreal fValue1, MAreal fValue2) {
	this->m_sItemState.fValue[1] = fValue2;
	this->m_sItemState.fValue[0] = fValue1;
}

// 0x3ab1d8 CGameMenuLink::~CGameMenuLink
CGameMenuLink::~CGameMenuLink() {
	// empty in original: the compiler resets the vptrs and deletes `this` when (__in_chrg & 1).
}
