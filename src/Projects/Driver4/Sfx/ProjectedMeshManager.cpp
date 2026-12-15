// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Sfx/ProjectedMeshManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/ProjectedMeshManager.cpp
#include "dpl.h"
#include "vu0_vec.h"   // vu0_rsqrt: the PS2 rsqrt rounds the root to a float first
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <new>
#include <string.h>
#include <math.h>


// attractor::AccessorObject<attractor::pred::AlwaysTrue> (built inline on the PS2): the reference member has no
// constructor in dpl.h, so a local equivalent that forwards every result to the collector.
struct CPMMAlwaysTrueAccessor : public AccessorObjectBase {
	ICollector &m_collector;
	explicit CPMMAlwaysTrueAccessor(ICollector &collector) : m_collector(collector) { __vtable = nullptr; }
	void AddResult(struct attractor__Base &attractor, float distSq) override { m_collector.AddResult(attractor, distSq); }
};

// SAttractorTree is only forward-declared in dpl.h; its layout (all 16-bit fields, same on PC) from the asm:
// base, region id at +8, projected mesh index at +0xa.
struct CPMMTreeAttractor {
	struct attractor__Base m_base;
	struct attractor__RegionId m_region_id;
	uint16_t m_projected_mesh_index;
};
static_assert(sizeof(CPMMTreeAttractor) == 0xc, "tree attractor layout");

// 0x204db0 CProjectedMeshManager::~CProjectedMeshManager
CProjectedMeshManager::~CProjectedMeshManager() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;

  if ((this->m_piTreeShadowRTModel).m_pPointer != (IRuntimeModelModule *)0x0) {
    ((CRuntimeModelManager *)(_7hamster_g_aSingletons[6]))->DeleteRuntimeModelModule(this->m_piTreeShadowRTModel);
  }
  if ((this->m_piStreetLightRTModel).m_pPointer != (IRuntimeModelModule *)0x0) {
    ((CRuntimeModelManager *)(_7hamster_g_aSingletons[6]))->DeleteRuntimeModelModule(this->m_piStreetLightRTModel);
  }
  if ((this->m_piStreetLightFlaresRTModel).m_pPointer != (IRuntimeModelModule *)0x0) {
    ((CRuntimeModelManager *)(_7hamster_g_aSingletons[6]))->DeleteRuntimeModelModule(this->m_piStreetLightFlaresRTModel);
  }

  return;
}

// 0x204e80 CProjectedMeshManager::Initialise
struct CAutoPtr_CProjectedMeshManager_int_ CProjectedMeshManager::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CProjectedMeshManager *pToCopy;
	// struct CProjectedMeshManager *from;
	// struct CProjectedMeshManager *p;
	// struct IDrawToRuntimeModelModule *from;
	// uint128_t t1;
	// uint128_t t2;
  IRuntimeModelModule *pIVar1;
  
  pIVar1 = (IRuntimeModelModule *)((((CRuntimeModelManager *)(_7hamster_g_aSingletons[6]))->CreateRuntimeModelModule((EStripType)(3), 1, 0x1f8, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(0x3b0015)})).m_pPointer);
  (this->m_piTreeShadowRTModel).m_pPointer = pIVar1;
  (pIVar1)->SetDrawInterface(CAutoPtr_IDrawToRuntimeModelModule_int_{(decltype(CAutoPtr_IDrawToRuntimeModelModule_int_::m_pPointer))(this)});
  this->m_piViewport = (CViewport *)0x0;
  pIVar1 = (IRuntimeModelModule *)((((CRuntimeModelManager *)(_7hamster_g_aSingletons[6]))->CreateRuntimeModelModule((EStripType)(3), 1, 0x1f8, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(0x3b0011)})).m_pPointer);
  (this->m_piStreetLightRTModel).m_pPointer = pIVar1;
  pIVar1 = (IRuntimeModelModule *)((((CRuntimeModelManager *)(_7hamster_g_aSingletons[6]))->CreateRuntimeModelModule((EStripType)(4), 1, 0x1f8, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(0x3b0001)})).m_pPointer);
  (this->m_piStreetLightFlaresRTModel).m_pPointer = pIVar1;
  AP_F4((this->m_v4CameraPreviousPos).m_Vector)[0] = 0.0f;
  AP_F4((this->m_v4CameraPreviousPos).m_Vector)[1] = 5000.0f;
  AP_F4((this->m_v4CameraPreviousPos).m_Vector)[2] = 0.0f;
  AP_F4((this->m_v4CameraPreviousPos).m_Vector)[3] = 1.0f;
  return CAutoPtr_CProjectedMeshManager_int_{(decltype(CAutoPtr_CProjectedMeshManager_int_::m_pPointer))(this)};
}

