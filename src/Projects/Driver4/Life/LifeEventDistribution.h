// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Life/LifeEventDistribution.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/LifeEventDistribution.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>

// 0x39fee8 FMainLifeChunkDistributor DistributeLifeChunks<FMainLifeChunkDistributor>
struct FMainLifeChunkDistributor FMainLifeChunkDistributor_DistributeLifeChunks_FMainLifeChunkDistributor_(struct CChunk &chunk, struct FMainLifeChunkDistributor distributor, struct SLifeDataObjects *pCreatedData) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SLifeDataObjects *pCreatedData;
	// int nNumberOfTastyNutritiousChunks;
	// struct CFileChunker chunky;
	// int nCurrentTastyNutritiousChunk;
	// int nChunkIndex;
	// uint32 nChunkFlavour;
	FILECHUNKIO *pFileIO = (FILECHUNKIO *)chunk.m_pFileChunker->GetChunkData(chunk.m_nChunkIndex);
	CFileChunker chunky;
	chunky.ReadFileChunkData(pFileIO, CCT_REFERENCE);
	int count = (int)chunky.GetChunkCount();
	for (int i = 0; i < count; i++) {
		CChunk sub;
		sub.m_pFileChunker = &chunky;
		sub.m_nChunkIndex = i;
		uint32 flavour = chunky.GetChunkContext(i);
		if (flavour == 0x444c454c) {
			FLifeLogicChunkDistributor logic;
			FLifeLogicChunkDistributor_DistributeLifeChunks_FLifeLogicChunkDistributor_(sub, logic, pCreatedData);
		}
	}
	FMainLifeChunkDistributor result;
	return result;
}

// 0x39ffe8 FLifeLogicChunkDistributor DistributeLifeChunks<FLifeLogicChunkDistributor>
struct FLifeLogicChunkDistributor FLifeLogicChunkDistributor_DistributeLifeChunks_FLifeLogicChunkDistributor_(struct CChunk &chunk, struct FLifeLogicChunkDistributor distributor, struct SLifeDataObjects *pCreatedData) {
	// locals in the PS2 build (incl. inlined callees):
	// struct FLifeLogicChunkDistributor distributor;
	// struct SLifeDataObjects *pCreatedData;
	// int nNumberOfTastyNutritiousChunks;
	// struct CFileChunker chunky;
	// int nCurrentTastyNutritiousChunk;
	// int nChunkIndex;
	FILECHUNKIO *pFileIO = (FILECHUNKIO *)chunk.m_pFileChunker->GetChunkData(chunk.m_nChunkIndex);
	FLifeLogicChunkDistributor logic;
	CFileChunker chunky;
	chunky.ReadFileChunkData(pFileIO, CCT_REFERENCE);
	int count = (int)chunky.GetChunkCount();
	for (int i = 0; i < count; i++) {
		CChunk sub;
		sub.m_nChunkIndex = i;
		sub.m_pFileChunker = &chunky;
		logic(sub, pCreatedData);
	}
	return logic;
}

// 0x3a0098 FLifeLogicChunkDistributor::operator()
void FLifeLogicChunkDistributor::operator()(struct CChunk &chunk, struct SLifeDataObjects *pCreatedData) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 nChunkFlavour;
	// int num;
	uint32 flavour = chunk.m_pFileChunker->GetChunkContext(chunk.m_nChunkIndex);
	switch (flavour) {
	case 0x454e454c: { // LENE
		CNetworkDataCollection *target = pCreatedData->m_networkData.m_pPointer;
		void *data = chunk.m_pFileChunker->GetChunkData(chunk.m_nChunkIndex);
		uintptr size = chunk.m_pFileChunker->GetChunkSize(chunk.m_nChunkIndex);
		target->Initialise(data, size);
		break;
	}
	case 0x434e454c: { // LENC
		void *data = chunk.m_pFileChunker->GetChunkData(chunk.m_nChunkIndex);
		FLifeNodeDistributor nodes;
		DistributeLifeChunks_FLifeNodeDistributor_(data, nodes, pCreatedData);
		break;
	}
	case 0x4253454c: { // LESB
		CLifeSpooledSoundBankTable *target = pCreatedData->m_spooledSounds.m_pPointer;
		void *data = chunk.m_pFileChunker->GetChunkData(chunk.m_nChunkIndex);
		uintptr size = chunk.m_pFileChunker->GetChunkSize(chunk.m_nChunkIndex);
		target->Initialise(data, size);
		break;
	}
	case 0x4341454c: { // LEAC
		FLifeActorDistributor actors;
		FLifeActorDistributor_DistributeLifeChunks_FLifeActorDistributor_(chunk, actors, pCreatedData);
		break;
	}
	case 0x4353454c: { // LESC
		CStringCollection *target = pCreatedData->m_strings.m_pPointer;
		void *data = chunk.m_pFileChunker->GetChunkData(chunk.m_nChunkIndex);
		uintptr size = chunk.m_pFileChunker->GetChunkSize(chunk.m_nChunkIndex);
		target->Initialise(data, size);
		break;
	}
	case 0x4357454c: { // LEWC
		void *data = chunk.m_pFileChunker->GetChunkData(chunk.m_nChunkIndex);
		CWireCollectionManager *target = pCreatedData->m_wires.m_pPointer;
		uintptr size = chunk.m_pFileChunker->GetChunkSize(chunk.m_nChunkIndex);
		target->Initialise(data, size);
		break;
	}
	case 0x5341454c: { // LEAS
		CActorSets *target = pCreatedData->m_actorSets.m_pPointer;
		void *data = chunk.m_pFileChunker->GetChunkData(chunk.m_nChunkIndex);
		uintptr size = chunk.m_pFileChunker->GetChunkSize(chunk.m_nChunkIndex);
		target->Initialise(data, size);
		break;
	}
	case 0x474e4946: { // FING
		const unsigned char *data = (const unsigned char *)chunk.m_pFileChunker->GetChunkData(chunk.m_nChunkIndex);
		uint16 eventID;
		memcpy(&eventID, data, 2);
		pCreatedData->m_fingerprint.m_eventID = eventID;
		memcpy(pCreatedData->m_fingerprint.m_pStructureKey, data + 2, 16);
		memcpy(pCreatedData->m_fingerprint.m_pNodePropertiesKey, data + 18, 16);
		memcpy(pCreatedData->m_fingerprint.m_pActorPropertiesKey, data + 34, 16);
		break;
	}
	case 0x4f43454c: { // LECO
		void *data = chunk.m_pFileChunker->GetChunkData(chunk.m_nChunkIndex);
		CScriptCounterCollection *target = pCreatedData->m_scriptCounters.m_pPointer;
		uintptr size = chunk.m_pFileChunker->GetChunkSize(chunk.m_nChunkIndex);
		target->Initialise(data, size);
		break;
	}
	case 0x5350454c: { // LEPS
		CLifePermanentSoundBankTable *target = pCreatedData->m_permanentSounds.m_pPointer;
		void *data = chunk.m_pFileChunker->GetChunkData(chunk.m_nChunkIndex);
		uintptr size = chunk.m_pFileChunker->GetChunkSize(chunk.m_nChunkIndex);
		target->Initialise(data, size);
		break;
	}
	case 0x5441454c: { // LEAT
		const int *data = (const int *)chunk.m_pFileChunker->GetChunkData(chunk.m_nChunkIndex);
		int num = data[0];
		pCreatedData->m_numAnimationBanks = num;
		if (0 < num) {
			pCreatedData->m_animationBank = *(const uint16 *)(data + 1);
		}
		break;
	}
	default:
		break;
	}
}

