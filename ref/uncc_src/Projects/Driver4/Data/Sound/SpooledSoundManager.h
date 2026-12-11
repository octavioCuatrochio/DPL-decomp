// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_DATA_SOUND_SPOOLEDSOUNDMANAGER_H
#define PROJECTS_DRIVER4_DATA_SOUND_SPOOLEDSOUNDMANAGER_H

struct SpooledSoundManager : IChunkDataReceiverTemplate<IChunkDataModule> {
private:
	MAv2 m_position;
	SpooledMissionSoundModule *m_piMissionModules[3];
	SpooledSpeechSoundModule *m_piSpeechModules[1];
	SpooledSoundModule *m_piActiveModule;
	int m_iSubtitleBank;
	int m_iSubtitleSample;
	int m_iMissionTimeout;
	uint16 m_uRequestedBankID;
	bool m_bRequestInProgress;
	bool m_bUnregisterOnCompletion;
	bool m_bMissionBank;
	
public:
	SpooledSoundManager& operator=();
	SpooledSoundManager(int __in_chrg);
	SpooledSoundManager();
	/* vtable[1] */ virtual SpooledSoundManager(SpooledSoundManager*, int, void);
	bool RegisterMissionBank(int bankID, MAv2ref position);
	bool RegisterBank(int bankID);
	void UnregisterBank(int bankID);
	bool HasRegistrationCompleted();
	bool IsBankLoaded(int bankID);
	bool ActivateSubtitle(int bankID, int sample);
	void DeactivateSubtitle(SpooledSoundModule *pModule);
private:
	/* vtable[1] */ virtual void RegisterData(CFileChunker *pFileChunker, uint32 nChunk);
	/* vtable[3] */ virtual void UnRegisterData();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	void Resurrect(int bankID);
	SpooledSoundModule* FindMissionModule();
	SpooledSoundModule* FindSpeechModule();
	void DeactivateSubtitle();
};

extern __vtbl_ptr_type SpooledSoundManager::IChunkDataModule virtual table[8];
extern __vtbl_ptr_type SpooledSoundManager virtual table[7];
extern __vtbl_ptr_type IChunkDataModule virtual table[8];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<SpooledSoundManager,ESingletonType_SpooledSoundManager,ECageType_End> singleton_SpooledSoundManager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;

void SpooledSoundManager::~SpooledSoundManager(int __in_chrg);
void IChunkDataModule::~IChunkDataModule(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<SpooledSoundManager, SpooledSoundManager>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Data_Sound_SpooledSoundManager.cppwyaaaa();

#endif // PROJECTS_DRIVER4_DATA_SOUND_SPOOLEDSOUNDMANAGER_H
