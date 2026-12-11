// STATUS: PORTED
// note (regression 2026-12-11): DeleteObject FAILs only in cage_handler_data free lists written by the real (ticked) cage handler with PC slot sizes/pointers
// bucket: auto   PS2 file: Projects/Driver4/Spooling/SpoolDataFactory.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Spooling/SpoolDataFactory.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x290790 SpoolDataFactory::~SpoolDataFactory
SpoolDataFactory::~SpoolDataFactory() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 n;
  bool bVar1;
  CAutoPtr_IChunkDataManager_int_ *pCVar2;
  uint n;
  
  void_hamster__DeleteSingletonObjectVar_SpooledSoundManager_(ESingletonType_SpooledSoundManager);
  void_hamster__DeleteSingletonObjectVar_IChunkDataManager_(ESingletonType_SpoolingTextManager);
  void_hamster__DeleteSingletonObjectVar_CVSCTManager_(ESingletonType_VSCTManager);
  void_hamster__DeleteSingletonObjectVar_CVO3Manager_(ESingletonType_VO3Manager);
  void_hamster__DeleteSingletonObjectVar_IChunkDataManager_(ESingletonType_SpooledVehicleSoundManager);
  void_hamster__DeleteSingletonObjectVar_IVehicleSpecificationManager_(ESingletonType_VehicleSpecificationManager);
  n = 0;
  pCVar2 = this->m_aInteriorDataManagers;
  do {
    pCVar2->m_pPointer = nullptr;
    n = n + 1;
    pCVar2 = pCVar2 + 1;
  } while (n < 9);
                    /* inlined from Data/InteriorManagers.h */
  void_hamster__DeleteSingletonObjectVar_InteriorSceneDataReceiver_(ESingletonType_InteriorSceneDataReceiver);
                    /* end of inlined section */
  n = 1;
  do {
    bVar1 = n < 8;
    n = n + 1;
  } while (bVar1);
                    /* inlined from Data/RegionManagers.h */
  void_hamster__DeleteSingletonObjectVar_TerrainDataManager_(ESingletonType_TerrainDataManager);
  void_hamster__DeleteSingletonObjectVar_ICopRoutefindMap_(ESingletonType_RegionRoutefindManager);
  void_hamster__DeleteSingletonObjectVar_IOccluderManager_(ESingletonType_OccluderManager);
  void_hamster__DeleteSingletonObjectVar_AttractorRegionDataManager_(ESingletonType_AttractorRegionDataManager);
  void_hamster__DeleteSingletonObjectVar_ProjectedMeshDataManager_(ESingletonType_ProjectedMeshDataManager);
                    /* end of inlined section */
  n = 1;
  do {
    bVar1 = n < 0xb;
    n = n + 1;
  } while (bVar1);
                    /* inlined from Data/SuperRegionManagers.h */
  void_hamster__DeleteSingletonObjectVar_IRoadData_(ESingletonType_RoadData);
  void_hamster__DeleteSingletonObjectVar_AttractorSuperRegionDataManager_(ESingletonType_AttractorSuperRegionDataManager);
  void_hamster__DeleteSingletonObjectVar_SuperRegionPhysicsDataManager_(ESingletonType_SuperRegionPhysicsDataManager);
  void_hamster__DeleteSingletonObjectVar_RegionPhysicsDataManager_(ESingletonType_RegionPhysicsDataManager);
  void_hamster__DeleteSingletonObjectVar_InstanceDataManager_(ESingletonType_InstanceDataManager);
  void_hamster__DeleteSingletonObjectVar_PropDataManager_(ESingletonType_PropDataManager);
  void_hamster__DeleteSingletonObjectVar_AnimatedObjectDataManager_(ESingletonType_AnimatedObjectDataManager);
  void_hamster__DeleteSingletonObjectVar_SceneDataReceiver_(ESingletonType_SceneDataReceiver);
  void_hamster__DeleteSingletonObjectVar_CGadgetHandler_(ESingletonType_GadgetHandler);
  void_hamster__DeleteSingletonObjectVar_CWorldObjectReferencing_(ESingletonType_WorldObjectReferencingHandler);
                    /* end of inlined section */
  void_hamster__DeleteSingletonObjectVar_SceneDataManager_(ESingletonType_SceneDataManager);
  return;
}

