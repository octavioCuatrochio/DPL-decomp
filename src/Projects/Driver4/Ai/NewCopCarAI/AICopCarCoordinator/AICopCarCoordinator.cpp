// STATUS: PORTED untested: 0x11fee0(PS2 crashes on every random input) 0x11fff8(FAILs only on m_theTargetTrackingMacroPathFinder.m_HamsterRandom.m_state: the real callee 0x126728 seeds from the COP0 Count timer, see AISearchMacroPathFinder.cpp) 0x120558(every trial hits a PS2 FPU special value) | asm-reviewed line by line 2026-12-12: 0x11fee0 0x11fff8 0x120558(vadd -0 fix)
// bucket: manual   PS2 file: Projects/Driver4/Ai/NewCopCarAI/AICopCarCoordinator/AICopCarCoordinator.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/NewCopCarAI/AICopCarCoordinator/AICopCarCoordinator.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// ---- PC glue: typed views of the fuz::fixed_list nodes used here ----
typedef fixed_node_hamster__CAutoPtr_AICopCarAIClass_int__fuz__fixed_list_node_pointers_ PursuitNode;
typedef fixed_node_AICopCarCoordinatorCopStatusClass_fuz__fixed_list_node_pointers_ StatusNode;
typedef fixed_node_AICopCarCoordinatorClass__targetLocomotiveDataPacket_fuz__fixed_list_node_pointers_ PacketNode;
typedef fixed_node_AICopCarCoordinatorBehaviourClass_fuz__fixed_list_node_pointers_ BehaviourNode;
typedef fixed_node_AISearchPathFinderCellMapPortalClass_fuz__fixed_list_node_pointers_ PortalNode;
typedef fixed_list_hamster__CAutoPtr_AICopCarAIClass_int__5_ri__fuz_container_failure_policy_ PursuitList;
typedef fixed_list_AICopCarCoordinatorCopStatusClass_3_ri__fuz_container_failure_policy_ StatusList;

static inline PursuitNode *AsPursuit(fixed_list_node_pointers *p) { return static_cast<PursuitNode *>(p); }
static inline StatusNode *AsStatus(fixed_list_node_pointers *p) { return static_cast<StatusNode *>(p); }

// size_t counters are 32-bit on the PS2: keep the 32-bit wraparound.
static inline size_t Inc32(size_t v) { return (size_t)(uint32_t)((uint32_t)v + 1u); }
static inline size_t Dec32(size_t v) { return (size_t)(uint32_t)((uint32_t)v - 1u); }

static inline float Lane(const MAv4 &v, int i) { float f[4]; memcpy(f, &v.m_Vector, 16); return f[i]; }

// inlined HamsterRandomClass::asInt32
static inline int32 HamsterNext(HamsterRandomClass &r) {
	int idx = r.m_index;
	int n = (idx != 0) ? idx - 1 : 16;
	r.m_index = n;
	r.m_state[n] = (int)((uint32_t)r.m_state[n] + (uint32_t)r.m_state[(n + 5) % 17]);
	return r.m_state[r.m_index];
}
static inline float HamsterUnit(int32 v) { return (float)(uint32_t)v * 2.3283064e-10f; }

// inlined fixed_list<CAutoPtr<AICopCarAIClass>,5>::push_back
static void PursuitPushBack(PursuitList &pur, CAutoPtr_AICopCarAIClass_int_ cop) {
	fixed_list_node_pointers *p = pur.m_allocator.m_next_free;
	if (pur.m_allocator.m_num_freed != 0) {
		fixed_list_node_pointers *nf = pur.m_allocator.m_next_free->prev;
		AsPursuit(p)->value = cop;
		pur.m_allocator.m_next_free = nf;
		pur.m_allocator.m_num_freed = Dec32(pur.m_allocator.m_num_freed);
	} else {
		AsPursuit(p)->value = cop;
		pur.m_allocator.m_next_free = (fixed_list_node_pointers *)(AsPursuit(p) + 1);
	}
	fixed_list_node_pointers *last = pur.m_end.prev;
	pur.m_allocator.m_size = Inc32(pur.m_allocator.m_size);
	p->prev = last;
	p->next = &pur.m_end;
	pur.m_end.prev->next = p;
	pur.m_end.prev = p;
}

// Inlined in Update: give the front pursuit-convoy cop the behaviour, move it to the active list.
static void AssignFrontCop(AICopCarCoordinatorClass *self, AICopCarCoordinatorBehaviourClass &behaviour) {
	AICopCarCoordinatorCopStatusClass newCoordinatorCopStatus;   // runs the BehaviourScript ctor
	newCoordinatorCopStatus.m_theCopCar = AsPursuit(self->m_PursuitConvoyCopList.m_end.next)->value;
	newCoordinatorCopStatus.m_BehaviourStepIterator.debug.ptr =
		newCoordinatorCopStatus.m_theBehaviourScript.m_BehaviourStepList.m_end.next;
	newCoordinatorCopStatus.m_ui32GainTimer = 0;
	newCoordinatorCopStatus.m_ui32AtTimer = 0;
	newCoordinatorCopStatus.m_bOnFinalStep = false;
	newCoordinatorCopStatus.m_bSyncFlag = false;
	self->m_theBehaviourParser->ParseBehaviour(E_SAT_BEHIND_WITH, behaviour, newCoordinatorCopStatus.m_theBehaviourScript);
	// pop_front of the pursuit convoy list
	PursuitList &pur = self->m_PursuitConvoyCopList;
	fixed_list_node_pointers *front = pur.m_end.next;
	fixed_list_node_pointers *frontNext = front->next;
	front->prev = pur.m_allocator.m_next_free;
	pur.m_allocator.m_next_free = front;
	pur.m_allocator.m_num_freed = Inc32(pur.m_allocator.m_num_freed);
	pur.m_allocator.m_size = Dec32(pur.m_allocator.m_size);
	frontNext->prev = &pur.m_end;
	pur.m_end.next = frontNext;
	// push_back into the active list
	StatusList &act = self->m_ActiveBehaviourCopList;
	fixed_list_node_pointers *node = act.m_allocator.allocate(newCoordinatorCopStatus);
	node->next = &act.m_end;
	node->prev = act.m_end.prev;
	act.m_end.prev->next = node;
	act.m_end.prev = node;
	AICopCarCoordinatorCopStatusClass &cs = AsStatus(node)->value;
	fixed_list_node_pointers *first = cs.m_theBehaviourScript.m_BehaviourStepList.m_end.next;
	fixed_list_node_pointers *lastStep = cs.m_theBehaviourScript.m_BehaviourStepList.m_end.prev;
	cs.m_BehaviourStepIterator.debug.ptr = first;
	cs.m_bOnFinalStep = (first == lastStep);
	self->m_ui8SyncronisationCounter = self->m_ui8SyncronisationCounter + 1;
	// ~newCoordinatorCopStatus here
}

// Inlined in Update: every active cop goes back to the convoy list, then the active list is cleared.
static void AbortActiveBehaviours(AICopCarCoordinatorClass *self) {
	StatusList &act = self->m_ActiveBehaviourCopList;
	for (fixed_list_node_pointers *n = act.m_end.next; n != &act.m_end; n = n->next)
		PursuitPushBack(self->m_PursuitConvoyCopList, AsStatus(n)->value.m_theCopCar);
	uint32_t count = (uint32_t)act.m_allocator.m_size - 1u;
	if (count == 0xffffffffu) return;
	do {
		fixed_list_node_pointers *last = act.m_end.prev;
		count = count - 1u;
		fixed_list_node_pointers *prev = last->prev;
		AsStatus(last)->value.~AICopCarCoordinatorCopStatusClass();
		last->prev = act.m_allocator.m_next_free;
		act.m_allocator.m_next_free = last;
		act.m_allocator.m_num_freed = Inc32(act.m_allocator.m_num_freed);
		act.m_allocator.m_size = Dec32(act.m_allocator.m_size);
		prev->next = &act.m_end;
		act.m_end.prev = prev;
	} while (count != 0xffffffffu);
}

