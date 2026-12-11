// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_AUDIO_SFXSOUNDMANAGER_H
#define PROJECTS_DRIVER4_SIMULATION_AUDIO_SFXSOUNDMANAGER_H

struct SParticleSound {
	uint32 type;
	int16 iBank;
	int8 iSample;
	int8 iVolume;
	float fPitch;
};

struct SChannel {
	uint32 type;
	COneTimeSound cSound;
	bool bUpdated;
};

struct SFXSoundManager {
private:
	SChannel m_cSounds[4];
	SParticleSound *m_pEffects;
	uint m_nEffects;
	bool m_bInitialised;
	
public:
	SFXSoundManager& operator=();
	SFXSoundManager();
	SFXSoundManager();
	SFXSoundManager(SFXSoundManager*, int, void);
	void Initialise(SGameSoundHeader *pHeader);
	void Release();
	void Step(uint32 loadBalanceFrame);
	void Silence();
private:
	SParticleSound* FindEffect(uint type);
	SChannel* FindChannel(uint type, MAv4ref position);
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void SFXSoundManager::~SFXSoundManager(int __in_chrg);

#endif // PROJECTS_DRIVER4_SIMULATION_AUDIO_SFXSOUNDMANAGER_H
