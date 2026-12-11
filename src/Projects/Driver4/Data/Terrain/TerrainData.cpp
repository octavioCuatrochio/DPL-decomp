// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Data/Terrain/TerrainData.cpp
#include "dpl.h"

// 0x15f100 TerrainDataModule::RegisterData
void TerrainDataModule::RegisterData(struct CFileChunker *pFileChunker, uint32 nChunk) {
	void *data = pFileChunker->GetChunkData(nChunk);
	uint8 version = pFileChunker->GetChunkVersion(nChunk);
	if (version == 1) {
		if (this->m_terrain.ResolveTerrain(data) != 0) {
			return;
		}
	}
	SpoolEvent event;
	event.m_event_type = ESpoolEvent_Registered;
	event.m_module.m_pPointer = this;
	TerrainDataManager *mgr = (TerrainDataManager *)_7hamster_g_aSingletons[0x36];
	DataObservee_1_ *obs = static_cast<DataObservee_1_ *>(mgr);
	SObserverData *it = &obs->m_observers.m_array[0];
	SObserverData *end = it + obs->m_observers.m_size;
	for (; it != end; ++it) {
		it->m_observer.m_pPointer->OnDataEvent(&event, it->m_user_data);
	}
}

// 0x15f1d8 TerrainDataModule::UnRegisterData
void TerrainDataModule::UnRegisterData() {
	SpoolEvent event;
	event.m_event_type = ESpoolEvent_Unregistered;
	event.m_module.m_pPointer = this;
	TerrainDataManager *mgr = (TerrainDataManager *)_7hamster_g_aSingletons[0x36];
	DataObservee_1_ *obs = static_cast<DataObservee_1_ *>(mgr);
	SObserverData *it = &obs->m_observers.m_array[0];
	SObserverData *end = it + obs->m_observers.m_size;
	for (; it != end; ++it) {
		it->m_observer.m_pPointer->OnDataEvent(&event, it->m_user_data);
	}
	// PS2 copies a stack temp whose only initialised field is m_terrain = 0 (rest is stack garbage)
	CTerrainHeightData cleared = {};
	cleared.m_terrain = 0;
	this->m_terrain = cleared;
}
