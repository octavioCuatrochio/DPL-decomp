// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_DATA_PROPS_PROPDATA_H
#define PROJECTS_DRIVER4_DATA_PROPS_PROPDATA_H

struct SPropData {
	uint8_t m_flags;
	uint8_t m_density;
	uint8_t m_strength;
	uint8_t m_fragment;
	uint8_t m_break_behaviour;
	uint8_t m_num_fragments;
	unsigned char pad[2];
	uint16_t m_first_fragment_index;
	uint16_t m_break_behaviour_index;
	PI_HANDLE m_unsmashed_model_handle;
	uint16_t m_unsmashed_physics_model_index;
	MAm4 m_model_to_inertial_frame;
	float m_unsmashed_moments_of_inertia[3];
	MAreal m_unsmashed_mass;
};

struct PropDataModule : IChunkDataModule {
private:
	SDataHeader *m_header;
	
public:
	PropDataModule& operator=();
	PropDataModule();
	/* vtable[6] */ virtual PropDataModule(PropDataModule*, int, void);
	PropDataModule();
private:
	/* vtable[1] */ virtual void RegisterData(CFileChunker *pFileChunker, uint32 nChunk);
	/* vtable[3] */ virtual void UnRegisterData();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32_t GetChunkID();
public:
	bool HasData();
	uint32_t GetContainerId();
	bool GetPropData(PI_MODEL_HANDLE model_handle, CPropData &prop_data);
};

struct CAutoPtr<PropDataModule,int> {
	PropDataModule *m_pPointer;
	
	CAutoPtr<PropDataModule,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<PropDataModule,int>& operator=();
	PropDataModule* operator->();
	PropDataModule* operator PropDataModule *();
	bool operator<();
};

extern __vtbl_ptr_type PropDataModule virtual table[8];
extern CFactory<PropDataModule,EFactoryType_PropDataModule,ECageType_End> factory_PropDataModule;
extern CSingleton<PropDataManager,ESingletonType_PropDataManager,ECageType_End> singleton_PropDataManager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type PropDataManager virtual table[7];
extern __vtbl_ptr_type IChunkDataModule virtual table[8];
extern __vtbl_ptr_type IInterface virtual table[3];

SPropData* prop::SPropData * __lower_bound<prop::SPropData *, PI_MATERIAL_HANDLE, int>(SPropData *__first, SPropData *__last, PI_MATERIAL_HANDLE &__val);
void PropDataModule::~PropDataModule(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<PropDataModule, PropDataModule>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<PropDataManager, PropDataManager>::Create();
CAutoPtr<IChunkDataModule,int> DataManagerBase<PropDataModule, 6, 51>::CreateModule();
CAutoPtr<PropDataModule,int>* hamster::CAutoPtr<PropDataModule, int> * find<hamster::CAutoPtr<PropDataModule, int> *, hamster::CAutoPtr<IChunkDataModule, int> >(CAutoPtr<PropDataModule,int> *__first, CAutoPtr<PropDataModule,int> *__last, CAutoPtr<IChunkDataModule,int> &__val);
void DataManagerBase<PropDataModule, 6, 51>::DeleteModule(CAutoPtr<IChunkDataModule,int> &module);
void IChunkDataModule::~IChunkDataModule(int __in_chrg);
void PropDataManager::~PropDataManager(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Data_Props_PropData.cppvzaaaa();

#endif // PROJECTS_DRIVER4_DATA_PROPS_PROPDATA_H
