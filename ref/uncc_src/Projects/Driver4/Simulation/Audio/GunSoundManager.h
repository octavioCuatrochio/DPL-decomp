// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_AUDIO_GUNSOUNDMANAGER_H
#define PROJECTS_DRIVER4_SIMULATION_AUDIO_GUNSOUNDMANAGER_H

struct SGunSound {
	int16 iBank;
	int8 gunId;
	signed char iSample[4];
	signed char iVolume[4];
	int8 iReloadSample;
	int8 iReloadVolume;
	int8 iShellSample;
	int8 iShellVolume;
	uint8 flags;
	float fPitch[4];
	float fReloadPitch;
	float fShellPitch;
	int8 iCockSample;
	int8 iCockVolume;
	unsigned char unused[2];
	float fCockPitch;
};

struct C2DSoundWrapper {
private:
	CAutoPtr<ISound2D,int> m_piChannel;
	
public:
	C2DSoundWrapper& operator=();
	C2DSoundWrapper();
private:
	static void SoundCallback(/* parameters unknown */);
public:
	C2DSoundWrapper();
	C2DSoundWrapper(C2DSoundWrapper*, int, void);
	bool InUse();
	void Trigger();
	void SetPitch();
	void SetVolume();
	void Stop();
};

struct SShells {
	MAv4 v4Position;
	EWeapons eWeapon;
	int iShellDelay;
};

struct CGunSoundManager {
private:
	bool m_bInitialised;
	SPickups *m_pPickups;
	uint32 m_nGuns;
	SGunSound *m_pGuns;
	uint32 m_nBullets;
	SBulletSound *m_pBullets;
	COneTimeSound m_cGunSounds[24];
	COneTimeSound m_cReloadSounds[2];
	COneTimeSound m_cBulletSounds[4];
	COneTimeSound m_cShellSounds[3];
	C2DSoundWrapper m_cPickupSound;
	static signed char m_sampleRandom[0];
	int m_gunIndex;
	int m_bulletIndex;
	MAv4 m_zeroVector;
	SShells m_shells[3];
	
public:
	CGunSoundManager& operator=();
	CGunSoundManager();
private:
	SGunSound* GetWeaponSampleData(EWeapons weapon);
	SBulletSound* GetBulletSampleData(int surface);
public:
	CGunSoundManager();
	CGunSoundManager(CGunSoundManager*, int, void);
	void Initialise(SGameSoundHeader *pHeader);
	void Release();
	void Step();
	void Silence();
	void Gunshot(MAv4ref position, EWeapons weapon);
	void Reload(MAv4ref position, EWeapons weapon);
	void Cock(MAv4ref position, EWeapons weapon);
	void Bullet(MAv4ref position, EWeapons weapon, int surface);
	void Shell(MAv4ref position, EWeapons weapon);
	void GunPickup();
	void GunDrop();
	void AmmoPickup();
};

struct SPickups {
	int16 iBank;
	int8 iPickup;
	int8 iPickupVolume;
	int8 iRelease;
	int8 iReleaseVolume;
	int8 iAmmo;
	int8 iAmmoVolume;
	int8 iCarReload;
	int8 iCarReloadVolume;
	int8 iBikeReload;
	int8 iBikeReloadVolume;
};

struct SBulletSound {
	uint64 materialBitArray;
	float fPitch[4];
	signed char iSample[4];
	signed char iVolume[4];
	int16 iBank;
	unsigned char unused[6];
};

extern signed char CGunSoundManager::m_sampleRandom[21];
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern CSingleton<CGunSoundManager,ESingletonType_GunSoundManager,ECageType_End> singleton_GunSoundManager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

void CGunSoundManager::~CGunSoundManager(int __in_chrg);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
creator_function_return_type hamster::CHamsterObjectCreator<CGunSoundManager, CGunSoundManager>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_GunSoundManager.cppUPaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_AUDIO_GUNSOUNDMANAGER_H
