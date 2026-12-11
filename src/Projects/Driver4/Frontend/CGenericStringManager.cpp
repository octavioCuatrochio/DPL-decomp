// STATUS: PORTED untested: 0x1677b0(null singleton) 0x1678c0(null singleton) 0x167970(null singleton/pointer) 0x167a00(null singleton); reviewed twice against asm
// bucket: auto   PS2 file: Projects/Driver4/Frontend/CGenericStringManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Frontend/CGenericStringManager.cpp
#include <cstring>
#include "dpl.h"

static CTextManager *TextManager() {
	return (CTextManager *)_7hamster_g_aSingletons[ESingletonType_TextManager];
}

// 0x1677b0 CGenericStringManager::ChangeLanguage
void CGenericStringManager::ChangeLanguage() {
	CProfileSettings *settings = (CProfileSettings *)_7hamster_g_aSingletons[ESingletonType_ProfileSettings];
	int8 textLocale = settings->m_current.sLocale.eTextLocale;
	if ((int)m_language == textLocale) {
		return;
	}
	m_language = (ELanguage)textLocale;
	for (int i = 0; i < 3; i++) {
		if (m_textHandles[i].hText != (RI_HTEXT)-1) {
			TextManager()->UnloadText(m_textHandles[i].hText);
			m_textHandles[i].hText = TextManager()->LoadText(m_textHandles[i].szFilename);
		}
	}
}

// 0x1678c0 CGenericStringManager::~CGenericStringManager
CGenericStringManager::~CGenericStringManager() {
	for (uint i = 0; i < 3; i++) {
		if (m_textHandles[i].hText != (RI_HTEXT)-1) {
			TextManager()->UnloadText(m_textHandles[i].hText);
		}
	}
}

// 0x167970 CGenericStringManager::LoadText
void CGenericStringManager::LoadText(EGenericTextID eID, char *szFilename) {
	strcpy(m_textHandles[eID].szFilename, szFilename);
	m_textHandles[eID].hText = TextManager()->LoadText(szFilename);
}

// 0x1679e8 CGenericStringManager::GetHandle
RI_HTEXT CGenericStringManager::GetHandle(EGenericTextID eID) {
	return m_textHandles[eID].hText;
}

// 0x167a00 CGenericStringManager::GetString
UTF16 *CGenericStringManager::GetString(EGenericTextID eID, int index) {
	return TextManager()->GetString(m_textHandles[eID].hText, index);
}
