// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_AUDIO_GAMEMUSICMANAGER_H
#define PROJECTS_DRIVER4_SIMULATION_AUDIO_GAMEMUSICMANAGER_H

enum EPlayList {
	EPlayList_Game = 0,
	EPlayList_Ambient = 1,
	EPlayList_User = 2,
	EPlayList_IGCS = 3,
	EPlayList_VEditTut = 4,
	EPlayList_VEditMusic = 5,
	EPlayList_NUM = 6
};

// warning: multiple differing types with the same name (enum constant not equal)
enum EMode {
	EMode_None = 0,
	EMode_FadeOutThenPlay = 1,
	EMode_FadeIn = 2
};

struct CAutoPtr<IMusicSystem,int> {
	CMusicSystem *m_pPointer;
	
	CAutoPtr<IMusicSystem,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IMusicSystem,int>& operator=();
	CMusicSystem* operator->();
	CMusicSystem* operator CMusicSystem *();
	bool operator<();
};

struct CGameMusicManager : ITimeFrame {
private:
	CAutoPtr<IMusicSystem,int> m_piMusicSystem;
	Input m_inputs[2];
	SPlayList *m_sPlayLists[6];
	EPlayList m_ePlayList;
	EMode m_eMode;
	int m_iPlayListFlags;
	float m_fUserVolume;
	float m_fActualVolume;
	float m_fTargetVolume;
	bool m_bActive;
	bool m_bPlaying;
	bool m_bPaused;
	bool m_bRandomStart;
	
public:
	CGameMusicManager& operator=();
	CGameMusicManager();
	CGameMusicManager();
	/* vtable[1] */ virtual CGameMusicManager(CGameMusicManager*, int, void);
	/* vtable[2] */ virtual void Step();
	void SetPlayList(EPlayList eList, SPlayList *pList);
	void Activate(EPlayList eList, int flags);
	void Deactivate();
	void Pause();
	void UnPause();
	void SetVolume(float volume);
	bool IsPlaying();
	bool IsPaused();
	EPlayList GetActivePlayList();
	int GetActivePlayListFlags();
private:
	void SetMasterVolume(EPlayList eList);
	bool AdjustVolume();
};

extern __vtbl_ptr_type CGameMusicManager virtual table[5];
extern CSingleton<CGameMusicManager,ESingletonType_GameMusicManager,ECageType_End> singleton_GameMusicManager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern __vtbl_ptr_type ITimeFrame virtual table[5];
extern __vtbl_ptr_type IInterface virtual table[3];

void CGameMusicManager::~CGameMusicManager(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CGameMusicManager, CGameMusicManager>::Create();
void ITimeFrame::~ITimeFrame(int __in_chrg);
void void ri::chain::unlink<ITimeFrame, ri::chain::impl::DefaultGroupId>(link<ITimeFrame,ri::chain::impl::DefaultGroupId> &what);
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_GameMusicManager.cppiHaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_AUDIO_GAMEMUSICMANAGER_H
