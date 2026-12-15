// STATUS: PORTED untested: 0x15cd68(PS2 crash) 0x15d3d0(PS2 crash; compared line by line with the asm 2026-12-12) 0x15de30(PS2 crash; initial best weight 0x42d5e0 = FLT_MAX; compared line by line with the asm 2026-12-12) 0x15e628(PS2 crash)
// note (retest 2026-12-11, ticked per policy): random state seeded from the EE COP0 Count timer (not reproducible); remaining crashes/1-trial FAILs come from garbage inputs
// bucket: broken   PS2 file: Projects/Driver4/Data/CDataManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/CDataManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <math.h>
#include <string.h>
#include <stdio.h>

// PS2 constant at 0x42d5e0 (initial best weight in FindBestSwapMatchBySize).
#define DM_BESTWEIGHT_INIT BITCAST(float, 0x7f7fffffu)   // PS2 0x42d5e0 = FLT_MAX (read from the ELF)

// Inlined CChunkFile "step" of CDataManager::AreYouDoneYet: true when this file needs no more work.
static bool dm_step_file(struct CChunkFile &file) {
	if ((unsigned int)(file.m_eState - 1) < 2u) {
		bool done = file.m_piChunkBuffer.m_pPointer->AreYouDoneYet();
		if (done) {
			_10CChunkFile_m_cFileChunker.CloseChunks();
			if (file.m_eState == 1) {
				file.m_piChunkBuffer.m_pPointer->Activate();
				file.m_eState = 3;
			} else {
				file.m_eState = 0;
			}
		}
		return done;
	}
	return true;
}

// Inlined CChunkFile "open" of CDataManager::AreYouDoneYet.
static void dm_open_file(struct CChunkFile &file) {
	if (_10CChunkFile_m_cFileChunker.OpenChunks(file.m_strFilename.m_str)) {
		g_buildInfo.CheckForBuildInfoChunk(file.m_strFilename.m_str, _10CChunkFile_m_cFileChunker);
		file.m_piChunkBuffer.m_pPointer->RegisterData(_10CChunkFile_m_cFileChunker, file.m_nChunkNumber);
		file.m_eState = 1;
	} else {
		file.m_eState = 4;
	}
}

// 0x15cd68 CDataManager::~CDataManager
CDataManager::~CDataManager() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
	// struct void_hamster__SHamsterDelete d;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_CDataManager__SLifeEventData_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ to;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_CDataManager__SLifeEventData_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// int __in_chrg;
	void_hamster__SHamsterDelete d;
	// PS2 vtable store (CDataManager) has no PC equivalent.
	((CGameSoundManager *)_7hamster_g_aSingletons[0x5e])->Release();
	void_hamster__DeleteSingletonObjectVar_CGameSoundManager_((ESingletonType)0x5e);
	// fixed_vector<CChunkFile>::clear(), inlined: deletes each file's chunk buffer
	for (size_t i = 0; i < this->m_vFiles.m_size; i++) {
		d = void_hamster__SHamsterDelete();
		d(this->m_vFiles.m_array[i].m_piChunkBuffer.m_pPointer);
	}
	this->m_vFiles.m_size = 0;
	((CGameOverlayManager *)_7hamster_g_aSingletons[0x80])->Release();
	void_hamster__DeleteSingletonObjectVar_CGameOverlayManager_((ESingletonType)0x80);
	void_hamster__DeleteSingletonObjectVar_IDriveTypeLookup_((ESingletonType)0x44);
	void_hamster__DeleteSingletonObjectVar_Id3phys_((ESingletonType)0x22);
	void_hamster__DeleteSingletonObjectVar_LitterManager_((ESingletonType)0x6d);
	void_hamster__DeleteSingletonObjectVar_CSkyManager_((ESingletonType)0x77);
	void_hamster__DeleteSingletonObjectVar_CParticleEffectManager_((ESingletonType)0x7a);
	// m_lifeEvents destructor (inlined): each node's SLifeEventData dtor deletes its chunk buffer
	struct fixed_list_node_pointers *end = &this->m_lifeEvents.m_end;
	struct fixed_list_node_pointers *node = this->m_lifeEvents.m_end.next;
	while (node != end) {
		struct fixed_list_node_pointers *next = node->next;
		d = void_hamster__SHamsterDelete();
		d(((struct fixed_node_CDataManager__SLifeEventData_fuz__fixed_list_node_pointers_ *)node)->value.chunkFile.m_piChunkBuffer.m_pPointer);
		node = next;
	}
	// m_vFiles destructor (inlined)
	for (size_t i = 0; i < this->m_vFiles.m_size; i++) {
		d = void_hamster__SHamsterDelete();
		d(this->m_vFiles.m_array[i].m_piChunkBuffer.m_pPointer);
	}
	// PS2 vtable store (IInterface); deleting-dtor flag handled by C++ delete.
}

