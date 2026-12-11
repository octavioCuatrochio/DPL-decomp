// STATUS: NOT STARTED

#include "ProjectedMeshData.h"

struct SCompressedGeometryHeader {
	uint32_t m_num_triangles;
	uint32_t m_num_vertices;
	MAreal m_y_axis_offset;
};

struct SHamsterObject_OnHeap<ProjectedMeshDataModule,hamster::EFactoryType,EFactoryType_ProjectedMeshDataModule,ProjectedMeshDataModule> {
	SHamsterObject_OnHeap<ProjectedMeshDataModule,hamster::EFactoryType,EFactoryType_ProjectedMeshDataModule,ProjectedMeshDataModule>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<ProjectedMeshDataModule,hamster::EFactoryType,EFactoryType_ProjectedMeshDataModule,ProjectedMeshDataModule>,hamster::SHamsterObject_InCage<ProjectedMeshDataModule,hamster::EFactoryType,EFactoryType_ProjectedMeshDataModule,ProjectedMeshDataModule,ECageType_End> > : SHamsterObject_OnHeap<ProjectedMeshDataModule,hamster::EFactoryType,EFactoryType_ProjectedMeshDataModule,ProjectedMeshDataModule> {
};

struct CHamsterObject<ProjectedMeshDataModule,hamster::EFactoryType,EFactoryType_ProjectedMeshDataModule,ProjectedMeshDataModule,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<ProjectedMeshDataModule,hamster::EFactoryType,EFactoryType_ProjectedMeshDataModule,ProjectedMeshDataModule>,hamster::SHamsterObject_InCage<ProjectedMeshDataModule,hamster::EFactoryType,EFactoryType_ProjectedMeshDataModule,ProjectedMeshDataModule,ECageType_End> > {
};

struct CFactory<ProjectedMeshDataModule,EFactoryType_ProjectedMeshDataModule,ECageType_End> : CHamsterObject<ProjectedMeshDataModule,hamster::EFactoryType,EFactoryType_ProjectedMeshDataModule,ProjectedMeshDataModule,ECageType_End> {
};

struct SHamsterObject_OnHeap<ProjectedMeshDataManager,hamster::ESingletonType,ESingletonType_ProjectedMeshDataManager,ProjectedMeshDataManager> {
	SHamsterObject_OnHeap<ProjectedMeshDataManager,hamster::ESingletonType,ESingletonType_ProjectedMeshDataManager,ProjectedMeshDataManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<ProjectedMeshDataManager,hamster::ESingletonType,ESingletonType_ProjectedMeshDataManager,ProjectedMeshDataManager>,hamster::SHamsterObject_InCage<ProjectedMeshDataManager,hamster::ESingletonType,ESingletonType_ProjectedMeshDataManager,ProjectedMeshDataManager,ECageType_End> > : SHamsterObject_OnHeap<ProjectedMeshDataManager,hamster::ESingletonType,ESingletonType_ProjectedMeshDataManager,ProjectedMeshDataManager> {
};

struct CHamsterObject<ProjectedMeshDataManager,hamster::ESingletonType,ESingletonType_ProjectedMeshDataManager,ProjectedMeshDataManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<ProjectedMeshDataManager,hamster::ESingletonType,ESingletonType_ProjectedMeshDataManager,ProjectedMeshDataManager>,hamster::SHamsterObject_InCage<ProjectedMeshDataManager,hamster::ESingletonType,ESingletonType_ProjectedMeshDataManager,ProjectedMeshDataManager,ECageType_End> > {
};

struct CSingleton<ProjectedMeshDataManager,ESingletonType_ProjectedMeshDataManager,ECageType_End> : CHamsterObject<ProjectedMeshDataManager,hamster::ESingletonType,ESingletonType_ProjectedMeshDataManager,ProjectedMeshDataManager,ECageType_End> {
};

__vtbl_ptr_type ProjectedMeshDataModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ProjectedMeshDataModule::RegisterData,
		/* .__delta2 = */ 24232
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataModule::RegisterData,
		/* .__delta2 = */ -28840
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ProjectedMeshDataModule::UnRegisterData,
		/* .__delta2 = */ 24312
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ProjectedMeshDataModule::AreYouDoneYet,
		/* .__delta2 = */ -16952
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ProjectedMeshDataModule::GetChunkID,
		/* .__delta2 = */ -16944
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ProjectedMeshDataModule::~ProjectedMeshDataModule,
		/* .__delta2 = */ -17032
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<ProjectedMeshDataModule,EFactoryType_ProjectedMeshDataModule,ECageType_End> factory_projectedmeshdatamodule;
CSingleton<ProjectedMeshDataManager,ESingletonType_ProjectedMeshDataManager,ECageType_End> singleton_projectedmeshdatamanager;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type ProjectedMeshDataManager virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ProjectedMeshDataManager::~ProjectedMeshDataManager,
		/* .__delta2 = */ -16192
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &DataManagerBase<ProjectedMeshDataModule, 9, 56>::CreateModule,
		/* .__delta2 = */ -16816
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &DataManagerBase<ProjectedMeshDataModule, 9, 56>::DeleteModule,
		/* .__delta2 = */ -16488
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataManager::ModuleActive,
		/* .__delta2 = */ -31024
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataManager::ModuleInactive,
		/* .__delta2 = */ -31016
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IChunkDataModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataModule::RegisterData,
		/* .__delta2 = */ -28840
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataModule::~IChunkDataModule,
		/* .__delta2 = */ -28008
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void IChunkDataModule::RegisterData() {}

void ProjectedMeshDataModule::~ProjectedMeshDataModule(int __in_chrg) {
	IChunkDataModule *this;
	SDataModule *this;
}

ProjectedMeshDataModule* ProjectedMeshDataModule::ProjectedMeshDataModule() {
	IChunkDataModule *this;
}

bool ProjectedMeshDataModule::HasData() {}

RegionId ProjectedMeshDataModule::GetRegionId() {}

uint32_t ProjectedMeshDataModule::GetNumModels() {}

bool ProjectedMeshDataModule::AreYouDoneYet() {}

uint32_t ProjectedMeshDataModule::GetChunkID() {}

bool ProjectedMeshDataModule::IsMeshPresent(uint32_t uiModelNum) {}

float ProjectedMeshDataModule::GetYOffset(uint32_t uiModelNum) {
	SCompressedGeometryHeader *pModelData;
}

uint32_t ProjectedMeshDataModule::GetNumVerts(uint32_t uiModelNum) {
	SCompressedGeometryHeader *pModelData;
}

uint32_t ProjectedMeshDataModule::GetNumFaces(uint32_t uiModelNum) {
	SCompressedGeometryHeader *pModelData;
}

SCompressedTri* ProjectedMeshDataModule::GetFace(uint32_t uiModelNum, uint32_t uiFaceNum) {
	SCompressedGeometryHeader *pModelData;
	SCompressedTri *pTriangleData;
}

SCompressedVert* ProjectedMeshDataModule::GetVert(uint32_t uiModelNum, uint32_t uiVertNum) {
	SCompressedGeometryHeader *pModelData;
	SCompressedTri *pTriangleData;
	SCompressedVert *pVertexData;
}

void ProjectedMeshDataModule::RegisterData(CFileChunker *pFileChunker, uint32_t nChunk) {}

void ProjectedMeshDataModule::UnRegisterData() {}

CAutoPtr<ProjectedMeshDataModule,int> ProjectedMeshDataManager::GetRegionData(RegionId RegionID) {
	CAutoPtr<ProjectedMeshDataModule,int> *i;
	size_t index;
	CAutoPtr<ProjectedMeshDataModule,int> *this;
	CAutoPtr<ProjectedMeshDataModule,int> *this;
}

creator_function_return_type hamster::CHamsterObjectCreator<ProjectedMeshDataModule, ProjectedMeshDataModule>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<ProjectedMeshDataManager, ProjectedMeshDataManager>::Create() {}

CAutoPtr<IChunkDataModule,int> DataManagerBase<ProjectedMeshDataModule, 9, 56>::CreateModule() {
	creator_function_return_type p;
	fixed_vector<hamster::CAutoPtr<ProjectedMeshDataModule,int>,9,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ProjectedMeshDataModule,int>,9,ri::fuz_container_failure_policy> *this;
	size_t index;
}

CAutoPtr<ProjectedMeshDataModule,int>* hamster::CAutoPtr<ProjectedMeshDataModule, int> * find<hamster::CAutoPtr<ProjectedMeshDataModule, int> *, hamster::CAutoPtr<IChunkDataModule, int> >(CAutoPtr<ProjectedMeshDataModule,int> *__first, CAutoPtr<ProjectedMeshDataModule,int> *__last, CAutoPtr<IChunkDataModule,int> &__val) {
	ptrdiff_t __trip_count;
	CAutoPtr<ProjectedMeshDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<ProjectedMeshDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<ProjectedMeshDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<ProjectedMeshDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<ProjectedMeshDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<ProjectedMeshDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<ProjectedMeshDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
}

void DataManagerBase<ProjectedMeshDataModule, 9, 56>::DeleteModule(CAutoPtr<IChunkDataModule,int> &module) {
	fixed_vector<hamster::CAutoPtr<ProjectedMeshDataModule,int>,9,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ProjectedMeshDataModule,int>,9,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IChunkDataModule,int> &__val;
	size_t index;
	CAutoPtr<ProjectedMeshDataModule,int> *from;
	size_t size;
	CAutoPtr<IChunkDataModule,int> &rpiObject;
	CAutoPtr<IChunkDataModule,int> &r;
	IChunkDataModule *pPointer;
	ECageType eCage;
	ECageType eCage;
	IChunkDataModule *ptr;
}

void IChunkDataManager::ModuleActive() {}

void IChunkDataManager::ModuleInactive() {}

void IChunkDataModule::~IChunkDataModule(int __in_chrg) {
	SDataModule *this;
}

void ProjectedMeshDataManager::~ProjectedMeshDataManager(int __in_chrg) {
	DataManagerBase<ProjectedMeshDataModule,9,EFactoryType_ProjectedMeshDataModule> *this;
	int __in_chrg;
	size_t size;
	int __in_chrg;
	IChunkDataManager *this;
	IInterface *this;
	int __in_chrg;
}

void _GLOBAL_$I$z__Projects_Driver4_Data_ProjectedMeshes_ProjectedMeshData.cppwOaaaa() {}
