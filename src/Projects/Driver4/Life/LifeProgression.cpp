// STATUS: PORTED untested: 0x1899a8(PS2 crashes on all inputs) 0x18a400(PS2 crashes) 0x18aab0(PS2 crashes) 0x18ab68(PS2 crashes) 0x18ac48(PS2 crashes) 0x18acb8(PS2 crashes) fails: 0x189628(CreateObject result compared as raw bytes) 0x18b160(m_lifeEvents=null: PS2 sdl/sdr stores to low memory not trapped, port segfaults) 0x18b500(PS2 calls std::find 0x3a0738, not declared in dpl.h; done inline) | untested functions asm-reviewed line by line 2026-12-12 (0x18a400 too)
// bucket: manual   PS2 file: Projects/Driver4/Life/LifeProgression.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/LifeProgression.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <cstdio>
#include <cstring>

// ---- helpers (inlined code on the PS2) ----

static inline SpooledEntryID LP_EntryID(CLifeEventList *p) {
	return (SpooledEntryID)(uint16_t)p->m_data->eLifeEvent;
}

static inline bool LP_Floating(CLifeEventList *p) {
	return ((p->display >> 1) & 1) != 0;
}

static inline CLifeEventList *LP_NodeEvent(fixed_list_node_pointers *node) {
	return static_cast<fixed_node_SLifeEventWait_fuz__fixed_list_node_pointers_ *>(node)->value.m_ID.m_pPointer;
}

// Fill a freshly created CLifeEventList (inlined in AddLifeEventData, written 3 times on the PS2).
static inline void LP_FillEvent(CLifeEventList *obj, MAv4ref &rPosition, int eventType, int displayOption,
                                SLifeEventData__130_10086 *pData, int iconType, char *filename,
                                LocalisedString *eventName, char *fmvName) {
	memcpy(&obj->v4Position.m_Vector, &rPosition.m_Vector, 16);
	obj->eventType = (uint)eventType;
	obj->display = displayOption;
	obj->m_data = pData;
	obj->m_iconType = iconType;
	obj->filename = filename;
	obj->m_eventName = eventName;
	obj->m_fmvName = fmvName;
	obj->m_bPreviewViewed = false;
	obj->m_bRequestedSpooling = false;
	obj->m_childPtr.m_pPointer = nullptr;
	obj->m_siblingPtr.m_pPointer = nullptr;
}

// Attach obj as the last child of parent (inlined).
static inline void LP_AppendChild(CLifeEventList *parent, CLifeEventList *obj) {
	CLifeEventList *child = parent->m_childPtr.m_pPointer;
	if (child == nullptr) {
		parent->m_childPtr.m_pPointer = obj;
		return;
	}
	while (child->m_siblingPtr.m_pPointer != nullptr) {
		child = child->m_siblingPtr.m_pPointer;
	}
	child->m_siblingPtr.m_pPointer = obj;
}

// 0x188ef0 life_progression::RequestLifeEvent
void life_progression__RequestLifeEvent(struct MAv4 position, SpooledEntryID ID, bool floating) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 pos;
	// struct MAv2 result;
  SpoolableResourceManager *srm;
  MAv2 pos;

  srm = (SpoolableResourceManager *)_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager];
  pos.m_Vector.v[1] = AP_F4(position.m_Vector)[2];
  pos.m_Vector.v[0] = AP_F4(position.m_Vector)[0];
  if (!floating) {
    srm->RequestEntity(SpooledPackageType_Missions, ID, &pos, ESpoolPriority_Required);
    if (srm->IsPackageReadyForRequests(SpooledPackageType_Localisation) &&
        srm->IsEntityPresent(SpooledPackageType_Localisation, ID)) {
      srm->RequestEntity(SpooledPackageType_Localisation, ID, &pos, ESpoolPriority_Required);
    }
  }
}

// 0x188f98 life_progression::UnrequestLifeEvent
void life_progression__UnrequestLifeEvent(struct MAv4 position, SpooledEntryID ID, bool floating) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 pos;
	// struct MAv2 result;
  SpoolableResourceManager *srm;
  MAv2 pos;

  srm = (SpoolableResourceManager *)_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager];
  pos.m_Vector.v[1] = AP_F4(position.m_Vector)[2];
  pos.m_Vector.v[0] = AP_F4(position.m_Vector)[0];
  if (!floating) {
    srm->ReleaseEntity(SpooledPackageType_Missions, ID, &pos, ESpoolPriority_Required);
    if (srm->IsPackageReadyForRequests(SpooledPackageType_Localisation) &&
        srm->IsEntityPresent(SpooledPackageType_Localisation, ID)) {
      srm->ReleaseEntity(SpooledPackageType_Localisation, ID, &pos, ESpoolPriority_Required);
    }
  }
}

// 0x189040 CLifeEventList::DisplayMarkedEvents
void CLifeEventList::DisplayMarkedEvents() {
	// locals in the PS2 build (incl. inlined callees):
	// int status;
	// struct CLifeEventList *pToCopy;
	// struct CLifeEventList *from;
	// struct CLifeEventList *p;
	// struct SMapItem item;
	// int eventType;
  bool show;

  if (this->m_childPtr.m_pPointer != nullptr) {
    this->m_childPtr.m_pPointer->DisplayMarkedEvents();
  }
  show = false;
  if (this->GetStatus() == 1 && this->DisplayOnMap()) {
    CAutoPtr_CLifeEventList_int_ me;
    me.m_pPointer = this;
    if (!g_lifeProgressionPtr->InSpoolWaiting(me) && !g_lifeProgressionPtr->IsWaitingForLogicStop(me)) {
      if (!g_lifeProgressionPtr->WaitingToLogicStop() || g_lifeProgressionPtr->SafeToSpool(me)) {
        show = true;
      }
    }
  }
  if (show) {
    COverheadMap *map = ((CGameOverlayManager *)_7hamster_g_aSingletons[ESingletonType_GameOverlayManager])->m_piOHMap.m_pPointer;
    SMapItem item;
    memset((void *)&item, 0, sizeof(item));
    item.type = EMapItem_Uninitialised;
    item.utfDescription = nullptr;
    int eventType = this->GetEventType();
    if (eventType == 3 || eventType == 2) {
      item.type = (eventType == 3) ? EMapItem_MiniMission : EMapItem_PlotMission;
      item.utfDescription = this->GetLifeEventDescription();
      item.subItem.mission.eMapIcon = (EMapIcon)this->GetIconType();
      item.subItem.mission.missionID = this->GetID();
      item.subItem.mission.bUseColour = false;
    } else if (eventType == 5) {
      item.utfDescription = nullptr;
      item.type = EMapItem_Network_Portal;
    } else {
      item.utfDescription = nullptr;
      item.type = EMapItem_Target;
      item.subItem.target.eMapIcon = (EMapIcon)0;
      item.subItem.target.bShowArrow = false;
      item.subItem.target.bUseColour = false;
    }
    MAv4 pos = this->GetPosition();
    memcpy(&item.position.m_Vector, &pos.m_Vector, 16);
    item.orientation = 0.0f;
    map->AddItem(item);
  }
  if (this->m_siblingPtr.m_pPointer != nullptr) {
    this->m_siblingPtr.m_pPointer->DisplayMarkedEvents();
  }
}

