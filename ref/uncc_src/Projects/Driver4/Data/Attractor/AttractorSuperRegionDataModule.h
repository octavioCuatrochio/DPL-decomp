// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_DATA_ATTRACTOR_ATTRACTORSUPERREGIONDATAMODULE_H
#define PROJECTS_DRIVER4_DATA_ATTRACTOR_ATTRACTORSUPERREGIONDATAMODULE_H

struct ModelAttractor {
	Base *m_attractor;
	uint16_t m_num_attractors;
	PI_HANDLE m_model_handle;
};

struct SuperRegionDataHeader {
	ModelAttractor *m_model_attractor;
	uint16_t m_num_model_attractors;
	uint16_t m_container_id;
	uint32_t m_combined_version;
	
	SuperRegionDataHeader& operator=();
	SuperRegionDataHeader();
	SuperRegionDataHeader();
	void Resolve();
};

struct AttractorSuperRegionDataModule : IChunkDataModule {
private:
	SuperRegionDataHeader *m_header;
	
public:
	AttractorSuperRegionDataModule& operator=();
	AttractorSuperRegionDataModule();
	/* vtable[6] */ virtual AttractorSuperRegionDataModule(AttractorSuperRegionDataModule*, int, void);
	AttractorSuperRegionDataModule();
private:
	/* vtable[1] */ virtual void RegisterData(CFileChunker *pFileChunker, uint32 nChunk);
	/* vtable[3] */ virtual void UnRegisterData();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
public:
	bool HasData();
	uint GetContainerId();
	bool GetModelAttractors(PI_MODEL_HANDLE model_handle, const_iterator_var &begin, const_iterator_var &end);
};

extern __vtbl_ptr_type AttractorSuperRegionDataModule virtual table[8];
extern CFactory<AttractorSuperRegionDataModule,EFactoryType_AttractorSuperRegionDataModule,ECageType_End> factory_AttractorSuperRegionDataModule;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IChunkDataModule virtual table[8];

ModelAttractor* attractor::ModelAttractor * __lower_bound<attractor::ModelAttractor *, PI_MATERIAL_HANDLE, int>(ModelAttractor *__first, ModelAttractor *__last, PI_MATERIAL_HANDLE &__val);
void AttractorSuperRegionDataModule::~AttractorSuperRegionDataModule(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<AttractorSuperRegionDataModule, AttractorSuperRegionDataModule>::Create();
void IChunkDataModule::~IChunkDataModule(int __in_chrg);
uint32_t unsigned int attractor::impl::GetCombinedVersion<void>();
void _GLOBAL_$I$__lower_bound__H3ZPQ29attractor14ModelAttractorZ18PI_MATERIAL_HANDLEZi_X01X01RCX11PX21_X01z__Projects_Driver4_Data_Attractor_AttractorSuperRegionDataModule.cppDyaaaa();

#endif // PROJECTS_DRIVER4_DATA_ATTRACTOR_ATTRACTORSUPERREGIONDATAMODULE_H
