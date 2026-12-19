// STATUS: PORTED note: DrawHorizonGlow 1 trial off by 1.5e-5 relative (PS2 FPU rounding); ops match asm
// bucket: manual   PS2 file: Projects/Driver4/Data/Water/CWaterManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Water/CWaterManager.cpp
#include "dpl.h"
#include "vu0_vec.h"   // vu0_rsqrt: the PS2 rsqrt rounds the root to a float first
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <cstring>
#include <cmath>

// PS2 scratchpad work buffers of Draw (0x70000000: two rows of 22 vertices; 0x70000840: two sets of wave seeds)
static SStripVertexPNTC s_waterScratchRows[2][22];
static SinCosVal s_waterScratchSeeds[2][3][2];

static inline float waterRsqrtQ(float x) {
	return vu0_rsqrt(1.0f, x);   // the root rounded to a float first, then 1 / root (both toward zero), as PCSX2
}

static inline float waterDot4(const float *a, const float *b) {
	float m[4];
	for (int l = 0; l < 4; l++) m[l] = a[l] * b[l];
	return ((m[0] + m[1]) + m[2]) + m[3];
}

// vopmula.xyz ACC, a, b ; vopmsub.xyz r, b, a  ->  r.xyz = a x b (w untouched)
static inline void waterCross(float r[4], const float a[4], const float b[4]) {
	float x = a[1] * b[2] - b[1] * a[2];
	float y = a[2] * b[0] - b[2] * a[0];
	float z = a[0] * b[1] - b[0] * a[1];
	r[0] = x; r[1] = y; r[2] = z;
}

// one glow quad: 4 vertices (x0/x1, y0/y1, z 0, w 1), normal (0,1,0,0), uv (0,0)(1,0)(0,v1)(1,v1)
static inline void waterGlowQuad(SStripVertexPNTC *pRTVerts, float x0, float x1, float y1, float v1, const MAv4 &colour) {
	MAv4 normal;
	AP_SET4(normal.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
	const float xs[4] = {x0, x1, x0, x1};
	const float ys[4] = {0.0f, 0.0f, y1, y1};
	const float us[4] = {0.0f, 1.0f, 0.0f, 1.0f};
	const float vs[4] = {0.0f, 0.0f, v1, v1};
	for (int i = 0; i < 4; i++) {
		MAv4 position;
		AP_SET4(position.m_Vector, xs[i], ys[i], 0.0f, 1.0f);
		MAv2 texcoords;
		texcoords.m_Vector.v[0] = us[i];
		texcoords.m_Vector.v[1] = vs[i];
		SetSStripVertexPNTC(pRTVerts + i, position, normal, texcoords, colour);
	}
}

static inline void waterSinCos2(SinCosVal &out, float a, float b) {
	float vf21[4] = {a, 0.0f, b, 0.0f};
	vu0_micro_sincos2(vf21);
	out.sinA = vf21[0];
	out.cosA = vf21[1];
	out.sinB = vf21[2];
	out.cosB = vf21[3];
}

// 0x15f940 CWaterManager::CWaterManager
CWaterManager::CWaterManager() {
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar6;
  DebugBox *pDVar16;
  DebugBox DStack_1d0;

  (this->m_StencilClearHandle).handle_m = 0xcccccccc;
  this->m_bSpecular = true;
  this->m_fTimeOffset = 0.0f;
  (this->m_pRTNearWaterModel).m_pPointer = nullptr;
  (this->m_v2StartTexCoords).m_Vector.v[1] = 0.0f;
  (this->m_v2StartTexCoords).m_Vector.v[0] = 0.0f;
  this->m_pSeaSparkles = nullptr;
  (this->m_pRTHorizonGlowModel).m_pPointer = nullptr;
  (this->m_pRTSunGlowModel).m_pPointer = nullptr;
  (this->m_pRTSemiCircleGlowModel).m_pPointer = nullptr;
  this->m_bDrawHorizonGlow = false;
  this->m_uiCurTerrainPosScan = 0;
  iVar2 = 5;
  do {
    bVar1 = iVar2 != -1;
    iVar2 = iVar2 + -1;
  } while (bVar1);
  this->m_bWaterVisible = false;
  iVar2 = 3;
  pDVar16 = this->m_WaterVisibilityBoundingBoxes;
  do {
    iVar2 = iVar2 + -1;
    iVar6 = 4;
    while( true ) {
      iVar3 = 2;
      do {
        bVar1 = iVar3 != -1;
        iVar3 = iVar3 + -1;
      } while (bVar1);
      if (iVar6 == -1) break;
      iVar6 = iVar6 + -1;
    }
    new ((void *)(&DStack_1d0)) DebugBox(1.0f, 1.0f, 1.0f);
    *pDVar16 = DStack_1d0;   // 0x190-byte copy of the temporary box
    pDVar16 = pDVar16 + 1;
  } while (iVar2 != -1);
  iVar2 = 2;
  do {
    bVar1 = iVar2 != -1;
    iVar2 = iVar2 + -1;
  } while (bVar1);
  iVar2 = 2;
  do {
    bVar1 = iVar2 != -1;
    iVar2 = iVar2 + -1;
  } while (bVar1);
  this->m_bTerrainActivePoints[0] = false;
  this->m_bTerrainActivePoints[1] = false;
  this->m_bTerrainActivePoints[2] = false;
  this->m_bTerrainActivePoints[3] = false;
  this->m_bTerrainActivePoints[4] = false;
  this->m_bTerrainActivePoints[5] = false;
  this->m_bTerrainActivePoints[6] = false;
}

// 0x15fb08 CWaterManager::~CWaterManager
CWaterManager::~CWaterManager() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;

  ((CRuntimeModelManager *)(_7hamster_g_aSingletons[6]))->DeleteRuntimeModelModule(this->m_pRTNearWaterModel);
  ((CRuntimeModelManager *)(_7hamster_g_aSingletons[6]))->DeleteRuntimeModelModule(this->m_pRTHorizonGlowModel)
  ;
  ((CRuntimeModelManager *)(_7hamster_g_aSingletons[6]))->DeleteRuntimeModelModule(this->m_pRTSunGlowModel);
  ((CRuntimeModelManager *)(_7hamster_g_aSingletons[6]))->DeleteRuntimeModelModule(this->m_pRTSemiCircleGlowModel);
  ((CISFXServer *)(_7hamster_g_aSingletons[0x6c]))->CISFXServer::ReleaseSeaSparklesFX(this->m_pSeaSparkles);

  return;
}

