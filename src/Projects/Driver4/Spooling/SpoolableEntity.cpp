// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Spooling/SpoolableEntity.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Spooling/SpoolableEntity.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x28be98 SpoolableEntity::Step
void SpoolableEntity::Step(TTNZone zone) {
	// locals in the PS2 build (incl. inlined callees):
	// bool immediate_release;
	if (this->m_busy == false) {
		return;
	}
	SpoolLoader *loader = this->m_spoolloader.m_pPointer;
	if (loader == nullptr) {
		return;
	}
	CAutoPtr_IChunkDataCoordinator_int_ coordinator = loader->SpoolLoader::GetChunkDataCoordinator();
	if (coordinator.m_pPointer == nullptr) {
		return;
	}
	this->m_ttn_zone = zone;
	bool enteringCourtesyZone = false;   // true: continue at the EnteringCourtesyZone code
	switch (this->m_state) {
	default:
		return;
	case SEState_NotNeeded:
		if (this->m_ttn_zone == TTNZone_NotNeeded) {
			return;
		}
		if (this->m_spoolloader.m_pPointer->SpoolLoader::IsEntityLoaded(this->m_entryID) == true) {
			return;
		}
		if (this->m_spoolloader.m_pPointer->SpoolLoader::IsSwapReferenced(this->m_entryID) == true) {
			return;
		}
		this->m_state = SEState_EnteringCourtesyZone;
		enteringCourtesyZone = true;
		break;
	case SEState_EnteringCourtesyZone:
		enteringCourtesyZone = true;
		break;
	case SEState_WithinCourtesyZone:
		if (this->m_ttn_zone == TTNZone_CourtesyNotification) {
			return;
		}
		if (this->m_ttn_zone == TTNZone_NotNeeded) {
			this->SwitchToNotNeededState();
			return;
		}
		if (this->m_ttn_zone != TTNZone_LoadNow) {
			return;
		}
		if (this->m_validEntryID_ToRelease == false) {
			return;
		}
		if (this->m_buffer.m_pPointer->IsInUse()) {
			this->TryGetSwapBufferLock();
			return;
		}
		this->m_state = SEState_BufferReady;
		return;
	case SEState_ReleaseNow:
		this->SetupReleaseNowState();
		this->UnRegisteringStep();
		return;
	case SEState_Unregistering:
		this->UnRegisteringStep();
		return;
	case SEState_BufferReady: {
		CAutoPtr_IChunkBuffer_int_ buffer;
		buffer.m_pPointer = this->m_buffer.m_pPointer;
		if (buffer.m_pPointer == nullptr) {
			return;
		}
		if ((uint32_t)((int)this->m_ttn_zone - 2) < 2u) {
			return;
		}
		this->m_state = SEState_NotNeeded;
		if (this->m_validEntryID_ToRelease == true) {
			this->m_spoolloader.m_pPointer->SpoolLoader::ReleaseSwapBuffer(buffer, this->m_entryID, this->m_entityIDBeingReleased);
			this->m_buffer.m_pPointer = nullptr;
			this->m_entityIDBeingReleased = (SpooledEntryID)0xffff;
			this->m_validEntryID_ToRelease = false;
			return;
		}
		this->m_spoolloader.m_pPointer->SpoolLoader::ReleaseFreshBuffer(buffer, this->m_entryID);
		this->m_buffer.m_pPointer = nullptr;
		return;
	}
	case SEState_Loading:
		if (this->m_buffer.m_pPointer == nullptr) {
			return;
		}
		if (this->m_buffer.m_pPointer->AreYouDoneYet() == true) {
			this->m_state = SEState_FinishedRegistering;
		}
		return;
	}
	if (!enteringCourtesyZone) {
		return;
	}
	// EnteringCourtesyZone
	coordinator = this->m_spoolloader.m_pPointer->SpoolLoader::GetChunkDataCoordinator();
	if (coordinator.m_pPointer == nullptr) {
		return;
	}
	bool bVar4;
	if (this->m_initial_nominate == false) {
		CAutoPtr_IChunkBuffer_int_ swapBuffer = this->m_spoolloader.m_pPointer->SpoolLoader::GetSpoolSwapBuffer(this->m_entryID);
		this->m_buffer.m_pPointer = swapBuffer.m_pPointer;
		if (swapBuffer.m_pPointer != nullptr) {
			SpooledEntryID nominated = this->m_spoolloader.m_pPointer->SpoolLoader::GetSwapBufferNominatedEntryID(this->m_entryID);
			this->m_state = SEState_WithinCourtesyZone;
			this->m_entityIDBeingReleased = nominated;
			this->m_validEntryID_ToRelease = true;
			return;
		}
		CAutoPtr_IChunkBuffer_int_ freshBuffer = this->m_spoolloader.m_pPointer->SpoolLoader::GetFreshBuffer(this->m_entryID, this->m_slot_type);
		this->m_buffer.m_pPointer = freshBuffer.m_pPointer;
		if (freshBuffer.m_pPointer != nullptr) {
			if (freshBuffer.m_pPointer->IsInUse() == true) {
				return;
			}
			this->m_state = SEState_BufferReady;
			return;
		}
	}
	bVar4 = false;
	if (this->m_ttn_zone == TTNZone_LoadNow || this->m_initial_nominate == true) {
		bVar4 = true;
	}
	if (this->m_priority == ESpoolPriority_Required) {
		if (this->m_package_type == SpooledPackageType_CharacterSkins || this->m_package_type == SpooledPackageType_Vehicles) {
			coordinator = this->m_spoolloader.m_pPointer->SpoolLoader::GetChunkDataCoordinator();
			coordinator.m_pPointer->ResetPreferredCycle();
			((SpoolableResourceManager *)_7hamster_g_aSingletons[0x4c])->SpoolableResourceManager::ResetPreferredCycleInternal(this->m_package_type);
		}
	}
	coordinator = this->m_spoolloader.m_pPointer->SpoolLoader::GetChunkDataCoordinator();
	uint16_t beingReleasedEntryID = coordinator.m_pPointer->NominateReleaseEntryID(this->m_entryID, this->m_priority, bVar4);
	this->m_entityIDBeingReleased = (SpooledEntryID)beingReleasedEntryID;
	if (beingReleasedEntryID == 0xffff) {
		if (this->m_priority == ESpoolPriority_Required && this->m_ttn_zone == TTNZone_LoadNow) {
			SpooledEntryID selected = ((SpoolManager *)_7hamster_g_aSingletons[0x4b])->SpoolManager::SelectRequiredSwap(this->m_package_type, this->m_entryID, this->m_timeUntilNeeded);
			this->m_entityIDBeingReleased = selected;
			if (selected != 0xffff) {
				this->m_validEntryID_ToRelease = true;
				this->m_required_swap = true;
			}
		}
	} else {
		this->m_spoolloader.m_pPointer->SpoolLoader::CheckNoOtherSwapInInProgress(this->m_entryID, (SpooledEntryID)beingReleasedEntryID);
		size_t required = ((SpoolableResourceManager *)_7hamster_g_aSingletons[0x4c])->SpoolableResourceManager::IsRequiredEntity(this->m_package_type, this->m_entityIDBeingReleased);
		if (required != 0) {
			coordinator = this->m_spoolloader.m_pPointer->SpoolLoader::GetChunkDataCoordinator();
			coordinator.m_pPointer->CancelNominatedRelease(this->m_entryID, this->m_priority, this->m_entityIDBeingReleased);
			this->m_entityIDBeingReleased = (SpooledEntryID)0xffff;
			return;
		}
		this->m_validEntryID_ToRelease = true;
	}
	if (this->m_validEntryID_ToRelease == false) {
		return;
	}
	CAutoPtr_IChunkBuffer_int_ nominatedBuffer = this->m_spoolloader.m_pPointer->SpoolLoader::GetNominatedSwapBuffer(this->m_entryID, this->m_entityIDBeingReleased, this->m_slot_type);
	this->m_buffer.m_pPointer = nominatedBuffer.m_pPointer;
	if (nominatedBuffer.m_pPointer == nullptr) {
		if (this->m_required_swap == true) {
			((SpoolManager *)_7hamster_g_aSingletons[0x4b])->SpoolManager::CancelSelectedRequiredSwap(this->m_package_type, this->m_entityIDBeingReleased);
		} else {
			coordinator = this->m_spoolloader.m_pPointer->SpoolLoader::GetChunkDataCoordinator();
			coordinator.m_pPointer->CancelNominatedRelease(this->m_entryID, this->m_priority, this->m_entityIDBeingReleased);
		}
		this->m_validEntryID_ToRelease = false;
		this->m_entityIDBeingReleased = (SpooledEntryID)0xffff;
	} else if (nominatedBuffer.m_pPointer->IsInUse() == true) {
		this->m_state = SEState_WithinCourtesyZone;
	}
}

