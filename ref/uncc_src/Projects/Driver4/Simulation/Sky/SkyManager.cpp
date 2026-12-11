// STATUS: NOT STARTED

#include "SkyManager.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb13249;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct SHamsterObject_OnHeap<CSkyManager,hamster::ESingletonType,ESingletonType_SkyManager,CSkyManager> {
	SHamsterObject_OnHeap<CSkyManager,hamster::ESingletonType,ESingletonType_SkyManager,CSkyManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CSkyManager,hamster::ESingletonType,ESingletonType_SkyManager,CSkyManager>,hamster::SHamsterObject_InCage<CSkyManager,hamster::ESingletonType,ESingletonType_SkyManager,CSkyManager,ECageType_End> > : SHamsterObject_OnHeap<CSkyManager,hamster::ESingletonType,ESingletonType_SkyManager,CSkyManager> {
};

struct CHamsterObject<CSkyManager,hamster::ESingletonType,ESingletonType_SkyManager,CSkyManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CSkyManager,hamster::ESingletonType,ESingletonType_SkyManager,CSkyManager>,hamster::SHamsterObject_InCage<CSkyManager,hamster::ESingletonType,ESingletonType_SkyManager,CSkyManager,ECageType_End> > {
};

struct CSingleton<CSkyManager,ESingletonType_SkyManager,ECageType_End> : CHamsterObject<CSkyManager,hamster::ESingletonType,ESingletonType_SkyManager,CSkyManager,ECageType_End> {
};

float g_fSkyLightning;
void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type CSkyManager::IChunkDataModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CSkyManager::RegisterData,
		/* .__delta2 = */ 10632
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataModule::RegisterData,
		/* .__delta2 = */ -28840
	},
	/* [3] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CSkyManager::UnRegisterData,
		/* .__delta2 = */ 6208
	},
	/* [4] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::AreYouDoneYet,
		/* .__delta2 = */ -72
	},
	/* [5] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::GetChunkID,
		/* .__delta2 = */ -17408
	},
	/* [6] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CSkyManager::~CSkyManager,
		/* .__delta2 = */ 464
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CSkyManager virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSkyManager::~CSkyManager,
		/* .__delta2 = */ 464
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::CreateModule,
		/* .__delta2 = */ -17392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::DeleteModule,
		/* .__delta2 = */ -17376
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

static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
CSingleton<CSkyManager,ESingletonType_SkyManager,ECageType_End> singleton_skymanager;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

CSkyManager* CSkyManager::CSkyManager(int __in_chrg) {
	IChunkDataReceiverTemplate<IChunkDataModule> *this;
	IChunkDataManager *this;
	IInterface *this;
}

void CSkyManager::~CSkyManager(int __in_chrg) {
	size_t size;
	size_t size;
	size_t size;
	IChunkDataReceiverTemplate<IChunkDataModule> *this;
	IChunkDataManager *this;
	IInterface *this;
}

CAutoPtr<CSkyManager,int> CSkyManager::Initialise() {
	uint128_t t1;
	uint128_t t2;
	CSkyManager *pToCopy;
	CSkyManager *from;
	CSkyManager *p;
	CSkyManager *from;
}

void CSkyManager::Draw(CViewport *piViewport) {
	float fSkyStepRate;
	float fStepFraction;
}

void CSkyManager::StepSkyDomeMood(uint uiColourSet1, uint uiColourSet2, float fBlendFactor) {
	SkyVertPos *pColourSet1;
	SkyVertPos *pColourSet2;
	SStripVertexPNTC *pRTVerts;
	uint uiCurVert;
}

void CSkyManager::StepClouds(CLifeMood *pLifeMood) {
	float fClippingSafetyBoundary;
}

void CSkyManager::StepSkyObject(MAm4 &m4TransformRef, MAm4 &m4PrevTransformRef, MAv4 &v4Colour, MAv4 &v4PrevColour, float &fSizeModifier, float &fPrevSizeModifier, CLifeMood *pLifeMood, MAv4 v4MoodColour, float fDisplaySphereRadius, float fMoodSizeModifier) {
	MAv4 v4SunAndMoonSphereCentre;
	MAm4 m4ObjToWorldTransform;
	MAreal result;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
}

void CSkyManager::UpdateCloudVerts(float fStepFraction) {
	SStripVertexPNTC *pRTVerts;
	uint uiCurCloudInst;
	CloudQuad *pOrigCloud;
	MAm4 m4Transform;
	MAv4 v4Colour;
	fixed_vector<CloudQuadInstance,34,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<CloudQuadInstance,34,ri::fuz_container_failure_policy> *this;
	MAreal t;
	MAreal t;
	MAint dummy;
	uint uiCurVert;
	uint uiVertexIndex;
	MAv4 v4WorldPos;
	MAv4 *this;
	MAv4 *this;
}