// 0x15cf00 CDataManager::Load
void CDataManager::Load() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_vector_hamster__CAutoPtr_IChunkDataManager_int__32_ri__fuz_container_failure_policy_ vManagers;
	// creator_function_return_type p;
	// size_t index;
	// char hudname[128];
	// size_t size;
	// Hand-written from the asm (0x15cf00).
	if (this->m_vFiles.m_size != 0)
		return;
	_7hamster_g_aSingletons[0x22] = hamster__CreateObject((ESingletonType)0x22);
	((Id3phys *)_7hamster_g_aSingletons[0x22])->Initialise(BITCAST(float, 0x3c088889u));
	g_physics_engine = ((Id3phys *)_7hamster_g_aSingletons[0x22])->GetPhysicsEngine();
	phEnginePostCollisionCallBackSet(g_physics_engine, PostCollisionCB);
	_7hamster_g_aSingletons[0x44] = hamster__CreateObject((ESingletonType)0x44);
	_7hamster_g_aSingletons[0x77] = hamster__CreateObject((ESingletonType)0x77);
	((CSkyManager *)_7hamster_g_aSingletons[0x77])->Initialise();
	_7hamster_g_aSingletons[0x6d] = hamster__CreateObject((ESingletonType)0x6d);
	_7hamster_g_aSingletons[0x7a] = hamster__CreateObject((ESingletonType)0x7a);
	((CParticleEffectManager *)_7hamster_g_aSingletons[0x7a])->Initialise();
	struct fixed_vector_hamster__CAutoPtr_IChunkDataManager_int__32_ri__fuz_container_failure_policy_ vManagers;
	struct CAutoPtr_IChunkDataManager_int_ *begin = &vManagers.m_array[0];
	vManagers.m_array[0].m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[4];
	vManagers.m_size = 1;
	this->AddChunkBuffer(begin, begin + 1, true, (char *)"skies\\sky_trapped.d3s", false, false);
	vManagers.m_array[vManagers.m_size].m_pPointer = static_cast<IChunkDataManager *>((CSkyManager *)_7hamster_g_aSingletons[0x77]);
	vManagers.m_size++;
	this->AddChunkBuffer(begin, begin + vManagers.m_size, true, gs_LevelList.GetDynamicSkyFilename(), true, false);
	vManagers.m_size--;
	vManagers.m_array[vManagers.m_size].m_pPointer = static_cast<IChunkDataManager *>((LitterManager *)_7hamster_g_aSingletons[0x6d]);
	vManagers.m_size++;
	this->AddChunkBuffer(begin, begin + vManagers.m_size, true, ((LitterManager *)_7hamster_g_aSingletons[0x6d])->GetLitterFilename(), true, false);
	vManagers.m_size--;
	vManagers.m_array[vManagers.m_size].m_pPointer = static_cast<IChunkDataManager *>((CParticleEffectManager *)_7hamster_g_aSingletons[0x7a]);
	vManagers.m_size++;
	this->AddChunkBuffer(begin, begin + vManagers.m_size, true, (char *)"sfx\\particleeffects.ppx", true, false);
	vManagers.m_size--;
	this->AddChunkBuffer(begin, begin + vManagers.m_size, true, (char *)"sfx\\sfx.pmu", false, false);
	this->AddChunkBuffer(begin, begin + vManagers.m_size, true, gs_LevelList.GetMapFilename(), false, false);
	_7hamster_g_aSingletons[0x80] = hamster__CreateObject((ESingletonType)0x80);
	((CGameOverlayManager *)_7hamster_g_aSingletons[0x80])->Initialise();
	char hudname[128];
	sprintf(hudname, "%s.GFX", gs_LevelList.GetHUDFilename());
	this->AddChunkBuffer(begin, begin + vManagers.m_size, true, hudname, false, false);
	struct CChunkFile &first = this->m_vFiles.m_array[0];
	this->m_iLoading = &first;
	if (_10CChunkFile_m_cFileChunker.OpenChunks(first.m_strFilename.m_str)) {
		g_buildInfo.CheckForBuildInfoChunk(first.m_strFilename.m_str, _10CChunkFile_m_cFileChunker);
		first.m_piChunkBuffer.m_pPointer->RegisterData(_10CChunkFile_m_cFileChunker, first.m_nChunkNumber);
		first.m_eState = 1;
	} else {
		first.m_eState = 4;
	}
	((IMenuManager *)_7hamster_g_aSingletons[0x4f])->LoadMenu(gs_LevelList.GetPauseMenu(), (EMenu)2, false);
	// vManagers destructor: CAutoPtr elements have trivial destructors
}

// 0x15d2f0 CDataManager::Unload
void CDataManager::Unload() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CChunkFile *iFile;
	// size_t index;
	for (size_t i = 0; i < this->m_vFiles.m_size; i++) {
		struct CChunkFile &file = this->m_vFiles.m_array[i];
		if (file.m_eState == 3) {
			file.m_piChunkBuffer.m_pPointer->Deactivate();
			file.m_piChunkBuffer.m_pPointer->UnregisterData();
			file.m_eState = 2;
		} else {
			file.m_eState = 0;
		}
	}
	((IMenuManager *)_7hamster_g_aSingletons[0x4f])->UnLoadMenu((EMenu)2);
}

