// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_DATA_PHYSICS_REGIONPHYSICSDATA_H
#define PROJECTS_DRIVER4_DATA_PHYSICS_REGIONPHYSICSDATA_H

typedef struct {
private:
	PHmodelReference m_collision_model_ref;
	PHushort m_graphic_instance_ref;
	
public:
	PHstaticObject& operator=();
	PHstaticObject();
	PHstaticObject();
	PHstaticObject();
	PHmodelReference GetCollisionModelRef();
	PHushort GetGraphicInstanceRef();
} PHstaticObject;

typedef unsigned int PHuint;
typedef MAv4 PHv4;

struct BPstaticsHeader {
	union {
		BPstatics *m_PhysicsBPstatics;
		PHuint m_PhysicsBPstaticsOffset;
	};
	PHuint m_PhysicsBPstaticsSize;
	union {
		BPstatics *m_NonPhysicsBPstatics;
		PHuint m_NonPhysicsBPstaticsOffset;
	};
	PHuint m_NonPhysicsBPstaticsSize;
	
	BPstaticsHeader& operator=();
	BPstaticsHeader();
	BPstaticsHeader();
	void Resolve();
};

struct BPNode {
	BPSubList m_instance_sublist;
	PHushort m_level;
	PHushort m_indexX;
	PHushort m_indexZ;
	short unsigned int m_quad[4];
};

// warning: multiple differing types with the same name (type name not equal)
typedef struct {
private:
	union {
	private:
		BPNode *m_pStaticsQuadTree;
		PHint m_iStaticsQuadTreeOffset;
	};
	PHint m_iNumNodes;
	union {
	private:
		PHstaticObject *m_pStaticInstance;
		PHint m_iStaticInstanceOffset;
	};
	PHint m_iNumStatics;
	PHreal m_RegionSize;
	PHreal m_MinX;
	PHreal m_MinZ;
	PHint m_IndexX;
	PHint m_IndexZ;
	PHint m_WorldEdgeLength;
	
public:
	BPstatics& operator=();
	BPstatics();
	BPstatics();
	void Resolve();
	PHuint GetNumNodes();
	PHreal GetRegionSize();
	PHreal GetOriginX();
	PHreal GetOriginZ();
	PHint MaxIndexAtLevel();
	float CellSizeAtLevel();
	PHv4 GetOrigin();
	PHv3 GetRelativePosition();
	PHv4 GetRelativePosition();
	PHint WorldEdgeLength();
	RegionId GetRegionId();
	PHuint IndexX();
	PHuint IndexZ();
	PHint IsRegion();
	PHint PointIsInRegion();
	PHuint GetNumInstances();
	PHstaticObject* GetStaticInstance();
	PHstaticObject* GetStaticInstance();
	BPNode* GetQuadTree();
	void SetChildOrder();
	void SetChildOrder();
	bool ThisIntersects();
	bool ThisIntersects();
	bool ThisIntersects();
} BPstatics;

struct RegionPhysicsDataModule : IChunkDataModule {
private:
	BPstaticsHeader *m_physics;
	
public:
	RegionPhysicsDataModule& operator=();
	RegionPhysicsDataModule();
	/* vtable[6] */ virtual RegionPhysicsDataModule(RegionPhysicsDataModule*, int, void);
	RegionPhysicsDataModule();
	bool HasData();
	RegionId GetRegionId();
	BPstatics* GetBroadphaseData();
private:
	/* vtable[1] */ virtual void RegisterData(CFileChunker *pFileChunker, uint32 nChunk);
	/* vtable[3] */ virtual void UnRegisterData();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32_t GetChunkID();
};

struct CAutoPtr<RegionPhysicsDataModule,int> {
	RegionPhysicsDataModule *m_pPointer;
	
	CAutoPtr<RegionPhysicsDataModule,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<RegionPhysicsDataModule,int>& operator=();
	RegionPhysicsDataModule* operator->();
	RegionPhysicsDataModule* operator RegionPhysicsDataModule *();
	bool operator<();
};

extern __vtbl_ptr_type RegionPhysicsDataModule virtual table[8];
extern CFactory<RegionPhysicsDataModule,EFactoryType_RegionPhysicsDataModule,ECageType_End> factory_RegionPhysicsDataModule;
extern CSingleton<RegionPhysicsDataManager,ESingletonType_RegionPhysicsDataManager,ECageType_End> singleton_RegionPhysicsDataManager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type RegionPhysicsDataManager virtual table[7];
extern __vtbl_ptr_type IChunkDataModule virtual table[8];
extern __vtbl_ptr_type IInterface virtual table[3];

void RegionPhysicsDataModule::~RegionPhysicsDataModule(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<RegionPhysicsDataModule, RegionPhysicsDataModule>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<RegionPhysicsDataManager, RegionPhysicsDataManager>::Create();
CAutoPtr<IChunkDataModule,int> DataManagerBase<RegionPhysicsDataModule, 14, 46>::CreateModule();
CAutoPtr<RegionPhysicsDataModule,int>* hamster::CAutoPtr<RegionPhysicsDataModule, int> * find<hamster::CAutoPtr<RegionPhysicsDataModule, int> *, hamster::CAutoPtr<IChunkDataModule, int> >(CAutoPtr<RegionPhysicsDataModule,int> *__first, CAutoPtr<RegionPhysicsDataModule,int> *__last, CAutoPtr<IChunkDataModule,int> &__val);
void DataManagerBase<RegionPhysicsDataModule, 14, 46>::DeleteModule(CAutoPtr<IChunkDataModule,int> &module);
void IChunkDataModule::~IChunkDataModule(int __in_chrg);
void RegionPhysicsDataManager::~RegionPhysicsDataManager(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Data_Physics_RegionPhysicsData.cppfMaaaa();

#endif // PROJECTS_DRIVER4_DATA_PHYSICS_REGIONPHYSICSDATA_H