// 0x1891f0 CLifeEventList::DisableSpooling
void CLifeEventList::DisableSpooling(bool _network) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeEventList *pToCopy;
	// struct CLifeEventList *from;
	// struct CLifeEventList *p;
  if (this->m_childPtr.m_pPointer != nullptr) {
    this->m_childPtr.m_pPointer->DisableSpooling(_network);
  }
  if (this->m_bRequestedSpooling == true && this->GetStatus() == 1) {
    if (this->GetEventType() != 4) {
      CAutoPtr_CLifeEventList_int_ me;
      me.m_pPointer = this;
      g_lifeProgressionPtr->RemoveFromSpoolWaiting(me);
      MAv4 pos = this->GetPosition();
      SpooledEntryID id = (SpooledEntryID)(uint16_t)this->GetID();
      bool floating = this->IsFloating();
      life_progression__UnrequestLifeEvent(pos, id, floating);
      this->m_bRequestedSpooling = false;
    }
  }
  if (this->m_siblingPtr.m_pPointer != nullptr) {
    this->m_siblingPtr.m_pPointer->DisableSpooling(_network);
  }
}

// 0x1892c8 CLifeEventList::EnableSpooling
void CLifeEventList::EnableSpooling() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeEventList *pToCopy;
	// struct CLifeEventList *from;
	// struct CLifeEventList *p;
  if (this->m_childPtr.m_pPointer != nullptr) {
    this->m_childPtr.m_pPointer->EnableSpooling();
  }
  if (!this->IsDummy() && this->m_bRequestedSpooling == false) {
    int status = this->GetStatus();
    if (status == 1 && this->GetStatus() != 3) {
      CAutoPtr_CLifeEventList_int_ me;
      me.m_pPointer = this;
      if (g_lifeProgressionPtr->SafeToSpool(me)) {
        MAv4 pos = this->GetPosition();
        SpooledEntryID id = (SpooledEntryID)(uint16_t)this->GetID();
        bool floating = this->IsFloating();
        life_progression__RequestLifeEvent(pos, id, floating);
        this->m_bRequestedSpooling = true;
      } else {
        g_lifeProgressionPtr->AddToSpoolWaiting(me, 400.0f);
      }
    }
  }
  if (this->m_siblingPtr.m_pPointer != nullptr) {
    this->m_siblingPtr.m_pPointer->EnableSpooling();
  }
}

// 0x1893d0 CLifeEventList::EndAllSubEvents
void CLifeEventList::EndAllSubEvents(int ignoreID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CLifeEventData_int_ pData;
  if (this->m_childPtr.m_pPointer != nullptr) {
    this->m_childPtr.m_pPointer->EndAllSubEvents(ignoreID);
  }
  if (ignoreID != (int)this->GetID()) {
    CLifeEventDataManager *mgr = (CLifeEventDataManager *)_7hamster_g_aSingletons[ESingletonType_LifeEventDataManager];
    CAutoPtr_CLifeEventData_int_ pData = mgr->GetLifeEvent(this->GetID());
    if (pData.m_pPointer != nullptr) {
      {
        LocalisedString msg;
        pData.m_pPointer->End(kMissionEnded, msg, 0.0f);
      }
      if (this->m_bRequestedSpooling) {
        MAv4 pos = this->GetPosition();
        SpooledEntryID id = (SpooledEntryID)(uint16_t)this->GetID();
        bool floating = this->IsFloating();
        life_progression__UnrequestLifeEvent(pos, id, floating);
      }
      this->m_bRequestedSpooling = false;
    }
    this->SetStatus(2);
  }
  if (this->m_siblingPtr.m_pPointer != nullptr) {
    this->m_siblingPtr.m_pPointer->EndAllSubEvents(ignoreID);
  }
}

// 0x1894d8 CLifeEventList::GetLifeEventDescription
UTF16 *CLifeEventList::GetLifeEventDescription() {
	// locals in the PS2 build (incl. inlined callees):
	// RI_HTEXT textHandle;
  if (this->m_eventName == nullptr) {
    return nullptr;
  }
  ISpoolingTextManager *stm = (ISpoolingTextManager *)_7hamster_g_aSingletons[ESingletonType_SpoolingTextManager];
  RI_HTEXT textHandle = stm->GetTextHandle((uint16)this->m_eventName->GetMissionID());  // vtable[6]
  if (textHandle == -1) {
    return nullptr;
  }
  ITextManager *tm = (ITextManager *)_7hamster_g_aSingletons[ESingletonType_TextManager];
  uint32 textID = (uint32)this->m_eventName->GetTextID();
  return tm->GetString(textHandle, textID);  // vtable[5]
}

// 0x189598 CLifeEventList::Shutdown
void CLifeEventList::Shutdown() {
	// locals in the PS2 build (incl. inlined callees):
	// struct void_hamster__SHamsterDelete d;
	// struct CAutoPtr_CLifeEventList_int_ &rpiObject;
	// struct CAutoPtr_CLifeEventList_int_ &r;
  if (this->m_childPtr.m_pPointer == nullptr && this->m_siblingPtr.m_pPointer == nullptr) {
    return;
  }
  if (this->m_siblingPtr.m_pPointer != nullptr) {
    this->m_siblingPtr.m_pPointer->Shutdown();
  }
  if (this->m_siblingPtr.m_pPointer != nullptr) {
    void_hamster__SHamsterDelete d;
    d(this->m_siblingPtr.m_pPointer);
  }
  if (this->m_childPtr.m_pPointer != nullptr) {
    this->m_childPtr.m_pPointer->Shutdown();
    if (this->m_childPtr.m_pPointer != nullptr) {
      void_hamster__SHamsterDelete d2;
      d2(this->m_childPtr.m_pPointer);
    }
  }
}

// 0x189628 CLifeProgression::Initialise
void CLifeProgression::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SProgressionData *pData;
	// uint i;
	// creator_function_return_type p;
	// uint128_t t1;
	// uint128_t t2;
	// struct SLifeEventData__130_10086 *pLifeData;
	// struct CAutoPtr_CLifeEventList_int_ &val;
	// size_t index;
	// struct CAutoPtr_CLifeEventList_int_ &from;
  this->m_lifeEvents = &this->m_internalLifeEventsStore;
  CProfileSettings *ps = (CProfileSettings *)_7hamster_g_aSingletons[ESingletonType_ProfileSettings];
  SProgressionData *pData = &ps->m_current.sGameSettings.sProgressionData;
  this->m_internalLifeEventsStore.numEvents = pData->numEvents;
  if (pData->numEvents != 0) {
    uint i = 0;
    do {
      this->m_internalLifeEventsStore.missions[i].eLifeEvent = pData->missions[i].eLifeEvent;
      this->m_internalLifeEventsStore.missions[i].eStatus = pData->missions[i].eStatus;
      i++;
    } while (i < pData->numEvents);
  }
  hamster__CreateCageObject(ECageType_LifeProgressionEvent, 0x100);
  CLifeEventList *base = (CLifeEventList *)hamster__CreateObject(EFactoryType_LifeProgressionEvent);
  hamster__GetFactoryName(EFactoryType_LifeProgressionEvent);
  this->m_baseLifeEvent.m_pPointer = base;
  SProgressionData *ev = this->m_lifeEvents;
  if (ev->numEvents == 0) {
    ev->missions[0].eLifeEvent = (EMS_MissionID)-1;
    this->m_lifeEvents->missions[this->m_lifeEvents->numEvents].eStatus = 5;
    this->m_lifeEvents->numEvents = this->m_lifeEvents->numEvents + 1;
  }
  ev = this->m_lifeEvents;
  base = this->m_baseLifeEvent.m_pPointer;
  float v[4] = {0.0f, 0.0f, 0.0f, 1.0f};
  base->m_fmvName = (char *)"";
  memcpy(&base->v4Position.m_Vector, v, 16);
  base->eventType = 1;
  base->m_data = ev->missions;
  base->filename = (char *)"Base";
  base->display = 0;
  base->m_bPreviewViewed = false;
  base->m_iconType = 0;
  base->m_bRequestedSpooling = false;
  base->m_childPtr.m_pPointer = nullptr;
  base->m_siblingPtr.m_pPointer = nullptr;
  base->m_eventName = nullptr;
  this->m_activeLifeEvents.m_array[(uint32_t)this->m_activeLifeEvents.m_size].m_pPointer = this->m_baseLifeEvent.m_pPointer;
  this->m_activeIncidentalLifeEvent.m_pPointer = nullptr;
  this->m_activeLifeEvents.m_size = (uint32_t)(this->m_activeLifeEvents.m_size + 1);
}