void CSkyManager::UpdateSkyObjectVerts(CAutoPtr<IRuntimeModelModule,int> pModel, CloudQuadInstance *pObject, MAm4ref m4PrevTransformRef, MAm4ref m4TransformRef, MAv4ref v4PrevColour, MAv4ref v4Colour, float fPrevSizeModifier, float fSizeModifier, float fStepFraction) {
	MAm4 m4ObjToWorldTransform;
	MAv4 v4FinalColour;
	float fFinalSizeModifier;
	SStripVertexPNTC *pRTVerts;
	MAreal t;
	MAreal t;
	MAint dummy;
	uint uiCurVert;
	MAv4 v4Pos;
	MAv4 v4WorldPos;
	MAv4 *this;
	MAreal s;
	MAreal s;
	MAreal dummy;
	MAv4 *this;
	MAv4 *this;
}

MAm4 CSkyManager::GetCloudTransformMatrix(MAv4 &v4SphereCentre, float &fSphereRadius, float &fRadXAngle, float &fRadYAngle, float &fRadZAngle) {
	MAm4 m4ZRotation;
	MAm4 m4YRotation;
	MAm4 m4XRotation;
	MAm4 m4Matrix;
	uint128_t t1;
	uint128_t t2;
	MAreal s;
	MAreal s;
	MAreal dummy;
	MAv4 *this;
}

