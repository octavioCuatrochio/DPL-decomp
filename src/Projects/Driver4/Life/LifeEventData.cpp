// STATUS: PORTED untested: 0x185648(ctor) 0x185960(RegisterData) 0x185b98(Initialise) 0x185e00(Step): PS2 crashes on every random input | asm-reviewed line by line 2026-12-12
// bucket: auto   PS2 file: Projects/Driver4/Life/LifeEventData.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/LifeEventData.cpp
#include "dpl.h"

// 0x185648 CLifeEventData::CLifeEventData
CLifeEventData::CLifeEventData(int unused0) {
	// The virtual base CChunkDataReceiver is set up when __in_chrg ($5) != 0; unused0 ($6) is never read. Built
	// most-derived only (PC callers and the PS2 ones): always in charge. Vtable stores have no PC equivalent.
	// m_debug's CLifeDebug() runs before this body, as on the PS2.
	this->m_nChunkID = 0x5f5f4d45;
	this->m_bDataLoaded = false;
	this->m_bInitialised = false;
	this->m_dataObjects.m_fingerprint.m_eventID = -1;
	this->m_eLifeEventID = EMS_MID_None;
	this->m_pActiveNodes.m_pPointer = (CActiveNodeCollectionManager *)hamster__CreateObject(ESingletonType_ActiveLifeNodeCollectionManager);
	hamster__GetFactoryName((EFactoryType)ESingletonType_ActiveLifeNodeCollectionManager);
	this->m_dataObjects.m_actors.m_pPointer = (CLifeActorFactory *)hamster__CreateObject(EFactoryType_LifeActorFactory);
	hamster__GetFactoryName(EFactoryType_LifeActorFactory);
	this->m_dataObjects.m_actorsStream.m_pPointer = (CLifePropertyStream *)hamster__CreateObject(EFactoryType_LifeActorPropertyStream);
	hamster__GetFactoryName(EFactoryType_LifeActorPropertyStream);
	this->m_dataObjects.m_nodes.m_pPointer = (CLifeNodeFactory *)hamster__CreateObject(EFactoryType_LifeNodeFactory);
	hamster__GetFactoryName(EFactoryType_LifeNodeFactory);
	this->m_dataObjects.m_nodesStream.m_pPointer = (CLifePropertyStream *)hamster__CreateObject(EFactoryType_LifeNodePropertyStream);
	hamster__GetFactoryName(EFactoryType_LifeNodePropertyStream);
	this->m_dataObjects.m_networkData.m_pPointer = (CNetworkDataCollection *)hamster__CreateObject(EFactoryType_NetworkDataCollection);
	hamster__GetFactoryName(EFactoryType_NetworkDataCollection);
	this->m_dataObjects.m_strings.m_pPointer = (CStringCollection *)hamster__CreateObject(EFactoryType_LifeStringCollection);
	hamster__GetFactoryName(EFactoryType_LifeStringCollection);
	this->m_dataObjects.m_spooledSounds.m_pPointer = (CLifeSpooledSoundBankTable *)hamster__CreateObject(EFactoryType_LifeSpooledSoundBankTable);
	hamster__GetFactoryName(EFactoryType_LifeSpooledSoundBankTable);
	this->m_dataObjects.m_permanentSounds.m_pPointer = (CLifePermanentSoundBankTable *)hamster__CreateObject(EFactoryType_LifePermanentSoundBankTable);
	hamster__GetFactoryName(EFactoryType_LifePermanentSoundBankTable);
	this->m_dataObjects.m_wires.m_pPointer = (CWireCollectionManager *)hamster__CreateObject(EFactoryType_LifeWireCollectionManager);
	hamster__GetFactoryName(EFactoryType_LifeWireCollectionManager);
	this->m_dataObjects.m_scriptCounters.m_pPointer = (CScriptCounterCollection *)hamster__CreateObject(EFactoryType_ScriptCounterCollection);
	hamster__GetFactoryName(EFactoryType_ScriptCounterCollection);
	this->m_dataObjects.m_actorSets.m_pPointer = (CActorSets *)hamster__CreateObject(EFactoryType_ActorSets);
	hamster__GetFactoryName(EFactoryType_ActorSets);
	this->m_piMissionLogic.m_pPointer = (CLifeLogic *)hamster__CreateObject(EFactoryType_LifeLogic);
	hamster__GetFactoryName(EFactoryType_LifeLogic);
}

