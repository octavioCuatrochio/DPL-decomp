// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_AUDIO_CHARACTERSOUNDMANAGER_H
#define PROJECTS_DRIVER4_SIMULATION_AUDIO_CHARACTERSOUNDMANAGER_H

struct CAutoPtr<const IMovingObject,int> {
	IMovingObject *m_pPointer;
	
	CAutoPtr<const IMovingObject,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const IMovingObject,int>& operator=();
	IMovingObject* operator->();
	IMovingObject* operator IMovingObject *();
	bool operator<();
};

struct SCharGlobal {
	int16 iBank;
	int8 iSplash;
	int8 iSplashVolume;
	int8 iThwack;
	int8 iThwackVolume;
	signed char iShot[3];
	int8 iShotVolume;
	int8 iKicked;
	int8 iKickedVolume;
	int8 iOpenDoor;
	int8 iOpenDoorVolume;
	int8 iSpeechVolume;
	int8 unused;
};

struct SCharPlayer {
	int16 iBank;
	int8 iHealth;
	int8 iHealthVolume;
	int8 iFall;
	int8 iFallVolume;
	int8 iLocked;
	int8 iLockedVolume;
	int8 iSwitch;
	int8 iSwitchVolume;
	SCharPlayerMelee sMelee[2];
};

struct SCharFootstep {
	uint64 materialBitArray;
	int16 iBank;
	signed char iFootsteps[4];
	int8 iVolume;
	signed char unused[1];
};

struct CCharacterSoundManager {
private:
	CharacterSoundLoader m_cLoader;
	COneTimeSound m_cPlayerSound;
	COneTimeSound m_cFootsteps[2];
	COneTimeSound m_cGeneralSounds[4];
	CharacterSoundModule *m_pcCharacterSoundModules[4];
	SCharGlobal *m_pCharGlobal;
	SCharPlayer *m_pCharPlayer;
	uint32 *m_pCharacterLookup;
	SCharFootstep *m_pCharFootsteps;
	unsigned int m_characterTypeLookup[205];
	uint32 m_nFootsteps;
	uint32 m_playerEvents;
	uint32 m_lastPlayerEvents;
	unsigned int m_lastSample[8];
	bool m_bInitialised;
	bool m_bCharSoundEnabled;
	
public:
	CCharacterSoundManager& operator=();
	CCharacterSoundManager();
	CCharacterSoundManager();
	CCharacterSoundManager(CCharacterSoundManager*, int, void);
	void Initialise(SGameSoundHeader *pHeader);
	void Release();
	void Step(uint32 loadBalanceFrame);
	void Silence();
	void HealthPickup();
	void Fell(MAv4ref pos);
	void LockedDoor();
	void UseSwitch(MAv4ref pos);
	void Melee(MAv4ref pos);
	void Splash(MAv4ref pos);
	void Thwack(MAv4ref pos);
	void Shot(MAv4ref pos);
	void Kicked(MAv4ref pos);
	void OpenDoor();
	int PlayCharacterSound(CAutoPtr<const IMovingObject,int> piMovingObject, ECharacterType characterType, uint category);
	int PlayCharacterSound();
	void StopCharacterSound(CAutoPtr<const IMovingObject,int> piMovingObject);
	bool IsCharacterPlayingSound(CAutoPtr<const IMovingObject,int> piMovingObject);
	void EnableCharacterSounds(bool bEnabled);
	CharacterSoundLoader& loader();
private:
	void Footstep(CAutoPtr<const CCharacter,int> piCharacter);
	void HandlePlayerSounds();
	void StorePlayerEvents();
	SCharFootstep* GetFootstepSettings(int material);
	int32 FindCharacterGroup();
};

struct SGameSoundHeader {
	uint32 headerID;
	uint32 nCollisions;
	uint32 offsetCollisions;
	uint32 nScrapes;
	uint32 offsetScrapes;
	uint32 nSkids;
	uint32 offsetSkids;
	uint32 nWheelNoises;
	uint32 offsetWheelNoises;
	uint32 nGuns;
	uint32 offsetGuns;
	uint32 nBullets;
	uint32 offsetBullets;
	uint32 nBanks;
	uint32 offsetBankList;
	uint32 offsetMusicTransitions;
	uint32 offsetAmbientSounds;
	uint32 offsetReverbSound;
	uint32 offsetCopSounds;
	uint32 offsetCharacterSounds;
	uint32 nThenBanks;
	uint32 offsetThenBankList;
	uint32 nNowBanks;
	uint32 offsetNowBankList;
	uint32 offsetChopper;
	uint32 nParticleEffects;
	uint32 offsetParticleEffects;
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern CSingleton<CCharacterSoundManager,ESingletonType_CharacterSoundManager,ECageType_End> singleton_CharacterSoundManager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
creator_function_return_type hamster::CHamsterObjectCreator<CCharacterSoundManager, CCharacterSoundManager>::Create();
void CCharacterSoundManager::~CCharacterSoundManager(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_CharacterSoundManager.cppZIaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_AUDIO_CHARACTERSOUNDMANAGER_H
