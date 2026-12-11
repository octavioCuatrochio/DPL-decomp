// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_DATA_ATTRACTOR_ATTRACTORREGIONDATAMODULE_H
#define PROJECTS_DRIVER4_DATA_ATTRACTOR_ATTRACTORREGIONDATAMODULE_H

struct RegionDataHeader {
	Base **m_kd_tree;
	uint32_t m_num_kd_trees;
	RegionId m_region_id;
	float m_originX;
	float m_originZ;
	float m_sizeX;
	float m_sizeZ;
	uint32_t m_combined_version;
	
	RegionDataHeader& operator=();
	RegionDataHeader();
	RegionDataHeader();
	void Resolve();
	Base* Begin();
	Base* End();
	uint32_t NumAttractors();
};

struct AttractorRegionDataModule : IChunkDataModule {
private:
	RegionDataHeader *m_header;
	RegionDataHeader m_compatibility_header;
	
public:
	AttractorRegionDataModule& operator=();
	AttractorRegionDataModule();
	/* vtable[6] */ virtual AttractorRegionDataModule(AttractorRegionDataModule*, int, void);
	AttractorRegionDataModule();
private:
	/* vtable[1] */ virtual void RegisterData(CFileChunker *pFileChunker, uint32 nChunk);
	/* vtable[3] */ virtual void UnRegisterData();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
public:
	bool HasData();
	MAv4 GetOrigin();
	bool IsOverlap(MAv4ref point, float radius);
	void FindAttractors(Search &search, AccessorObjectBase &accessor);
};

typedef unsigned int AxisType;

struct const_iterator {
	uint8_t *m_iter;
	size_t m_size;
	EAttractorType m_type;
	
	const_iterator& operator=();
	const_iterator();
	const_iterator();
	const_iterator();
	Base& operator[]();
	Base* operator->();
	Base& operator*();
};

struct AccessorObjectBase {
	__vtbl_ptr_type *$vf20880;
	
	AccessorObjectBase& operator=();
	AccessorObjectBase();
	AccessorObjectBase();
	AxisType GetAxis();
	void SetAxis();
	float GetValue();
	/* vtable[1] */ virtual void AddResult();
};

extern __vtbl_ptr_type AttractorRegionDataModule virtual table[8];
extern CFactory<AttractorRegionDataModule,EFactoryType_AttractorRegionDataModule,ECageType_End> factory_AttractorRegionDataModule;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IChunkDataModule virtual table[8];

void void kdtree::impl::Find<2, attractor::const_iterator, attractor::AccessorObjectBase>(const_iterator first, const_iterator last, Search<2> &search, AccessorObjectBase &func);
void AttractorRegionDataModule::~AttractorRegionDataModule(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<AttractorRegionDataModule, AttractorRegionDataModule>::Create();
void IChunkDataModule::~IChunkDataModule(int __in_chrg);
uint32_t unsigned int attractor::impl::GetCombinedVersion<void>();
uint32_t unsigned int attractor::impl::GetSize<void>(uint32_t type);
void void kdtree::Find<2, attractor::const_iterator, attractor::AccessorObjectBase>(const_iterator first, const_iterator last, Search<2> &search, AccessorObjectBase &func);
void _GLOBAL_$I$Find__H3Ui2ZQ29attractor14const_iteratorZQ29attractor18AccessorObjectBase_Q26kdtree4implX11X11RCQ36kdtree4implt6Search1UiY01RX21_vz__Projects_Driver4_Data_Attractor_AttractorRegionDataModule.cppJMaaaa();

#endif // PROJECTS_DRIVER4_DATA_ATTRACTOR_ATTRACTORREGIONDATAMODULE_H