// 0x15fbe8 CWaterManager::Initialise
void CWaterManager::Initialise() {
	Wave tempWaves[4];
	const float pi = 3.1415927f;
	const float twoPi = 6.2831855f;

	this->m_nModelNum = 0;
	this->m_fWaveFactor = 3000.0f;
	this->m_fAmplitudeFactor = 0.5f;
	this->m_fSpeedFactor = 0.3f;
	this->m_fScale = 1.0f;
	this->m_fTexScale = 0.1f;
	this->m_fYScale = 1.8f;

	memset(&tempWaves[0], 0, sizeof(Wave));
	float waveFactor = this->m_fWaveFactor;
	float speedFactor = this->m_fSpeedFactor;
	tempWaves[0].dir = 2887;
	tempWaves[0].FA = waveFactor * 0.05113f;
	tempWaves[0].FB = waveFactor * 0.7277f;
	tempWaves[0].size = (this->m_fAmplitudeFactor * 400.0f) / waveFactor;
	tempWaves[0].VA = (speedFactor + speedFactor) * 0.25f;
	tempWaves[0].VB = speedFactor * 15.0f;

	memset(&tempWaves[1], 0, sizeof(Wave));
	waveFactor = this->m_fWaveFactor;
	tempWaves[1].dir = 1722;
	tempWaves[1].FA = waveFactor * 0.07243f;
	tempWaves[1].size = (this->m_fAmplitudeFactor * 320.0f) / waveFactor;
	tempWaves[1].FB = waveFactor * 0.4034f;
	tempWaves[1].VA = this->m_fSpeedFactor * 0.375f;
	tempWaves[1].VB = this->m_fSpeedFactor * 12.5f;

	memset(&tempWaves[2], 0, sizeof(Wave));
	waveFactor = this->m_fWaveFactor;
	tempWaves[2].VB = this->m_fSpeedFactor * 25.0f;
	tempWaves[2].VA = this->m_fSpeedFactor * 1.125f;
	tempWaves[2].FA = waveFactor * 0.709546f;
	tempWaves[2].dir = 3515;
	tempWaves[2].FB = waveFactor * 1.2135f;
	tempWaves[2].size = (this->m_fAmplitudeFactor * 80.0f) / waveFactor;

	memset(&tempWaves[3], 0, sizeof(Wave));
	waveFactor = this->m_fWaveFactor;
	tempWaves[3].size = (this->m_fAmplitudeFactor * 120.0f) / waveFactor;
	tempWaves[3].FA = waveFactor * 0.40345f;
	tempWaves[3].VB = this->m_fSpeedFactor * 32.5f;
	tempWaves[3].dir = 599;
	tempWaves[3].FB = waveFactor * 1.8023f;
	tempWaves[3].VA = this->m_fSpeedFactor * 0.925f;

	for (int i = 0; i < 3; i++) {
		const Wave &source = tempWaves[i];
		WaveData &wave = this->m_waves[i];
		float angle = (float)source.dir;
		float sinAngle = vu0_sin(angle);
		float cosAngle = vu0_cos(angle);
		float difference = source.FA - source.FB;
		float sum = source.FA + source.FB;
		wave.CX = difference * sinAngle;
		wave.CZ = difference * cosAngle;
		wave.DX = sum * sinAngle;
		wave.DZ = sum * cosAngle;
		wave.DT = source.VA + source.VB;
		wave.CT = source.VA - source.VB;
		wave.CX = fmodf(wave.CX + pi, twoPi) - pi;
		wave.CZ = fmodf(wave.CZ + pi, twoPi) - pi;
		wave.DX = fmodf(wave.DX + pi, twoPi) - pi;
		wave.DZ = fmodf(wave.DZ + pi, twoPi) - pi;
		if (wave.CX < -pi) {
			wave.CX = wave.CX + twoPi;
		}
		if (wave.CZ < -pi) {
			wave.CZ = wave.CZ + twoPi;
		}
		if (wave.DX < -pi) {
			wave.DX = wave.DX + twoPi;
		}
		if (wave.DZ < -pi) {
			wave.DZ = wave.DZ + twoPi;
		}
		float cosCX = vu0_cos(wave.CX);
		wave.scaleCX = cosCX + cosCX;
		float cosCZ = vu0_cos(wave.CZ);
		wave.scaleCZ = cosCZ + cosCZ;
		float cosDX = vu0_cos(wave.DX);
		wave.scaleDX = cosDX + cosDX;
		float cosDZ = vu0_cos(wave.DZ);
		wave.scaleDZ = cosDZ + cosDZ;
		wave.halfSize = source.size * 0.5f;
	}

	PI_MATERIAL_HANDLE material;
	material.handle_m = 0x3b000f;
	CreateWaterRTModel(this->m_pRTNearWaterModel, material, 2, 0x1fa);
	this->m_pRTNearWaterModel.m_pPointer->SetDrawInterface(CAutoPtr_IDrawToRuntimeModelModule_int_{this});
	this->m_bUpdateWaterMesh = false;
	material.handle_m = 0x3b0018;
	CreateWaterRTModel(this->m_pRTHorizonGlowModel, material, 1, 4);
	material.handle_m = 0x3b001b;
	CreateWaterRTModel(this->m_pRTSunGlowModel, material, 1, 4);
	material.handle_m = 0x3b0019;
	CreateWaterRTModel(this->m_pRTSemiCircleGlowModel, material, 1, 4);
	this->m_bDrawHorizonGlow = true;
	this->m_StencilClearHandle.handle_m = 0x3b001a;
	this->m_bSpecular = true;
	((CISFXServer *)(_7hamster_g_aSingletons[0x6c]))->GetSeaSparklesFX(CAutoPtr_IObjectGetSFX_int_{nullptr}, this->m_pSeaSparkles);

	// Identity transform; the boxes below only differ by their translation.
	auto setIdentity = [](MAm4 &matrix) {
		for (int col = 0; col < 4; col++) {
			float *lanes = AP_F4(matrix.m_Matrix.col[col]);
			for (int lane = 0; lane < 4; lane++) {
				lanes[lane] = (lane == col) ? 1.0f : 0.0f;
			}
		}
	};
	auto setColour = [](MAv4 &colour, float r, float g, float b, float a) {
		AP_SET4(colour.m_Vector, r, g, b, a);
	};

	{
		// PS2: the DebugBox ctor is inlined here (fields + SetVerts on a stack temporary), then copied in
		DebugBox box;
		box.m_fXWidth = 152.0f;
		box.m_fYHeight = 15.317f;
		box.m_fZLength = 18.0f;
		box.SetVerts(152.0f, 15.317f, 18.0f);
		this->m_WaterVisibilityBoundingBoxes[0] = box;
	}
	setIdentity(this->m_m4WaterVisibilityBoundingBoxTransforms[0]);
	AP_SET4(this->m_m4WaterVisibilityBoundingBoxTransforms[0].m_Matrix.col[3], -300.0f, -2.0f, 144.0f, 1.0f);
	setColour(this->m_v4WaterVisibilityBoxColours[0], 1.0f, 0.0f, 0.0f, 1.0f);

	{
		// PS2: the DebugBox ctor is inlined here (fields + SetVerts on a stack temporary), then copied in
		DebugBox box;
		box.m_fXWidth = 32.998f;
		box.m_fYHeight = 7.0f;
		box.m_fZLength = 55.245f;
		box.SetVerts(32.998f, 7.0f, 55.245f);
		this->m_WaterVisibilityBoundingBoxes[1] = box;
	}
	setIdentity(this->m_m4WaterVisibilityBoundingBoxTransforms[1]);
	AP_SET4(this->m_m4WaterVisibilityBoundingBoxTransforms[1].m_Matrix.col[3], -352.001f, -3.5f, 1559.0f, 1.0f);
	setColour(this->m_v4WaterVisibilityBoxColours[1], 1.0f, 0.0f, 0.0f, 1.0f);

	this->m_WaterVisibilityBoundingBoxes[2] = DebugBox(1.0f, 1.0f, 1.0f);
	this->m_WaterVisibilityBoundingBoxes[2].SetPoints(32.0f, -10.0f, -1855.0f, 768.0f, 30.0f, -450.0f);
	setIdentity(this->m_m4WaterVisibilityBoundingBoxTransforms[2]);
	setColour(this->m_v4WaterVisibilityBoxColours[2], 1.0f, 0.0f, 0.0f, 1.0f);

	this->m_WaterVisibilityBoundingBoxes[3] = DebugBox(1.0f, 1.0f, 1.0f);
	this->m_WaterVisibilityBoundingBoxes[3].SetPoints(220.0f, -10.0f, -1160.0f, 410.0f, 25.0f, -950.0f);
	setIdentity(this->m_m4WaterVisibilityBoundingBoxTransforms[3]);
	setColour(this->m_v4WaterVisibilityBoxColours[3], 0.0f, 0.0f, 1.0f, 1.0f);
}

