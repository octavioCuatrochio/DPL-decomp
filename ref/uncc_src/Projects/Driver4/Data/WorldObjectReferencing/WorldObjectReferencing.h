// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_DATA_WORLDOBJECTREFERENCING_WORLDOBJECTREFERENCING_H
#define PROJECTS_DRIVER4_DATA_WORLDOBJECTREFERENCING_WORLDOBJECTREFERENCING_H

struct SWORMSData {
	unsigned char m_key[16];
	RegionId m_regionID;
	uint32 m_uiInstanceIndex;
};

struct SMD5Key {
	unsigned char key[16];
	
	SMD5Key& operator=();
	SMD5Key();
	SMD5Key();
	SMD5Key();
	bool operator==();
};

struct SWORMSLookup {
	uint32_t m_nWORMSEntryMax;
	static SWORMSData *m_paWORMSLookupData;
	
	SWORMSLookup& operator=();
	SWORMSLookup();
	SWORMSLookup();
	void Resolve();
	SWORMSData* GetWORMS();
};

struct CWorldObjectReferencing : IChunkDataReceiverTemplate<IChunkDataModule> {
private:
	SWORMSLookup *m_pWORMSLookup;
	
public:
	CWorldObjectReferencing& operator=();
	CWorldObjectReferencing(int __in_chrg);
	/* vtable[1] */ virtual CWorldObjectReferencing(CWorldObjectReferencing*, int, void);
	CWorldObjectReferencing();
	SWORMSData* GetWorldObjectInfo(SMD5Key &key);
	/* vtable[1] */ virtual void RegisterData(CFileChunker *pFileChunker, uint32 nChunk);
	/* vtable[3] */ virtual void UnRegisterData();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32_t GetChunkID();
	uint32_t GetChunkVersion();
};

extern __vtbl_ptr_type CWorldObjectReferencing virtual table[7];
extern __vtbl_ptr_type CWorldObjectReferencing::IChunkDataModule virtual table[8];
extern CSingleton<CWorldObjectReferencing,ESingletonType_WorldObjectReferencingHandler,ECageType_End> singleton_worms;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern SWORMSData *WORMSLookup::SWORMSLookup::m_paWORMSLookupData;
extern __vtbl_ptr_type IChunkDataModule virtual table[8];
extern __vtbl_ptr_type IInterface virtual table[3];

void CWorldObjectReferencing::~CWorldObjectReferencing(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CWorldObjectReferencing, CWorldObjectReferencing>::Create();
void IChunkDataModule::~IChunkDataModule(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Data_WorldObjectReferencing_WorldObjectReferencing.cppfPaaaa();

#endif // PROJECTS_DRIVER4_DATA_WORLDOBJECTREFERENCING_WORLDOBJECTREFERENCING_H