// 0x1897a0 CLifeProgression::Reset
void CLifeProgression::Reset() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CLifeEventList_int_ *itCurrent;
	// size_t size;
	// struct CAutoPtr_CLifeEventList_int_ &rpiObject;
	// struct void_hamster__SHamsterDelete d;
	// struct CAutoPtr_CLifeEventList_int_ &r;
	// size_t index;
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
  this->m_baseLifeEvent.m_pPointer->DisableSpooling(false);
  this->DisableIncidentalSpooling(false);
  this->m_activeLifeEvents.m_size = 0;
  this->m_baseLifeEvent.m_pPointer->Shutdown();
  {
    void_hamster__SHamsterDelete d;
    d(this->m_baseLifeEvent.m_pPointer);
  }
  {
    uint32_t n = (uint32_t)this->m_incidentalEvents.m_size;
    for (uint32_t i = 0; i < n; i++) {
      void_hamster__SHamsterDelete d;
      d(this->m_incidentalEvents.m_array[i].m_pPointer);
    }
  }
  this->m_incidentalEvents.m_size = 0;
  this->m_activeIncidentalLifeEvent.m_pPointer = nullptr;
  {
    // inlined fixed_list::clear (pop_back until empty)
    int32_t count = (int32_t)(uint32_t)m_spoolWaitingList.m_allocator.m_size - 1;
    while (count != -1) {
      count--;
      fixed_list_node_pointers *node = m_spoolWaitingList.m_end.prev;
      fixed_list_node_pointers *newBack = node->prev;
      node->prev = m_spoolWaitingList.m_allocator.m_next_free;
      m_spoolWaitingList.m_allocator.m_next_free = node;
      m_spoolWaitingList.m_allocator.m_num_freed = (uint32_t)(m_spoolWaitingList.m_allocator.m_num_freed + 1);
      m_spoolWaitingList.m_allocator.m_size = (uint32_t)(m_spoolWaitingList.m_allocator.m_size - 1);
      newBack->next = &m_spoolWaitingList.m_end;
      m_spoolWaitingList.m_end.prev = newBack;
    }
  }
  this->m_waitingToLogicStop.m_size = 0;
  this->m_internalLifeEventsStore.numEvents = 0;
  this->m_lifeEvents = nullptr;
  hamster__DeleteCageObject(ECageType_LifeProgressionEvent);
}

// 0x1899a8 CLifeProgression::AddLifeEventData
void CLifeProgression::AddLifeEventData(int eID, int parentID, char *filename, struct LocalisedString *eventName, char *fmvName, MAv4ref rPosition, int eventType, int displayOption, int iconType) {
	// locals in the PS2 build (incl. inlined callees):
	// int displayOption;
	// struct SLifeEventData__130_10086 *pMissionData;
	// struct CAutoPtr_CLifeEventList_int_ pData;
	// uint outEventType;
	// uint i;
	// creator_function_return_type p;
	// struct SLifeEventData__130_10086 *pLifeData;
	// int type;
	// char *file;
	// struct LocalisedString *eventName;
	// char *fmvName;
	// int iconType;
	// size_t index;
	// uint type;
	// char *inFilename;
	// int display;
	// struct CAutoPtr_CLifeEventList_int_ pFoundEvent;
	// TLifeEventPointer pNext;
  SLifeEventData__130_10086 *pMissionData = nullptr;
  {
    SProgressionData *ev = this->m_lifeEvents;
    uint32 n = ev->numEvents;
    if (n != 0) {
      uint i = 0;
      do {
        if ((int)ev->missions[i].eLifeEvent == eID) {
          pMissionData = &ev->missions[i];
        }
        i++;
      } while (i < n && pMissionData == nullptr);
    }
  }
  if (pMissionData == nullptr) {
    uint32 n = this->m_lifeEvents->numEvents;
    if (!(n < 0x100)) {
      return;
    }
    this->m_lifeEvents->missions[n].eLifeEvent = (EMS_MissionID)eID;
    this->m_lifeEvents->missions[this->m_lifeEvents->numEvents].eStatus = 2;
    SProgressionData *ev = this->m_lifeEvents;
    uint32 old = ev->numEvents;
    ev->numEvents = old + 1;
    pMissionData = &ev->missions[old];
  }
  if (eventType == 4) {
    CLifeEventList *obj = (CLifeEventList *)hamster__CreateObject(EFactoryType_LifeProgressionEvent);
    hamster__GetFactoryName(EFactoryType_LifeProgressionEvent);
    LP_FillEvent(obj, rPosition, eventType, displayOption, pMissionData, iconType, filename, eventName, fmvName);
    this->m_incidentalEvents.m_array[(uint32_t)this->m_incidentalEvents.m_size].m_pPointer = obj;
    this->m_incidentalEvents.m_size = (uint32_t)(this->m_incidentalEvents.m_size + 1);
    return;
  }
  CAutoPtr_CLifeEventList_int_ pData;
  pData.m_pPointer = nullptr;
  uint outEventType = 0;
  CLifeEventList *parent;
  if (this->FindLifeEvent(parentID, pData, outEventType)) {
    CAutoPtr_CLifeEventList_int_ pFoundEvent;
    pFoundEvent.m_pPointer = nullptr;
    parent = pData.m_pPointer;
    if (parent->GetLifeEvent((int)pMissionData->eLifeEvent, pFoundEvent)) {
      return;
    }
  } else {
    CAutoPtr_CLifeEventList_int_ pFoundEvent;
    pFoundEvent.m_pPointer = nullptr;
    parent = this->m_activeLifeEvents.m_array[0].m_pPointer;
    if (parent->GetLifeEvent((int)pMissionData->eLifeEvent, pFoundEvent)) {
      return;
    }
  }
  CLifeEventList *obj = (CLifeEventList *)hamster__CreateObject(EFactoryType_LifeProgressionEvent);
  hamster__GetFactoryName(EFactoryType_LifeProgressionEvent);
  LP_FillEvent(obj, rPosition, eventType, displayOption, pMissionData, iconType, filename, eventName, fmvName);
  LP_AppendChild(parent, obj);
}

