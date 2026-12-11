// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Data/ProjectedMeshes/ProjectedMeshData.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/ProjectedMeshes/ProjectedMeshData.cpp
#include <cstring>
#include "dpl.h"

// Start of the compressed geometry of a model (offset 0 means "no mesh").
static uint8_t *ModelData(uint8_t *chunk, uint32_t offset) {
	return chunk + offset;
}

// 0x165d88 ProjectedMeshDataModule::IsMeshPresent
bool ProjectedMeshDataModule::IsMeshPresent(uint32_t uiModelNum) {
	return m_pModelOffsets[uiModelNum] != 0;
}

// 0x165da0 ProjectedMeshDataModule::GetYOffset
float ProjectedMeshDataModule::GetYOffset(uint32_t uiModelNum) {
	uint32_t offset = m_pModelOffsets[uiModelNum];
	if (offset == 0) {
		return 0.0f;
	}
	struct SCompressedGeometryHeader *pModelData = (struct SCompressedGeometryHeader *)ModelData(m_pChunkData, offset);
	return pModelData->m_y_axis_offset;
}

// 0x165de0 ProjectedMeshDataModule::GetNumFaces
uint32_t ProjectedMeshDataModule::GetNumFaces(uint32_t uiModelNum) {
	uint32_t offset = m_pModelOffsets[uiModelNum];
	if (offset == 0) {
		return 0;
	}
	struct SCompressedGeometryHeader *pModelData = (struct SCompressedGeometryHeader *)ModelData(m_pChunkData, offset);
	return pModelData->m_num_triangles;
}

// 0x165e18 ProjectedMeshDataModule::GetFace
struct SCompressedTri *ProjectedMeshDataModule::GetFace(uint32_t uiModelNum, uint32_t uiFaceNum) {
	uint32_t offset = m_pModelOffsets[uiModelNum];
	if (offset == 0) {
		return nullptr;
	}
	struct SCompressedGeometryHeader *pModelData = (struct SCompressedGeometryHeader *)ModelData(m_pChunkData, offset);
	struct SCompressedTri *pTriangleData = (struct SCompressedTri *)(pModelData + 1);
	return pTriangleData + uiFaceNum;
}

// 0x165e58 ProjectedMeshDataModule::GetVert
struct SCompressedVert *ProjectedMeshDataModule::GetVert(uint32_t uiModelNum, uint32_t uiVertNum) {
	uint32_t offset = m_pModelOffsets[uiModelNum];
	if (offset == 0) {
		return nullptr;
	}
	struct SCompressedGeometryHeader *pModelData = (struct SCompressedGeometryHeader *)ModelData(m_pChunkData, offset);
	struct SCompressedTri *pTriangleData = (struct SCompressedTri *)(pModelData + 1);
	struct SCompressedVert *pVertexData = (struct SCompressedVert *)(pTriangleData + pModelData->m_num_triangles);
	return pVertexData + uiVertNum;
}

// 0x165ea8 ProjectedMeshDataModule::RegisterData
void ProjectedMeshDataModule::RegisterData(struct CFileChunker *pFileChunker, uint32_t nChunk) {
	struct SDataHeader__109_9589 *header = (struct SDataHeader__109_9589 *)pFileChunker->GetChunkData(nChunk);
	m_pChunkData = (uint8_t *)header;
	m_pModelOffsets = (uint32_t *)(header + 1);
	m_pDataHeader = header;
	m_pModels = m_pModelOffsets + header->m_num_models;
}

// 0x165ef8 ProjectedMeshDataModule::UnRegisterData
void ProjectedMeshDataModule::UnRegisterData() {
	m_pModels = nullptr;
	m_pChunkData = nullptr;
	m_pDataHeader = nullptr;
	m_pModelOffsets = nullptr;
}

// 0x165f10 ProjectedMeshDataManager::GetRegionData
struct CAutoPtr_ProjectedMeshDataModule_int_ ProjectedMeshDataManager::GetRegionData(union RegionId RegionID) {
	struct CAutoPtr_ProjectedMeshDataModule_int_ result;
	result.m_pPointer = nullptr;
	auto &vec = this->m_module;
	struct CAutoPtr_ProjectedMeshDataModule_int_ *it = &vec.m_array[0];
	struct CAutoPtr_ProjectedMeshDataModule_int_ *end = it + (uint32_t)vec.m_size;
	for (; it != end; ++it) {
		struct ProjectedMeshDataModule *module = it->m_pPointer;
		struct SDataHeader__109_9589 *header = module->m_pDataHeader;
		if (header != nullptr && header->m_region_id.xz == RegionID.xz) {
			result.m_pPointer = module;
			return result;
		}
	}
	return result;
}