// 0x185800 CLifeEventData::~CLifeEventData
CLifeEventData::~CLifeEventData() {
	// vtable stores have no PC equivalent; ~CLifeDebug of m_debug runs after this body, as on the PS2.
	void_hamster__SHamsterDelete d;
	d(this->m_pActiveNodes.m_pPointer);
	d(this->m_piMissionLogic.m_pPointer);
	d(this->m_dataObjects.m_actorSets.m_pPointer);
	d(this->m_dataObjects.m_nodesStream.m_pPointer);
	d(this->m_dataObjects.m_actorsStream.m_pPointer);
	d(this->m_dataObjects.m_wires.m_pPointer);
	d(this->m_dataObjects.m_nodes.m_pPointer);
	d(this->m_dataObjects.m_actors.m_pPointer);
	d(this->m_dataObjects.m_spooledSounds.m_pPointer);
	if (this->m_dataObjects.m_permanentSounds.m_pPointer != nullptr) {
		d(this->m_dataObjects.m_permanentSounds.m_pPointer);
		this->m_dataObjects.m_permanentSounds.m_pPointer = nullptr;
	}
	d(this->m_dataObjects.m_strings.m_pPointer);
	d(this->m_dataObjects.m_scriptCounters.m_pPointer);
	if (this->m_dataObjects.m_networkData.m_pPointer != nullptr) {
		d(this->m_dataObjects.m_networkData.m_pPointer);
		this->m_dataObjects.m_networkData.m_pPointer = nullptr;
	}
}

// 0x185960 CLifeEventData::RegisterData
void CLifeEventData::RegisterData(struct CFileChunker *pFileChunker, uint32 nChunk) {
	struct FMainLifeChunkDistributor distributor = this->m_distributor;
	this->m_dataObjects.m_numAnimationBanks = 0;
	this->m_dataObjects.m_animationBank = 0;
	struct CChunk chunk;
	chunk.m_pFileChunker = pFileChunker;
	chunk.m_nChunkIndex = (int)nChunk;
	FMainLifeChunkDistributor_DistributeLifeChunks_FMainLifeChunkDistributor_(chunk, distributor, &this->m_dataObjects);
	int numAnimationBanks = this->m_dataObjects.m_numAnimationBanks;
	this->m_distributor = distributor;
	struct SpoolableResourceManager *srm = (struct SpoolableResourceManager *)_7hamster_g_aSingletons[0x4c];
	if (numAnimationBanks != 0) {
		struct MAv2 position;
		position.m_Vector.v[0] = 0.0f;
		position.m_Vector.v[1] = 0.0f;
		srm->GetEntityPosition(SpooledPackageType_Missions, this->m_dataObjects.m_fingerprint.m_eventID, position);
		srm->RequestEntity(SpooledPackageType_CharacterAnimations, this->m_dataObjects.m_animationBank, &position, ESpoolPriority_Required);
	}
	this->m_dataObjects.m_spooledSounds.m_pPointer->RequestData(this->m_dataObjects.m_fingerprint.m_eventID);
	this->m_dataObjects.m_lifeEventData.m_pPointer = this;
	this->m_dataObjects.m_actorsStream.m_pPointer->Initialise((int)this->m_dataObjects.m_fingerprint.m_eventID, this->m_dataObjects.m_strings.m_pPointer, this->m_dataObjects.m_wires.m_pPointer, this->m_dataObjects.m_scriptCounters.m_pPointer, this->m_dataObjects.m_actors.m_pPointer, this->m_dataObjects.m_actorSets);
	this->m_dataObjects.m_nodesStream.m_pPointer->Initialise((int)this->m_dataObjects.m_fingerprint.m_eventID, this->m_dataObjects.m_strings.m_pPointer, this->m_dataObjects.m_wires.m_pPointer, this->m_dataObjects.m_scriptCounters.m_pPointer, this->m_dataObjects.m_actors.m_pPointer, this->m_dataObjects.m_actorSets);
	this->m_dataObjects.m_actorsStream.m_pPointer->Reset();
	this->m_dataObjects.m_nodesStream.m_pPointer->Reset();
	this->m_bDataLoaded = true;
	this->m_eLifeEventID = (EMS_MissionID)this->m_dataObjects.m_fingerprint.m_eventID;
	struct CLifeEventDataManager *manager = (struct CLifeEventDataManager *)_7hamster_g_aSingletons[0xa9];
	if (manager->Initialised()) {
		this->Initialise();
	}
}

