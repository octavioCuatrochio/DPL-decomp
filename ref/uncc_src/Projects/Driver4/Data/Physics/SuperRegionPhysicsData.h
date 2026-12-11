// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_DATA_PHYSICS_SUPERREGIONPHYSICSDATA_H
#define PROJECTS_DRIVER4_DATA_PHYSICS_SUPERREGIONPHYSICSDATA_H

struct SPhysicsDataHeader {
	union {
		uint32 m_super_region_index;
		uint32 m_model_list_index;
	};
	union {
		PHmodelList *m_model_list;
		uint32 m_model_list_offset;
	};
private:
	unsigned int pad[2];
	
public:
	SPhysicsDataHeader& operator=();
	SPhysicsDataHeader();
	SPhysicsDataHeader();
	void Resolve();
};

struct SuperRegionPhysicsDataModule : IChunkDataModule {
private:
	SPhysicsDataHeader *m_physics;
	
public:
	SuperRegionPhysicsDataModule& operator=();
	SuperRegionPhysicsDataModule();
	/* vtable[6] */ virtual SuperRegionPhysicsDataModule(SuperRegionPhysicsDataModule*, int, void);
	SuperRegionPhysicsDataModule();
	bool HasData();
	uint32_t GetContainerId();
	MMmodelList* GetModelList();
private:
	/* vtable[1] */ virtual void RegisterData(CFileChunker *pFileChunker, uint32 nChunk);
	/* vtable[3] */ virtual void UnRegisterData();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32_t GetChunkID();
};

struct CAutoPtr<SuperRegionPhysicsDataModule,int> {
	SuperRegionPhysicsDataModule *m_pPointer;
	
	CAutoPtr<SuperRegionPhysicsDataModule,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<SuperRegionPhysicsDataModule,int>& operator=();
	SuperRegionPhysicsDataModule* operator->();
	SuperRegionPhysicsDataModule* operator SuperRegionPhysicsDataModule *();
	bool operator<();
};

extern __vtbl_ptr_type SuperRegionPhysicsDataModule virtual table[8];
extern CFactory<SuperRegionPhysicsDataModule,EFactoryType_SuperRegionPhysicsDataModule,ECageType_End> factory_SuperRegionPhysicsDataModule;
extern CSingleton<SuperRegionPhysicsDataManager,ESingletonType_SuperRegionPhysicsDataManager,ECageType_End> singleton_SuperRegionPhysicsDataManager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type SuperRegionPhysicsDataManager virtual table[7];
extern __vtbl_ptr_type IChunkDataModule virtual table[8];
extern __vtbl_ptr_type IInterface virtual table[3];

void SuperRegionPhysicsDataModule::~SuperRegionPhysicsDataModule(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<SuperRegionPhysicsDataModule, SuperRegionPhysicsDataModule>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<SuperRegionPhysicsDataManager, SuperRegionPhysicsDataManager>::Create();
CAutoPtr<IChunkDataModule,int> DataManagerBase<SuperRegionPhysicsDataModule, 5, 45>::CreateModule();
CAutoPtr<SuperRegionPhysicsDataModule,int>* hamster::CAutoPtr<SuperRegionPhysicsDataModule, int> * find<hamster::CAutoPtr<SuperRegionPhysicsDataModule, int> *, hamster::CAutoPtr<IChunkDataModule, int> >(CAutoPtr<SuperRegionPhysicsDataModule,int> *__first, CAutoPtr<SuperRegionPhysicsDataModule,int> *__last, CAutoPtr<IChunkDataModule,int> &__val);
void DataManagerBase<SuperRegionPhysicsDataModule, 5, 45>::DeleteModule(CAutoPtr<IChunkDataModule,int> &module);
void IChunkDataModule::~IChunkDataModule(int __in_chrg);
void SuperRegionPhysicsDataManager::~SuperRegionPhysicsDataManager(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Data_Physics_SuperRegionPhysicsData.cppeMaaaa();

#endif // PROJECTS_DRIVER4_DATA_PHYSICS_SUPERREGIONPHYSICSDATA_H