// 0x189ca8 CLifeProgression::SetLifeEventStatus
bool CLifeProgression::SetLifeEventStatus(int eID, int eStatus, bool fromStatusControl) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CLifeEventList_int_ pLE;
	// uint type;
	// bool bChangedState;
	// int oldStatus;
	// int status;
	// char c[256];
	// size_t index;
	// size_t size;
  CAutoPtr_CLifeEventList_int_ pLE;
  uint type = 0;
  pLE.m_pPointer = nullptr;
  if (!this->FindLifeEvent(eID, pLE, type)) {
    return false;
  }
  CLifeEventList *le = pLE.m_pPointer;
  int oldStatus = le->m_data->eStatus;
  if (oldStatus == 3 && le->eventType != 3) {
    if (le->eventType != 2) {
      return false;
    }
    if ((uint32_t)this->m_activeLifeEvents.m_size == 1) {
      return false;
    }
  }
  le->m_data->eStatus = eStatus;
  le = pLE.m_pPointer;
  type = le->eventType;
  if (eID == 0x5d) {
    return false;
  }
  bool bChangedState = oldStatus != eStatus;

  if (eStatus == 1) {
    bool request = false;
    if (oldStatus == 3) {
      CLifeEventDataManager *mgr = (CLifeEventDataManager *)_7hamster_g_aSingletons[ESingletonType_LifeEventDataManager];
      if (!mgr->ReLoadLifeEvent(le->m_data->eLifeEvent, true, true)) {
        le = pLE.m_pPointer;
        request = true;
      }
    } else if (le->m_bRequestedSpooling == false && ((le->display >> 5) & 1) == 0) {
      request = true;
    }
    if (request) {
      life_progression__RequestLifeEvent(le->v4Position, LP_EntryID(le), LP_Floating(le));
      pLE.m_pPointer->m_bRequestedSpooling = true;
    }
    if (oldStatus == eStatus) {
      return bChangedState;
    }
    if (((pLE.m_pPointer->display >> 2) & 1) != 0) {
      CGameOverlayManager *gom = (CGameOverlayManager *)_7hamster_g_aSingletons[ESingletonType_GameOverlayManager];
      gom->m_piGameOverlay.m_pPointer->ActivatePager();
    }
  }
  if (oldStatus == eStatus) {
    return bChangedState;
  }
  if (eStatus == 2) {
    le = pLE.m_pPointer;
    if (le->m_bRequestedSpooling == false) {
      if (this->InSpoolWaiting(pLE)) {
        this->RemoveFromSpoolWaiting(pLE);
      }
    } else {
      life_progression__UnrequestLifeEvent(le->v4Position, LP_EntryID(le), LP_Floating(le));
      pLE.m_pPointer->m_bRequestedSpooling = false;
    }
  }
  if (eStatus == 5) {
    if (type == 4) {
      this->DisableIncidentalSpooling(false);
      this->m_activeIncidentalLifeEvent.m_pPointer = pLE.m_pPointer;
    } else {
      le = pLE.m_pPointer;
      if (le->m_bPreviewViewed == false && ((le->display >> 2) & 1) != 0) {
        char c[256];
        snprintf(c, 0xff, "FMV\\%s", le->m_fmvName);
        ((CInGameMovie *)_7hamster_g_aSingletons[ESingletonType_InGameMovie])->PlayMovie(c, false, true, 0);
        pLE.m_pPointer->m_bPreviewViewed = true;
      }
      // inlined CLifeProgression::DisableSpooling(back)
      CLifeEventList *back = this->m_activeLifeEvents.m_array[(int32_t)((uint32_t)this->m_activeLifeEvents.m_size - 1)].m_pPointer;
      if (back->m_childPtr.m_pPointer != nullptr) {
        back->m_childPtr.m_pPointer->DisableSpooling(false);
      }
      this->DisableIncidentalSpooling(true);
      this->m_activeLifeEvents.m_array[(uint32_t)this->m_activeLifeEvents.m_size].m_pPointer = pLE.m_pPointer;
      this->m_activeLifeEvents.m_size = (uint32_t)(this->m_activeLifeEvents.m_size + 1);
      this->StoreSoftSaveData(pLE);
    }
  }
  if (eStatus == 3) {
    if (type == 4) {
      if ((uint32_t)this->m_activeLifeEvents.m_size == 1) {
        this->EnableIncidentalSpooling();
      }
      this->m_activeIncidentalLifeEvent.m_pPointer = nullptr;
    } else {
      if ((uint32_t)(oldStatus - 5) < 2) {
        uint32_t size = (uint32_t)this->m_activeLifeEvents.m_size;
        if (!(size < 2)) {
          this->m_activeLifeEvents.m_size = size - 1;
        }
        if (((pLE.m_pPointer->display >> 3) & 1) != 0) {
          this->AutoSave();
        }
        this->m_waitingToLogicStop.m_array[(uint32_t)this->m_waitingToLogicStop.m_size].m_pPointer = pLE.m_pPointer;
        this->m_waitingToLogicStop.m_size = (uint32_t)(this->m_waitingToLogicStop.m_size + 1);
        if ((uint32_t)this->m_activeLifeEvents.m_size == 1) {
          CLifeSystem *ls = (CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem];
          IPlayer *player = ls->GetPlayer(EPlayer1);
          ICharacter *ch = ls->GetPlayerCharacter();
          float maxHealth = static_cast<ILifePlayer *>(player)->GetMaxHealth();  // vtable[25]
          ch->SetHealth(maxHealth);  // vtable[122]
        }
      } else if (oldStatus == 1) {
        le = pLE.m_pPointer;
        life_progression__UnrequestLifeEvent(le->v4Position, LP_EntryID(le), LP_Floating(le));
        pLE.m_pPointer->m_bRequestedSpooling = false;
      }
      g_softSaveData.bActive = false;
    }
  }
  if (eStatus != 4) {
    return bChangedState;
  }
  if (type == 4) {
    this->m_activeIncidentalLifeEvent.m_pPointer = nullptr;
    if ((uint32_t)this->m_activeLifeEvents.m_size == 1) {
      this->EnableIncidentalSpooling();
    }
  } else if (oldStatus != 1) {
    CLifeEventList *first = this->m_activeLifeEvents.m_array[0].m_pPointer;
    CLifeEventList *second = this->m_activeLifeEvents.m_array[1].m_pPointer;
    if (!fromStatusControl) {
      uint32_t size = (uint32_t)this->m_activeLifeEvents.m_size;
      if (!(size < 2)) {
        this->m_activeLifeEvents.m_size = size - 1;
      }
      this->m_waitingToLogicStop.m_array[(uint32_t)this->m_waitingToLogicStop.m_size].m_pPointer = pLE.m_pPointer;
      this->m_waitingToLogicStop.m_size = (uint32_t)(this->m_waitingToLogicStop.m_size + 1);
    } else {
      if (second->m_childPtr.m_pPointer != nullptr) {
        second->m_childPtr.m_pPointer->EndAllSubEvents(-1);
      }
      CLifeEventDataManager *mgr = (CLifeEventDataManager *)_7hamster_g_aSingletons[ESingletonType_LifeEventDataManager];
      CAutoPtr_CLifeEventData_int_ pData = mgr->GetLifeEvent(second->m_data->eLifeEvent);
      {
        LocalisedString msg;
        pData.m_pPointer->End(kMissionFailed, msg, 0.0f);
      }
      this->m_activeLifeEvents.m_size = 0;
      this->m_activeLifeEvents.m_array[(uint32_t)this->m_activeLifeEvents.m_size].m_pPointer = first;
      this->m_activeLifeEvents.m_size = (uint32_t)(this->m_activeLifeEvents.m_size + 1);
      this->m_waitingToLogicStop.m_size = 0;
      this->EnableSpooling(this->m_activeLifeEvents.m_array[(int32_t)((uint32_t)this->m_activeLifeEvents.m_size - 1)]);
      this->EnableIncidentalSpooling();
    }
  }
  pLE.m_pPointer->m_data->eStatus = 1;
  return bChangedState;
}

