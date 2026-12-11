// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_FRONTEND_CFRONTENDMUSIC_H
#define PROJECTS_DRIVER4_FRONTEND_CFRONTENDMUSIC_H

struct CFrontendMusic : ITaskParam {
private:
	RI_HFILE m_hFile;
	SMenuMusic *m_pHeader;
	CMusicSoundWrapper m_channels[2];
	
public:
	CFrontendMusic& operator=();
	CFrontendMusic();
private:
	void LoadBanks();
	void UnloadBanks();
	/* vtable[2] */ virtual bool AreYouDoneYet(int param);
public:
	CFrontendMusic();
	/* vtable[1] */ virtual CFrontendMusic(CFrontendMusic*, int, void);
	void Initialise(char *szFilename);
	void Step();
	void Play();
	void Stop();
};

extern __vtbl_ptr_type CFrontendMusic virtual table[4];
extern CSingleton<CFrontendMusic,ESingletonType_FrontendMusic,ECageType_End> singleton_FrontendMusic;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CFrontendMusic::~CFrontendMusic(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CFrontendMusic, CFrontendMusic>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Frontend_CFrontendMusic.cpp3waaaa();

#endif // PROJECTS_DRIVER4_FRONTEND_CFRONTENDMUSIC_H