// 0x204f90 CProjectedMeshManager::DrawLitMeshes
void CProjectedMeshManager::DrawLitMeshes(CViewport *piViewport, struct CAutoPtr_IRuntimeModelModule_int_ piRTModel, uint uiSubstanceNum) {
	// locals in the PS2 build (incl. inlined callees):
	// struct sRTLitInstanceLighting QuadLighting;
	// struct MAm4 m4Transform;
	// uint128_t t1;
	// uint128_t t2;
	// CViewport *pToCopy;
	// CViewport *from;
	// CViewport *p;
  unsigned __int128 auVar1;
  ulong uVar2;
  MAv4 colour;
  sRTLitInstanceLighting QuadLighting;
  MAm4 m4Transform;
  
  auVar1 = ZEXT416(0x3f800000) << 0x20 | ZEXT416(0x3f800000);
  uVar2 = SUB168(ZEXT416(0x3f800000),0) | 0x3f80000000000000;
  AP_F4(m4Transform.m_Matrix.col[3])[0] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[3])[1] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[3])[2] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[3])[3] = 1.0f;
  AP_F4(colour.m_Vector)[2] = BITCAST(float,(int)uVar2);
  AP_F4(colour.m_Vector)[3] = BITCAST(float,(int)(uVar2 >> 0x20));
  AP_F4(colour.m_Vector)[0] = ((float)AP_LN<0,4>(auVar1));
  AP_F4(colour.m_Vector)[1] = ((float)AP_LN<4,4>(auVar1));
  AP_F4(m4Transform.m_Matrix.col[0])[0] = 1.0f;
  AP_F4(m4Transform.m_Matrix.col[0])[1] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[0])[2] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[0])[3] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[2])[0] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[2])[1] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[2])[2] = 1.0f;
  AP_F4(m4Transform.m_Matrix.col[2])[3] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[1])[0] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[1])[1] = 1.0f;
  AP_F4(m4Transform.m_Matrix.col[1])[2] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[1])[3] = 0.0f;
  AP_F4(QuadLighting.light.vDir.m_Vector)[0] = 0.0f;
  AP_F4(QuadLighting.light.vDir.m_Vector)[1] = 1.0f;
  AP_F4(QuadLighting.light.vDir.m_Vector)[2] = 0.0f;
  AP_F4(QuadLighting.light.vDir.m_Vector)[3] = 0.0f;
  QuadLighting.eConfig = LC_AMDIR;
  AP_F4(QuadLighting.ambColour.m_Vector)[0] = AP_LN<0,4>(auVar1);
  AP_F4(QuadLighting.ambColour.m_Vector)[1] = AP_LN<4,4>(auVar1);
  AP_F4(QuadLighting.ambColour.m_Vector)[2] = 1.0f;
  AP_F4(QuadLighting.ambColour.m_Vector)[3] = 1.0f;
  AP_F4(QuadLighting.light.vColour.m_Vector)[0] = 0.0f;
  AP_F4(QuadLighting.light.vColour.m_Vector)[1] = 0.0f;
  AP_F4(QuadLighting.light.vColour.m_Vector)[2] = 0.0f;
  AP_F4(QuadLighting.light.vColour.m_Vector)[3] = 1.0f;
  ((piRTModel.m_pPointer))->DrawLitModel(0, &m4Transform, CAutoPtr_IViewport_Draw_int_{(decltype(CAutoPtr_IViewport_Draw_int_::m_pPointer))(piViewport)}, colour, QuadLighting, uiSubstanceNum);
  return;
}