// 0x15d3d0 CDataManager::AreYouDoneYet
bool CDataManager::AreYouDoneYet() {
	// locals in the PS2 build (incl. inlined callees):
	// bool bDone;
	// size_t index;
	// struct CChunkFile *i;
	// struct SLifeEventData led;
	// struct void_hamster__SHamsterDelete d;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_CDataManager__SLifeEventData_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iter;
	// Hand-written from the asm (0x15d3d0).
	bool bDone;
	struct CChunkFile *filesEnd = &this->m_vFiles.m_array[0] + this->m_vFiles.m_size;
	if (this->m_iLoading != filesEnd) {
		bDone = false;
		struct CChunkFile *file = this->m_iLoading;
		bool ok = dm_step_file(*file);
		if (ok) {
			struct CChunkFile *next = this->m_iLoading + 1;
			this->m_iLoading = next;
			if (next == &this->m_vFiles.m_array[0] + this->m_vFiles.m_size) {
				bDone = true;
			} else {
				dm_open_file(*next);
			}
		}
	} else {
		bDone = true;
		for (size_t i = 0; &this->m_vFiles.m_array[0] + i != &this->m_vFiles.m_array[0] + this->m_vFiles.m_size; i++) {
			if (!dm_step_file(this->m_vFiles.m_array[i]))
				bDone = false;
		}
	}
	struct fixed_list_node_pointers *end = &this->m_lifeEvents.m_end;
	struct fixed_list_node_pointers *iter = this->m_iterLifeEventLoading.debug.ptr;
	if (iter != end) {
		// the node's SLifeEventData is copied; the copy is updated, then destroyed
		struct SLifeEventData &src = this->m_iterLifeEventLoading.debug.data->value;
		struct SLifeEventData led;
		led.lifeEventID = src.lifeEventID;
		led.chunkFile.m_eState = src.chunkFile.m_eState;
		led.chunkFile.m_piChunkBuffer.m_pPointer = src.chunkFile.m_piChunkBuffer.m_pPointer;
		strcpy(led.chunkFile.m_strFilename.m_str, src.chunkFile.m_strFilename.m_str);
		led.chunkFile.m_nChunkNumber = src.chunkFile.m_nChunkNumber;
		if (dm_step_file(led.chunkFile)) {
			struct fixed_list_node_pointers *next = this->m_iterLifeEventLoading.debug.ptr->next;
			this->m_iterLifeEventLoading.debug.ptr = next;
			if (next != end) {
				bDone = false;
				dm_open_file(led.chunkFile);
			}
		}
		void_hamster__SHamsterDelete d = void_hamster__SHamsterDelete();
		d(led.chunkFile.m_piChunkBuffer.m_pPointer);
	} else {
		for (struct fixed_list_node_pointers *node = this->m_lifeEvents.m_end.next; node != end; node = node->next) {
			if (!dm_step_file(((struct fixed_node_CDataManager__SLifeEventData_fuz__fixed_list_node_pointers_ *)node)->value.chunkFile))
				bDone = false;
		}
	}
	bool menusDone = ((IMenuManager *)_7hamster_g_aSingletons[0x4f])->AreYouDoneYet();
	return menusDone && bDone;
}

// 0x15d840 CDataManager::AddChunkBuffer
void CDataManager::AddChunkBuffer(struct CAutoPtr_IChunkDataManager_int_ *iManagerBegin, struct CAutoPtr_IChunkDataManager_int_ *iManagerEnd, bool bRenderer, char *szFilename, bool bMayHaveMultipleChunks, bool bReverseLoadingOrder) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int nChunks;
	// int n;
	// int nChunk;
	// size_t index;
	// struct void_hamster__SHamsterDelete d;
	// char *str;
	// creator_function_return_type p;
	// unsigned int n;
	// Hand-written from the asm (0x15d840).
	unsigned int nChunks = 1;
	if (bMayHaveMultipleChunks) {
		_10CChunkFile_m_cFileChunker.OpenChunks(szFilename);
		nChunks = _10CChunkFile_m_cFileChunker.GetChunkCount();
		_10CChunkFile_m_cFileChunker.CloseChunks();
	}
	if (nChunks == 0)
		return;
	unsigned int n = 0;
	do {
		unsigned int n1 = n + 1;
		unsigned int nChunk = n;
		if (bReverseLoadingOrder)
			nChunk = nChunks - n1;
		// push_back(CChunkFile()) inlined: a temporary with a null buffer and an empty name
		{
			struct CChunkFile &slot = this->m_vFiles.m_array[this->m_vFiles.m_size];
			slot.m_piChunkBuffer.m_pPointer = nullptr;
			slot.m_eState = 0;   // PS2: uninitialised temporary field (overwritten below)
			slot.m_strFilename.m_str[0] = '\0';
			slot.m_nChunkNumber = 0;   // PS2: uninitialised temporary field (overwritten below)
			this->m_vFiles.m_size++;
			void_hamster__SHamsterDelete d = void_hamster__SHamsterDelete();
			d((IChunkBuffer *)nullptr);
		}
		struct CChunkFile &file = this->m_vFiles.m_array[this->m_vFiles.m_size - 1];
		struct quick_fixed_string_64_ str;
		memset(str.m_str, 0, sizeof(str.m_str));   // PS2: stack bytes past the terminator are garbage
		strcpy(str.m_str, szFilename);
		IChunkBuffer *buffer = (IChunkBuffer *)hamster__CreateObject(EFactoryType_ChunkBuffer);
		hamster__GetFactoryName(EFactoryType_ChunkBuffer);
		struct CAutoPtr_IChunkMemoryPool_int_ heap;
		heap.m_pPointer = nullptr;
		file.m_piChunkBuffer.m_pPointer = buffer->Initialise(iManagerBegin + (bRenderer ? 0 : 1), iManagerEnd, 0, heap);
		file.m_eState = 0;
		memcpy(file.m_strFilename.m_str, str.m_str, sizeof(str.m_str));
		file.m_nChunkNumber = nChunk;
		n = n1;
	} while (n != nChunks);
}