// 0x28c328 SpoolableEntity::ReleaseBuffer
void SpoolableEntity::ReleaseBuffer(bool shutting_down) {
  CAutoPtr_IChunkBuffer_int_ buffer;
  bool bVar1;
  CAutoPtr_IChunkDataCoordinator_int_ CVar2;
  SpoolLoader *pSVar3;
  
  CVar2 = ((SpoolLoader *)((this->m_spoolloader).m_pPointer))->SpoolLoader::GetChunkDataCoordinator();
  if (CVar2.m_pPointer == (IChunkDataCoordinator *)0x0) {
    return;
  }
  buffer.m_pPointer = (this->m_buffer).m_pPointer;
  if (buffer.m_pPointer == (IChunkBuffer *)0x0) goto LAB_0028c4a0;
  switch(this->m_state) {
  case SEState_WithinCourtesyZone:
  case SEState_ReleaseNow:
    pSVar3 = (this->m_spoolloader).m_pPointer;
    if (this->m_validEntryID_ToRelease == true) {
      if (this->m_state == SEState_ReleaseNow) {
        ((SpoolLoader *)(pSVar3))->SpoolLoader::RemoveAnySwapBufferLock(this->m_entryID);
        pSVar3 = (this->m_spoolloader).m_pPointer;
      }
      bVar1 = ((SpoolLoader *)(pSVar3))->SpoolLoader::IsSwapReferenced(this->m_entryID);
      ((SpoolLoader *)((this->m_spoolloader).m_pPointer))->SpoolLoader::ReleaseSwapBuffer(CAutoPtr_IChunkBuffer_int_{(decltype(CAutoPtr_IChunkBuffer_int_::m_pPointer))((this->m_buffer).m_pPointer)}, this->m_entryID, this->m_entityIDBeingReleased);
      if (bVar1) {
        if (this->m_required_swap == false) {
          CVar2 = ((SpoolLoader *)((this->m_spoolloader).m_pPointer))->SpoolLoader::GetChunkDataCoordinator();
          ((CVar2.m_pPointer))->CancelNominatedRelease(this->m_entryID, this->m_priority, this->m_entityIDBeingReleased);
        }
        else {
          ((SpoolManager *)(_7hamster_g_aSingletons[0x4b]))->SpoolManager::CancelSelectedRequiredSwap(this->m_package_type, this->m_entityIDBeingReleased);
        }
      }
    }
    else {
      ((SpoolLoader *)(pSVar3))->SpoolLoader::ReleaseFreshBuffer(buffer, this->m_entryID);
    }
    break;
  case SEState_Unregistering:
    if (!shutting_down) {
      return;
    }
    ((SpoolLoader *)((this->m_spoolloader).m_pPointer))->SpoolLoader::TakeOverBufferRelease(buffer, this->m_entityIDBeingReleased);
    break;
  case SEState_BufferReady:
    pSVar3 = (this->m_spoolloader).m_pPointer;
    if (this->m_validEntryID_ToRelease != true) {
      ((SpoolLoader *)(pSVar3))->SpoolLoader::ReleaseFreshBuffer(buffer, this->m_entryID);
      goto switchD_0028c384_caseD_7;
    }
    ((SpoolLoader *)(pSVar3))->SpoolLoader::ReleaseSwapBuffer(buffer, this->m_entryID, this->m_entityIDBeingReleased);
    break;
  default:
switchD_0028c384_caseD_7:
  }
  (this->m_buffer).m_pPointer = (IChunkBuffer *)0x0;
  this->m_entityIDBeingReleased = -1;
  this->m_validEntryID_ToRelease = false;
LAB_0028c4a0:
  this->m_state = SEState_NotNeeded;
  return;
}