// 0x205040 CProjectedMeshManager::StepMeshes
uint CProjectedMeshManager::StepMeshes(CViewport *piViewport, struct CAutoPtr_IRuntimeModelModule_int_ piRTModel, EAttractorType EnumAttractorType, float fMaxOpacity) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SStripVertexPNTC *pRTVerts;
	// uint uiRTModelVertexIndex;
	// struct Search ProgressiveMeshSearch;
	// uint uiMaxNumAttractors;
	// struct attractor__Base *pAttractors[30];
	// struct ProjectedMeshInserter AttractorInserter;
	// EAttractorType type;
	// uint max_elements;
	// EAttractorType attractortype;
	// struct attractor__AccessorObject_attractor__pred__AlwaysTrue_ accessor;
	// uint uiAttractor;
	// uint uiMeshIndex;
	// union RegionId Region;
	// struct MAv4 v4AttractorPos;
	// struct CAutoPtr_ProjectedMeshDataModule_int_ pProjectedMeshModule;
	// float fMeshOpacity;
	// float fYOffset;
	// float fLightAttenuation;
	// float fUVIncrement;
	// float fUVRange;
	// uint uiNumFaces;
	// uint128_t t1;
	// uint128_t t2;
	// struct attractor__Base &rhs;
	// uint uiCurFace;
	// struct SCompressedVert *pCurVert;
	// Hand-written from the asm (0x205040).
	struct SStripVertexPNTC *pRTVerts = piRTModel.m_pPointer->GetVertexPointer();
	if (fMaxOpacity == 0.0f) return 0;
	uint numVerts = 0;
	alignas(16) struct MAm4 camMat = GameCamera::GetInstance()->GetCameraMatrix();
	alignas(16) struct MAv4 v4CameraPos;
	memcpy(&v4CameraPos, &camMat.m_Matrix.col[3], 16);
	struct attractor__Base *pAttractors[30];
	// the PS2 inlines the inserter's (vtable-store only) destructor: raw storage so the PC does not call it
	alignas(ProjectedMeshInserter) unsigned char inserterStorage[sizeof(ProjectedMeshInserter)];
	ProjectedMeshInserter &AttractorInserter = *new (inserterStorage) ProjectedMeshInserter();
	CPMMAlwaysTrueAccessor accessor(AttractorInserter);
	Search ProgressiveMeshSearch;
	memcpy(&ProgressiveMeshSearch.m_where, &v4CameraPos, 16);
	ProgressiveMeshSearch.m_type = EnumAttractorType;
	ProgressiveMeshSearch.m_radius = 60.0f;
	ProgressiveMeshSearch.m_search_static_structures = true;
	ProgressiveMeshSearch.m_search_runtime_structures = false;
	AttractorInserter.m_array = pAttractors;
	AttractorInserter.m_num_elements = 0;
	AttractorInserter.m_max_elements = 0x1e;
	AttractorInserter.m_attractortype = EnumAttractorType;
	AttractorInserter.m_cur_region = nullptr;
	memcpy(&AttractorInserter.m_search_centre, &v4CameraPos, 16);
	((AttractorManager *)_7hamster_g_aSingletons[ESingletonType_AttractorManager])->FindAttractors(ProgressiveMeshSearch, accessor);
	uint uiVertsLeft = 0x1f8;
	for (uint uiAttractor = 0; uiAttractor < AttractorInserter.m_num_elements; uiAttractor++) {
		uint32_t uiMeshIndex = 0;
		union RegionId Region;
		Region.xz = 0xffffffffu;
		alignas(16) struct MAv4 v4AttractorPos;
		{
			const float def[4] = {0.0f, 0.0f, 0.0f, 1.0f};
			memcpy(&v4AttractorPos, def, 16);
		}
		struct attractor__Base *pAttractor = pAttractors[uiAttractor];
		if (EnumAttractorType == EAttractorType_Tree) {
			CPMMTreeAttractor *tree = (CPMMTreeAttractor *)pAttractor;
			uiMeshIndex = tree->m_projected_mesh_index != 0xffff ? (uint32_t)tree->m_projected_mesh_index : 0x80000000u;
			Region = tree->m_region_id.GetRegionId();
			v4AttractorPos = pAttractor->GetPosition();
		} else if (EnumAttractorType == EAttractorType_StreetLight) {
			SAttractorStreetLight *light = (SAttractorStreetLight *)pAttractor;
			uiMeshIndex = light->m_projected_mesh_index != 0xffff ? (uint32_t)light->m_projected_mesh_index : 0x80000000u;
			Region = light->m_region_id.GetRegionId();
			v4AttractorPos = pAttractor->GetPosition();
		}
		if (uiMeshIndex == 0x80000000u) continue;
		ProjectedMeshDataModule *pProjectedMeshModule = ((ProjectedMeshDataManager *)_7hamster_g_aSingletons[ESingletonType_ProjectedMeshDataManager])->GetRegionData(Region).m_pPointer;
		if (pProjectedMeshModule == nullptr) continue;
		if (!pProjectedMeshModule->IsMeshPresent(uiMeshIndex)) continue;
		if (!this->IsMeshVisible(piViewport, pProjectedMeshModule, uiMeshIndex, v4AttractorPos, nullptr, nullptr)) continue;
		float fMeshOpacity = this->GetMeshOpacity(v4CameraPos, v4AttractorPos, 60.0f, fMaxOpacity);
		float fYOffset = pProjectedMeshModule->GetYOffset(uiMeshIndex);
		float fUVRange = 0.0f;
		float fUVIncrement = 0.0f;
		this->GetTextureFixUpValues(pAttractors[uiAttractor], EnumAttractorType, fUVRange, fUVIncrement);
		uint uiNumFaces = pProjectedMeshModule->GetNumFaces(uiMeshIndex);
		if (uiVertsLeft < uiNumFaces * 3) {
			piRTModel.m_pPointer->UpdateModel(0, (int)numVerts);
			return numVerts;
		}
		float apos[4];
		memcpy(apos, &v4AttractorPos, 16);
		for (uint uiCurFace = 0; uiCurFace < uiNumFaces; uiCurFace++) {
			float fAlpha = fMeshOpacity * 1.0f;
			unsigned char *idx = pProjectedMeshModule->GetFace(uiMeshIndex, uiCurFace)->m_vert_indices;
			for (int k = 0; k < 3; k++) {
				struct SCompressedVert *pCurVert = pProjectedMeshModule->GetVert(uiMeshIndex, (uint32_t)idx[k]);
				struct SStripVertexPNTC &v = pRTVerts[numVerts];
				numVerts++;
				uiVertsLeft--;
				v.pos[0] = apos[0] + (float)(int)pCurVert->m_x * 0.03937008f;
				v.pos[1] = (apos[1] + (float)(int)pCurVert->m_y * 0.03937008f) - fYOffset;
				v.normal[0] = 1.0f;
				v.pos[2] = apos[2] + (float)(int)pCurVert->m_z * 0.03937008f;
				v.uv[0] = ((float)(int)pCurVert->m_x + fUVIncrement) / fUVRange;
				v.normal[0] = 0.0f;
				v.normal[1] = 1.0f;
				v.normal[2] = 0.0f;
				v.colour[0] = 1.0f;
				v.colour[1] = 1.0f;
				v.colour[2] = 1.0f;
				v.colour[3] = fAlpha;
				v.uv[1] = ((float)(int)pCurVert->m_z + fUVIncrement) / fUVRange;
			}
		}
	}
	if (numVerts != 0) piRTModel.m_pPointer->UpdateModel(0, (int)numVerts);
	return numVerts;
}