static void SetPacket(AICopControlPacketClass &pk, float dx, float dy, float dz, float tx, float ty, float tz,
                      MAreal heading, MAreal speed, uint8 height, MAreal thrust, MAreal steer, bool ram, bool newTarget) {
	pk.v3DesiredCopPosition.m_x = dx; pk.v3DesiredCopPosition.m_y = dy; pk.v3DesiredCopPosition.m_z = dz;
	pk.v3TargetPosition.m_x = tx; pk.v3TargetPosition.m_y = ty; pk.v3TargetPosition.m_z = tz;
	pk.rTargetHeading = heading;
	pk.rTargetSpeed = speed;
	pk.ui8TargetHeight = height;
	pk.rFollowingDistance = 0.0f;
	pk.rThrustOverride = thrust;
	pk.rSteerOverride = steer;
	pk.m_bRamAtEnd = ram;
	pk.bNewtarget = newTarget;
}

// 0x11fee0 AICopCarCoordinatorCopStatusClass::~AICopCarCoordinatorCopStatusClass
AICopCarCoordinatorCopStatusClass::~AICopCarCoordinatorCopStatusClass() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AICopCarCoordinatorBehaviourStepClass_6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;

  pfVar2 = &(this->m_theBehaviourScript).m_BehaviourStepList.m_end;
  (this->m_theCopCar).m_pPointer = nullptr;
  pfVar1 = (this->m_theBehaviourScript).m_BehaviourStepList.m_end.next;
                    /* inlined from Z:/SDK/fuz/fuz/container/memory_op.hpp */
  if (pfVar1 != pfVar2) {
    for (pfVar1 = pfVar1->next; pfVar1 != pfVar2; pfVar1 = pfVar1->next) {
    }
  }
  return;
}

// 0x11ff38 AICopCarCoordinatorClass::AICopCarCoordinatorClass
AICopCarCoordinatorClass::AICopCarCoordinatorClass() {
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;

  pfVar1 = &(this->m_ActiveBehaviourCopList).m_end;
  pfVar2 = &(this->m_PursuitConvoyCopList).m_end;
  pfVar3 = &(this->reactionTimeLocomotiveDataPacketList).m_end;
  (this->m_v3TargetLocation).m_x = 0.0f;
  (this->m_v3TargetLocation).m_y = 0.0f;
  (this->m_v3TargetLocation).m_z = 0.0f;
  (this->m_ActiveBehaviourCopList).m_allocator.m_num_freed = 0;
  (this->m_ActiveBehaviourCopList).m_allocator.m_size = 0;
  (this->m_PursuitConvoyCopList).m_allocator.m_num_freed = 0;
  (this->m_PursuitConvoyCopList).m_allocator.m_size = 0;
  (this->reactionTimeLocomotiveDataPacketList).m_allocator.m_num_freed = 0;
  (this->reactionTimeLocomotiveDataPacketList).m_allocator.m_size = 0;
  (this->m_theCurrentTargetCellMapState).m_PositionVector.m_s = 0.0f;
  (this->m_theCurrentTargetCellMapState).m_PositionVector.m_t = 0.0f;
  (this->m_theCurrentTargetCellMapState).m_CellMapCoords.m_s = 0;
  (this->m_theCurrentTargetCellMapState).m_CellMapCoords.m_t = 0;
  (this->m_ActiveBehaviourCopList).m_end.prev = pfVar1;
  (this->m_PursuitConvoyCopList).m_allocator.m_next_free =
       (fixed_list_node_pointers *)&this->m_PursuitConvoyCopList;
  (this->m_PursuitConvoyCopList).m_end.prev = pfVar2;
  (this->reactionTimeLocomotiveDataPacketList).m_end.prev = pfVar3;
  (this->m_theCurrentTargetCellMapState).m_ui8PortalIndex = 0xff;
  (this->m_ActiveBehaviourCopList).m_end.next = pfVar1;
  (this->m_PursuitConvoyCopList).m_end.next = pfVar2;
  (this->reactionTimeLocomotiveDataPacketList).m_end.next = pfVar3;
  (this->reactionTimeLocomotiveDataPacketList).m_allocator.m_next_free =
       (fixed_list_node_pointers *)&this->reactionTimeLocomotiveDataPacketList;
  (this->m_ActiveBehaviourCopList).m_allocator.m_next_free =
       (fixed_list_node_pointers *)&this->m_ActiveBehaviourCopList;
  // PS2: the AISearchMacroPathFinderClass ctor (0x124328) of m_theTargetTrackingMacroPathFinder is called here;
  // C++ constructs that member before this body, so a placement new here ran it twice (double seed/asInt32).
  ((HamsterRandomClass *)(&this->m_HamsterRandom))->seed(0x1e22b);
}

// 0x11fff8 AICopCarCoordinatorClass::Initialise
void AICopCarCoordinatorClass::Initialise(struct AICopCarCoordinatorBehaviourParserClass &inBehaviourParser, struct AISearchPathFinderCellMapClass &inAISearchMacroPathFinderCellMap, struct AISearchPathFinderCellMapPortalListClass &inPortalListPointer, struct AICopCarCoordinatorSatelliteLibraryClass &inSatelliteLibrary, struct FixedSizeAllocator_AISearchAStarClass_AISearchPathFinderCellMapClass_AISearchPathFinderStateClass___Node_ &inPathFinderMemory, struct CAutoPtr_AIChaseTargetClass_int_ inChaseTargetPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 v4TargetPosition;
	// struct AIVector3FloatClass v3TargetPosition;
	// MAreal rTargetHeading;
	// struct targetLocomotiveDataPacket initialiserTargetLocomotiveDataPacket;
	// MAreal result;
	// MAv4ref inTargetHeadingVector;
	// MAreal inTargetHeading;
	// int32 count;
	m_theBehaviourParser = &inBehaviourParser;
	m_rCopAggression = 0.0f;
	m_rCopObstruction = 0.0f;
	m_rCopPower = 0.0f;
	m_rCopRisk = 0.0f;
	m_ui8SyncronisationCounter = 0;
	m_ui8NumCops = 0;
	m_ui16ChaseDuration = 0;
	m_ui8TargetStateArrayIndexHint = 0;
	m_theChaseTargetPtr.m_pPointer = inChaseTargetPtr.m_pPointer;
	m_theSatelliteLibrary = &inSatelliteLibrary;
	m_thePortalListPointer = &inPortalListPointer;
	m_theAISearchMacroPathFinderCellMap = &inAISearchMacroPathFinderCellMap;
	m_theTargetTrackingMacroPathFinder.Initialise(inAISearchMacroPathFinderCellMap, inPathFinderMemory);
	MAv4 v4TargetPosition = m_theChaseTargetPtr.m_pPointer->GetTargetPosition();
	AIVector3FloatClass v3TargetPosition;
	v3TargetPosition.m_x = Lane(v4TargetPosition, 0);
	v3TargetPosition.m_y = Lane(v4TargetPosition, 1);
	v3TargetPosition.m_z = Lane(v4TargetPosition, 2);
	MAreal rTargetHeading = m_theChaseTargetPtr.m_pPointer->GetTargetHeading();
	distanceToNextCrumbDrop = 7.5f;
	m_ui8currentPortalIndex = 0xff;
	AISearchPathFinderStateClass state = m_theAISearchMacroPathFinderCellMap->GenerateState(
		v3TargetPosition, 7, rTargetHeading, m_ui8TargetStateArrayIndexHint, 0);
	m_theCurrentTargetCellMapState = state;
	MAreal rTargetSpeed = m_theChaseTargetPtr.m_pPointer->GetTargetSpeed();
	MAv4 headingVector = m_theChaseTargetPtr.m_pPointer->GetTargetHeadingVector();
	MAv4 velocity = m_theChaseTargetPtr.m_pPointer->GetTargetVelocity();
	targetLocomotiveDataPacket initialiserTargetLocomotiveDataPacket;
	memset(&initialiserTargetLocomotiveDataPacket, 0, sizeof(initialiserTargetLocomotiveDataPacket));
	initialiserTargetLocomotiveDataPacket.m_mav4TargetPosition = v4TargetPosition;
	initialiserTargetLocomotiveDataPacket.m_mav4TargetHeadingVector = headingVector;
	initialiserTargetLocomotiveDataPacket.m_mav4TargetVelocity = velocity;
	initialiserTargetLocomotiveDataPacket.m_rTargetHeading = rTargetHeading;
	initialiserTargetLocomotiveDataPacket.m_rTargetSpeed = rTargetSpeed;
	for (int count = 29; count != -1; count--)
		reactionTimeLocomotiveDataPacketList.push_back(initialiserTargetLocomotiveDataPacket);
}