// 0x2908f0 SpoolDataFactory::Initialise
struct CAutoPtr_SpoolDataFactory_int_ SpoolDataFactory::Initialise() {
	_7hamster_g_aSingletons[62] = hamster__CreateObject(ESingletonType_SceneDataManager);
	m_aSuperRegionDataManagers[0].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[4];
	_7hamster_g_aSingletons[35] = hamster__CreateObject(ESingletonType_RoadData);
	m_aSuperRegionDataManagers[1].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[35];
	_7hamster_g_aSingletons[58] = hamster__CreateObject(ESingletonType_AttractorSuperRegionDataManager);
	m_aSuperRegionDataManagers[2].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[58];
	_7hamster_g_aSingletons[51] = hamster__CreateObject(ESingletonType_SuperRegionPhysicsDataManager);
	m_aSuperRegionDataManagers[3].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[51];
	_7hamster_g_aSingletons[52] = hamster__CreateObject(ESingletonType_RegionPhysicsDataManager);
	m_aSuperRegionDataManagers[4].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[52];
	_7hamster_g_aSingletons[53] = hamster__CreateObject(ESingletonType_InstanceDataManager);
	m_aSuperRegionDataManagers[5].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[53];
	_7hamster_g_aSingletons[57] = hamster__CreateObject(ESingletonType_PropDataManager);
	m_aSuperRegionDataManagers[6].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[57];
	_7hamster_g_aSingletons[56] = hamster__CreateObject(ESingletonType_AnimatedObjectDataManager);
	m_aSuperRegionDataManagers[7].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[56];
	_7hamster_g_aSingletons[60] = hamster__CreateObject(ESingletonType_SceneDataReceiver);
	m_aSuperRegionDataManagers[8].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[60];
	_7hamster_g_aSingletons[171] = hamster__CreateObject(ESingletonType_GadgetHandler);
	m_aSuperRegionDataManagers[9].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[171];
	_7hamster_g_aSingletons[172] = hamster__CreateObject(ESingletonType_WorldObjectReferencingHandler);
	m_aSuperRegionDataManagers[10].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[172];
	m_aRegionDataManagers[0].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[52];
	m_aRegionDataManagers[1].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[53];
	_7hamster_g_aSingletons[54] = hamster__CreateObject(ESingletonType_TerrainDataManager);
	m_aRegionDataManagers[2].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[54];
	_7hamster_g_aSingletons[55] = hamster__CreateObject(ESingletonType_RegionRoutefindManager);
	m_aRegionDataManagers[3].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[55];
	_7hamster_g_aSingletons[7] = hamster__CreateObject(ESingletonType_OccluderManager);
	m_aRegionDataManagers[4].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[7];
	_7hamster_g_aSingletons[59] = hamster__CreateObject(ESingletonType_AttractorRegionDataManager);
	m_aRegionDataManagers[5].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[59];
	m_aRegionDataManagers[6].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[60];
	_7hamster_g_aSingletons[63] = hamster__CreateObject(ESingletonType_ProjectedMeshDataManager);
	m_aRegionDataManagers[7].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[63];
	m_aInteriorDataManagers[0].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[4];
	m_aInteriorDataManagers[1].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[59];
	m_aInteriorDataManagers[2].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[58];
	m_aInteriorDataManagers[3].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[52];
	m_aInteriorDataManagers[4].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[51];
	m_aInteriorDataManagers[5].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[53];
	m_aInteriorDataManagers[6].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[57];
	m_aInteriorDataManagers[7].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[56];
	_7hamster_g_aSingletons[61] = hamster__CreateObject(ESingletonType_InteriorSceneDataReceiver);
	m_aInteriorDataManagers[8].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[61];
	_7hamster_g_aSingletons[195] = hamster__CreateObject(ESingletonType_VSCTManager);
	m_aSpooledVehicleDataManagers[0].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[195];
	m_aSpooledVehicleDataManagers[1].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[4];
	_7hamster_g_aSingletons[193] = hamster__CreateObject(ESingletonType_VehicleSpecificationManager);
	m_aSpooledVehicleDataManagers[2].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[193];
	_7hamster_g_aSingletons[69] = hamster__CreateObject(ESingletonType_SpooledVehicleSoundManager);
	m_aSpooledVehicleDataManagers[3].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[69];
	_7hamster_g_aSingletons[194] = hamster__CreateObject(ESingletonType_VO3Manager);
	m_aSpooledVehicleDataManagers[4].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[194];
	m_aSpooledMissionDataManagers[0].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[169];
	m_aSpooledMissionDataManagers[1].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[76];
	// the object at singleton 0x18 has its IChunkDataManager at +4 (second base)
	m_aSpooledCharacterAnimationDataManagers[0].m_pPointer = _7hamster_g_aSingletons[0x18] == nullptr ? nullptr : static_cast<IChunkDataManager *>((CAnimClipsManager *)_7hamster_g_aSingletons[0x18]);
	m_aSpooledCharacterAnimationDataManagers[1].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[25];
	m_aSpooledCharacterAnimationDataManagers[2].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[22];
	m_aSpooledCharacterSkinDataManagers[0].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[4];
	_7hamster_g_aSingletons[70] = hamster__CreateObject(ESingletonType_SpooledSoundManager);
	m_aSpooledAudioDataManagers[0].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[70];
	_7hamster_g_aSingletons[73] = hamster__CreateObject(ESingletonType_SpoolingTextManager);
	m_aSpooledTextDataManagers[0].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[73];
	return CAutoPtr_SpoolDataFactory_int_{this};
}