// 0x15da80 nVehicleGameSpoolingStubs::GameNominateVehicleToPush
tVehicleModelUID nVehicleGameSpoolingStubs__GameNominateVehicleToPush(tVehicleModelUID *pLoadedList, uint loadednum, tVehicleModelUID notthisone) {
	// locals in the PS2 build (incl. inlined callees):
	// uint8 numPreferredVehicles;
	// SpooledEntryID *preferredVehiclesIDArray;
	// uint8 *preferredVehiclesWeightsArray;
	// unsigned int AInumbers[20];
	// uint AImax;
	// float AIfrac;
	// tVehicleModelUID picked;
	// float pickedval;
	// uint i;
	// uint j;
	// float weight;
	// Hand-written from the asm (0x15da80).
	uint8 numPreferredVehicles = 0;
	SpoolableResourceManager *spool = (SpoolableResourceManager *)_7hamster_g_aSingletons[0x4c];
	SpooledEntryID *preferred = spool->GetPreferredEntities((SpooledPackageType)0, numPreferredVehicles);
	uint8 *weights = ((SpoolableResourceManager *)_7hamster_g_aSingletons[0x4c])->GetPreferredDensities((SpooledPackageType)0);
	if (numPreferredVehicles > 0x14)
		numPreferredVehicles = 0x14;
	CIVehicleManager *vm = (CIVehicleManager *)_7hamster_g_aSingletons[0xc4];
	for (uint i = 0; i < loadednum; i++) {
		tVehicleModelUID t = pLoadedList[i];
		if (vm->IsRequired(t))
			continue;
		if (vm->IsNominated(pLoadedList[i]))
			continue;
		t = pLoadedList[i];
		if (notthisone == t)
			continue;
		if ((((uint)t >> 12) & 0xf) != 0) {
			if (((AIManagerClass *)_7hamster_g_aSingletons[0x29])->AIManagerNumberOfAIVehicles(t) != 0)
				continue;
		}
		uint n = numPreferredVehicles;
		uint j = 0;
		bool found = false;
		while (j < n) {
			if ((uint)pLoadedList[i] == (uint)preferred[j]) {
				found = true;
				break;
			}
			j++;
		}
		if (!found)
			return pLoadedList[i];
	}
	unsigned int AInumbers[20];
	uint AImax = 0;
	for (uint i = 0; i < numPreferredVehicles; i++) {
		unsigned int count = ((AIManagerClass *)_7hamster_g_aSingletons[0x29])->AIManagerNumberOfAIVehicles((tVehicleModelUID)preferred[i]);
		AInumbers[i] = count;
		if (AImax < count)
			AImax = count;
	}
	float AIfrac = 1.0f;
	if (AImax != 0)
		AIfrac = 1.0f / (float)(int)AImax;
	IVehicleSpecificationManager *specs = (IVehicleSpecificationManager *)_7hamster_g_aSingletons[0xc1];
	tVehicleModelUID picked = (tVehicleModelUID)0xc9;
	float pickedval = 12800.0f;
	for (uint i = 0; i < numPreferredVehicles; i++) {
		float weight = (float)(int)weights[i] * ((float)(int)AInumbers[i] * AIfrac * BITCAST(float, 0x3c23d70au));
		tVehicleModelUID id = (tVehicleModelUID)preferred[i];
		if (!(weight < pickedval))
			continue;
		if (!specs->IsVehicleLoaded(id))
			continue;
		if (vm->IsRequired(id))
			continue;
		if (vm->IsNominated(id))
			continue;
		if (notthisone == id)
			continue;
		picked = (tVehicleModelUID)preferred[i];
		pickedval = weight;
	}
	return picked;
}

// 0x15dd90 nVehicleWeaponStubs::FireTankGun
void nVehicleWeaponStubs__FireTankGun(MAv4ref point, MAv4ref direction, PHobject *pObj) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal dummy;
	// Hand-written from the asm (0x15dd90): VU0 lanes.
	const float *vel = phObjectVelocity(pObj);
	const float *dir = AP_F4(direction.m_Vector);
	struct MAv4 velocity;
	float *v = AP_F4(velocity.m_Vector);
	v[0] = vel[0] * 1.0f + dir[0] * 20.0f;
	v[1] = vel[1] * 1.0f + dir[1] * 20.0f;
	v[2] = vel[2] * 1.0f + dir[2] * 20.0f;
	v[3] = 0.0f + dir[3] * 20.0f;
	struct CAutoPtr_ICharacter_int_ charIgnore;
	charIgnore.m_pPointer = nullptr;
	struct CAutoPtr_IVehicle_int_ vehIgnore;
	vehIgnore.m_pPointer = nullptr;
	((Ikillkillkill *)_7hamster_g_aSingletons[0x6b])->ShootRocket(point, velocity, charIgnore, vehIgnore);
	((CGunSoundManager *)_7hamster_g_aSingletons[99])->Gunshot(point, (EWeapons)0xd);
}

