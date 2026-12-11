// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Sfx/cNewHeadLights.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/cNewHeadLights.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// VU0 vrsqrt Q = 1 / sqrt(|x|), one rounding toward zero, clamped to the VU max
static inline float vu0RsqrtQ(float x) {
	double r = 1.0 / __builtin_sqrt(__builtin_fabs((double)x));
	if (r >= 3.4028234663852886e38) return 3.4028234663852886e38f;
	float f = (float)r;
	if (__builtin_fabs((double)f) > r) f = __builtin_nextafterf(f, 0.0f);
	return f;
}

// 0x202290 CNewHeadLights::CNewHeadLights
CNewHeadLights::CNewHeadLights() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  bool bVar1;
  int iVar2;
  
  this->m_bSomethingToDraw = false;
  iVar2 = 1;
  do {
    bVar1 = iVar2 != -1;
    iVar2 = iVar2 + -1;
  } while (bVar1);
  AP_SET4((this->m_m4VehicleTransform).m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
  this->m_fIntensity = 1.0f;
  AP_SET4((this->m_m4VehicleTransform).m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
  AP_SET4((this->m_v4RightHLpos).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  (this->m_piRTHeadLights).m_pPointer = nullptr;
  AP_SET4((this->m_m4VehicleTransform).m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
  AP_SET4((this->m_m4VehicleTransform).m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
  AP_SET4((this->m_v4LeftHLpos).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
}

// 0x202328 CNewHeadLights::Draw
void CNewHeadLights::Draw(CViewport *piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct PHLineCollisionParameters lineParameters;
	// struct PHLineCollisionResult lineResults;
	// float distance;
	// struct MAv4 v4DirLeftHLtoRightHL;
	// struct MAv4 v4QuadMeshCorners[4];
	// struct MAv2 v2QuadTexCoords[4];
	// struct MAv4 v4QuadMeshColours[4];
	// struct MAm4 m4Transform;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal dummy;
	// MAreal x;
	// MAreal y;
	// struct MAv2 result;
	// uint uiCurVert;
	// CViewport *pToCopy;
	// CViewport *from;
	// CViewport *p;
	// Hand-written from the asm (0x202328)
	if (!this->m_bSomethingToDraw) return;
	const float *col0 = AP_F4(this->m_m4VehicleTransform.m_Matrix.col[0]);
	const float *col2 = AP_F4(this->m_m4VehicleTransform.m_Matrix.col[2]);
	float *left = AP_F4(this->m_v4LeftHLpos.m_Vector);
	float *right = AP_F4(this->m_v4RightHLpos.m_Vector);
	PHLineCollisionParameters lineParameters;
	PHLineCollisionResult lineResults;
	// drop both headlight points onto the ground (or water)
	{
		float *point = AP_F4(lineParameters.point.m_Vector);
		for (int l = 0; l < 3; l++) point[l] = 0.0f + (left[l] - col2[l] * 0.3f);
		point[3] = 0.0f;
		AP_SET4(lineParameters.direction.m_Vector, 0.0f, -1.0f, 0.0f, 0.0f);
		lineParameters.length = 5.0f;
		lineParameters.lineCheck = 0x20;
		lineParameters.exclude = nullptr;
		phLineCollision(g_physics_engine, &lineParameters, &lineResults, 1, 0.0f, nullptr, nullptr, 4);
		if (lineResults.water_intercept < 0.0f) lineResults.water_intercept = 5e+07f;
		float distance = lineResults.water_intercept < lineResults.intercept ? lineResults.water_intercept : lineResults.intercept;   // min.s
		left[1] = left[1] - distance;
		for (int l = 0; l < 3; l++) point[l] = 0.0f + (right[l] - col2[l] * 0.3f);
		point[3] = 0.0f;
		phLineCollision(g_physics_engine, &lineParameters, &lineResults, 1, 0.0f, nullptr, nullptr, 4);
		if (lineResults.water_intercept < 0.0f) lineResults.water_intercept = 5e+07f;
		distance = lineResults.water_intercept < lineResults.intercept ? lineResults.water_intercept : lineResults.intercept;
		right[1] = right[1] - distance;
	}
	sHeadlightsOnRoad &hl = this->m_PlayerCarHeadlights;
	// direction from the left headlight to the right one
	float v4DirLeftHLtoRightHL[4];
	{
		float d[4];
		if (!hl.lit[3]) {
			float k = hl.hwidth * 0.5f;
			for (int l = 0; l < 4; l++) d[l] = col0[l] * k;
			d[1] = 0.0f;
		} else {
			for (int l = 0; l < 4; l++) d[l] = right[l] - left[l];
		}
		float len2 = (d[0] * d[0] + d[1] * d[1]) + d[2] * d[2];
		float q = vu0RsqrtQ(len2);
		for (int l = 0; l < 4; l++) v4DirLeftHLtoRightHL[l] = d[l] * q;
	}
	const float *dir = v4DirLeftHLtoRightHL;
	const float *point = AP_F4(hl.point.m_Vector);
	float hw4 = hl.hwidth * 4.0f;
	float v4QuadMeshCorners[4][3];
	for (int l = 0; l < 3; l++) {
		float negSide = (0.0f - dir[l]) * hw4;
		float side = dir[l] * hw4;
		float ahead = col2[l] * hl.length;
		v4QuadMeshCorners[0][l] = point[l] + negSide;
		v4QuadMeshCorners[1][l] = point[l] + (negSide + ahead);
		v4QuadMeshCorners[2][l] = point[l] + side;
		v4QuadMeshCorners[3][l] = point[l] + (side + ahead);
	}
	MAv2 v2QuadTexCoords[4];
	v2QuadTexCoords[0].m_Vector.v[0] = 0.0f; v2QuadTexCoords[0].m_Vector.v[1] = 1.0f;
	v2QuadTexCoords[1].m_Vector.v[0] = 0.0f; v2QuadTexCoords[1].m_Vector.v[1] = 0.0f;
	v2QuadTexCoords[2].m_Vector.v[0] = 1.0f; v2QuadTexCoords[2].m_Vector.v[1] = 1.0f;
	v2QuadTexCoords[3].m_Vector.v[0] = 1.0f; v2QuadTexCoords[3].m_Vector.v[1] = 0.0f;
	float v4QuadMeshColours[4][4] = {};
	if (hl.lit[1]) {
		if (hl.lit[3]) {
			float a = this->m_fIntensity * hl.alpha;
			v4QuadMeshColours[0][0] = a; v4QuadMeshColours[0][1] = a; v4QuadMeshColours[0][2] = a; v4QuadMeshColours[0][3] = 1.0f;
		}
		float a = this->m_fIntensity * hl.alpha;
		v4QuadMeshColours[1][0] = a; v4QuadMeshColours[1][1] = a; v4QuadMeshColours[1][2] = a; v4QuadMeshColours[1][3] = 1.0f;
	}
	if (hl.lit[0]) {
		if (hl.lit[3]) {
			float a = this->m_fIntensity * hl.alpha;
			v4QuadMeshColours[2][0] = a; v4QuadMeshColours[2][1] = a; v4QuadMeshColours[2][2] = a; v4QuadMeshColours[2][3] = 1.0f;
		}
		float a = this->m_fIntensity * hl.alpha;
		v4QuadMeshColours[3][0] = a; v4QuadMeshColours[3][1] = a; v4QuadMeshColours[3][2] = a; v4QuadMeshColours[3][3] = 1.0f;
	}
	for (unsigned int uiCurVert = 0; uiCurVert < 4; uiCurVert++) {
		SStripVertexPNTC *vertex = this->m_piRTHeadLights.m_pPointer->GetVertexPointer() + uiCurVert;
		vertex->pos[0] = v4QuadMeshCorners[uiCurVert][0];
		vertex->pos[1] = v4QuadMeshCorners[uiCurVert][1];
		vertex->normal[0] = 0.0f;
		vertex->pos[2] = v4QuadMeshCorners[uiCurVert][2];
		vertex->normal[1] = 1.0f;
		vertex->normal[2] = 0.0f;
		vertex->uv[0] = v2QuadTexCoords[uiCurVert].m_Vector.v[0];
		vertex->uv[1] = v2QuadTexCoords[uiCurVert].m_Vector.v[1];
		for (int l = 0; l < 4; l++) vertex->colour[l] = v4QuadMeshColours[uiCurVert][l];
	}
	this->m_piRTHeadLights.m_pPointer->UpdateModel(0, 4);
	MAm4 m4Transform;
	AP_SET4(m4Transform.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(m4Transform.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
	AP_SET4(m4Transform.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
	AP_SET4(m4Transform.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
	CAutoPtr_IViewport_Draw_int_ viewport;
	viewport.m_pPointer = piViewport;
	this->m_piRTHeadLights.m_pPointer->DrawModel(0, &m4Transform, viewport, 0);
	this->m_bSomethingToDraw = false;
}

// 0x202960 CNewHeadLights::~CNewHeadLights
CNewHeadLights::~CNewHeadLights() {
  this->Shutdown();
  return;
}

// 0x2029a8 CNewHeadLights::Initialise
void CNewHeadLights::Initialise() {
  IRuntimeModelModule *pIVar1;
  
  pIVar1 = (IRuntimeModelModule *)((((CRuntimeModelManager *)(_7hamster_g_aSingletons[6]))->CreateRuntimeModelModule((EStripType)(4), 1, 0x1fa, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(0x3b001c)})).m_pPointer);
  (this->m_piRTHeadLights).m_pPointer = pIVar1;
  return;
}

// 0x202a00 CNewHeadLights::Step
void CNewHeadLights::Step() {
  return;
}

// 0x202a08 CNewHeadLights::PreDraw
void CNewHeadLights::PreDraw(struct CAutoPtr_IViewport_Draw_int_ unused0) {
  return;
}

// 0x202a10 CNewHeadLights::SetHeadlightsIntensity
void CNewHeadLights::SetHeadlightsIntensity(float &fIntensity) {
  this->m_fIntensity = fIntensity;
  return;
}

// 0x202a20 CNewHeadLights::AddHeadlights
void CNewHeadLights::AddHeadlights(struct sHeadlightsOnRoad &HeadLight, MAm4ref m4Vehicle, MAv4ref v4HLpos1, MAv4ref v4HLpos2) {
	// Hand-written from the asm (0x202a20)
	this->m_PlayerCarHeadlights = HeadLight;
	this->m_m4VehicleTransform = m4Vehicle;
	this->m_bSomethingToDraw = true;
	const float *a = AP_F4(v4HLpos1.m_Vector), *b = AP_F4(v4HLpos2.m_Vector);
	float *l = AP_F4(this->m_v4LeftHLpos.m_Vector), *r = AP_F4(this->m_v4RightHLpos.m_Vector);
	for (int i = 0; i < 4; i++) {
		const float *c0 = AP_F4(m4Vehicle.m_Matrix.col[0]), *c1 = AP_F4(m4Vehicle.m_Matrix.col[1]);
		const float *c2 = AP_F4(m4Vehicle.m_Matrix.col[2]), *c3 = AP_F4(m4Vehicle.m_Matrix.col[3]);
		l[i] = ((c0[i] * a[0] + c1[i] * a[1]) + c2[i] * a[2]) + c3[i] * a[3];
	}
	for (int i = 0; i < 4; i++) {
		const float *c0 = AP_F4(m4Vehicle.m_Matrix.col[0]), *c1 = AP_F4(m4Vehicle.m_Matrix.col[1]);
		const float *c2 = AP_F4(m4Vehicle.m_Matrix.col[2]), *c3 = AP_F4(m4Vehicle.m_Matrix.col[3]);
		r[i] = ((c0[i] * b[0] + c1[i] * b[1]) + c2[i] * b[2]) + c3[i] * b[3];
	}
}

// 0x202ad0 CNewHeadLights::Shutdown
void CNewHeadLights::Shutdown() {
  if ((this->m_piRTHeadLights).m_pPointer != (IRuntimeModelModule *)0x0) {
    ((CRuntimeModelManager *)(_7hamster_g_aSingletons[6]))->DeleteRuntimeModelModule(this->m_piRTHeadLights);
  }
  return;
}