// 0x290b38 SpoolDataFactory::CreateChunkBuffer
struct CAutoPtr_IChunkBuffer_int_ SpoolDataFactory::CreateChunkBuffer(ESpoolType eSpoolType, size_t buffer_size) {
	IChunkBuffer *pChunkBuffer = (IChunkBuffer *)hamster__CreateObject(EFactoryType_ChunkBuffer);
	hamster__GetFactoryName(EFactoryType_ChunkBuffer);
	// each spool type owns the run of data managers up to the start of the next array (contiguous on the PS2)
	if (eSpoolType == ESpoolType_SuperRegion) {
		pChunkBuffer->Initialise(m_aSuperRegionDataManagers, m_aInteriorDataManagers, buffer_size, CAutoPtr_IChunkMemoryPool_int_{nullptr});
	} else if (eSpoolType == ESpoolType_Region) {
		pChunkBuffer->Initialise(m_aRegionDataManagers, m_aSuperRegionDataManagers, buffer_size, CAutoPtr_IChunkMemoryPool_int_{nullptr});
	} else if (eSpoolType == ESpoolType_Interior) {
		pChunkBuffer->Initialise(m_aInteriorDataManagers, m_aSpooledVehicleDataManagers, buffer_size, CAutoPtr_IChunkMemoryPool_int_{nullptr});
	}
	return CAutoPtr_IChunkBuffer_int_{pChunkBuffer};
}