// 0x18a2a0 CLifeProgression::FindLifeEvent
bool CLifeProgression::FindLifeEvent(int eID, struct CAutoPtr_CLifeEventList_int_ &pData, uint &eventType) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CLifeEventList_int_ pLE;
	// struct CAutoPtr_CLifeEventList_int_ *itCurrent;
	// size_t index;
	// int eID;
  // eventType is never written by the PS2 code.
  (void)eventType;
  CAutoPtr_CLifeEventList_int_ pLE;
  pLE.m_pPointer = nullptr;
  {
    uint32_t n = (uint32_t)this->m_activeLifeEvents.m_size;
    for (uint32_t i = 0; i < n; i++) {
      CLifeEventList *p = this->m_activeLifeEvents.m_array[i].m_pPointer;
      if (eID == (int)p->GetID()) {
        pLE.m_pPointer = p;
      } else {
        if (p->m_siblingPtr.m_pPointer != nullptr) {
          p->m_siblingPtr.m_pPointer->GetLifeEvent(eID, pLE);
        }
        if (p->m_childPtr.m_pPointer != nullptr) {
          p->m_childPtr.m_pPointer->GetLifeEvent(eID, pLE);
        }
      }
      if (pLE.m_pPointer != nullptr) {
        break;
      }
    }
  }
  if (pLE.m_pPointer == nullptr) {
    uint32_t n = (uint32_t)this->m_incidentalEvents.m_size;
    for (uint32_t i = 0; i < n; i++) {
      CLifeEventList *p = this->m_incidentalEvents.m_array[i].m_pPointer;
      if (eID == (int)p->GetID()) {
        pLE.m_pPointer = p;
      } else {
        if (p->m_siblingPtr.m_pPointer != nullptr) {
          p->m_siblingPtr.m_pPointer->GetLifeEvent(eID, pLE);
        }
        if (p->m_childPtr.m_pPointer != nullptr) {
          p->m_childPtr.m_pPointer->GetLifeEvent(eID, pLE);
        }
      }
      if (pLE.m_pPointer != nullptr) {
        break;
      }
    }
  }
  pData.m_pPointer = pLE.m_pPointer;
  return pLE.m_pPointer != nullptr;
}

// 0x18a400 CLifeProgression::StoreSoftSaveData
void CLifeProgression::StoreSoftSaveData(struct CAutoPtr_CLifeEventList_int_ pLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeInstance_Character_int_ inst;
	// int i;
  CLifeSystem *ls = (CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem];
  IPlayer *player = ls->GetPlayer(EPlayer1);
  CAutoPtr_ILifeInstance_Character_int_ inst = player->GetPlayerInstance();  // vtable[19]
  g_softSaveData.bActive = false;
  g_softSaveData.m_bRestartPointSet = false;
  if (pLifeEvent.m_pPointer->m_bRestartPositionSet) {
    memcpy((void *)&g_softSaveData.m_restartPoint, (const void *)&pLifeEvent.m_pPointer->m_restartPosition, sizeof(MAm4));
    g_softSaveData.m_bRestartPointSet = true;
  }
  inst.m_pPointer->SoftSave(g_softSaveData);  // vtable[26]
  for (int i = 0; i < 256; i++) {
    this->m_lifeEvents_SoftSave[i].eLifeEvent = this->m_lifeEvents->missions[i].eLifeEvent;
    this->m_lifeEvents_SoftSave[i].eStatus = this->m_lifeEvents->missions[i].eStatus;
  }
  g_softSaveData.bActive = true;
  g_softSaveData.missionID = pLifeEvent.m_pPointer->m_data->eLifeEvent;
}

// 0x18a508 CLifeProgression::GetActiveMissionDescription
UTF16 *CLifeProgression::GetActiveMissionDescription() {
	// locals in the PS2 build (incl. inlined callees):
	// UTF16 *pTitle;
	// size_t index;
	// UTF16 *string;
	// unsigned int len;
  UTF16 *pTitle = nullptr;
  if ((uint32_t)this->m_activeLifeEvents.m_size < 2) {
    return pTitle;
  }
  CLifeEventList *back = this->m_activeLifeEvents.m_array[(int32_t)((uint32_t)this->m_activeLifeEvents.m_size - 1)].m_pPointer;
  pTitle = back->GetLifeEventDescription();
  if (back->eventType != 2) {
    return pTitle;
  }
  if (pTitle != nullptr) {
    unsigned int len = 0;
    while (pTitle[len] != 0) {
      len++;
    }
    if (len != 0) {
      return pTitle;
    }
  }
  return this->m_activeLifeEvents.m_array[1].m_pPointer->GetLifeEventDescription();
}

// 0x18a5c0 CLifeProgression::PlayingLifeEvent
bool CLifeProgression::PlayingLifeEvent(EMS_MissionID event) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CLifeEventList_int_ pEvent;
	// uint eventType;
	// bool playing;
  int status;
  bool playing;
  CAutoPtr_CLifeEventList_int_ pEvent;
  uint eventType = 0;

  playing = false;
  pEvent.m_pPointer = nullptr;
  if (this->FindLifeEvent(event, pEvent, eventType)) {
    status = (pEvent.m_pPointer)->m_data->eStatus;
    if (status == 5) {
      playing = true;
    }
    else if ((status != 1) && (status != 2)) {
      playing = ((CLifeEventDataManager *)(_7hamster_g_aSingletons[ESingletonType_LifeEventDataManager]))->EventInitialised(event);
    }
  }
  return playing;
}

// 0x18a640 CLifeProgression::EnableIncidentalSpooling
void CLifeProgression::EnableIncidentalSpooling() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CLifeEventList_int_ *itCurrent;
	// size_t index;
  uint32_t n = (uint32_t)this->m_incidentalEvents.m_size;
  for (uint32_t i = 0; i < n; i++) {
    CLifeEventList *p = this->m_incidentalEvents.m_array[i].m_pPointer;
    if (p->m_bRequestedSpooling) {
      continue;
    }
    if (p->m_data->eStatus != 1) {
      continue;
    }
    life_progression__RequestLifeEvent(p->v4Position, LP_EntryID(p), LP_Floating(p));
    this->m_incidentalEvents.m_array[i].m_pPointer->m_bRequestedSpooling = true;
  }
}

// 0x18a6f0 CLifeProgression::DisableIncidentalSpooling
void CLifeProgression::DisableIncidentalSpooling(bool killAll) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CLifeEventList_int_ *itCurrent;
	// size_t index;
  uint32_t n = (uint32_t)this->m_incidentalEvents.m_size;
  for (uint32_t i = 0; i < n; i++) {
    CLifeEventList *p = this->m_incidentalEvents.m_array[i].m_pPointer;
    bool unrequest = false;
    if (killAll && p->m_data->eStatus == 5) {
      unrequest = true;
    } else if (p->m_bRequestedSpooling == true && p->m_data->eStatus == 1) {
      unrequest = true;
    }
    if (unrequest) {
      life_progression__UnrequestLifeEvent(p->v4Position, LP_EntryID(p), LP_Floating(p));
      this->m_incidentalEvents.m_array[i].m_pPointer->m_bRequestedSpooling = false;
    }
  }
}

// 0x18a7c8 CLifeProgression::SaveWeapons
void CLifeProgression::SaveWeapons() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IPlayerDriverBehaviour_int_ pDB;
	// struct CAutoPtr_CCharacterWeapons_int_ gb;
	// int i;
	// struct CAutoPtr_IWeapon_int_ pW;
  CProfileSettings *profile;
  IPlayer *player;
  CAutoPtr_IPlayerDriverBehaviour_int_ pDB;
  CAutoPtr_CCharacterWeapons_int_ gb;
  CAutoPtr_IWeapon_int_ pW;
  uint32 ammo;
  EWeapons eWeaponType;

  profile = (CProfileSettings *)_7hamster_g_aSingletons[ESingletonType_ProfileSettings];
  eWeaponType = eWeapon70_Revolver;
  player = ((CLifeSystem *)(_7hamster_g_aSingletons[ESingletonType_LifeSystem]))->GetPlayer(EPlayer1);
  pDB = player->GetDriverBehaviour();
  gb = (pDB.m_pPointer)->GetGunBelt();
  do {
    pW = ((CCharacterWeapons *)(gb.m_pPointer))->FindSpecificWeapon(eWeaponType);
    if (pW.m_pPointer != nullptr) {
      profile->UnlockWeapon(eWeaponType, true);
      ammo = (pW.m_pPointer)->totalAmmo();
      profile->SetWeaponAmmo(eWeaponType, ammo);
    }
    eWeaponType = (EWeapons)(eWeaponType + 1);
  } while (eWeaponType < eWeapon70_Grenade);
}