// 0x28c4b8 SpoolableEntity::SwitchToNotNeededState
void SpoolableEntity::SwitchToNotNeededState() {
	// locals in the PS2 build (incl. inlined callees):
	// bool final_swap;
  bool final_swap;
  CAutoPtr_IChunkDataCoordinator_int_ CVar2;
  
  this->m_state = SEState_NotNeeded;
  if (this->m_validEntryID_ToRelease == true) {
    final_swap = ((SpoolLoader *)((this->m_spoolloader).m_pPointer))->SpoolLoader::ReleaseSwapBuffer(CAutoPtr_IChunkBuffer_int_{(decltype(CAutoPtr_IChunkBuffer_int_::m_pPointer))((this->m_buffer).m_pPointer)}, this->m_entryID, this->m_entityIDBeingReleased);
    if (this->m_required_swap == true) {
      ((SpoolManager *)(_7hamster_g_aSingletons[0x4b]))->SpoolManager::CancelSelectedRequiredSwap(this->m_package_type, this->m_entityIDBeingReleased);
    }
    else if (final_swap) {
      CVar2 = ((SpoolLoader *)((this->m_spoolloader).m_pPointer))->SpoolLoader::GetChunkDataCoordinator();
      ((CVar2.m_pPointer))->CancelNominatedRelease(this->m_entryID, this->m_priority, this->m_entityIDBeingReleased);
    }
    this->m_validEntryID_ToRelease = false;
    this->m_entityIDBeingReleased = -1;
  }
  else {
    ((SpoolLoader *)((this->m_spoolloader).m_pPointer))->SpoolLoader::ReleaseFreshBuffer(CAutoPtr_IChunkBuffer_int_{(decltype(CAutoPtr_IChunkBuffer_int_::m_pPointer))((this->m_buffer).m_pPointer)}, this->m_entryID);
  }
  (this->m_buffer).m_pPointer = (IChunkBuffer *)0x0;
  return;
}

