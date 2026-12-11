// STATUS: PORTED untested: 0x26cd60 0x26cf70 (PS2 crashed every trial; reviewed against asm); out-of-bounds garbage-index trials skipped by the tester, user decision 2026-12-11
// bucket: auto   PS2 file: Projects/Driver4/Simulation/ResidentArea/residentArea.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/ResidentArea/residentArea.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"

// 0x26c2c0 ResidentAreaClass::ResidentAreaClass
ResidentAreaClass::ResidentAreaClass() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 result;
	m_changeStepFilter = 6;
	m_changeSpoolManagerNumberOfSpoolCentres = 0;
	for (int i = 0; i < 8; i++) {
		memset(&m_changeSpoolManagerSpoolCentrePosition[i], 0, sizeof(MAv2));
	}
	fuz_inline::init(m_changedEventAutoPtrList);
	m_dependantStepFilter = 0x1e;
	fuz_inline::init(m_residentAreaDependantDataList);
	for (int i = 0; i < 8; i++) {
		memset(&m_previousSpoolCentrePosition[i], 0, sizeof(MAv2));
	}
	for (int i = 0; i < 8; i++) {
		memset(&m_spoolCentreVelocity[i], 0, sizeof(MAv2));
	}
	for (int i = 0; i < 8; i++) {
		memset(&m_spoolCentrePositionChangeDirectionUnit[i], 0, sizeof(MAv2));
	}
	for (int i = 0; i < 8; i++) {
		memset(&m_previousSpoolCentrePosition[i], 0, sizeof(MAv2));
		memset(&m_spoolCentreVelocity[i], 0, sizeof(MAv2));
		m_spoolCentreSpeed[i] = 0.0f;
		m_spoolCentreReciprocalSpeed[i] = 0.0f;
		memset(&m_spoolCentrePositionChangeDirectionUnit[i], 0, sizeof(MAv2));
	}
}

// 0x26c440 ResidentAreaClass::residentAreaInitialise
void ResidentAreaClass::residentAreaInitialise() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 result;
	m_changeStepFilter = 6;
	m_dependantStepFilter = 0x1e;
	m_changeSpoolManagerNumberOfSpoolCentres = 0;
	for (int i = 0; i < 8; i++) {
		memset(&m_previousSpoolCentrePosition[i], 0, sizeof(MAv2));
		memset(&m_spoolCentreVelocity[i], 0, sizeof(MAv2));
		memset(&m_spoolCentrePositionChangeDirectionUnit[i], 0, sizeof(MAv2));
		m_spoolCentreSpeed[i] = 0.0f;
		m_spoolCentreReciprocalSpeed[i] = 0.0f;
	}
}

// 0x26c4c8 ResidentAreaClass::residentAreaResident
bool ResidentAreaClass::residentAreaResident(MAv2ref position, float radius, float residentAreaRadius) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int spoolManagerNumberOfSpoolCentres;
	// unsigned int spoolManagerSpoolCentreIndex;
	// struct CAutoPtr_SpoolCentre_int_ spoolCentreAutoPtr;
	// float actualResidentAreaRadius;
	// struct MAv2 spoolCentrePosition;
	// struct MAv2 spoolCentrePositionToPosition;
	// struct MAv2 result;
  void *this_00;
  unsigned int spoolManagerSpoolCentreIndex;
  CAutoPtr_SpoolCentre_int_ spoolCentreAutoPtr;
  unsigned int index;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  MAv2 spoolCentrePosition;
  
  this_00 = _7hamster_g_aSingletons[0x4b];
  index = 0;
  spoolManagerSpoolCentreIndex = ((SpoolManager *)(_7hamster_g_aSingletons[0x4b]))->SpoolManager::spoolManagerNumberOfSpoolCentres();
  if (spoolManagerSpoolCentreIndex != 0) {
    fVar6 = 0.0f;
    do {
      spoolCentreAutoPtr = ((SpoolManager *)(this_00))->SpoolManager::spoolManagerSpoolCentre(index);
      fVar4 = residentAreaRadius;
      if (residentAreaRadius == -1.0f) {
        residentAreaRadius = ((SpoolCentre *)(spoolCentreAutoPtr.m_pPointer))->SpoolCentre::GetSpoolRadius();
      }
      fVar5 = residentAreaRadius - radius;
      if ((fVar6 < fVar5) && (spoolCentrePosition = ((SpoolCentre *)(spoolCentreAutoPtr.m_pPointer))->SpoolCentre::GetSpoolCentre(), fVar2 = (position.m_Vector).v[1] - spoolCentrePosition.m_Vector.v[1], fVar3 = (position.m_Vector).v[0] - spoolCentrePosition.m_Vector.v[0], fVar3 * fVar3 + fVar2 * fVar2 < fVar5 * fVar5)) {
        return true;
      }
      index = index + 1;
      residentAreaRadius = fVar4;
    } while (index < spoolManagerSpoolCentreIndex);
  }
  return false;
}

