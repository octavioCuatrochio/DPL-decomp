// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_AUDIO_COPSOUNDMANAGER_H
#define PROJECTS_DRIVER4_SIMULATION_AUDIO_COPSOUNDMANAGER_H

struct CCopSoundManager {
private:
	bool m_bInitialised;
	SCopSounds *m_pHeader;
	COneTimeSound m_cChannel;
	ECopSpeech m_eSpeechList[10];
	int m_nSpeechList;
	int m_iSpeechIndex;
	
public:
	CCopSoundManager& operator=();
	CCopSoundManager();
	CCopSoundManager();
	CCopSoundManager(CCopSoundManager*, int, void);
	void Initialise(SGameSoundHeader *pHeader);
	void Release();
	void Step(uint32 loadBalanceFrame);
	void Silence();
	void TriggerSpeech(ECopSpeech *pSampleList, int nSamples);
private:
	void GetSample(ECopSpeech eSample, int &bank, int &sample, int &volume);
	void LoadBank(int bank);
	void UnloadBank(int bank);
};

struct SCopSounds {
	short int iBank[6];
	signed char iSamples[6][16];
	int8 iVolume;
	signed char unused[3];
};

extern CSingleton<CCopSoundManager,ESingletonType_CopSoundManager,ECageType_End> singleton_CopSoundManager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CCopSoundManager::~CCopSoundManager(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CCopSoundManager, CCopSoundManager>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_CopSoundManager.cpp6Oaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_AUDIO_COPSOUNDMANAGER_H