// 0x185aa0 CLifeEventData::UnRegisterData
void CLifeEventData::UnRegisterData() {
	this->EndLifeEvent(false);
	this->m_dataObjects.m_strings.m_pPointer->Release();
	this->m_dataObjects.m_actors.m_pPointer->Release();
	this->m_dataObjects.m_nodes.m_pPointer->Release();
	this->m_dataObjects.m_actorSets.m_pPointer->Release();
	this->m_dataObjects.m_scriptCounters.m_pPointer->Release();
	this->m_dataObjects.m_networkData.m_pPointer->Reset();
	this->m_dataObjects.m_wires.m_pPointer->Release();
	this->m_dataObjects.m_spooledSounds.m_pPointer->Release();
	this->m_bDataLoaded = false;
	this->m_bInitialised = false;
	this->m_eLifeEventID = EMS_MID_None;
	this->m_dataObjects.m_fingerprint.m_eventID = -1;
	ls_s_n_free = (uint)hamster__GetCageFreeSlotCount(ECageType_MissionNodes_Small);
	ls_m_n_free = (uint)hamster__GetCageFreeSlotCount(ECageType_MissionNodes_Medium);
	ls_s_ac_free = (uint)hamster__GetCageFreeSlotCount(ECageType_LifeSystemActors_Small);
	ls_m_ac_free = (uint)hamster__GetCageFreeSlotCount(ECageType_LifeSystemActors_Medium);
	ls_c_i_free = (uint)hamster__GetCageFreeSlotCount(ECageType_LifeSystem_CharacterInstances);
	ls_v_i_free = (uint)hamster__GetCageFreeSlotCount(ECageType_LifeSystem_VehicleInstances);
	ls_s_i_free = (uint)hamster__GetCageFreeSlotCount(ECageType_LifeSystem_SmallInstances);
	this->m_debug.Release();
}

// 0x185b98 CLifeEventData::Initialise
void CLifeEventData::Initialise() {
	this->m_dataObjects.m_wires.m_pPointer->SetLifeEventData(this->m_dataObjects.m_nodes.m_pPointer);
	this->m_dataObjects.m_actorSets.m_pPointer->SetActorFactory(this->m_dataObjects.m_actors);
	this->m_dataObjects.m_actors.m_pPointer->CreateActors();
	this->m_dataObjects.m_nodes.m_pPointer->CreateNodes();
	ls_s_n_free = (uint)hamster__GetCageFreeSlotCount(ECageType_MissionNodes_Small);
	ls_m_n_free = (uint)hamster__GetCageFreeSlotCount(ECageType_MissionNodes_Medium);
	ls_s_ac_free = (uint)hamster__GetCageFreeSlotCount(ECageType_LifeSystemActors_Small);
	ls_m_ac_free = (uint)hamster__GetCageFreeSlotCount(ECageType_LifeSystemActors_Medium);
	ls_c_i_free = (uint)hamster__GetCageFreeSlotCount(ECageType_LifeSystem_CharacterInstances);
	ls_v_i_free = (uint)hamster__GetCageFreeSlotCount(ECageType_LifeSystem_VehicleInstances);
	ls_s_i_free = (uint)hamster__GetCageFreeSlotCount(ECageType_LifeSystem_SmallInstances);
	this->m_dataObjects.m_actors.m_pPointer->InitialiseActors(this->m_dataObjects.m_actorsStream.m_pPointer, &this->m_dataObjects);
	struct CAutoPtr_CLifeEventData_int_ owner;
	owner.m_pPointer = this;
	this->m_dataObjects.m_nodes.m_pPointer->InitialiseNodes(this->m_dataObjects.m_nodesStream.m_pPointer, owner);
	this->m_piMissionLogic.m_pPointer->Initialise(this->m_eLifeEventID);
	this->m_debug.Initialise(this->m_eLifeEventID, this->m_dataObjects.m_fingerprint);
	this->m_dataObjects.m_scriptCounters.m_pPointer->Reset();
	this->m_dataObjects.m_nodes.m_pPointer->EnableNode(0);
	short eventID = this->m_dataObjects.m_fingerprint.m_eventID;
	this->m_bInitialised = true;
	if (eventID == 5) {
		CLifeProgression &progression = GetLifeProgression();
		progression.SetLifeEventStatus(0xf, 1, true);
	}
}