// 0x26c618 ResidentAreaClass::residentAreaStep
void ResidentAreaClass::residentAreaStep(bool forceChangeStep) {
	// locals in the PS2 build (incl. inlined callees):
	// bool numberOfSpoolCentreChanged;
	// bool spoolCentrePositionsChanged;
	// unsigned int spoolManagerNumberOfSpoolCentres;
	// unsigned int spoolManagerSpoolCentreIndex;
	// struct CAutoPtr_SpoolCentre_int_ spoolCentreAutoPtr;
	// struct MAv2 spoolCentrePosition;
	// struct MAv2 spoolCentrePositionChange;
	// struct MAv2 spoolCentrePositionMinusChangeSpoolCentrePosition;
	// struct MAv2 result;
  bool spoolCentrePositionsChanged;
  bool numberOfSpoolCentreChanged;
  void *this_00;
  float fVar2;
  float fVar3;
  unsigned int uVar4;
  uint uVar5;
  CAutoPtr_SpoolCentre_int_ spoolCentreAutoPtr;
  MAv2 *pMVar6;
  float *pfVar7;
  unsigned int index;
  float fVar8;
  float fVar9;
  float x41e_y;
  MAv2 spoolCentrePosition;
  
  this_00 = _7hamster_g_aSingletons[ESingletonType_SpoolManager];
  spoolCentrePositionsChanged = false;
  numberOfSpoolCentreChanged = false;
  uVar4 = ((SpoolManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolManager]))->spoolManagerNumberOfSpoolCentres();
  uVar5 = this->m_changeStepFilter + 1;
  this->m_changeStepFilter = uVar5;
  if ((5 < uVar5) || (forceChangeStep)) {
    if (uVar4 == this->m_changeSpoolManagerNumberOfSpoolCentres) {
      index = 0;
      if (uVar4 != 0) {
        fVar2 = 20.0f;
        pMVar6 = this->m_previousSpoolCentrePosition;
        pfVar7 = this->m_spoolCentreReciprocalSpeed;
        fVar3 = 64.0f;
        do {
          spoolCentreAutoPtr = ((SpoolManager *)(this_00))->spoolManagerSpoolCentre(index);
          spoolCentrePosition = ((SpoolCentre *)(spoolCentreAutoPtr.m_pPointer))->SpoolCentre::GetSpoolCentre();
          *(ulong *)pMVar6[8].m_Vector.v =
               CONCAT44((spoolCentrePosition.m_Vector.v[1] - (pMVar6->m_Vector).v[1]) * fVar2, (spoolCentrePosition.m_Vector.v[0] - (pMVar6->m_Vector).v[0]) * fVar2);
          fVar8 = pMVar6[8].m_Vector.v[0];
          fVar9 = pMVar6[8].m_Vector.v[1];
          pfVar7[-8] = 0.0f;
          fVar8 = fVar8 * fVar8 + fVar9 * fVar9;
          *pfVar7 = 0.0f;
          if (1e-05f <= fVar8) {
            fVar8 = SQRT(fVar8);
            pfVar7[-8] = fVar8;
            if (1e-05f <= fVar8) {
              fVar8 = 1.0f / fVar8;
              *pfVar7 = fVar8;
              *(ulong *)pMVar6[0x18].m_Vector.v =
                   CONCAT44(pMVar6[8].m_Vector.v[1] * fVar8,pMVar6[8].m_Vector.v[0] * fVar8);
            }
          }
          fVar9 = ((SpoolCentre *)(spoolCentreAutoPtr.m_pPointer))->GetSpoolRadius();
          fVar8 = spoolCentrePosition.m_Vector.v[0] - pMVar6[-0x41e].m_Vector.v[0];
          x41e_y = spoolCentrePosition.m_Vector.v[1] - pMVar6[-0x41e].m_Vector.v[1];
          if ((fVar3 < fVar8 * fVar8 + x41e_y * x41e_y) || (8.0f < ABS(fVar9 - pfVar7[-0x854]))) {
            spoolCentrePositionsChanged = true;
          }
          index = index + 1;
          pfVar7 = pfVar7 + 1;
          *(ulong *)(pMVar6->m_Vector).v =
               CONCAT44(spoolCentrePosition.m_Vector.v[1],spoolCentrePosition.m_Vector.v[0]);
          pMVar6 = pMVar6 + 1;
        } while (index < uVar4);
      }
    }
    else {
      numberOfSpoolCentreChanged = true;
    }
    if ((spoolCentrePositionsChanged) || (numberOfSpoolCentreChanged)) {
      this->residentAreaResidentAreaChangedStep(numberOfSpoolCentreChanged);
      this->m_changeStepFilter = 0;
    }
    else {
      this->m_changeStepFilter = 0;
    }
    uVar4 = this->m_dependantStepFilter;
  }
  else {
    uVar4 = this->m_dependantStepFilter;
  }
  this->m_dependantStepFilter = uVar4 + 1;
  if (uVar4 + 1 < 0x1e) {
    if (spoolCentrePositionsChanged) {
      this->m_dependantStepFilter = 0;
      return;
    }
    if (!numberOfSpoolCentreChanged) {
      return;
    }
  }
  if (spoolCentrePositionsChanged) {
    this->m_dependantStepFilter = 0;
  }
  else if (numberOfSpoolCentreChanged) {
    this->m_dependantStepFilter = 0;
  }
  else {
    this->residentAreaCheckDependantsStep();
    this->m_dependantStepFilter = 0;
  }
  return;
}