// 0x160768 CWaterManager::IsWaterPresent
bool CWaterManager::IsWaterPresent(MAv2ref Pos, float &fWaterHeight) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 v4Pos;
	// struct STerrainInformation *pPositionInfo;
	auto *fWaterHeight__p = &fWaterHeight;
  bool bVar1;
  MAv4ref v4Position;
  float fVar2;
  STerrainInformation *pPositionInfo;
  
  pPositionInfo = (STerrainInformation *)0x0;
  AP_F4(v4Position.m_Vector)[1] = 0.0f;
  AP_F4(v4Position.m_Vector)[0] = (Pos.m_Vector).v[0];
  AP_F4(v4Position.m_Vector)[2] = (Pos.m_Vector).v[1];
  AP_F4(v4Position.m_Vector)[3] = 1.0f;
  ((CTerrainSearch *)(_7hamster_g_aSingletons[0x5b]))->CTerrainSearch::GetTerrainInformation(v4Position, pPositionInfo);
  fVar2 = pPositionInfo->fWaterHeight;
  bVar1 = pPositionInfo->fHeight < fVar2;
  if (bVar1) {
    *fWaterHeight__p = fVar2;
  }
  return bVar1;
}

// 0x1607e8 CWaterManager::IsCameraInWaterVisibilityBox
bool CWaterManager::IsCameraInWaterVisibilityBox(struct DebugBox *pBox, MAm4ref m4BoxTransform, struct MAv4 &v4BoxColour, MAv4ref v4CameraPos) {
	float lowestX = 100000.0f;
	float lowestY = 100000.0f;
	float lowestZ = 100000.0f;
	float highestX = -100000.0f;
	float highestY = -100000.0f;
	float highestZ = -100000.0f;
	for (uint32_t uiCurFace = 0; uiCurFace < 6; uiCurFace++) {
		for (uint32_t uiCurVert = 0; uiCurVert < 4; uiCurVert++) {
			const float *vert = AP_F4(pBox->m_Faces[uiCurFace].m_Verts[uiCurVert].m_Vector);
			float vertX = vert[0];
			float vertY = vert[1];
			float vertZ = vert[2];
			float vertW = vert[3];
			const float *col0 = AP_F4(m4BoxTransform.m_Matrix.col[0]);
			const float *col1 = AP_F4(m4BoxTransform.m_Matrix.col[1]);
			const float *col2 = AP_F4(m4BoxTransform.m_Matrix.col[2]);
			const float *col3 = AP_F4(m4BoxTransform.m_Matrix.col[3]);
			float worldX = col0[0] * vertX + col1[0] * vertY + col2[0] * vertZ + col3[0] * vertW;
			float worldY = col0[1] * vertX + col1[1] * vertY + col2[1] * vertZ + col3[1] * vertW;
			float worldZ = col0[2] * vertX + col1[2] * vertY + col2[2] * vertZ + col3[2] * vertW;
			if (worldX < lowestX) {
				lowestX = worldX;
			}
			if (worldY < lowestY) {
				lowestY = worldY;
			}
			if (worldZ < lowestZ) {
				lowestZ = worldZ;
			}
			if (highestX < worldX) {
				highestX = worldX;
			}
			if (highestY < worldY) {
				highestY = worldY;
			}
			if (highestZ < worldZ) {
				highestZ = worldZ;
			}
		}
	}
	float *colour = AP_F4(v4BoxColour.m_Vector);
	colour[0] = 1.0f;
	colour[1] = 0.0f;
	colour[2] = 0.0f;
	colour[3] = 1.0f;
	const float *cameraPos = AP_F4(v4CameraPos.m_Vector);
	if (lowestX < cameraPos[0] && cameraPos[0] < highestX) {
		if (cameraPos[1] <= lowestY) {
			return false;
		}
		if (cameraPos[1] < highestY) {
			if (cameraPos[2] <= lowestZ) {
				return false;
			}
			if (highestZ <= cameraPos[2]) {
				return false;
			}
			colour[0] = 0.0f;
			colour[1] = 1.0f;
			colour[2] = 0.0f;
			colour[3] = 1.0f;
			return true;
		}
	}
	return false;
}

