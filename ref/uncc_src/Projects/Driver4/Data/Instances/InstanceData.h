// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_DATA_INSTANCES_INSTANCEDATA_H
#define PROJECTS_DRIVER4_DATA_INSTANCES_INSTANCEDATA_H

struct InstanceDataHeader {
	Instance *m_instances;
	RegionId m_region_id;
	uint16_t m_num_instances;
	uint16_t m_physics_only;
	uint16_t m_anim_static;
	uint16_t m_smashable;
	uint16_t m_anim_smashable;
	uint16_t m_non_physical;
	uint16_t m_anim_non_physical;
	uint16_t pad;
	
	InstanceDataHeader& operator=();
	InstanceDataHeader();
	InstanceDataHeader();
	void Resolve();
	RegionId GetRegionId();
	uint32_t NumInstances();
	uint32_t FirstPhysicsOnlyInstance();
	uint32_t FirstAnimatedStaticInstance();
	uint32_t FirstSmashableInstance();
	uint32_t FirstAnimatedSmashableInstance();
	uint32_t FirstInstanceWithNoPhysics();
	uint32_t FirstAnimatedInstanceWithNoPhysics();
	Instance& GetInstance();
	Instance& GetInstance();
	bool HasPhysics();
	bool IsStatic();
	bool IsPhysicsOnly();
	bool IsSmashable();
	bool IsAnimateable();
	uint32_t GetInstanceProperties();
};

struct InstanceDataModule : IChunkDataModule {
private:
	InstanceDataHeader *m_instance_data;
	
public:
	InstanceDataModule& operator=();
	InstanceDataModule();
	/* vtable[6] */ virtual InstanceDataModule(InstanceDataModule*, int, void);
	InstanceDataModule();
	bool HasData();
	RegionId GetRegionId();
	InstanceDataHeader* GetInstanceData();
private:
	/* vtable[1] */ virtual void RegisterData(CFileChunker *pFileChunker, uint32 nChunk);
	/* vtable[3] */ virtual void UnRegisterData();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32_t GetChunkID();
};

struct CAutoPtr<InstanceDataModule,int> {
	InstanceDataModule *m_pPointer;
	
	CAutoPtr<InstanceDataModule,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<InstanceDataModule,int>& operator=();
	InstanceDataModule* operator->();
	InstanceDataModule* operator InstanceDataModule *();
	bool operator<();
};

extern __vtbl_ptr_type InstanceDataModule virtual table[8];
extern CFactory<InstanceDataModule,EFactoryType_InstanceDataModule,ECageType_End> factory_InstanceDataModule;
extern CSingleton<InstanceDataManager,ESingletonType_InstanceDataManager,ECageType_End> singleton_InstanceDataManager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type InstanceDataManager virtual table[7];
extern __vtbl_ptr_type IChunkDataModule virtual table[8];
extern __vtbl_ptr_type IInterface virtual table[3];

void InstanceDataModule::~InstanceDataModule(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<InstanceDataModule, InstanceDataModule>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<InstanceDataManager, InstanceDataManager>::Create();
CAutoPtr<IChunkDataModule,int> DataManagerBase<InstanceDataModule, 14, 47>::CreateModule();
CAutoPtr<InstanceDataModule,int>* hamster::CAutoPtr<InstanceDataModule, int> * find<hamster::CAutoPtr<InstanceDataModule, int> *, hamster::CAutoPtr<IChunkDataModule, int> >(CAutoPtr<InstanceDataModule,int> *__first, CAutoPtr<InstanceDataModule,int> *__last, CAutoPtr<IChunkDataModule,int> &__val);
void DataManagerBase<InstanceDataModule, 14, 47>::DeleteModule(CAutoPtr<IChunkDataModule,int> &module);
void IChunkDataModule::~IChunkDataModule(int __in_chrg);
void InstanceDataManager::~InstanceDataManager(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Data_Instances_InstanceData.cppuDaaaa();

#endif // PROJECTS_DRIVER4_DATA_INSTANCES_INSTANCEDATA_H