// 0x26c8f0 ResidentAreaClass::residentAreaResidentAreaChangedStep
void ResidentAreaClass::residentAreaResidentAreaChangedStep(bool numberOfSpoolCentreChanged) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int spoolManagerNumberOfSpoolCentres;
	// unsigned int spoolManagerSpoolCentreIndex;
	// struct CAutoPtr_SpoolCentre_int_ spoolCentreAutoPtr;
	// struct MAv2 spoolCentrePosition;
	// struct MAv2 result;
	SpoolManager *spoolManager = (SpoolManager *)_7hamster_g_aSingletons[0x4b];
	unsigned int numberOfSpoolCentres = spoolManager->SpoolManager::spoolManagerNumberOfSpoolCentres();
	{
		// for_each(begin, end, residentAreaChangedEventAutoPtrListForEach): out-of-line call 0x3b5af8
		struct fixed_list_iterator_fuz__fixed_node_allocator_ResidentAreaChangedEventInterface___8_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ first, last;
		first.debug.ptr = m_changedEventAutoPtrList.m_end.next;
		last.debug.ptr = &m_changedEventAutoPtrList.m_end;
		void_____for_each_fuz__fixed_list_iterator_fuz__fixed_node_allocator_ResidentAreaChangedEventInterface____8__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_____void_____(first, last, residentAreaChangedEventAutoPtrListForEach);
	}
	m_changeSpoolManagerNumberOfSpoolCentres = numberOfSpoolCentres;
	for (unsigned int index = 0; index < numberOfSpoolCentres; index++) {
		CAutoPtr_SpoolCentre_int_ spoolCentre = spoolManager->SpoolManager::spoolManagerSpoolCentre(index);
		MAv2 spoolCentrePosition = spoolCentre.m_pPointer->SpoolCentre::GetSpoolCentre();
		m_changeSpoolManagerSpoolCentrePosition[index] = spoolCentrePosition;
		m_changeSpoolManagerSpoolCentreRadius[index] = spoolCentre.m_pPointer->SpoolCentre::GetSpoolRadius();
		if (numberOfSpoolCentreChanged) {
			memset(&m_previousSpoolCentrePosition[index], 0, sizeof(MAv2));
			memset(&m_spoolCentreVelocity[index], 0, sizeof(MAv2));
			memset(&m_spoolCentrePositionChangeDirectionUnit[index], 0, sizeof(MAv2));
			m_spoolCentreSpeed[index] = 0.0f;
			m_spoolCentreReciprocalSpeed[index] = 0.0f;
		}
	}
	residentAreaCheckDependantsStep();
}