// 0x28c580 SpoolableEntity::SetupReleaseNowState
void SpoolableEntity::SetupReleaseNowState() {
  IChunkBuffer *pIVar1;
  CAutoPtr_IChunkDataCoordinator_int_ chunkDataCoordinator;
  
  chunkDataCoordinator = ((SpoolLoader *)((this->m_spoolloader).m_pPointer))->GetChunkDataCoordinator();
  ((chunkDataCoordinator.m_pPointer))->NowUnregisteringData(this->m_entryID, this->m_priority, this->m_entityIDBeingReleased);
  if (this->m_required_swap == true) {
    ((SpoolManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolManager]))->SetRequiredNonResident(this->m_package_type, this->m_entityIDBeingReleased);
    pIVar1 = (this->m_buffer).m_pPointer;
  }
  else {
    pIVar1 = (this->m_buffer).m_pPointer;
  }
  (pIVar1)->UnregisterData();
  this->m_state = SEState_Unregistering;
  return;
}

// 0x28c610 SpoolableEntity::SpoolableEntity
SpoolableEntity::SpoolableEntity() {
  this->m_timeUntilNeeded = 1e+30f;
  this->m_id = 0xffff;
  this->m_entityIDBeingReleased = -1;
  this->m_priority = ESpoolPriority_Required;
  this->m_city_entity_type = CityEntityType_Uninitialised;
  this->m_slot_type = 0xff;
  (this->m_position).m_Vector.v[1] = 0.0f;
  (this->m_position).m_Vector.v[0] = 0.0f;
  (this->m_spoolloader).m_pPointer = nullptr;
  (this->m_buffer).m_pPointer = nullptr;
  this->m_ttl = 0.0f;
  this->m_courtesy_zone = 0.0f;
  this->m_bufferSizeRequired = 0xffff;
  this->m_dataSize = 0xffff;
  this->m_entryID = -1;
  this->m_state = SEState_Uninitialised;
  this->m_ttn_zone = TTNZone_Uninitialsed;
  this->m_package_type = SpooledPackageType_Uninitialised;
  this->m_bPermanentRegion = '\0';
  this->m_status = '\0';
  this->m_initial_nominate = false;
  this->m_in_city_schedule = false;
  this->m_required_swap = false;
  this->m_validEntryID_ToRelease = false;
  this->m_busy = false;
  this->m_required_at_position = false;
}