// 0x15de30 FindBestSwapMatchBySize
tVehicleModelUID FindBestSwapMatchBySize(tVehicleModelUID matchme) {
	// locals in the PS2 build (incl. inlined callees):
	// tVSCTEntry *pVSCTMatchme;
	// bool tryingToMatchRare;
	// bool tryingToMatchTintable;
	// bool tryingToMatchTrailer;
	// bool tryingToMatchParkable;
	// struct CAutoPtr_const_IVehicleSpecification_int_ piSpec;
	// float X;
	// float Y;
	// float Z;
	// tVehicleModelUID vehicles[12];
	// uint num;
	// float bestweight;
	// tVehicleModelUID best;
	// uint i;
	// tVSCTEntry *pVSCTCurrent;
	// bool istrailer;
	// uint vehicle_UID;
	// struct CAutoPtr_const_IVehicleSpecification_int_ piSpecOut;
	// float weight;
	// Hand-written from the asm (0x15de30).
	tVSCTEntry *pVSCTMatchme = ((CVSCTManager *)_7hamster_g_aSingletons[0xc3])->GetVSCTEntry(matchme);
	bool tryingToMatchRare = ((pVSCTMatchme->vehicleFlags >> 6) & 1) != 0;
	bool tryingToMatchTintable = ((pVSCTMatchme->vehicleFlags >> 5) & 1) != 0;
	uint8 cls = pVSCTMatchme->physicsClass;
	bool tryingToMatchTrailer = (cls == 3 || cls == 9 || cls == 10);
	IVehicleSpecificationManager *specs = (IVehicleSpecificationManager *)_7hamster_g_aSingletons[0xc1];
	bool notParkable = (((pVSCTMatchme->vehicleFlags >> 4) ^ 1) & 1) != 0;
	bool matchIsBike = pVSCTMatchme->physicsClass == 6;
	if (!specs->IsVehicleLoaded(matchme))
		return (tVehicleModelUID)0xc9;
	tVehicleModelUID best = (tVehicleModelUID)0xc9;
	const CVehicleSpecification *piSpec = specs->GetVehicleSpecification(matchme).m_pPointer;
	float Z = piSpec->m_Bounds[2];
	float X = piSpec->m_Bounds[0];
	float Y = piSpec->m_Bounds[1];
	tVehicleModelUID vehicles[12];
	uint num = specs->GetLoadedVehiclesList(vehicles, 0xc);
	float bestweight = DM_BESTWEIGHT_INIT;
	for (uint i = 0; i < num; i++) {
		if (vehicles[i] == matchme)
			continue;
		tVSCTEntry *pVSCTCurrent = ((CVSCTManager *)_7hamster_g_aSingletons[0xc3])->GetVSCTEntry(vehicles[i]);
		uint8 c = pVSCTCurrent->physicsClass;
		bool istrailer = (c == 3 || c == 9 || c == 10);
		bool isBike = pVSCTCurrent->physicsClass == 6;
		if (tryingToMatchRare && (pVSCTCurrent->vehicleFlags & 0x40) == 0)
			continue;
		if (notParkable && (pVSCTCurrent->vehicleFlags & 0x10) != 0)
			continue;
		if ((((uint)vehicles[i] >> 12) & 0xf) != 0)
			continue;
		if (tryingToMatchTrailer != istrailer)
			continue;
		if (matchIsBike != isBike)
			continue;
		IVehicleSpecificationManager *specs2 = (IVehicleSpecificationManager *)_7hamster_g_aSingletons[0xc1];
		CVehicleSpecification *candSpec = const_cast<CVehicleSpecification *>(static_cast<const CVehicleSpecification *>(specs2->GetVehicleSpecification(vehicles[i]).m_pPointer));
		tVehicleModelUID vehicle_UID = candSpec->GetVehicleType();
		if (vehicle_UID != vehicles[i])
			continue;
		if (((CIVehicleManager *)_7hamster_g_aSingletons[0xc4])->IsDeprecated(vehicle_UID))
			continue;
		if ((pVSCTCurrent->vehicleFlags & 2) == 0)
			continue;
		if (!tryingToMatchTintable && (pVSCTCurrent->vehicleFlags & 0x20) != 0)
			continue;
		const CVehicleSpecification *piSpecOut = specs->GetVehicleSpecification(vehicles[i]).m_pPointer;
		float dz = fabsf(piSpecOut->m_Bounds[2] - Z);
		float dx = fabsf(piSpecOut->m_Bounds[0] - X);
		float dy = fabsf(piSpecOut->m_Bounds[1] - Y);
		float weight = (dx + dy) + dz * 1.5f;
		if (weight < bestweight) {
			best = vehicles[i];
			bestweight = weight;
		}
	}
	return best;
}