// 0x26ca20 ResidentAreaClass::residentAreaCheckDependantsStep
void ResidentAreaClass::residentAreaCheckDependantsStep() {
	// locals in the PS2 build (incl. inlined callees):
	// bool callBackCalled;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_ResidentAreaDependantDataClass_256_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ dependantDataListIterator;
	using Node = fuz_inline::node_t<decltype(m_residentAreaDependantDataList)>;
	unsigned int numberOfSpoolCentres = ((SpoolManager *)_7hamster_g_aSingletons[0x4b])->SpoolManager::spoolManagerNumberOfSpoolCentres();
	{
		// for_each(begin, end, InOrOut / Out): out-of-line call 0x3b5b58
		struct fixed_list_iterator_fuz__fixed_node_allocator_ResidentAreaDependantDataClass_256_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ first, last;
		first.debug.ptr = m_residentAreaDependantDataList.m_end.next;
		last.debug.ptr = &m_residentAreaDependantDataList.m_end;
		void_____for_each_fuz__fixed_list_iterator_fuz__fixed_node_allocator_ResidentAreaDependantDataClass__256__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_____void_____(first, last, numberOfSpoolCentres != 0 ? residentAreaDependantDataInOrOut : residentAreaDependantDataOut);
	}
	bool callBackCalled;
	do {
		callBackCalled = false;
		fixed_list_node_pointers *it = m_residentAreaDependantDataList.m_end.next;
		while (it != &m_residentAreaDependantDataList.m_end && !callBackCalled) {
			ResidentAreaDependantDataClass &data = fuz_inline::value<Node>(it);
			if (data.m_callBack == left) {
				data.m_callBack = Enum__9_9857__numberOf;
				data.m_residentAreaDependantEventAutoPtr->residentAreaDependantEventLeftResidentArea(data.m_residentAreaDependantAutoPtr);
				callBackCalled = true;
			} else if (data.m_callBack == entered) {
				data.m_callBack = Enum__9_9857__numberOf;
				data.m_residentAreaDependantEventAutoPtr->residentAreaDependantEventEnteredResidentArea(data.m_residentAreaDependantAutoPtr);
				callBackCalled = true;
			} else {
				it = it->next;
			}
		}
	} while (callBackCalled);
}