// 0x28c6a0 SpoolableEntity::ResetTTN
void SpoolableEntity::ResetTTN() {
  this->m_in_city_schedule = false;
  this->m_timeUntilNeeded = 1e+30f;
  return;
}

// 0x28c6b8 SpoolableEntity::ReduceTTNto
void SpoolableEntity::ReduceTTNto(float candidate) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal x;
	// MAreal y;
  float timeUntilNeeded;
  
  timeUntilNeeded = this->m_timeUntilNeeded;
  this->m_timeUntilNeeded =
       BITCAST(float,BITCAST(int,candidate) * (uint)(candidate < timeUntilNeeded) | BITCAST(int,timeUntilNeeded) * (uint)(candidate >= timeUntilNeeded));
  return;
}

// 0x28c6c8 SpoolableEntity::SetTTN
void SpoolableEntity::SetTTN(float ttn) {
  this->m_timeUntilNeeded = ttn;
  return;
}

// 0x28c6d0 SpoolableEntity::DoneYet
bool SpoolableEntity::DoneYet() {
  return this->m_state == SEState_FinishedRegistering;
}

// 0x28c6e0 SpoolableEntity::TTN
float SpoolableEntity::TTN() {
  return this->m_timeUntilNeeded;
}

// 0x28c6f0 SpoolableEntity::GetChunkID
int SpoolableEntity::GetChunkID() {
  return (int)(short)this->m_id;
}

// 0x28c6f8 SpoolableEntity::SetChunkID
void SpoolableEntity::SetChunkID(int id) {
  this->m_id = (int16)id;
  return;
}

// 0x28c700 SpoolableEntity::SetPosition
void SpoolableEntity::SetPosition(struct MAv2 *position) {
  if (position == nullptr) {
    this->m_required_at_position = false;
    return;
  }
  this->m_required_at_position = true;
  *(uint64_t *)(this->m_position).m_Vector.v = *(uint64_t *)(position->m_Vector).v;
  return;
}

// 0x28c720 SpoolableEntity::GetPosition
struct MAv2 *SpoolableEntity::GetPosition() {
  SpoolableEntity *pSVar1;
  
  pSVar1 = nullptr;
  if (this->m_required_at_position != false) {
    pSVar1 = this;
  }
  return &pSVar1->m_position;
}

// 0x28c730 SpoolableEntity::GetStatus
ESrStatus SpoolableEntity::GetStatus() {
  return (ESrStatus)this->m_status;
}

// 0x28c738 SpoolableEntity::SetStatus
void SpoolableEntity::SetStatus(ESrStatus status) {
  this->m_status = (int8)status;
  return;
}

// 0x28c748 SpoolableEntity::TTL
float SpoolableEntity::TTL() {
  if ((this->m_spoolloader).m_pPointer == nullptr) {
    return (float)((int)(short)this->m_dataSize << 0xb) * 4.7619048e-07f + 0.5f;
  }
  return this->m_ttl;
}