// 0x205570 CProjectedMeshManager::StepStreetLightFlareMeshes
uint CProjectedMeshManager::StepStreetLightFlareMeshes(float fMaxOpacity, float fSizeXModifier, float fSizeYModifier) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SStripVertexPNTC *pStreetLightRTVerts;
	// uint uiRTStreetLightFlareVertex;
	// struct Search ProgressiveMeshSearch;
	// uint uiMaxNumAttractors;
	// struct attractor__Base *pAttractors[126];
	// struct ProjectedMeshInserter AttractorInserter;
	// uint max_elements;
	// struct attractor__AccessorObject_attractor__pred__AlwaysTrue_ accessor;
	// uint uiAttractor;
	// float fMeshOpacity;
	// struct MAm4 m4Transform;
	// float fPercent;
	// struct attractor__Base &rhs;
	// MAreal result;
	// MAreal s;
	// MAreal dummy;
	// uint128_t t1;
	// uint128_t t2;
	// Hand-written from the asm (0x205570).
	struct SStripVertexPNTC *pRTVerts = this->m_piStreetLightFlaresRTModel.m_pPointer->GetVertexPointer();
	if (fMaxOpacity == 0.0f) return 0;
	uint uiRTVertIndex = 0;
	alignas(16) struct MAm4 camMat = GameCamera::GetInstance()->GetCameraMatrix();
	alignas(16) struct MAv4 v4CameraPos;
	memcpy(&v4CameraPos, &camMat.m_Matrix.col[3], 16);
	struct attractor__Base *pAttractors[0x7e];
	alignas(ProjectedMeshInserter) unsigned char inserterStorage[sizeof(ProjectedMeshInserter)];
	ProjectedMeshInserter &AttractorInserter = *new (inserterStorage) ProjectedMeshInserter();
	CPMMAlwaysTrueAccessor accessor(AttractorInserter);
	Search ProgressiveMeshSearch;
	memcpy(&ProgressiveMeshSearch.m_where, &v4CameraPos, 16);
	ProgressiveMeshSearch.m_type = EAttractorType_StreetLight;
	ProgressiveMeshSearch.m_radius = 200.0f;
	ProgressiveMeshSearch.m_search_static_structures = true;
	ProgressiveMeshSearch.m_search_runtime_structures = false;
	AttractorInserter.m_array = pAttractors;
	AttractorInserter.m_num_elements = 0;
	AttractorInserter.m_max_elements = 0x7e;
	AttractorInserter.m_attractortype = EAttractorType_StreetLight;
	AttractorInserter.m_cur_region = nullptr;
	memcpy(&AttractorInserter.m_search_centre, &v4CameraPos, 16);
	((AttractorManager *)_7hamster_g_aSingletons[ESingletonType_AttractorManager])->FindAttractors(ProgressiveMeshSearch, accessor);
	float cam[4];
	memcpy(cam, &v4CameraPos, 16);
	for (uint uiAttractor = 0; uiAttractor < AttractorInserter.m_num_elements; uiAttractor++) {
		struct attractor__Base *pAttractor = pAttractors[uiAttractor];
		if ((uint32)pAttractor->GetSubType() == 0x193) continue; // StreetLight_PoolOnly
		alignas(16) struct MAv4 v4AttractorPos = pAttractor->GetPosition();
		float fAlpha = this->GetMeshOpacity(v4CameraPos, v4AttractorPos, 200.0f, fMaxOpacity);
		float pos[4], dir[4];
		memcpy(pos, &v4AttractorPos, 16);
		for (int k = 0; k < 4; k++) dir[k] = cam[k] - pos[k];
		float len3 = ((dir[0] * dir[0] + dir[1] * dir[1]) + dir[2] * dir[2]) + 0.0f * 0.0f;
		float len4 = ((dir[0] * dir[0] + dir[1] * dir[1]) + dir[2] * dir[2]) + dir[3] * dir[3];
		float m[4][4];
		// VU0 vrsqrt / FPU rsqrt.s
		float q = vu0_rsqrt(1.0f, fabsf(len4));
		for (int k = 0; k < 4; k++) m[2][k] = dir[k] * q;
		float fOffset = vu0_rsqrt(0.3f, fabsf(len3));
		for (int k = 0; k < 4; k++) m[3][k] = pos[k] + dir[k] * fOffset;
		const float up[3] = {0.0f, 1.0f, 0.0f};
		float r[4];
		r[0] = up[1] * m[2][2] - m[2][1] * up[2];
		r[1] = up[2] * m[2][0] - m[2][2] * up[0];
		r[2] = up[0] * m[2][1] - m[2][0] * up[1];
		r[3] = 0.0f;
		q = vu0_rsqrt(1.0f, fabsf(((r[0] * r[0] + r[1] * r[1]) + r[2] * r[2]) + r[3] * r[3]));
		for (int k = 0; k < 4; k++) m[0][k] = r[k] * q;
		float u[4];
		u[0] = m[2][1] * m[0][2] - m[0][1] * m[2][2];
		u[1] = m[2][2] * m[0][0] - m[0][2] * m[2][0];
		u[2] = m[2][0] * m[0][1] - m[0][0] * m[2][1];
		u[3] = 0.0f;
		q = vu0_rsqrt(1.0f, fabsf(((u[0] * u[0] + u[1] * u[1]) + u[2] * u[2]) + u[3] * u[3]));
		for (int k = 0; k < 4; k++) m[1][k] = u[k] * q;
		alignas(16) struct MAm4 m4Transform;
		memcpy(&m4Transform, m, 64);
		uint32 subType = (uint32)pAttractor->GetSubType();
		bool smallFlare = subType == 0x196;
		if (!smallFlare) smallFlare = (uint32)pAttractor->GetSubType() == 0x197;
		float h = smallFlare ? 1.0f : 4.0f;
		this->CreateFlareVert(pRTVerts, uiRTVertIndex, m4Transform, fSizeXModifier, fSizeYModifier, 0.0f, -h, h, 0.0f, fAlpha, 0.0f, 0.0f);
		this->CreateFlareVert(pRTVerts, uiRTVertIndex + 1, m4Transform, fSizeXModifier, fSizeYModifier, 0.0f, -h, -h, 0.0f, fAlpha, 0.0f, 1.0f);
		this->CreateFlareVert(pRTVerts, uiRTVertIndex + 2, m4Transform, fSizeXModifier, fSizeYModifier, 0.0f, h, h, 0.0f, fAlpha, 1.0f, 0.0f);
		this->CreateFlareVert(pRTVerts, uiRTVertIndex + 3, m4Transform, fSizeXModifier, fSizeYModifier, 0.0f, h, -h, 0.0f, fAlpha, 1.0f, 1.0f);
		uiRTVertIndex += 4;
		if (!(uiRTVertIndex < 0x1f8)) break;
	}
	if (uiRTVertIndex != 0) this->m_piStreetLightFlaresRTModel.m_pPointer->UpdateModel(0, (int)uiRTVertIndex);
	return uiRTVertIndex;
}