// 0x15e1a8 FindMatchingTint
uint FindMatchingTint(tVehicleModelUID typein, uint tintin, tVehicleModelUID typeout) {
	// locals in the PS2 build (incl. inlined callees):
	// struct cVehicleProperties *pOut;
	// float R;
	// float G;
	// float B;
	// float wR;
	// float wG;
	// float wB;
	// float best;
	// uint select;
	// eVPropID id;
	// MAreal x;
	// MAreal y;
	// uint i;
	// float tR;
	// float tG;
	// float weight;
	// Hand-written from the asm (0x15e1a8).
	IVehicleSpecificationManager *specs = (IVehicleSpecificationManager *)_7hamster_g_aSingletons[0xc1];
	if (!specs->IsVehicleLoaded(typein) || !specs->IsVehicleLoaded(typeout))
		return 0;
	const CVehicleSpecification *pIn = specs->GetVehicleSpecification(typein).m_pPointer;
	const CVehicleSpecification *pOutSpec = specs->GetVehicleSpecification(typeout).m_pPointer;
	const struct cVehicleProperties *pOut = &pOutSpec->m_HandlingMagicVals;
	const float k = BITCAST(float, 0x3b808081u);   // 1/255
	uint32 c = pIn->m_HandlingMagicVals.m_TweakVals[0x8e + (tintin & 7)].data;
	float R = (float)(int)(c >> 24) * k;
	float G = (float)(int)((c & 0xff0000u) >> 16) * k;
	float B = (float)(int)((c & 0xff00u) >> 8) * k;
	float wR = 1.0f, wG = 1.0f, wB = 1.0f;
	float m = B > G ? B : G;
	m = m > R ? m : R;
	if (!(m == 0.0f)) {
		wB = B / m;
		wR = R / m;
		wG = G / m;
	}
	float best = 3.0f;
	uint select = 0;
	for (uint i = 0; i < 7; i++) {
		uint32 t = pOut->m_TweakVals[0x8e + i].data;
		float tR = (float)(int)(t >> 24) * k;
		float tG = (float)(int)((t & 0xff0000u) >> 16) * k;
		float tB = (float)(int)((t & 0xff00u) >> 8) * k;
		float weight = (fabsf(tR - R) * wR + fabsf(tG - G) * wG) + fabsf(tB - B) * wB;
		if (weight < best) {
			best = weight;
			select = i;
		}
	}
	return select;
}

// 0x15e628 CDataManager::Initialise
void CDataManager::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
	// size_t index;
  size_t index;
  
  _7hamster_g_aSingletons[ESingletonType_GameSoundManager] = hamster__CreateObject(ESingletonType_GameSoundManager);
  ((CGameSoundManager *)(_7hamster_g_aSingletons[ESingletonType_GameSoundManager]))->Initialise((char *)"SOUNDS\134GAMEDATA.DAT");
  index = (this->m_vFiles).m_size;
  (this->m_iterLifeEventLoading).debug.ptr = &(this->m_lifeEvents).m_end;
  this->m_iLoading = &(this->m_vFiles).m_array[0] + index;
  return;
}

// 0x15e690 GetPlayerVehicleBulletImmunity
MAreal GetPlayerVehicleBulletImmunity() {
  return g_PlayerVehicleBulletScaler;
}

// 0x15e6a0 nVSpecTemporaryHacks::GetVehicleType
eVehicleType nVSpecTemporaryHacks__GetVehicleType(struct CAutoPtr_const_IVehicleSpecification_int_ piSpec) {
	// locals in the PS2 build (incl. inlined callees):
	// tVSCTEntry *pVSCT;
  tVehicleModelUID tvuidin;
  tVSCTEntry *pVSCT;
  eVehicleType eVar2;
  
  tvuidin = (((CVehicleSpecification *)piSpec.m_pPointer))->CVehicleSpecification::GetVehicleType();
  pVSCT = ((CVSCTManager *)(_7hamster_g_aSingletons[ESingletonType_VSCTManager]))->GetVSCTEntry(tvuidin);
  if (pVSCT == nullptr) {
    eVar2 = eVehicleType_Car;
  }
  else {
    eVar2 = (eVehicleType)pVSCT->physicsClass;
  }
  return eVar2;
}

// 0x15e6d8 GetVehicleNameFromID
void GetVehicleNameFromID(tVehicleModelUID muid, char *buffer, size_t buffer_size) {
	// locals in the PS2 build (incl. inlined callees):
	// tVSCTEntry *pVSCT;
  tVSCTEntry *pVSCT;
  
  pVSCT = ((CVSCTManager *)(_7hamster_g_aSingletons[0xc3]))->CVSCTManager::GetVSCTEntry(muid);
  if (pVSCT == (tVSCTEntry *)0x0) {
    strncpy(buffer,(char *)"unknown",buffer_size);
  }
  else {
    strncpy(buffer, (const char *)(pVSCT->textName), buffer_size);
  }
  buffer[buffer_size - 1] = '\0';
  return;
}

