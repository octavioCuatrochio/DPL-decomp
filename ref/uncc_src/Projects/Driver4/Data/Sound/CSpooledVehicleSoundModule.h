// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_DATA_SOUND_CSPOOLEDVEHICLESOUNDMODULE_H
#define PROJECTS_DRIVER4_DATA_SOUND_CSPOOLEDVEHICLESOUNDMODULE_H

typedef struct {
	int32 bankID;
	uint32 nSamples;
	uint32 dataOffset;
	uint32 dataSize;
	SNDSampleEntry samples[0];
} SNDBankHeader;

struct CSpooledVehicleSoundModule : IChunkDataModule {
private:
	SVehicleSoundSpec *m_pVSS;
	SNDBankHeader *m_pSBK;
	int m_addr;
	bool m_bDone;
	bool m_bSwapped;
	
public:
	CSpooledVehicleSoundModule& operator=();
	CSpooledVehicleSoundModule();
	CSpooledVehicleSoundModule();
	/* vtable[6] */ virtual CSpooledVehicleSoundModule(CSpooledVehicleSoundModule*, int, void);
	/* vtable[1] */ virtual void RegisterData(CFileChunker *pFileChunker, uint32 nChunk);
	/* vtable[2] */ virtual void RegisterData();
	/* vtable[3] */ virtual void UnRegisterData();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
	int GetBankID(bool bScanAll);
	int SwapAddress(int address, bool bSetSwappedTo);
};

extern __vtbl_ptr_type CSpooledVehicleSoundModule virtual table[8];
extern CFactory<CSpooledVehicleSoundModule,EFactoryType_SpooledVehicleSoundModule,ECageType_End> factory_SpooledVehicleSoundModule;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IChunkDataModule virtual table[8];

void CSpooledVehicleSoundModule::~CSpooledVehicleSoundModule(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CSpooledVehicleSoundModule, IChunkDataModule>::Create();
void IChunkDataModule::~IChunkDataModule(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Data_Sound_CSpooledVehicleSoundModule.cppGwaaaa();

#endif // PROJECTS_DRIVER4_DATA_SOUND_CSPOOLEDVEHICLESOUNDMODULE_H
