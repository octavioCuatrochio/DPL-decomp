// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_AUDIO_GAMESOUNDMANAGER_H
#define PROJECTS_DRIVER4_SIMULATION_AUDIO_GAMESOUNDMANAGER_H

struct CAutoPtr<IWheelSoundManager,int> {
	CWheelSoundManager *m_pPointer;
	
	CAutoPtr<IWheelSoundManager,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IWheelSoundManager,int>& operator=();
	CWheelSoundManager* operator->();
	CWheelSoundManager* operator CWheelSoundManager *();
	bool operator<();
};

struct CAutoPtr<IGameMusicManager,int> {
	CGameMusicManager *m_pPointer;
	
	CAutoPtr<IGameMusicManager,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IGameMusicManager,int>& operator=();
	CGameMusicManager* operator->();
	CGameMusicManager* operator CGameMusicManager *();
	bool operator<();
};

struct CAutoPtr<IVehicleSoundSpecManager,int> {
	IVehicleSoundSpecManager *m_pPointer;
	
	CAutoPtr<IVehicleSoundSpecManager,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IVehicleSoundSpecManager,int>& operator=();
	IVehicleSoundSpecManager* operator->();
	IVehicleSoundSpecManager* operator IVehicleSoundSpecManager *();
	bool operator<();
};

struct CAutoPtr<IVehicleSoundManager,int> {
	CVehicleSoundManager *m_pPointer;
	
	CAutoPtr<IVehicleSoundManager,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IVehicleSoundManager,int>& operator=();
	CVehicleSoundManager* operator->();
	CVehicleSoundManager* operator CVehicleSoundManager *();
	bool operator<();
};

struct CAutoPtr<ICharacterSoundManager,int> {
	CCharacterSoundManager *m_pPointer;
	
	CAutoPtr<ICharacterSoundManager,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ICharacterSoundManager,int>& operator=();
	CCharacterSoundManager* operator->();
	CCharacterSoundManager* operator CCharacterSoundManager *();
	bool operator<();
};

struct CAutoPtr<IObjectSoundManager,int> {
	CObjectSoundManager *m_pPointer;
	
	CAutoPtr<IObjectSoundManager,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IObjectSoundManager,int>& operator=();
	CObjectSoundManager* operator->();
	CObjectSoundManager* operator CObjectSoundManager *();
	bool operator<();
};

struct CAutoPtr<ICollisionSoundManager,int> {
	CCollisionSoundManager *m_pPointer;
	
	CAutoPtr<ICollisionSoundManager,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ICollisionSoundManager,int>& operator=();
	CCollisionSoundManager* operator->();
	CCollisionSoundManager* operator CCollisionSoundManager *();
	bool operator<();
};

struct CAutoPtr<IGunSoundManager,int> {
	CGunSoundManager *m_pPointer;
	
	CAutoPtr<IGunSoundManager,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IGunSoundManager,int>& operator=();
	CGunSoundManager* operator->();
	CGunSoundManager* operator CGunSoundManager *();
	bool operator<();
};

struct CAutoPtr<IAmbientSoundManager,int> {
	CAmbientSoundManager *m_pPointer;
	
	CAutoPtr<IAmbientSoundManager,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IAmbientSoundManager,int>& operator=();
	CAmbientSoundManager* operator->();
	CAmbientSoundManager* operator CAmbientSoundManager *();
	bool operator<();
};

struct CAutoPtr<IReverbSoundManager,int> {
	CReverbSoundManager *m_pPointer;
	
	CAutoPtr<IReverbSoundManager,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IReverbSoundManager,int>& operator=();
	CReverbSoundManager* operator->();
	CReverbSoundManager* operator CReverbSoundManager *();
	bool operator<();
};

struct CAutoPtr<ICopSoundManager,int> {
	CCopSoundManager *m_pPointer;
	
	CAutoPtr<ICopSoundManager,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ICopSoundManager,int>& operator=();
	CCopSoundManager* operator->();
	CCopSoundManager* operator CCopSoundManager *();
	bool operator<();
};

struct CGameSoundManager : ITask {
private:
	MAm4 m_matrix;
	MAv4 m_velocity;
	CAutoPtr<ISound,int> m_piSound;
	CAutoPtr<IGameMusicManager,int> m_piGameMusicMan;
	CAutoPtr<IVehicleSoundSpecManager,int> m_piVSoundSpecMan;
	CAutoPtr<IVehicleSoundManager,int> m_piVehicleMan;
	CAutoPtr<ICharacterSoundManager,int> m_piCharacterMan;
	CAutoPtr<IObjectSoundManager,int> m_piObjectMan;
	CAutoPtr<ICollisionSoundManager,int> m_piCollisionMan;
	CAutoPtr<IGunSoundManager,int> m_piGunshotMan;
	CAutoPtr<IWheelSoundManager,int> m_piWheelSoundMan;
	CAutoPtr<IAmbientSoundManager,int> m_piAmbientMan;
	CAutoPtr<IReverbSoundManager,int> m_piReverbMan;
	CAutoPtr<ICopSoundManager,int> m_piCopSoundMan;
	SFXSoundManager *m_pcSFXSoundMan;
	SGameSoundHeader *m_pHeader;
	uint32 m_loadBalanceFrame;
	float m_fSpeedMultiplier;
	RI_HFILE m_hFile;
	bool m_bPaused;
	bool m_bMusicStarted;
	bool m_bInitialised;
	
public:
	CGameSoundManager& operator=();
	CGameSoundManager();
private:
	/* vtable[2] */ virtual bool AreYouDoneYet();
public:
	CGameSoundManager();
	/* vtable[1] */ virtual CGameSoundManager(CGameSoundManager*, int, void);
	void Initialise(char *szFilename);
	void Release();
	void Step(bool bStepAll);
	void Reset();
	void SetCameraData(MAm4 &matrix, MAv4 &velocity);
	void CameraChanged();
	void SetSpeedMultiplier(float fSpeedMultiplier);
	void Pause();
	void UnPause();
	bool IsPaused();
	void StopAllSounds();
};

extern __vtbl_ptr_type CGameSoundManager virtual table[4];
extern CSingleton<CGameSoundManager,ESingletonType_GameSoundManager,ECageType_End> singleton_GameSoundManager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void void hamster::DeleteSingletonObjectVar<CObjectSoundManager>(ESingletonType eSingletonType);
void CGameSoundManager::~CGameSoundManager(int __in_chrg);
void void hamster::DeleteSingletonObjectVar<CCopSoundManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CReverbSoundManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CAmbientSoundManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CVehicleSoundManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CGunSoundManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CCharacterSoundManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CCollisionSoundManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CWheelSoundManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<IVehicleSoundSpecManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CGameMusicManager>(ESingletonType eSingletonType);
creator_function_return_type hamster::CHamsterObjectCreator<CGameSoundManager, CGameSoundManager>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_GameSoundManager.cppGqaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_AUDIO_GAMESOUNDMANAGER_H