// 0x1609b8 CWaterManager::DrawNearWater
void CWaterManager::DrawNearWater(MAm4ref m4CameraMatrix, struct CAutoPtr_IViewport_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// float fFOV;
	// float fAspectRatio;
	// float yRatio;
	// struct MAm4 rays;
	// struct MAv4 LDotV;
	// float LDotQ;
	// float minMax[4];
	// float t;
	// struct MAv4 v4TempPos;
	// uint nNumIntersections;
	// struct MAv4 viewVector;
	// unsigned int axisDir[2];
	// uint priAxis;
	// float xPos;
	// float zPos;
	// float xLookup;
	// float zLookup;
	// float meshWidth;
	// float meshHalfWidth;
	// float vecRatio;
	// float widthModifier;
	// int nMeshSideLength;
	// struct MAv4 waterCol;
	// struct MAv4 flareColour;
	// struct MAv4 sunVector;
	// struct MAm4 mtxWorldTransform;
	// MAreal y;
	// uint128_t t2;
	// uint128_t t1;
	// uint i;
	// MAint i;
	// MAreal s;
	// MAreal dummy;
	// MAreal result;
	// float x;
	// float z;
	// MAreal x;
	// float tempPos;
	// struct MAv2 result;
	// Hand-written from the asm (0x1609b8)
	this->m_bUpdateWaterMesh = false;
	CPS2Viewport *pViewport = (CPS2Viewport *)piViewport.m_pPointer;
	float fFOV = pViewport->GetFOV();
	float fAspectRatio = pViewport->GetAspectRatio();
	float halfFOV = fFOV * 0.5f;
	float s = maSin(halfFOV);
	float c = maCos(halfFOV);
	float xRatio = s / c;
	float yRatio = xRatio / fAspectRatio;
	MAm4 rays;
	AP_SET4(rays.m_Matrix.col[0], xRatio, yRatio, -1.0f, 0.0f);
	AP_SET4(rays.m_Matrix.col[1], xRatio, -yRatio, -1.0f, 0.0f);
	AP_SET4(rays.m_Matrix.col[2], -xRatio, yRatio, -1.0f, 0.0f);
	AP_SET4(rays.m_Matrix.col[3], -xRatio, -yRatio, -1.0f, 0.0f);
	MAm4 &camera = const_cast<MAm4 &>(m4CameraMatrix);
	MAm4 product = camera * rays;
	rays = product;
	rays.getTranspose(rays);
	const float plane[4] = {0.0f, 1.0f, 0.0f, 1.5f};
	float LDotV[4];
	{
		const float *c0 = AP_F4(rays.m_Matrix.col[0]);
		const float *c1 = AP_F4(rays.m_Matrix.col[1]);
		const float *c2 = AP_F4(rays.m_Matrix.col[2]);
		const float *c3 = AP_F4(rays.m_Matrix.col[3]);
		for (int l = 0; l < 4; l++)
			LDotV[l] = ((c0[l] * plane[0] + c1[l] * plane[1]) + c2[l] * plane[2]) + c3[l] * plane[3];
	}
	rays.getTranspose(rays);
	const float *cameraPos = AP_F4(m4CameraMatrix.m_Matrix.col[3]);
	float LDotQ = waterDot4(plane, cameraPos);
	float minMax[4] = {3.4028235e38f, -3.4028235e38f, 3.4028235e38f, -3.4028235e38f};
	uint nNumIntersections = 0;
	for (uint i = 0; i < 4; i++) {
		if (LDotV[i] == 0.0f) continue;
		float t = -LDotQ / LDotV[i];
		if (!(0.0f <= t)) continue;
		const float *ray = AP_F4(rays.m_Matrix.col[i]);
		float v[4];
		for (int l = 0; l < 4; l++) v[l] = ray[l] * t;
		if (!(waterDot4(v, v) < 400.0f)) continue;
		float x = cameraPos[0] + v[0];
		float z = cameraPos[2] + v[2];
		if (x < minMax[0]) minMax[0] = x;
		if (minMax[1] < x) minMax[1] = x;
		if (z < minMax[2]) minMax[2] = z;
		if (minMax[3] < z) minMax[3] = z;
		nNumIntersections++;
	}
	if (nNumIntersections == 0) return;
	const float *viewVector = AP_F4(m4CameraMatrix.m_Matrix.col[2]);
	float viewX = viewVector[0];
	float viewZ = viewVector[2];
	unsigned int axisDir[2] = {0, 0};
	bool zMajor = fabsf(viewX) < fabsf(viewZ);
	if (0.0f < viewX) axisDir[0] = 1;
	if (0.0f < viewZ) axisDir[1] = 1;
	float widthModifier;
	int nMeshSideLength;
	float xPos;
	float zPos;
	if (!zMajor) {
		float vecRatio = 0.0f;
		if (viewX != 0.0f) vecRatio = viewZ / viewX;
		widthModifier = g_fWidthModifier;
		float zLookup = (minMax[2] + minMax[3]) * 0.5f;
		nMeshSideLength = (int)ceilf(widthModifier) + 0xe;
		if (!(nMeshSideLength < 0x17)) nMeshSideLength = 0x16;
		float meshWidth = this->m_fScale * (float)(nMeshSideLength - 1);
		float meshHalfWidth;
		float offset;
		if (axisDir[0] == 0) {
			xPos = floorf(minMax[0] - 0.1f);
			meshHalfWidth = meshWidth * 0.5f;
			offset = (float)(int)(((minMax[2] + meshHalfWidth) - zLookup) * vecRatio);
		} else {
			meshHalfWidth = meshWidth * 0.5f;
			xPos = ceilf((minMax[1] + 0.1f) - meshWidth);
			offset = (float)(int)(((minMax[3] - meshHalfWidth) - zLookup) * vecRatio);
		}
		float zBase = zLookup - meshHalfWidth;
		if (axisDir[1] != 0) zPos = offset + ceilf(zBase + 0.1f);
		else zPos = offset + floorf(zBase - 0.1f);
	} else {
		float vecRatio = 0.0f;
		if (viewZ != 0.0f) vecRatio = viewX / viewZ;
		widthModifier = g_fWidthModifier;
		float xLookup = (minMax[0] + minMax[1]) * 0.5f;
		nMeshSideLength = (int)ceilf(widthModifier) + 0xe;
		if (!(nMeshSideLength < 0x17)) nMeshSideLength = 0x16;
		float meshWidth = this->m_fScale * (float)(nMeshSideLength - 1);
		float meshHalfWidth = meshWidth * 0.5f;
		float offset;
		if (axisDir[1] == 0) offset = (float)(int)(((minMax[0] + meshHalfWidth) - xLookup) * vecRatio);
		else offset = (float)(int)(((minMax[1] - meshHalfWidth) - xLookup) * vecRatio);
		float xBase = xLookup - meshHalfWidth;
		if (axisDir[0] != 0) xPos = offset + ceilf(xBase + 0.1f);
		else xPos = offset + floorf(xBase - 0.1f);
		if (axisDir[1] == 0) zPos = floorf(minMax[2] - 0.1f);
		else zPos = ceilf((minMax[3] + 0.1f) - meshWidth);
	}
	if (widthModifier < 0.001f) return;
	this->m_iMeshSideLength = nMeshSideLength;
	float factor = widthModifier * 0.0933f + 0.3f;
	CLifeEnvironment *environment = (CLifeEnvironment *)_7hamster_g_aSingletons[0xaf];
	MAv4 waterCol = environment->GetNearWaterColour();
	if (WATER_DEBUG) AP_SET4(waterCol.m_Vector, 0.0f, 0.2f, 0.5f, 1.0f);
	const float *col = AP_F4(waterCol.m_Vector);
	this->m_fWaterRed = col[0];
	this->m_fWaterAlpha = col[3];
	this->m_fWaterGreen = col[1];
	this->m_fWaterBlue = col[2];
	this->m_fYScale = factor * 1.8f;
	this->m_fWaterHeight = factor * 0.25f + -2.0f;
	CGameTime *gameTime = (CGameTime *)_7hamster_g_aSingletons[0x25];
	this->m_fCurrentTime = (float)gameTime->m_nGameFrame * 0.008333334f - this->m_fTimeOffset;   // 0x3c088889
	float texU = fmodf(xPos * this->m_fTexScale + this->m_fCurrentTime * -0.025f, 1.0f) + 1.0f;
	float texV = fmodf(zPos * this->m_fTexScale, 1.0f) + 1.0f;
	float range = (float)nMeshSideLength - 1.5f;
	this->m_v2StartTexCoords.m_Vector.v[0] = texU;
	this->m_v2StartTexCoords.m_Vector.v[1] = texV;
	this->m_fRangeFactor = range * (this->m_fScale * range);
	this->m_fCameraX = cameraPos[0];
	this->m_fCameraY = cameraPos[1];
	this->m_fXStart = xPos;
	this->m_fZStart = zPos;
	this->m_fCameraZ = cameraPos[2];
	MAv4 sunColour = environment->GetSunMoonColour();
	const float *sc = AP_F4(sunColour.m_Vector);
	this->m_fSpecColourR = sc[0] * sc[3];
	this->m_fSpecColourB = sc[2] * sc[3];
	this->m_fSpecColourG = sc[1] * sc[3];
	MAv4 sunVector = environment->GetSunDirection();
	this->m_fLightX = AP_F4(sunVector.m_Vector)[0];
	this->m_fLightZ = AP_F4(sunVector.m_Vector)[2];
	this->m_bUpdateWaterMesh = true;
	this->m_fLightY = 0.0f;
	MAm4 mtxWorldTransform;
	AP_SET4(mtxWorldTransform.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(mtxWorldTransform.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
	AP_SET4(mtxWorldTransform.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
	AP_SET4(mtxWorldTransform.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
	CAutoPtr_IViewport_Draw_int_ piDraw{(decltype(CAutoPtr_IViewport_Draw_int_::m_pPointer))(piViewport.m_pPointer)};
	this->m_pRTNearWaterModel.m_pPointer->DrawModel(0, &mtxWorldTransform, piDraw, 0);
	this->m_pRTNearWaterModel.m_pPointer->DrawModel(1, &mtxWorldTransform, piDraw, 0);
}

// 0x1613b0 CWaterManager::DrawHorizonGlow
void CWaterManager::DrawHorizonGlow(MAm4ref m4CameraMatrix, struct CAutoPtr_IViewport_Draw_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 modelPos;
	// struct MAm4 mtxWorldTransform;
	// struct SStripVertexPNTC *pRTVerts;
	// struct MAv4 flareColour;
	// struct MAv4 colour;
	// struct MAv4 sunVector;
	// struct MAv4 viewVector;
	// MAreal dummy;
	// MAreal result;
	// uint128_t t2;
	// uint128_t t1;
	// struct MAv2 result;
	// struct Sprite sprite;
	// struct SSpriteInstance spriteInstance;
	// Hand-written from the asm (0x1613b0)
	CLifeEnvironment *environment = (CLifeEnvironment *)_7hamster_g_aSingletons[0xaf];
	MAv4 sunColour = environment->GetSunMoonColour();
	MAv4 sunVector = environment->GetSunDirection();
	MAv4 viewVector;
	viewVector.m_Vector = m4CameraMatrix.m_Matrix.col[2];
	float *view = AP_F4(viewVector.m_Vector);
	float *sun = AP_F4(sunVector.m_Vector);
	view[1] = 0.0f;
	sun[1] = 0.0f;
	float viewLengthSquared = waterDot4(view, view);
	float q = waterRsqrtQ(waterDot4(sun, sun));
	for (int l = 0; l < 4; l++) sun[l] = sun[l] * q;
	const float *cameraPos = AP_F4(m4CameraMatrix.m_Matrix.col[3]);
	float modelPos[4];
	for (int l = 0; l < 4; l++) modelPos[l] = cameraPos[l] + sun[l] * -900.0f;
	if (viewLengthSquared < 9.9999994e-11f) view[0] = 0.1f;
	q = waterRsqrtQ(waterDot4(view, view));
	for (int l = 0; l < 4; l++) view[l] = view[l] * q;
	const float up[4] = {0.0f, 1.0f, 0.0f, 0.0f};
	float side[4];
	for (int l = 0; l < 4; l++) side[l] = sun[l] * -900.0f;   // w lane is then cleared
	waterCross(side, sun, up);
	side[3] = 0.0f;
	MAm4 mtxWorldTransform;
	memcpy(AP_F4(mtxWorldTransform.m_Matrix.col[0]), side, 16);
	memcpy(AP_F4(mtxWorldTransform.m_Matrix.col[1]), up, 16);
	memcpy(AP_F4(mtxWorldTransform.m_Matrix.col[2]), sun, 16);
	memcpy(AP_F4(mtxWorldTransform.m_Matrix.col[3]), modelPos, 16);
	MAv4 colour = sunColour;
	AP_F4(colour.m_Vector)[3] = AP_F4(colour.m_Vector)[3] * 0.5f;
	if (PS2_SUN_GLOW_ON) {
		if (WATER_DEBUG) AP_SET4(colour.m_Vector, 1.0f, 0.5f, 0.0f, 1.0f);
		SStripVertexPNTC *pRTVerts = this->m_pRTSunGlowModel.m_pPointer->GetVertexPointer();
		waterGlowQuad(pRTVerts, -200.0f, 200.0f, -1000.0f, 1.0f, colour);
		this->m_pRTSunGlowModel.m_pPointer->UpdateModel(0, 4);
		this->m_pRTSunGlowModel.m_pPointer->DrawModel(0, &mtxWorldTransform, piViewport, 0);
	}
	if (PS2_SEMI_CIRCLE_ON) {
		if (WATER_DEBUG) AP_SET4(colour.m_Vector, 1.0f, 0.0f, 1.0f, 1.0f);
		SStripVertexPNTC *pRTVerts = this->m_pRTSemiCircleGlowModel.m_pPointer->GetVertexPointer();
		waterGlowQuad(pRTVerts, -400.0f, 400.0f, -300.0f, 1.0f, colour);
		this->m_pRTSemiCircleGlowModel.m_pPointer->UpdateModel(0, 4);
		this->m_pRTSemiCircleGlowModel.m_pPointer->DrawModel(0, &mtxWorldTransform, piViewport, 0);
	}
	if (this->m_bDrawHorizonGlow && PS2_HORIZON_GLOW_ON) {
		float side2[4];
		for (int l = 0; l < 4; l++) side2[l] = 0.0f;
		waterCross(side2, view, up);
		side2[3] = 0.0f;
		for (int l = 0; l < 4; l++) modelPos[l] = cameraPos[l] + view[l] * -900.0f;
		memcpy(AP_F4(mtxWorldTransform.m_Matrix.col[0]), side2, 16);
		memcpy(AP_F4(mtxWorldTransform.m_Matrix.col[1]), up, 16);
		memcpy(AP_F4(mtxWorldTransform.m_Matrix.col[2]), view, 16);
		memcpy(AP_F4(mtxWorldTransform.m_Matrix.col[3]), modelPos, 16);
		SStripVertexPNTC *pRTVerts = this->m_pRTHorizonGlowModel.m_pPointer->GetVertexPointer();
		AP_F4(sunColour.m_Vector)[3] = AP_F4(sunColour.m_Vector)[3] * 0.99211526f;   // 0x3f7dfa44
		colour = sunColour;
		if (WATER_DEBUG) AP_SET4(colour.m_Vector, 1.0f, 1.0f, 0.0f, 1.0f);
		waterGlowQuad(pRTVerts, -1200.0f, 1200.0f, -100.0f, 0.95f, colour);
		this->m_pRTHorizonGlowModel.m_pPointer->UpdateModel(0, 4);
		this->m_pRTHorizonGlowModel.m_pPointer->DrawModel(0, &mtxWorldTransform, piViewport, 0);
	}
	if (PS2_STENCIL_BUFFERING_ON && this->m_StencilClearHandle.handle_m != 0xffff0000u) {
		Sprite sprite;
		AP_SET4(sprite.colour.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
		sprite.positionX = 0.0f;
		sprite.positionY = 0.0f;
		sprite.sizeX = 1.0f;
		sprite.sizeY = 1.0f;
		sprite.topLeftU = 0.0f;
		sprite.topLeftV = 0.0f;
		sprite.bottomRightU = 1.0f;
		sprite.bottomRightV = 1.0f;
		SSpriteInstance spriteInstance;
		spriteInstance.numSprites = 1;
		spriteInstance.materialID = this->m_StencilClearHandle;
		spriteInstance.sprites = &sprite;
		spriteInstance.whichSubstance = 0;
		((CPS2Viewport *)piViewport.m_pPointer)->AddSpriteInstance(&spriteInstance);
	}
}

// 0x161b78 CWaterManager::DrawSeaSparkles
void CWaterManager::DrawSeaSparkles(MAm4ref m4CameraMatrix) {
	MAv4 cameraPosition;
	cameraPosition.m_Vector = m4CameraMatrix.m_Matrix.col[3];
	bool cameraInBox = this->IsCameraInWaterVisibilityBox(this->m_WaterVisibilityBoundingBoxes + 3,
		this->m_m4WaterVisibilityBoundingBoxTransforms[3], this->m_v4WaterVisibilityBoxColours[3], cameraPosition);
	if (!cameraInBox && this->m_pSeaSparkles != nullptr) {
		this->m_pSeaSparkles->m_Sparkles->m_bEmitterIsEmitting = false;
		MAv4 sunVector = ((CLifeEnvironment *)(_7hamster_g_aSingletons[0xaf]))->GetSunDirection();
		float sunX = AP_F4(sunVector.m_Vector)[0];
		float sunZ = AP_F4(sunVector.m_Vector)[2];
		float sunW = AP_F4(sunVector.m_Vector)[3];
		float invLength = 1.0f / sqrtf(sunX * sunX + 0.0f + sunZ * sunZ + sunW * sunW);
		float centreX = AP_F4(m4CameraMatrix.m_Matrix.col[3])[0] + sunX * invLength * -30.0f;
		float centreZ = AP_F4(m4CameraMatrix.m_Matrix.col[3])[2] + sunZ * invLength * -30.0f;
		CParticlesEmitter *emitter = this->m_pSeaSparkles->m_Sparkles;
		emitter->m_vEmitterPosition[0].fX = -10.0f + centreX;
		emitter->m_vEmitterPosition[3].fZ = -180.0f + centreZ;
		emitter->m_vEmitterPosition[0].fY = -1.7f;
		emitter->m_vEmitterPosition[0].fZ = centreZ;
		emitter->m_vEmitterPosition[1].fX = 10.0f + centreX;
		emitter->m_vEmitterPosition[1].fY = -1.7f;
		emitter->m_vEmitterPosition[1].fZ = centreZ;
		emitter->m_vEmitterPosition[2].fX = -80.0f + centreX;
		emitter->m_vEmitterPosition[2].fY = -1.7f;
		emitter->m_vEmitterPosition[2].fZ = -180.0f + centreZ;
		emitter->m_vEmitterPosition[3].fX = 80.0f + centreX;
		emitter->m_vEmitterPosition[3].fY = -1.7f;
		this->m_pSeaSparkles->m_Sparkles->m_bEmitterIsEmitting = true;
	}
}

// 0x161de8 CWaterManager::CalculateRow
void CWaterManager::CalculateRow(struct SStripVertexPNTC *row, int rowWidth, struct SinCosVal *data, struct WaveData *wave) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SinCosVal prev[2];
	// int prev1;
	// int prev2;
	// struct SStripVertexPNTC &vertex;
	// struct WaveData *wave;
	// int z;
  float sinA2;
  float sinA3;
  float cosA2;
  float cosA3;
  float sinB2;
  float sinB3;
  float cosB2;
  float cosB3;
  SinCosVal *pSVar9;
  float *pfVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  float fVar19;
  SinCosVal prev [2];
  
  sinA2 = data->sinA;
  cosA2 = data->cosA;
  sinB2 = data->sinB;
  cosB2 = data->cosB;
  prev[0].sinA = sinA2;
  prev[0].cosA = cosA2;
  prev[0].sinB = sinB2;
  prev[0].cosB = cosB2;
  sinA3 = data[1].sinA;
  cosA3 = data[1].cosA;
  sinB3 = data[1].sinB;
  cosB3 = data[1].cosB;
  prev[1].sinA = sinA3;
  prev[1].cosA = cosA3;
  prev[1].sinB = sinB3;
  prev[1].cosB = cosB3;
  fVar14 = row->normal[0];
  fVar16 = row->normal[2];
  row->pos[1] = row->pos[1] + wave->halfSize * (cosA2 - cosB2);
  fVar15 = row[1].pos[1];
  fVar17 = row[1].normal[0];
  fVar18 = row[1].normal[2];
  row->normal[0] = fVar14 + wave->halfSize * (wave->CX * sinA2 - wave->DX * sinB2);
  row->normal[2] = fVar16 + wave->halfSize * (wave->CZ * sinA2 - wave->DZ * sinB2);
  row[1].pos[1] = fVar15 + wave->halfSize * (cosA3 - cosB3);
  row[1].normal[0] = fVar17 + wave->halfSize * (wave->CX * sinA3 - wave->DX * sinB3);
  row[1].normal[2] = fVar18 + wave->halfSize * (wave->CZ * sinA3 - wave->DZ * sinB3);
  if (2 < rowWidth) {
    iVar11 = rowWidth + -2;
    pfVar10 = row[2].normal + 2;
    iVar12 = 1;
    iVar13 = 0;
    do {
      fVar15 = wave->scaleCZ;
      pSVar9 = prev + iVar13;
      fVar14 = wave->scaleDZ;
      fVar16 = wave->halfSize;
      fVar17 = pfVar10[-4];
      iVar11 = iVar11 + -1;
      pSVar9->sinA = fVar15 * prev[iVar12].sinA - pSVar9->sinA;
      fVar18 = pfVar10[-2];
      fVar19 = *pfVar10;
      prev[iVar13].cosA = fVar15 * prev[iVar12].cosA - prev[iVar13].cosA;
      prev[iVar13].sinB = fVar14 * prev[iVar12].sinB - prev[iVar13].sinB;
      prev[iVar13].cosB = fVar14 * prev[iVar12].cosB - prev[iVar13].cosB;
      fVar15 = prev[iVar13].sinB;
      fVar14 = pSVar9->sinA;
      pfVar10[-4] = fVar17 + fVar16 * (prev[iVar13].cosA - prev[iVar13].cosB);
      pfVar10[-2] = fVar18 + wave->halfSize * (wave->CX * fVar14 - wave->DX * fVar15);
      *pfVar10 = fVar19 + wave->halfSize * (wave->CZ * fVar14 - wave->DZ * fVar15);
      pfVar10 = pfVar10 + 0xc;
      iVar12 = iVar13;
      iVar13 = (iVar13 + 1) % 2;
    } while (iVar11 != 0);
  }
  return;
}

// 0x162080 CWaterManager::Draw
void CWaterManager::Draw(struct CAutoPtr_const_IRuntimeModelModule_int_ piModelContainer) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SinCosVal (*waveSeeds)[3][2];
	// struct SStripVertexPNTC *pRTVerts;
	// int nVertsPerRow;
	// int prev1;
	// int prev2;
	// float xPos;
	// float texU;
	// float startC;
	// float startD;
	// MAreal in1;
	// MAreal in2;
	// long128 dummyVec;
	// MAreal dummy;
	// long128 vec1;
	// int modelNum;
	// int x;
	// int endPos;
	// Hand-written from the asm (0x162080)
	if (!this->m_bUpdateWaterMesh) return;
	SStripVertexPNTC *pRTVerts = this->m_pRTNearWaterModel.m_pPointer->GetVertexPointer();
	int nVertsPerRow = this->m_iMeshSideLength * 2 + 2;
	for (int w = 0; w < 3; w++) {
		const WaveData &wave = this->m_waves[w];
		float startC = (wave.CX * this->m_fXStart + wave.CZ * this->m_fZStart) + this->m_fCurrentTime * wave.CT;
		float startD = (wave.DX * this->m_fXStart + wave.DZ * this->m_fZStart) + this->m_fCurrentTime * wave.DT;
		waterSinCos2(s_waterScratchSeeds[0][w][0], startC, startD);
		waterSinCos2(s_waterScratchSeeds[0][w][1], startC + wave.CZ, startD + wave.DZ);
		startC = startC + wave.CX;
		startD = startD + wave.DX;
		waterSinCos2(s_waterScratchSeeds[1][w][0], startC, startD);
		startC = startC + wave.CZ;
		startD = startD + wave.DZ;
		waterSinCos2(s_waterScratchSeeds[1][w][1], startC, startD);
	}
	float xPos = this->m_fXStart;
	float texU = this->m_v2StartTexCoords.m_Vector.v[0];
	this->CalculateRowAllWaves(s_waterScratchRows[0], s_waterScratchSeeds[0], xPos, texU);
	int prev1 = 0;
	int prev2 = 1;
	for (int modelNum = 0; modelNum < 2; modelNum++) {
		int side = this->m_iMeshSideLength;
		int endPos = side / 2 - modelNum * ((side + 1) % 2);
		int x = 0;
		for (; x < endPos; x++) {
			texU = texU + this->m_fTexScale;
			xPos = xPos + this->m_fScale;
			SStripVertexPNTC *row = s_waterScratchRows[prev2];
			this->CalculateRowAllWaves(row, s_waterScratchSeeds[prev2], xPos, texU);
			this->WriteStripedRow(pRTVerts + x * nVertsPerRow, x % 2, s_waterScratchRows[prev1], row);
			for (int w = 0; w < 3; w++) {
				const WaveData &wave = this->m_waves[w];
				for (int j = 0; j < 2; j++) {
					SinCosVal &o = s_waterScratchSeeds[prev1][w][j];
					const SinCosVal &c = s_waterScratchSeeds[prev2][w][j];
					o.sinA = wave.scaleCX * c.sinA - o.sinA;
					o.cosA = wave.scaleCX * c.cosA - o.cosA;
					o.sinB = wave.scaleDX * c.sinB - o.sinB;
					o.cosB = wave.scaleDX * c.cosB - o.cosB;
				}
			}
			int next = (prev1 + 1) % 2;
			prev2 = prev1;
			prev1 = next;
		}
		const_cast<IRuntimeModelModule *>(piModelContainer.m_pPointer)->UpdateModel(modelNum, nVertsPerRow * x);
	}
}

// 0x162658 CWaterManager::CalculateRowAllWaves
void CWaterManager::CalculateRowAllWaves(struct SStripVertexPNTC *row, struct SinCosVal (&seeds)[3][2], float xPos, float texU) {
	WaveData *wave = this->m_waves;
	memset(row, 0, this->m_iMeshSideLength * sizeof(SStripVertexPNTC));
	for (int seedIndex = 0; seedIndex < 3; seedIndex++) {
		CalculateRow(row, this->m_iMeshSideLength, seeds[seedIndex], wave);
		wave++;
	}
	float zPos = this->m_fZStart;
	float texV = this->m_v2StartTexCoords.m_Vector.v[1];
	for (int i = 0; i < this->m_iMeshSideLength; i++) {
		float normalZ = row->normal[2];
		float normalX = row->normal[0];
		row->pos[0] = xPos;
		row->pos[2] = zPos;
		float height = row->pos[1] * this->m_fYScale + this->m_fWaterHeight;
		float normalLength = sqrtf(normalX * normalX + normalZ * normalZ + 1.0f);
		row->pos[1] = height;
		row->normal[2] = normalZ / normalLength;
		row->normal[0] = normalX / normalLength;
		row->normal[1] = 1.0f / normalLength;
		float toCameraX = xPos - this->m_fCameraX;
		float toCameraY = height - this->m_fCameraY;
		float toCameraZ = zPos - this->m_fCameraZ;
		float distanceSquared = toCameraX * toCameraX + toCameraY * toCameraY + toCameraZ * toCameraZ;
		float fade = 1.0f - distanceSquared / this->m_fRangeFactor;
		float red = this->m_fWaterRed;
		if (fade < 0.0f) {
			fade = 0.0f;
		}
		row->colour[0] = red;
		float green = this->m_fWaterGreen;
		row->colour[1] = green;
		float blue = this->m_fWaterBlue;
		row->colour[2] = blue;
		row->colour[3] = this->m_fWaterAlpha * fade;
		if (this->m_bSpecular != false) {
			float distance = sqrtf(distanceSquared);
			float halfX = toCameraX / distance + this->m_fLightX;
			float halfY = toCameraY / distance + this->m_fLightY;
			float halfZ = toCameraZ / distance + this->m_fLightZ;
			float halfLength = sqrtf(halfX * halfX + halfY * halfY + halfZ * halfZ);
			float specular = -(normalX / normalLength) * (halfX / halfLength)
				+ -(1.0f / normalLength) * (halfY / halfLength)
				+ -(normalZ / normalLength) * (halfZ / halfLength);
			if (0.0f < specular) {
				specular = specular * specular * specular * specular;
				specular = specular * specular;
				fade = specular * specular * fade;
				red = red + this->m_fSpecColourR * fade;
				row->colour[0] = red;
				row->colour[1] = green + this->m_fSpecColourG * fade;
				row->colour[2] = blue + this->m_fSpecColourB * fade;
				if (1.0f < red) {
					row->colour[0] = 1.0f;
				}
				if (1.0f < row->colour[1]) {
					row->colour[1] = 1.0f;
				}
				if (1.0f < row->colour[2]) {
					row->colour[2] = 1.0f;
				}
			}
		}
		row->uv[1] = texV;
		row->uv[0] = texU;
		row = row + 1;
		texV = texV + this->m_fTexScale;
		zPos = zPos + this->m_fScale;
	}
}

// 0x162978 CWaterManager::WaterVisibility
bool CWaterManager::WaterVisibility() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 v4CameraPos;
	// struct MAv4 v4CameraDir;
	// struct STerrainInformation *pPositionInfo;
	// bool bCameraIsInBox;
	// uint32_t uiCurBox;
	// MAreal result;
	// MAreal dummy;
	// Hand-written from the asm (0x162978)
	if (!bMatrixCameraStore) {
		GameCamera *pCamera = GameCamera::GetInstance();
		m4Camera = pCamera->GetCameraMatrix();
	}
	MAv4 v4CameraDir;
	v4CameraDir.m_Vector = m4Camera.m_Matrix.col[2];
	MAv4 v4CameraPos;
	v4CameraPos.m_Vector = m4Camera.m_Matrix.col[3];
	bool bCameraIsInBox = false;
	for (uint32_t uiCurBox = 0; uiCurBox < 4; uiCurBox++) {
		bCameraIsInBox |= this->IsCameraInWaterVisibilityBox(&this->m_WaterVisibilityBoundingBoxes[uiCurBox], this->m_m4WaterVisibilityBoundingBoxTransforms[uiCurBox], this->m_v4WaterVisibilityBoxColours[uiCurBox], v4CameraPos);
	}
	if (bCameraIsInBox) {
		this->m_bPrevScanResult = false;
		return false;
	}
	const float *pos = AP_F4(v4CameraPos.m_Vector);
	const float *prev = AP_F4(this->m_v4PrevScanPos.m_Vector);
	float delta[4];
	for (int l = 0; l < 4; l++) delta[l] = pos[l] - prev[l];
	if (sqrtf(fabsf(waterDot4(delta, delta))) < 0.5f) return this->m_bPrevScanResult;   // PS2 sqrt.s = sqrt(|x|)
	if (pos[1] <= -2.0f) {
		this->m_bPrevScanResult = false;
		return false;
	}
	if (18.0f < pos[1]) {
		this->m_bPrevScanResult = false;
		return false;
	}
	const float *dirIn = AP_F4(v4CameraDir.m_Vector);
	float dot3 = (dirIn[0] * dirIn[0] + dirIn[1] * dirIn[1]) + dirIn[2] * dirIn[2];
	float q = waterRsqrtQ(dot3);
	float dir[4];
	for (int l = 0; l < 4; l++) dir[l] = dirIn[l] * q;
	float *p0 = AP_F4(this->m_v4TerrainScanPoints[0].m_Vector);
	float *p1 = AP_F4(this->m_v4TerrainScanPoints[1].m_Vector);
	float *p2 = AP_F4(this->m_v4TerrainScanPoints[2].m_Vector);
	float *p3 = AP_F4(this->m_v4TerrainScanPoints[3].m_Vector);
	float *p4 = AP_F4(this->m_v4TerrainScanPoints[4].m_Vector);
	float *p5 = AP_F4(this->m_v4TerrainScanPoints[5].m_Vector);
	float *p6 = AP_F4(this->m_v4TerrainScanPoints[6].m_Vector);
	float back[4];
	for (int l = 0; l < 4; l++) {
		p0[l] = pos[l] + dir[l] * 3.0f;
		p2[l] = pos[l] + dir[l] * -20.0f;
		back[l] = pos[l] + dir[l] * -10.0f;
	}
	float y0 = p0[1];
	float y2 = p2[1];
	this->m_v4PrevScanPos = v4CameraPos;
	memcpy(p3, back, 16);
	memcpy(p1, back, 16);
	p2[1] = y2 + 2.0f;
	p0[1] = y0 - 2.0f;
	const float *side = AP_F4(m4Camera.m_Matrix.col[0]);
	float far2[4];
	memcpy(far2, p2, 16);
	for (int l = 0; l < 4; l++) {
		p4[l] = back[l];
		p3[l] = back[l] + side[l] * 15.0f;
		p5[l] = far2[l];
		p4[l] = back[l] - side[l] * 15.0f;
		p6[l] = far2[l];
		p5[l] = far2[l] + side[l] * 10.0f;
		p6[l] = far2[l] - side[l] * 10.0f;
	}
	this->m_bTerrainActivePoints[this->m_uiCurTerrainPosScan] = false;
	STerrainInformation *pPositionInfo = nullptr;
	((CTerrainSearch *)_7hamster_g_aSingletons[0x5b])->GetTerrainInformation(this->m_v4TerrainScanPoints[this->m_uiCurTerrainPosScan], pPositionInfo);
	float fWaterHeight = pPositionInfo->fWaterHeight;
	if (pPositionInfo->fHeight < fWaterHeight && -2.1f < fWaterHeight && fWaterHeight < -1.9f)
		this->m_bTerrainActivePoints[this->m_uiCurTerrainPosScan] = true;
	this->m_uiCurTerrainPosScan = this->m_uiCurTerrainPosScan + 1;
	if (!(this->m_uiCurTerrainPosScan < 7)) this->m_uiCurTerrainPosScan = 0;
	for (int i = 0; i < 7; i++) {
		if (this->m_bTerrainActivePoints[i]) {
			this->m_bPrevScanResult = true;
			return true;
		}
	}
	this->m_bPrevScanResult = false;
	return false;
}

// 0x162d48 CWaterManager::CreateWaterRTModel
void CWaterManager::CreateWaterRTModel(struct CAutoPtr_IRuntimeModelModule_int_ &piRTModel, struct PI_MATERIAL_HANDLE hMaterial, uint uiNumModels, uint uiNumVerts) {
	auto *piRTModel__p = &piRTModel;
  IRuntimeModelModule *pIVar1;
  
                    /* end of inlined section */
  if (WATER_DEBUG) {
    hMaterial.handle_m = 0xffff0012;
  }
  pIVar1 = (IRuntimeModelModule *)((((CRuntimeModelManager *)(_7hamster_g_aSingletons[6]))->CreateRuntimeModelModule((EStripType)(0), uiNumModels, uiNumVerts, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(hMaterial.handle_m)})).m_pPointer);
  piRTModel__p->m_pPointer = pIVar1;
  return;
}

// 0x162db0 CWaterManager::Step
void CWaterManager::Step() {
  bool waterVisibility;
  
  waterVisibility = this->WaterVisibility();
  this->m_bWaterVisible = waterVisibility;
  return;
}

// 0x162dd8 CWaterManager::Draw
void CWaterManager::Draw(MAm4ref m4CameraMatrix, struct CAutoPtr_IViewport_int_ piViewport) {
	if (this->m_bWaterVisible != false) {
		DrawNearWater(m4CameraMatrix, piViewport);
	}
	DrawSeaSparkles(m4CameraMatrix);
	DrawHorizonGlow(m4CameraMatrix, CAutoPtr_IViewport_Draw_int_{piViewport.m_pPointer});
}

// 0x162e40 CWaterManager::GetSeaLevel
float CWaterManager::GetSeaLevel() {
  return -2.0f;
}

// 0x162e68 CWaterManager::WriteStripedRow
void CWaterManager::WriteStripedRow(struct SStripVertexPNTC *meshSeg, int direction, struct SStripVertexPNTC *row1, struct SStripVertexPNTC *row2) {
	// locals in the PS2 build (incl. inlined callees):
	// int z;
	// int nSideLengthMinusOne;
	// int zBy2;
	// Hand-written from the asm (0x162e68)
	int nSideLengthMinusOne = this->m_iMeshSideLength - 1;
	int zBy2 = 0;
	if (direction == 0) {
		for (int z = 0; z < this->m_iMeshSideLength; z++) {
			meshSeg[zBy2] = row1[nSideLengthMinusOne - z];
			meshSeg[zBy2 + 1] = row2[nSideLengthMinusOne - z];
			zBy2 += 2;
		}
		meshSeg[zBy2] = row2[0];
		meshSeg[zBy2 + 1] = row2[0];
	} else {
		for (int z = 0; z < this->m_iMeshSideLength; z++) {
			meshSeg[zBy2] = row2[z];
			meshSeg[zBy2 + 1] = row1[z];
			zBy2 += 2;
		}
		meshSeg[zBy2] = row1[nSideLengthMinusOne];
		meshSeg[zBy2 + 1] = row2[nSideLengthMinusOne];
	}
}