// 0x28c790 SpoolableEntity::SetBufferSizeRequired
void SpoolableEntity::SetBufferSizeRequired(int bufferSize) {
	// locals in the PS2 build (incl. inlined callees):
	// int size;
  int16 iVar1;
  int size;
  
  size = bufferSize + 0xffe;
  if (-1 < bufferSize + 0x7ff) {
    size = bufferSize + 0x7ff;
  }
  iVar1 = (int16)(size >> 0xb);
  this->m_dataSize = iVar1;
  this->m_bufferSizeRequired = iVar1;
  return;
}

// 0x28c7b8 SpoolableEntity::IsAnInteriorInt
bool SpoolableEntity::IsAnInteriorInt() {
  return this->m_bPermanentRegion == '\x02';
}

// 0x28c7c8 SpoolableEntity::SetPermenantRegion
void SpoolableEntity::SetPermenantRegion(int8 value) {
  this->m_bPermanentRegion = value;
  return;
}

// 0x28c7d0 SpoolableEntity::SetSpooLoader
void SpoolableEntity::SetSpooLoader(struct CAutoPtr_SpoolLoader_int_ loader) {
  (this->m_spoolloader).m_pPointer = loader.m_pPointer;
  return;
}

// 0x28c7d8 SpoolableEntity::GetSpoolLoader
struct CAutoPtr_SpoolLoader_int_ SpoolableEntity::GetSpoolLoader() {
  return CAutoPtr_SpoolLoader_int_{(decltype(CAutoPtr_SpoolLoader_int_::m_pPointer))((this->m_spoolloader).m_pPointer)};
}

// 0x28c7e8 SpoolableEntity::SetBusy
void SpoolableEntity::SetBusy(bool busy) {
  this->m_busy = busy;
  return;
}

// 0x28c7f0 SpoolableEntity::GetBusyStatus
bool SpoolableEntity::GetBusyStatus() {
  return this->m_busy;
}

// 0x28c7f8 SpoolableEntity::SetPriority
void SpoolableEntity::SetPriority(ESpoolPriority priority) {
  this->m_priority = priority;
  return;
}

// 0x28c800 SpoolableEntity::GetPriority
ESpoolPriority SpoolableEntity::GetPriority() {
  return this->m_priority;
}

// 0x28c808 SpoolableEntity::Reset
void SpoolableEntity::Reset() {
  this->m_state = SEState_NotNeeded;
  this->m_entryID = -1;
  this->m_package_type = SpooledPackageType_Uninitialised;
  this->m_timeUntilNeeded = 1e+30f;
  (this->m_spoolloader).m_pPointer = nullptr;
  this->m_busy = false;
  this->m_priority = ESpoolPriority_Required;
  this->m_required_at_position = false;
  this->m_ttl = 0.0f;
  this->m_courtesy_zone = 0.0f;
  this->m_required_swap = false;
  this->m_ttn_zone = TTNZone_Uninitialsed;
  return;
}

// 0x28c858 SpoolableEntity::Release
void SpoolableEntity::Release(bool shutting_down) {
  if ((this->m_buffer).m_pPointer != nullptr) {
    this->ReleaseBuffer(shutting_down);
  }
  this->m_state = SEState_NotNeeded;
  this->m_entryID = -1;
  this->m_package_type = SpooledPackageType_Uninitialised;
  this->m_timeUntilNeeded = 1e+30f;
  (this->m_spoolloader).m_pPointer = nullptr;
  this->m_busy = false;
  this->m_priority = ESpoolPriority_Required;
  this->m_required_at_position = false;
  this->m_ttl = 0.0f;
  this->m_courtesy_zone = 0.0f;
  this->m_required_swap = false;
  this->m_ttn_zone = TTNZone_Uninitialsed;
  return;
}