// 0x18a8a8 CLifeProgression::AutoSave
void CLifeProgression::AutoSave() {
	// locals in the PS2 build (incl. inlined callees):
	// bool dontcare;
	// uint i;
  this->SaveWeapons();
  bool dontcare = false;
  MAv4 pos = ((CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem])->GetPlayerPosition();
  eGarages garage = veditGarage__GetNearestGarage(pos, dontcare);
  CProfileSettings *ps = (CProfileSettings *)_7hamster_g_aSingletons[ESingletonType_ProfileSettings];
  ps->m_current.sGameSettings.uGarage = (uint32)garage;
  ps = (CProfileSettings *)_7hamster_g_aSingletons[ESingletonType_ProfileSettings];
  SProgressionData *dst = &ps->m_current.sGameSettings.sProgressionData;
  dst->numEvents = this->m_internalLifeEventsStore.numEvents;
  if (this->m_internalLifeEventsStore.numEvents != 0) {
    uint i = 0;
    do {
      dst->missions[i].eLifeEvent = this->m_internalLifeEventsStore.missions[i].eLifeEvent;
      dst->missions[i].eStatus = this->m_internalLifeEventsStore.missions[i].eStatus;
      i++;
    } while (i < this->m_internalLifeEventsStore.numEvents);
  }
  ((CAutoSaveHandler *)_7hamster_g_aSingletons[ESingletonType_AutoSaveHandler])->RequestAutoSave(EAutoSaveType_All);
}

// 0x18a960 CLifeProgression::InformLogicStopped
bool CLifeProgression::InformLogicStopped(int eID) {
	// locals in the PS2 build (incl. inlined callees):
	// bool found;
	// struct CAutoPtr_CLifeEventList_int_ pData;
	// uint outEventType;
	// struct CAutoPtr_CLifeEventList_int_ *itCurrent;
	// size_t index;
	// struct CAutoPtr_CLifeEventList_int_ *remove;
	// size_t size;
  bool found = false;
  CAutoPtr_CLifeEventList_int_ pData;
  pData.m_pPointer = nullptr;
  // PS2: outEventType is never written by FindLifeEvent (stack garbage there); 0 here.
  uint outEventType = 0;
  this->FindLifeEvent(eID, pData, outEventType);
  if (outEventType != 4) {
    uint32_t n = (uint32_t)this->m_waitingToLogicStop.m_size;
    for (uint32_t i = 0; i < n; i++) {
      CLifeEventList *p = this->m_waitingToLogicStop.m_array[i].m_pPointer;
      if (p->m_data->eLifeEvent == pData.m_pPointer->m_data->eLifeEvent) {
        found = true;
        // inlined fixed_vector::erase(it)
        int32_t count = (int32_t)((uint32_t)this->m_waitingToLogicStop.m_size - i) - 2;
        uint32_t k = i;
        while (count != -1) {
          count--;
          this->m_waitingToLogicStop.m_array[k].m_pPointer = this->m_waitingToLogicStop.m_array[k + 1].m_pPointer;
          k++;
        }
        this->m_waitingToLogicStop.m_size = (uint32_t)(this->m_waitingToLogicStop.m_size - 1);
        break;
      }
    }
  }
  if ((uint32_t)this->m_waitingToLogicStop.m_size == 0 && (uint32_t)this->m_activeLifeEvents.m_size == 1) {
    // inlined CLifeProgression::EnableSpooling(m_activeLifeEvents[0])
    CLifeEventList *child = this->m_activeLifeEvents.m_array[0].m_pPointer->m_childPtr.m_pPointer;
    if (child != nullptr) {
      child->EnableSpooling();
    }
    this->EnableIncidentalSpooling();
  }
  return found;
}

// 0x18aab0 CLifeProgression::SafeToSpool
bool CLifeProgression::SafeToSpool(struct CAutoPtr_CLifeEventList_int_ pEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 playerPos;
	// struct MAv4 missionPos;
	// MAreal result;
	// MAreal extraRadius;
	// MAreal spoolRadius;
  float playerPos[4];
  float missionPos[4];
  MAv4 pp = ((CLifeSystem *)(_7hamster_g_aSingletons[ESingletonType_LifeSystem]))->GetPlayerPosition();
  memcpy(playerPos, &pp.m_Vector, 16);
  memcpy(missionPos, &pEvent.m_pPointer->v4Position.m_Vector, 16);
  playerPos[1] = 0.0f;
  missionPos[1] = 0.0f;
  float d[4];
  for (int i = 0; i < 4; i++) {
    d[i] = playerPos[i] - missionPos[i];
    d[i] = d[i] * d[i];
  }
  float result = ((d[0] + d[1]) + d[2]) + d[3];
  float spoolRadius = ((SpoolableResourceManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager]))->GetMissionRequiredRadius(LP_EntryID(pEvent.m_pPointer));
  spoolRadius = spoolRadius * spoolRadius + 10000.0f;
  return spoolRadius < result;
}

// 0x18ab68 CLifeProgression::AddToSpoolWaiting
void CLifeProgression::AddToSpoolWaiting(struct CAutoPtr_CLifeEventList_int_ ID, MAreal distance) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SLifeEventWait wait;
	// MAreal extraRadius;
	// MAreal spoolRadius;
	// struct fixed_node_SLifeEventWait_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_SLifeEventWait_fuz__fixed_list_node_pointers_ *to;
	// void *place;
  (void)distance;  // unused by the PS2 code
  if (this->InSpoolWaiting(ID)) {
    return;
  }
  SLifeEventWait wait;
  wait.m_ID.m_pPointer = ID.m_pPointer;
  float spoolRadius = ((SpoolableResourceManager *)_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager])->GetMissionRequiredRadius(LP_EntryID(ID.m_pPointer));
  wait.m_distance = spoolRadius * spoolRadius + 10000.0f;
  TSpooledWaitingList &list = m_spoolWaitingList;
  fixed_list_node_pointers *node = list.m_allocator.m_next_free;
  if ((uint32_t)list.m_allocator.m_num_freed != 0) {
    fixed_list_node_pointers *nextFree = node->prev;
    static_cast<fixed_node_SLifeEventWait_fuz__fixed_list_node_pointers_ *>(node)->value = wait;
    list.m_allocator.m_next_free = nextFree;
    list.m_allocator.m_num_freed = (uint32_t)(list.m_allocator.m_num_freed - 1);
  } else {
    static_cast<fixed_node_SLifeEventWait_fuz__fixed_list_node_pointers_ *>(node)->value = wait;
    list.m_allocator.m_next_free = &(reinterpret_cast<fixed_list_node_SLifeEventWait_ *>(node) + 1)->pointers;
  }
  list.m_allocator.m_size = (uint32_t)(list.m_allocator.m_size + 1);
  node->prev = list.m_end.prev;
  node->next = &list.m_end;
  list.m_end.prev->next = node;
  list.m_end.prev = node;
}

// 0x18ac48 CLifeProgression::RemoveFromSpoolWaiting
void CLifeProgression::RemoveFromSpoolWaiting(struct CAutoPtr_CLifeEventList_int_ ID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_SLifeEventWait_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ itCurrent;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *node = m_spoolWaitingList.m_end.next;
  while (node != &m_spoolWaitingList.m_end) {
    if (LP_NodeEvent(node) == ID.m_pPointer) {
      fixed_list_node_pointers *prev = node->prev;
      fixed_list_node_pointers *next = node->next;
      prev->next = next;
      next->prev = prev;
      node->prev = m_spoolWaitingList.m_allocator.m_next_free;
      m_spoolWaitingList.m_allocator.m_next_free = node;
      m_spoolWaitingList.m_allocator.m_num_freed = (uint32_t)(m_spoolWaitingList.m_allocator.m_num_freed + 1);
      m_spoolWaitingList.m_allocator.m_size = (uint32_t)(m_spoolWaitingList.m_allocator.m_size - 1);
      return;
    }
    node = node->next;
  }
}

