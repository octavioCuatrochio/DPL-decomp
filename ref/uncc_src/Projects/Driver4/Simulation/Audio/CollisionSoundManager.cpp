// STATUS: NOT STARTED

#include "CollisionSoundManager.h"

struct SHamsterObject_OnHeap<CCollisionSoundManager,hamster::ESingletonType,ESingletonType_CollisionSoundManager,CCollisionSoundManager> {
	SHamsterObject_OnHeap<CCollisionSoundManager,hamster::ESingletonType,ESingletonType_CollisionSoundManager,CCollisionSoundManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CCollisionSoundManager,hamster::ESingletonType,ESingletonType_CollisionSoundManager,CCollisionSoundManager>,hamster::SHamsterObject_InCage<CCollisionSoundManager,hamster::ESingletonType,ESingletonType_CollisionSoundManager,CCollisionSoundManager,ECageType_End> > : SHamsterObject_OnHeap<CCollisionSoundManager,hamster::ESingletonType,ESingletonType_CollisionSoundManager,CCollisionSoundManager> {
};

struct CHamsterObject<CCollisionSoundManager,hamster::ESingletonType,ESingletonType_CollisionSoundManager,CCollisionSoundManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CCollisionSoundManager,hamster::ESingletonType,ESingletonType_CollisionSoundManager,CCollisionSoundManager>,hamster::SHamsterObject_InCage<CCollisionSoundManager,hamster::ESingletonType,ESingletonType_CollisionSoundManager,CCollisionSoundManager,ECageType_End> > {
};

struct CSingleton<CCollisionSoundManager,ESingletonType_CollisionSoundManager,ECageType_End> : CHamsterObject<CCollisionSoundManager,hamster::ESingletonType,ESingletonType_CollisionSoundManager,CCollisionSoundManager,ECageType_End> {
};

CSingleton<CCollisionSoundManager,ESingletonType_CollisionSoundManager,ECageType_End> singleton_CollisionSoundManager;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CCollisionSoundManager::Step() {
	int i;
	CScrapeSound *this;
	COneTimeSound *this;
	COneTimeSound *this;
	CAutoPtr<ISound3D,int> *this;
	CAutoPtr<ISound3D,int> *this;
}

void CCollisionSoundManager::AddCollision(SSpotFX_Collision &sCol) {
	SCollisionSound *pMatch;
	int impulse;
	uint64 m1;
	uint64 m2;
	MAreal result;
	uint32 i;
	int i;
}

void CCollisionSoundManager::AddScrape(SSpotFX_Collision &sScrape) {
	SScrapeSound *pMatch;
	float impulse;
	uint64 m1;
	uint64 m2;
	MAreal result;
	uint32 i;
	bool bFound;
	int freeScrape;
	int i;
}

creator_function_return_type hamster::CHamsterObjectCreator<CCollisionSoundManager, CCollisionSoundManager>::Create() {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

CCollisionSoundManager* CCollisionSoundManager::CCollisionSoundManager() {}

void CCollisionSoundManager::~CCollisionSoundManager(int __in_chrg) {
	CScrapeSound *this;
}

void CCollisionSoundManager::Initialise(SGameSoundHeader *pHeader) {}

void CCollisionSoundManager::Release() {
	int i;
}

void CCollisionSoundManager::Silence() {
	int i;
}

bool CCollisionSoundManager::MaterialMatch(uint64 m1, uint64 m2, uint64 array1, uint64 array2) {}

bool CScrapeSound::IsProbable(SScrapeSound *pMatch, MAv4ref position, float impulse) {
	MAreal result;
}

void CScrapeSound::Trigger(SScrapeSound *pMatch, MAv4ref position, float impulse) {
	COneTimeSound *this;
	CAutoPtr<ISound3D,int> *this;
}

void CScrapeSound::Stop() {
	COneTimeSound *this;
	CAutoPtr<ISound3D,int> *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_CollisionSoundManager.cpp3Qaaaa() {}