// 0x185cd0 CLifeEventData::EndLifeEvent
void CLifeEventData::EndLifeEvent(bool restarting) {
	if (this->m_bInitialised != false) {
		getLifeInstanceManager().RemoveAllWaiting((int)this->m_eLifeEventID);
		this->m_piMissionLogic.m_pPointer->DisableActiveNodes(this->m_pActiveNodes);
		this->m_dataObjects.m_nodes.m_pPointer->DeleteNodes();
		this->m_dataObjects.m_actors.m_pPointer->DeleteActors();
		this->m_bInitialised = false;
		if (!restarting && this->m_dataObjects.m_numAnimationBanks != 0) {
			struct SpoolableResourceManager *srm = (struct SpoolableResourceManager *)_7hamster_g_aSingletons[0x4c];
			struct MAv2 position;
			position.m_Vector.v[0] = 0.0f;
			position.m_Vector.v[1] = 0.0f;
			srm->GetEntityPosition(SpooledPackageType_CharacterAnimations, this->m_dataObjects.m_animationBank, position);
			srm->ReleaseEntity(SpooledPackageType_CharacterAnimations, this->m_dataObjects.m_animationBank, &position, ESpoolPriority_Required);
			this->m_dataObjects.m_numAnimationBanks = 0;
		}
	}
}

// 0x185db8 CLifeEventData::End
void CLifeEventData::End(kMissionResult result, struct LocalisedString &message, float fDelay) {
	this->m_piMissionLogic.m_pPointer->End(result, message, fDelay);
}

// 0x185de0 CLifeEventData::HasFailed
bool CLifeEventData::HasFailed() {
	return this->m_piMissionLogic.m_pPointer->HasFailed();
}

// 0x185e00 CLifeEventData::Step
void CLifeEventData::Step() {
	this->m_piMissionLogic.m_pPointer->Update(this->m_pActiveNodes);
}

// 0x185e20 CLifeEventData::Draw
void CLifeEventData::Draw(struct CAutoPtr_IViewport_Draw_int_ pViewport) {
	this->m_piMissionLogic.m_pPointer->Draw(pViewport);
}

// 0x185e40 CLifeEventData::Initialised
bool CLifeEventData::Initialised() {
	return this->m_bInitialised;
}

// 0x185e48 CLifeEventData::DataLoaded
bool CLifeEventData::DataLoaded() {
	return this->m_bDataLoaded;
}

// 0x185e50 CLifeEventData::GetActiveNodeManager
struct CAutoPtr_CActiveNodeCollectionManager_int_ CLifeEventData::GetActiveNodeManager() {
	return this->m_pActiveNodes;
}

// 0x185e58 CLifeEventData::GetLifeEventID
EMS_MissionID CLifeEventData::GetLifeEventID() {
	return (EMS_MissionID)this->m_dataObjects.m_fingerprint.m_eventID;
}

// 0x185e60 CLifeEventData::IsAudioLoaded
bool CLifeEventData::IsAudioLoaded() {
	struct CLifeSpooledSoundBankTable *spooled = this->m_dataObjects.m_spooledSounds.m_pPointer;
	if (spooled != (struct CLifeSpooledSoundBankTable *)0) {
		return spooled->AreYouDoneYet();
	}
	return true;
}