// 0x18acb8 CLifeProgression::InSpoolWaiting
bool CLifeProgression::InSpoolWaiting(struct CAutoPtr_CLifeEventList_int_ ID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_SLifeEventWait_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ itCurrent;
  fixed_list_node_pointers *node = m_spoolWaitingList.m_end.next;
  while (node != &m_spoolWaitingList.m_end) {
    if (LP_NodeEvent(node) == ID.m_pPointer) {
      return true;
    }
    node = node->next;
  }
  return false;
}

// 0x18acf8 CLifeProgression::StepSpoolWaiting
void CLifeProgression::StepSpoolWaiting() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_SLifeEventWait_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ itCurrent;
	// struct MAv4 playerPos;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_SLifeEventWait_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct fixed_list_node_pointers *ptrs;
	// MAreal result;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  CLifeSystem *ls = (CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem];
  if (ls->GetPlayer(EPlayer1) == nullptr) {
    return;
  }
  MAv4 pp = ((CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem])->GetPlayerPosition();
  float playerPos[4];
  memcpy(playerPos, &pp.m_Vector, 16);
  TSpooledWaitingList &list = m_spoolWaitingList;
  fixed_list_node_pointers *node = list.m_end.next;
  while (node != &list.m_end) {
    fixed_node_SLifeEventWait_fuz__fixed_list_node_pointers_ *n =
        static_cast<fixed_node_SLifeEventWait_fuz__fixed_list_node_pointers_ *>(node);
    CLifeEventList *ev = n->value.m_ID.m_pPointer;
    float evPos[4];
    memcpy(evPos, &ev->v4Position.m_Vector, 16);
    float d[4];
    for (int i = 0; i < 4; i++) {
      d[i] = evPos[i] - playerPos[i];
      d[i] = d[i] * d[i];
    }
    float result = ((d[0] + d[1]) + d[2]) + d[3];
    if (n->value.m_distance < result) {
      life_progression__RequestLifeEvent(ev->v4Position, LP_EntryID(ev), LP_Floating(ev));
      ev->m_bRequestedSpooling = true;
      fixed_list_node_pointers *prev = node->prev;
      fixed_list_node_pointers *next = node->next;
      prev->next = next;
      next->prev = prev;
      node->prev = list.m_allocator.m_next_free;
      list.m_allocator.m_next_free = node;
      list.m_allocator.m_num_freed = (uint32_t)(list.m_allocator.m_num_freed + 1);
      list.m_allocator.m_size = (uint32_t)(list.m_allocator.m_size - 1);
      node = next;
    } else {
      node = node->next;
    }
  }
}

// 0x18ae88 GetLifeProgression
struct CLifeProgression &GetLifeProgression() {
  return *(g_lifeProgressionPtr);
}

// 0x18ae98 CLifeProgression::CreateProgressionObject
struct CLifeProgression *CLifeProgression::CreateProgressionObject() {
  if (g_lifeProgressionPtr == nullptr) {
    void *mem = operator_new(sizeof(CLifeProgression), (char *)"z:/Projects/Driver4/Life/LifeProgression.cpp", 0xc7);
    g_lifeProgressionPtr = new (mem) CLifeProgression();
  }
  return g_lifeProgressionPtr;
}

// 0x18aee8 CLifeProgression::DeleteProgressionObject
void CLifeProgression::DeleteProgressionObject() {
  if (g_lifeProgressionPtr != nullptr) {
    delete g_lifeProgressionPtr;
    g_lifeProgressionPtr = nullptr;
  }
}

// 0x18af28 CLifeEventList::GetLifeEvent
bool CLifeEventList::GetLifeEvent(int eID, struct CAutoPtr_CLifeEventList_int_ &data) {
	// locals in the PS2 build (incl. inlined callees):
	// bool found;
	// struct CLifeEventList *rhs;
	// struct CLifeEventList *from;
	// struct CLifeEventList *p;
  bool found = false;
  if (eID == (int)this->GetID()) {
    data.m_pPointer = this;
    found = true;
  }
  else {
    if (this->m_siblingPtr.m_pPointer != nullptr) {
      found = this->m_siblingPtr.m_pPointer->GetLifeEvent(eID, data);
    }
    if (this->m_childPtr.m_pPointer != nullptr) {
      found = this->m_childPtr.m_pPointer->GetLifeEvent(eID, data);
    }
  }
  return found;
}

// 0x18afb8 CLifeEventList::GetID
EMS_MissionID CLifeEventList::GetID() {
  return this->m_data->eLifeEvent;
}

// 0x18afc8 CLifeEventList::GetStatus
int CLifeEventList::GetStatus() {
  return this->m_data->eStatus;
}

// 0x18afd8 CLifeEventList::SetStatus
void CLifeEventList::SetStatus(int status) {
  this->m_data->eStatus = status;
}

// 0x18afe8 CLifeEventList::GetPosition
MAv4ref CLifeEventList::GetPosition() {
  return this->v4Position;
}

// 0x18aff0 CLifeEventList::GetEventType
int CLifeEventList::GetEventType() {
  return (int)this->eventType;
}

// 0x18aff8 CLifeEventList::GetIconType
int CLifeEventList::GetIconType() {
  return this->m_iconType;
}

// 0x18b000 CLifeEventList::DisplayOnMap
bool CLifeEventList::DisplayOnMap() {
  return (this->display & 1) != 0;
}

// 0x18b010 CLifeEventList::IsFloating
bool CLifeEventList::IsFloating() {
  return ((this->display >> 1) & 1) != 0;
}

// 0x18b020 CLifeEventList::IsDummy
bool CLifeEventList::IsDummy() {
  return ((this->display >> 5) & 1) != 0;
}

// 0x18b038 CLifeProgression::CLifeProgression
CLifeProgression::CLifeProgression() {
  (this->m_activeLifeEvents).m_size = 0;
  (this->m_waitingToLogicStop).m_size = 0;
  (this->m_incidentalEvents).m_size = 0;
  this->m_lifeEvents = nullptr;
}

// 0x18b050 CLifeProgression::GetLifeEventStatus
int CLifeProgression::GetLifeEventStatus(int eID) {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
  SProgressionData *ev = this->m_lifeEvents;
  uint32 n = ev->numEvents;
  for (uint i = 0; i < n; i++) {
    if ((int)ev->missions[i].eLifeEvent == eID) {
      return ev->missions[i].eStatus;
    }
  }
  return -1;
}

// 0x18b090 CLifeProgression::GetLifeEventType
int CLifeProgression::GetLifeEventType(int eID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CLifeEventList_int_ pLE;
	// uint type;
  CAutoPtr_CLifeEventList_int_ pLE;
  uint type = 0;

  pLE.m_pPointer = nullptr;
  if (this->FindLifeEvent(eID, pLE, type)) {
    return (int)(pLE.m_pPointer)->eventType;
  }
  return 0;
}

// 0x18b0d0 CLifeProgression::LifeEventVisible
bool CLifeProgression::LifeEventVisible(int eID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CLifeEventList_int_ pLE;
	// uint type;
	// bool visible;
  CAutoPtr_CLifeEventList_int_ pLE;
  uint type = 0;
  bool visible = false;

  pLE.m_pPointer = nullptr;
  if (this->FindLifeEvent(eID, pLE, type)) {
    visible = ((pLE.m_pPointer)->display & 1) != 0;
  }
  return visible;
}

// 0x18b118 CLifeProgression::SetupOverheadMapInfo
void CLifeProgression::SetupOverheadMapInfo() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
  if ((uint32_t)this->m_activeLifeEvents.m_size == 0) {
    return;
  }
  CLifeEventList *back = this->m_activeLifeEvents.m_array[(int32_t)((uint32_t)this->m_activeLifeEvents.m_size - 1)].m_pPointer;
  if (back->m_childPtr.m_pPointer != nullptr) {
    back->m_childPtr.m_pPointer->DisplayMarkedEvents();
  }
}

