// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_DATA_PROJECTEDMESHES_PROJECTEDMESHDATA_H
#define PROJECTS_DRIVER4_DATA_PROJECTEDMESHES_PROJECTEDMESHDATA_H

// warning: multiple differing types with the same name (size not equal)
struct SDataHeader {
	RegionId m_region_id;
	uint32_t m_num_models;
};

struct SCompressedVert {
	int8_t m_x;
	int8_t m_y;
	int8_t m_z;
};

struct SCompressedTri {
	unsigned char m_vert_indices[3];
};

struct ProjectedMeshDataModule : IChunkDataModule {
private:
	uint8_t *m_pChunkData;
	SDataHeader *m_pDataHeader;
	uint32_t *m_pModelOffsets;
	uint32_t *m_pModels;
	
public:
	ProjectedMeshDataModule& operator=();
	ProjectedMeshDataModule();
	/* vtable[6] */ virtual ProjectedMeshDataModule(ProjectedMeshDataModule*, int, void);
	ProjectedMeshDataModule();
	bool IsMeshPresent(uint32_t uiModelNum);
	bool HasData();
	RegionId GetRegionId();
	uint32_t GetNumModels();
	uint32_t GetNumVerts(uint32_t uiModelNum);
	uint32_t GetNumFaces(uint32_t uiModelNum);
	float GetYOffset(uint32_t uiModelNum);
	SCompressedTri* GetFace(uint32_t uiModelNum, uint32_t uiFaceNum);
	SCompressedVert* GetVert(uint32_t uiModelNum, uint32_t uiVertNum);
	/* vtable[1] */ virtual void RegisterData(CFileChunker *pFileChunker, uint32_t nChunk);
	/* vtable[3] */ virtual void UnRegisterData();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32_t GetChunkID();
};

struct CAutoPtr<ProjectedMeshDataModule,int> {
	ProjectedMeshDataModule *m_pPointer;
	
	CAutoPtr<ProjectedMeshDataModule,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ProjectedMeshDataModule,int>& operator=();
	ProjectedMeshDataModule* operator->();
	ProjectedMeshDataModule* operator ProjectedMeshDataModule *();
	bool operator<();
};

struct fixed_vector<hamster::CAutoPtr<ProjectedMeshDataModule,int>,9,ri::fuz_container_failure_policy> {
private:
	a4 m_array[9];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<ProjectedMeshDataModule,int>,9,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<ProjectedMeshDataModule,int>& at();
	CAutoPtr<ProjectedMeshDataModule,int>& at();
	CAutoPtr<ProjectedMeshDataModule,int>& operator[]();
	CAutoPtr<ProjectedMeshDataModule,int>& operator[]();
	CAutoPtr<ProjectedMeshDataModule,int>* begin();
	CAutoPtr<ProjectedMeshDataModule,int>* begin();
	CAutoPtr<ProjectedMeshDataModule,int>* end();
	CAutoPtr<ProjectedMeshDataModule,int>* end();
	reverse_iterator<hamster::CAutoPtr<ProjectedMeshDataModule,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<ProjectedMeshDataModule,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<ProjectedMeshDataModule,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<ProjectedMeshDataModule,int> *> rend();
	CAutoPtr<ProjectedMeshDataModule,int>& front();
	CAutoPtr<ProjectedMeshDataModule,int>& front();
	CAutoPtr<ProjectedMeshDataModule,int>& back();
	CAutoPtr<ProjectedMeshDataModule,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<ProjectedMeshDataModule,int>,9,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<ProjectedMeshDataModule,int>* erase();
	CAutoPtr<ProjectedMeshDataModule,int>* erase();
	void clear();
	CAutoPtr<ProjectedMeshDataModule,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<ProjectedMeshDataModule,int>* typed_array();
	CAutoPtr<ProjectedMeshDataModule,int>* typed_array();
	CAutoPtr<ProjectedMeshDataModule,int>* indexed_pointer();
	CAutoPtr<ProjectedMeshDataModule,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct DataManagerBase<ProjectedMeshDataModule,9,EFactoryType_ProjectedMeshDataModule> : IChunkDataManager {
protected:
	fixed_vector<hamster::CAutoPtr<ProjectedMeshDataModule,int>,9,ri::fuz_container_failure_policy> m_module;
	
public:
	DataManagerBase<ProjectedMeshDataModule,9,EFactoryType_ProjectedMeshDataModule>& operator=();
	DataManagerBase();
	DataManagerBase();
	/* vtable[1] */ virtual DataManagerBase(DataManagerBase<ProjectedMeshDataModule,9,EFactoryType_ProjectedMeshDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
};

struct ProjectedMeshDataManager : DataManagerBase<ProjectedMeshDataModule,9,EFactoryType_ProjectedMeshDataModule> {
	ProjectedMeshDataManager& operator=();
	ProjectedMeshDataManager();
	ProjectedMeshDataManager();
	/* vtable[1] */ virtual ProjectedMeshDataManager(ProjectedMeshDataManager*, int, void);
	CAutoPtr<ProjectedMeshDataModule,int> GetRegionData(RegionId RegionID);
};

extern __vtbl_ptr_type ProjectedMeshDataModule virtual table[8];
extern CFactory<ProjectedMeshDataModule,EFactoryType_ProjectedMeshDataModule,ECageType_End> factory_projectedmeshdatamodule;
extern CSingleton<ProjectedMeshDataManager,ESingletonType_ProjectedMeshDataManager,ECageType_End> singleton_projectedmeshdatamanager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type ProjectedMeshDataManager virtual table[7];
extern __vtbl_ptr_type IChunkDataModule virtual table[8];
extern __vtbl_ptr_type IInterface virtual table[3];

void ProjectedMeshDataModule::~ProjectedMeshDataModule(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<ProjectedMeshDataModule, ProjectedMeshDataModule>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<ProjectedMeshDataManager, ProjectedMeshDataManager>::Create();
CAutoPtr<IChunkDataModule,int> DataManagerBase<ProjectedMeshDataModule, 9, 56>::CreateModule();
CAutoPtr<ProjectedMeshDataModule,int>* hamster::CAutoPtr<ProjectedMeshDataModule, int> * find<hamster::CAutoPtr<ProjectedMeshDataModule, int> *, hamster::CAutoPtr<IChunkDataModule, int> >(CAutoPtr<ProjectedMeshDataModule,int> *__first, CAutoPtr<ProjectedMeshDataModule,int> *__last, CAutoPtr<IChunkDataModule,int> &__val);
void DataManagerBase<ProjectedMeshDataModule, 9, 56>::DeleteModule(CAutoPtr<IChunkDataModule,int> &module);
void IChunkDataModule::~IChunkDataModule(int __in_chrg);
void ProjectedMeshDataManager::~ProjectedMeshDataManager(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Data_ProjectedMeshes_ProjectedMeshData.cppwOaaaa();

#endif // PROJECTS_DRIVER4_DATA_PROJECTEDMESHES_PROJECTEDMESHDATA_H