// 0x120198 AICopCarCoordinatorClass::~AICopCarCoordinatorClass
AICopCarCoordinatorClass::~AICopCarCoordinatorClass() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AICopCarCoordinatorClass__targetLocomotiveDataPacket_30_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_AICopCarAIClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AICopCarCoordinatorCopStatusClass_3_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ to;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AICopCarCoordinatorCopStatusClass_3_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;

  this->UnregisterAllCops();
  pfVar1 = (this->reactionTimeLocomotiveDataPacketList).m_end.next;
  pfVar2 = &(this->reactionTimeLocomotiveDataPacketList).m_end;
                    /* inlined from Z:/SDK/fuz/fuz/container/memory_op.hpp */
  (this->m_theChaseTargetPtr).m_pPointer = nullptr;
  if (pfVar1 != pfVar2) {
    for (pfVar1 = pfVar1->next; pfVar1 != pfVar2; pfVar1 = pfVar1->next) {
    }
  }
  pfVar1 = (this->m_PursuitConvoyCopList).m_end.next;
  pfVar3 = &(this->m_PursuitConvoyCopList).m_end;
  pfVar2 = (this->m_ActiveBehaviourCopList).m_end.next;
  if (pfVar1 != pfVar3) {
    for (pfVar1 = pfVar1->next; pfVar1 != pfVar3; pfVar1 = pfVar1->next) {
    }
  }
  while (pfVar2 != &(this->m_ActiveBehaviourCopList).m_end) {
    pfVar1 = pfVar2->next;
    AsStatus(pfVar2)->value.~AICopCarCoordinatorCopStatusClass();
    pfVar2 = pfVar1;
  }
                    /* end of inlined section */
  return;
}

// 0x120288 AICopCarCoordinatorClass::RegisterCop
bool AICopCarCoordinatorClass::RegisterCop(struct CAutoPtr_AICopCarAIClass_int_ copCarAIPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_node_hamster__CAutoPtr_AICopCarAIClass_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_hamster__CAutoPtr_AICopCarAIClass_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
	// struct AICopCarCoordinatorClass *inCorrespondingCopCarCoordinatorPtr;
	if (!(m_ui8NumCops < 5) || copCarAIPtr.m_pPointer == nullptr) return false;
	PursuitPushBack(m_PursuitConvoyCopList, copCarAIPtr);
	copCarAIPtr.m_pPointer->m_theCorrespondingCopCarCoordinatorPtr = this;
	m_ui8NumCops = m_ui8NumCops + 1;
	return true;
}

// 0x120328 AICopCarCoordinatorClass::UnregisterCop
bool AICopCarCoordinatorClass::UnregisterCop(struct CAutoPtr_AICopCarAIClass_int_ copCarAIPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// bool copFound;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AICopCarCoordinatorCopStatusClass_3_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_AICopCarAIClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ j;
	bool copFound = false;
	fixed_list_node_pointers *end = &m_ActiveBehaviourCopList.m_end;
	for (fixed_list_node_pointers *i = m_ActiveBehaviourCopList.m_end.next; i != end; i = i->next) {
		if (AsStatus(i)->value.m_theCopCar.m_pPointer != copCarAIPtr.m_pPointer) continue;
		fixed_list_node_pointers *prev = i->prev;
		fixed_list_node_pointers *next = i->next;
		prev->next = next;
		next->prev = prev;
		AsStatus(i)->value.~AICopCarCoordinatorCopStatusClass();
		copFound = true;
		i->prev = m_ActiveBehaviourCopList.m_allocator.m_next_free;
		m_ActiveBehaviourCopList.m_allocator.m_next_free = i;
		m_ActiveBehaviourCopList.m_allocator.m_num_freed = Inc32(m_ActiveBehaviourCopList.m_allocator.m_num_freed);
		m_ActiveBehaviourCopList.m_allocator.m_size = Dec32(m_ActiveBehaviourCopList.m_allocator.m_size);
	}
	if (!copFound) {
		end = &m_PursuitConvoyCopList.m_end;
		for (fixed_list_node_pointers *j = m_PursuitConvoyCopList.m_end.next; j != end; j = j->next) {
			if (AsPursuit(j)->value.m_pPointer != copCarAIPtr.m_pPointer) continue;
			fixed_list_node_pointers *prev = j->prev;
			copFound = true;
			fixed_list_node_pointers *next = j->next;
			prev->next = next;
			next->prev = prev;
			j->prev = m_PursuitConvoyCopList.m_allocator.m_next_free;
			m_PursuitConvoyCopList.m_allocator.m_next_free = j;
			m_PursuitConvoyCopList.m_allocator.m_num_freed = Inc32(m_PursuitConvoyCopList.m_allocator.m_num_freed);
			m_PursuitConvoyCopList.m_allocator.m_size = Dec32(m_PursuitConvoyCopList.m_allocator.m_size);
		}
		if (!copFound) return false;
	}
	m_ui8NumCops = m_ui8NumCops - 1;
	return true;
}

// 0x120460 AICopCarCoordinatorClass::UnregisterAllCops
bool AICopCarCoordinatorClass::UnregisterAllCops() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AICopCarCoordinatorCopStatusClass_3_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_AICopCarAIClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ j;
	fixed_list_node_pointers *end = &m_ActiveBehaviourCopList.m_end;
	for (fixed_list_node_pointers *i = m_ActiveBehaviourCopList.m_end.next; i != end; i = i->next) {
		AsStatus(i)->value.m_theCopCar.m_pPointer->Reset();
		fixed_list_node_pointers *prev = i->prev;
		fixed_list_node_pointers *next = i->next;
		prev->next = next;
		next->prev = prev;
		AsStatus(i)->value.~AICopCarCoordinatorCopStatusClass();
		i->prev = m_ActiveBehaviourCopList.m_allocator.m_next_free;
		m_ActiveBehaviourCopList.m_allocator.m_next_free = i;
		m_ActiveBehaviourCopList.m_allocator.m_num_freed = Inc32(m_ActiveBehaviourCopList.m_allocator.m_num_freed);
		m_ActiveBehaviourCopList.m_allocator.m_size = Dec32(m_ActiveBehaviourCopList.m_allocator.m_size);
	}
	end = &m_PursuitConvoyCopList.m_end;
	for (fixed_list_node_pointers *j = m_PursuitConvoyCopList.m_end.next; j != end; j = j->next) {
		CAutoPtr_AIChaseTargetClass_int_ none;
		none.m_pPointer = nullptr;
		AsPursuit(j)->value.m_pPointer->SetChaseTargetPtr(none);
		fixed_list_node_pointers *prev = j->prev;
		fixed_list_node_pointers *next = j->next;
		prev->next = next;
		next->prev = prev;
		j->prev = m_PursuitConvoyCopList.m_allocator.m_next_free;
		m_PursuitConvoyCopList.m_allocator.m_next_free = j;
		m_PursuitConvoyCopList.m_allocator.m_num_freed = Inc32(m_PursuitConvoyCopList.m_allocator.m_num_freed);
		m_PursuitConvoyCopList.m_allocator.m_size = Dec32(m_PursuitConvoyCopList.m_allocator.m_size);
	}
	m_ui8NumCops = 0;
	return true;
}