// 0x3a03f8 FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>
struct FLifeActorDistributor FLifeActorDistributor_DistributeLifeChunks_FLifeActorDistributor_(struct CChunk &chunk, struct FLifeActorDistributor distributor, struct SLifeDataObjects *pCreatedData) {
	void *pData = chunk.m_pFileChunker->GetChunkData(chunk.m_nChunkIndex);
	FLifeActorDistributor arg;
	return DistributeLifeChunks_FLifeActorDistributor_(pData, arg, pCreatedData);
}

// Template instances the PS2 emitted in AIManager.cpp (sce/unknown/Life/LifeEventDistribution.h): no skeleton marker.
// DistributeLifeChunks<FLifeActorDistributor> (asm 0x38e3b8)
struct FLifeActorDistributor DistributeLifeChunks_FLifeActorDistributor_(void *pData, struct FLifeActorDistributor distributor, struct SLifeDataObjects *pCreatedData) {
	CFileChunker chunky;
	chunky.ReadFileChunkData((FILECHUNKIO *)pData, CCT_REFERENCE);
	int count = (int)chunky.GetChunkCount();
	for (int i = 0; i < count; i++) {
		uint32 flavour = chunky.GetChunkContext(i);
		if (flavour == 0x4441454c) { // LEAD
			CLifeActorFactory *target = pCreatedData->m_actors.m_pPointer;
			void *data = chunky.GetChunkData(i);
			uintptr size = chunky.GetChunkSize(i);
			target->Initialise(data, size);
		} else if (flavour == 0x5250454c) { // LEPR
			CLifePropertyStream *target = pCreatedData->m_actorsStream.m_pPointer;
			void *data = chunky.GetChunkData(i);
			uintptr size = chunky.GetChunkSize(i);
			target->Initialise(data, size, pCreatedData->m_strings.m_pPointer);
		}
	}
	return distributor;
}

// DistributeLifeChunks<FLifeNodeDistributor> (asm 0x38e508)
struct FLifeNodeDistributor DistributeLifeChunks_FLifeNodeDistributor_(void *pData, struct FLifeNodeDistributor distributor, struct SLifeDataObjects *pCreatedData) {
	CFileChunker chunky;
	chunky.ReadFileChunkData((FILECHUNKIO *)pData, CCT_REFERENCE);
	int count = (int)chunky.GetChunkCount();
	for (int i = 0; i < count; i++) {
		uint32 flavour = chunky.GetChunkContext(i);
		if (flavour == 0x444e454c) { // LEND
			CLifeNodeFactory *target = pCreatedData->m_nodes.m_pPointer;
			void *data = chunky.GetChunkData(i);
			uintptr size = chunky.GetChunkSize(i);
			target->Initialise(data, size);
		} else if (flavour == 0x5250454c) { // LEPR
			CLifePropertyStream *target = pCreatedData->m_nodesStream.m_pPointer;
			void *data = chunky.GetChunkData(i);
			uintptr size = chunky.GetChunkSize(i);
			target->Initialise(data, size, pCreatedData->m_strings.m_pPointer);
		}
	}
	return distributor;
}
