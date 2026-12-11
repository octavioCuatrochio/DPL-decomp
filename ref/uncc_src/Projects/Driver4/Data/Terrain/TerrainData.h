// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_DATA_TERRAIN_TERRAINDATA_H
#define PROJECTS_DRIVER4_DATA_TERRAIN_TERRAINDATA_H

struct TerrainDataModule : IChunkDataModule {
private:
	CTerrainHeightData m_terrain;
	
public:
	TerrainDataModule& operator=();
	TerrainDataModule();
	TerrainDataModule();
	/* vtable[6] */ virtual TerrainDataModule(TerrainDataModule*, int, void);
	bool HasData();
	CTerrainHeightData& GetTerrainData();
private:
	/* vtable[1] */ virtual void RegisterData(CFileChunker *pFileChunker, uint32 nChunk);
	/* vtable[3] */ virtual void UnRegisterData();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32_t GetChunkID();
};

struct CAutoPtr<TerrainDataModule,int> {
	TerrainDataModule *m_pPointer;
	
	CAutoPtr<TerrainDataModule,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<TerrainDataModule,int>& operator=();
	TerrainDataModule* operator->();
	TerrainDataModule* operator TerrainDataModule *();
	bool operator<();
};

extern __vtbl_ptr_type TerrainDataModule virtual table[8];
extern CFactory<TerrainDataModule,EFactoryType_TerrainDataModule,ECageType_End> factory_TerrainDataModule;
extern CSingleton<TerrainDataManager,ESingletonType_TerrainDataManager,ECageType_End> singleton_TerrainDataManager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type TerrainDataManager virtual table[7];
extern __vtbl_ptr_type IChunkDataModule virtual table[8];
extern __vtbl_ptr_type IInterface virtual table[3];

void TerrainDataModule::~TerrainDataModule(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<TerrainDataModule, TerrainDataModule>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<TerrainDataManager, TerrainDataManager>::Create();
CAutoPtr<IChunkDataModule,int> DataManagerBase<TerrainDataModule, 9, 48>::CreateModule();
CAutoPtr<TerrainDataModule,int>* hamster::CAutoPtr<TerrainDataModule, int> * find<hamster::CAutoPtr<TerrainDataModule, int> *, hamster::CAutoPtr<IChunkDataModule, int> >(CAutoPtr<TerrainDataModule,int> *__first, CAutoPtr<TerrainDataModule,int> *__last, CAutoPtr<IChunkDataModule,int> &__val);
void DataManagerBase<TerrainDataModule, 9, 48>::DeleteModule(CAutoPtr<IChunkDataModule,int> &module);
void IChunkDataModule::~IChunkDataModule(int __in_chrg);
void TerrainDataManager::~TerrainDataManager(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Data_Terrain_TerrainData.cppOCaaaa();

#endif // PROJECTS_DRIVER4_DATA_TERRAIN_TERRAINDATA_H