// 0x26cb30 ResidentAreaClass::residentAreaAddResidentAreaChangedEvent
void ResidentAreaClass::residentAreaAddResidentAreaChangedEvent(ResidentAreaChangedEventAutoPtrClass residentAreaChangedEventAutoPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_node_ResidentAreaChangedEventInterface___fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_ResidentAreaChangedEventInterface___fuz__fixed_list_node_pointers_ *to;
	// void *place;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  
  if ((this->m_changedEventAutoPtrList).m_allocator.m_size < 8) {
    pfVar1 = (this->m_changedEventAutoPtrList).m_allocator.m_next_free;
    if ((this->m_changedEventAutoPtrList).m_allocator.m_num_freed == 0) {
      pfVar1[1].prev = (fixed_list_node_pointers *)residentAreaChangedEventAutoPtr;
      (this->m_changedEventAutoPtrList).m_allocator.m_next_free =
           (fixed_list_node_pointers *)&pfVar1[1].next;
    }
    else {
      pfVar2 = ((this->m_changedEventAutoPtrList).m_allocator.m_next_free)->prev;
      pfVar1[1].prev = (fixed_list_node_pointers *)residentAreaChangedEventAutoPtr;
      (this->m_changedEventAutoPtrList).m_allocator.m_next_free = pfVar2;
      (this->m_changedEventAutoPtrList).m_allocator.m_num_freed =
           (this->m_changedEventAutoPtrList).m_allocator.m_num_freed - 1;
    }
    pfVar2 = (this->m_changedEventAutoPtrList).m_end.prev;
    (this->m_changedEventAutoPtrList).m_allocator.m_size =
         (this->m_changedEventAutoPtrList).m_allocator.m_size + 1;
    pfVar1->prev = pfVar2;
    pfVar1->next = &(this->m_changedEventAutoPtrList).m_end;
    ((this->m_changedEventAutoPtrList).m_end.prev)->next = pfVar1;
    (this->m_changedEventAutoPtrList).m_end.prev = pfVar1;
  }
  return;
}

// 0x26cba8 ResidentAreaClass::residentAreaAddResidentAreaDependant
void ResidentAreaClass::residentAreaAddResidentAreaDependant(ResidentAreaDependantAutoPtrClass residentAreaDependantAutoPtr, ResidentAreaDependantEventAutoPtrClass residentAreaDependantEventAutoPtr, float leaveResidentAreaRadius, float enterResidentAreaRadius, bool resident) {
	// locals in the PS2 build (incl. inlined callees):
	// ResidentAreaDependantAutoPtrClass residentAreaDependantAutoPtr;
	// ResidentAreaDependantEventAutoPtrClass residentAreaDependantEventAutoPtr;
	// float leaveResidentAreaRadius;
	// float enterResidentAreaRadius;
	// bool resident;
	// struct fixed_node_ResidentAreaDependantDataClass_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_ResidentAreaDependantDataClass_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	ResidentAreaDependantDataClass data;
	memset(&data, 0, sizeof(data));
	data.m_residentAreaDependantAutoPtr = residentAreaDependantAutoPtr;
	data.m_residentAreaDependantEventAutoPtr = residentAreaDependantEventAutoPtr;
	data.m_leaveResidentAreaRadius = leaveResidentAreaRadius;
	data.m_enterResidentAreaRadius = enterResidentAreaRadius;
	data.m_resident = resident;
	data.m_callBack = Enum__9_9857__numberOf;
	using Node = fuz_inline::node_t<decltype(m_residentAreaDependantDataList)>;
	if (m_residentAreaDependantDataList.m_allocator.m_size >= 0x100) {
		return;
	}
	fixed_list_node_pointers *node = m_residentAreaDependantDataList.m_allocator.m_next_free;
	if (m_residentAreaDependantDataList.m_allocator.m_num_freed == 0) {
		fuz_inline::value<Node>(node) = data;
		m_residentAreaDependantDataList.m_allocator.m_next_free = fuz_inline::links(fuz_inline::node_of<Node>(node) + 1);
	} else {
		fixed_list_node_pointers *nextFree = node->prev;
		fuz_inline::value<Node>(node) = data;
		m_residentAreaDependantDataList.m_allocator.m_next_free = nextFree;
		m_residentAreaDependantDataList.m_allocator.m_num_freed = m_residentAreaDependantDataList.m_allocator.m_num_freed - 1;
	}
	m_residentAreaDependantDataList.m_allocator.m_size = m_residentAreaDependantDataList.m_allocator.m_size + 1;
	node->prev = m_residentAreaDependantDataList.m_end.prev;
	node->next = &m_residentAreaDependantDataList.m_end;
	m_residentAreaDependantDataList.m_end.prev->next = node;
	m_residentAreaDependantDataList.m_end.prev = node;
}

