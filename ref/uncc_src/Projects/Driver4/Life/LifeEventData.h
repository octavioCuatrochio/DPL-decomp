// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_LIFEEVENTDATA_H
#define PROJECTS_DRIVER4_LIFE_LIFEEVENTDATA_H

struct CAutoPtr<CStringCollection,int> {
	CStringCollection *m_pPointer;
	
	CAutoPtr<CStringCollection,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CStringCollection,int>& operator=();
	CStringCollection* operator->();
	CStringCollection* operator CStringCollection *();
	bool operator<();
};

struct CAutoPtr<CLifeSpooledSoundBankTable,int> {
	CLifeSpooledSoundBankTable *m_pPointer;
	
	CAutoPtr<CLifeSpooledSoundBankTable,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CLifeSpooledSoundBankTable,int>& operator=();
	CLifeSpooledSoundBankTable* operator->();
	CLifeSpooledSoundBankTable* operator CLifeSpooledSoundBankTable *();
	bool operator<();
};

struct CAutoPtr<CLifePermanentSoundBankTable,int> {
	CLifePermanentSoundBankTable *m_pPointer;
	
	CAutoPtr<CLifePermanentSoundBankTable,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CLifePermanentSoundBankTable,int>& operator=();
	CLifePermanentSoundBankTable* operator->();
	CLifePermanentSoundBankTable* operator CLifePermanentSoundBankTable *();
	bool operator<();
};

struct CAutoPtr<CWireCollectionManager,int> {
	CWireCollectionManager *m_pPointer;
	
	CAutoPtr<CWireCollectionManager,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CWireCollectionManager,int>& operator=();
	CWireCollectionManager* operator->();
	CWireCollectionManager* operator CWireCollectionManager *();
	bool operator<();
};

struct CAutoPtr<CScriptCounterCollection,int> {
	CScriptCounterCollection *m_pPointer;
	
	CAutoPtr<CScriptCounterCollection,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CScriptCounterCollection,int>& operator=();
	CScriptCounterCollection* operator->();
	CScriptCounterCollection* operator CScriptCounterCollection *();
	bool operator<();
};

struct CAutoPtr<CNetworkDataCollection,int> {
	CNetworkDataCollection *m_pPointer;
	
	CAutoPtr<CNetworkDataCollection,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CNetworkDataCollection,int>& operator=();
	CNetworkDataCollection* operator->();
	CNetworkDataCollection* operator CNetworkDataCollection *();
	bool operator<();
};

struct CAutoPtr<CLifeNodeFactory,int> {
	CLifeNodeFactory *m_pPointer;
	
	CAutoPtr<CLifeNodeFactory,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CLifeNodeFactory,int>& operator=();
	CLifeNodeFactory* operator->();
	CLifeNodeFactory* operator CLifeNodeFactory *();
	bool operator<();
};

struct SLifeDataObjects {
	CAutoPtr<CLifeEventData,int> m_lifeEventData;
	CAutoPtr<CStringCollection,int> m_strings;
	CAutoPtr<CLifeSpooledSoundBankTable,int> m_spooledSounds;
	CAutoPtr<CLifePermanentSoundBankTable,int> m_permanentSounds;
	CAutoPtr<CWireCollectionManager,int> m_wires;
	CAutoPtr<CScriptCounterCollection,int> m_scriptCounters;
	CAutoPtr<CNetworkDataCollection,int> m_networkData;
	CAutoPtr<CLifeActorFactory,int> m_actors;
	CAutoPtr<CLifePropertyStream,int> m_actorsStream;
	CAutoPtr<CLifeNodeFactory,int> m_nodes;
	CAutoPtr<CLifePropertyStream,int> m_nodesStream;
	CAutoPtr<CActorSets,int> m_actorSets;
	int m_numAnimationBanks;
	uint16 m_animationBank;
	SLifeEventFingerprint m_fingerprint;
};

struct FLifeActorDistributor {
	FLifeActorDistributor& operator=();
	FLifeActorDistributor();
	FLifeActorDistributor();
	void operator()();
};

struct FMainLifeChunkDistributor {
	FMainLifeChunkDistributor& operator=();
	FMainLifeChunkDistributor();
	FMainLifeChunkDistributor();
	void operator()();
};

struct CAutoPtr<CLifeLogic,int> {
	CLifeLogic *m_pPointer;
	
	CAutoPtr<CLifeLogic,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CLifeLogic,int>& operator=();
	CLifeLogic* operator->();
	CLifeLogic* operator CLifeLogic *();
	bool operator<();
};

