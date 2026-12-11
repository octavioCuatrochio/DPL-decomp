// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_DATA_GADGETS_GADGETHANDLER_H
#define PROJECTS_DRIVER4_DATA_GADGETS_GADGETHANDLER_H

struct PI_HANDLE {
private:
	uint16 handle_m;
	
public:
	PI_HANDLE& operator=();
	PI_HANDLE();
	void MakeHandle();
	unsigned int GetId();
	unsigned int GetContainerId();
	PI_HANDLE();
	PI_HANDLE();
	bool operator!=();
	bool operator==();
	bool operator<();
};

struct SGadgetLookup {
	uint32_t m_nGadgetEntryMax;
	SGadgetEntry *m_paGadgetLookupData;
	
	SGadgetLookup& operator=();
	SGadgetLookup();
	SGadgetLookup();
	void Resolve();
	PI_HANDLE GetGadgetModelHandle();
};

struct CGadgetHandler : IChunkDataReceiverTemplate<IChunkDataModule> {
private:
	bool m_bGadgetDataLoaded;
	SGadgetLookup *m_pGadgetLookup;
	
public:
	CGadgetHandler& operator=();
	CGadgetHandler(int __in_chrg);
	/* vtable[1] */ virtual CGadgetHandler(CGadgetHandler*, int, void);
	CGadgetHandler();
	PI_HANDLE GetGadgetModelHandle(uint assetID);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule(CAutoPtr<IChunkDataModule,int> &piModule);
	void RegisterData(CFileChunker *pFileChunker, uint32 nChunk);
	void UnregisterData(CAutoPtr<IChunkDataModule,int> &piModule);
	ESpoolType GetSpoolType();
private:
	/* vtable[1] */ virtual void RegisterData();
	/* vtable[3] */ virtual void UnRegisterData();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32_t GetChunkID();
	uint32_t GetChunkVersion();
};

extern __vtbl_ptr_type CGadgetHandler::IChunkDataModule virtual table[8];
extern __vtbl_ptr_type CGadgetHandler virtual table[7];
extern CSingleton<CGadgetHandler,ESingletonType_GadgetHandler,ECageType_End> singleton_gadgetHandler;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IChunkDataModule virtual table[8];
extern __vtbl_ptr_type IInterface virtual table[3];

void CGadgetHandler::~CGadgetHandler(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CGadgetHandler, CGadgetHandler>::Create();
void IChunkDataModule::~IChunkDataModule(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Data_Gadgets_GadgetHandler.cppyqaaaa();

#endif // PROJECTS_DRIVER4_DATA_GADGETS_GADGETHANDLER_H