// 0x120558 AICopCarCoordinatorClass::Update
void AICopCarCoordinatorClass::Update() {
	// locals in the PS2 build (incl. inlined callees):
	// struct targetLocomotiveDataPacket oldTargetLocomotiveData;
	// struct MAv4 mav4TargetPosition;
	// struct AIVector3FloatClass v3TargetPosition;
	// MAreal rTargetHeading;
	// MAreal rAbsTargetSpeed;
	// struct MAv4 mav4TargetHeadingVector;
	// struct targetLocomotiveDataPacket newTargetLocomotiveData;
	// TargetTypeEnum eTargetType;
	// bool ramTarget;
	// bool stopNear;
	// bool ramMovingTarget;
	// bool newBehaviour;
	// struct AIVector2FloatClass satelliteOffsetVector;
	// struct AIVector3FloatClass v3SatelliteOffsetVector;
	// struct AIVector3FloatClass pixieChaseDistanceOffsetVector;
	// struct AIVector3FloatClass targetHeadingRelativeTargetOffsetVector;
	// struct AIVector3FloatClass unitVectorInTargetHeadingDirection;
	// struct AIVector3FloatClass v3AbsoluteTargetOffsetVector;
	// struct AIVector3FloatClass v3SansPixieTargetOffsetVector;
	// bool newTarget;
	// struct fixed_list_node_pointers *new_front;
	// struct fixed_list_node_pointers *p;
	// MAreal dummy;
	// float x;
	// float y;
	// float z;
	// MAreal result;
	// MAv4ref inTargetPosition;
	// MAv4ref inTargetHeadingVector;
	// uint8 convoyHeadCount;
	// bool convoyIntact;
	// MAreal nearestPursuersNotAtDistanceSquared;
	// bool waitForMates;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_AICopCarAIClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// MAreal probabilityTestValueA;
	// MAreal probabilityTestValueB;
	// float strategyScoresArray[10];
	// MAreal totalStrategyScores;
	// AICopCarCoordinatorBehaviourStrategyEnum currentStrategyEnum;
	// MAreal strategySelectorValue;
	// struct fixed_list_AICopCarCoordinatorBehaviourClass_3_ri__fuz_container_failure_policy_ outBehaviourList;
	// uint8 strategyTypeAsInt;
	// MAreal aggressionScore;
	// MAreal obstructionScore;
	// MAreal riskScore;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AICopCarCoordinatorBehaviourClass_3_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct AICopCarCoordinatorCopStatusClass newCoordinatorCopStatus;
	// struct fixed_list_node_pointers *new_node;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AICopCarCoordinatorBehaviourClass_3_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct AICopCarCoordinatorBehaviourStrategyClass theBehaviourStrategyClass;
	// uint8 currentStrategyMember;
	// ChaseCarPosEnum eChaseCarPos;
	// bool needToAbort;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AICopCarCoordinatorCopStatusClass_3_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ j;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AICopCarCoordinatorCopStatusClass_3_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ k;
	// struct fixed_node_hamster__CAutoPtr_AICopCarAIClass_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_hamster__CAutoPtr_AICopCarAIClass_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AICopCarCoordinatorCopStatusClass_3_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// ECopStatus currentCopStatus;
	// struct fixed_list_node_pointers *ptrs;
	// MAreal x;
	// float result;
	// int128_t vec1;
	// MAreal inTargetHeading;
	// struct AIVector3FloatClass currentTargetPosition;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_AICopCarAIClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ firstCopNotAtIter;
	// struct MAv3 chaseCarPosition;
	// struct AIVector3FloatClass v3ChaseCarPosition;
	// MAreal thrustOverride;
	// MAreal inThrustOverride;
	// struct MAv4 chaseCarPosition;
	// MAreal chaseCarToTargetDistanceSquared;
	// MAreal cosAngleBetweenTargetHeadingAndTargetToPursuerVector;
	// MAreal diffHeading;
	// struct AIVector3FloatClass milesAway;
	// struct CAutoPtr_AIChasePursuerClass_int_ pPursuer;
	// struct MAv4 pursuerPosition;
	// struct AIVector3FloatClass v3PursuerPosition;
	// struct AIVector3FloatClass v3PursuerPositionToCurrentTargetPosition;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
	// struct fixed_list_node_pointers *at_prev;
	if (m_ui16LastCopCountdown != 0) m_ui16LastCopCountdown = m_ui16LastCopCountdown - 1;
	if (m_ui16ChaseDuration < 0x5460) m_ui16ChaseDuration = m_ui16ChaseDuration + 1;

	// pop_front of the reaction-time packet list (the oldest packet is the one we react to)
	fixed_list_node_pointers *front = reactionTimeLocomotiveDataPacketList.m_end.next;
	targetLocomotiveDataPacket oldTargetLocomotiveData;
	memcpy(&oldTargetLocomotiveData, &static_cast<PacketNode *>(front)->value, sizeof(oldTargetLocomotiveData));
	front->prev = reactionTimeLocomotiveDataPacketList.m_allocator.m_next_free;
	fixed_list_node_pointers *frontNext = front->next;
	reactionTimeLocomotiveDataPacketList.m_allocator.m_next_free = front;
	reactionTimeLocomotiveDataPacketList.m_allocator.m_num_freed = Inc32(reactionTimeLocomotiveDataPacketList.m_allocator.m_num_freed);
	reactionTimeLocomotiveDataPacketList.m_allocator.m_size = Dec32(reactionTimeLocomotiveDataPacketList.m_allocator.m_size);
	frontNext->prev = &reactionTimeLocomotiveDataPacketList.m_end;
	reactionTimeLocomotiveDataPacketList.m_end.next = frontNext;

	float oldPos[4], oldHead[4], oldVel[4];
	memcpy(oldPos, &oldTargetLocomotiveData.m_mav4TargetPosition.m_Vector, 16);
	memcpy(oldHead, &oldTargetLocomotiveData.m_mav4TargetHeadingVector.m_Vector, 16);
	memcpy(oldVel, &oldTargetLocomotiveData.m_mav4TargetVelocity.m_Vector, 16);
	float mav4TargetPosition[4], mav4TargetHeadingVector[4];
	for (int l = 0; l < 4; l++) {
		mav4TargetPosition[l] = oldPos[l] + oldVel[l] * 0.25f;
		mav4TargetHeadingVector[l] = oldHead[l];
	}
	float dot = ((oldVel[0] * oldHead[0] + oldVel[1] * oldHead[1]) + oldVel[2] * oldHead[2]) + oldVel[3] * oldHead[3];
	MAreal rTargetSpeed = oldTargetLocomotiveData.m_rTargetSpeed;
	MAreal rAbsTargetSpeed = __builtin_fabsf(rTargetSpeed);
	MAreal rTargetHeading = oldTargetLocomotiveData.m_rTargetHeading;
	AIVector3FloatClass v3TargetPosition;
	v3TargetPosition.m_x = mav4TargetPosition[0];
	v3TargetPosition.m_y = mav4TargetPosition[1];
	v3TargetPosition.m_z = mav4TargetPosition[2];
	if (dot < 0.0f)
		for (int l = 0; l < 4; l++) mav4TargetHeadingVector[l] = mav4TargetHeadingVector[l] * -1.0f;
	if (!(rTargetSpeed == 0.0f)) UpdateTargetCellMapState(v3TargetPosition, rTargetHeading);

	// newest packet goes to the back
	{
		MAreal newHeading = m_theChaseTargetPtr.m_pPointer->GetTargetHeading();
		MAreal newSpeed = m_theChaseTargetPtr.m_pPointer->GetTargetSpeed();
		MAv4 newPos = m_theChaseTargetPtr.m_pPointer->GetTargetPosition();
		MAv4 newHeadVec = m_theChaseTargetPtr.m_pPointer->GetTargetHeadingVector();
		MAv4 newVel = m_theChaseTargetPtr.m_pPointer->GetTargetVelocity();
		targetLocomotiveDataPacket newTargetLocomotiveData;
		memset(&newTargetLocomotiveData, 0, sizeof(newTargetLocomotiveData));
		newTargetLocomotiveData.m_mav4TargetPosition = newPos;
		newTargetLocomotiveData.m_mav4TargetHeadingVector = newHeadVec;
		newTargetLocomotiveData.m_mav4TargetVelocity = newVel;
		newTargetLocomotiveData.m_rTargetHeading = newHeading;
		newTargetLocomotiveData.m_rTargetSpeed = newSpeed;
		reactionTimeLocomotiveDataPacketList.push_back(newTargetLocomotiveData);
	}
	// (the PS2 code really calls it a second time)
	if (!(rTargetSpeed == 0.0f)) UpdateTargetCellMapState(v3TargetPosition, rTargetHeading);

	// ---- what does the target ask for? ----
	AIChaseTargetClass *target = m_theChaseTargetPtr.m_pPointer;
	int ramTarget = 0, stopNear = 0, ramMovingTarget = 0;
	int eTargetType = (int)target->eTargetType;
	bool movingTargetRules = false;
	if (eTargetType == 1) {
		movingTargetRules = true;
	} else if (eTargetType < 2) {
		if (eTargetType == 0) {
			bool mobile = false;
			if (target->m_piTargetCharacter.m_pPointer->GetVehicle__c().m_pPointer != nullptr) {
				IVehicle *vehicle = m_theChaseTargetPtr.m_pPointer->m_piTargetCharacter.m_pPointer->GetVehicle__c().m_pPointer;
				mobile = !vehicle->IsImmobilised();
			}
			target = m_theChaseTargetPtr.m_pPointer;
			if (!mobile) {
				if ((target->m_ui8BehaviourFlags >> 2) & 1) ramTarget = 1;
				else stopNear = 1;
			} else {
				movingTargetRules = true;
			}
		}
	} else if (eTargetType == 2) {
		uint8 f = target->m_ui8BehaviourFlags;
		if ((f & 1) == 0 || ((f >> 1) & 1) != 0) ramTarget = 1;
		else stopNear = 1;
	}
	if (movingTargetRules) {
		if (10.0f < rAbsTargetSpeed) {
			ramMovingTarget = ((target->m_ui8BehaviourFlags >> 4) & 1) ? 1 : 0;
		} else if ((target->m_ui8BehaviourFlags >> 3) & 1) {
			ramTarget = 1;
		} else if (4.0f < rAbsTargetSpeed) {
			ramTarget = 1;
		} else {
			stopNear = 1;
		}
	}
	uint8 flags = target->m_ui8BehaviourFlags;
	if ((flags >> 6) & 1) {
		stopNear = 0;
		ramTarget = 1;
	}

	int newBehaviour = 0;
	fixed_list_node_pointers *activeEnd = &m_ActiveBehaviourCopList.m_end;
	fixed_list_node_pointers *convoyEnd = &m_PursuitConvoyCopList.m_end;

	if (m_ActiveBehaviourCopList.m_allocator.m_size == 0) {
		// ---- no behaviour running: maybe start one ----
		uint8 convoyHeadCount = 0;
		bool convoyIntact = true;
		float nearestPursuersNotAtDistanceSquared = 999999.0f;
		bool waitForMates = false;
		for (fixed_list_node_pointers *i = m_PursuitConvoyCopList.m_end.next; i != convoyEnd; i = i->next) {
			if (AsPursuit(i)->value.m_pPointer->GetStatus() == COP_STATUS_AT_TARGET) {
				if (convoyIntact) convoyHeadCount = convoyHeadCount + 1;
			} else {
				MAv4 pp = AsPursuit(i)->value.m_pPointer->GetChasePursuerPtr().m_pPointer->GetPursuerPosition();
				float d[4];
				for (int l = 0; l < 4; l++) d[l] = mav4TargetPosition[l] - Lane(pp, l);
				float dist2 = ((d[0] * d[0] + d[1] * d[1]) + d[2] * d[2]) + d[3] * d[3];
				if (dist2 < nearestPursuersNotAtDistanceSquared) nearestPursuersNotAtDistanceSquared = dist2;
				convoyIntact = false;
			}
		}
		if (convoyHeadCount < m_ui8NumCops && convoyHeadCount < 3 && nearestPursuersNotAtDistanceSquared < 2500.0f)
			waitForMates = true;

		bool doRam;
		if (!waitForMates && (int8)convoyHeadCount > 0 &&
		    ((m_theChaseTargetPtr.m_pPointer->m_ui8BehaviourFlags >> 5) & 1) && !ramTarget && !stopNear) {
			doRam = (ramMovingTarget != 0);
			if (!doRam) {
				float felony = (m_rTargetFelony - 0.2f) * 1.25f;
				float probabilityTestValueA = HamsterUnit(HamsterNext(m_HamsterRandom));
				float felony5 = (((felony * felony) * felony) * felony) * felony;
				if (probabilityTestValueA < felony5) {
					// PS2: entries after an early break stay uninitialised stack memory
					float strategyScoresArray[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
					float totalStrategyScores = 0.0f;
					uint8 strategyTypeAsInt = 0;
					do {
						uint8 cur = strategyTypeAsInt;
						AICopCarCoordinatorBehaviourStrategyEnum e = (AICopCarCoordinatorBehaviourStrategyEnum)cur;
						if (convoyHeadCount < m_theBehaviourParser->m_TheBehaviourStrategyLibrary.GetBehaviourStrategy(e).m_ui8NumParticipants)
							break;
						float aggressionScore = 1.0f - __builtin_fabsf(m_theBehaviourParser->m_TheBehaviourStrategyLibrary.GetBehaviourStrategy(e).m_rAggressionRating - m_rCopAggression);
						float obstructionScore = 1.0f - __builtin_fabsf(m_theBehaviourParser->m_TheBehaviourStrategyLibrary.GetBehaviourStrategy(e).m_rObstructionRating - m_rCopObstruction);
						float riskScore = m_rCopRisk - m_theBehaviourParser->m_TheBehaviourStrategyLibrary.GetBehaviourStrategy(e).m_rRiskRating;
						if (riskScore < 0.1f) riskScore = 0.005f;
						strategyScoresArray[cur] = (aggressionScore + obstructionScore) * riskScore;
						if (m_theBehaviourParser->m_TheBehaviourStrategyLibrary.GetBehaviourStrategy(e).m_ui8NumParticipants != convoyHeadCount)
							strategyScoresArray[cur] = 0.0f;
						totalStrategyScores = totalStrategyScores + strategyScoresArray[cur];
						strategyTypeAsInt = (uint8)(cur + 1);
					} while (strategyTypeAsInt < 10);

					float probabilityTestValueB = HamsterUnit(HamsterNext(m_HamsterRandom));
					uint8 currentStrategyEnum = 0;
					float strategySelectorValue = probabilityTestValueB * totalStrategyScores - strategyScoresArray[0];
					if (!(strategySelectorValue < 0.0f)) {
						uint8 s = 0;
						for (;;) {
							s = (uint8)(s + 1);
							if (!(s < 10)) break;
							strategySelectorValue = strategySelectorValue - strategyScoresArray[s];
							if (strategySelectorValue < 0.0f) { currentStrategyEnum = s; break; }
						}
					}

					fixed_list_AICopCarCoordinatorBehaviourClass_3_ri__fuz_container_failure_policy_ outBehaviourList;
					outBehaviourList.m_allocator.m_num_freed = 0;
					outBehaviourList.m_allocator.m_size = 0;
					outBehaviourList.m_end.next = &outBehaviourList.m_end;
					outBehaviourList.m_end.prev = &outBehaviourList.m_end;
					outBehaviourList.m_allocator.m_next_free = (fixed_list_node_pointers *)&outBehaviourList.m_allocator.m_array;

					int32 r3 = HamsterNext(m_HamsterRandom);
					AICopCarCoordinatorBehaviourDirectionEnum direction = (r3 < 0) ? E_BDIR_LEFT : E_BDIR_RIGHT;
					AICopCarCoordinatorBehaviourStrengthEnum strength =
						(HamsterUnit(HamsterNext(m_HamsterRandom)) < m_rCopPower) ? E_BSTR_HARD : E_BSTR_SOFT;
					HamsterNext(m_HamsterRandom);   // value unused
					AICopCarCoordinatorBehaviourRepetitionEnum repetition =
						(HamsterUnit(HamsterNext(m_HamsterRandom)) < m_rCopAggression) ? E_BREP_REPEAT : E_BREP_ONCE;
					m_theBehaviourParser->ParseStrategy((AICopCarCoordinatorBehaviourStrategyEnum)currentStrategyEnum,
						direction, strength, E_BDUR_SHORT, repetition, outBehaviourList);
					m_ui8SyncronisationCounter = 0;
					for (fixed_list_node_pointers *b = outBehaviourList.m_end.next; b != &outBehaviourList.m_end; b = b->next)
						AssignFrontCop(this, static_cast<BehaviourNode *>(b)->value);
					newBehaviour = 1;
					// ~outBehaviourList: trivial element destructors (walk only), omitted
				}
			}
		} else {
			doRam = (ramMovingTarget != 0);
		}
		if (doRam && convoyHeadCount != 0) {
			AICopCarCoordinatorBehaviourStrategyClass theBehaviourStrategyClass =
				m_theBehaviourParser->m_TheBehaviourStrategyLibrary.GetBehaviourStrategy(E_STYPE_ONECAR_RAM);
			m_ui8SyncronisationCounter = 0;
			// PS2 loop `for (uint8 member = 0; member == 0; member++)`: runs once
			AssignFrontCop(this, theBehaviourStrategyClass.m_BehaviourArray[0]);
			newBehaviour = 1;
		}
	} else {
		// ---- a behaviour is running: abort it? ----
		bool needToAbort = false;
		if (!((flags >> 5) & 1) && ramMovingTarget == 0) needToAbort = true;
		else if (ramTarget) needToAbort = true;
		else if (stopNear) needToAbort = true;
		else {
			for (fixed_list_node_pointers *i = m_ActiveBehaviourCopList.m_end.next; i != activeEnd; i = i->next) {
				if (AsStatus(i)->value.m_theCopCar.m_pPointer->GetStatus() == COP_STATUS_LOST_TARGET) {
					needToAbort = true;
					break;
				}
			}
		}
		if (needToAbort) AbortActiveBehaviours(this);
	}

	// ---- drive the cops running a behaviour ----
	for (fixed_list_node_pointers *n = m_ActiveBehaviourCopList.m_end.next; n != activeEnd; n = n->next) {
		AICopCarCoordinatorCopStatusClass &cs = AsStatus(n)->value;
		bool newTarget = false;
		ECopStatus currentCopStatus = cs.m_theCopCar.m_pPointer->GetStatus();
		if (currentCopStatus == COP_STATUS_GAINING_TARGET) {
			cs.m_ui32AtTimer = 0;
			cs.m_ui32GainTimer = cs.m_ui32GainTimer + 1;
			if (cs.m_BehaviourStepIterator.debug.data->value.m_ui32GainTimeLimit < cs.m_ui32GainTimer) {
				newTarget = true;
				if (!cs.m_bOnFinalStep) {
					AbortActiveBehaviours(this);
					break;
				}
				fixed_list_node_pointers *p = cs.m_BehaviourStepIterator.debug.ptr->prev;
				cs.m_BehaviourStepIterator.debug.ptr = p;
				cs.m_bOnFinalStep = (p == cs.m_theBehaviourScript.m_BehaviourStepList.m_end.prev);
				m_ui8SyncronisationCounter = m_ui8SyncronisationCounter + 1;
				cs.m_bSyncFlag = false;
				cs.m_ui32GainTimer = 0;
			}
		} else if (currentCopStatus == COP_STATUS_AT_TARGET) {
			cs.m_ui32GainTimer = 0;
			cs.m_ui32AtTimer = cs.m_ui32AtTimer + 1;
			if (cs.m_BehaviourStepIterator.debug.data->value.m_ui32AtTimeLimit < cs.m_ui32AtTimer) {
				if (cs.m_bOnFinalStep) {
					fixed_list_node_pointers *p = cs.m_BehaviourStepIterator.debug.ptr->prev;
					cs.m_BehaviourStepIterator.debug.ptr = p;
					cs.m_bOnFinalStep = (p == cs.m_theBehaviourScript.m_BehaviourStepList.m_end.prev);
					m_ui8SyncronisationCounter = m_ui8SyncronisationCounter + 1;
					cs.m_bSyncFlag = false;
				} else {
					fixed_list_node_pointers *p = cs.m_BehaviourStepIterator.debug.ptr->next;
					cs.m_BehaviourStepIterator.debug.ptr = p;
					cs.m_bOnFinalStep = (p == cs.m_theBehaviourScript.m_BehaviourStepList.m_end.prev);
				}
				if (!cs.m_bOnFinalStep) {
					cs.m_ui32AtTimer = 0;
					newTarget = true;
				} else {
					if (!cs.m_bSyncFlag) {
						m_ui8SyncronisationCounter = m_ui8SyncronisationCounter - 1;
						cs.m_bSyncFlag = true;
					}
					if (m_ui8SyncronisationCounter == 0) {
						cs.m_ui32AtTimer = 0;
						newTarget = true;
					} else {
						fixed_list_node_pointers *p = cs.m_BehaviourStepIterator.debug.ptr->prev;
						cs.m_BehaviourStepIterator.debug.ptr = p;
						cs.m_bOnFinalStep = (p == cs.m_theBehaviourScript.m_BehaviourStepList.m_end.prev);
					}
				}
			}
		}
		AICopCarCoordinatorSatelliteEnum sat = cs.m_BehaviourStepIterator.debug.data->value.m_eSatelliteEnum;
		float satX = _40AICopCarCoordinatorSatelliteLibraryClass_AICopCarCoordinatorSatelliteOffsetValuesArray[
			_40AICopCarCoordinatorSatelliteLibraryClass_AICopCarCoordinatorSatelliteLibraryArray[sat].m_eSatelliteOffset];
		sat = cs.m_BehaviourStepIterator.debug.data->value.m_eSatelliteEnum;
		float satZ = _40AICopCarCoordinatorSatelliteLibraryClass_AICopCarCoordinatorSatelliteLevelValuesArray[
			_40AICopCarCoordinatorSatelliteLibraryClass_AICopCarCoordinatorSatelliteLibraryArray[sat].m_eSatelliteLevel];
		float pixieZ = 0.0f;
		if (0.0f < rTargetSpeed) pixieZ = rTargetSpeed * CAR_ROOTPIXIECHASEDISTANCEMULTIPLIER;
		float relX = 0.0f + satX;
		float relZ = pixieZ + satZ;
		float sinH = vu0_sin(rTargetHeading);
		float cosH = vu0_cos(rTargetHeading);
		float absX = relZ * sinH + relX * cosH;
		float absZ = -relX * sinH + relZ * cosH;
		float sansX = satZ * sinH + satX * cosH;
		float sansZ = -satX * sinH + satZ * cosH;
		uint8 height = m_theCurrentTargetCellMapState.m_uiHeightLevel;
		AICopControlPacketClass packet;
		memset(&packet, 0, sizeof(packet));
		SetPacket(packet,
			sansX + v3TargetPosition.m_x, v3TargetPosition.m_y, sansZ + v3TargetPosition.m_z,
			absX + v3TargetPosition.m_x, v3TargetPosition.m_y, absZ + v3TargetPosition.m_z,
			rTargetHeading, rTargetSpeed, height,
			cs.m_BehaviourStepIterator.debug.data->value.m_rThrustOverride,
			cs.m_BehaviourStepIterator.debug.data->value.m_rSteerOverride,
			false, newTarget || newBehaviour != 0);
		cs.m_theCopCar.m_pPointer->SetCopTargetPacket(packet);
	}

	// ---- drive the pursuit convoy ----
	if (m_PursuitConvoyCopList.m_allocator.m_size == 0) return;
	float satX = _40AICopCarCoordinatorSatelliteLibraryClass_AICopCarCoordinatorSatelliteOffsetValuesArray[1];
	float satZ = _40AICopCarCoordinatorSatelliteLibraryClass_AICopCarCoordinatorSatelliteLevelValuesArray[0];
	float pixieZ = 0.0f;
	if (0.0f < rTargetSpeed) pixieZ = rTargetSpeed * CAR_ROOTPIXIECHASEDISTANCEMULTIPLIER;
	float relX = 0.0f + satX;
	float relZ = pixieZ + satZ;
	float sinH = vu0_sin(rTargetHeading);
	float cosH = vu0_cos(rTargetHeading);
	float absX = relZ * sinH + relX * cosH, absY = 0.0f;
	float absZ = -relX * sinH + relZ * cosH;
	float sansX = satZ * sinH + satX * cosH, sansY = 0.0f;
	float sansZ = -satX * sinH + satZ * cosH;
	float unitX = sinH, unitY = 0.0f, unitZ = cosH;
	AIVector3FloatClass currentTargetPosition = v3TargetPosition;
	fixed_list_node_pointers *firstCopNotAtIter = m_PursuitConvoyCopList.m_end.next;
	bool convoyIntact = true;
	const float milesAway = 1000.0f;

	fixed_list_node_pointers *n = m_PursuitConvoyCopList.m_end.next;
	while (n != convoyEnd) {
		AICopControlPacketClass packet;
		memset(&packet, 0, sizeof(packet));
		if (stopNear) {
			AIChasePursuerClass *pPursuer = AsPursuit(n)->value.m_pPointer->GetChasePursuerPtr().m_pPointer;
			if ((int)pPursuer->ePursuerType == 2) {
				SetPacket(packet, v3TargetPosition.m_x, v3TargetPosition.m_y, v3TargetPosition.m_z,
					v3TargetPosition.m_x, v3TargetPosition.m_y, v3TargetPosition.m_z,
					rTargetHeading, rTargetSpeed, m_theCurrentTargetCellMapState.m_uiHeightLevel, 0.5f, 1.0f, false, true);
			} else {
				// inlined GetChasePursuerPtr
				MAv4 pp = AsPursuit(n)->value.m_pPointer->m_piPursuer.m_pPointer->GetPursuerPosition();
				// vadd.xyz vf1, vf0, vf2: 0 + p (turns -0.0 into +0.0)
				float cx = vu0_add(0.0f, Lane(pp, 0)), cy = vu0_add(0.0f, Lane(pp, 1)), cz = vu0_add(0.0f, Lane(pp, 2));
				MAreal pspeed = AsPursuit(n)->value.m_pPointer->m_piPursuer.m_pPointer->GetPursuerSpeed();
				float a = __builtin_fabsf(pspeed);
				float dx = currentTargetPosition.m_x - cx;
				float dy = currentTargetPosition.m_y - cy;
				float dz = currentTargetPosition.m_z - cz;
				float dist2 = (dx * dx + dy * dy) + dz * dz;
				if (a < dist2 * 0.04375f + 0.625f && (5.625f - dist2 * 0.00625f) < a) {
					SetPacket(packet, v3TargetPosition.m_x, v3TargetPosition.m_y, v3TargetPosition.m_z,
						v3TargetPosition.m_x, v3TargetPosition.m_y, v3TargetPosition.m_z,
						rTargetHeading, rTargetSpeed, m_theCurrentTargetCellMapState.m_uiHeightLevel, 0.5f, 1.0f, false, true);
				} else {
					SetPacket(packet, cx, cy, cz, cx, cy, cz,
						rTargetHeading, 0.0f, m_theCurrentTargetCellMapState.m_uiHeightLevel, 1.0f, 1.0f, false, true);
				}
			}
			AsPursuit(n)->value.m_pPointer->SetCopTargetPacket(packet);
			n = n->next;
			continue;
		}
		if (ramTarget) {
			float thrustOverride = 1.0f;
			if ((m_theChaseTargetPtr.m_pPointer->m_ui8BehaviourFlags >> 6) & 1) {
				MAv4 pp = AsPursuit(n)->value.m_pPointer->m_piPursuer.m_pPointer->GetPursuerPosition();
				float dx = currentTargetPosition.m_x - Lane(pp, 0);
				float dy = currentTargetPosition.m_y - Lane(pp, 1);
				float dz = currentTargetPosition.m_z - Lane(pp, 2);
				if ((dx * dx + dy * dy) + dz * dz < 100.0f) thrustOverride = 3.0f;
			}
			// PS2: rTargetHeading really is the constant 4.0 here
			SetPacket(packet, v3TargetPosition.m_x, v3TargetPosition.m_y, v3TargetPosition.m_z,
				v3TargetPosition.m_x, v3TargetPosition.m_y, v3TargetPosition.m_z,
				4.0f, rTargetSpeed, m_theCurrentTargetCellMapState.m_uiHeightLevel, thrustOverride, 1.0f, true, true);
			AsPursuit(n)->value.m_pPointer->SetCopTargetPacket(packet);
			n = n->next;
			continue;
		}

		MAv4 pp = AsPursuit(n)->value.m_pPointer->m_piPursuer.m_pPointer->GetPursuerPosition();
		// vadd.xyz vf1, vf0, vf2: 0 + p (turns -0.0 into +0.0)
		float chase[4] = {vu0_add(0.0f, Lane(pp, 0)), vu0_add(0.0f, Lane(pp, 1)), vu0_add(0.0f, Lane(pp, 2)), 0.0f};
		MAreal pursuerHeading = AsPursuit(n)->value.m_pPointer->m_piPursuer.m_pPointer->GetPursuerHeading();
		float diffHeading = rTargetHeading - pursuerHeading;
		float v[4];
		for (int l = 0; l < 4; l++) v[l] = chase[l] - mav4TargetPosition[l];
		float chaseCarToTargetDistanceSquared = ((v[0] * v[0] + v[1] * v[1]) + v[2] * v[2]) + v[3] * v[3];
		float rs = 1.0f / __builtin_sqrtf(chaseCarToTargetDistanceSquared);   // PS2 FPU: rsqrt(0) = +max
		float cosAngle = ((mav4TargetHeadingVector[0] * (v[0] * rs) + mav4TargetHeadingVector[1] * (v[1] * rs)) +
		                  mav4TargetHeadingVector[2] * (v[2] * rs)) + mav4TargetHeadingVector[3] * (v[3] * rs);
		if (3.1415927f < diffHeading) diffHeading = diffHeading - 6.2831855f;
		else if (diffHeading < -3.1415927f) diffHeading = diffHeading + 6.2831855f;
		if (0.98f < cosAngle && chaseCarToTargetDistanceSquared < rTargetSpeed * (rTargetSpeed * 0.25f)) {
			SetPacket(packet, milesAway, milesAway, milesAway, chase[0], chase[1], chase[2],
				rTargetHeading, 0.0f, m_theCurrentTargetCellMapState.m_uiHeightLevel, 1.0f, 1.0f, false, true);
		} else if (0.7f < cosAngle && 1.5707964f < __builtin_fabsf(diffHeading)) {
			SetPacket(packet, milesAway, milesAway, milesAway,
				v3TargetPosition.m_x + (unitX * 2.0f) * rTargetSpeed,
				v3TargetPosition.m_y + (unitY * 2.0f) * rTargetSpeed,
				v3TargetPosition.m_z + (unitZ * 2.0f) * rTargetSpeed,
				rTargetHeading, rTargetSpeed, m_theCurrentTargetCellMapState.m_uiHeightLevel, 1.0f, 1.0f, false, true);
		} else {
			SetPacket(packet,
				sansX + currentTargetPosition.m_x, sansY + currentTargetPosition.m_y, sansZ + currentTargetPosition.m_z,
				absX + currentTargetPosition.m_x, absY + currentTargetPosition.m_y, absZ + currentTargetPosition.m_z,
				rTargetHeading, rTargetSpeed, m_theCurrentTargetCellMapState.m_uiHeightLevel, 1.0f, 1.0f, false, true);
		}
		AsPursuit(n)->value.m_pPointer->SetCopTargetPacket(packet);

		bool notAt = false;
		if (AsPursuit(n)->value.m_pPointer->GetStatus() != COP_STATUS_AT_TARGET) notAt = convoyIntact;
		if (notAt) {
			AIChasePursuerClass *pPursuer = AsPursuit(n)->value.m_pPointer->GetChasePursuerPtr().m_pPointer;
			if (pPursuer == nullptr) {
				firstCopNotAtIter = n;
				convoyIntact = false;
			} else {
				MAv4 pursuerPosition = pPursuer->GetPursuerPosition();
				float dx = (absX + currentTargetPosition.m_x) - Lane(pursuerPosition, 0);
				float dy = (absY + currentTargetPosition.m_y) - Lane(pursuerPosition, 1);
				float dz = (absZ + currentTargetPosition.m_z) - Lane(pursuerPosition, 2);
				if (25.0f < (dx * dx + dy * dy) + dz * dz) {
					firstCopNotAtIter = n;
					convoyIntact = false;
				}
			}
		}
		if (convoyIntact) {
			MAv4 p2 = AsPursuit(n)->value.m_pPointer->m_piPursuer.m_pPointer->GetPursuerPosition();
			currentTargetPosition.m_x = vu0_add(0.0f, Lane(p2, 0));   // vadd vf0 + p
			currentTargetPosition.m_y = vu0_add(0.0f, Lane(p2, 1));
			currentTargetPosition.m_z = vu0_add(0.0f, Lane(p2, 2));
			n = n->next;
		} else if (AsPursuit(n)->value.m_pPointer->GetStatus() != COP_STATUS_AT_TARGET) {
			n = n->next;
		} else {
			// erase this cop and insert it again before firstCopNotAtIter
			fixed_list_node_pointers *node = n;
			fixed_list_node_pointers *next = node->next;
			fixed_list_node_pointers *prev = node->prev;
			CAutoPtr_AICopCarAIClass_int_ cop = AsPursuit(node)->value;
			prev->next = next;
			next->prev = prev;
			node->prev = m_PursuitConvoyCopList.m_allocator.m_next_free;
			m_PursuitConvoyCopList.m_allocator.m_next_free = node;
			m_PursuitConvoyCopList.m_allocator.m_num_freed = Inc32(m_PursuitConvoyCopList.m_allocator.m_num_freed);
			m_PursuitConvoyCopList.m_allocator.m_size = Dec32(m_PursuitConvoyCopList.m_allocator.m_size);
			if ((uint32_t)m_PursuitConvoyCopList.m_allocator.m_num_freed == 0) {
				AsPursuit(node)->value = cop;
				m_PursuitConvoyCopList.m_allocator.m_next_free = (fixed_list_node_pointers *)(AsPursuit(node) + 1);
			} else {
				fixed_list_node_pointers *nf = m_PursuitConvoyCopList.m_allocator.m_next_free->prev;
				AsPursuit(node)->value = cop;
				m_PursuitConvoyCopList.m_allocator.m_next_free = nf;
				m_PursuitConvoyCopList.m_allocator.m_num_freed = Dec32(m_PursuitConvoyCopList.m_allocator.m_num_freed);
			}
			m_PursuitConvoyCopList.m_allocator.m_size = Inc32(m_PursuitConvoyCopList.m_allocator.m_size);
			fixed_list_node_pointers *at_prev = firstCopNotAtIter->prev;
			node->next = firstCopNotAtIter;
			node->prev = at_prev;
			firstCopNotAtIter->prev = node;
			at_prev->next = node;
			n = next->prev->next;
		}
	}
}

// inlined AISearchPathFinderCellMapPortalListClass portal lookup by index
static AISearchPathFinderCellMapPortalClass *FindPortal(AISearchPathFinderCellMapPortalListClass *list, uint8 index) {
	if ((int8)index < 0) return nullptr;
	uint8 lower = list->m_ui8LowerPortalIndex;
	int8 offsetIndex = (int8)(uint8)(index - lower);
	if (index < lower) offsetIndex = (int8)(uint8)(offsetIndex - 0x80);
	if (!(offsetIndex < 16)) return nullptr;
	for (fixed_list_node_pointers *p = list->m_thePortalList.m_end.next; p != &list->m_thePortalList.m_end; p = p->next) {
		if (offsetIndex == 0) return &static_cast<PortalNode *>(p)->value;
		offsetIndex = (int8)(uint8)(offsetIndex - 1);
	}
	return nullptr;
}

static void PortalPushState(AISearchPathFinderCellMapPortalClass *portal, AISearchPathFinderStateClass &state) {
	fixed_list_node_pointers *node = portal->m_PortalStateList.m_allocator.allocate(state);
	node->next = &portal->m_PortalStateList.m_end;
	node->prev = portal->m_PortalStateList.m_end.prev;
	portal->m_PortalStateList.m_end.prev->next = node;
	portal->m_PortalStateList.m_end.prev = node;
}

static void CreatePortal(AICopCarCoordinatorClass *self, AISearchPathFinderStateClass &state) {
	AISearchPathFinderCellMapPortalClass tempPortal;
	PortalPushState(&tempPortal, state);
	AISearchPathFinderCellMapPortalListClass *list = self->m_thePortalListPointer;
	if ((uint32_t)list->m_thePortalList.m_allocator.m_size == 16) list->RemoveOldestPortal();
	list->m_thePortalList.push_back(tempPortal);
	uint8 index = list->IncrementUpperPortalIndex();
	static_cast<PortalNode *>(list->m_thePortalList.m_end.prev)->value.m_ui8PortalIndex = index;
	self->m_ui8currentPortalIndex = index;
	// ~tempPortal: trivial (walk only), omitted
}

// 0x122340 AICopCarCoordinatorClass::UpdateTargetCellMapState
void AICopCarCoordinatorClass::UpdateTargetCellMapState(struct AIVector3FloatClass &v3TargetsNewPosition, MAreal rTargetsNewHeading) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AIVector2FloatClass v2TargetsNewPosition;
	// struct AISearchPathFinderStateClass newTargetState;
	// struct AISearchPathFinderCellMapPortalClass *pPortal;
	// int8 offsetIndex;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AISearchPathFinderCellMapPortalClass_16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *new_node;
	// struct fixed_list_node_pointers *p;
	// struct AISearchPathFinderCellMapPortalClass tempPortal;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AISearchPathFinderStateClass_8_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	float ds = m_theCurrentTargetCellMapState.m_PositionVector.m_s - v3TargetsNewPosition.m_x;
	float dt = m_theCurrentTargetCellMapState.m_PositionVector.m_t - v3TargetsNewPosition.m_z;
	if (!(2.88f < ds * ds + dt * dt)) {
		m_bTargetCellMapStateUpdated = false;
		return;
	}
	AISearchPathFinderStateClass newTargetState = m_theAISearchMacroPathFinderCellMap->GenerateState(
		v3TargetsNewPosition, 7, rTargetsNewHeading, m_ui8TargetStateArrayIndexHint, 0);
	if (newTargetState.m_uiHeightLevel == 7 && m_theCurrentTargetCellMapState.m_uiHeightLevel != 7) {
		m_theTargetTrackingMacroPathFinder.SetTwinStartStates(m_theCurrentTargetCellMapState, m_theCurrentTargetCellMapState);
		m_theTargetTrackingMacroPathFinder.SetGoalState(newTargetState);
		m_theTargetTrackingMacroPathFinder.InitialiseTwinSearch();
		if (m_theTargetTrackingMacroPathFinder.PerformNStepSearch(10) != SEARCH_STATUS_SUCCEEDED)
			m_theTargetTrackingMacroPathFinder.AcceptBestSoFar();
		newTargetState = *m_theTargetTrackingMacroPathFinder.GetSolutionPathGoalAsStatePointer();
	}
	uint8 currentHeight = m_theCurrentTargetCellMapState.m_uiHeightLevel;
	if (newTargetState.m_uiHeightLevel != 0) {
		if (currentHeight == 0 && m_ui8currentPortalIndex != 0xff) {
			newTargetState.m_ui8PortalIndex = m_ui8currentPortalIndex;
			AISearchPathFinderCellMapPortalClass *pPortal = FindPortal(m_thePortalListPointer, m_ui8currentPortalIndex);
			if (pPortal != nullptr) PortalPushState(pPortal, newTargetState);
		}
	} else if (currentHeight != 0) {
		distanceToNextCrumbDrop = 7.5f;
		CreatePortal(this, m_theCurrentTargetCellMapState);
	} else if (m_ui8currentPortalIndex != 0xff) {
		if (0.0f < distanceToNextCrumbDrop) {
			MAreal speed = m_theChaseTargetPtr.m_pPointer->GetTargetSpeed();
			distanceToNextCrumbDrop = distanceToNextCrumbDrop - speed * 0.008333334f;
		} else {
			distanceToNextCrumbDrop = 7.5f;
			newTargetState.m_ui8PortalIndex = m_ui8currentPortalIndex;
			AISearchPathFinderCellMapPortalClass *pPortal = FindPortal(m_thePortalListPointer, m_ui8currentPortalIndex);
			if (pPortal != nullptr) {
				PortalPushState(pPortal, newTargetState);
				if ((uint32_t)pPortal->m_PortalStateList.m_allocator.m_size == 8) CreatePortal(this, newTargetState);
			}
		}
	}
	m_theCurrentTargetCellMapState = newTargetState;
	m_bTargetCellMapStateUpdated = true;
}