// 0x26cc98 ResidentAreaClass::residentAreaRemoveResidentAreaDependant
void ResidentAreaClass::residentAreaRemoveResidentAreaDependant(ResidentAreaDependantAutoPtrClass residentAreaDependantAutoPtr, ResidentAreaDependantEventAutoPtrClass residentAreaDependantEventAutoPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// ResidentAreaDependantEventAutoPtrClass residentAreaDependantEventAutoPtr;
	// struct ResidentAreaRemoveResidentAreaDependantFindIfClass __pred;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_ResidentAreaDependantDataClass_256_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __first;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *prev2;
  fixed_list_node_pointers *next2;
  size_t sVar4;
  bool bVar5;
  fixed_list_iterator_fuz__fixed_node_allocator_ResidentAreaDependantDataClass_256_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___
  __first;
  
                    /* inlined from Z:/SDK/fuz/fuz/container/fixed_list.hpp */
                    /* inlined from
                       Z:/SDK/PS2/PS2DK/3.02f/usr/local/sce/ee/gcc/include/g++-2/stl_algo.h */
  for (pfVar1 = (this->m_residentAreaDependantDataList).m_end.next; pfVar1 != &(this->m_residentAreaDependantDataList).m_end; pfVar1 = pfVar1->next) {
    bVar5 = false;
    if (pfVar1[1].prev == (fixed_list_node_pointers *)residentAreaDependantAutoPtr) {
      bVar5 = pfVar1[1].next == (fixed_list_node_pointers *)residentAreaDependantEventAutoPtr;
    }
    if (bVar5) break;
  }
                    /* end of inlined section */
  if (pfVar1 != &(this->m_residentAreaDependantDataList).m_end) {
    prev2 = pfVar1->prev;
    next2 = pfVar1->next;
    prev2->next = next2;
    next2->prev = prev2;
    pfVar1->prev = (this->m_residentAreaDependantDataList).m_allocator.m_next_free;
    (this->m_residentAreaDependantDataList).m_allocator.m_next_free = pfVar1;
    sVar4 = (this->m_residentAreaDependantDataList).m_allocator.m_size;
    (this->m_residentAreaDependantDataList).m_allocator.m_num_freed =
         (this->m_residentAreaDependantDataList).m_allocator.m_num_freed + 1;
    (this->m_residentAreaDependantDataList).m_allocator.m_size = sVar4 - 1;
  }
  return;
}

// 0x26cd60 residentAreaDependantDataInOrOut
void residentAreaDependantDataInOrOut(struct ResidentAreaDependantDataClass &residentAreaDependantData) {
	ResidentAreaDependantAutoPtrClass dependant = residentAreaDependantData.m_residentAreaDependantAutoPtr;
	MAv2 position = dependant->residentAreaDependantPosition();
	ResidentAreaClass *residentArea = (ResidentAreaClass *)_7hamster_g_aSingletons[0x5d];
	float radius = dependant->residentAreaDependantRadius();
	float residentAreaRadius;
	if (residentAreaDependantData.m_resident == false) {
		residentAreaRadius = residentAreaDependantData.m_enterResidentAreaRadius;
	} else {
		residentAreaRadius = residentAreaDependantData.m_leaveResidentAreaRadius;
	}
	if (residentArea->ResidentAreaClass::residentAreaResident(position, radius, residentAreaRadius)) {
		if (residentAreaDependantData.m_resident == false) {
			residentAreaDependantData.m_callBack = entered;
		}
		residentAreaDependantData.m_resident = true;
	} else {
		if (residentAreaDependantData.m_resident != false) {
			residentAreaDependantData.m_callBack = left;
		}
		residentAreaDependantData.m_resident = false;
	}
}