// 0x18b160 CLifeProgression::ApplySoftSaveData
void CLifeProgression::ApplySoftSaveData() {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
  for (int i = 0; i < 256; i++) {
    this->m_lifeEvents->missions[i].eLifeEvent = this->m_lifeEvents_SoftSave[i].eLifeEvent;
    this->m_lifeEvents->missions[i].eStatus = this->m_lifeEvents_SoftSave[i].eStatus;
  }
}

// 0x18b1a0 CLifeProgression::HaveMissionPreview
bool CLifeProgression::HaveMissionPreview(EMS_MissionID ID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CLifeEventList_int_ pLE;
	// uint eventType;
  CAutoPtr_CLifeEventList_int_ pLE;
  uint eventType = 0;

  pLE.m_pPointer = nullptr;
  if (this->FindLifeEvent(ID, pLE, eventType)) {
    return (pLE.m_pPointer)->m_fmvName != nullptr;
  }
  return false;
}

// 0x18b1d8 CLifeProgression::PlayMissionPreview
void CLifeProgression::PlayMissionPreview(EMS_MissionID ID, bool checkPlayedFlag) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CLifeEventList_int_ pLE;
	// uint eventType;
	// char c[256];
  CAutoPtr_CLifeEventList_int_ pLE;
  uint eventType = 0;
  pLE.m_pPointer = nullptr;
  if (!this->FindLifeEvent(ID, pLE, eventType)) {
    return;
  }
  if (checkPlayedFlag && pLE.m_pPointer->m_bPreviewViewed) {
    return;
  }
  char c[256];
  snprintf(c, 0xff, "FMV\\%s", pLE.m_pPointer->m_fmvName);
  ((CInGameMovie *)_7hamster_g_aSingletons[ESingletonType_InGameMovie])->PlayMovie(c, false, true, 0);
  pLE.m_pPointer->m_bPreviewViewed = true;
}

// 0x18b260 CLifeProgression::HaveActiveMissionPreview
bool CLifeProgression::HaveActiveMissionPreview() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
  if ((uint32_t)this->m_activeLifeEvents.m_size < 2) {
    return false;
  }
  return this->m_activeLifeEvents.m_array[(int32_t)((uint32_t)this->m_activeLifeEvents.m_size - 1)].m_pPointer->m_fmvName != nullptr;
}

// 0x18b298 CLifeProgression::PlayActiveMissionPreview
void CLifeProgression::PlayActiveMissionPreview() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
	// char c[256];
  if ((uint32_t)this->m_activeLifeEvents.m_size < 2) {
    return;
  }
  char c[256];
  snprintf(c, 0xff, "FMV\\%s", this->m_activeLifeEvents.m_array[(int32_t)((uint32_t)this->m_activeLifeEvents.m_size - 1)].m_pPointer->m_fmvName);
  ((CInGameMovie *)_7hamster_g_aSingletons[ESingletonType_InGameMovie])->PlayMovie(c, false, true, 0);
}

// 0x18b310 CLifeProgression::GetActiveLifeEventID
int CLifeProgression::GetActiveLifeEventID() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
  return (int)this->m_activeLifeEvents.m_array[(int32_t)((uint32_t)this->m_activeLifeEvents.m_size - 1)].m_pPointer->m_data->eLifeEvent;
}

// 0x18b338 CLifeProgression::PlayingPlotOrMiniLifeEvent
bool CLifeProgression::PlayingPlotOrMiniLifeEvent() {
  return 1 < (uint32_t)(this->m_activeLifeEvents).m_size || (uint32_t)(this->m_waitingToLogicStop).m_size != 0;
}

// 0x18b360 CLifeProgression::SetLifeEventRestartPoint
void CLifeProgression::SetLifeEventRestartPoint(EMS_MissionID event, MAm4ref position) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CLifeEventList_int_ pEvent;
	// uint eventType;
	// MAm4ref position;
  CAutoPtr_CLifeEventList_int_ pEvent;
  uint eventType = 0;

  pEvent.m_pPointer = nullptr;
  if (this->FindLifeEvent(event, pEvent, eventType)) {
    for (int i = 0; i < 4; i++) {
      memcpy(&pEvent.m_pPointer->m_restartPosition.m_Matrix.col[i], &position.m_Matrix.col[i], 16);
    }
    (pEvent.m_pPointer)->m_bRestartPositionSet = true;
  }
}

// 0x18b3c0 CLifeProgression::EnableSpooling
void CLifeProgression::EnableSpooling(struct CAutoPtr_CLifeEventList_int_ pEvent) {
  CLifeEventList *child = ((pEvent.m_pPointer)->m_childPtr).m_pPointer;
  if (child != nullptr) {
    child->EnableSpooling();
  }
}

// 0x18b3e8 CLifeProgression::OverrideCompletedEvents
void CLifeProgression::OverrideCompletedEvents() {
	// locals in the PS2 build (incl. inlined callees):
	// int numCompleted;
	// int i;
	// uint16 completedMission;
	// bool found;
	// uint event;
  int numCompleted = (int)gs_LevelList.GetNumCompletedMissions();
  for (int i = 0; i < numCompleted; i++) {
    uint16 completedMission = gs_LevelList.GetCompletedMission((uint32)i);
    bool found = false;
    SProgressionData *ev = this->m_lifeEvents;
    if (ev->numEvents != 0) {
      uint event = 0;
      do {
        if ((uint)ev->missions[event].eLifeEvent == (uint)completedMission) {
          ev->missions[event].eStatus = 3;
          found = true;
        }
        ev = this->m_lifeEvents;
        event++;
      } while (event < ev->numEvents && !found);
    }
    if (!found) {
      this->m_lifeEvents->missions[this->m_lifeEvents->numEvents].eLifeEvent = (EMS_MissionID)completedMission;
      this->m_lifeEvents->missions[this->m_lifeEvents->numEvents].eStatus = 3;
      this->m_lifeEvents->numEvents = this->m_lifeEvents->numEvents + 1;
    }
  }
}

// 0x18b500 CLifeProgression::IsWaitingForLogicStop
bool CLifeProgression::IsWaitingForLogicStop(struct CAutoPtr_CLifeEventList_int_ pEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
  // PS2 calls std::find<CAutoPtr*, CAutoPtr>(begin, end, pEvent, random_access_iterator_tag) at 0x3a0738
  // (not declared in dpl.h): a pure linear search, done inline here.
  uint32_t n = (uint32_t)this->m_waitingToLogicStop.m_size;
  for (uint32_t i = 0; i < n; i++) {
    if (this->m_waitingToLogicStop.m_array[i].m_pPointer == pEvent.m_pPointer) {
      return true;
    }
  }
  return false;
}

// 0x18b558 CLifeProgression::WaitingToLogicStop
bool CLifeProgression::WaitingToLogicStop() {
  return (uint32_t)(this->m_waitingToLogicStop).m_size != 0;
}

// 0x18b568 CLifeProgression::RemoveLifeEventFromSpooling
void CLifeProgression::RemoveLifeEventFromSpooling(SpooledEntryID ID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CLifeEventList_int_ pEvent;
	// uint eventType;
  CAutoPtr_CLifeEventList_int_ pEvent;
  uint eventType = 0;

  pEvent.m_pPointer = nullptr;
  if (this->FindLifeEvent((int)(uint16_t)ID, pEvent, eventType)) {
    life_progression__UnrequestLifeEvent(pEvent.m_pPointer->v4Position, ID, LP_Floating(pEvent.m_pPointer));
    (pEvent.m_pPointer)->m_bRequestedSpooling = false;
  }
}
