// STATUS: PORTED intended: PC sizes (SelectSingleHeight/GetFullTerrainInfo: void* context struct holds a pointer, PS2 +0xc vs PC +0x10); note: Initialise FAIL is a tester asymmetry (PS2 runs the real phEngineTerrainCallBackSet of the unticked maininterface.cpp, port mocks it); matches asm
// bucket: vecmath   PS2 file: Projects/Driver4/Simulation/Terrain/CTerrainSearch.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Terrain/CTerrainSearch.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x26fb80 terrain::GetFullTerrainInfo
bool terrain__GetFullTerrainInfo(MAreal height, struct terrain__TPlane *plane, void *context) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal query_height;
	// struct MAv4 plane_equation;
	STerrainInformation *info = (STerrainInformation *)context;
	if (height == -500.0f) {
		return false;
	}
	if ((plane->m_mat_and_flags & 0x3f) == 0x11) {
		if (info->fWaterHeight < height) {
			info->fWaterHeight = height;
		}
		return true;
	}
	float currentHeight = info->fHeight;
	float limit = info->fQueryHeight + 0.5f;
	if (((currentHeight < height) && (height < limit)) || (limit < currentHeight)) {
		info->fHeight = height;
	} else {
		if (currentHeight != -500.0f) {
			return false;
		}
		info->fHeight = height;
	}
	struct MAv4 plane_equation = plane->GetPlaneEquation();
	float eq[4];
	memcpy(eq, &plane_equation.m_Vector, 16);
	float normal[4] = {eq[0], eq[1], eq[2], 0.0f};
	memcpy(&info->v4Normal.m_Vector, normal, 16);
	info->SurfaceFlags = 0;
	info->MaterialIndex = (uint32)(plane->m_mat_and_flags & 0x3f);
	return true;
}

// 0x26fc88 CTerrainSearch::GetTerrainHeight
MAreal CTerrainSearch::GetTerrainHeight(MAv4ref v4Position) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SingleHeightLookup shlookup;
	// struct fixed_vector_hamster__CAutoPtr_TerrainDataModule_int__9_ri__fuz_container_failure_policy_ terrain_data;
	// MAreal result;
	// size_t size;
	// struct CAutoPtr_TerrainDataModule_int_ *i;
	// size_t index;
	float position[4];
	memcpy(position, &v4Position.m_Vector, 16);
	struct SingleHeightLookup shlookup;
	shlookup.m_query_height = position[1];
	shlookup.m_water_height = -500.0f;
	shlookup.m_height = -500.0f;
	shlookup.m_plane = nullptr;
	TerrainDataManager *manager = (TerrainDataManager *)_7hamster_g_aSingletons[ESingletonType_TerrainDataManager];
	// copy of the manager's module list (fixed_vector<CAutoPtr<TerrainDataModule>, 9>)
	struct CAutoPtr_TerrainDataModule_int_ modules[9];
	size_t size = manager->m_module.m_size;
	for (size_t index = 0; index < size && index < 9; index++) {
		modules[index] = manager->m_module.m_array[index];
	}
	for (size_t index = 0; index < size; index++) {
		struct TerrainDataModule *module = modules[index].m_pPointer;
		if (module->m_terrain.m_terrain != nullptr &&
		    module->m_terrain.Query(v4Position, terrain__SelectSingleHeight, &shlookup) == ETerrainResult_Success) {
			return shlookup.m_height;
		}
	}
	return -500.0f;
}