// 0x28c8d8 SpoolableEntity::GetEntryID
SpooledEntryID SpoolableEntity::GetEntryID() {
  return this->m_entryID;
}

// 0x28c8e0 SpoolableEntity::SetEntryID
void SpoolableEntity::SetEntryID(SpooledEntryID entryID) {
  this->m_entryID = entryID;
  this->m_state = SEState_NotNeeded;
  return;
}

// 0x28c8f0 SpoolableEntity::IsCitySpool
bool SpoolableEntity::IsCitySpool() {
  return (this->m_spoolloader).m_pPointer == nullptr;
}

// 0x28c900 SpoolableEntity::SetCityEntityType
void SpoolableEntity::SetCityEntityType(CityEntityType entity) {
  this->m_city_entity_type = entity;
  return;
}

// 0x28c908 SpoolableEntity::GetCityEntityType
CityEntityType SpoolableEntity::GetCityEntityType() {
  return this->m_city_entity_type;
}

// 0x28c910 SpoolableEntity::SetTTL
void SpoolableEntity::SetTTL(float ttl) {
  this->m_ttl = ttl;
  return;
}

// 0x28c918 SpoolableEntity::SetInitialNominate
void SpoolableEntity::SetInitialNominate(bool initial_nominate) {
  this->m_initial_nominate = initial_nominate;
  return;
}

// 0x28c920 SpoolableEntity::GetInitialNominate
bool SpoolableEntity::GetInitialNominate() {
  return this->m_initial_nominate;
}

// 0x28c928 SpoolableEntity::SetCourtesyZone
void SpoolableEntity::SetCourtesyZone(float courtesy_zone) {
  this->m_courtesy_zone = courtesy_zone;
  return;
}

// 0x28c930 SpoolableEntity::GetCourtesyZone
float SpoolableEntity::GetCourtesyZone() {
  return this->m_courtesy_zone;
}

// 0x28c938 SpoolableEntity::SetResident
void SpoolableEntity::SetResident() {
  this->m_state = SEState_Resident;
  return;
}

// 0x28c948 SpoolableEntity::SetNonResident
void SpoolableEntity::SetNonResident() {
  this->m_state = SEState_NotNeeded;
  return;
}

// 0x28c958 SpoolableEntity::MakeResident
void SpoolableEntity::MakeResident() {
  if ((this->m_buffer).m_pPointer != nullptr) {
    this->ReleaseBuffer(false);
  }
  this->m_state = SEState_Resident;
  return;
}

// 0x28c998 SpoolableEntity::IsResident
bool SpoolableEntity::IsResident() {
  return this->m_state == SEState_Resident;
}

// 0x28c9a8 SpoolableEntity::SetCityScheduled
void SpoolableEntity::SetCityScheduled() {
  this->m_in_city_schedule = true;
  return;
}

// 0x28c9b8 SpoolableEntity::IsCityScheduled
bool SpoolableEntity::IsCityScheduled() {
  return this->m_in_city_schedule;
}

// 0x28c9c0 SpoolableEntity::SetSlotType
void SpoolableEntity::SetSlotType(uint8_t slot_type) {
  this->m_slot_type = slot_type;
  return;
}

// 0x28c9c8 SpoolableEntity::GetEntryIDBeingSpooledOut
SpooledEntryID *SpoolableEntity::GetEntryIDBeingSpooledOut() {
  if (this->m_validEntryID_ToRelease == false) {
    return nullptr;
  }
  return &this->m_entityIDBeingReleased;
}

// 0x28c9e8 SpoolableEntity::SetSpooledPackageType
void SpoolableEntity::SetSpooledPackageType(SpooledPackageType type) {
  this->m_package_type = type;
  return;
}

// 0x28c9f0 SpoolableEntity::GetSpooledPackageType
SpooledPackageType SpoolableEntity::GetSpooledPackageType() {
  return this->m_package_type;
}

// 0x28c9f8 SpoolableEntity::IsUnregisteringBuffer
bool SpoolableEntity::IsUnregisteringBuffer() {
  return this->m_state == SEState_Unregistering;
}