struct CLifeEventData : IChunkDataReceiverTemplate<IChunkDataModule> {
	CLifeDebug m_debug;
	bool m_bDataLoaded;
	bool m_bInitialised;
private:
	FMainLifeChunkDistributor m_distributor;
	CAutoPtr<CLifeLogic,int> m_piMissionLogic;
	SLifeDataObjects m_dataObjects;
	EMS_MissionID m_eLifeEventID;
	CAutoPtr<CActiveNodeCollectionManager,int> m_pActiveNodes;
	
public:
	CLifeEventData& operator=();
	CLifeEventData(int __in_chrg);
	CLifeEventData();
	/* vtable[1] */ virtual CLifeEventData(CLifeEventData*, int, void);
	void ResetPropertyStream();
	void Step();
	void Draw(CAutoPtr<IViewport_Draw,int> pViewport);
	void Initialise();
	void EndLifeEvent(bool restarting);
	/* vtable[1] */ virtual void RegisterData(CFileChunker *pFileChunker, uint32 nChunk);
	/* vtable[3] */ virtual void UnRegisterData();
	void End(kMissionResult result, LocalisedString &message, float fDelay);
	bool HasFailed();
	bool HasSucceeded();
	CAutoPtr<CActiveNodeCollectionManager,int> GetActiveNodeManager();
	CAutoPtr<CActiveNodeCollectionManager,int> GetActiveActorManager();
	EMS_MissionID GetLifeEventID();
	SLifeDataObjects& dataObjects();
	CAutoPtr<CLifeLogic,int> GetLogic();
	bool Initialised();
	bool DataLoaded();
	bool IsAudioLoaded();
};

struct CChunk {
private:
	CFileChunker *m_pFileChunker;
	int m_nChunkIndex;
	
public:
	CChunk& operator=();
	CChunk();
	CChunk();
	CFileChunker& GetFileChunker();
	int GetChunkIndex();
	uint32 GetContext();
	unsigned int GetSize();
	void* GetData();
};

extern uint ls_s_n_free;
extern uint ls_m_n_free;
extern uint ls_s_ac_free;
extern uint ls_m_ac_free;
extern uint ls_l_ac_free;
extern uint ls_v_i_free;
extern uint ls_c_i_free;
extern uint ls_s_i_free;
extern __vtbl_ptr_type CLifeEventData::IChunkDataModule virtual table[8];
extern __vtbl_ptr_type CLifeEventData virtual table[7];
extern __vtbl_ptr_type IChunkDataModule virtual table[8];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CFactory<CLifeEventData,EFactoryType_LifeEventDataModule,ECageType_End> factory_lifeEventDataModule;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern size_t boost::mpl::size_t<2>::value;

void CLifeEventData::~CLifeEventData(int __in_chrg);
FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
void IChunkDataModule::~IChunkDataModule(int __in_chrg);
void void hamster::SHamsterDelete::operator()<CActiveNodeCollectionManager>(CActiveNodeCollectionManager *pPointer);
void void hamster::SHamsterDelete::operator()<CLifeLogic>(CLifeLogic *pPointer);
void void hamster::SHamsterDelete::operator()<CActorSets>(CActorSets *pPointer);
void void hamster::SHamsterDelete::operator()<CLifePropertyStream>(CLifePropertyStream *pPointer);
void void hamster::SHamsterDelete::operator()<CWireCollectionManager>(CWireCollectionManager *pPointer);
void void hamster::SHamsterDelete::operator()<CLifeNodeFactory>(CLifeNodeFactory *pPointer);
void void hamster::SHamsterDelete::operator()<CLifeActorFactory>(CLifeActorFactory *pPointer);
void void hamster::SHamsterDelete::operator()<CLifeSpooledSoundBankTable>(CLifeSpooledSoundBankTable *pPointer);
void void hamster::SHamsterDelete::operator()<CLifePermanentSoundBankTable>(CLifePermanentSoundBankTable *pPointer);
void void hamster::SHamsterDelete::operator()<CStringCollection>(CStringCollection *pPointer);
void void hamster::SHamsterDelete::operator()<CScriptCounterCollection>(CScriptCounterCollection *pPointer);
void void hamster::SHamsterDelete::operator()<CNetworkDataCollection>(CNetworkDataCollection *pPointer);
FMainLifeChunkDistributor FMainLifeChunkDistributor DistributeLifeChunks<FMainLifeChunkDistributor>(CChunk &chunk, FMainLifeChunkDistributor distributor, SLifeDataObjects *pCreatedData);
creator_function_return_type hamster::CHamsterObjectCreator<CLifeEventData, CLifeEventData>::Create();
FLifeLogicChunkDistributor FLifeLogicChunkDistributor DistributeLifeChunks<FLifeLogicChunkDistributor>(CChunk &chunk, FLifeLogicChunkDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(CChunk &chunk, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
void _GLOBAL_$I$z__Projects_Driver4_Life_LifeEventData.cppwLaaaa();

#endif // PROJECTS_DRIVER4_LIFE_LIFEEVENTDATA_H
