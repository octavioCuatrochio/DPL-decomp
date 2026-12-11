// STATUS: NOT STARTED

#include "CWaterManager.h"

struct SinCosVal {
	float sinA;
	float cosA;
	float sinB;
	float cosB;
};

typedef struct {
	int dir;
	float FA;
	float FB;
	float size;
	float VA;
	float VB;
} Wave;

struct SHamsterObject_OnHeap<CWaterManager,hamster::ESingletonType,ESingletonType_WaterManager,CWaterManager> {
	SHamsterObject_OnHeap<CWaterManager,hamster::ESingletonType,ESingletonType_WaterManager,CWaterManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CWaterManager,hamster::ESingletonType,ESingletonType_WaterManager,CWaterManager>,hamster::SHamsterObject_InCage<CWaterManager,hamster::ESingletonType,ESingletonType_WaterManager,CWaterManager,ECageType_End> > : SHamsterObject_OnHeap<CWaterManager,hamster::ESingletonType,ESingletonType_WaterManager,CWaterManager> {
};

struct CHamsterObject<CWaterManager,hamster::ESingletonType,ESingletonType_WaterManager,CWaterManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CWaterManager,hamster::ESingletonType,ESingletonType_WaterManager,CWaterManager>,hamster::SHamsterObject_InCage<CWaterManager,hamster::ESingletonType,ESingletonType_WaterManager,CWaterManager,ECageType_End> > {
};

struct CSingleton<CWaterManager,ESingletonType_WaterManager,ECageType_End> : CHamsterObject<CWaterManager,hamster::ESingletonType,ESingletonType_WaterManager,CWaterManager,ECageType_End> {
};

float g_fWidthModifier = 6.f;
bool WATER_DEBUG = false;
bool PS2_SUN_GLOW_ON = true;
bool PS2_SEMI_CIRCLE_ON = true;
bool PS2_HORIZON_GLOW_ON = true;
bool PS2_STENCIL_BUFFERING_ON = true;
bool bMatrixCameraStore = false;

__vtbl_ptr_type CWaterManager virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWaterManager::~CWaterManager,
		/* .__delta2 = */ -1272
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWaterManager::Draw,
		/* .__delta2 = */ 8320
	},
	/* [3] = */ {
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

MAm4 m4Camera;
CSingleton<CWaterManager,ESingletonType_WaterManager,ECageType_End> singleton_WaterManager;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

CWaterManager* CWaterManager::CWaterManager() {
	IDrawToRuntimeModelModule *this;
	IInterface *this;
}

void CWaterManager::~CWaterManager(int __in_chrg) {
	IDrawToRuntimeModelModule *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void CWaterManager::Initialise() {
	Wave tempWaves[4];
	int i;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	CWaterManager *pToCopy;
	CWaterManager *from;
	CWaterManager *p;
	IDrawToRuntimeModelModule *from;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
}

bool CWaterManager::IsWaterPresent(MAv2ref Pos, float &fWaterHeight) {
	MAv4 v4Pos;
	STerrainInformation *pPositionInfo;
	MAv2 *this;
	MAv2 *this;
}

bool CWaterManager::IsCameraInWaterVisibilityBox(DebugBox *pBox, MAm4ref m4BoxTransform, MAv4 &v4BoxColour, MAv4ref v4CameraPos) {
	float fLowestX;
	float fLowestY;
	float fLowestZ;
	float fHighestX;
	float fHighestY;
	float fHighestZ;
	uint32_t uiCurFace;
	uint32_t uiCurVert;
	MAv4 v4WorldVert;
	float fVertX;
	float fVertY;
	float fVertZ;
	DebugBox *this;
	MAm4 *this;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAreal result;
	uint128_t t1;
}

void CWaterManager::DrawNearWater(MAm4ref m4CameraMatrix, CAutoPtr<IViewport,int> piViewport) {
	float fFOV;
	float fAspectRatio;
	float yRatio;
	MAm4 rays;
	MAv4 LDotV;
	float LDotQ;
	float minMax[4];
	float t;
	MAv4 v4TempPos;
	uint nNumIntersections;
	MAv4 viewVector;
	unsigned int axisDir[2];
	uint priAxis;
	float xPos;
	float zPos;
	float xLookup;
	float zLookup;
	float meshWidth;
	float meshHalfWidth;
	float vecRatio;
	float widthModifier;
	int nMeshSideLength;
	MAv4 waterCol;
	MAv4 flareColour;
	MAv4 sunVector;
	MAm4 mtxWorldTransform;
	MAreal y;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	MAreal y;
	uint128_t t1;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	MAm4 *this;
	uint i;
	MAint i;
	MAint i;
	MAreal s;
	MAreal dummy;
	MAreal result;
	float x;
	float z;
	MAm4 *this;
	MAv4 *this;
	MAm4 *this;
	MAv4 *this;
	MAreal x;
	MAreal x;
	float tempPos;
	float tempPos;
	float tempPos;
	float tempPos;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAv2 result;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAv4 *this;
}

void CWaterManager::DrawHorizonGlow(MAm4ref m4CameraMatrix, CAutoPtr<IViewport_Draw,int> piViewport) {
	MAv4 modelPos;
	MAm4 mtxWorldTransform;
	SStripVertexPNTC *pRTVerts;
	MAv4 flareColour;
	MAv4 colour;
	MAv4 sunVector;
	MAv4 viewVector;
	MAm4 *this;
	MAreal dummy;
	MAm4 *this;
	MAreal result;
	uint128_t t2;
	uint128_t t1;
	MAv4 *this;
	uint128_t t1;
	MAv2 result;
	uint128_t t1;
	MAv2 result;
	uint128_t t1;
	MAv2 result;
	uint128_t t1;
	MAv2 result;
	uint128_t t1;
	uint128_t t1;
	uint128_t t2;
	MAv2 result;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	MAv2 result;
	uint128_t t1;
	MAv2 result;
	uint128_t t1;
	MAv2 result;
	uint128_t t1;
	MAm4 *this;
	MAreal dummy;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAv2 result;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	MAv2 result;
	uint128_t t1;
	MAv2 result;
	uint128_t t1;
	MAv2 result;
	uint128_t t1;
	Sprite sprite;
	SSpriteInstance spriteInstance;
	uint128_t t2;
	uint128_t t1;
}

void CWaterManager::DrawSeaSparkles(MAm4ref m4CameraMatrix) {
	MAm4 *this;
	MAv4 sunVector;
	MAm4 mtxWorldTransform;
	MAv4 pos1;
	MAv4 pos2;
	MAv4 pos3;
	MAv4 pos4;
	CParticlesEmitter *this;
	MAm4 *this;
	MAreal dummy;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	MAv4 &v0;
	MAv4 &v0;
	MAv4 &v0;
	MAv4 &v0;
	CSfxSeaSparkles *this;
	float fPosition1X;
	float fPosition1Y;
	float fPosition1Z;
	float fPosition2X;
	float fPosition2Y;
	float fPosition2Z;
	float fPosition3X;
	float fPosition3Y;
	float fPosition3Z;
	float fPosition4X;
	float fPosition4Y;
	float fPosition4Z;
	float fPosition3Z;
	float fPosition3Y;
	float fPosition3X;
	float fPosition2Z;
	float fPosition2Y;
	float fPosition2X;
	float fPosition1Z;
	float fPosition1Y;
	float fPosition1X;
	float fPosition0Z;
	float fPosition0Y;
	float fPosition0X;
	CParticlesEmitter *this;
	CSfxSeaSparkles *this;
	CParticlesEmitter *this;
}

float CWaterManager::GetWaveY(float x, float y, float z, MAv4 *normal, float fYScale, float time) {
	int i;
	float wavey;
	MAv4 myNormal;
	MAv4 *this;
	float sinA;
	float sinB;
	float cosA;
	float cosB;
	MAreal &sine1;
	MAreal &cosine1;
	MAreal &sine2;
	MAreal &cosine2;
	long128 dummyVec;
	MAreal dummy;
	long128 vec1;
	MAreal &out4;
	MAreal &out3;
	MAreal &out2;
	MAreal &out1;
	long128 vec1;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	MAv4 &rhs;
}

void CWaterManager::CalculateRow(SStripVertexPNTC *row, int rowWidth, SinCosVal *data, WaveData *wave) {
	SinCosVal prev[2];
	int prev1;
	int prev2;
	SStripVertexPNTC &vertex;
	WaveData *wave;
	WaveData *wave;
	int z;
	WaveData *wave;
}

void CWaterManager::Draw(CAutoPtr<const IRuntimeModelModule,int> piModelContainer) {
	SinCosVal *waveSeeds[3][2];
	SStripVertexPNTC *pRTVerts;
	int nVertsPerRow;
	int prev1;
	int prev2;
	float xPos;
	float texU;
	float startC;
	float startD;
	MAreal in1;
	MAreal in2;
	long128 dummyVec;
	MAreal dummy;
	long128 vec1;
	long128 vec1;
	long128 dummyVec;
	MAreal dummy;
	long128 vec1;
	long128 vec1;
	MAreal in1;
	MAreal in2;
	long128 dummyVec;
	MAreal dummy;
	long128 vec1;
	long128 vec1;
	long128 dummyVec;
	MAreal dummy;
	long128 vec1;
	long128 vec1;
	int modelNum;
	int x;
	int endPos;
}

void CWaterManager::CalculateRowAllWaves(SStripVertexPNTC *row, SinCosVal &seeds[3][2], float xPos, float texU) {
	float zPos;
	float texV;
	int z;
	float offsetX;
	float offsetY;
	float offsetZ;
	float magSqrd;
	float fAlpha;
	float length;
	MAreal x;
}

bool CWaterManager::WaterVisibility() {
	MAv4 v4CameraPos;
	MAv4 v4CameraDir;
	STerrainInformation *pPositionInfo;
	CWaterManager *this;
	bool bCameraIsInBox;
	uint32_t uiCurBox;
	MAv4 *this;
	MAreal result;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

MAreal maSin(MAreal x) {
	int128_t vec1;
}

MAreal maCos(MAreal x) {
	int128_t vec1;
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

void MAm4::getTranspose(MAm4 &rhs) {
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void SetSStripVertexPNTC(SStripVertexPNTC *vertex, MAv4ref position, MAv4ref normal, MAv2ref texcoords, MAv4ref colour) {
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAv2 *this;
	MAv2 *this;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
}

DebugBox* DebugBox::DebugBox(float fXWidth, float fYHeight, float fZLength) {}

void DebugBox::SetPoints(float fLowX, float fLowY, float fLowZ, float fHighX, float fHighY, float fHighZ) {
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

void DebugBox::SetVerts(float fXWidth, float fYHeight, float fZLength) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t2;
}

void CWaterManager::CreateWaterRTModel(CAutoPtr<IRuntimeModelModule,int> &piRTModel, PI_MATERIAL_HANDLE hMaterial, uint uiNumModels, uint uiNumVerts) {}

void CWaterManager::Step() {}

void CWaterManager::Draw(MAm4ref m4CameraMatrix, CAutoPtr<IViewport,int> piViewport) {}

float CWaterManager::GetSeaLevel() {}

void CWaterManager::SetCurrentTime(float time) {}

bool CWaterManager::IsCameraInWaterVisibilityBoxes(MAv4ref v4CameraPos) {
	bool bCameraIsInBox;
	uint32_t uiCurBox;
}

void CWaterManager::SetGridVal(SStripVertexPNTC &vertex, SinCosVal &val, WaveData *wave) {}

void CWaterManager::WriteStripedRow(SStripVertexPNTC *meshSeg, int direction, SStripVertexPNTC *row1, SStripVertexPNTC *row2) {
	int z;
	int nSideLengthMinusOne;
	int zBy2;
	int zBy2;
}

creator_function_return_type hamster::CHamsterObjectCreator<CWaterManager, CWaterManager>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Data_Water_CWaterManager.cpp6Faaaa() {}