// 0x28ca08 SpoolableEntity::AquiredBuffer
bool SpoolableEntity::AquiredBuffer() {
  return (this->m_buffer).m_pPointer != nullptr;
}

// 0x28ca18 SpoolableEntity::ReadyToLoad
bool SpoolableEntity::ReadyToLoad() {
  return this->m_state == SEState_BufferReady;
}

// 0x28ca28 SpoolableEntity::IsLoading
bool SpoolableEntity::IsLoading() {
  return this->m_state == SEState_Loading;
}

// 0x28ca38 SpoolableEntity::IsFinishedLoading
bool SpoolableEntity::IsFinishedLoading() {
  return this->m_state == SEState_FinishedRegistering;
}

// 0x28ca48 SpoolableEntity::StartLoading
void SpoolableEntity::StartLoading() {
  IChunkBuffer *pIVar1;
  
  pIVar1 = (this->m_buffer).m_pPointer;
  (pIVar1)->IsInUse();
  ((SpoolLoader *)((this->m_spoolloader).m_pPointer))->SpoolLoader::StartLoading(this->m_entryID, CAutoPtr_IChunkBuffer_int_{(decltype(CAutoPtr_IChunkBuffer_int_::m_pPointer))((this->m_buffer).m_pPointer)}, this->m_priority, this->m_timeUntilNeeded);
  this->m_state = SEState_Loading;
  return;
}

// 0x28caa0 SpoolableEntity::FinishLoading
void SpoolableEntity::FinishLoading() {
  SpoolLoader *this_00;
  
  this_00 = (this->m_spoolloader).m_pPointer;
  if (this->m_validEntryID_ToRelease != false) {
    ((SpoolLoader *)(this_00))->SpoolLoader::UpdateAllocatedSpoolBuffer(CAutoPtr_IChunkBuffer_int_{(decltype(CAutoPtr_IChunkBuffer_int_::m_pPointer))((this->m_buffer).m_pPointer)}, this->m_entryID);
    this_00 = (this->m_spoolloader).m_pPointer;
  }
  ((SpoolLoader *)(this_00))->SpoolLoader::RegistrationCompleted(CAutoPtr_IChunkBuffer_int_{(decltype(CAutoPtr_IChunkBuffer_int_::m_pPointer))((this->m_buffer).m_pPointer)}, this->m_entryID);
  if ((this->m_buffer).m_pPointer != (IChunkBuffer *)0x0) {
    (this->m_buffer).m_pPointer = (IChunkBuffer *)0x0;
  }
  this->m_initial_nominate = false;
  this->m_entityIDBeingReleased = -1;
  this->m_validEntryID_ToRelease = false;
  return;
}

// 0x28cb08 SpoolableEntity::TryGetSwapBufferLock
void SpoolableEntity::TryGetSwapBufferLock() {
	if (this->m_spoolloader.m_pPointer->SpoolLoader::GetSwapBufferLock(this->m_entryID) == true) {
		SpooledEntryID nominated = this->m_spoolloader.m_pPointer->SpoolLoader::GetSwapBufferNominatedEntryID(this->m_entryID);
		this->m_entityIDBeingReleased = nominated;
		if ((uint16_t)nominated != 0xffff) {
			this->m_state = SEState_ReleaseNow;
		}
	}
}

// 0x28cb68 SpoolableEntity::UnRegisteringStep
void SpoolableEntity::UnRegisteringStep() {
  IChunkBuffer *pIVar1;
  bool areYouDoneYet;
  
  pIVar1 = (this->m_buffer).m_pPointer;
  areYouDoneYet = (pIVar1)->AreYouDoneYet();
  if (areYouDoneYet) {
    ((SpoolLoader *)((this->m_spoolloader).m_pPointer))->RemoveAnySwapBufferLock(this->m_entryID);
    this->m_state = SEState_BufferReady;
  }
  return;
}