// 0x205b28 CProjectedMeshManager::IsMeshVisible
bool CProjectedMeshManager::IsMeshVisible(CViewport *piViewport, struct ProjectedMeshDataModule *pProjectedMeshModule, uint uiMeshIndex, struct MAv4 v4MeshPos, struct DebugBox *pDebugBox, struct MAv4 *pDebugBoxColour) {
	// locals in the PS2 build (incl. inlined callees):
	// float fLowX;
	// float fLowY;
	// float fLowZ;
	// float fHighX;
	// float fHighY;
	// float fHighZ;
	// float fYOffset;
	// uint uiNumFaces;
	// struct buffer_ri_detail__type_traits__type_with_alignment__impl_16___type_128_ v4Box;
	// uint uiCurFace;
	// struct SCompressedVert *pCurVert;
	// float fX;
	// float fY;
	// float fZ;
	// MAreal x;
	// MAreal y;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
	// Hand-written from the asm (0x205b28).
	float pos[4];
	memcpy(pos, &v4MeshPos, 16);
	float fYOffset = pProjectedMeshModule->GetYOffset(uiMeshIndex);
	float minX = 100000.0f, maxX = -100000.0f;
	uint32_t numFaces = pProjectedMeshModule->GetNumFaces(uiMeshIndex);
	float minY = 100000.0f, minZ = 100000.0f, maxY = -100000.0f, maxZ = -100000.0f;
	for (uint32_t face = 0; face < numFaces; face++) {
		unsigned char *idx = pProjectedMeshModule->GetFace(uiMeshIndex, face)->m_vert_indices;
		for (int k = 0; k < 3; k++) {
			struct SCompressedVert *v = pProjectedMeshModule->GetVert(uiMeshIndex, (uint32_t)idx[k]);
			float x = pos[0] + (float)(int)v->m_x * 0.03937008f;
			float y = (pos[1] + (float)(int)v->m_y * 0.03937008f) - fYOffset;
			float z = pos[2] + (float)(int)v->m_z * 0.03937008f;
			if (x < minX) minX = x;
			if (y < minY) minY = y;
			if (z < minZ) minZ = z;
			if (maxX < x) maxX = x;
			if (maxY < y) maxY = y;
			if (maxZ < z) maxZ = z;
		}
	}
	alignas(16) float box[8][4] = {
		{minX, minY, minZ, 1.0f}, {maxX, minY, minZ, 1.0f}, {minX, maxY, minZ, 1.0f}, {maxX, maxY, minZ, 1.0f},
		{minX, minY, maxZ, 1.0f}, {maxX, minY, maxZ, 1.0f}, {minX, maxY, maxZ, 1.0f}, {maxX, maxY, maxZ, 1.0f}};
	alignas(16) struct MAv4 v4Box[8];
	memcpy(v4Box, box, sizeof(box));
	return piViewport->IsBoxVisible(v4Box, false, false, 0xffffffffu);
}