void CSkyManager::DrawSkyDome(CViewport *piViewport) {
	sRTLitInstanceLighting SkyLighting;
	MAm4 m4Camera;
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

void CSkyManager::DrawClouds(CViewport *piViewport) {
	sRTLitInstanceLighting SkyLighting;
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

void CSkyManager::DrawSunAndMoon(CViewport *piViewport) {
	sRTLitInstanceLighting SkyLighting;
	MAm4 m4Transform;
	bool bSun;
	SCloud *pSkyObjectData;
	SSpriteInstance SunMoonGlowSpriteInstance;
	Sprite SunMoonGlowSprite;
	MAv4 v4SunMoonGlowSpriteCoords;
	float fAlpha;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	CViewport *pToCopy;
	CViewport *from;
	CViewport *p;
	CViewport *from;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	float fXMax;
	uint128_t t1;
	uint128_t t2;
	uint id;
}

void CSkyManager::DrawStaticWindowGlowSphere(CViewport *piViewport, float fStepFraction) {
	SLitStaticInstance StaticInst;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAint dummy;
}

void CSkyManager::ReadChunkData(void *pData) {
	uint uiCurCloud;
}

void CSkyManager::RegisterSunAndMoon() {
	uint id;
	uint id;
	uint id;
	uint id;
}

void CSkyManager::UnRegisterData() {
	CAutoPtr<IRuntimeModelModule,int> *this;
	CAutoPtr<IRuntimeModelModule,int> *this;
	CAutoPtr<IRuntimeModelModule,int> *this;
	CAutoPtr<IRuntimeModelModule,int> *this;
	CAutoPtr<IRuntimeModelModule,int> *this;
	CAutoPtr<IRuntimeModelModule,int> *this;
	fixed_vector<CloudQuad,15,ri::fuz_container_failure_policy> *this;
	fixed_vector<CloudQuad,15,ri::fuz_container_failure_policy> *this;
	size_t size;
	size_t size;
	size_t size;
}

void CSkyManager::GenerateCloudSphere() {
	MAreal cosine;
	MAreal cosine;
	MAreal fResult;
	MAreal cosine;
	MAreal fResult;
	uint128_t t1;
	uint128_t t2;
}

void CSkyManager::GenerateCloudQuads() {
	float fCloudHighestWidth;
	float fCloudHighestHeight;
	uint uiCurCloud;
	float fCloudWidth;
	float fCloudHeight;
	CloudQuad Cloud;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
	uint128_t t1;
	fixed_vector<CloudQuad,15,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CloudQuad,15,ri::fuz_container_failure_policy> *this;
}

void CSkyManager::GenerateCloudInstances() {
	uint uiCloudIndex;
	HamsterRandomClass RandomGenerator;
	uint uiCurCloudInst;
	float fDegZAngle;
	float fDegXAngle;
	float fRadZAngle;
	float fRadXAngle;
	SCloudPositionAngles FinalCloudAngles;
	CloudQuadInstance Inst;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
}

void CSkyManager::GenerateQuad(CloudQuad &Quad, SCloud *pQuadData) {
	float fHeight;
	float fWidth;
	uint128_t t1;
	uint128_t t2;
	MAreal z;
	MAreal z;
	uint128_t t2;
	MAreal x;
	MAreal x;
	uint128_t t1;
	MAreal x;
	MAreal z;
	MAreal z;
	MAreal x;
}

void CSkyManager::ResetInterpolation() {
	uint uiCurCloudInst;
	size_t index;
	size_t index;
}

void CSkyManager::TeleportReset() {
	CSkyManager *this;
	CLifeMood *pLifeMood;
	CSkyManager *this;
	CSkyManager *this;
}

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs) {
	char *__result;
	size_t __total_bytes;
	size_t __bytes_left;
	size_t __bytes_to_get;
	_Obj **__my_free_list;
	size_t __bytes;
	size_t __i;
	_Obj **__my_free_list;
	_Obj *__p;
	size_t __bytes;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
}

void* __default_alloc_template<false, 0>::allocate(size_t __n) {
	_Obj **__my_free_list;
	_Obj *__result;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
	size_t __bytes;
	size_t __bytes;
	int __i;
	_Obj *__next_obj;
	_Obj *__current_obj;
	_Obj **__my_free_list;
	char *__chunk;
	int __nobjs;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
}

void MAm4::setXRotation(MAreal theta) {
	MAm4 *this;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void MAm4::setYRotation(MAreal theta) {
	MAm4 *this;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void MAm4::setZRotation(MAreal theta) {
	MAm4 *this;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

MAm4 MAm4::operator*(MAm4 &rhs) {
	MAm4 *result;
	MAm4 *this;
	uint128_t m0;
	uint128_t m1;
	uint128_t m2;
	uint128_t m3;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void HamsterRandomClass::seed(int seed) {
	int i;
}

void IChunkDataManager::ModuleActive() {}

void IChunkDataManager::ModuleInactive() {}

void IChunkDataModule::RegisterData() {}

void IChunkDataModule::~IChunkDataModule(int __in_chrg) {
	SDataModule *this;
}

void CSkyManager::Step(CLifeMood *pLifeMood, uint uiColourSet1, uint uiColourSet2, float fBlendFactor) {
	bool bSun;
}

void CSkyManager::InitialiseData(void *pData) {}

void CSkyManager::StepSunAndMoon(CLifeMood *pLifeMood) {}

void CSkyManager::StepStaticWindowGlowSphere() {}

void CSkyManager::UpdateSunAndMoon(float fStepFraction) {}

MAv4 CSkyManager::GetCloudColour(float fRadCloudAngle, MAv4 v4EastColour, MAv4 v4WestColour) {
	float fBlend;
	MAreal t;
	MAreal t;
	MAint dummy;
}

bool CSkyManager::IsOccludedSunMoonVisible(MAv4ref v4SunMoonPos, float &fAlpha) {
	float fX;
	float fY;
	MAreal result;
	float fAlphaX;
	float fAlphaY;
}

void CSkyManager::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {}

void CSkyManager::RegisterSkyDome() {}

void CSkyManager::RegisterClouds() {
	uint id;
}

void CSkyManager::GenerateSunAndMoonSphere() {}

void CSkyManager::GenerateCloudDimensions(SCloud *pCloudData, float &fHeight, float &fWidth) {}

float CSkyManager::GetCloudSeperationAngle(float fSize) {
	float fAvailableCloudSlots;
}

bool CSkyManager::AreCloudSeperationAnglesValid(float fZDegAngle, float fXDegAngle) {
	uint iCurCloud;
	float fZDiff;
	float fXDiff;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
}

void CSkyManager::CameraTeleportReset(MAm4ref m4Camera) {}

bool IChunkDataReceiverTemplate<IChunkDataModule>::AreYouDoneYet() {}

uint32 IChunkDataReceiverTemplate<IChunkDataModule>::GetChunkID() {
	CChunkDataReceiver *this;
}

CAutoPtr<IChunkDataModule,int> IChunkDataReceiverTemplate<IChunkDataModule>::CreateModule() {}

void IChunkDataReceiverTemplate<IChunkDataModule>::DeleteModule() {}

creator_function_return_type hamster::CHamsterObjectCreator<CSkyManager, CSkyManager>::Create() {}

int32 HamsterRandomClass::asInt32() {}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Sky_SkyManager.cppGEaaaa() {}
