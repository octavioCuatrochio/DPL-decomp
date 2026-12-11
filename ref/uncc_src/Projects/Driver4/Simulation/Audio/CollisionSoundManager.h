// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_AUDIO_COLLISIONSOUNDMANAGER_H
#define PROJECTS_DRIVER4_SIMULATION_AUDIO_COLLISIONSOUNDMANAGER_H

typedef long unsigned int uint64_t;
typedef uint64_t uint64;

struct SCollisionSound {
	uint64 material1BitArray;
	uint64 material2BitArray;
	float fPitch;
	int32 iUpperImpulse;
	int16 iBank;
	int8 iSample;
	int8 iVolume;
	int32 iLowerImpulse;
};

struct SScrapeSound {
	uint64 material1BitArray;
	uint64 material2BitArray;
	float fPitch;
	float fTangent;
	float fMaxTangent;
	int16 iBank;
	int8 iSample;
	int8 iVolume;
};

struct CScrapeSound {
private:
	COneTimeSound m_channel;
	MAv4 m_position;
	SScrapeSound *m_pScrape;
	int m_alive;
	CSlew<float> m_volume;
	
public:
	CScrapeSound& operator=();
	CScrapeSound();
	CScrapeSound();
	CScrapeSound(CScrapeSound*, int, void);
	void Trigger(SScrapeSound *pMatch, MAv4ref position, float impulse);
	bool IsProbable(SScrapeSound *pMatch, MAv4ref position, float impulse);
	void Stop();
	bool InUse();
	void GrowOld();
};

struct CCollisionSoundManager {
private:
	bool m_bInitialised;
	uint32 m_nCollisions;
	SCollisionSound *m_pCollisions;
	uint32 m_nScrapes;
	SScrapeSound *m_pScrapes;
	COneTimeSound m_channels[6];
	CScrapeSound m_cScrapes[3];
	int m_collisionDelay;
	
public:
	CCollisionSoundManager& operator=();
	CCollisionSoundManager();
private:
	bool MaterialMatch(uint64 m1, uint64 m2, uint64 array1, uint64 array2);
public:
	CCollisionSoundManager();
	CCollisionSoundManager(CCollisionSoundManager*, int, void);
	void Initialise(SGameSoundHeader *pHeader);
	void Release();
	void Step();
	void Silence();
	void AddCollision(SSpotFX_Collision &sCol);
	void AddScrape(SSpotFX_Collision &sScrape);
};

struct SSpotFX_Collision {
	int material1;
	int material2;
	MAv4 position;
	MAv4 impulse;
	float tangent;
};

extern CSingleton<CCollisionSoundManager,ESingletonType_CollisionSoundManager,ECageType_End> singleton_CollisionSoundManager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

creator_function_return_type hamster::CHamsterObjectCreator<CCollisionSoundManager, CCollisionSoundManager>::Create();
void CCollisionSoundManager::~CCollisionSoundManager(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_CollisionSoundManager.cpp3Qaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_AUDIO_COLLISIONSOUNDMANAGER_H