// 0x205dd8 CProjectedMeshManager::IsTimeToUpdate
bool CProjectedMeshManager::IsTimeToUpdate() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal result;
	// float fCurrentSeconds;
	// Hand-written from the asm (0x205dd8).
	alignas(16) struct MAm4 camMat = GameCamera::GetInstance()->GetCameraMatrix();
	float cam[4], prev[4], d[4];
	memcpy(cam, &camMat.m_Matrix.col[3], 16);
	memcpy(prev, &this->m_v4CameraPreviousPos, 16);
	for (int k = 0; k < 3; k++) d[k] = cam[k] - prev[k];
	d[3] = 0.0f;
	// PS2 FPU: sqrt.s of |x|
	float dist = sqrtf(fabsf(((d[0] * d[0] + d[1] * d[1]) + d[2] * d[2]) + d[3] * d[3]));
	if (0.5f <= dist) {
		memcpy(&this->m_v4CameraPreviousPos, cam, 16);
		return true;
	}
	float fCurrentSeconds = this->m_Timer.m_fSeconds;
	if (1.0f <= fCurrentSeconds - this->m_fPrevUpdateTime) {
		this->m_fPrevUpdateTime = fCurrentSeconds;
		return true;
	}
	return false;
}

// 0x205eb8 CProjectedMeshManager::Step
void CProjectedMeshManager::Step(struct CLifeMood *pLifeMood) {
  uint uVar1;
  float fVar2;
  
  uVar1 = (this->m_Timer).m_uiTicks + 1;
  (this->m_Timer).m_uiTicks = uVar1;
  (this->m_Timer).m_fSeconds = (float)uVar1 * 0.008333334f;
  fVar2 = (this->m_Timer).m_fSeconds * 0.016666668f;
  (this->m_Timer).m_fMinutes = fVar2;
  (this->m_Timer).m_fHours = fVar2 * 0.016666668f;
  this->m_fTreeShadowOpacity = pLifeMood->m_fTreeShadowOpacity;
  this->m_fStreetLampOpacity = pLifeMood->m_fStreetLampOpacity;
  this->m_fStreetLampSizeXModifier = pLifeMood->m_fStreetLampSizeXModifier;
  this->m_fStreetLampSizeYModifier = pLifeMood->m_fStreetLampSizeYModifier;
  this->m_uiStreetLampSubstance = pLifeMood->m_uiStreetLampSubstance;
  return;
}