// 0x15e750 GetVehicleIDFromPartialNameInsensitive
tVehicleModelUID GetVehicleIDFromPartialNameInsensitive(char *in) {
	// locals in the PS2 build (incl. inlined callees):
	// uint max_;
	// uint i;
	// tVSCTEntry *pVSCT;
  tVehicleModelUID tVar1;
  tVSCTEntry *pVSCT;
  long lVar3;
  tVehicleModelUID tvuidin;
  
  tvuidin = tVehicleModelUID_First;
  tVar1 = (tVehicleModelUID)(((CVSCTManager *)(_7hamster_g_aSingletons[0xc3]))->CVSCTManager::GetNumEntries());
  if (tVar1 != tVehicleModelUID_First) {
    do {
      pVSCT = ((CVSCTManager *)(_7hamster_g_aSingletons[0xc3]))->CVSCTManager::GetVSCTEntry(tvuidin);
      if ((pVSCT != (tVSCTEntry *)0x0) && (lVar3 = strncasecmp((const char *)(pVSCT->textName), in, 0x10), lVar3 == 0)) {
        return tvuidin;
      }
      tvuidin = (tVehicleModelUID)(tvuidin + 1);
    } while (tvuidin < tVar1);
  }
  return tVehicleModelUID_Invalid;
}

// 0x15e7f0 nVehicleGameSpoolingStubs::GameHasNoInstancesRemaining
bool nVehicleGameSpoolingStubs__GameHasNoInstancesRemaining(tVehicleModelUID t) {
  unsigned int aIManagerNumberOfAIVehicles;
  
  aIManagerNumberOfAIVehicles = ((AIManagerClass *)(_7hamster_g_aSingletons[ESingletonType_AIManager]))->AIManagerNumberOfAIVehicles(t);
  return aIManagerNumberOfAIVehicles == 0;
}

// 0x15e820 nVehicleGameSpoolingStubs::AnyRareVehicleIsLoadedAsPreferred
bool nVehicleGameSpoolingStubs__AnyRareVehicleIsLoadedAsPreferred() {
  return true;
}

// 0x15e828 nVehicleGameSpoolingStubs::SignalReadyForPreferredLoad
void nVehicleGameSpoolingStubs__SignalReadyForPreferredLoad() {
  ((SpoolableResourceManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager]))->RequestPreferredReadyForLoad(SpooledPackageType_Vehicles);
  return;
}

// 0x15e850 nVehicleGameSpoolingStubs::Game_NominateReleaseEntryID_Vehicle
tVehicleModelUID nVehicleGameSpoolingStubs__Game_NominateReleaseEntryID_Vehicle(uint16_t type, ESpoolPriority pri, bool immediate) {
  tVehicleModelUID aIManagerLeastSignificantVehicleType;
  
  aIManagerLeastSignificantVehicleType = ((AIManagerClass *)(_7hamster_g_aSingletons[ESingletonType_AIManager]))->AIManagerLeastSignificantVehicleType();
  return aIManagerLeastSignificantVehicleType;
}

// 0x15e878 nVehicleGameSpoolingStubs::Game_CancelNominatedRelease_Vehicle
void nVehicleGameSpoolingStubs__Game_CancelNominatedRelease_Vehicle(unsigned short unused0, ESpoolPriority unused1, unsigned short unused2) {
  return;
}

// 0x15e880 nVehicleGameSpoolingStubs::Game_EmergencyGetRidOfVehicle
bool nVehicleGameSpoolingStubs__Game_EmergencyGetRidOfVehicle(struct CAutoPtr_IVehicle_int_ piVehicle) {
	// locals in the PS2 build (incl. inlined callees):
	// uint n;
  unsigned int numberOfVehicles;
  unsigned int numberOfVehicles2;
  
  numberOfVehicles = ((CIVehicleManager *)(_7hamster_g_aSingletons[ESingletonType_VehicleManager]))->GetNumberOfVehicles();
  D4SafeDeleteSomebodyElsesVehicle(piVehicle);
  numberOfVehicles2 = ((CIVehicleManager *)(_7hamster_g_aSingletons[ESingletonType_VehicleManager]))->GetNumberOfVehicles();
  return numberOfVehicles2 < numberOfVehicles;
}

// 0x15e8d8 nVehicleGameSpoolingStubs::Game_EmergencyGetRidOfVehicle
void nVehicleGameSpoolingStubs__Game_EmergencyGetRidOfVehicle(uint16_t type) {
  bool bVar1;
  
  if ((_7hamster_g_aSingletons[0x29] != 0) && (bVar1 = ((AIManagerClass *)(_7hamster_g_aSingletons[0x29]))->AIManagerClass::AIManagerAIVehicleHotSwapAll((tVehicleModelUID)((uint)(ushort)type)), !bVar1)) {
    ((AIManagerClass *)(_7hamster_g_aSingletons[0x29]))->AIManagerClass::AIManagerAIVehicleDeleteAll((tVehicleModelUID)((uint)(ushort)type));
  }
  return;
}

// 0x15e930 nVehicleRumbleStubs::BumpySurfaceRumble
void nVehicleRumbleStubs__BumpySurfaceRumble(MAreal bumpiness) {
  float fVar1;
  
  if ((0.01f < bumpiness) && (fVar1 = ((CIVehicleManager *)(_7hamster_g_aSingletons[ESingletonType_VehicleManager]))->GetRandom(), fVar1 < bumpiness)) {
    ((CRumble *)(_7hamster_g_aSingletons[ESingletonType_Rumble]))->SetBumpyRoad(EPlayer1, bumpiness);
  }
  return;
}

