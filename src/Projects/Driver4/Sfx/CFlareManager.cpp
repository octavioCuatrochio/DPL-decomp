// STATUS: PORTED intended: PC sizes (remaining FAILs are only allocation sizes / raw bytes holding 8-byte pointers or vptrs; reviewed 2026-12-11)
// bucket: manual   PS2 file: Projects/Driver4/Sfx/CFlareManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/CFlareManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <new>

// 0x200e60 CFlareManager::~CFlareManager
CFlareManager::~CFlareManager() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
	// PS2: vtable store (CFlareManager), no PC equivalent.
	if (this->m_pBucket != nullptr) {
		delete this->m_pBucket;   // deleting destructor (0x2c5d88, flag 3)
		this->m_pBucket = nullptr;
	}
	IModelContainer *container = this->m_piRTMMC.m_pPointer;
	if (container != nullptr) {
		CAutoPtr_IDrawToModelContainer_int_ noDraw;
		noDraw.m_pPointer = nullptr;
		container->SetDrawInterface(noDraw);
		CDeleteRuntimeModelContainer *task = (CDeleteRuntimeModelContainer *)operator_new(sizeof(CDeleteRuntimeModelContainer), const_cast<char *>("z:/Projects/Driver4/Sfx/CFlareManager.cpp"), 0x94);
		new (task) CDeleteRuntimeModelContainer();   // PS2: vtable store only
		container = this->m_piRTMMC.m_pPointer;
		task->m_piContainer.m_pPointer = container;
		container->UnRegisterData();
		((CTaskManager *)_7hamster_g_aSingletons[ESingletonType_TaskManager])->AddTask(CAutoPtr_ITask_int_{task});
		this->m_piRTMMC.m_pPointer = nullptr;
	}
	// PS2: vtable store (IInterface); the deleting variant's __builtin_delete is C++ delete's job.
}

