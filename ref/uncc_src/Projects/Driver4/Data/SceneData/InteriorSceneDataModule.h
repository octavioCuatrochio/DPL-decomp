// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_DATA_SCENEDATA_INTERIORSCENEDATAMODULE_H
#define PROJECTS_DRIVER4_DATA_SCENEDATA_INTERIORSCENEDATAMODULE_H

struct InteriorSceneDataModule : IChunkDataModule {
private:
	SInteriorHeader *m_scene_data;
	
public:
	InteriorSceneDataModule& operator=();
	InteriorSceneDataModule();
	/* vtable[6] */ virtual InteriorSceneDataModule(InteriorSceneDataModule*, int, void);
	InteriorSceneDataModule();
	bool HasData();
	RegionId GetRegionId();
	SInteriorHeader* GetSceneData();
	/* vtable[1] */ virtual void RegisterData(CFileChunker *pFileChunker, uint32 nChunk);
	/* vtable[3] */ virtual void UnRegisterData();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32_t GetChunkID();
};

extern __vtbl_ptr_type InteriorSceneDataModule virtual table[8];
extern CFactory<InteriorSceneDataModule,EFactoryType_InteriorSceneDataModule,ECageType_End> factory_InteriorSceneDataModule;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IChunkDataModule virtual table[8];

void InteriorSceneDataModule::~InteriorSceneDataModule(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<InteriorSceneDataModule, InteriorSceneDataModule>::Create();
void IChunkDataModule::~IChunkDataModule(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Data_SceneData_InteriorSceneDataModule.cppOKaaaa();

#endif // PROJECTS_DRIVER4_DATA_SCENEDATA_INTERIORSCENEDATAMODULE_H