// 0x205f60 CProjectedMeshManager::Draw
void CProjectedMeshManager::Draw(CViewport *piViewport) {
  uint32_t uVar1;
  
  this->m_piViewport = piViewport;
  if (this->m_uiNumStreetPoolVertsToDraw == 0) {
    uVar1 = this->m_uiNumStreetFlareVertsToDraw;
  }
  else {
    this->DrawUnlitMeshes(piViewport, CAutoPtr_IRuntimeModelModule_int_{(decltype(CAutoPtr_IRuntimeModelModule_int_::m_pPointer))((this->m_piStreetLightRTModel).m_pPointer)}, 0);
    uVar1 = this->m_uiNumStreetFlareVertsToDraw;
  }
  if (uVar1 != 0) {
    this->DrawLitMeshes(piViewport, CAutoPtr_IRuntimeModelModule_int_{(decltype(CAutoPtr_IRuntimeModelModule_int_::m_pPointer))((this->m_piStreetLightFlaresRTModel).m_pPointer)}, this->m_uiStreetLampSubstance);
  }
  if (this->m_uiNumTreeShadowsVertsToDraw != 0) {
    this->DrawLitMeshes(piViewport, CAutoPtr_IRuntimeModelModule_int_{(decltype(CAutoPtr_IRuntimeModelModule_int_::m_pPointer))((this->m_piTreeShadowRTModel).m_pPointer)}, 0);
  }
  return;
}

// 0x205fe0 CProjectedMeshManager::Draw
void CProjectedMeshManager::Draw(struct CAutoPtr_const_IRuntimeModelModule_int_ piModelContainer) {
  CAutoPtr_IRuntimeModelModule_int_ piRTModel;
  bool bVar1;
  uint uVar2;
  
  bVar1 = this->IsTimeToUpdate();
  if (bVar1) {
    uVar2 = this->StepMeshes(this->m_piViewport, CAutoPtr_IRuntimeModelModule_int_{(decltype(CAutoPtr_IRuntimeModelModule_int_::m_pPointer))((this->m_piStreetLightRTModel).m_pPointer)}, EAttractorType_StreetLight, this->m_fStreetLampOpacity);
    this->m_uiNumStreetPoolVertsToDraw = uVar2;
    uVar2 = this->StepStreetLightFlareMeshes(this->m_fStreetLampOpacity, this->m_fStreetLampSizeXModifier, this->m_fStreetLampSizeYModifier);
    piRTModel.m_pPointer = (this->m_piTreeShadowRTModel).m_pPointer;
    this->m_uiNumStreetFlareVertsToDraw = uVar2;
    uVar2 = this->StepMeshes(this->m_piViewport, piRTModel, EAttractorType_Tree, this->m_fTreeShadowOpacity);
    this->m_uiNumTreeShadowsVertsToDraw = uVar2;
  }
  return;
}

