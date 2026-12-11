// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_DATA_SCENEDATA_SCENEDATAMODULE_H
#define PROJECTS_DRIVER4_DATA_SCENEDATA_SCENEDATAMODULE_H

struct QuadTree {
	static uint32 MAX_LEVEL;
	static uint32 LIST_BASE_BITS;
	static uint32 LIST_LENGTH_BITS;
	static uint32 LIST_BASE_MASK;
	static uint32 LIST_LENGTH_MASK;
	static uint32 LIST_BASE_MAX;
	static uint32 LIST_LENGTH_MAX;
	static uint32 MAX_INSTANCES;
	static uint32 MAX_INSTANCES_PER_NODE;
private:
	union {
	private:
		Node *m_quad_tree;
		uint32 m_quad_tree_offset;
	};
	union {
	private:
		uint8 *m_instance;
		uint32 m_instance_offset;
	};
	uint32 m_num_nodes;
	uint32 m_num_instances;
	uint32 m_instance_size;
	MAreal m_region_size;
	MAreal m_minX;
	MAreal m_minZ;
	uint32 m_indexX;
	uint32 m_indexZ;
	
public:
	QuadTree& operator=();
	QuadTree();
	QuadTree();
	void Set();
	void Resolve();
	uint32 MaxIndexAtLevel();
	float CellSizeAtLevel();
	MAv4 GetOrigin();
	MAv4 GetCentre();
	MAv3 GetRelativePosition();
	MAv4 GetRelativePosition();
	uint32 IndexX();
	uint32 IndexZ();
	RegionId GetRegionId();
	bool IsRegion();
	bool IsRegion();
	bool PointIsInRegion();
	float GetRegionSize();
	uint32 GetNumInstances();
	void* GetInstance();
	void* GetInstance();
	Node* GetQuadTree();
	bool Intersects();
	bool ThisIntersects();
	bool ThisIntersects();
	bool ThisIntersects();
};

struct SceneDataModule : IChunkDataModule {
private:
	QuadTree *m_scene_data;
	
public:
	SceneDataModule& operator=();
	SceneDataModule();
	/* vtable[6] */ virtual SceneDataModule(SceneDataModule*, int, void);
	SceneDataModule();
	bool HasData();
	RegionId GetRegionId();
	QuadTree* GetSceneData();
	/* vtable[1] */ virtual void RegisterData(CFileChunker *pFileChunker, uint32 nChunk);
	/* vtable[3] */ virtual void UnRegisterData();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32_t GetChunkID();
};

extern __vtbl_ptr_type SceneDataModule virtual table[8];
extern CFactory<SceneDataModule,EFactoryType_SceneDataModule,ECageType_End> factory_SceneDataModule;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IChunkDataModule virtual table[8];

void SceneDataModule::~SceneDataModule(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<SceneDataModule, SceneDataModule>::Create();
void IChunkDataModule::~IChunkDataModule(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Data_SceneData_SceneDataModule.cpp2Maaaa();

#endif // PROJECTS_DRIVER4_DATA_SCENEDATA_SCENEDATAMODULE_H
