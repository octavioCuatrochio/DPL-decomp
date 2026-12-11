// STATUS: NOT STARTED

#include "ProjectedMeshManager.h"

struct ProjectedMeshInserter : ICollector {
	Base **m_array;
	uint m_num_elements;
	uint m_max_elements;
	EAttractorType m_attractortype;
	Region *m_cur_region;
	MAv4 m_search_centre;
	
	ProjectedMeshInserter& operator=();
	ProjectedMeshInserter();
	/* vtable[1] */ virtual ProjectedMeshInserter(ProjectedMeshInserter*, int, void);
	ProjectedMeshInserter();
	/* vtable[2] */ virtual void AddResult(Base &attractor);
private:
	bool IsFull();
	void AddNearestAttractor(Base &attractor);
};

struct SHamsterObject_OnHeap<CProjectedMeshManager,hamster::ESingletonType,ESingletonType_ProjectedMeshManager,CProjectedMeshManager> {
	SHamsterObject_OnHeap<CProjectedMeshManager,hamster::ESingletonType,ESingletonType_ProjectedMeshManager,CProjectedMeshManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CProjectedMeshManager,hamster::ESingletonType,ESingletonType_ProjectedMeshManager,CProjectedMeshManager>,hamster::SHamsterObject_InCage<CProjectedMeshManager,hamster::ESingletonType,ESingletonType_ProjectedMeshManager,CProjectedMeshManager,ECageType_End> > : SHamsterObject_OnHeap<CProjectedMeshManager,hamster::ESingletonType,ESingletonType_ProjectedMeshManager,CProjectedMeshManager> {
};

struct CHamsterObject<CProjectedMeshManager,hamster::ESingletonType,ESingletonType_ProjectedMeshManager,CProjectedMeshManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CProjectedMeshManager,hamster::ESingletonType,ESingletonType_ProjectedMeshManager,CProjectedMeshManager>,hamster::SHamsterObject_InCage<CProjectedMeshManager,hamster::ESingletonType,ESingletonType_ProjectedMeshManager,CProjectedMeshManager,ECageType_End> > {
};

struct CSingleton<CProjectedMeshManager,ESingletonType_ProjectedMeshManager,ECageType_End> : CHamsterObject<CProjectedMeshManager,hamster::ESingletonType,ESingletonType_ProjectedMeshManager,CProjectedMeshManager,ECageType_End> {
};

__vtbl_ptr_type ProjectedMeshInserter virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ProjectedMeshInserter::~ProjectedMeshInserter,
		/* .__delta2 = */ -272
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ProjectedMeshInserter::AddResult,
		/* .__delta2 = */ -224
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CProjectedMeshManager virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CProjectedMeshManager::~CProjectedMeshManager,
		/* .__delta2 = */ 19888
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CProjectedMeshManager::Draw,
		/* .__delta2 = */ 24544
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type attractor::AccessorObject<attractor::pred::AlwaysTrue> virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::AccessorObject<attractor::pred::AlwaysTrue>::AddResult,
		/* .__delta2 = */ -3864
	},
	/* [2] = */ {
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

CSingleton<CProjectedMeshManager,ESingletonType_ProjectedMeshManager,ECageType_End> singleton_projectedmeshmanager;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CProjectedMeshManager::~CProjectedMeshManager(int __in_chrg) {
	CAutoPtr<IRuntimeModelModule,int> *this;
	CAutoPtr<IRuntimeModelModule,int> *this;
	CAutoPtr<IRuntimeModelModule,int> *this;
	IDrawToRuntimeModelModule *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

CAutoPtr<CProjectedMeshManager,int> CProjectedMeshManager::Initialise() {
	CProjectedMeshManager *pToCopy;
	CProjectedMeshManager *from;
	CProjectedMeshManager *p;
	IDrawToRuntimeModelModule *from;
	uint128_t t1;
	uint128_t t2;
	CProjectedMeshManager *pToCopy;
	CProjectedMeshManager *from;
	CProjectedMeshManager *p;
	CProjectedMeshManager *from;
}

void CProjectedMeshManager::DrawLitMeshes(CViewport *piViewport, CAutoPtr<IRuntimeModelModule,int> piRTModel, uint uiSubstanceNum) {
	sRTLitInstanceLighting QuadLighting;
	MAm4 m4Transform;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	CViewport *pToCopy;
	CViewport *from;
	CViewport *p;
	CViewport *from;
}

uint CProjectedMeshManager::StepMeshes(CViewport *piViewport, CAutoPtr<IRuntimeModelModule,int> piRTModel, EAttractorType EnumAttractorType, float fMaxOpacity) {
	SStripVertexPNTC *pRTVerts;
	uint uiRTModelVertexIndex;
	Search ProgressiveMeshSearch;
	uint uiMaxNumAttractors;
	Base *pAttractors[30];
	ProjectedMeshInserter AttractorInserter;
	EAttractorType type;
	uint max_elements;
	EAttractorType attractortype;
	AccessorObject<attractor::pred::AlwaysTrue> accessor;
	uint uiAttractor;
	uint uiMeshIndex;
	RegionId Region;
	MAv4 v4AttractorPos;
	CAutoPtr<ProjectedMeshDataModule,int> pProjectedMeshModule;
	float fMeshOpacity;
	float fYOffset;
	float fLightAttenuation;
	float fUVIncrement;
	float fUVRange;
	uint uiNumFaces;
	uint128_t t1;
	uint128_t t2;
	Base &rhs;
	Base &rhs;
	uint uiCurFace;
	SCompressedVert *pCurVert;
}

uint CProjectedMeshManager::StepStreetLightFlareMeshes(float fMaxOpacity, float fSizeXModifier, float fSizeYModifier) {
	SStripVertexPNTC *pStreetLightRTVerts;
	uint uiRTStreetLightFlareVertex;
	Search ProgressiveMeshSearch;
	uint uiMaxNumAttractors;
	Base *pAttractors[126];
	ProjectedMeshInserter AttractorInserter;
	uint max_elements;
	AccessorObject<attractor::pred::AlwaysTrue> accessor;
	uint uiAttractor;
	float fMeshOpacity;
	MAm4 m4Transform;
	float fPercent;
	Base &rhs;
	MAreal result;
	MAreal s;
	MAreal s;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
}

bool CProjectedMeshManager::IsMeshVisible(CViewport *piViewport, ProjectedMeshDataModule *pProjectedMeshModule, uint uiMeshIndex, MAv4 v4MeshPos, DebugBox *pDebugBox, MAv4 *pDebugBoxColour) {
	float fLowX;
	float fLowY;
	float fLowZ;
	float fHighX;
	float fHighY;
	float fHighZ;
	float fYOffset;
	uint uiNumFaces;
	buffer<ri_detail::type_traits::type_with_alignment::impl<16>::type,128> v4Box;
	uint uiCurFace;
	SCompressedVert *pCurVert;
	float fX;
	float fY;
	float fZ;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t2;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
}

bool CProjectedMeshManager::IsTimeToUpdate() {
	MAreal result;
	float fCurrentSeconds;
}

creator_function_return_type hamster::CHamsterObjectCreator<CProjectedMeshManager, CProjectedMeshManager>::Create() {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void ProjectedMeshInserter::~ProjectedMeshInserter(int __in_chrg) {
	ICollector *this;
	IInterface *this;
}

void ProjectedMeshInserter::AddResult(Base &attractor) {
	Base &rhs;
	Region *this;
}

CProjectedMeshManager* CProjectedMeshManager::CProjectedMeshManager() {
	IDrawToRuntimeModelModule *this;
	IInterface *this;
}

void CProjectedMeshManager::Step(CLifeMood *pLifeMood) {
	SRealWorldTimeInfo *this;
}

void CProjectedMeshManager::Draw(CViewport *piViewport) {}

void CProjectedMeshManager::Draw(CAutoPtr<const IRuntimeModelModule,int> piModelContainer) {}

void CProjectedMeshManager::DrawUnlitMeshes(CViewport *piViewport, CAutoPtr<IRuntimeModelModule,int> piRTModel, uint uiSubstanceNum) {
	MAm4 m4Transform;
	CViewport *pToCopy;
	CViewport *from;
	CViewport *p;
	CViewport *from;
}

void CProjectedMeshManager::GetTextureFixUpValues(Base *pAttractor, EAttractorType EnumAttractorType, float &fUVRange, float &fUVIncrement) {
	Base &rhs;
}

float CProjectedMeshManager::GetMeshOpacity(MAv4ref v4CameraPos, MAv4ref v4AttractorPos, float fAttractorSearchDist, float fMaxOpacity) {
	float fMeshOpacity;
	MAv4 v4Dir;
	float fDist;
	float fAlphaFadeInDist;
	MAreal result;
	float fDifference;
	float fPercentage;
}

float CProjectedMeshManager::GetLightAttenuation(float fYOffset) {
	float fMaxLightRange;
	float fLightAttenuation;
}

void CProjectedMeshManager::CreateFlareVert(SStripVertexPNTC *pRTVerts, uint uiRTVertIndex, MAm4ref m4Transform, float fSizeXModifier, float fSizeYModifier, float fSizeZModifier, float fX, float fY, float fZ, float fAlpha, float fU, float fV) {
	float fV;
	MAv4 v4Pos;
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
}

void attractor::AccessorObject<attractor::pred::AlwaysTrue>::AddResult(Base &attractor, float distSq) {}

bool ProjectedMeshInserter::IsFull() {}

void ProjectedMeshInserter::AddNearestAttractor(Base &attractor) {
	MAreal fNewDist;
	int32_t iIndex;
	MAreal result;
	uint32_t uiCurElement;
	MAreal result;
}

void _GLOBAL_$I$z__Projects_Driver4_Sfx_ProjectedMeshManager.cppbCaaaa() {}
