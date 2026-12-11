// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SETTINGS_CCHEATS_KEYPADCODE_H
#define PROJECTS_DRIVER4_SETTINGS_CCHEATS_KEYPADCODE_H

struct CCheats_KeyPadCode {
	ECheat m_eUnlockedCheat;
	short unsigned int m_utfCheat[9];
	CNameEntry m_cNameEntry;
	C2DSoundWrapper m_cheatSound;
	
	CCheats_KeyPadCode& operator=();
	CCheats_KeyPadCode();
	CCheats_KeyPadCode();
	CCheats_KeyPadCode(CCheats_KeyPadCode*, int, void);
	ECheat IsAnyCheatDetected(UTF16 *utfToCompare);
	void UnlockCheat(ECheat eCheat);
};

extern SCheatsKeyPadCode g_CheatsKeyPadCode[8];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

void CCheats_KeyPadCode::~CCheats_KeyPadCode(int __in_chrg);

#endif // PROJECTS_DRIVER4_SETTINGS_CCHEATS_KEYPADCODE_H