// 0x26ce58 ResidentAreaClass::residentAreaRemoveResidentAreaChangedEvent
void ResidentAreaClass::residentAreaRemoveResidentAreaChangedEvent(ResidentAreaChangedEventAutoPtrClass residentAreaChangedEventAutoPtr) {
  ResidentAreaChangedEventAutoPtrClass apRStack_20 [4];
  
  apRStack_20[0] = residentAreaChangedEventAutoPtr;
  ((fuz__fixed_list_ResidentAreaChangedEventInterface____8__ri__fuz_container_failure_policy_ *)(&this->m_changedEventAutoPtrList))->fuz__fixed_list_ResidentAreaChangedEventInterface____8__ri__fuz_container_failure_policy_::remove((apRStack_20)[0]);
  return;
}

// 0x26ce88 ResidentAreaClass::residentAreaPrimarySpoolCentreVelocity
struct MAv2 ResidentAreaClass::residentAreaPrimarySpoolCentreVelocity() {
	unsigned int index = ((SpoolManager *)_7hamster_g_aSingletons[0x4b])->SpoolManager::spoolManagerPrimarySpoolCentreIndex();
	return m_spoolCentreVelocity[index];
}

// 0x26ced8 ResidentAreaClass::residentAreaPrimarySpoolCentreSpeed
float ResidentAreaClass::residentAreaPrimarySpoolCentreSpeed() {
  unsigned int spoolManagerPrimarySpoolCentreIndex2;
  
  spoolManagerPrimarySpoolCentreIndex2 = ((SpoolManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolManager]))->spoolManagerPrimarySpoolCentreIndex();
  return this->m_spoolCentreSpeed[spoolManagerPrimarySpoolCentreIndex2];
}

// 0x26cf10 ResidentAreaClass::residentAreaPrimarySpoolCentrePositionChangeDirectionUnit
struct MAv2 ResidentAreaClass::residentAreaPrimarySpoolCentrePositionChangeDirectionUnit() {
	unsigned int index = ((SpoolManager *)_7hamster_g_aSingletons[0x4b])->SpoolManager::spoolManagerPrimarySpoolCentreIndex();
	return m_spoolCentrePositionChangeDirectionUnit[index];
}

// 0x26cf60 residentAreaGetSingleton
ResidentAreaAutoPtrClass residentAreaGetSingleton() {
  return (ResidentAreaAutoPtrClass)(_7hamster_g_aSingletons[0x5d]);
}

// 0x26cf70 residentAreaNew
ResidentAreaAutoPtrClass residentAreaNew() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
  ResidentAreaClass *this_;
  
  this_ = (ResidentAreaClass *)(hamster__CreateObject(ESingletonType_residentArea));
  _7hamster_g_aSingletons[0x5d] = this_;
  ((ResidentAreaClass *)(this_))->ResidentAreaClass::residentAreaInitialise();
  return this_;
}

// 0x26cfb0 residentAreaDelete
void residentAreaDelete(ResidentAreaAutoPtrClass &residentAreaAutoPtr) {
  residentAreaAutoPtr = (ResidentAreaAutoPtrClass)0x0;
  void_hamster__DeleteSingletonObjectVar_ResidentAreaClass_(ESingletonType_residentArea);
  return;
}

// 0x26cfd0 residentAreaChangedEventAutoPtrListForEach
void residentAreaChangedEventAutoPtrListForEach(ResidentAreaChangedEventAutoPtrClass &residentAreaChangedEventAutoPtr) {
  ResidentAreaChangedEventAutoPtrClass pRVar1;
  
  pRVar1 = residentAreaChangedEventAutoPtr;
  if (pRVar1 != (ResidentAreaChangedEventAutoPtrClass)0x0) {
    (pRVar1)->residentAreaChangedEvent()
    ;
  }
  return;
}

// 0x26d008 residentAreaDependantDataOut
void residentAreaDependantDataOut(struct ResidentAreaDependantDataClass &residentAreaDependantData) {
  if (residentAreaDependantData.m_resident != false) {
    residentAreaDependantData.m_callBack = left;
  }
  residentAreaDependantData.m_resident = false;
  return;
}