// 0x200f60 CFlareManager::Initialise
void CFlareManager::Initialise(bool bEnabled) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SRTModel createmodel;
	// struct CFlareManager *pToCopy;
	// struct CFlareManager *from;
	// struct CFlareManager *p;
	// struct IDrawToModelContainer *from;
	// unsigned int containerId;
	// The PS2 builds its constants from VU0 vf0 = (0,0,0,1): the matrices become identity, not zero.
	this->m_bIsNight = bEnabled;
	AP_SET4(this->m_v4CamPos.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(this->m_CameraMatrix.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(this->m_CameraMatrix.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
	AP_SET4(this->m_CameraMatrix.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
	AP_SET4(this->m_CameraMatrix.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
	this->m_FOV = 90.0f;
	AP_SET4(this->m_m4Identity.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(this->m_m4Identity.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
	AP_SET4(this->m_m4Identity.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
	AP_SET4(this->m_m4Identity.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
	this->m_fStepFraction = 0.0f;
	this->m_FlaresDrawn = 0;
	this->m_cfov = 0.0f;
	this->m_sfov = 0.0f;
	this->m_Substance = 0;
	this->m_piRTMMC.m_pPointer = nullptr;
	this->m_pBucket = nullptr;
	SRTModel createmodel;
	createmodel.nModelContainerID = 0x42e;
	createmodel.nNumRTModels = 1;
	createmodel.nNumVerticesPerRTModel = 0x100;
	createmodel.hMaterial.handle_m = 0x3b0010;
	createmodel.eType = ST_QUAD_LIST;
	IRenderer *renderer = (IRenderer *)_7hamster_g_aSingletons[4];
	this->m_piRTMMC.m_pPointer = renderer->CreateModelContainer(MC_RUNTIMEGEOM, &createmodel).m_pPointer;
	if (this->m_piRTMMC.m_pPointer != nullptr) {
		CAutoPtr_IDrawToModelContainer_int_ self;
		self.m_pPointer = this;
		this->m_piRTMMC.m_pPointer->SetDrawInterface(self);
		PI_MODEL_HANDLE hModel;
		hModel.handle_m = (uint32)createmodel.nModelContainerID << 0x10;
		void *mem = operator_new(sizeof(cQuadDecalBucket), const_cast<char *>("z:/Projects/Driver4/Sfx/CFlareManager.cpp"), 0xca);
		PI_MATERIAL_HANDLE hMat;
		hMat.handle_m = 0x3b0010;
		this->m_pBucket = new (mem) cQuadDecalBucket(0x40, hModel, hMat, this->m_piRTMMC, nullptr);
	}
}

// 0x2010b8 CFlareManager::PreDraw
void CFlareManager::PreDraw(struct CAutoPtr_IViewport_Draw_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// float result;
	// int128_t vec1;
	CPS2Viewport *viewport = (CPS2Viewport *)piViewport.m_pPointer;
	MAm4 &camera = viewport->CPS2Viewport::GetCameraToWorldTransform();
	this->m_CameraMatrix.m_Matrix.col[0] = camera.m_Matrix.col[0];
	this->m_CameraMatrix.m_Matrix.col[1] = camera.m_Matrix.col[1];
	this->m_CameraMatrix.m_Matrix.col[2] = camera.m_Matrix.col[2];
	this->m_CameraMatrix.m_Matrix.col[3] = camera.m_Matrix.col[3];
	float fov = viewport->CPS2Viewport::GetFOV();
	this->m_FlaresDrawn = 0;
	this->m_FOV = fov;
	this->m_fStepFraction = *(float *)_7hamster_g_aSingletons[ESingletonType_Time];
	this->m_sfov = vu0_sin(fov);                           // vcallms 0x478
	this->m_cfov = vu0_cos(fov * 0.5f) * BITCAST(float, 0x3f666666u);   // vcallms 0x530, * 0.9f
	cQuadDecalBucket *bucket = this->m_pBucket;
	if (bucket != nullptr) {
		bucket->m_nQuads = 0;
		bucket->m_Next = 0;
	}
}

namespace {
inline void FlareLoad(const struct MAv4 &v, float out[4]) { memcpy(out, &v.m_Vector, 16); }
inline void FlareStore(struct MAv4 &v, const float in[4]) { memcpy(&v.m_Vector, in, 16); }
inline float FlareMax(float a, float b) { return a > b ? a : b; }   // max.s
inline float FlareMin(float a, float b) { return a < b ? a : b; }   // min.s
// one inlined "if (m_FlaresDrawn < 64) DrawFlare(flareme, camera pos, camera dir, ...)" block
inline void FlareDraw(CFlareManager *self, const struct MAv4 &pos, const struct MAv4 &colour, float size, float dist) {
	if (!(self->m_FlaresDrawn < 0x40)) return;
	struct FLARE_DATA flareme = {};
	flareme.v4WorldPos = pos;
	flareme.v4Colour = colour;
	flareme.fSizeOnScreen = size;
	flareme.fDistTowardCamera = dist;
	flareme.isdirectional = false;
	struct MAv4 camPos, camDir;
	camPos.m_Vector = self->m_CameraMatrix.m_Matrix.col[3];
	camDir.m_Vector = self->m_CameraMatrix.m_Matrix.col[2];
	self->DrawFlare(flareme, camPos, camDir, self->m_cfov, self->m_sfov, self->m_fStepFraction, self->m_FlaresDrawn);
}
inline float FlareW(const struct MAv4 &v) { float f[4]; FlareLoad(v, f); return f[3]; }
inline void FlareSetW(struct MAv4 &v, float w) { float f[4]; FlareLoad(v, f); f[3] = w; FlareStore(v, f); }
}

// 0x201188 CFlareManager::DrawFlare
void CFlareManager::DrawFlare(struct FLARE_DATA &drawflare, MAv4ref v4CameraPos, MAv4ref v4CameraDir, float unused3, MAreal cfov, MAreal sfov, uint &count) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 matFlare;
	// struct MAv4 vecToCam;
	// MAreal dtc;
	// struct MAv4 colour;
	// MAreal scale;
	// MAreal bright;
	// struct MAv4 vert1;
	// struct MAv4 vert2;
	// struct MAv4 vert3;
	// struct MAv4 vert4;
	// MAreal V1;
	// MAreal V2;
	// MAreal result;
	// MAreal s;
	// MAreal dummy;
	// float fovf;
	// MAreal y;
	// uint128_t t1;
	// uint128_t t2;
	// Register use (asm): the first float ($f12, dpl.h name unused3) is the view-cone cosine (m_cfov), the
	// second ($f13, dpl.h name cfov) is m_sfov, the third ($f14, dpl.h name sfov, m_fStepFraction) is unused.
	const float coneCos = unused3;
	const float sinFov = cfov;
	(void)sfov;
	float pos[4], dir[4], cam[4], camDir[4];
	FlareLoad(drawflare.v4WorldPos, pos);
	pos[3] = 1.0f;                                  // vmul.w vf8, vf0, vf0
	FlareLoad(drawflare.v4WorldDir, dir);
	dir[3] = 0.0f;                                  // vsub.w vf7, vf0, vf0
	FlareLoad(v4CameraPos, cam);
	FlareLoad(v4CameraDir, camDir);
	float diff[4];
	for (int i = 0; i < 4; i++) diff[i] = cam[i] - pos[i];
	float dtc = sqrtf(((diff[0] * diff[0] + diff[1] * diff[1]) + diff[2] * diff[2]) + diff[3] * diff[3]);
	float inv = 1.0f / dtc;
	float toCam[4];
	for (int i = 0; i < 4; i++) toCam[i] = diff[i] * inv;
	float facing = ((toCam[0] * camDir[0] + toCam[1] * camDir[1]) + toCam[2] * camDir[2]) + toCam[3] * camDir[3];
	if (facing < coneCos) return;
	// matFlare: col0 = normalised (toCam.z, 0, -toCam.x, 0), col1 = (0,1,0,0), col2 = toCam, col3 = position
	float c0[4] = {toCam[2], 0.0f, -toCam[0], 0.0f};
	float q = 1.0f / sqrtf(((c0[0] * c0[0] + c0[1] * c0[1]) + c0[2] * c0[2]) + c0[3] * c0[3]);   // vrsqrt
	for (int i = 0; i < 4; i++) c0[i] = c0[i] * q;
	const float c1[4] = {0.0f, 1.0f, 0.0f, 0.0f};
	float colour[4];
	FlareLoad(drawflare.v4Colour, colour);
	float scale, bright;
	if (drawflare.isdirectional) {
		float along = ((toCam[0] * dir[0] + toCam[1] * dir[1]) + toCam[2] * dir[2]) + toCam[3] * dir[3];
		float d = fabsf((dtc - 15.0f) * sinFov * vu0_from_bits(0x3fb504f2u));
		along = FlareMax(along, 0.0f);
		float fade = 1.0f - d * vu0_from_bits(0x3bda740eu);
		bright = FlareMin(FlareMax(d * vu0_from_bits(0x3d088889u), 0.5f), 1.0f);
		fade = FlareMax(fade, 0.0f);
		bright = bright * along * g_CarFlareXtraBright;
		scale = g_CarFlareXtraBig * (FlareMax(fade * fade, vu0_from_bits(0x3ecccccdu)) * 2.5f);
		scale = scale * along;
	} else {
		float d = dtc * sinFov * vu0_from_bits(0x3fb504f2u);
		float fade = 1.0f - d * vu0_from_bits(0x3bda740eu);
		bright = FlareMin(FlareMax(d * vu0_from_bits(0x3c5a740eu), 0.5f), 1.0f);
		fade = FlareMax(fade, 0.0f);
		scale = FlareMax(fade * fade, vu0_from_bits(0x3edb6db8u)) * 7.0f;
	}
	if (scale <= 0.0f) return;
	if (bright <= 0.0f) return;
	float half = drawflare.fSizeOnScreen * (scale * 0.5f);
	colour[3] = colour[3] * FlareMin(bright, 1.0f);
	float dist = drawflare.fDistTowardCamera;
	float c3[4];
	for (int i = 0; i < 4; i++) c3[i] = pos[i] + toCam[i] * dist;
	const float corner[4][2] = {{0.0f - half, half}, {half, half}, {0.0f - half, 0.0f - half}, {half, 0.0f - half}};
	struct MAv4 verts[4];
	for (int k = 0; k < 4; k++) {
		float v[4];
		for (int i = 0; i < 4; i++)
			v[i] = ((c0[i] * corner[k][0] + c1[i] * corner[k][1]) + toCam[i] * 0.0f) + c3[i] * 1.0f;
		FlareStore(verts[k], v);
	}
	struct MAv4 vecToCam, colourV;
	FlareStore(vecToCam, toCam);
	FlareStore(colourV, colour);
	float V1, V3;
	if (drawflare.isdirectional) {
		V1 = 0.0f;
		V3 = 0.5f;
	} else {
		V1 = 0.5f;
		V3 = 1.0f;
	}
	this->m_pBucket->AddQuadNoUpdate(verts[0], vecToCam, 0.0f, V1, colourV, verts[1], vecToCam, 1.0f, V1, colourV,
	                                 verts[2], vecToCam, 0.0f, V3, colourV, verts[3], vecToCam, 1.0f, V3, colourV);
	count = count + 1;
}

// 0x2015e0 CFlareManager::CreateSirenFlashFlare
void CFlareManager::CreateSirenFlashFlare(MAv4ref posin, MAv4ref pos2in, MAv4ref colourin, MAv4ref colour2in, float fade, float size1, float size2, float size3, float flashbright, bool b2in1lights) {
	// locals in the PS2 build (incl. inlined callees):
	// float sfade;
	// struct MAv4 colour;
	// struct MAv4 colour2;
	// struct FLARE_DATA flareme;
	// float fSizeOnScreen;
	// struct MAv4 flcol;
	float sfade = 1.0f - fade;
	sfade = 1.0f - (sfade * sfade) * sfade;
	float half = sfade * 0.5f + 0.5f;
	struct MAv4 colour = colourin;
	struct MAv4 colour2 = colour2in;
	FlareSetW(colour, FlareW(colour) * half);
	FlareDraw(this, posin, colour, size1 * sfade, 0.75f);
	FlareSetW(colour, FlareMin((sfade + fade) * 0.5f, 1.0f));
	FlareDraw(this, posin, colour, size2, 0.75f);
	struct MAv4 flcol = colour;
	FlareSetW(flcol, flashbright * fade);
	FlareDraw(this, posin, flcol, size3, 1.5f);
	if (b2in1lights) {
		float sfade2 = 1.0f - sfade;
		FlareSetW(colour2, FlareW(colour2) * (1.0f - half));
		FlareDraw(this, pos2in, colour2, size1 * sfade2, 0.75f);
		float fade2 = 1.0f - fade;
		FlareSetW(colour2, FlareMin((sfade2 + fade2) * 0.5f, 1.0f));
		FlareDraw(this, pos2in, colour2, size2, 0.75f);
		struct MAv4 flcol2 = colour2;
		FlareSetW(flcol2, flashbright * fade2);
		FlareDraw(this, pos2in, flcol2, size3, 1.5f);
	}
}

// 0x201950 CIFlareManager::Initialise
void CIFlareManager::Initialise(bool b) {
  ((CFlareManager *)(this->m_pI))->Initialise(b);
  return;
}

// 0x201980 CIFlareManager::AddDirectionalFlare
void CIFlareManager::AddDirectionalFlare(MAv4ref v1, MAv4ref v2, float f1, float f2, MAv4ref v3) {
  ((CFlareManager *)(this->m_pI))->AddDirectionalFlare(v1, v2, f1, f2, v3);
  return;
}

// 0x2019a0 CIFlareManager::PreDraw
void CIFlareManager::PreDraw(struct CAutoPtr_IViewport_Draw_int_ piViewport) {
  ((CFlareManager *)(this->m_pI))->PreDraw(piViewport);
  return;
}

// 0x2019c0 CIFlareManager::Draw
void CIFlareManager::Draw(struct CAutoPtr_IViewport_Draw_int_ piViewport) {
  ((CFlareManager *)(this->m_pI))->CFlareManager::Draw(piViewport);
  return;
}

// 0x2019e0 CIFlareManager::CreateSirenFlashFlare
void CIFlareManager::CreateSirenFlashFlare(MAv4ref pos, MAv4ref pos2, MAv4ref colour, MAv4ref colour2, float fade, float size1, float size2, float size3, float flashbright, bool b2in1lights) {
  ((CFlareManager *)(this->m_pI))->CreateSirenFlashFlare(pos, pos2, colour, colour2, fade, size1, size2, size3, flashbright, b2in1lights);
  return;
}

// 0x201a00 CIFlareManager::SetFlareSubstance
void CIFlareManager::SetFlareSubstance(uint subst) {
  ((CFlareManager *)(this->m_pI))->SetFlareSubstance(subst);
  return;
}

// 0x201a20 CFlareManager::SetFlareSubstance
void CFlareManager::SetFlareSubstance(uint subst) {
  this->m_Substance = subst;
  return;
}

// 0x201a30 CFlareManager::AddDirectionalFlare
void CFlareManager::AddDirectionalFlare(MAv4ref v4WorldPos, MAv4ref v4WorldDir, float fSizeOnScreen, float fDistTowardCamera, MAv4ref v4Colour) {
	// locals in the PS2 build (incl. inlined callees):
	// struct FLARE_DATA flareme;
	if (!(this->m_FlaresDrawn < 0x40)) return;
	struct FLARE_DATA flareme = {};
	flareme.v4WorldPos = v4WorldPos;
	flareme.v4WorldDir = v4WorldDir;
	flareme.v4Colour = v4Colour;
	flareme.isdirectional = true;
	flareme.fSizeOnScreen = fSizeOnScreen;
	flareme.fDistTowardCamera = fDistTowardCamera;
	struct MAv4 camPos, camDir;
	camPos.m_Vector = this->m_CameraMatrix.m_Matrix.col[3];
	camDir.m_Vector = this->m_CameraMatrix.m_Matrix.col[2];
	this->DrawFlare(flareme, camPos, camDir, this->m_cfov, this->m_sfov, this->m_fStepFraction, this->m_FlaresDrawn);
}

// 0x201a90 CFlareManager::Draw
void CFlareManager::Draw(struct CAutoPtr_IViewport_Draw_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 matid;
  MAm4 matid;
  
  if (this->m_pBucket != (cQuadDecalBucket *)0x0) {
    AP_F4(matid.m_Matrix.col[3])[0] = 0.0f;
    AP_F4(matid.m_Matrix.col[3])[1] = 0.0f;
    AP_F4(matid.m_Matrix.col[3])[2] = 0.0f;
    AP_F4(matid.m_Matrix.col[3])[3] = 1.0f;
    AP_F4(matid.m_Matrix.col[0])[0] = 1.0f;
    AP_F4(matid.m_Matrix.col[0])[1] = 0.0f;
    AP_F4(matid.m_Matrix.col[0])[2] = 0.0f;
    AP_F4(matid.m_Matrix.col[0])[3] = 0.0f;
    AP_F4(matid.m_Matrix.col[2])[0] = 0.0f;
    AP_F4(matid.m_Matrix.col[2])[1] = 0.0f;
    AP_F4(matid.m_Matrix.col[2])[2] = 1.0f;
    AP_F4(matid.m_Matrix.col[2])[3] = 0.0f;
    AP_F4(matid.m_Matrix.col[1])[0] = 0.0f;
    AP_F4(matid.m_Matrix.col[1])[1] = 1.0f;
    AP_F4(matid.m_Matrix.col[1])[2] = 0.0f;
    AP_F4(matid.m_Matrix.col[1])[3] = 0.0f;
    ((cQuadDecalBucket *)(this->m_pBucket))->cQuadDecalBucket::Draw(piViewport, matid, (sPassLightsAround *)0x0, false, false, this->m_Substance);
  }
  return;
}

// 0x201b00 CFlareManager::Draw
void CFlareManager::Draw(struct CAutoPtr_IModelContainer_int_ piMC) {
  if (this->m_pBucket != nullptr) {
    ((cQuadDecalBucket *)(this->m_pBucket))->Update(piMC);
  }
  return;
}