// 0x290c28 SpoolDataFactory::CreateChunkerSpoolBuffer
struct CAutoPtr_IChunkBuffer_int_ SpoolDataFactory::CreateChunkerSpoolBuffer(SpooledPackageType package, struct CAutoPtr_IChunkDataManager_int_ spoolLoader, size_t buffer_size) {
	IChunkBuffer *pChunkBuffer = (IChunkBuffer *)hamster__CreateObject(EFactoryType_ChunkBuffer);
	hamster__GetFactoryName(EFactoryType_ChunkBuffer);
	CAutoPtr_IChunkMemoryPool_int_ noHeap{nullptr};
	switch (package) {
	case SpooledPackageType_Vehicles:
		if (spoolLoader.m_pPointer != nullptr) {
			m_aSpooledVehicleDataManagers[5].m_pPointer = spoolLoader.m_pPointer;
			memorylogging_opentag("Permenant Buffer: Vehicles");
			pChunkBuffer->Initialise(m_aSpooledVehicleDataManagers, m_aSpooledMissionDataManagers, buffer_size, noHeap);
		} else {
			memorylogging_opentag("Spool Buffer: Vehicles");
			pChunkBuffer->Initialise(m_aSpooledVehicleDataManagers + 1, m_aSpooledVehicleDataManagers + 5, buffer_size, noHeap);
		}
		memorylogging_closetag();
		break;
	case SpooledPackageType_Missions: {
		size_t numDataManagers = 2;
		if (spoolLoader.m_pPointer == nullptr) {
			memorylogging_opentag("Spool Buffer: Missions");
		} else {
			m_aSpooledMissionDataManagers[2].m_pPointer = spoolLoader.m_pPointer;
			numDataManagers = 3;
			memorylogging_opentag("Permenant Buffer: Missions");
		}
		pChunkBuffer->Initialise(m_aSpooledMissionDataManagers, m_aSpooledMissionDataManagers + numDataManagers, buffer_size, noHeap);
		memorylogging_closetag();
		break;
	}
	case SpooledPackageType_CharacterSkins: {
		size_t numDataManagers = 1;
		if (spoolLoader.m_pPointer == nullptr) {
			memorylogging_opentag("Spool Buffer: Character Skins");
		} else {
			m_aSpooledCharacterSkinDataManagers[1].m_pPointer = spoolLoader.m_pPointer;
			numDataManagers = 2;
			memorylogging_opentag("Permenant Buffer: Character Skins");
		}
		pChunkBuffer->Initialise(m_aSpooledCharacterSkinDataManagers, m_aSpooledCharacterSkinDataManagers + numDataManagers, buffer_size, noHeap);
		memorylogging_closetag();
		break;
	}
	case SpooledPackageType_CharacterAnimations: {
		size_t numDataManagers = 3;
		if (spoolLoader.m_pPointer == nullptr) {
			memorylogging_opentag("Spool Buffer: Character Animations");
		} else {
			m_aSpooledCharacterAnimationDataManagers[3].m_pPointer = spoolLoader.m_pPointer;
			numDataManagers = 4;
			memorylogging_opentag("Permenant Buffer: Character Animations");
		}
		pChunkBuffer->Initialise(m_aSpooledCharacterAnimationDataManagers, m_aSpooledCharacterAnimationDataManagers + numDataManagers, buffer_size, noHeap);
		memorylogging_closetag();
		break;
	}
	case SpooledPackageType_Audio: {
		size_t numDataManagers = 1;
		if (spoolLoader.m_pPointer == nullptr) {
			memorylogging_opentag("Spool Buffer: Spooled Audio");
		} else {
			m_aSpooledAudioDataManagers[1].m_pPointer = spoolLoader.m_pPointer;
			numDataManagers = 2;
			memorylogging_opentag("Permenant Buffer: Spooled Audio");
		}
		pChunkBuffer->Initialise(m_aSpooledAudioDataManagers, m_aSpooledAudioDataManagers + numDataManagers, buffer_size, noHeap);
		memorylogging_closetag();
		break;
	}
	case SpooledPackageType_Localisation: {
		size_t numDataManagers = 1;
		if (spoolLoader.m_pPointer == nullptr) {
			memorylogging_opentag("Spool Buffer: Spooled Text");
		} else {
			m_aSpooledTextDataManagers[1].m_pPointer = spoolLoader.m_pPointer;
			numDataManagers = 2;
			memorylogging_opentag("Permenant Buffer: Spooled Text");
		}
		pChunkBuffer->Initialise(m_aSpooledTextDataManagers, m_aSpooledTextDataManagers + numDataManagers, buffer_size, noHeap);
		memorylogging_closetag();
		break;
	}
	default:
		break;
	}
	return CAutoPtr_IChunkBuffer_int_{pChunkBuffer};
}

// 0x290f30 SpoolDataFactory::DeleteObject
void SpoolDataFactory::DeleteObject(struct CAutoPtr_const_IChunkBuffer_int_ &rpiChunkBuffer) {
	// locals in the PS2 build (incl. inlined callees):
	// struct void_hamster__SHamsterDelete d;
  void_hamster__SHamsterDelete d;
  
  d = void_hamster__SHamsterDelete();
  (&d)->operator()(rpiChunkBuffer.m_pPointer);
  return;
}