// 0x26fe28 CTerrainSearch::GetTerrainInformation
void CTerrainSearch::GetTerrainInformation(MAv4ref v4Position, struct STerrainInformation *&pInfo) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_vector_hamster__CAutoPtr_TerrainDataModule_int__9_ri__fuz_container_failure_policy_ terrain_data;
	// MAreal result;
	// uint128_t t1;
	// uint128_t t2;
	// size_t size;
	// struct CAutoPtr_TerrainDataModule_int_ *i;
	// size_t index;
	float position[4];
	memcpy(position, &v4Position.m_Vector, 16);
	g_Terrain_Info.fQueryHeight = position[1];
	pInfo = &g_Terrain_Info;
	pInfo->fHeight = -500.0f;
	float normal[4] = {0.0f, 1.0f, 0.0f, 0.0f};
	memcpy(&pInfo->v4Normal.m_Vector, normal, 16);
	pInfo->MaterialIndex = 0;
	pInfo->SurfaceFlags = 0;
	pInfo->fWaterHeight = -500.0f;
	if (-5760.0f <= position[0] && position[0] <= 5760.0f && -5760.0f <= position[2] && position[2] <= 5760.0f) {
		TerrainDataManager *manager = (TerrainDataManager *)_7hamster_g_aSingletons[ESingletonType_TerrainDataManager];
		struct CAutoPtr_TerrainDataModule_int_ modules[9];
		size_t size = manager->m_module.m_size;
		for (size_t index = 0; index < size && index < 9; index++) {
			modules[index] = manager->m_module.m_array[index];
		}
		for (size_t index = 0; index < size; index++) {
			struct TerrainDataModule *module = modules[index].m_pPointer;
			if (module->m_terrain.m_terrain != nullptr &&
			    module->m_terrain.Query(v4Position, terrain__GetFullTerrainInfo, pInfo) == ETerrainResult_Success) {
				return;
			}
		}
	}
}

// 0x2700a8 terrain::PhysicsTerrainCB
void terrain__PhysicsTerrainCB(struct MAv3 *pv3Position, struct PHterrainData *pTerrainData) {
	// locals in the PS2 build (incl. inlined callees):
	// struct STerrainInformation *info;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  STerrainInformation *info;
  
  fVar1 = 0.0f;
  fVar2 = 0.0f;
  fVar3 = 0.0f;
  fVar4 = 0.0f;
                    /* end of inlined section */
  ((CTerrainSearch *)(_7terrain_pTerrainSearch))->CTerrainSearch::GetTerrainInformation(AP_VEC<MAv4ref>(*&pv3Position->m_Vector), info);
  pTerrainData->height = info->fHeight;
  fVar5 = AP_F4((info->v4Normal).m_Vector)[3];
  fVar1 = fVar1 + AP_F4((info->v4Normal).m_Vector)[0];
  fVar2 = fVar2 + AP_F4((info->v4Normal).m_Vector)[1];
  fVar3 = fVar3 + AP_F4((info->v4Normal).m_Vector)[2];
  AP_F4((pTerrainData->normal).m_Vector)[0] = fVar1;
  AP_F4((pTerrainData->normal).m_Vector)[1] = fVar2;
  AP_F4((pTerrainData->normal).m_Vector)[2] = fVar3;
  AP_F4((pTerrainData->normal).m_Vector)[3] = fVar5;
  AP_F4((pTerrainData->normal).m_Vector)[0] = fVar1;
  AP_F4((pTerrainData->normal).m_Vector)[1] = fVar2;
  AP_F4((pTerrainData->normal).m_Vector)[2] = fVar3;
  AP_F4((pTerrainData->normal).m_Vector)[3] = fVar4 - fVar4;
  pTerrainData->materialIndex = info->MaterialIndex;
  return;
}

// 0x270110 terrain::SelectSingleHeight
bool terrain__SelectSingleHeight(MAreal height, struct terrain__TPlane *plane, void *context) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal query_height;
	struct SingleHeightLookup *lookup = (struct SingleHeightLookup *)context;
	if (height == -500.0f) {
		return false;
	}
	if ((plane->m_mat_and_flags & 0x3f) == 0x11) {
		if (lookup->m_water_height < height) {
			lookup->m_water_height = height;
		}
		return true;
	}
	float currentHeight = lookup->m_height;
	if ((height <= currentHeight) || (lookup->m_query_height + 0.5f <= height)) {
		if (currentHeight <= lookup->m_query_height + 0.5f) {
			if (currentHeight == -500.0f) {
				lookup->m_plane = plane;
				lookup->m_height = height;
				return true;
			}
			return false;
		}
		lookup->m_plane = plane;
	} else {
		lookup->m_plane = plane;
	}
	lookup->m_height = height;
	return true;
}

// 0x2701c8 CTerrainSearch::Initialise
void CTerrainSearch::Initialise() {
	_7terrain_pTerrainSearch = this;
	phEngineTerrainCallBackSet(g_physics_engine, terrain__PhysicsTerrainCB);
}

