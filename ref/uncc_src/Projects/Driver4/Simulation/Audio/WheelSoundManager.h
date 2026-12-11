// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_AUDIO_WHEELSOUNDMANAGER_H
#define PROJECTS_DRIVER4_SIMULATION_AUDIO_WHEELSOUNDMANAGER_H

struct CWheelSoundManager {
private:
	bool m_bInitialised;
	uint m_nSkids;
	SWheelSound *m_pSkids;
	uint m_nSurfaces;
	SWheelSound *m_pSurfaces;
	
public:
	CWheelSoundManager& operator=();
	CWheelSoundManager();
	CWheelSoundManager();
	CWheelSoundManager(CWheelSoundManager*, int, void);
	void Initialise(SGameSoundHeader *pHeader);
	void Release();
	void Step();
	void Silence();
	int GetWheelSkidBank();
	void QueryWheelSkid(uint32 vehicleType, int surface, bool rim, SSurfaceInfo &si);
	int GetSurfaceNoiseBank();
	void QuerySurfaceNoise(int surface, bool rim, SSurfaceInfo &si);
};

struct SWheelSound {
	uint64 materialBitArray;
	int16 iBank;
	int8 iWheelDry;
	int8 iWheelVol;
	int8 iRim;
	int8 iRimVol;
	int8 iWheelWet;
	uint8 uPriority;
	uint32 uFlags;
	float fWheelPitch;
	float fRimPitch;
	signed char unused[4];
};

struct SSurfaceInfo {
	int8 sample;
	uint8 prio;
	int16 unused;
	float pitch;
	float volume;
};

extern CSingleton<CWheelSoundManager,ESingletonType_WheelSoundManager,ECageType_End> singleton_WheelSoundManager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CWheelSoundManager::~CWheelSoundManager(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CWheelSoundManager, CWheelSoundManager>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_WheelSoundManager.cppEEaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_AUDIO_WHEELSOUNDMANAGER_H