// 0x15e9a0 VehicleDayNightCycleStubs::SetNightLightsDefaultOn
void VehicleDayNightCycleStubs__SetNightLightsDefaultOn(bool b) {
  _25VehicleDayNightCycleStubs_g_bNightLightsOn = b;
  return;
}

// 0x15e9a8 VehicleDayNightCycleStubs::NightLightsDefaultOn
bool VehicleDayNightCycleStubs__NightLightsDefaultOn() {
	return _25VehicleDayNightCycleStubs_g_bNightLightsOn;
}

// 0x15e9b0 VehicleDayNightCycleStubs::SetLitInstancesRequired
void VehicleDayNightCycleStubs__SetLitInstancesRequired(bool b) {
  _25VehicleDayNightCycleStubs_g_bLitInstancesRequired = b;
  return;
}

// 0x15e9b8 VehicleDayNightCycleStubs::LitInstancesRequired
bool VehicleDayNightCycleStubs__LitInstancesRequired() {
	return _25VehicleDayNightCycleStubs_g_bLitInstancesRequired;
}

// 0x15e9c0 VehicleDayNightCycleStubs::SetShadowsRequired
void VehicleDayNightCycleStubs__SetShadowsRequired(bool b) {
  _25VehicleDayNightCycleStubs_g_bShadowsRequired = b;
  return;
}

// 0x15e9c8 VehicleDayNightCycleStubs::ShadowsRequired
bool VehicleDayNightCycleStubs__ShadowsRequired() {
	return _25VehicleDayNightCycleStubs_g_bShadowsRequired;
}

// 0x15e9d0 VehicleDayNightCycleStubs::SetBlobShadowsRequired
void VehicleDayNightCycleStubs__SetBlobShadowsRequired(bool b) {
  _25VehicleDayNightCycleStubs_g_bBlobShadowsRequired = b;
  return;
}

// 0x15e9d8 VehicleDayNightCycleStubs::BlobShadowsRequired
bool VehicleDayNightCycleStubs__BlobShadowsRequired() {
	return _25VehicleDayNightCycleStubs_g_bBlobShadowsRequired;
}

// 0x15e9e0 VehicleDayNightCycleStubs::SetHeadlightFlaresRequired
void VehicleDayNightCycleStubs__SetHeadlightFlaresRequired(bool b) {
  _25VehicleDayNightCycleStubs_g_bHeadlightFlaresRequired = b;
  return;
}

// 0x15e9e8 VehicleDayNightCycleStubs::HeadlightFlaresRequired
bool VehicleDayNightCycleStubs__HeadlightFlaresRequired() {
	return _25VehicleDayNightCycleStubs_g_bHeadlightFlaresRequired;
}

// 0x15e9f0 VehicleDayNightCycleStubs::SetHeadlightBeamsRequired
void VehicleDayNightCycleStubs__SetHeadlightBeamsRequired(bool b) {
  _25VehicleDayNightCycleStubs_g_bHeadlightBeamsRequired = b;
  return;
}

// 0x15e9f8 VehicleDayNightCycleStubs::HeadlightBeamsRequired
bool VehicleDayNightCycleStubs__HeadlightBeamsRequired() {
	return _25VehicleDayNightCycleStubs_g_bHeadlightBeamsRequired;
}

// 0x15ea00 VehicleDayNightCycleStubs::SetLampBlursRequired
void VehicleDayNightCycleStubs__SetLampBlursRequired(bool b) {
  _25VehicleDayNightCycleStubs_g_bLampBlursRequired = b;
  return;
}

// 0x15ea08 VehicleDayNightCycleStubs::LampBlursRequired
bool VehicleDayNightCycleStubs__LampBlursRequired() {
	return _25VehicleDayNightCycleStubs_g_bLampBlursRequired;
}

// 0x15ea10 VehicleDayNightCycleStubs::SetDimLightsValue
void VehicleDayNightCycleStubs__SetDimLightsValue(MAreal value) {
  _25VehicleDayNightCycleStubs_g_dimLights = value;
  return;
}

// 0x15ea20 VehicleDayNightCycleStubs::DimLightValue
float VehicleDayNightCycleStubs__DimLightValue() {
	return _25VehicleDayNightCycleStubs_g_dimLights;
}

// 0x15ea30 VehicleDayNightCycleStubs::Reset
void VehicleDayNightCycleStubs__Reset() {
  _25VehicleDayNightCycleStubs_g_bBlobShadowsRequired = true;
  _25VehicleDayNightCycleStubs_g_dimLights = 0.0f;
  _25VehicleDayNightCycleStubs_g_bNightLightsOn = false;
  _25VehicleDayNightCycleStubs_g_bLitInstancesRequired = false;
  _25VehicleDayNightCycleStubs_g_bShadowsRequired = true;
  _25VehicleDayNightCycleStubs_g_bHeadlightBeamsRequired = false;
  _25VehicleDayNightCycleStubs_g_bHeadlightFlaresRequired = false;
  _25VehicleDayNightCycleStubs_g_bLampBlursRequired = false;
  return;
}

// 0x15ea68 Game_GetCameraMatrix
struct MAm4 Game_GetCameraMatrix() {
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  GameCamera *this_;
  
  this_ = GameCamera::GetInstance();
  *__return_storage_ptr__ = this_->GetCameraMatrix();
  return __ret;
}