// 0x206058 CProjectedMeshManager::DrawUnlitMeshes
void CProjectedMeshManager::DrawUnlitMeshes(CViewport *piViewport, struct CAutoPtr_IRuntimeModelModule_int_ piRTModel, uint uiSubstanceNum) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 m4Transform;
	// CViewport *pToCopy;
	// CViewport *from;
	// CViewport *p;
  MAm4 m4Transform;
  
  AP_F4(m4Transform.m_Matrix.col[3])[0] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[3])[1] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[3])[2] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[3])[3] = 1.0f;
  AP_F4(m4Transform.m_Matrix.col[0])[0] = 1.0f;
  AP_F4(m4Transform.m_Matrix.col[0])[1] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[0])[2] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[0])[3] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[2])[0] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[2])[1] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[2])[2] = 1.0f;
  AP_F4(m4Transform.m_Matrix.col[2])[3] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[1])[0] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[1])[1] = 1.0f;
  AP_F4(m4Transform.m_Matrix.col[1])[2] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[1])[3] = 0.0f;
  ((piRTModel.m_pPointer))->DrawModel(0, &m4Transform, CAutoPtr_IViewport_Draw_int_{(decltype(CAutoPtr_IViewport_Draw_int_::m_pPointer))(piViewport)}, uiSubstanceNum);
  return;
}

// 0x2060c8 CProjectedMeshManager::GetTextureFixUpValues
void CProjectedMeshManager::GetTextureFixUpValues(struct attractor__Base *pAttractor, EAttractorType EnumAttractorType, float &fUVRange, float &fUVIncrement) {
	// locals in the PS2 build (incl. inlined callees):
	// struct attractor__Base &rhs;
	// Hand-written from the asm (0x2060c8).
	if (EnumAttractorType == EAttractorType_Tree) {
		EAttractorSubType subType = pAttractor->GetSubType();
		if ((uint32)subType == 0x12e) {
			fUVIncrement = 89.0f;
			fUVRange = 178.0f;
			return;
		}
		if ((uint32)subType == 0x12d) {
			fUVIncrement = 51.0f;
			fUVRange = 102.0f;
			return;
		}
		if ((uint32)subType != 0x12f) return;
	}
	fUVIncrement = 127.0f;
	fUVRange = 254.0f;
}

// 0x206190 CProjectedMeshManager::GetMeshOpacity
float CProjectedMeshManager::GetMeshOpacity(MAv4ref v4CameraPos, MAv4ref v4AttractorPos, float fAttractorSearchDist, float fMaxOpacity) {
	// locals in the PS2 build (incl. inlined callees):
	// float fMeshOpacity;
	// struct MAv4 v4Dir;
	// float fDist;
	// float fAlphaFadeInDist;
	// MAreal result;
	// float fDifference;
	// float fPercentage;
  float v4CameraPos_z;
  float fVar2;
  float fVar3;
  
  fVar2 = AP_F4(v4AttractorPos.m_Vector)[0] - AP_F4(v4CameraPos.m_Vector)[0];
  v4CameraPos_z = AP_F4(v4AttractorPos.m_Vector)[2] - AP_F4(v4CameraPos.m_Vector)[2];
  fVar3 = fAttractorSearchDist - 20.0f;
  fVar2 = SQRT(fVar2 * fVar2 + 0.0f + v4CameraPos_z * v4CameraPos_z + 0.0f);
  if (fVar3 <= fVar2) {
    fMaxOpacity = fMaxOpacity * (1.0f - (fVar2 - fVar3) / (fAttractorSearchDist - fVar3));
  }
  return fMaxOpacity;
}

// 0x206228 CProjectedMeshManager::CreateFlareVert
void CProjectedMeshManager::CreateFlareVert(struct SStripVertexPNTC *pRTVerts, uint uiRTVertIndex, MAm4ref m4Transform, float fSizeXModifier, float fSizeYModifier, float fSizeZModifier, float fX, float fY, float fZ, float fAlpha, float fU, float fV) {
	// locals in the PS2 build (incl. inlined callees):
	// float fV;
	// struct MAv4 v4Pos;
	// uint128_t t1;
	// uint128_t t2;
	// Hand-written from the asm (0x206228).
	float v[4] = {fX * fSizeXModifier, fY * fSizeYModifier, fZ * fSizeZModifier, 1.0f};
	float m[4][4];
	memcpy(m, &m4Transform, 64);
	float p[4];
	for (int k = 0; k < 4; k++) p[k] = ((m[0][k] * v[0] + m[1][k] * v[1]) + m[2][k] * v[2]) + m[3][k] * v[3];
	struct SStripVertexPNTC &vert = pRTVerts[uiRTVertIndex];
	vert.pos[0] = p[0];
	vert.pos[1] = p[1];
	vert.colour[3] = fAlpha;
	vert.pos[2] = p[2];
	vert.uv[0] = fU;
	vert.uv[1] = fV;
	vert.colour[2] = 1.0f;
	vert.normal[0] = 1.0f;
	vert.colour[0] = 1.0f;
	vert.colour[1] = 1.0f;
}

