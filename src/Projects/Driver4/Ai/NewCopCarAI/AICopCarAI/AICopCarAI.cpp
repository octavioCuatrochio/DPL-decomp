// STATUS: PORTED untested: 0x114560(mock returning a non-trivial class by value; reviewed by hand against the asm)
// bucket: broken   PS2 file: Projects/Driver4/Ai/NewCopCarAI/AICopCarAI/AICopCarAI.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/NewCopCarAI/AICopCarAI/AICopCarAI.cpp
#include "dpl.h"
#include "vu0_math.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x114210 AICopCarAIClass::AICopCarAIClass
AICopCarAIClass::AICopCarAIClass() {
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  
  this->m_ui8StuckOnSameWaypointCounter = '\f';
  this->m_rClosestDistanceSquaredToTarget = 999999.0f;
  pfVar1 = &(this->m_ChaseCarAntiTargetList).m_end;
  (this->m_theCurrentCopCellMapState).m_ui8PortalIndex = 0xff;
  this->m_bIsActive = true;
  (this->m_piPursuer).m_pPointer = nullptr;
  this->m_rReciprocalVehicleMass = 0.0f;
  this->m_rReciprocalDesiredSpeed = 0.0f;
  this->m_uiReachedTargetTimer = 0;
  this->m_eCurrentCopStatus = COP_STATUS_GAINING_TARGET;
  (this->m_theCurrentCopCellMapState).m_PositionVector.m_s = 0.0f;
  (this->m_theCurrentCopCellMapState).m_PositionVector.m_t = 0.0f;
  (this->m_theCurrentCopCellMapState).m_CellMapCoords.m_s = 0;
  (this->m_theCurrentCopCellMapState).m_CellMapCoords.m_t = 0;
  this->m_uiCopStateArrayIndexHint = '\0';
  this->m_bInPortal = false;
  this->m_bPursuerInPortal = false;
  this->m_ui8CurrentPortalIndex = '\0';
  this->m_ui32CurrentPortalStateIndex = 0;
  this->m_uiAbsTimer = 0;
  this->m_rOldSteer = 0.0f;
  this->m_uiHardSteerCounter = '\0';
  this->m_bBrakeToSkid = false;
  this->m_uiCopIsStuckTimer = '\0';
  this->m_rTotalThrustWhileStuck = 0.0f;
  this->m_rSpeedAtStartOfBeingStuck = 0.0f;
  this->m_uiStuckInFrontTimer = 0;
  this->m_uiRecoverStuckInFrontTimer = 0;
  this->m_uiStuckBehindTimer = 0;
  this->m_uiRecoverStuckBehindTimer = 0;
  this->reverseOnly = false;
  this->forwardOnly = false;
  this->m_bForwardToRam = false;
  this->m_bReverseToRam = false;
  this->m_bNewTargetSet = true;
  (this->m_CurrentCopControlPacket).v3DesiredCopPosition.m_x = 0.0f;
  (this->m_CurrentCopControlPacket).v3DesiredCopPosition.m_y = 0.0f;
  (this->m_CurrentCopControlPacket).v3DesiredCopPosition.m_z = 0.0f;
  (this->m_CurrentCopControlPacket).v3TargetPosition.m_x = 0.0f;
  (this->m_CurrentCopControlPacket).v3TargetPosition.m_y = 0.0f;
  (this->m_CurrentCopControlPacket).v3TargetPosition.m_z = 0.0f;
  (this->m_CurrentCopControlPacket).rTargetHeading = 0.0f;
  (this->m_CurrentCopControlPacket).rTargetSpeed = 0.0f;
  (this->m_CurrentCopControlPacket).ui8TargetHeight = '\0';
  (this->m_CurrentCopControlPacket).rFollowingDistance = 0.0f;
  (this->m_CurrentCopControlPacket).m_bRamAtEnd = false;
  (this->m_CurrentCopControlPacket).bNewtarget = false;
  (this->m_ChaseTargetPtr).m_pPointer = nullptr;
  this->m_theCorrespondingCopCarCoordinatorPtr = nullptr;
  (this->m_ChaseCarAntiTargetList).m_allocator.m_num_freed = 0;
  (this->m_ChaseCarAntiTargetList).m_allocator.m_size = 0;
  (this->m_CurrentCopControlPacket).rSteerOverride = 1.0f;
  (this->m_ChaseCarAntiTargetList).m_end.prev = pfVar1;
  (this->m_CurrentCopControlPacket).rThrustOverride = 1.0f;
  (this->m_ChaseCarAntiTargetList).m_end.next = pfVar1;
  (this->m_ChaseCarAntiTargetList).m_allocator.m_next_free =
       (fixed_list_node_pointers *)&this->m_ChaseCarAntiTargetList;

  pfVar1 = &(this->m_theCurrentRoute).m_theRoute.m_end;
  pfVar2 = &(this->m_theCurrentMacroWaypointPath).m_theRoute.m_end;
  (this->m_theCurrentRoute).m_theRoute.m_allocator.m_next_free =
       (fixed_list_node_pointers *)&this->m_theCurrentRoute;
  (this->m_theCurrentRoute).m_pRouteCurrentState.debug.ptr = pfVar1;
  pfVar3 = &(this->m_theCurrentMicroPath).m_theRoute.m_end;
  (this->m_theCurrentMacroWaypointPath).m_theRoute.m_allocator.m_next_free =
       (fixed_list_node_pointers *)&this->m_theCurrentMacroWaypointPath;
  (this->m_theCurrentMacroWaypointPath).m_pRouteCurrentState.debug.ptr = pfVar2;
  (this->m_theCurrentRoute).m_theRoute.m_end.next = pfVar1;
  (this->m_theCurrentRoute).m_theRoute.m_end.prev = pfVar1;
  (this->m_theCurrentMacroWaypointPath).m_theRoute.m_end.next = pfVar2;
  (this->m_theCurrentMacroWaypointPath).m_theRoute.m_end.prev = pfVar2;
  (this->m_theCurrentRoute).m_theRoute.m_allocator.m_num_freed = 0;
  (this->m_theCurrentRoute).m_theRoute.m_allocator.m_size = 0;
  (this->m_theCurrentMacroWaypointPath).m_theRoute.m_allocator.m_num_freed = 0;
  (this->m_theCurrentMacroWaypointPath).m_theRoute.m_allocator.m_size = 0;
  (this->m_theCurrentMicroPath).m_pRouteCurrentState.debug.ptr = pfVar3;
  (this->m_theCurrentMicroPath).m_theRoute.m_allocator.m_num_freed = 0;
  (this->m_theCurrentMicroPath).m_theRoute.m_allocator.m_size = 0;
  (this->m_theCurrentMicroPath).m_theRoute.m_allocator.m_next_free =
       (fixed_list_node_pointers *)&this->m_theCurrentMicroPath;
  (this->m_theCurrentMicroPath).m_theRoute.m_end.next = pfVar3;
  (this->m_theCurrentMicroPath).m_theRoute.m_end.prev = pfVar3;
  this->m_pAISearchRouteFinderRoadMap = nullptr;
  this->m_pAISearchMacroPathFinderCellMap = nullptr;
  this->m_pAISearchMicroPathFinderCellMap = nullptr;
  this->m_thePortalListPointer = nullptr;
  (this->m_v2PixiePosition).m_t = 0.0f;
  (this->m_v2PixiePosition).m_s = 0.0f;
  (this->m_v2PixieVelocity).m_t = 0.0f;
  (this->m_v2PixieVelocity).m_s = 0.0f;
  this->m_rPixieSpeed = 0.0f;
  this->m_rCurrentPixieHeading = 0.0f;
  (this->m_v2PixieHeadingVector).m_t = 0.0f;
  (this->m_v2PixieHeadingVector).m_s = 0.0f;
  this->m_bPixieLost = true;
  this->m_ShortPathSpeedLimiter = 100.0f;
  this->m_rPredominantPixieHeadingDirection = 0.0f;
  this->m_uiPixieHasLostCopTimer = '\0';
  this->m_rPrevPixieWallBlockageDistance = 0.0f;
  this->m_bPixieIsAtTarget = false;
  this->m_rSlideValue = 0.0f;
  this->m_rPrevDeviation = 0.0f;
}

// 0x114430 AICopCarAIClass::~AICopCarAIClass
AICopCarAIClass::~AICopCarAIClass() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AISearchPathFinderStateClass_200_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AISearchRouteFinderStateClass_200_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_AIChaseAntiTargetClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  fixed_list_node_pointers *pfVar5;
  
  ((AISearchRouteFinderClass *)(&this->m_theRouteFinder))->Cleanup();
  ((AISearchMacroPathFinderClass *)(&this->m_theMacroPathFinder))->Cleanup();
  ((AISearchMicroPathFinderClass *)(&this->m_theMicroPathFinder))->Cleanup();
  pfVar1 = (this->m_theCurrentMicroPath).m_theRoute.m_end.next;
  pfVar3 = &(this->m_theCurrentMicroPath).m_theRoute.m_end;
                    /* inlined from Z:/SDK/fuz/fuz/container/memory_op.hpp */
  if (pfVar1 != pfVar3) {
    for (pfVar1 = pfVar1->next; pfVar1 != pfVar3; pfVar1 = pfVar1->next) {
    }
  }
  pfVar1 = (this->m_theCurrentMacroWaypointPath).m_theRoute.m_end.next;
  pfVar2 = &(this->m_theCurrentMacroWaypointPath).m_theRoute.m_end;
  pfVar3 = (this->m_theCurrentRoute).m_theRoute.m_end.next;
  pfVar4 = &(this->m_theCurrentRoute).m_theRoute.m_end;
  pfVar5 = &(this->m_ChaseCarAntiTargetList).m_end;
  if (pfVar1 != pfVar2) {
    for (pfVar1 = pfVar1->next; pfVar1 != pfVar2; pfVar1 = pfVar1->next) {
    }
  }
  if (pfVar3 != pfVar4) {
    for (pfVar1 = pfVar3->next; pfVar1 != pfVar4; pfVar1 = pfVar1->next) {
    }
  }
                    /* end of inlined section */

  pfVar1 = (this->m_ChaseCarAntiTargetList).m_end.next;
                    /* inlined from Z:/SDK/fuz/fuz/container/memory_op.hpp */
  if (pfVar1 != pfVar5) {
    for (pfVar1 = pfVar1->next; pfVar1 != pfVar5; pfVar1 = pfVar1->next) {
    }
  }
                    /* end of inlined section */
  return;
}

// 0x114560 AICopCarAIClass::Initialise
void AICopCarAIClass::Initialise(struct CAutoPtr_AIChasePursuerClass_int_ piPursuer, struct AISearchRouteFinderRoadMapClass &theAISearchRouteFinderRoadMapIn, struct AISearchPathFinderCellMapClass &theAISearchMacroPathFinderCellMapIn, struct AISearchPathFinderCellMapClass &theAISearchMicroPathFinderCellMapIn, struct AISearchPathFinderCellMapPortalListClass &inPortalListPointer, struct FixedSizeAllocator_AISearchAStarClass_AISearchRouteFinderRoadMapClass_AISearchRouteFinderStateClass___Node_ &RouteFinderMem, struct FixedSizeAllocator_AISearchAStarClass_AISearchPathFinderCellMapClass_AISearchPathFinderStateClass___Node_ &PathFinderMem) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 v4PursuerPosition;
	// struct AIVector3FloatClass v3PursuerPosition;
	// struct AIVector2FloatClass v2PursuerPosition;
	// MAreal rPursuerHeading;
	// struct MAv4 v4PixieVelocity;
	// struct MAv4 v4PixieHeadingVector;
	// MAreal result;
	// float s;
	// float t;
	// Hand-written from the asm (0x114560).
	this->m_piPursuer.m_pPointer = piPursuer.m_pPointer;
	CCharacter *character = piPursuer.m_pPointer->m_piPursuerCharacter.m_pPointer;
	if (character == nullptr) {
		this->m_rReciprocalVehicleMass = BITCAST(float, 0x3a500d01u);   // 1/1260
	} else {
		IVehicle *vehicle = static_cast<ICharacter *>(character)->GetVehicle().m_pPointer;   // vtable[70]
		IHandling *handling = vehicle->GetHandling().m_pPointer;                           // vtable[26]
		PHobject *object = static_cast<IHandlingInternal *>(handling)->GetPhysicsObject(); // vtable[60]
		this->m_rReciprocalVehicleMass = 1.0f / phObjectMass(object);
	}
	this->m_theRouteFinder.Initialise(theAISearchRouteFinderRoadMapIn, RouteFinderMem);
	this->m_theMacroPathFinder.Initialise(theAISearchMacroPathFinderCellMapIn, PathFinderMem);
	this->m_theMicroPathFinder.Initialise(theAISearchMicroPathFinderCellMapIn, PathFinderMem);
	this->m_pAISearchRouteFinderRoadMap = &theAISearchRouteFinderRoadMapIn;
	this->m_pAISearchMacroPathFinderCellMap = &theAISearchMacroPathFinderCellMapIn;
	this->m_pAISearchMicroPathFinderCellMap = &theAISearchMicroPathFinderCellMapIn;
	this->m_thePortalListPointer = &inPortalListPointer;
	struct MAv4 v4PursuerPosition = piPursuer.m_pPointer->GetPursuerPosition();
	const float *pp = AP_F4(v4PursuerPosition.m_Vector);
	struct AIVector3FloatClass v3PursuerPosition;
	v3PursuerPosition.m_x = pp[0];
	v3PursuerPosition.m_y = pp[1];
	v3PursuerPosition.m_z = pp[2];
	float rPursuerHeading = piPursuer.m_pPointer->GetPursuerHeading();
	this->m_v2PixiePosition.m_s = pp[0];
	this->m_v2PixiePosition.m_t = pp[2];
	struct MAv4 v4PixieVelocity = piPursuer.m_pPointer->GetPursuerVelocity();
	this->m_v2PixieVelocity.m_t = AP_F4(v4PixieVelocity.m_Vector)[2];
	this->m_v2PixieVelocity.m_s = AP_F4(v4PixieVelocity.m_Vector)[0];
	float speed = piPursuer.m_pPointer->GetPursuerSpeed();
	this->m_rCurrentPixieHeading = rPursuerHeading;
	this->m_rPredominantPixieHeadingDirection = rPursuerHeading;
	this->m_rPixieSpeed = speed;
	struct MAv4 v4PixieHeadingVector = piPursuer.m_pPointer->GetPursuerHeadingVector();
	this->m_v2PixieHeadingVector.m_s = AP_F4(v4PixieHeadingVector.m_Vector)[0];
	this->m_v2PixieHeadingVector.m_t = AP_F4(v4PixieHeadingVector.m_Vector)[2];
	AISearchPathFinderStateClass state = this->m_pAISearchMacroPathFinderCellMap->GenerateState(v3PursuerPosition, 7, rPursuerHeading,
		this->m_uiCopStateArrayIndexHint, 0);
	this->m_theCurrentCopCellMapState.operator=(state);
	this->m_uiRecoverStuckBehindTimer = 0xf0;
	this->m_theMicroPathFinder.forwardOnly = true;
}

// 0x1147c0 AICopCarAIClass::StopCop
void AICopCarAIClass::StopCop() {
	// Hand-written from the asm (0x1147c0): a character pursuer in a vehicle gets a handbrake-only packet.
	this->m_bIsActive = false;
	AIChasePursuerClass *pursuer = this->m_piPursuer.m_pPointer;
	if (pursuer->ePursuerType != (PursuerTypeEnum)0) {
		return;
	}
	IVehicle *vehicle = static_cast<ICharacter *>(pursuer->m_piPursuerCharacter.m_pPointer)->GetVehicle().m_pPointer;   // vtable[70]
	if (vehicle == nullptr) {
		return;
	}
	SVehicleManipulationPacket packet;
	packet.fThrust = 0.0f;
	packet.fSteerValue = 0.0f;
	packet.fBurnout = 0.0f;
	packet.fHornVolume = 0.0f;
	packet.fLeanFB = 0.0f;
	packet.bHandbrake = true;
	packet.bNitro = false;
	packet.bAction1 = false;
	packet.bBrakeIsPressed = false;
	vehicle->SendManipulationPacket(packet);   // vtable[2]
}

// 0x114848 AICopCarAIClass::AddAntiTarget
bool AICopCarAIClass::AddAntiTarget(struct CAutoPtr_AIChaseAntiTargetClass_int_ inAntiTargetPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_node_hamster__CAutoPtr_AIChaseAntiTargetClass_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_hamster__CAutoPtr_AIChaseAntiTargetClass_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  
  pfVar1 = (this->m_ChaseCarAntiTargetList).m_allocator.m_next_free;
  if ((this->m_ChaseCarAntiTargetList).m_allocator.m_num_freed == 0) {
    pfVar1[1].prev = (fixed_list_node_pointers *)inAntiTargetPtr.m_pPointer;
    (this->m_ChaseCarAntiTargetList).m_allocator.m_next_free =
         (fixed_list_node_pointers *)&pfVar1[1].next;
  }
  else {
    pfVar2 = ((this->m_ChaseCarAntiTargetList).m_allocator.m_next_free)->prev;
    pfVar1[1].prev = (fixed_list_node_pointers *)inAntiTargetPtr.m_pPointer;
    (this->m_ChaseCarAntiTargetList).m_allocator.m_next_free = pfVar2;
    (this->m_ChaseCarAntiTargetList).m_allocator.m_num_freed =
         (this->m_ChaseCarAntiTargetList).m_allocator.m_num_freed - 1;
  }
  pfVar2 = (this->m_ChaseCarAntiTargetList).m_end.prev;
  (this->m_ChaseCarAntiTargetList).m_allocator.m_size =
       (this->m_ChaseCarAntiTargetList).m_allocator.m_size + 1;
  pfVar1->prev = pfVar2;
  pfVar1->next = &(this->m_ChaseCarAntiTargetList).m_end;
  ((this->m_ChaseCarAntiTargetList).m_end.prev)->next = pfVar1;
  (this->m_ChaseCarAntiTargetList).m_end.prev = pfVar1;
  return true;
}

// Helpers for CopControl (inlined on the PS2: fuz::fixed_list ops on the route, lane fallback, VSCT tank check).
static float CopCarWrapPi(float x);
static IVehicle *CopCarVehicle(AICopCarAIClass *cop);
static void CopCarPathClear(AISearchRoutePathTemplateClass_AISearchPathFinderStateClass_ &path);

// current route state: null when the route is empty or the iterator is at end()
static AISearchRouteFinderStateClass *CopCarRouteCurrent(AISearchRoutePathTemplateClass_AISearchRouteFinderStateClass_ &route) {
	if (route.m_theRoute.m_allocator.m_size == 0) {
		return nullptr;
	}
	struct fixed_list_node_pointers *i = route.m_pRouteCurrentState.debug.ptr;
	if (i == &route.m_theRoute.m_end) {
		return nullptr;
	}
	return &((struct fixed_list_node_AISearchRouteFinderStateClass_ *)i)->value;
}

static AISearchRouteFinderStateClass *CopCarRouteBack(AISearchRoutePathTemplateClass_AISearchRouteFinderStateClass_ &route) {
	return &((struct fixed_list_node_AISearchRouteFinderStateClass_ *)route.m_theRoute.m_end.prev)->value;
}

// step the current-state iterator to the next node; false (no move) when empty, at end() or at the last node
static bool CopCarRouteAdvance(AISearchRoutePathTemplateClass_AISearchRouteFinderStateClass_ &route) {
	if (route.m_theRoute.m_allocator.m_size == 0) {
		return false;
	}
	struct fixed_list_node_pointers *i = route.m_pRouteCurrentState.debug.ptr;
	if (i == &route.m_theRoute.m_end || i == route.m_theRoute.m_end.prev) {
		return false;
	}
	route.m_pRouteCurrentState.debug.ptr = i->next;
	return true;
}

// outermost normal lane in the direction of travel, else in the other direction, else null
static AI__Road__NormalLane__Class *CopCarOuterLane(AI__Road__Class *road, AIExtremityEnum extremity) {
	uint32 direction = (extremity != 0) ? 1u : 0u;
	unsigned char count = road->m_normalLaneArraySizeArray[direction];
	if (count == 0) {
		direction = (direction == 0) ? 1u : 0u;
		count = road->m_normalLaneArraySizeArray[direction];
		if (count == 0) {
			return nullptr;
		}
	}
	return road->normalLaneArray((AIDirectionEnum)direction) + (count - 1);
}

static bool CopCarIsTank(AICopCarAIClass *cop) {
	CVSCTManager *manager = (CVSCTManager *)(_7hamster_g_aSingletons[0xc3]);
	IVehicle *vehicle = CopCarVehicle(cop);
	CAutoPtr_const_IVehicleSpecification_int_ spec = vehicle->GetSpecification();   // vtable[25]
	tVehicleModelUID vehicleType = ((CVehicleSpecification *)spec.m_pPointer)->GetVehicleType();
	tVSCTEntry *entry = manager->GetVSCTEntry(vehicleType);
	if (entry == nullptr) {
		return false;
	}
	return strncasecmp((const char *)entry->textName, "negotiator", 0x11) == 0;
}

static bool CopCarIsRaceAI(AICopCarAIClass *cop) {
	return CopCarVehicle(cop)->GetPhysicsPriority() == (eVehicleControl)3;   // IVehicleInteractions vtable[3]
}

// heading turn limited by step towards zero (never past it); exactly 0 (or NaN) -> 0
static float CopCarTurnStep(float rel, float step) {
	if (rel < 0.0f) {
		float r = rel + step;
		if (0.0f < r) {
			r = 0.0f;
		}
		return r;
	}
	if (0.0f < rel) {
		float r = rel - step;
		if (r < 0.0f) {
			r = 0.0f;
		}
		return r;
	}
	return 0.0f;
}

static struct MAv4 CopCarV4(float x, float y, float z, float w) {
	struct MAv4 v;
	AP_SET4(v.m_Vector, x, y, z, w);
	return v;
}

static float CopCarDist2(float dx, float dy, float dz) {
	return dx * dx + dy * dy + dz * dz;
}

// 0x1148b8 AICopCarAIClass::CopControl
void AICopCarAIClass::CopControl(bool bSafeToDevirt, bool bUpdateMacro, bool bUpdateMicro, bool bUpdateDrive) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 v4PursuerPosition;
	// struct AIVector3FloatClass v3PursuerPosition;
	// struct AIVector2FloatClass v2PursuerPosition;
	// struct MAv4 v4PursuerVelocity;
	// struct AIVector3FloatClass v3PursuerVelocity;
	// struct AIVector2FloatClass v2PursuerVelocity;
	// MAreal rPursuerSpeed;
	// MAreal rPursuerHeading;
	// struct MAv4 v4PursuerHeadingVector;
	// struct AIVector3FloatClass v3PursuerHeadingVector;
	// struct AIVector2FloatClass v2PursuerHeadingVector;
	// MAreal rAbsPursuerSpeed;
	// MAreal rPursuerVelocityHeading;
	// struct AIVector2FloatClass v2TargetPosition;
	// struct MAv4 mav4TargetHeadingVector;
	// struct AIVector2FloatClass v2TargetVelocity;
	// struct AIVector2FloatClass v2PursuerToTargetVector;
	// MAreal rPursuerToTargetHeading;
	// MAreal rPursuerHeadingRelativeHeadingToTarget;
	// struct AIVector2FloatClass v2PursuerToTargetInOneSecondVector;
	// struct AIVector2FloatClass v2PursuerToPixieVector;
	// struct AIVector3FloatClass v3PixiePosition;
	// float x;
	// float y;
	// float z;
	// MAreal x;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal rTargetSpeed;
	// MAreal result;
	// MAreal dummy;
	// bool isTank;
	// tVSCTEntry *pVSCT;
	// MAreal deviationRatio;
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// bool inIsTank;
	// AICivilianCarAutoPtrClass civilianCarPointer;
	// bool isRaceAI;
	// struct CAutoPtr_const_IVehicle_int_ targetVehicle;
	// MAreal inReciprocalDesiredSpeed;
	// MAreal targetToNearestRoadDistSquared;
	// struct MAv4 targetPositionSnappedToNearestRoadMAv4;
	// MAreal targetClosestParameterOnNearestRoad;
	// MAreal threshold;
	// struct AIVector3FloatClass targetPositionSnappedToNearestRoad;
	// MAreal pursuersNearestParameterAlongNearestRoad;
	// MAreal pursuersDistanceSquaredToNearestRoad;
	// struct MAv4 pursuersPositionSnappedToNearestRoadMAv4;
	// struct AIVector3FloatClass pursuersPositionSnappedToNearestRoad;
	// struct AI__Road__Class *currentRoad;
	// struct AI__Road__NormalLane__Class *currentLane;
	// struct fuz__fixed_list_hamster__CAutoPtr_AIChaseAntiTargetClass__int___5__ri__fuz_container_failure_policy_ *pAntiTargetListPtr;
	// AIDirectionEnum directionOfTravel;
	// unsigned char numberOfNormalLanesInDirectionOfTravel;
	// AIDirectionEnum direction;
	// struct AI__Road__Class *roadToUse;
	// struct AI__Road__NormalLane__Class *laneToUse;
	// struct AIVector3FloatClass v3NewPosition;
	// struct AIVector3FloatClass v3NewVelocity;
	// struct AIVector3FloatClass v3NewHeadingVector;
	// MAreal rNewHeading;
	// MAreal desiredSpeed;
	// bool juctionCrossing;
	// struct MAv4 newPosition;
	// struct MAv4 newVelocity;
	// struct AIVector3FloatClass v3NewPixiePosition;
	// struct AI__Road__Class *nextRoad;
	// struct AI__Road__NormalLane__Class *nextLane;
	// MAreal desiredNewHeading;
	// MAreal desiredHeadingRelativePursuerHeading;
	// MAreal newDesiredHeadingRelativePursuerHeading;
	// float thisLength;
	// float result;
	// int128_t vec1;
	// MAreal distanceTravelled;
	// MAreal paramStep;
	// int32 paramStepCount;
	// MAreal distanceActuallyMovedSquared;
	// bool haveMovedBackwards;
	// MAreal newParam;
	// struct AIVector3FloatClass moveVector;
	// struct MAv4 pursuersNewPositionSnappedToNearestRoadMAv4;
	// MAreal dontCareAboutDistSquared;
	// bool bTargetIsWithinSpoolRadius;
	// uint32 spoolManagerNumberOfSpoolCentres;
	// uint32 spoolManagerSpoolCentreIndex;
	// struct MAv2 spoolCentrePosition;
	// struct MAv2 spoolCentrePositionToPosition;
	// struct MAv2 result;
	// struct AI__Road__Class *currentRoadToUse;
	// struct AIVector3FloatClass positionDiff;
	// MAreal rCurrentSpeed;
	// MAreal JUNCTION_CROSSING_SPEED;
	// MAreal JUNCTION_SLOWDOWN_DISTANCE;
	// MAreal rRoadEndFraction;
	// MAreal speedStep;
	// MAreal thresholdSquared;
	// MAreal positionDiffSquared;
	// MAreal rDesiredChaseDistance;
	// MAreal pursuerSpeedFraction;
	// struct MAv4 v4PursuerTangent;
	// MAreal rTargetRoadParameter;
	// MAreal rDontCareDistance;
	// struct MAv4 v4DontCarePosition;
	// struct AIVector3FloatClass v3TargetPosition;
	// struct MAv4 v4TargetPosition;
	// struct MAv4 v4TargetTangent;
	// MAreal rPursuerDOTTargetTangents;
	// struct MAv4 v4PositionSnappedToFakeRoad;
	// struct MAv4 v4FakeRoadVectorUnit;
	// struct MAv4 v4CurrentVelocity;
	// struct MAv4 pursuersNewPositionSnappedToCurrentRoadMAv4;
	// struct AIVector3FloatClass pursuersNewPositionSnappedToCurrentRoad;
	// Hand-written from the asm (0x1148b8); VU0 maths lane by lane, fuz::fixed_list ops via the helpers above.
	struct MAv4 v4PursuerPosition = this->m_piPursuer.m_pPointer->GetPursuerPosition();
	struct AIVector3FloatClass v3PursuerPosition;
	v3PursuerPosition.m_x = AP_F4(v4PursuerPosition.m_Vector)[0];
	v3PursuerPosition.m_y = AP_F4(v4PursuerPosition.m_Vector)[1];
	v3PursuerPosition.m_z = AP_F4(v4PursuerPosition.m_Vector)[2];
	struct AIVector2FloatClass v2PursuerPosition;
	v2PursuerPosition.m_s = v3PursuerPosition.m_x;
	v2PursuerPosition.m_t = v3PursuerPosition.m_z;
	struct MAv4 v4PursuerVelocity = this->m_piPursuer.m_pPointer->GetPursuerVelocity();
	const float velS = AP_F4(v4PursuerVelocity.m_Vector)[0];
	const float velT = AP_F4(v4PursuerVelocity.m_Vector)[2];
	MAreal rPursuerSpeed = this->m_piPursuer.m_pPointer->GetPursuerSpeed();
	const MAreal rPursuerHeading = this->m_piPursuer.m_pPointer->GetPursuerHeading();
	struct MAv4 v4PursuerHeadingVector = this->m_piPursuer.m_pPointer->GetPursuerHeadingVector();
	struct AIVector2FloatClass v2PursuerHeadingVector;
	v2PursuerHeadingVector.m_s = AP_F4(v4PursuerHeadingVector.m_Vector)[0];
	v2PursuerHeadingVector.m_t = AP_F4(v4PursuerHeadingVector.m_Vector)[2];
	// signed speed = +-|velocity.xz|
	if (rPursuerSpeed < 0.0f) {
		rPursuerSpeed = -sqrtf(velS * velS + velT * velT);
	} else {
		rPursuerSpeed = sqrtf(velS * velS + velT * velT);
	}
	const MAreal rAbsPursuerSpeed = fabsf(rPursuerSpeed);
	MAreal rPursuerVelocityHeading = rPursuerHeading;
	if (1.0f < rAbsPursuerSpeed) {
		rPursuerVelocityHeading = maATan2(velS, velT);
	}

	struct AIVector2FloatClass v2TargetPosition;
	v2TargetPosition.m_s = this->m_CurrentCopControlPacket.v3TargetPosition.m_x;
	v2TargetPosition.m_t = this->m_CurrentCopControlPacket.v3TargetPosition.m_z;
	struct AIVector2FloatClass v2TargetVelocity;
	v2TargetVelocity.m_s = 0.0f;
	v2TargetVelocity.m_t = 0.0f;
	if (this->m_ChaseTargetPtr.m_pPointer != nullptr) {
		MAreal rTargetSpeed = this->m_ChaseTargetPtr.m_pPointer->GetTargetSpeed();
		struct MAv4 mav4TargetHeadingVector = this->m_ChaseTargetPtr.m_pPointer->GetTargetHeadingVector();
		struct MAv4 targetVelocity = this->m_ChaseTargetPtr.m_pPointer->GetTargetVelocity();
		float *h = AP_F4(mav4TargetHeadingVector.m_Vector);
		const float *v = AP_F4(targetVelocity.m_Vector);
		float dot = v[0] * h[0] + v[1] * h[1] + v[2] * h[2] + v[3] * h[3];
		if (dot < 0.0f) {
			for (int i = 0; i < 4; i++) {
				h[i] = h[i] * -1.0f;
			}
		}
		v2TargetVelocity.m_s = h[0] * rTargetSpeed;
		v2TargetVelocity.m_t = h[2] * rTargetSpeed;
	}
	struct AIVector2FloatClass v2PursuerToTargetVector;
	v2PursuerToTargetVector.m_s = v2TargetPosition.m_s - v2PursuerPosition.m_s;
	v2PursuerToTargetVector.m_t = v2TargetPosition.m_t - v2PursuerPosition.m_t;
	const MAreal rPursuerToTargetDistanceSquared = v2PursuerToTargetVector.m_s * v2PursuerToTargetVector.m_s + v2PursuerToTargetVector.m_t * v2PursuerToTargetVector.m_t;
	MAreal rPursuerHeadingRelativeHeadingToTarget;
	if (BITCAST(float, 0x3c23d70au) <= rPursuerToTargetDistanceSquared) {
		rPursuerHeadingRelativeHeadingToTarget = maATan2(v2PursuerToTargetVector.m_s, v2PursuerToTargetVector.m_t) - rPursuerHeading;
	} else {
		rPursuerHeadingRelativeHeadingToTarget = rPursuerHeading - rPursuerHeading;
	}
	rPursuerHeadingRelativeHeadingToTarget = CopCarWrapPi(rPursuerHeadingRelativeHeadingToTarget);
	const float oneSecS = v2TargetVelocity.m_s + v2PursuerToTargetVector.m_s;
	const float oneSecT = v2TargetVelocity.m_t + v2PursuerToTargetVector.m_t;
	const MAreal rPursuerToTargetInOneSecondDistanceSquared = oneSecS * oneSecS + oneSecT * oneSecT;
	const float toPixieS = this->m_v2PixiePosition.m_s - v2PursuerPosition.m_s;
	const float toPixieT = this->m_v2PixiePosition.m_t - v2PursuerPosition.m_t;
	const float rPursuerToPixieDistanceSquared = toPixieS * toPixieS + toPixieT * toPixieT;
	struct AIVector3FloatClass v3PixiePosition;
	v3PixiePosition.m_x = this->m_v2PixiePosition.m_s;
	v3PixiePosition.m_y = v3PursuerPosition.m_y;
	v3PixiePosition.m_z = this->m_v2PixiePosition.m_t;

	AIChasePursuerClass *pursuer = this->m_piPursuer.m_pPointer;
	AISearchRoutePathTemplateClass_AISearchRouteFinderStateClass_ &route = this->m_theCurrentRoute;
	AISearchRoutePathTemplateClass_AISearchPathFinderStateClass_ &macroPath = this->m_theCurrentMacroWaypointPath;
	AISearchRoutePathTemplateClass_AISearchPathFinderStateClass_ &microPath = this->m_theCurrentMicroPath;
	struct AIVector3FloatClass &v3TargetPosition = this->m_CurrentCopControlPacket.v3TargetPosition;
	struct AIVector3FloatClass &v3Desired = this->m_CurrentCopControlPacket.v3DesiredCopPosition;

	if (pursuer->ePursuerType == E_PURSUERTYPE_CHARACTER) {
		if (pursuer->m_ui8StepsSinceDevirtualisationCountdown != 0) {
			pursuer->m_ui8StepsSinceDevirtualisationCountdown = (uint8)(pursuer->m_ui8StepsSinceDevirtualisationCountdown - 1);
		}
		if (CopCarVehicle(this) == nullptr) {
			return;
		}
		if (bUpdateMacro || bUpdateMicro || bUpdateDrive) {
			this->UpdatePursuerCellMapState(v3PursuerPosition, rPursuerHeading);
		}
		bool isTank = CopCarIsTank(this);
		if (bUpdateMacro) {
			if (route.m_theRoute.m_allocator.m_size == 0) {
				CopCarPathClear(macroPath);
			}
			pursuer = this->m_piPursuer.m_pPointer;
			this->m_theRouteFinder.UpdateStatus(v3PixiePosition, v2PursuerHeadingVector, rPursuerSpeed, v3TargetPosition, route,
				this->m_ChaseTargetPtr.m_pPointer != nullptr, pursuer->m_bDriveAsCiv, true,
				macroPath.m_theRoute.m_allocator.m_size == 0, isTank, false, pursuer->m_ui8PermittedRoadTypeFlags == 0x1f);
		}
		this->m_pAISearchRouteFinderRoadMap->m_bIsTank = isTank;
		this->m_pAISearchRouteFinderRoadMap->m_chaseCarAntiTargetListPtr = &this->m_ChaseCarAntiTargetList;
		this->m_pAISearchRouteFinderRoadMap->m_ui8PermittedRoadTypeFlags = this->m_piPursuer.m_pPointer->m_ui8PermittedRoadTypeFlags;
		this->m_pAISearchRouteFinderRoadMap->m_bIsHelicopter = false;
		bool routeChanged = this->m_theRouteFinder.UpdateRoute(route, this->m_ChaseTargetPtr.m_pPointer != nullptr);
		pursuer = this->m_piPursuer.m_pPointer;
		if (pursuer->m_bDriveAsCiv) {
			if (routeChanged) {
				AICivilianCarClass *civilianCar = pursuer->m_pCivilianCarPtr;
				while (civilianCar->m_journey.m_segmentTypeList.m_allocator.m_size != 0) {
					civilianCar->journeyPopOriginSegment();
				}
				this->CreateJourneyFromCurrentRoute(civilianCar->m_journey);
				civilianCar->journeyRecalculateParameters();
			}
			this->m_v2PixiePosition.m_s = v2PursuerPosition.m_s;
			this->m_v2PixiePosition.m_t = v2PursuerPosition.m_t;
			return;
		}
		if (bUpdateMacro) {
			bool isRaceAI = CopCarIsRaceAI(this);
			if (macroPath.m_theRoute.m_allocator.m_size == 0) {
				CopCarPathClear(microPath);
			}
			this->m_theMacroPathFinder.UpdateStatus(this->m_theCurrentCopCellMapState, v3PixiePosition, this->m_rCurrentPixieHeading,
				this->m_rPixieSpeed, v3TargetPosition, this->m_CurrentCopControlPacket.ui8TargetHeight,
				this->m_CurrentCopControlPacket.rTargetHeading, route, macroPath, this->m_ChaseTargetPtr.m_pPointer != nullptr, isRaceAI);
		}
		this->m_theMacroPathFinder.UpdatePath(macroPath);
		this->m_theMicroPathFinder.UpdateTemporaryBlockagesPositions();
		if (bUpdateMicro) {
			if (rAbsPursuerSpeed * BITCAST(float, 0x41fc0000u) + BITCAST(float, 0x41c80000u) < rPursuerToPixieDistanceSquared) {
				this->ResetPixieToPursuer();
			}
			struct CAutoPtr_const_IVehicle_int_ targetVehicle;
			targetVehicle.m_pPointer = nullptr;
			if (this->m_ChaseTargetPtr.m_pPointer != nullptr) {
				CCharacter *targetCharacter = this->m_ChaseTargetPtr.m_pPointer->m_piTargetCharacter.m_pPointer;
				if (targetCharacter != nullptr) {
					targetVehicle = static_cast<ICharacter *>(targetCharacter)->GetVehicle__c();   // vtable[71]
				}
			}
			bool isTankMicro = CopCarIsTank(this);
			bool isRaceAI = CopCarIsRaceAI(this);
			struct CAutoPtr_const_IVehicle_int_ chaseVehicle;
			chaseVehicle.m_pPointer = CopCarVehicle(this);
			const float k = BITCAST(float, 0x3daaaaabu);   // 1/12
			struct AIVector2FloatClass v2PredictedTarget;
			v2PredictedTarget.m_s = v2TargetPosition.m_s + v2TargetVelocity.m_s * k;
			v2PredictedTarget.m_t = v2TargetPosition.m_t + v2TargetVelocity.m_t * k;
			bool newWaypoint = this->m_theMicroPathFinder.UpdateStatus(
				this->m_theCurrentCopCellMapState, chaseVehicle, targetVehicle, this->m_v2PixiePosition, this->m_rCurrentPixieHeading,
				this->m_rPixieSpeed, v2PredictedTarget, this->m_CurrentCopControlPacket.ui8TargetHeight,
				this->m_CurrentCopControlPacket.rTargetHeading, macroPath, microPath, this->m_ChaseTargetPtr.m_pPointer != nullptr,
				isTankMicro, isRaceAI);
			if (newWaypoint) {
				this->m_ui8StuckOnSameWaypointCounter = isRaceAI ? 1 : 12;
			}
		}
		this->m_pAISearchMicroPathFinderCellMap->m_rReciprocalDesiredSpeed = this->m_rReciprocalDesiredSpeed;
		if (this->m_theMicroPathFinder.UpdatePath(microPath, v2TargetPosition, this->m_CurrentCopControlPacket.ui8TargetHeight,
				this->m_CurrentCopControlPacket.rTargetHeading, this->m_ChaseTargetPtr.m_pPointer != nullptr)) {
			this->m_bPixieLost = false;
		}
		if (this->m_bPixieLost) {
			CopCarPathClear(microPath);
		}
		if (bUpdateDrive) {
			this->UpdatePixie(v2PursuerPosition, rPursuerSpeed, rPursuerHeading, v3TargetPosition, this->m_CurrentCopControlPacket.rTargetHeading,
				this->m_CurrentCopControlPacket.rTargetSpeed, rPursuerToTargetDistanceSquared, rPursuerToTargetInOneSecondDistanceSquared);
		}
		MAreal deviationRatio = 0.0f;
		if (bUpdateDrive) {
			deviationRatio = this->UpdateVehicleManipulationPacket(v3PursuerPosition, rPursuerHeading, rPursuerSpeed, rPursuerVelocityHeading,
				rPursuerToTargetDistanceSquared, rPursuerHeadingRelativeHeadingToTarget, rPursuerToTargetInOneSecondDistanceSquared);
		}
		if (0.0f < this->m_piPursuer.m_pPointer->m_rHOGMultiplier) {
			this->ApplyHandOfGod(deviationRatio);
		}
		return;
	}

	if (pursuer->ePursuerType == E_PURSUERTYPE_VIRTUAL_VEHICLE) {
		if (bSafeToDevirt) {
			pursuer->m_piPursuerVirtualVehicle.m_pPointer->SetIsSafeToDevirtualise2(true);   // vtable[19]
		}
		if (bUpdateMacro) {
			pursuer = this->m_piPursuer.m_pPointer;
			if (!pursuer->m_bAtTarget) {
				pursuer->m_piPursuerVirtualVehicle.m_pPointer->SetIsSafeToDevirtualise2(false);
				pursuer = this->m_piPursuer.m_pPointer;
			}
			this->m_theRouteFinder.UpdateStatus(v3PursuerPosition, v2PursuerHeadingVector, rPursuerSpeed, v3TargetPosition, route,
				this->m_ChaseTargetPtr.m_pPointer != nullptr, pursuer->m_bDriveAsCiv, true, false, false, false,
				pursuer->m_ui8PermittedRoadTypeFlags == 0x1f);
		}
		this->m_pAISearchRouteFinderRoadMap->m_chaseCarAntiTargetListPtr = &this->m_ChaseCarAntiTargetList;
		this->m_pAISearchRouteFinderRoadMap->m_ui8PermittedRoadTypeFlags = this->m_piPursuer.m_pPointer->m_ui8PermittedRoadTypeFlags;
		this->m_pAISearchRouteFinderRoadMap->m_bIsHelicopter = false;
		this->m_theRouteFinder.UpdateRoute(route, this->m_ChaseTargetPtr.m_pPointer != nullptr);
		if (route.m_theRoute.m_allocator.m_size == 0) {
			return;
		}
		// target position snapped to the route's last road (unless the desired position is close enough to it)
		struct MAv4 targetPositionSnappedToNearestRoadMAv4 = CopCarV4(0.0f, 0.0f, 0.0f, 1.0f);
		AI__Road__Class *lastRoad = CopCarRouteBack(route)->GetRoad();
		struct MAv4 v4Desired = CopCarV4(v3Desired.m_x, v3Desired.m_y, v3Desired.m_z, 1.0f);
		MAreal targetToNearestRoadDistSquared = 0.0f;
		float targetClosestParameterOnNearestRoad = lastRoad->closestParameter(v4Desired, targetToNearestRoadDistSquared, targetPositionSnappedToNearestRoadMAv4);
		MAreal threshold;
		if (targetClosestParameterOnNearestRoad < BITCAST(float, 0x3c23d70au) || BITCAST(float, 0x3f7d70a4u) < targetClosestParameterOnNearestRoad) {
			threshold = 400.0f;
		} else {
			threshold = 64.0f;
		}
		struct AIVector3FloatClass targetPositionSnappedToNearestRoad;
		targetPositionSnappedToNearestRoad.m_x = 0.0f;
		targetPositionSnappedToNearestRoad.m_y = 0.0f;
		targetPositionSnappedToNearestRoad.m_z = 0.0f;
		if (targetToNearestRoadDistSquared < threshold) {
			targetPositionSnappedToNearestRoad.m_x = v3Desired.m_x;
			targetPositionSnappedToNearestRoad.m_y = v3Desired.m_y;
			targetPositionSnappedToNearestRoad.m_z = v3Desired.m_z;
		} else {
			targetPositionSnappedToNearestRoad.m_x = AP_F4(targetPositionSnappedToNearestRoadMAv4.m_Vector)[0];
			targetPositionSnappedToNearestRoad.m_y = AP_F4(targetPositionSnappedToNearestRoadMAv4.m_Vector)[1];
			targetPositionSnappedToNearestRoad.m_z = AP_F4(targetPositionSnappedToNearestRoadMAv4.m_Vector)[2];
		}

		// pursuer snapped to the current road / lane
		struct MAv4 pursuersPositionSnappedToNearestRoadMAv4 = CopCarV4(0.0f, 0.0f, 0.0f, 1.0f);
		AI__Road__Class *currentRoad = CopCarRouteCurrent(route)->GetRoad();
		AI__Road__NormalLane__Class *currentLane = CopCarRouteCurrent(route)->GetLane();
		if (currentLane == nullptr) {
			currentLane = CopCarOuterLane(currentRoad, CopCarRouteCurrent(route)->GetRoadExtremity());
		}
		MAreal pursuersDistanceSquaredToNearestRoad = 0.0f;
		MAreal pursuersNearestParameterAlongNearestRoad;
		{
			struct MAv4 v4Pos = CopCarV4(v3PursuerPosition.m_x, v3PursuerPosition.m_y, v3PursuerPosition.m_z, 1.0f);
			if (currentLane != nullptr) {
				pursuersNearestParameterAlongNearestRoad = static_cast<AI__Road__Lane__Class *>(currentLane)->closestParameter(v4Pos,
					pursuersDistanceSquaredToNearestRoad, pursuersPositionSnappedToNearestRoadMAv4);
			} else {
				pursuersNearestParameterAlongNearestRoad = currentRoad->closestParameter(v4Pos, pursuersDistanceSquaredToNearestRoad,
					pursuersPositionSnappedToNearestRoadMAv4);
			}
		}
		struct AIVector3FloatClass v3NewPosition;
		v3NewPosition.m_x = AP_F4(pursuersPositionSnappedToNearestRoadMAv4.m_Vector)[0];
		v3NewPosition.m_y = AP_F4(pursuersPositionSnappedToNearestRoadMAv4.m_Vector)[1];
		v3NewPosition.m_z = AP_F4(pursuersPositionSnappedToNearestRoadMAv4.m_Vector)[2];
		this->m_piPursuer.m_pPointer->m_bAtTarget = false;

		if (this->m_ChaseTargetPtr.m_pPointer != nullptr) {
			bool farFromTarget = false;
			if (64.0f <= CopCarDist2(v3PursuerPosition.m_x - targetPositionSnappedToNearestRoad.m_x, v3PursuerPosition.m_y - targetPositionSnappedToNearestRoad.m_y,
					v3PursuerPosition.m_z - targetPositionSnappedToNearestRoad.m_z)) {
				if (64.0f <= CopCarDist2(v3PursuerPosition.m_x - v3Desired.m_x, v3PursuerPosition.m_y - v3Desired.m_y, v3PursuerPosition.m_z - v3Desired.m_z)) {
					farFromTarget = true;
				}
			}
			if (!farFromTarget) {
				// at the target: jump there and copy its motion
				const float dx = v3Desired.m_x, dy = v3Desired.m_y, dz = v3Desired.m_z;
				if (CopCarDist2(v3PursuerPosition.m_x - dx, v3PursuerPosition.m_y - dy, v3PursuerPosition.m_z - dz) < 64.0f) {
					struct MAv4 p = CopCarV4(dx, dy, dz, 1.0f);
					this->m_piPursuer.m_pPointer->m_piPursuerVirtualVehicle.m_pPointer->SetPosition(p);   // vtable[14]
				} else {
					struct MAv4 p = CopCarV4(targetPositionSnappedToNearestRoad.m_x, targetPositionSnappedToNearestRoad.m_y, targetPositionSnappedToNearestRoad.m_z, 1.0f);
					this->m_piPursuer.m_pPointer->m_piPursuerVirtualVehicle.m_pPointer->SetPosition(p);
				}
				IVirtualVehicle *virtualVehicle = this->m_piPursuer.m_pPointer->m_piPursuerVirtualVehicle.m_pPointer;
				struct MAv4 targetVelocity = this->m_ChaseTargetPtr.m_pPointer->GetTargetVelocity();
				virtualVehicle->SetVelocity(targetVelocity);   // vtable[15]
				virtualVehicle = this->m_piPursuer.m_pPointer->m_piPursuerVirtualVehicle.m_pPointer;
				MAreal targetHeading = this->m_ChaseTargetPtr.m_pPointer->GetTargetHeading();
				virtualVehicle->SetHeading(targetHeading);   // vtable[16]
				this->m_piPursuer.m_pPointer->m_bAtTarget = true;
				this->m_piPursuer.m_pPointer->m_piPursuerVirtualVehicle.m_pPointer->SetIsSafeToDevirtualise2(true);   // vtable[19]
				this->m_piPursuer.m_pPointer->m_piPursuerVirtualVehicle.m_pPointer->SetIsSafeToDevirtualise3(true);   // vtable[21]
				this->m_piPursuer.m_pPointer->m_piPursuerVirtualVehicle.m_pPointer->SetIsSafeToDevirtualise4(true);   // vtable[23]
				return;
			}
		}

		// move the current state past the states of this road the pursuer has already passed
		const bool startExtremity = CopCarRouteCurrent(route)->GetRoadExtremity() == AIExtremityStart;
		for (;;) {
			if (CopCarRouteCurrent(route)->GetRoad() != currentRoad) {
				break;
			}
			if (!startExtremity) {
				if (!(pursuersNearestParameterAlongNearestRoad <= CopCarRouteCurrent(route)->m_rEndTime + BITCAST(float, 0x3c23d70au))) {
					break;
				}
			} else {
				if (!(CopCarRouteCurrent(route)->m_rEndTime - BITCAST(float, 0x3c23d70au) <= pursuersNearestParameterAlongNearestRoad)) {
					break;
				}
			}
			if (!CopCarRouteAdvance(route)) {
				// end of the route: stop
				struct MAv4 zero = CopCarV4(0.0f, 0.0f, 0.0f, 0.0f);
				this->m_piPursuer.m_pPointer->m_piPursuerVirtualVehicle.m_pPointer->SetVelocity(zero);
				this->m_piPursuer.m_pPointer->m_piPursuerVirtualVehicle.m_pPointer->SetHeading(4.0f);
				this->m_piPursuer.m_pPointer->m_piPursuerVirtualVehicle.m_pPointer->SetIsSafeToDevirtualise2(true);
				this->m_piPursuer.m_pPointer->m_piPursuerVirtualVehicle.m_pPointer->SetIsSafeToDevirtualise3(true);
				this->m_piPursuer.m_pPointer->m_piPursuerVirtualVehicle.m_pPointer->SetIsSafeToDevirtualise4(true);
				this->ResetRouteFinding();
				return;
			}
			AI__Road__Class *roadToUse = CopCarRouteCurrent(route)->GetRoad();
			AI__Road__NormalLane__Class *laneToUse = CopCarRouteCurrent(route)->GetLane();
			if (laneToUse == nullptr) {
				laneToUse = CopCarOuterLane(roadToUse, CopCarRouteCurrent(route)->GetRoadExtremity());
			}
			struct MAv4 v4Pos = CopCarV4(v3PursuerPosition.m_x, v3PursuerPosition.m_y, v3PursuerPosition.m_z, 1.0f);
			if (laneToUse != nullptr) {
				pursuersNearestParameterAlongNearestRoad = static_cast<AI__Road__Lane__Class *>(laneToUse)->closestParameter(v4Pos,
					pursuersDistanceSquaredToNearestRoad, pursuersPositionSnappedToNearestRoadMAv4);
			} else {
				pursuersNearestParameterAlongNearestRoad = roadToUse->closestParameter(v4Pos, pursuersDistanceSquaredToNearestRoad,
					pursuersPositionSnappedToNearestRoadMAv4);
			}
			v3NewPosition.m_x = AP_F4(pursuersPositionSnappedToNearestRoadMAv4.m_Vector)[0];
			v3NewPosition.m_y = AP_F4(pursuersPositionSnappedToNearestRoadMAv4.m_Vector)[1];
			v3NewPosition.m_z = AP_F4(pursuersPositionSnappedToNearestRoadMAv4.m_Vector)[2];
		}

		AI__Road__Class *currentRoadToUse = CopCarRouteCurrent(route)->GetRoad();
		AI__Road__NormalLane__Class *currentLaneToUse = CopCarRouteCurrent(route)->GetLane();
		struct AIVector3FloatClass v3NewPixiePosition;   // the virtual vehicle's new position
		v3NewPixiePosition.m_x = 0.0f;
		v3NewPixiePosition.m_y = 0.0f;
		v3NewPixiePosition.m_z = 0.0f;
		struct AIVector3FloatClass v3NewVelocity;
		v3NewVelocity.m_x = 0.0f;
		v3NewVelocity.m_y = 0.0f;
		v3NewVelocity.m_z = 0.0f;
		struct AIVector3FloatClass v3NewHeadingVector;
		v3NewHeadingVector.m_x = 0.0f;
		v3NewHeadingVector.m_y = 0.0f;
		v3NewHeadingVector.m_z = 0.0f;
		MAreal desiredSpeed;
		if (this->m_piPursuer.m_pPointer->m_bDriveAsCiv) {
			desiredSpeed = 27.0f;
		} else {
			desiredSpeed = this->m_piPursuer.m_pPointer->m_rDesiredChaseSpeed * BITCAST(float, 0x3f666666u);
		}
		MAreal thresholdSquared;
		if (BITCAST(float, 0x3c23d70au) < pursuersNearestParameterAlongNearestRoad && pursuersNearestParameterAlongNearestRoad < BITCAST(float, 0x3f7d70a4u)) {
			thresholdSquared = 16.0f;
		} else {
			thresholdSquared = BITCAST(float, 0x3e34a234u);
		}
		const float stepFactor = BITCAST(float, 0x3c088889u);   // 1/120
		const float turnFactor = BITCAST(float, 0x3a2b92a7u);
		MAreal rNewHeading;
		if (thresholdSquared < pursuersDistanceSquaredToNearestRoad) {
			// off the road: head straight for the snapped position
			struct AIVector3FloatClass positionDiff;
			positionDiff.m_x = v3NewPosition.m_x - v3PursuerPosition.m_x;
			positionDiff.m_y = v3NewPosition.m_y - v3PursuerPosition.m_y;
			positionDiff.m_z = v3NewPosition.m_z - v3PursuerPosition.m_z;
			float thisLength = positionDiff.length();
			struct AIVector3FloatClass moveVector;
			if (thisLength == 0.0f) {
				moveVector.m_x = 0.0f;
				moveVector.m_y = 0.0f;
				moveVector.m_z = 0.0f;
			} else {
				float inv = 1.0f / thisLength;
				moveVector.m_x = positionDiff.m_x * inv;
				moveVector.m_z = positionDiff.m_z * inv;
				moveVector.m_y = positionDiff.m_y * inv;
			}
			v3NewVelocity.m_x = moveVector.m_x * desiredSpeed;
			v3NewVelocity.m_y = moveVector.m_y * desiredSpeed;
			v3NewVelocity.m_z = moveVector.m_z * desiredSpeed;
			v3NewPixiePosition.m_x = v3PursuerPosition.m_x + v3NewVelocity.m_x * stepFactor;
			v3NewPixiePosition.m_y = v3PursuerPosition.m_y + v3NewVelocity.m_y * stepFactor;
			v3NewPixiePosition.m_z = v3PursuerPosition.m_z + v3NewVelocity.m_z * stepFactor;
			// (the PS2 picks atan2 arguments on a distance test, but both branches pass the same values)
			MAreal desiredNewHeading = maATan2(v3NewVelocity.m_x, v3NewVelocity.m_z);
			MAreal rel = CopCarWrapPi(rPursuerHeading - desiredNewHeading);
			rNewHeading = desiredNewHeading + CopCarTurnStep(rel, desiredSpeed * turnFactor);
			v3NewVelocity.m_x = vu0_sin(rNewHeading) * desiredSpeed;
			v3NewVelocity.m_y = 0.0f;
			v3NewVelocity.m_z = vu0_cos(rNewHeading) * desiredSpeed;
			this->m_piPursuer.m_pPointer->m_piPursuerVirtualVehicle.m_pPointer->SetIsSafeToDevirtualise3(false);
			this->m_piPursuer.m_pPointer->m_piPursuerVirtualVehicle.m_pPointer->SetIsSafeToDevirtualise4(false);
		} else {
			// on the road: step along it until far enough ahead
			const float distanceTravelled = desiredSpeed * stepFactor;
			const float paramStep = distanceTravelled * currentRoadToUse->reciprocalLength();
			int32 paramStepCount = 0;
			float distanceActuallyMovedSquared;
			bool haveMovedBackwards;
			do {
				paramStepCount++;
				float newParam = paramStep * (float)paramStepCount;
				if (CopCarRouteCurrent(route)->GetRoadExtremity() == AIExtremityStart) {
					newParam = pursuersNearestParameterAlongNearestRoad + newParam;
				} else {
					newParam = pursuersNearestParameterAlongNearestRoad - newParam;
				}
				MAreal rCurrentSpeed = this->m_piPursuer.m_pPointer->GetPursuerSpeed();
				if (5.0f < rCurrentSpeed) {
					bool safe;
					if (CopCarRouteCurrent(route)->GetRoadExtremity() == AIExtremityStart) {
						safe = newParam * currentRoadToUse->m_length < currentRoadToUse->m_length - 10.0f;
					} else {
						safe = 10.0f < newParam * currentRoadToUse->m_length;
					}
					this->m_piPursuer.m_pPointer->m_piPursuerVirtualVehicle.m_pPointer->SetIsSafeToDevirtualise4(safe);
				} else {
					this->m_piPursuer.m_pPointer->m_piPursuerVirtualVehicle.m_pPointer->SetIsSafeToDevirtualise4(true);
				}
				if (currentLaneToUse == nullptr) {
					currentLaneToUse = CopCarOuterLane(currentRoadToUse, CopCarRouteCurrent(route)->GetRoadExtremity());
				}
				struct MAv4 position;
				if (currentLaneToUse != nullptr) {
					position = static_cast<AI__Road__Lane__Class *>(currentLaneToUse)->position(newParam);
				} else {
					position = currentRoadToUse->position(newParam);
				}
				v3NewPixiePosition.m_x = AP_F4(position.m_Vector)[0];
				v3NewPixiePosition.m_y = AP_F4(position.m_Vector)[1];
				v3NewPixiePosition.m_z = AP_F4(position.m_Vector)[2];
				struct MAv4 tangent = currentRoadToUse->tangentDirectionUnit(newParam);
				v3NewHeadingVector.m_x = AP_F4(tangent.m_Vector)[0];
				v3NewHeadingVector.m_y = AP_F4(tangent.m_Vector)[1];
				v3NewHeadingVector.m_z = AP_F4(tangent.m_Vector)[2];
				if (CopCarRouteCurrent(route)->GetRoadExtremity() == AIExtremityEnd) {
					v3NewHeadingVector.m_x = -v3NewHeadingVector.m_x;
					v3NewHeadingVector.m_y = -v3NewHeadingVector.m_y;
					v3NewHeadingVector.m_z = -v3NewHeadingVector.m_z;
				}
				haveMovedBackwards = false;
				if (0.0f < newParam && newParam < 1.0f) {
					haveMovedBackwards = true;
					const float mx = v3NewPixiePosition.m_x - v3PursuerPosition.m_x;
					const float my = v3NewPixiePosition.m_y - v3PursuerPosition.m_y;
					const float mz = v3NewPixiePosition.m_z - v3PursuerPosition.m_z;
					const float dot = v3NewHeadingVector.m_x * mx + v3NewHeadingVector.m_y * my + v3NewHeadingVector.m_z * mz;
					distanceActuallyMovedSquared = mx * mx + my * my + mz * mz;
					if (!(dot < 0.0f)) {
						haveMovedBackwards = false;
					}
				} else {
					distanceActuallyMovedSquared = distanceTravelled * distanceTravelled;
				}
			} while (BITCAST(float, 0x3727c5acu) < distanceTravelled &&
				(distanceActuallyMovedSquared < distanceTravelled * (distanceTravelled * BITCAST(float, 0x3f100000u)) || haveMovedBackwards));
			MAreal desiredNewHeading = maATan2(v3NewHeadingVector.m_x, v3NewHeadingVector.m_z);
			MAreal rel = rPursuerHeading - desiredNewHeading;
			v3NewVelocity.m_x = v3NewHeadingVector.m_x * desiredSpeed;
			v3NewVelocity.m_y = v3NewHeadingVector.m_y * desiredSpeed;
			v3NewVelocity.m_z = v3NewHeadingVector.m_z * desiredSpeed;
			rel = CopCarWrapPi(rel);
			this->m_piPursuer.m_pPointer->m_piPursuerVirtualVehicle.m_pPointer->SetIsSafeToDevirtualise3(fabsf(rel) < BITCAST(float, 0x3e2f9174u));
			rNewHeading = desiredNewHeading + CopCarTurnStep(rel, desiredSpeed * turnFactor);
			v3NewVelocity.m_x = vu0_sin(rNewHeading) * desiredSpeed;
			v3NewVelocity.m_y = 0.0f;
			v3NewVelocity.m_z = vu0_cos(rNewHeading) * desiredSpeed;
		}

		if (this->m_ChaseTargetPtr.m_pPointer != nullptr) {
			struct MAv4 pursuersNewPositionSnappedToNearestRoadMAv4 = CopCarV4(0.0f, 0.0f, 0.0f, 1.0f);
			AI__Road__Class *road = CopCarRouteCurrent(route)->GetRoad();
			struct MAv4 v4NewPos = CopCarV4(v3NewPixiePosition.m_x, v3NewPixiePosition.m_y, v3NewPixiePosition.m_z, 1.0f);
			MAreal dontCareAboutDistSquared = 0.0f;
			road->closestParameter(v4NewPos, dontCareAboutDistSquared, pursuersNewPositionSnappedToNearestRoadMAv4);
			bool bTargetIsWithinReach = false;
			if (this->m_ChaseTargetPtr.m_pPointer != nullptr &&
				CopCarDist2(v3PursuerPosition.m_x - targetPositionSnappedToNearestRoad.m_x, v3PursuerPosition.m_y - targetPositionSnappedToNearestRoad.m_y,
					v3PursuerPosition.m_z - targetPositionSnappedToNearestRoad.m_z) < 64.0f) {
				bTargetIsWithinReach = true;
			} else if (CopCarDist2(v3PursuerPosition.m_x - v3Desired.m_x, v3PursuerPosition.m_y - v3Desired.m_y, v3PursuerPosition.m_z - v3Desired.m_z) < 64.0f) {
				bTargetIsWithinReach = true;
			}
			if (bTargetIsWithinReach) {
				if (CopCarDist2(v3TargetPosition.m_x - targetPositionSnappedToNearestRoad.m_x, v3TargetPosition.m_y - targetPositionSnappedToNearestRoad.m_y,
						v3TargetPosition.m_z - targetPositionSnappedToNearestRoad.m_z) < 100.0f) {
					SpoolManager *spoolManager = (SpoolManager *)(_7hamster_g_aSingletons[0x4b]);
					bool bTargetIsWithinSpoolRadius = false;
					uint32 spoolManagerNumberOfSpoolCentres = spoolManager->spoolManagerNumberOfSpoolCentres();
					uint32 spoolManagerSpoolCentreIndex = 0;
					while (spoolManagerSpoolCentreIndex < spoolManagerNumberOfSpoolCentres) {
						struct CAutoPtr_SpoolCentre_int_ centre = spoolManager->spoolManagerSpoolCentre(spoolManagerSpoolCentreIndex);
						struct MAv2 spoolCentrePosition = centre.m_pPointer->GetSpoolCentre();
						const float cs = v3TargetPosition.m_x - spoolCentrePosition.m_Vector.v[0];
						const float ct = v3TargetPosition.m_z - spoolCentrePosition.m_Vector.v[1];
						spoolManagerSpoolCentreIndex++;
						if (cs * cs + ct * ct < 40000.0f) {
							bTargetIsWithinSpoolRadius = true;
							break;
						}
					}
					if (bTargetIsWithinSpoolRadius) {
						v3NewPixiePosition = targetPositionSnappedToNearestRoad;
					} else {
						v3NewPixiePosition.m_x = v3Desired.m_x;
						v3NewPixiePosition.m_y = v3Desired.m_y;
						v3NewPixiePosition.m_z = v3Desired.m_z;
					}
				} else {
					v3NewPixiePosition = targetPositionSnappedToNearestRoad;
				}
				struct MAv4 targetVelocity = this->m_ChaseTargetPtr.m_pPointer->GetTargetVelocity();
				v3NewVelocity.m_x = AP_F4(targetVelocity.m_Vector)[0];
				v3NewVelocity.m_y = AP_F4(targetVelocity.m_Vector)[1];
				v3NewVelocity.m_z = AP_F4(targetVelocity.m_Vector)[2];
				rNewHeading = this->m_ChaseTargetPtr.m_pPointer->GetTargetHeading();
				this->m_piPursuer.m_pPointer->m_piPursuerVirtualVehicle.m_pPointer->SetIsSafeToDevirtualise2(true);
				this->m_piPursuer.m_pPointer->m_piPursuerVirtualVehicle.m_pPointer->SetIsSafeToDevirtualise3(true);
				this->m_piPursuer.m_pPointer->m_piPursuerVirtualVehicle.m_pPointer->SetIsSafeToDevirtualise4(true);
				this->ResetRouteFinding();
				this->m_piPursuer.m_pPointer->m_bAtTarget = true;
			}
		}

		struct MAv4 newPosition = CopCarV4(v3NewPixiePosition.m_x, v3NewPixiePosition.m_y, v3NewPixiePosition.m_z, 1.0f);
		struct MAv4 newVelocity = CopCarV4(v3NewVelocity.m_x, v3NewVelocity.m_y, v3NewVelocity.m_z, 0.0f);
		IVirtualVehicle *virtualVehicle = this->m_piPursuer.m_pPointer->m_piPursuerVirtualVehicle.m_pPointer;
		virtualVehicle->SetPosition(newPosition);
		virtualVehicle->SetVelocity(newVelocity);
		virtualVehicle->SetHeading(rNewHeading);
		const float m = CAR_ROOTPIXIECHASEDISTANCEMULTIPLIER;
		this->m_v2PixiePosition.m_t = v3NewPixiePosition.m_z + v3NewVelocity.m_z * m;
		this->m_v2PixiePosition.m_s = v3NewPixiePosition.m_x + v3NewVelocity.m_x * m;
		this->m_rPixieSpeed = desiredSpeed;
		this->m_v2PixieVelocity.m_s = v3NewVelocity.m_x;
		this->m_v2PixieVelocity.m_t = v3NewVelocity.m_z;
		this->m_v2PixieHeadingVector.m_s = vu0_sin(rNewHeading);
		this->m_v2PixieHeadingVector.m_t = vu0_cos(rNewHeading);
		this->m_rCurrentPixieHeading = rNewHeading;
		return;
	}

	if (pursuer->ePursuerType != E_PURSUERTYPE_HELICOPTER) {
		return;
	}
	// helicopter
	if (this->m_ChaseTargetPtr.m_pPointer != nullptr && this->m_ChaseTargetPtr.m_pPointer->m_piTargetCharacter.m_pPointer != nullptr) {
		AIHelicopterClass *helicopter = pursuer->m_piPursuerHelicopter.m_pPointer;
		helicopter->StepHelicopterWeapon();
		struct CAutoPtr_const_CCharacter_int_ targetCharacter;
		targetCharacter.m_pPointer = this->m_ChaseTargetPtr.m_pPointer->m_piTargetCharacter.m_pPointer;
		helicopter->ShootAtFelon(targetCharacter);
	}
	if (bUpdateMacro) {
		this->m_theRouteFinder.UpdateStatus(v3PursuerPosition, v2PursuerHeadingVector, rPursuerSpeed, v3TargetPosition, route,
			this->m_ChaseTargetPtr.m_pPointer != nullptr, false, false, false, false, true, false);
	}
	this->m_pAISearchRouteFinderRoadMap->m_chaseCarAntiTargetListPtr = &this->m_ChaseCarAntiTargetList;
	this->m_pAISearchRouteFinderRoadMap->m_ui8PermittedRoadTypeFlags = this->m_piPursuer.m_pPointer->m_ui8PermittedRoadTypeFlags;
	this->m_pAISearchRouteFinderRoadMap->m_bIsHelicopter = true;
	this->m_theRouteFinder.UpdateRoute(route, this->m_ChaseTargetPtr.m_pPointer != nullptr);
	if (route.m_theRoute.m_allocator.m_size == 0) {
		AIHelicopterClass *helicopter = this->m_piPursuer.m_pPointer->m_piPursuerHelicopter.m_pPointer;
		AP_SET4(helicopter->m_v4DesiredVelocity.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		this->m_piPursuer.m_pPointer->m_piPursuerHelicopter.m_pPointer->UpdateHelicopterMotion();
		return;
	}
	const float roadHeight = 20.0f;
	// target snapped to the route's last road, lifted by 20
	struct MAv4 targetPositionSnappedToNearestRoadMAv4 = CopCarV4(0.0f, 0.0f, 0.0f, 1.0f);
	AI__Road__Class *lastRoad = CopCarRouteBack(route)->GetRoad();
	struct MAv4 v4Target = CopCarV4(v3TargetPosition.m_x, v3TargetPosition.m_y, v3TargetPosition.m_z, 1.0f);
	MAreal targetToNearestRoadDistSquared = 0.0f;
	lastRoad->closestParameter(v4Target, targetToNearestRoadDistSquared, targetPositionSnappedToNearestRoadMAv4);
	{
		float *t = AP_F4(targetPositionSnappedToNearestRoadMAv4.m_Vector);
		t[0] = t[0] + 0.0f;
		t[1] = t[1] + roadHeight;
		t[2] = t[2] + 0.0f;
		t[3] = t[3] + 0.0f;
	}
	struct AIVector3FloatClass targetPositionSnappedToNearestRoad;
	targetPositionSnappedToNearestRoad.m_x = AP_F4(targetPositionSnappedToNearestRoadMAv4.m_Vector)[0];
	targetPositionSnappedToNearestRoad.m_y = AP_F4(targetPositionSnappedToNearestRoadMAv4.m_Vector)[1];
	targetPositionSnappedToNearestRoad.m_z = AP_F4(targetPositionSnappedToNearestRoadMAv4.m_Vector)[2];
	// pursuer (lowered by 20) snapped to the current road, lifted back by 20
	struct MAv4 pursuersPositionSnappedToNearestRoadMAv4 = CopCarV4(0.0f, 0.0f, 0.0f, 1.0f);
	MAreal pursuersDistanceSquaredToNearestRoad = 0.0f;
	MAreal pursuersNearestParameterAlongNearestRoad;
	struct AIVector3FloatClass pursuersPositionSnappedToNearestRoad;
	{
		AI__Road__Class *road = CopCarRouteCurrent(route)->GetRoad();
		struct MAv4 v4Pos = CopCarV4(v3PursuerPosition.m_x, v3PursuerPosition.m_y - roadHeight, v3PursuerPosition.m_z, 1.0f);
		pursuersNearestParameterAlongNearestRoad = road->closestParameter(v4Pos, pursuersDistanceSquaredToNearestRoad, pursuersPositionSnappedToNearestRoadMAv4);
		float *p = AP_F4(pursuersPositionSnappedToNearestRoadMAv4.m_Vector);
		p[0] = p[0] + 0.0f;
		p[1] = p[1] + roadHeight;
		p[2] = p[2] + 0.0f;
		p[3] = p[3] + 0.0f;
		pursuersPositionSnappedToNearestRoad.m_x = p[0];
		pursuersPositionSnappedToNearestRoad.m_y = p[1];
		pursuersPositionSnappedToNearestRoad.m_z = p[2];
	}
	{
		const bool startExtremity = CopCarRouteCurrent(route)->GetRoadExtremity() == AIExtremityStart;
		AI__Road__Class *currentRoad = CopCarRouteCurrent(route)->GetRoad();
		for (;;) {
			if (CopCarRouteCurrent(route)->GetRoad() != currentRoad) {
				break;
			}
			if (!startExtremity) {
				if (!(pursuersNearestParameterAlongNearestRoad <= CopCarRouteCurrent(route)->m_rEndTime + BITCAST(float, 0x3c23d70au))) {
					break;
				}
			} else {
				if (!(CopCarRouteCurrent(route)->m_rEndTime - BITCAST(float, 0x3c23d70au) <= pursuersNearestParameterAlongNearestRoad)) {
					break;
				}
			}
			if (!CopCarRouteAdvance(route)) {
				break;
			}
			AI__Road__Class *road = CopCarRouteCurrent(route)->GetRoad();
			struct MAv4 v4Pos = CopCarV4(v3PursuerPosition.m_x, v3PursuerPosition.m_y - roadHeight, v3PursuerPosition.m_z, 1.0f);
			pursuersNearestParameterAlongNearestRoad = road->closestParameter(v4Pos, pursuersDistanceSquaredToNearestRoad, pursuersPositionSnappedToNearestRoadMAv4);
			float *p = AP_F4(pursuersPositionSnappedToNearestRoadMAv4.m_Vector);
			p[0] = p[0] + 0.0f;
			p[1] = p[1] + roadHeight;
			p[2] = p[2] + 0.0f;
			p[3] = p[3] + 0.0f;
			pursuersPositionSnappedToNearestRoad.m_x = p[0];
			pursuersPositionSnappedToNearestRoad.m_y = p[1];
			pursuersPositionSnappedToNearestRoad.m_z = p[2];
		}
	}
	struct AIVector3FloatClass v3NewPosition = v3PursuerPosition;
	struct AIVector3FloatClass v3NewVelocity;
	v3NewVelocity.m_x = 0.0f;
	v3NewVelocity.m_y = 0.0f;
	v3NewVelocity.m_z = 0.0f;
	struct AIVector3FloatClass positionDiff;
	positionDiff.m_x = 0.0f;
	positionDiff.m_y = 0.0f;
	positionDiff.m_z = 0.0f;
	pursuer = this->m_piPursuer.m_pPointer;
	const MAreal rDesiredChaseSpeed = pursuer->m_rDesiredChaseSpeed;
	MAreal desiredSpeed = rDesiredChaseSpeed;
	if (this->m_ChaseTargetPtr.m_pPointer != nullptr) {
		positionDiff.m_x = v3TargetPosition.m_x - v3PursuerPosition.m_x;
		positionDiff.m_y = v3TargetPosition.m_y - v3PursuerPosition.m_y;
		positionDiff.m_z = v3TargetPosition.m_z - v3PursuerPosition.m_z;
		float positionDiffSquared = CopCarDist2(positionDiff.m_x, positionDiff.m_y, positionDiff.m_z);
		// AIChasePursuerClass::GetDesiredChaseDistance (inlined)
		MAreal rDesiredChaseDistance = 50.0f;
		if (pursuer->ePursuerType != E_PURSUERTYPE_HELICOPTER) {
			rDesiredChaseDistance = pursuer->m_rDesiredChaseDistance;
		}
		float excess = positionDiffSquared - rDesiredChaseDistance * rDesiredChaseDistance;
		if (excess < 0.0f) {
			excess = 0.0f;
		}
		const float f = desiredSpeed * BITCAST(float, 0x3a86285au);
		desiredSpeed = f * excess - f * 225.0f;
	}
	if (desiredSpeed < 0.0f) {
		desiredSpeed = 0.0f;
	} else if (rDesiredChaseSpeed < desiredSpeed) {
		desiredSpeed = rDesiredChaseSpeed;
	}
	MAreal rRoadEndFraction = pursuersNearestParameterAlongNearestRoad;
	const MAreal rCurrentSpeed = this->m_piPursuer.m_pPointer->GetPursuerSpeed();
	if (CopCarRouteCurrent(route)->GetRoadExtremity() == AIExtremityEnd) {
		rRoadEndFraction = 1.0f - pursuersNearestParameterAlongNearestRoad;
	}
	{
		AI__Road__Class *road = CopCarRouteCurrent(route)->GetRoad();
		float reciprocal = road->reciprocalLength();
		if (1.0f < rRoadEndFraction + reciprocal * 25.0f && 45.0f < desiredSpeed) {
			// near the road end: slow down unless the target's road continues the same way
			struct MAv4 v4PursuerTangent = road->tangentDirectionUnit(pursuersNearestParameterAlongNearestRoad);
			if (CopCarRouteCurrent(route)->GetRoadExtremity() == AIExtremityEnd) {
				float *p = AP_F4(v4PursuerTangent.m_Vector);
				for (int i = 0; i < 4; i++) {
					p[i] = p[i] * -1.0f;
				}
			}
			struct MAv4 v4DontCarePosition = CopCarV4(0.0f, 0.0f, 0.0f, 0.0f);
			struct MAv4 v4TargetPosition = CopCarV4(v3TargetPosition.m_x, v3TargetPosition.m_y, v3TargetPosition.m_z, 0.0f);
			MAreal rTargetRoadParameter = 0.0f;
			MAreal rDontCareDistance = 0.0f;
			AI__Road__Class *targetRoad = AI__Game__driver4Ptr()->m_AIAtlas.closestRoadPtr(v4TargetPosition, rTargetRoadParameter, rDontCareDistance,
				v4DontCarePosition, true, true);
			struct MAv4 v4TargetTangent = targetRoad->tangentDirectionUnit(rTargetRoadParameter);
			float *t = AP_F4(v4TargetTangent.m_Vector);
			if (0.5f < rTargetRoadParameter) {
				for (int i = 0; i < 4; i++) {
					t[i] = t[i] * -1.0f;
				}
			}
			const float *p = AP_F4(v4PursuerTangent.m_Vector);
			float rPursuerDOTTargetTangents = p[0] * t[0] + p[1] * t[1] + p[2] * t[2] + p[3] * t[3];
			if (rPursuerDOTTargetTangents < 0.0f) {
				rPursuerDOTTargetTangents = 0.0f;
			}
			desiredSpeed = 45.0f + (desiredSpeed - 45.0f) * rPursuerDOTTargetTangents;
		}
	}
	const float speedStep = (rCurrentSpeed + 1.0f) * BITCAST(float, 0x3b888889u);
	if (desiredSpeed < rCurrentSpeed - speedStep) {
		desiredSpeed = rCurrentSpeed - speedStep;
	} else if (rCurrentSpeed + speedStep < desiredSpeed) {
		desiredSpeed = rCurrentSpeed + speedStep;
	}
	const float stepFactor = BITCAST(float, 0x3c088889u);   // 1/120
	float rNewHeading = 0.0f;
	{
		pursuer = this->m_piPursuer.m_pPointer;
		const float threshold = (desiredSpeed + speedStep + 1.0f) * stepFactor;
		const float thresholdSquared = threshold * threshold;
		const float *s = AP_F4(pursuer->m_piPursuerHelicopter.m_pPointer->m_v4PositionSnappedToRoad.m_Vector);
		float snappedOld[4] = {s[0], s[1], s[2], s[3]};
		float snappedNew[4] = {pursuersPositionSnappedToNearestRoad.m_x, pursuersPositionSnappedToNearestRoad.m_y, pursuersPositionSnappedToNearestRoad.m_z, 1.0f};
		float d[4];
		for (int i = 0; i < 4; i++) {
			d[i] = snappedNew[i] - snappedOld[i];
		}
		const float diffSquared = d[0] * d[0] + d[1] * d[1] + d[2] * d[2] + d[3] * d[3];
		if (1.0f < diffSquared && thresholdSquared < diffSquared) {
			// the road snap jumped: follow the fake road between the old and new snapped points
			const float len = sqrtf(diffSquared);
			if (BITCAST(float, 0x3727c5acu) < len) {
				const float inv = 1.0f / len;
				float u[4];   // v4FakeRoadVectorUnit
				for (int i = 0; i < 4; i++) {
					u[i] = d[i] * inv;
				}
				const float a = v3PursuerPosition.m_x * u[0] + v3PursuerPosition.m_y * u[1] + v3PursuerPosition.m_z * u[2];
				const float b = snappedOld[0] * u[0] + snappedOld[1] * u[1] + snappedOld[2] * u[2] + snappedOld[3] * u[3];
				const float along = a - b;
				float v4PositionSnappedToFakeRoad[4];
				for (int i = 0; i < 4; i++) {
					v4PositionSnappedToFakeRoad[i] = snappedOld[i] + u[i] * along;
				}
				AP_SET4(pursuer->m_piPursuerHelicopter.m_pPointer->m_v4PositionSnappedToRoad.m_Vector, v4PositionSnappedToFakeRoad[0],
					v4PositionSnappedToFakeRoad[1], v4PositionSnappedToFakeRoad[2], v4PositionSnappedToFakeRoad[3]);
				v3NewVelocity.m_x = u[0] * desiredSpeed;
				v3NewVelocity.m_y = u[1] * desiredSpeed;
				v3NewVelocity.m_z = u[2] * desiredSpeed;
				v3NewPosition.m_x = v4PositionSnappedToFakeRoad[0] + v3NewVelocity.m_x * stepFactor;
				v3NewPosition.m_y = v4PositionSnappedToFakeRoad[1] + v3NewVelocity.m_y * stepFactor;
				v3NewPosition.m_z = v4PositionSnappedToFakeRoad[2] + v3NewVelocity.m_z * stepFactor;
				rNewHeading = maATan2(v3NewVelocity.m_x, v3NewVelocity.m_z);
			}
		} else {
			AP_SET4(pursuer->m_piPursuerHelicopter.m_pPointer->m_v4PositionSnappedToRoad.m_Vector, pursuersPositionSnappedToNearestRoad.m_x,
				pursuersPositionSnappedToNearestRoad.m_y, pursuersPositionSnappedToNearestRoad.m_z, 1.0f);
			AI__Road__Class *road = CopCarRouteCurrent(route)->GetRoad();
			float reciprocal = road->reciprocalLength();
			const float paramStep = desiredSpeed * reciprocal * stepFactor;
			float newParam;
			if (CopCarRouteCurrent(route)->GetRoadExtremity() == AIExtremityStart) {
				newParam = pursuersNearestParameterAlongNearestRoad + paramStep;
			} else {
				newParam = pursuersNearestParameterAlongNearestRoad - paramStep;
			}
			struct MAv4 position = road->position(newParam);
			v3NewPosition.m_x = AP_F4(position.m_Vector)[0] + 0.0f;
			v3NewPosition.m_y = AP_F4(position.m_Vector)[1] + roadHeight;
			v3NewPosition.m_z = AP_F4(position.m_Vector)[2] + 0.0f;
			struct MAv4 tangent = road->tangentDirectionUnit(newParam);
			struct AIVector3FloatClass v3NewHeadingVector;
			v3NewHeadingVector.m_x = AP_F4(tangent.m_Vector)[0];
			v3NewHeadingVector.m_y = AP_F4(tangent.m_Vector)[1];
			v3NewHeadingVector.m_z = AP_F4(tangent.m_Vector)[2];
			if (CopCarRouteCurrent(route)->GetRoadExtremity() == AIExtremityEnd) {
				v3NewHeadingVector.m_x = -v3NewHeadingVector.m_x;
				v3NewHeadingVector.m_y = -v3NewHeadingVector.m_y;
				v3NewHeadingVector.m_z = -v3NewHeadingVector.m_z;
			}
			rNewHeading = maATan2(v3NewHeadingVector.m_x, v3NewHeadingVector.m_z);
			v3NewVelocity.m_x = v3NewHeadingVector.m_x * desiredSpeed;
			v3NewVelocity.m_y = v3NewHeadingVector.m_y * desiredSpeed;
			v3NewVelocity.m_z = v3NewHeadingVector.m_z * desiredSpeed;
		}
	}
	MAreal rel;
	if (this->m_ChaseTargetPtr.m_pPointer == nullptr) {
		rel = rPursuerHeading - rNewHeading;
	} else {
		struct MAv4 v4CurrentVelocity = this->m_piPursuer.m_pPointer->m_piPursuerHelicopter.m_pPointer->GetVelocity();   // vtable[8]
		const float *cv = AP_F4(v4CurrentVelocity.m_Vector);
		if (v3NewVelocity.m_x * cv[0] + v3NewVelocity.m_y * cv[1] + v3NewVelocity.m_z * cv[2] < 0.0f) {
			v3NewVelocity.m_x = 0.0f;
			v3NewVelocity.m_y = 0.0f;
			v3NewVelocity.m_z = 0.0f;
			rNewHeading = maATan2(positionDiff.m_x, positionDiff.m_z);
		}
		rel = rPursuerHeading - rNewHeading;
	}
	rel = CopCarWrapPi(rel);
	rNewHeading = rNewHeading + CopCarTurnStep(rel, BITCAST(float, 0x3b4de32fu));
	if (this->m_ChaseTargetPtr.m_pPointer != nullptr) {
		struct MAv4 pursuersNewPositionSnappedToCurrentRoadMAv4 = CopCarV4(0.0f, 0.0f, 0.0f, 1.0f);
		AI__Road__Class *road = CopCarRouteCurrent(route)->GetRoad();
		struct MAv4 v4NewPos = CopCarV4(v3NewPosition.m_x, v3NewPosition.m_y - roadHeight, v3NewPosition.m_z, 1.0f);
		MAreal dontCare = 0.0f;
		road->closestParameter(v4NewPos, dontCare, pursuersNewPositionSnappedToCurrentRoadMAv4);
		const float *n = AP_F4(pursuersNewPositionSnappedToCurrentRoadMAv4.m_Vector);
		if (CopCarDist2(n[0] - targetPositionSnappedToNearestRoad.m_x, n[1] - targetPositionSnappedToNearestRoad.m_y,
				n[2] - targetPositionSnappedToNearestRoad.m_z) < 2.0f) {
			v3NewVelocity.m_z = 0.0f;
			v3NewVelocity.m_x = 0.0f;
			v3NewVelocity.m_y = 0.0f;
			this->ResetRouteFinding();
		}
	}
	{
		AIHelicopterClass *helicopter = this->m_piPursuer.m_pPointer->m_piPursuerHelicopter.m_pPointer;
		AP_SET4(helicopter->m_v4DesiredPosition.m_Vector, v3NewPosition.m_x, v3NewPosition.m_y - helicopter->m_rFallenSoFar, v3NewPosition.m_z, 1.0f);
		helicopter = this->m_piPursuer.m_pPointer->m_piPursuerHelicopter.m_pPointer;
		AP_SET4(helicopter->m_v4DesiredVelocity.m_Vector, v3NewVelocity.m_x, v3NewVelocity.m_y, v3NewVelocity.m_z, 0.0f);
		this->m_piPursuer.m_pPointer->m_piPursuerHelicopter.m_pPointer->m_rDesiredHeading = rNewHeading;
		this->m_piPursuer.m_pPointer->m_piPursuerHelicopter.m_pPointer->UpdateHelicopterMotion();
	}
}

// 0x117d18 AICopCarAIClass::SetCopTargetPacket
void AICopCarAIClass::SetCopTargetPacket(struct AICopControlPacketClass &inCopControlPacket) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AIVector3FloatClass v3PursuerPosition;
	// MAreal result;
	// struct AICopControlPacketClass &_ctor_arg;
	// struct AIVector3FloatClass &rhs;
  bool bNewtarget2;
  MAv4 pursuerPosition;
  float fVar3;
  float fVar4;
  float fVar5;
  
  if ((this->m_ChaseTargetPtr).m_pPointer != nullptr) {
    pursuerPosition = ((AIChasePursuerClass *)((this->m_piPursuer).m_pPointer))->GetPursuerPosition();
    fVar5 = (this->m_CurrentCopControlPacket).v3TargetPosition.m_x - AP_F4(pursuerPosition.m_Vector)[0];
    fVar4 = (this->m_CurrentCopControlPacket).v3TargetPosition.m_y - AP_F4(pursuerPosition.m_Vector)[1];
    fVar3 = (this->m_CurrentCopControlPacket).v3TargetPosition.m_z - AP_F4(pursuerPosition.m_Vector)[2];
    if (fVar5 * fVar5 + fVar4 * fVar4 + fVar3 * fVar3 < 1.0f) {
      this->ResetRouteFinding();
    }
    (this->m_CurrentCopControlPacket).v3DesiredCopPosition.m_x =
         (inCopControlPacket.v3DesiredCopPosition).m_x;
    (this->m_CurrentCopControlPacket).v3DesiredCopPosition.m_y =
         (inCopControlPacket.v3DesiredCopPosition).m_y;
    (this->m_CurrentCopControlPacket).v3DesiredCopPosition.m_z =
         (inCopControlPacket.v3DesiredCopPosition).m_z;
    (this->m_CurrentCopControlPacket).v3TargetPosition.m_x =
         (inCopControlPacket.v3TargetPosition).m_x;
    (this->m_CurrentCopControlPacket).v3TargetPosition.m_y =
         (inCopControlPacket.v3TargetPosition).m_y;
    (this->m_CurrentCopControlPacket).v3TargetPosition.m_z =
         (inCopControlPacket.v3TargetPosition).m_z;
    (this->m_CurrentCopControlPacket).rTargetHeading = inCopControlPacket.rTargetHeading;
    (this->m_CurrentCopControlPacket).rTargetSpeed = inCopControlPacket.rTargetSpeed;
    (this->m_CurrentCopControlPacket).ui8TargetHeight = inCopControlPacket.ui8TargetHeight;
    (this->m_CurrentCopControlPacket).rFollowingDistance = inCopControlPacket.rFollowingDistance;
    (this->m_CurrentCopControlPacket).rThrustOverride = inCopControlPacket.rThrustOverride;
    (this->m_CurrentCopControlPacket).rSteerOverride = inCopControlPacket.rSteerOverride;
    (this->m_CurrentCopControlPacket).m_bRamAtEnd = inCopControlPacket.m_bRamAtEnd;
    bNewtarget2 = inCopControlPacket.bNewtarget;
    (this->m_CurrentCopControlPacket).bNewtarget = bNewtarget2;
    if (bNewtarget2 != false) {
      this->m_bNewTargetSet = true;
    }
  }
  return;
}

// 0x117e68 AICopCarAIClass::ResetPathFinding
void AICopCarAIClass::ResetPathFinding() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  size_t sVar3;
  int iVar4;
  
  ((AISearchMacroPathFinderClass *)(&this->m_theMacroPathFinder))->Cleanup();
  ((AISearchMicroPathFinderClass *)(&this->m_theMicroPathFinder))->Cleanup();
  iVar4 = (this->m_theCurrentMacroWaypointPath).m_theRoute.m_allocator.m_size - 1;
  if (iVar4 != -1) {
    do {
      pfVar1 = (this->m_theCurrentMacroWaypointPath).m_theRoute.m_end.prev;
      iVar4 = iVar4 + -1;
      pfVar2 = pfVar1->prev;
      pfVar1->prev = (this->m_theCurrentMacroWaypointPath).m_theRoute.m_allocator.m_next_free;
      (this->m_theCurrentMacroWaypointPath).m_theRoute.m_allocator.m_next_free = pfVar1;
      sVar3 = (this->m_theCurrentMacroWaypointPath).m_theRoute.m_allocator.m_size;
      (this->m_theCurrentMacroWaypointPath).m_theRoute.m_allocator.m_num_freed =
           (this->m_theCurrentMacroWaypointPath).m_theRoute.m_allocator.m_num_freed + 1;
      (this->m_theCurrentMacroWaypointPath).m_theRoute.m_allocator.m_size = sVar3 - 1;
      pfVar2->next = &(this->m_theCurrentMacroWaypointPath).m_theRoute.m_end;
      (this->m_theCurrentMacroWaypointPath).m_theRoute.m_end.prev = pfVar2;
    } while (iVar4 != -1);
  }
  iVar4 = (this->m_theCurrentMicroPath).m_theRoute.m_allocator.m_size - 1;
  if (iVar4 != -1) {
    do {
      pfVar1 = (this->m_theCurrentMicroPath).m_theRoute.m_end.prev;
      iVar4 = iVar4 + -1;
      pfVar2 = pfVar1->prev;
      pfVar1->prev = (this->m_theCurrentMicroPath).m_theRoute.m_allocator.m_next_free;
      (this->m_theCurrentMicroPath).m_theRoute.m_allocator.m_next_free = pfVar1;
      sVar3 = (this->m_theCurrentMicroPath).m_theRoute.m_allocator.m_size;
      (this->m_theCurrentMicroPath).m_theRoute.m_allocator.m_num_freed =
           (this->m_theCurrentMicroPath).m_theRoute.m_allocator.m_num_freed + 1;
      (this->m_theCurrentMicroPath).m_theRoute.m_allocator.m_size = sVar3 - 1;
      pfVar2->next = &(this->m_theCurrentMicroPath).m_theRoute.m_end;
      (this->m_theCurrentMicroPath).m_theRoute.m_end.prev = pfVar2;
    } while (iVar4 != -1);
  }
  return;
}

// 0x117f68 AICopCarAIClass::CreateJourneyFromCurrentRoute
void AICopCarAIClass::CreateJourneyFromCurrentRoute(struct AI__Civilian__Journey__Class &destinationJourney) {
	// locals in the PS2 build (incl. inlined callees):
	// int32 lanesAdded;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AISearchRouteFinderStateClass_200_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// Hand-written from the asm (0x117f68): junction exits and the lanes the route starts or ends on, up to 5 lanes.
	struct fixed_list_node_pointers *end = &this->m_theCurrentRoute.m_theRoute.m_end;
	int32 lanesAdded = 0;
	for (struct fixed_list_node_pointers *i = end->next; i != end; i = i->next) {
		AISearchRouteFinderStateClass &state = ((struct fixed_list_node_AISearchRouteFinderStateClass_ *)i)->value;
		struct AI__Road__NormalLane__Junction__Exit__Class *exit = state.GetJunctionExit();
		if (exit != nullptr) {
			if (!destinationJourney.addRoadNormalLaneJunctionExitPossible()) {
				return;
			}
			destinationJourney.addRoadNormalLaneJunctionExit(*exit);
		}
		float endTime = state.m_rEndTime;
		if (!(1.0f - endTime < BITCAST(float, 0x3727c5acu) || endTime < BITCAST(float, 0x3727c5acu))) {   // 1e-5
			continue;
		}
		struct AI__Road__NormalLane__Class *lane = state.GetLane();
		if (!destinationJourney.addRoadNormalLanePossible()) {
			return;
		}
		lanesAdded++;
		AIExtremityEnum extremity = state.GetRoadExtremity();
		destinationJourney.addRoadNormalLane(*lane, extremity == AIExtremityEnd);
		if (!(lanesAdded < 5)) {
			return;
		}
	}
}

// 0x118098 AICopCarAIClass::ResetPixieToPursuer
void AICopCarAIClass::ResetPixieToPursuer() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 pursuerPos;
	// struct MAv4 pursuerVel;
	// struct AIVector2FloatClass v2PurserPos;
	// struct AIVector2FloatClass v2PurserVel;
	// float s;
	// float t;
	// MAreal result;
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  size_t sVar3;
  uint8 uVar4;
  MAv4 MVar5;
  MAv4 pursuerVelocity;
  int iVar7;
  MAreal MVar8;
  float t;
  
  MVar5 = ((AIChasePursuerClass *)((this->m_piPursuer).m_pPointer))->GetPursuerPosition();
  pursuerVelocity = ((AIChasePursuerClass *)((this->m_piPursuer).m_pPointer))->GetPursuerVelocity();
  t = AP_F4(pursuerVelocity.m_Vector)[0] * CAR_ROOTPIXIECHASEDISTANCEMULTIPLIER;
  (this->m_v2PixiePosition).m_t =
       AP_F4(MVar5.m_Vector)[2] + AP_F4(pursuerVelocity.m_Vector)[2] * CAR_ROOTPIXIECHASEDISTANCEMULTIPLIER;
  (this->m_v2PixiePosition).m_s = AP_F4(MVar5.m_Vector)[0] + t;
  (this->m_v2PixieVelocity).m_s = AP_F4(pursuerVelocity.m_Vector)[0];
  (this->m_v2PixieVelocity).m_t = AP_F4(pursuerVelocity.m_Vector)[2];
  MVar8 = ((AIChasePursuerClass *)((this->m_piPursuer).m_pPointer))->GetPursuerSpeed();
  this->m_rPixieSpeed = ABS(MVar8);
  MVar8 = ((AIChasePursuerClass *)((this->m_piPursuer).m_pPointer))->GetPursuerHeading();
  this->m_rPredominantPixieHeadingDirection = MVar8;
  this->m_rCurrentPixieHeading = MVar8;
  MVar5 = ((AIChasePursuerClass *)((this->m_piPursuer).m_pPointer))->GetPursuerHeadingVector();
  (this->m_v2PixieHeadingVector).m_s = AP_F4(MVar5.m_Vector)[0];
  MVar5 = ((AIChasePursuerClass *)((this->m_piPursuer).m_pPointer))->GetPursuerHeadingVector();
  (this->m_v2PixieHeadingVector).m_t = AP_F4(MVar5.m_Vector)[2];
  ((AISearchMicroPathFinderClass *)(&this->m_theMicroPathFinder))->Cleanup();
  iVar7 = (this->m_theCurrentMicroPath).m_theRoute.m_allocator.m_size - 1;
  if (iVar7 != -1) {
    do {
      pfVar1 = (this->m_theCurrentMicroPath).m_theRoute.m_end.prev;
      iVar7 = iVar7 + -1;
      pfVar2 = pfVar1->prev;
      pfVar1->prev = (this->m_theCurrentMicroPath).m_theRoute.m_allocator.m_next_free;
      (this->m_theCurrentMicroPath).m_theRoute.m_allocator.m_next_free = pfVar1;
      sVar3 = (this->m_theCurrentMicroPath).m_theRoute.m_allocator.m_size;
      (this->m_theCurrentMicroPath).m_theRoute.m_allocator.m_num_freed =
           (this->m_theCurrentMicroPath).m_theRoute.m_allocator.m_num_freed + 1;
      (this->m_theCurrentMicroPath).m_theRoute.m_allocator.m_size = sVar3 - 1;
      pfVar2->next = &(this->m_theCurrentMicroPath).m_theRoute.m_end;
      (this->m_theCurrentMicroPath).m_theRoute.m_end.prev = pfVar2;
    } while (iVar7 != -1);
  }
  this->m_bPixieLost = true;
  this->m_uiHardSteerCounter = '\0';
  this->m_bBrakeToSkid = false;
  uVar4 = this->m_ui8StuckOnSameWaypointCounter + 0xff;
  this->m_ui8StuckOnSameWaypointCounter = uVar4;
  if (uVar4 == '\0') {
    this->m_ui8StuckOnSameWaypointCounter = '\f';
    ((AISearchRouteFinderClass *)(&this->m_theRouteFinder))->Cleanup();
    iVar7 = (this->m_theCurrentRoute).m_theRoute.m_allocator.m_size - 1;
    if (iVar7 != -1) {
      do {
        pfVar1 = (this->m_theCurrentRoute).m_theRoute.m_end.prev;
        iVar7 = iVar7 + -1;
        pfVar2 = pfVar1->prev;
        pfVar1->prev = (this->m_theCurrentRoute).m_theRoute.m_allocator.m_next_free;
        (this->m_theCurrentRoute).m_theRoute.m_allocator.m_next_free = pfVar1;
        sVar3 = (this->m_theCurrentRoute).m_theRoute.m_allocator.m_size;
        (this->m_theCurrentRoute).m_theRoute.m_allocator.m_num_freed =
             (this->m_theCurrentRoute).m_theRoute.m_allocator.m_num_freed + 1;
        (this->m_theCurrentRoute).m_theRoute.m_allocator.m_size = sVar3 - 1;
        pfVar2->next = &(this->m_theCurrentRoute).m_theRoute.m_end;
        (this->m_theCurrentRoute).m_theRoute.m_end.prev = pfVar2;
      } while (iVar7 != -1);
    }
    this->ResetPathFinding();
  }
  return;
}

// Inlined on the PS2 (AISearchPathFinderCellMapPortalList.h, fuz::fixed_list): helpers for UpdatePixie.
static float CopCarWrapPi(float x) {
	if (BITCAST(float, 0x40490fdbu) < x) {
		x = x - BITCAST(float, 0x40c90fdbu);
	} else if (x < BITCAST(float, 0xc0490fdbu)) {
		x = x + BITCAST(float, 0x40c90fdbu);
	}
	return x;
}

static AISearchPathFinderCellMapPortalClass *CopCarCurrentPortal(AICopCarAIClass *cop) {
	AISearchPathFinderCellMapPortalListClass *list = cop->m_thePortalListPointer;
	uint8 index = cop->m_ui8CurrentPortalIndex;
	if ((int8)index < 0) {
		return nullptr;
	}
	int8 offsetIndex = (int8)(uint8)(index - list->m_ui8LowerPortalIndex);
	if (index < list->m_ui8LowerPortalIndex) {
		offsetIndex = (int8)(uint8)(offsetIndex - 0x80);
	}
	if (!(offsetIndex < 16)) {
		return nullptr;
	}
	struct fixed_list_node_pointers *end = &list->m_thePortalList.m_end;
	for (struct fixed_list_node_pointers *i = end->next; i != end; i = i->next) {
		if (offsetIndex == 0) {
			return &((struct fixed_list_node_AISearchPathFinderCellMapPortalClass_ *)i)->value;
		}
		offsetIndex = (int8)(uint8)(offsetIndex - 1);
	}
	return nullptr;
}

static AISearchPathFinderStateClass *CopCarPortalBack(AISearchPathFinderCellMapPortalClass *portal) {
	return &((struct fixed_list_node_AISearchPathFinderStateClass_ *)portal->m_PortalStateList.m_end.prev)->value;
}

static AISearchPathFinderStateClass *CopCarPortalStateAt(AISearchPathFinderCellMapPortalClass *portal, uint32 index) {
	struct fixed_list_node_pointers *end = &portal->m_PortalStateList.m_end;
	for (struct fixed_list_node_pointers *i = end->next; i != end; i = i->next) {
		if (index == 0) {
			return &((struct fixed_list_node_AISearchPathFinderStateClass_ *)i)->value;
		}
		index--;
	}
	return nullptr;
}

static AISearchPathFinderStateClass *CopCarPathCurrent(AISearchRoutePathTemplateClass_AISearchPathFinderStateClass_ &path) {
	if (path.m_theRoute.m_allocator.m_size == 0) {
		return nullptr;
	}
	struct fixed_list_node_pointers *i = path.m_pRouteCurrentState.debug.ptr;
	if (i == &path.m_theRoute.m_end) {
		return nullptr;
	}
	return &((struct fixed_list_node_AISearchPathFinderStateClass_ *)i)->value;
}

// fixed_list::clear: pop_back m_size times (count read once)
static void CopCarPathClear(AISearchRoutePathTemplateClass_AISearchPathFinderStateClass_ &path) {
	auto &route = path.m_theRoute;
	for (size_t n = route.m_allocator.m_size; n != 0; n--) {
		struct fixed_list_node_pointers *last = route.m_end.prev;
		struct fixed_list_node_pointers *new_back = last->prev;
		last->prev = route.m_allocator.m_next_free;
		route.m_allocator.m_next_free = last;
		route.m_allocator.m_num_freed = route.m_allocator.m_num_freed + 1;
		route.m_allocator.m_size = route.m_allocator.m_size - 1;
		new_back->next = &route.m_end;
		route.m_end.prev = new_back;
	}
}

// push_back (caller checked m_size < 200); the first state becomes the current one
static void CopCarPathPushBack(AISearchRoutePathTemplateClass_AISearchPathFinderStateClass_ &path, AISearchPathFinderStateClass &state) {
	auto &route = path.m_theRoute;
	struct fixed_list_node_pointers *new_node = route.m_allocator.allocate(state);
	new_node->next = &route.m_end;
	new_node->prev = route.m_end.prev;
	route.m_end.prev->next = new_node;
	route.m_end.prev = new_node;
	if (route.m_allocator.m_size == 1) {
		path.m_pRouteCurrentState.debug.ptr = route.m_end.next;
	}
}

// 0x1182c8 AICopCarAIClass::UpdatePixie
void AICopCarAIClass::UpdatePixie(struct AIVector2FloatClass &v2CopPosition, MAreal rCopSpeed, MAreal rCopHeading, struct AIVector3FloatClass &v3TargetPosition, MAreal rTargetHeading, MAreal rTargetSpeed, MAreal rCopToTargetDistanceSquared, MAreal rPursuerToTargetInOneSecondDistanceSquared) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AIVector2FloatClass v2TargetPosition;
	// MAreal headingDifference;
	// MAreal absHeadingDifference;
	// struct AIVector2FloatClass copToPixieHeadingDirectionVector;
	// MAreal copToPixieHeadingDirection;
	// MAreal copHeadingRelativeCopToPixieHeadingDirection;
	// MAreal copHeadingRelativePixieHeading;
	// MAreal pixieHeadingRelativeCopToPixieHeadingDirection;
	// MAreal distFromCopToPixieSquaredUpperLimit;
	// bool carryOn;
	// int8 offsetIndex;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AISearchPathFinderCellMapPortalClass_16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// MAreal x;
	// uint8 TargetStateArrayIndexHint;
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// struct fixed_list_node_pointers *new_node;
	// struct AISearchPathFinderCellMapPortalClass *pPortal;
	// struct AIVector2FloatClass &rhs;
	// float thisLength;
	// MAreal requiredTargetProximity;
	// MAreal requiredTargetProximitySquared;
	// struct AIVector2FloatClass pixieTarget;
	// float inhibitors[5];
	// bool useInhibitor[5];
	// struct AISearchPathFinderCellMapPortalClass *currentPortalPtr;
	// uint32 inPortalStateIndex;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AISearchPathFinderStateClass_8_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// MAreal desiredPursuitDistance;
	// MAreal desiredPursuitDistanceReciprocal;
	// MAreal desiredPursuitDistanceSquaredReciprocal;
	// struct AIVector2FloatClass targetPosition;
	// struct AIVector2FloatClass targetPositionToOldPixiePosition;
	// uint8 inhibitorIndex;
	// float &rhs;
	// Hand-written from the asm (0x1182c8). The portal lookup and the fixed_list operations are inlined on the PS2.
	const float kPi = BITCAST(float, 0x40490fdbu);
	const float kHalfPi = BITCAST(float, 0x3fc90fdbu);
	AISearchRoutePathTemplateClass_AISearchPathFinderStateClass_ &micro = this->m_theCurrentMicroPath;
	this->m_bPixieIsAtTarget = false;
	struct AIVector2FloatClass v2TargetPosition;
	v2TargetPosition.m_s = v3TargetPosition.m_x;
	v2TargetPosition.m_t = v3TargetPosition.m_z;
	if (CopCarCurrentPortal(this) == nullptr) {
		this->m_bInPortal = false;
		this->m_bPursuerInPortal = false;
		this->m_ui8CurrentPortalIndex = 0;
		this->m_ui32CurrentPortalStateIndex = 0;
	}
	float absHeadingDifference = fabsf(CopCarWrapPi(rTargetHeading - rCopHeading));
	if (this->m_ChaseTargetPtr.m_pPointer != nullptr &&
		rCopToTargetDistanceSquared < rTargetSpeed * rTargetSpeed * BITCAST(float, 0x40400000u) + BITCAST(float, 0x41700000u) &&   // 3, 15
		rCopToTargetDistanceSquared < BITCAST(float, 0x442f0000u) &&   // 700
		absHeadingDifference < kHalfPi) {
		AIChasePursuerClass *pursuer = this->m_piPursuer.m_pPointer;
		float chaseDistance = BITCAST(float, 0x42480000u);   // 50
		if (pursuer->ePursuerType != (PursuerTypeEnum)2) {
			chaseDistance = pursuer->m_rDesiredChaseDistance;
		}
		if ((chaseDistance < BITCAST(float, 0x41200000u) || rTargetSpeed < BITCAST(float, 0x41a00000u)) &&   // 10, 20
			(BITCAST(float, 0x40a00000u) < rCopSpeed || micro.m_bRouteIsStraight || this->m_bInPortal)) {        // 5
			this->m_v2PixiePosition.m_t = v2TargetPosition.m_t;
			this->m_v2PixiePosition.m_s = v2TargetPosition.m_s;
			this->m_rPixieSpeed = fabsf(rTargetSpeed);
			this->m_bPixieIsAtTarget = true;
			if (!this->m_bInPortal) {
				CopCarPathClear(micro);
				uint8 TargetStateArrayIndexHint = this->m_theCorrespondingCopCarCoordinatorPtr->m_ui8TargetStateArrayIndexHint;
				AISearchPathFinderStateClass state = this->m_pAISearchMicroPathFinderCellMap->GenerateState(v3TargetPosition,
					this->m_theCorrespondingCopCarCoordinatorPtr->m_theCurrentTargetCellMapState.m_uiHeightLevel, rTargetHeading,
					TargetStateArrayIndexHint, 0);
				if (micro.m_theRoute.m_allocator.m_size < 200) {
					CopCarPathPushBack(micro, state);
				}
			} else {
				AISearchPathFinderCellMapPortalClass *portal = CopCarCurrentPortal(this);
				if (portal != nullptr) {
					this->m_ui32CurrentPortalStateIndex = (uint32)(portal->m_PortalStateList.m_allocator.m_size - 1);
					if (CopCarPortalBack(CopCarCurrentPortal(this))->m_uiHeightLevel != 0) {
						this->m_bInPortal = false;
					}
				} else {
					this->m_bInPortal = false;
				}
			}
			micro.m_bRouteIsStraight = false;
			return;
		}
	}
	if (micro.m_theRoute.m_allocator.m_size == 0) {
		return;
	}
	struct AIVector2FloatClass copToPixieHeadingDirectionVector;
	copToPixieHeadingDirectionVector.m_s = this->m_v2PixiePosition.m_s - v2CopPosition.m_s;
	copToPixieHeadingDirectionVector.m_t = this->m_v2PixiePosition.m_t - v2CopPosition.m_t;
	float copToPixieDistanceSquared = copToPixieHeadingDirectionVector.m_s * copToPixieHeadingDirectionVector.m_s +
		copToPixieHeadingDirectionVector.m_t * copToPixieHeadingDirectionVector.m_t;
	float copToPixieHeadingDirection = rCopHeading;
	if (BITCAST(float, 0x3c23d70au) <= copToPixieDistanceSquared) {   // 0.01
		copToPixieHeadingDirection = maATan2(copToPixieHeadingDirectionVector.m_s, copToPixieHeadingDirectionVector.m_t);
	}
	float copHeadingRelativeCopToPixieHeadingDirection = CopCarWrapPi(copToPixieHeadingDirection - rCopHeading);
	AISearchPathFinderStateClass *current = CopCarPathCurrent(micro);
	struct AIVector2FloatClass toState;
	toState.m_s = current->m_PositionVector.m_s - this->m_v2PixiePosition.m_s;
	toState.m_t = current->m_PositionVector.m_t - this->m_v2PixiePosition.m_t;
	float stateDistance = toState.length();
	struct AIVector2FloatClass pixieTarget;
	if (stateDistance == 0.0f) {
		pixieTarget.m_t = 0.0f;
		pixieTarget.m_s = 0.0f;
	} else {
		float inv = 1.0f / stateDistance;
		pixieTarget.m_s = toState.m_s * inv;
		pixieTarget.m_t = toState.m_t * inv;
	}
	this->m_v2PixieHeadingVector.m_t = pixieTarget.m_t;
	this->m_v2PixieHeadingVector.m_s = pixieTarget.m_s;
	if (BITCAST(float, 0x3c23d70au) < pixieTarget.m_s * pixieTarget.m_s + pixieTarget.m_t * pixieTarget.m_t) {
		this->m_rCurrentPixieHeading = maATan2(pixieTarget.m_s, pixieTarget.m_t);
	}
	float copHeadingRelativePixieHeading = CopCarWrapPi(this->m_rCurrentPixieHeading - rCopHeading);
	float pixieHeadingRelativeCopToPixieHeadingDirection = CopCarWrapPi(copToPixieHeadingDirection - this->m_rCurrentPixieHeading);
	float stopMultiplier = rCopSpeed < 0.0f ? CAR_PIXIESTOPANDWAITDISTANCEMULTIPLIERBACKWARD : CAR_PIXIESTOPANDWAITDISTANCEMULTIPLIERFORWARD;
	float stopDistance = rCopSpeed * rCopSpeed * stopMultiplier + BITCAST(float, 0x40800000u);   // 4
	float absPixieRelative = fabsf(pixieHeadingRelativeCopToPixieHeadingDirection);
	float absSlide = fabsf(this->m_rSlideValue);
	float distFromCopToPixieSquaredUpperLimit = (absSlide + absSlide) * stopDistance + stopDistance;
	bool carryOn = false;
	if (PIXIEDASHAHEADROUNDCORNERFRACTIONOFPI * kPi < absPixieRelative && BITCAST(float, 0x41700000u) < rCopSpeed) {   // 15
		carryOn = true;
	}
	if (kHalfPi < absPixieRelative) {
		carryOn = true;
	}
	if (fabsf(copHeadingRelativePixieHeading) < BITCAST(float, 0x3f333333u) &&            // 0.7
		BITCAST(float, 0x3f4ccccdu) < fabsf(copHeadingRelativeCopToPixieHeadingDirection) &&   // 0.8
		BITCAST(float, 0x41700000u) < rCopSpeed) {
		carryOn = true;
	}
	if (copToPixieDistanceSquared < distFromCopToPixieSquaredUpperLimit) {
		carryOn = true;
	}
	if (!carryOn) {
		this->m_uiPixieHasLostCopTimer = (uint8)(this->m_uiPixieHasLostCopTimer + 1);
		return;
	}
	this->m_uiPixieHasLostCopTimer = 0;
	float proximity = this->m_piPursuer.m_pPointer->m_rDesiredChaseSpeed * BITCAST(float, 0x3d333333u);   // 0.04375
	float requiredTargetProximitySquared = proximity * proximity;
	if (this->m_bInPortal) {
		AISearchPathFinderCellMapPortalClass *portal = CopCarCurrentPortal(this);
		if (portal == nullptr) {
			this->m_bInPortal = false;
		} else {
			AISearchPathFinderStateClass *cur = CopCarPathCurrent(micro);
			AISearchPathFinderStateClass *back = CopCarPortalBack(portal);
			bool same = false;
			if (cur->m_uiRegionIndex == back->m_uiRegionIndex) {
				if (cur->m_CellMapCoords.m_s == back->m_CellMapCoords.m_s && cur->m_CellMapCoords.m_t == back->m_CellMapCoords.m_t &&
					(cur->m_uiHeightLevel == back->m_uiHeightLevel || cur->m_uiHeightLevel == 7 || back->m_uiHeightLevel == 7) &&
					(back->m_uiHeadingDirection == cur->m_uiHeadingDirection || cur->m_uiHeadingDirection == 6 || back->m_uiHeadingDirection == 6)) {
					same = true;
				}
			}
			if (!same) {
				CopCarPathClear(micro);
				if (micro.m_theRoute.m_allocator.m_size < 200) {
					CopCarPathPushBack(micro, *CopCarPortalBack(portal));
				}
			}
			AISearchPathFinderStateClass *portalState = CopCarPortalStateAt(portal, this->m_ui32CurrentPortalStateIndex);
			float ds = this->m_v2PixiePosition.m_s - portalState->m_PositionVector.m_s;
			float dt = this->m_v2PixiePosition.m_t - portalState->m_PositionVector.m_t;
			if (ds * ds + dt * dt < requiredTargetProximitySquared) {
				uint32 old = this->m_ui32CurrentPortalStateIndex;
				this->m_ui32CurrentPortalStateIndex = old + 1;
				if (old + 1 == (uint32)portal->m_PortalStateList.m_allocator.m_size) {
					if (CopCarPortalBack(portal)->m_uiHeightLevel != 0) {
						this->m_bInPortal = false;
					} else {
						this->m_ui32CurrentPortalStateIndex = old;
					}
				}
			}
		}
	}
	if (!this->m_bInPortal) {
		AISearchPathFinderStateClass *cur = CopCarPathCurrent(micro);
		float ds = this->m_v2PixiePosition.m_s - cur->m_PositionVector.m_s;
		float dt = this->m_v2PixiePosition.m_t - cur->m_PositionVector.m_t;
		if (ds * ds + dt * dt < requiredTargetProximitySquared) {
			bool advanced = false;
			if (micro.m_theRoute.m_allocator.m_size != 0) {
				struct fixed_list_node_pointers *it = micro.m_pRouteCurrentState.debug.ptr;
				if (it != &micro.m_theRoute.m_end && it != micro.m_theRoute.m_end.prev) {
					micro.m_pRouteCurrentState.debug.ptr = it->next;
					advanced = true;
				}
			}
			if (!advanced) {
				if (this->m_ChaseTargetPtr.m_pPointer != nullptr) {
					AISearchPathFinderStateClass *last = CopCarPathCurrent(micro);
					float absTargetSpeed = fabsf(rTargetSpeed);
					float ts = last->m_PositionVector.m_s - v2TargetPosition.m_s;
					float tt = last->m_PositionVector.m_t - v2TargetPosition.m_t;
					if (ts * ts + tt * tt < absTargetSpeed * BITCAST(float, 0x41600000u) + BITCAST(float, 0x41100000u)) {   // 14, 9
						this->m_v2PixiePosition.m_t = v2TargetPosition.m_t;
						this->m_v2PixiePosition.m_s = v2TargetPosition.m_s;
						this->m_rCurrentPixieHeading = rTargetHeading;
						this->m_rPixieSpeed = absTargetSpeed;
						this->m_rPredominantPixieHeadingDirection = rTargetHeading;
						this->ResetPathFinding();
						micro.m_bRouteIsStraight = false;
						return;
					}
				}
				this->m_v2PixieVelocity.m_t = 0.0f;
				this->m_v2PixieVelocity.m_s = 0.0f;
				this->m_rPixieSpeed = 0.0f;
				AISearchPathFinderStateClass *last = CopCarPathCurrent(micro);
				this->m_v2PixiePosition.m_s = last->m_PositionVector.m_s;
				this->m_v2PixiePosition.m_t = last->m_PositionVector.m_t;
				return;
			}
			if (CopCarPathCurrent(micro)->m_ui8PortalIndex != 0xff) {
				this->m_bPursuerInPortal = true;
				this->m_bInPortal = true;
				uint8 portalIndex = CopCarPathCurrent(micro)->m_ui8PortalIndex;
				this->m_ui32CurrentPortalStateIndex = 1;
				this->m_ui8CurrentPortalIndex = portalIndex;
			}
		}
	}
	struct AIVector2FloatClass aim;
	if (this->m_bInPortal) {
		AISearchPathFinderCellMapPortalClass *portal = CopCarCurrentPortal(this);
		AISearchPathFinderStateClass *target;
		if (portal != nullptr) {
			target = CopCarPortalStateAt(portal, this->m_ui32CurrentPortalStateIndex);
		} else {
			this->m_bInPortal = false;
			target = CopCarPathCurrent(micro);
		}
		aim.m_s = target->m_PositionVector.m_s;
		aim.m_t = target->m_PositionVector.m_t;
	} else {
		AISearchPathFinderStateClass *target = CopCarPathCurrent(micro);
		aim.m_s = target->m_PositionVector.m_s;
		aim.m_t = target->m_PositionVector.m_t;
	}
	const bool useInhibitor[5] = {true, true, true, true, true};   // copied from data 0x42b418
	float inhibitors[5];
	AIChaseTargetClass *chaseTarget = this->m_ChaseTargetPtr.m_pPointer;
	if (chaseTarget != nullptr && (chaseTarget->m_ui8BehaviourFlags & 1) != 0 && ((chaseTarget->m_ui8BehaviourFlags >> 1) & 1) == 0) {
		inhibitors[0] = rPursuerToTargetInOneSecondDistanceSquared * BITCAST(float, 0x3c79096cu);
	} else {
		inhibitors[0] = BITCAST(float, 0x42c80000u);   // 100
	}
	inhibitors[1] = BITCAST(float, 0x425c0000u) - micro.m_rRouteBendyness * BITCAST(float, 0x41f00000u);   // 55 - b*30
	if (inhibitors[1] < BITCAST(float, 0x41c80000u)) {   // 25
		inhibitors[1] = BITCAST(float, 0x41c80000u);
	}
	inhibitors[2] = BITCAST(float, 0x42c80000u);
	if (this->m_ChaseTargetPtr.m_pPointer != nullptr) {
		AIChasePursuerClass *pursuer = this->m_piPursuer.m_pPointer;
		float chaseDistance = BITCAST(float, 0x42480000u);
		if (pursuer->ePursuerType != (PursuerTypeEnum)2) {
			chaseDistance = pursuer->m_rDesiredChaseDistance;
		}
		float requiredTargetProximity = (chaseDistance - BITCAST(float, 0x41200000u)) * (rTargetSpeed - BITCAST(float, 0x41a00000u)) *
			BITCAST(float, 0x3d088889u) + BITCAST(float, 0x41200000u);
		float invProximity = 0.0f;
		if (requiredTargetProximity != 0.0f) {
			invProximity = 1.0f / requiredTargetProximity;
		}
		float invProximitySquared = invProximity * invProximity;
		if (BITCAST(float, 0x41a00000u) < rTargetSpeed) {
			float chaseDistance2 = BITCAST(float, 0x42480000u);
			if (pursuer->ePursuerType != (PursuerTypeEnum)2) {
				chaseDistance2 = pursuer->m_rDesiredChaseDistance;
			}
			if (BITCAST(float, 0x41200000u) < chaseDistance2 && absHeadingDifference < kHalfPi) {
				float ps = this->m_v2PixiePosition.m_s - v3TargetPosition.m_x;
				float pt = this->m_v2PixiePosition.m_t - v3TargetPosition.m_z;
				float v = rTargetSpeed * (ps * ps + pt * pt) * invProximitySquared;
				inhibitors[2] = v < 0.0f ? 0.0f : v;
			}
		}
	}
	inhibitors[3] = this->m_piPursuer.m_pPointer->m_rDesiredChaseSpeed;
	inhibitors[4] = this->m_ShortPathSpeedLimiter;
	this->m_rPixieSpeed = BITCAST(float, 0x42c80000u);
	for (int i = 0; i < 5; i++) {
		if (useInhibitor[i] && inhibitors[i] < this->m_rPixieSpeed) {
			this->m_rPixieSpeed = inhibitors[i];
		}
	}
	struct AIVector2FloatClass toAim;
	toAim.m_s = aim.m_s - this->m_v2PixiePosition.m_s;
	toAim.m_t = aim.m_t - this->m_v2PixiePosition.m_t;
	float aimDistance = toAim.length();
	struct AIVector2FloatClass direction;
	if (aimDistance == 0.0f) {
		direction.m_t = 0.0f;
		direction.m_s = 0.0f;
	} else {
		float inv = 1.0f / aimDistance;
		direction.m_s = toAim.m_s * inv;
		direction.m_t = toAim.m_t * inv;
	}
	float speed = this->m_rPixieSpeed;
	float vt = direction.m_t * speed;
	float vs = direction.m_s * speed;
	this->m_v2PixieVelocity.m_t = vt;
	this->m_v2PixieVelocity.m_s = vs;
	float stepS = this->m_v2PixiePosition.m_s + vs * BITCAST(float, 0x3d2aaaabu);   // 1/24 s
	float stepT = this->m_v2PixiePosition.m_t + vt * BITCAST(float, 0x3d2aaaabu);
	this->m_v2PixiePosition.m_t = stepT;
	this->m_v2PixiePosition.m_s = stepS;
}

// The pursuer's vehicle, fetched again at every use as on the PS2 (ICharacter vtable[70]).
static IVehicle *CopCarVehicle(AICopCarAIClass *cop) {
	return static_cast<ICharacter *>(cop->m_piPursuer.m_pPointer->m_piPursuerCharacter.m_pPointer)->GetVehicle().m_pPointer;
}

static void CopCarSendPacket(IVehicle *vehicle, float thrust, float steer, float burnout, bool handbrake) {
	SVehicleManipulationPacket packet;
	packet.fThrust = thrust;
	packet.fSteerValue = steer;
	packet.fBurnout = burnout;
	packet.fHornVolume = 0.0f;
	packet.fLeanFB = 0.0f;
	packet.bHandbrake = handbrake;
	packet.bNitro = false;
	packet.bAction1 = false;
	packet.bBrakeIsPressed = false;
	vehicle->SendManipulationPacket(packet);   // vtable[2]
}

// 0x119560 AICopCarAIClass::UpdateVehicleManipulationPacket
MAreal AICopCarAIClass::UpdateVehicleManipulationPacket(struct AIVector3FloatClass &v3PursuerPosition, MAreal rPursuerHeading, MAreal rPursuerSpeed, MAreal rPursuerVelocityHeading, MAreal rPursuerToTargetDistanceSquared, MAreal rPursuerHeadingRelativeHeadingToTarget, MAreal rPursuerToTargetInOneSecondDistanceSquared) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AIVector2FloatClass v2PursuerPosition;
	// MAreal rAbsPursuerSpeed;
	// MAreal thrust;
	// MAreal steer;
	// bool handbrake;
	// MAreal burnout;
	// struct AIVector2FloatClass v2PursuerToPixieVector;
	// MAreal rPursuerToPixieHeading;
	// MAreal rPursuerHeadingRelativePursuerToPixieHeading;
	// MAreal rPursuerVelocityHeadingRelativePursuerToPixieHeading;
	// struct AIVector2FloatClass v2SpoofPixiePosition;
	// MAreal rNewDeviation;
	// MAreal rNewPixieWallBlockageDistance;
	// MAreal deviationRatio;
	// struct AIVector2FloatClass v2EndOfPathPosition;
	// MAreal rPursuerToPixieDistanceSquared;
	// struct AIVector2FloatClass v2PixieToEndOfPathVector;
	// struct AIVector2FloatClass v2PursuerToEndOfPathVector;
	// MAreal rPixieToEndOfPathHeading;
	// MAreal rPursuerToEndOfPathHeading;
	// MAreal rAbsPursuerHeadingRelativePursuerToPixieHeading;
	// MAreal rPursuerHeadingRelativePursuerToEndOfPathHeading;
	// MAreal rAbsPursuerHeadingRelativePursuerToEndOfPathHeading;
	// MAreal rPursuerHeadingRelativePixieHeading;
	// MAreal rAbsPursuerHeadingRelativePixieHeading;
	// MAreal rPursuerToPixieHeadingRelativePixieToEndOfPathHeading;
	// MAreal rAbsPursuerToPixieHeadingRelativePixieToEndOfPathHeading;
	// MAreal pixieChaseDistanceSquared;
	// struct AIVector2FloatClass v2DesiredPursuerPosition;
	// MAreal rAbsPursuerToDesiredPursuerPositionDistanceSquared;
	// MAreal x;
	// struct AIVector2FloatClass &rhs;
	// MAreal inReciprocalDesiredSpeed;
	// MAreal muliplier;
	// struct AIVector2FloatClass v2PursuerToPixieVectorRotated90Degrees;
	// struct AIVector2FloatClass v2PursuerToPixieVectorNormalised;
	// unsigned char newHeightLevelsArray[2];
	// struct AIVector2FloatClass blockagePositionArray[2];
	// uint8 blockageToPass;
	// bool passOnTheOutside;
	// float thisLength;
	// MAreal distanceToCheckAhead;
	// uint8 pixieWallBlockedStatus;
	// struct AIVector2FloatClass thePixieWallPosition;
	// uint8 currentWallIndex;
	// struct AIVector3FloatClass v3PixieWallPosition;
	// struct AISearchPathFinderStateClass state;
	// struct AIVector2FloatClass v2PursuerToBlockageVector;
	// struct AIVector2FloatClass alpha;
	// struct AIVector2FloatClass beta;
	// MAreal multy;
	// MAreal curvatureOffset;
	// float result;
	// int128_t vec1;
	// MAreal absSlideValue;
	// MAreal multiplierA;
	// MAreal multiplierB;
	// MAreal multiplierC;
	// MAreal totalSteerMultiplier;
	// struct CAutoPtr_IVehicle_int_ piPursuerVehicle;
	// MAreal totalDesiredSpeedMultiplier;
	// MAreal desiredSpeed;
	// struct MAv3 *vehicleAngularVelocityPtr;
	// MAreal y;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
	// MAreal speedCap;
	// MAreal fThrustIn;
	// MAreal fSteerValueIn;
	// bool bHandbrakeIn;
	// MAreal fBurnoutIn;
	// MAreal thrustMultiplier;
	// Hand-written from the asm (0x119560): Ghidra's output for it is unusable (stack slots merged).
	const float kPi = BITCAST(float, 0x40490fdbu);
	const float kQuarterPi = BITCAST(float, 0x3f490fdbu);
	const float kHalfPi = BITCAST(float, 0x3fc90fdbu);
	const float kFourOverPi = BITCAST(float, 0x3fa2f983u);
	const float kStep = BITCAST(float, 0x4019999au);       // 2.4
	const float kWindow = BITCAST(float, 0x40666667u);     // 3.6000001
	const float kBlocked = BITCAST(float, 0x497423e0u);    // 999998
	const float kOffset = BITCAST(float, 0x4039695fu);     // 2.8970563
	AISearchRoutePathTemplateClass_AISearchPathFinderStateClass_ &micro = this->m_theCurrentMicroPath;
	AISearchMicroPathFinderClass &microFinder = this->m_theMicroPathFinder;
	float rAbsPursuerSpeed = fabsf(rPursuerSpeed);
	struct AIVector2FloatClass v2PursuerPosition;
	v2PursuerPosition.m_s = v3PursuerPosition.m_x;
	v2PursuerPosition.m_t = v3PursuerPosition.m_z;
	this->m_piPursuer.m_pPointer->m_bAtTarget = false;
	if (rPursuerSpeed == BITCAST(float, 0x42520000u) || this->m_bPixieLost) {   // 52.5
		this->m_eCurrentCopStatus = (ECopStatus)0;
		CopCarSendPacket(CopCarVehicle(this), 0.0f, 0.0f, 0.0f, false);
		return 0.0f;
	}
	bool handbrake = false;
	float burnout = 0.0f;
	struct AIVector2FloatClass v2PursuerToPixieVector;
	v2PursuerToPixieVector.m_t = this->m_v2PixiePosition.m_t - v2PursuerPosition.m_t;
	v2PursuerToPixieVector.m_s = this->m_v2PixiePosition.m_s - v2PursuerPosition.m_s;
	float toPixieHeading = rPursuerHeading;
	if (BITCAST(float, 0x3c23d70au) <= v2PursuerToPixieVector.m_s * v2PursuerToPixieVector.m_s + v2PursuerToPixieVector.m_t * v2PursuerToPixieVector.m_t) {
		toPixieHeading = maATan2(v2PursuerToPixieVector.m_s, v2PursuerToPixieVector.m_t);
	}
	bool atPixie = this->m_v2PixiePosition.m_s == v2PursuerPosition.m_s && this->m_v2PixiePosition.m_t == v2PursuerPosition.m_t;
	float headingDiff = 0.0f;
	if (!atPixie) {
		headingDiff = CopCarWrapPi(toPixieHeading - rPursuerHeading);
	}
	atPixie = this->m_v2PixiePosition.m_s == v2PursuerPosition.m_s && this->m_v2PixiePosition.m_t == v2PursuerPosition.m_t;
	float velocityHeadingDiff = 0.0f;
	if (!atPixie) {
		velocityHeadingDiff = CopCarWrapPi(toPixieHeading - rPursuerVelocityHeading);
	}
	float rNewPixieWallBlockageDistance = 0.0f;
	float deviationRatio = 0.0f;
	float sideSign = 0.0f;
	struct AIVector2FloatClass v2SpoofPixiePosition;
	v2SpoofPixiePosition.m_s = this->m_v2PixiePosition.m_s;
	v2SpoofPixiePosition.m_t = this->m_v2PixiePosition.m_t;
	float absVelocityHeadingDiff = fabsf(velocityHeadingDiff);
	if (0.0f < this->m_piPursuer.m_pPointer->m_rHOGMultiplier) {
		if (BITCAST(float, 0x42100000u) < v2PursuerToPixieVector.m_s * v2PursuerToPixieVector.m_s + v2PursuerToPixieVector.m_t * v2PursuerToPixieVector.m_t &&   // 36
			!this->m_bPursuerInPortal) {
			AISearchPathFinderCellMapClass *cellMap = this->m_pAISearchMicroPathFinderCellMap;
			cellMap->SetTemporaryBlockagesListPointer(&microFinder.m_NearestCivTemporaryBlockages);
			this->m_pAISearchMicroPathFinderCellMap->m_rReciprocalDesiredSpeed = this->m_rReciprocalDesiredSpeed;
			float spoofMultiplier = BITCAST(float, 0x3f666666u);   // 0.9
			if (this->m_bPixieIsAtTarget && BITCAST(float, 0x40f00000u) < this->m_CurrentCopControlPacket.rTargetSpeed) {   // 7.5
				spoofMultiplier = BITCAST(float, 0x3ee66666u);   // 0.45
			}
			struct AIVector2FloatClass rotated;
			rotated.m_s = v2PursuerToPixieVector.m_t;
			rotated.m_t = -v2PursuerToPixieVector.m_s;
			float rotatedLength = rotated.length();
			struct AIVector2FloatClass side;
			if (rotatedLength == 0.0f) {
				side.m_t = 0.0f;
				side.m_s = 0.0f;
			} else {
				float inv = 1.0f / rotatedLength;
				side.m_s = rotated.m_s * inv;
				side.m_t = rotated.m_t * inv;
			}
			bool positiveHeading = 0.0f < headingDiff;
			float s = v2PursuerToPixieVector.m_s, t = v2PursuerToPixieVector.m_t;
			float dist = sqrtf(s * s + t * t);
			float invDist = 1.0f / dist;
			struct AIVector2FloatClass dir;
			dir.m_t = t * invDist;
			dir.m_s = s * invDist;
			uint8 heights[2];
			heights[1] = this->m_theCurrentCopCellMapState.m_uiHeightLevel;
			heights[0] = heights[1];
			bool scanned = false;   // a blockage was found: the spoof pixie moved
			if (absVelocityHeadingDiff < BITCAST(float, 0x3e4ccccdu)) {   // 0.2: straight wall scan
				struct AIVector2FloatClass walls[2];
				for (int w = 0; w < 2; w++) {
					walls[w].m_s = 0.0f;
					walls[w].m_t = 0.0f;
				}
				float d = kStep;
				uint8 mask = 0;
				if (d < BITCAST(float, 0x41900000u) && d < dist) {   // 18
					for (;;) {
						mask = 0;
						float ws = (v2PursuerPosition.m_s + dir.m_s * d) - side.m_s * BITCAST(float, 0x3f99999au);   // 1.2
						float wt = (v2PursuerPosition.m_t + dir.m_t * d) - side.m_t * BITCAST(float, 0x3f99999au);
						for (uint8 i = 0; i < 2; i = (uint8)(i + 1)) {
							struct AIVector3FloatClass test;
							test.m_x = ws;
							test.m_y = v3PursuerPosition.m_y;
							test.m_z = wt;
							AISearchPathFinderStateClass state = this->m_pAISearchMicroPathFinderCellMap->GenerateState(test, heights[i],
								BITCAST(float, 0x40800000u), this->m_uiCopStateArrayIndexHint, 0);
							float cost = this->m_pAISearchMicroPathFinderCellMap->GetCellEntryCost(state, heights[i], d);
							walls[i].m_s = state.m_PositionVector.m_s;
							walls[i].m_t = state.m_PositionVector.m_t;
							heights[i] = state.m_uiHeightLevel;
							if (kBlocked < cost && BITCAST(float, 0x41000000u) < d) {   // 8
								mask = (uint8)(mask + (1 << i));
							}
							ws = ws + side.m_s * kStep;
							wt = wt + side.m_t * kStep;
						}
						if (mask != 0) {
							break;
						}
						d = d + kStep;
						if (!(d < BITCAST(float, 0x41900000u)) || !(d < dist)) {
							break;
						}
					}
				}
				if (mask != 0) {
					int wallIndex = 0;
					bool outside = true;
					#define COPCAR_WINDOW (d <= this->m_rPrevPixieWallBlockageDistance && this->m_rPrevPixieWallBlockageDistance < d + kWindow)
					bool useA = false, useB = false, useC = false;   // A: -1.5 wall 0, B: +1.5 wall 1, C: the mask's own default
					if (mask == 1) {
						if (this->m_rPrevDeviation < 0.0f && COPCAR_WINDOW) useA = true; else useC = true;
					} else if (mask == 2) {
						if (0.0f < this->m_rPrevDeviation && COPCAR_WINDOW) useB = true; else useC = true;
					} else if (mask == 3) {
						if (this->m_rPrevDeviation < 0.0f && COPCAR_WINDOW) useA = true;
						else if (0.0f < this->m_rPrevDeviation && COPCAR_WINDOW) useB = true;
						else if (!positiveHeading) useB = true;
						else useA = true;
					}
					#undef COPCAR_WINDOW
					if (useA) {
						sideSign = BITCAST(float, 0xbfc00000u);
						wallIndex = 0;
						outside = true;
					} else if (useB) {
						sideSign = BITCAST(float, 0x3fc00000u);
						wallIndex = 1;
						outside = true;
					} else if (useC && mask == 1) {
						sideSign = BITCAST(float, 0x3f000000u);
						wallIndex = 0;
						outside = false;
					} else if (useC && mask == 2) {
						sideSign = BITCAST(float, 0xbf000000u);
						wallIndex = 1;
						outside = false;
					} else {
						sideSign = 0.0f;
					}
					rNewPixieWallBlockageDistance = d;
					float bt = walls[wallIndex].m_t - v2PursuerPosition.m_t;
					float bs = walls[wallIndex].m_s - v2PursuerPosition.m_s;
					float ps = v2PursuerToPixieVector.m_s, pt = v2PursuerToPixieVector.m_t;
					float proj = (ps * bs + pt * bt) / (ps * ps + pt * pt);
					float projT = pt * proj;
					float projS = ps * proj;
					float qt = bt - projT;
					float qs = bs - projS;
					float numerator;
					if (outside) {
						numerator = sqrtf(qs * qs + qt * qt) + kOffset;
					} else {
						numerator = kOffset - sqrtf(qs * qs + qt * qt);
					}
					deviationRatio = numerator / sqrtf(projS * projS + projT * projT);   // rsqrt.s
					if (sideSign < 0.0f) {
						deviationRatio = -deviationRatio;
					}
					float k = BITCAST(float, 0x3f53dd98u);   // 0.8276
					if (0.0f < sideSign * velocityHeadingDiff) {
						k = BITCAST(float, 0x40400000u);   // 3
					}
					if (kQuarterPi < velocityHeadingDiff) {
						k = k * kQuarterPi;
					} else if (velocityHeadingDiff < BITCAST(float, 0xbf490fdbu)) {
						k = k * BITCAST(float, 0xbf490fdbu);
					} else {
						k = k * velocityHeadingDiff;
					}
					deviationRatio = deviationRatio + k;
					float offT = (side.m_t * deviationRatio) * dist;
					float offS = (side.m_s * deviationRatio) * dist;
					v2SpoofPixiePosition.m_s = this->m_v2PixiePosition.m_s + offS * spoofMultiplier;
					v2SpoofPixiePosition.m_t = this->m_v2PixiePosition.m_t + offT * spoofMultiplier;
					scanned = true;
				}
			} else {   // curved scan along the expected arc
				float d = kStep;
				uint8 mask = 0;
				if (d < dist) {
					for (;;) {
						mask = 0;
						float arc = vu0_sin((d * kPi) / dist);
						float offset = ((dist * velocityHeadingDiff) * arc) * BITCAST(float, 0x3ea2f983u) + BITCAST(float, 0x3f99999au);   // 1/pi, 1.2
						float ws = (v2PursuerPosition.m_s + dir.m_s * d) - side.m_s * offset;
						float wt = (v2PursuerPosition.m_t + dir.m_t * d) - side.m_t * offset;
						for (uint8 i = 0; i < 2; i = (uint8)(i + 1)) {
							struct AIVector3FloatClass test;
							test.m_x = ws;
							test.m_y = v3PursuerPosition.m_y;
							test.m_z = wt;
							AISearchPathFinderStateClass state = this->m_pAISearchMicroPathFinderCellMap->GenerateState(test, heights[i],
								BITCAST(float, 0x40800000u), this->m_uiCopStateArrayIndexHint, 0);
							float cost = this->m_pAISearchMicroPathFinderCellMap->GetCellEntryCost(state, heights[i], d);
							heights[i] = state.m_uiHeightLevel;
							if (kBlocked < cost && BITCAST(float, 0x41000000u) < d) {
								mask = (uint8)(mask + (1 << i));
							}
							ws = ws + side.m_s * kStep;
							wt = wt + side.m_t * kStep;
						}
						if (mask != 0) {
							break;
						}
						d = d + kStep;
						if (!(d < BITCAST(float, 0x41900000u)) || !(d < dist)) {
							break;
						}
					}
				}
				if (mask != 0) {
					#define COPCAR_WINDOW2 (d <= this->m_rPrevPixieWallBlockageDistance + kWindow && this->m_rPrevPixieWallBlockageDistance < d + kWindow)
					if (mask == 1) {
						sideSign = BITCAST(float, 0x3f000000u);
						if (this->m_rPrevDeviation < 0.0f && velocityHeadingDiff < 0.0f && COPCAR_WINDOW2) {
							sideSign = BITCAST(float, 0xbfc00000u);
						}
					} else if (mask == 2) {
						sideSign = BITCAST(float, 0xbf000000u);
						if (0.0f < this->m_rPrevDeviation && 0.0f < velocityHeadingDiff && COPCAR_WINDOW2) {
							sideSign = BITCAST(float, 0x3fc00000u);
						}
					} else if (mask == 3) {
						if (this->m_rPrevDeviation < 0.0f && COPCAR_WINDOW2) {
							sideSign = BITCAST(float, 0xbfc00000u);
						} else if (0.0f < this->m_rPrevDeviation && COPCAR_WINDOW2) {
							sideSign = BITCAST(float, 0x3fc00000u);
						} else {
							sideSign = !positiveHeading ? BITCAST(float, 0x3fc00000u) : BITCAST(float, 0xbfc00000u);
						}
					} else {
						sideSign = 0.0f;
					}
					#undef COPCAR_WINDOW2
					rNewPixieWallBlockageDistance = d;
					deviationRatio = (sideSign * kStep) / d;
					float offT = (side.m_t * deviationRatio) * dist;
					float offS = (side.m_s * deviationRatio) * dist;
					v2SpoofPixiePosition.m_s = this->m_v2PixiePosition.m_s + offS * spoofMultiplier;
					v2SpoofPixiePosition.m_t = this->m_v2PixiePosition.m_t + offT * spoofMultiplier;
					scanned = true;
				}
			}
			if (scanned) {
				v2PursuerToPixieVector.m_s = v2SpoofPixiePosition.m_s - v2PursuerPosition.m_s;
				v2PursuerToPixieVector.m_t = v2SpoofPixiePosition.m_t - v2PursuerPosition.m_t;
				toPixieHeading = rPursuerHeading;
				if (BITCAST(float, 0x3c23d70au) <= v2PursuerToPixieVector.m_s * v2PursuerToPixieVector.m_s + v2PursuerToPixieVector.m_t * v2PursuerToPixieVector.m_t) {
					toPixieHeading = maATan2(v2PursuerToPixieVector.m_s, v2PursuerToPixieVector.m_t);
				}
				headingDiff = CopCarWrapPi(toPixieHeading - rPursuerHeading);
			}
		}
		this->m_rPrevPixieWallBlockageDistance = rNewPixieWallBlockageDistance;
		this->m_rPrevDeviation = sideSign;
	}
	struct AIVector2FloatClass v2EndOfPath;
	if (micro.m_theRoute.m_allocator.m_size == 0) {
		v2EndOfPath.m_s = v2SpoofPixiePosition.m_s;
		v2EndOfPath.m_t = v2SpoofPixiePosition.m_t;
	} else {
		AISearchPathFinderStateClass &last = ((struct fixed_list_node_AISearchPathFinderStateClass_ *)micro.m_theRoute.m_end.prev)->value;
		v2EndOfPath.m_s = last.m_PositionVector.m_s;
		v2EndOfPath.m_t = last.m_PositionVector.m_t;
	}
	float pixieToEndS = v2EndOfPath.m_s - this->m_v2PixiePosition.m_s;
	float pixieToEndT = v2EndOfPath.m_t - this->m_v2PixiePosition.m_t;
	float pixieToEndSquared = pixieToEndS * pixieToEndS + pixieToEndT * pixieToEndT;
	float toPixieSquared = v2PursuerToPixieVector.m_s * v2PursuerToPixieVector.m_s + v2PursuerToPixieVector.m_t * v2PursuerToPixieVector.m_t;
	float pursuerToEndS = v2EndOfPath.m_s - v2PursuerPosition.m_s;
	float pursuerToEndT = v2EndOfPath.m_t - v2PursuerPosition.m_t;
	float toPixieSquaredCopy = toPixieSquared;
	float endHeading;
	if (pixieToEndSquared < BITCAST(float, 0x3c23d70au)) {
		endHeading = this->m_rCurrentPixieHeading;
	} else {
		endHeading = maATan2(pixieToEndS, pixieToEndT);
	}
	float pursuerToEndHeading = rPursuerHeading;
	if (BITCAST(float, 0x3c23d70au) <= pursuerToEndS * pursuerToEndS + pursuerToEndT * pursuerToEndT) {
		pursuerToEndHeading = maATan2(pursuerToEndS, pursuerToEndT);
	}
	if (pixieToEndSquared < BITCAST(float, 0x40c00000u)) {   // 6
		endHeading = pursuerToEndHeading;
	}
	float endHeadingDiff = CopCarWrapPi(pursuerToEndHeading - rPursuerHeading);
	float absHeadingDiff = fabsf(headingDiff);
	float absEndHeadingDiff = fabsf(endHeadingDiff);
	float pixieHeadingDiff = CopCarWrapPi(this->m_rCurrentPixieHeading - rPursuerHeading);
	float endToPixieDiff = CopCarWrapPi(endHeading - toPixieHeading);
	float absPixieHeadingDiff = fabsf(pixieHeadingDiff);
	float absEndToPixieDiff = fabsf(endToPixieDiff);
	float targetX = this->m_CurrentCopControlPacket.v3DesiredCopPosition.m_x;
	float targetZ = this->m_CurrentCopControlPacket.v3DesiredCopPosition.m_z;
	float chaseDistance = (CAR_PIXIECHASEDISTANCEMULTIPLIER * rPursuerSpeed) * rPursuerSpeed;
	float tdx = targetX - v2PursuerPosition.m_s;
	float tdz = targetZ - v2PursuerPosition.m_t;
	float targetDistanceSquared = fabsf(tdx * tdx + tdz * tdz);
	if (this->m_bNewTargetSet) {
		this->m_rClosestDistanceSquaredToTarget = targetDistanceSquared;
		this->m_bNewTargetSet = false;
	}
	if (this->m_eCurrentCopStatus == (ECopStatus)0 && targetDistanceSquared < BITCAST(float, 0x40b851ecu)) {   // 5.76
		this->m_eCurrentCopStatus = (ECopStatus)1;
	} else if (this->m_eCurrentCopStatus == (ECopStatus)1 && targetDistanceSquared < BITCAST(float, 0x4123d70au)) {   // 10.24
		this->m_eCurrentCopStatus = (ECopStatus)1;
	} else if (targetDistanceSquared < this->m_rClosestDistanceSquaredToTarget) {
		this->m_rClosestDistanceSquaredToTarget = targetDistanceSquared;
		this->m_eCurrentCopStatus = (ECopStatus)0;
	} else if (this->m_rClosestDistanceSquaredToTarget * BITCAST(float, 0x3fb9999au) + BITCAST(float, 0x40a00000u) < targetDistanceSquared) {   // 1.45, 5
		this->m_rClosestDistanceSquaredToTarget = 0.0f;
		this->m_eCurrentCopStatus = (ECopStatus)2;
	} else {
		this->m_eCurrentCopStatus = (ECopStatus)0;
	}
	CopCarVehicle(this)->SetEngineTweak(this->m_piPursuer.m_pPointer->m_rAccelerationMultiplier);                          // vtable[58]
	CopCarVehicle(this)->SetTractionTweak(this->m_piPursuer.m_pPointer->m_rTractionMultiplier * BITCAST(float, 0x3fa00000u));   // vtable[59], 1.25
	float thrust = 0.0f, steer = 0.0f;
	float reverseLimit = absHeadingDiff * kFourOverPi - 1.0f;
	if (rPursuerSpeed < reverseLimit * BITCAST(float, 0x3fd55556u) && reverseLimit * BITCAST(float, 0xc0555556u) < rPursuerSpeed &&   // 1.6666667, -3.3333335
		!this->m_bBrakeToSkid &&
		(0.0f < this->m_v2PixieVelocity.m_s * v2PursuerToPixieVector.m_s + this->m_v2PixieVelocity.m_t * v2PursuerToPixieVector.m_t ||
		 this->m_rPixieSpeed < BITCAST(float, 0x40200000u))) {   // 2.5: reverse towards the pixie
		CopCarVehicle(this)->SetEngineTweak(this->m_piPursuer.m_pPointer->m_rAccelerationMultiplier * BITCAST(float, 0x3fc00000u));
		steer = 0.0f;
		thrust = BITCAST(float, 0xbfc00000u);
		if (BITCAST(float, 0x3f000000u) < fabsf(this->m_rOldSteer)) {
			thrust = BITCAST(float, 0xbf800000u);
		}
	} else if (rPursuerSpeed < 0.0f &&
		(0.0f < this->m_v2PixieVelocity.m_s * v2PursuerToPixieVector.m_s + this->m_v2PixieVelocity.m_t * v2PursuerToPixieVector.m_t ||
		 this->m_rPixieSpeed < BITCAST(float, 0x40200000u))) {   // rolling backwards: drive forwards
		thrust = BITCAST(float, 0x3fc00000u);
		CopCarVehicle(this)->SetEngineTweak(this->m_piPursuer.m_pPointer->m_rAccelerationMultiplier * thrust);
		CopCarVehicle(this)->SetTractionTweak(this->m_piPursuer.m_pPointer->m_rTractionMultiplier * thrust);
		if (BITCAST(float, 0x3f860a92u) < absHeadingDiff) {
			thrust = BITCAST(float, 0xc0e00000u) < rPursuerSpeed ? BITCAST(float, 0xbf800000u) : 0.0f;   // -7
			steer = endHeadingDiff < 0.0f ? BITCAST(float, 0xbf8ccccdu) : BITCAST(float, 0x3f8ccccdu);
		} else {
			steer = headingDiff * kFourOverPi;
		}
	} else {
		if (absPixieHeadingDiff < kQuarterPi && kHalfPi < absHeadingDiff) {
			toPixieSquared = -toPixieSquaredCopy;
			headingDiff = pixieHeadingDiff;
			absHeadingDiff = absPixieHeadingDiff;
		}
		float slide = rPursuerVelocityHeading - rPursuerHeading;
		this->m_rSlideValue = slide;
		if (kPi < slide) {
			this->m_rSlideValue = slide - BITCAST(float, 0x40c90fdbu);
		} else if (!(BITCAST(float, 0xc0490fdbu) <= slide)) {
			this->m_rSlideValue = slide + BITCAST(float, 0x40c90fdbu);
		}
		float absSlide = fabsf(this->m_rSlideValue);
		if (BITCAST(float, 0x3fdf66f4u) < absSlide) {   // 1.7453
			absSlide = 0.0f;
			this->m_rSlideValue = absSlide;
		}
		float speedFactor = rPursuerSpeed * BITCAST(float, 0x3d23d70au) - 1.0f;   // 0.04
		if (speedFactor < 0.0f) {
			speedFactor = 0.0f;
		}
		float turnFactor = absEndToPixieDiff * BITCAST(float, 0x4022f983u) - 1.0f;   // 8/pi
		if (turnFactor < 0.0f) {
			turnFactor = 0.0f;
		}
		float closeFactor = 1.0f - rPursuerToTargetInOneSecondDistanceSquared * BITCAST(float, 0x39d1b717u);   // 0.0004
		if (closeFactor < 0.0f) {
			closeFactor = 0.0f;
		}
		steer = speedFactor * turnFactor + 1.0f;
		IVehicle *vehicle = CopCarVehicle(this);
		eVehicleType vehicleClass = ((CVehicleSpecification *)vehicle->GetSpecification().m_pPointer)->GetVehicleClass();   // vtable[25]
		if (vehicleClass == eVehicleType_Bike || vehicleClass == eVehicleType_RoadBike || vehicleClass == eVehicleType_Moped) {
			IHandling *handling = vehicle->GetHandling().m_pPointer;   // vtable[26]
			float *angularVelocity = phObjectAngularVelocity(static_cast<IHandlingInternal *>(handling)->GetPhysicsObject());   // vtable[60]
			float yaw = (angularVelocity[0] * 0.0f + angularVelocity[1] * 1.0f) + angularVelocity[2] * 0.0f;
			steer = (yaw - headingDiff * BITCAST(float, 0x40400000u)) * BITCAST(float, 0x3fa66666u);   // 3, 1.3
		} else {
			steer = -((headingDiff + CAR_SLIDEVALUEMULTIPLIER * this->m_rSlideValue) * kFourOverPi) * steer;
		}
		float speedLimit = 1.0f / ((turnFactor < closeFactor ? closeFactor : turnFactor) + 1.0f);
		AIChaseTargetClass *target = this->m_ChaseTargetPtr.m_pPointer;
		if (target != nullptr && ((target->m_ui8BehaviourFlags >> 6) & 1) != 0 &&
			rPursuerToTargetDistanceSquared < BITCAST(float, 0x44c80000u) &&            // 1600
			rPursuerHeadingRelativeHeadingToTarget < BITCAST(float, 0x3f16cbe4u)) {    // 0.589
			thrust = this->m_piPursuer.m_pPointer->m_rDesiredChaseSpeed;
		} else {
			float ratio = (toPixieSquared - chaseDistance) / chaseDistance;
			speedLimit = speedLimit * BITCAST(float, 0x42480000u);   // 50
			thrust = this->m_rPixieSpeed + COPDESIREDSPEEDMULTIPLIER * ratio;
			if (speedLimit < thrust) {
				thrust = speedLimit;
			}
		}
		thrust = thrust <= BITCAST(float, 0x42c80000u) ? fmaxf(thrust, 0.0f) : BITCAST(float, 0x42c80000u);   // 100
		this->m_rReciprocalDesiredSpeed = 1.0f / thrust;   // PS2 FPU: thrust == 0 gives no IEEE inf on the PS2 (not emulated)
		struct MAv4 velocity = this->m_piPursuer.m_pPointer->GetPursuerVelocity();
		struct MAv4 headingVector = this->m_piPursuer.m_pPointer->GetPursuerHeadingVector();
		const float *v = AP_F4(velocity.m_Vector);
		const float *h = AP_F4(headingVector.m_Vector);
		float forwardSpeed = ((v[0] * h[0] + v[1] * h[1]) + v[2] * h[2]) + v[3] * h[3];
		thrust = (thrust * BITCAST(float, 0x41000000u) - forwardSpeed * BITCAST(float, 0x40e00000u)) * BITCAST(float, 0x3cd4c77bu);   // 8, 7
		if (BITCAST(float, 0x3e32b8c3u) < absSlide && BITCAST(float, 0x41a00000u) < rPursuerSpeed) {   // 0.17453, 20
			thrust = thrust <= BITCAST(float, 0x3f8ccccdu) ? fmaxf(thrust, 0.0f) : BITCAST(float, 0x3f8ccccdu);
		} else {
			thrust = thrust <= BITCAST(float, 0x3f8ccccdu) ? fmaxf(thrust, BITCAST(float, 0xbf8ccccdu)) : BITCAST(float, 0x3f8ccccdu);
		}
		if (thrust < 0.0f) {   // ABS-style brake pulsing
			uint32 timer = this->m_uiAbsTimer;
			float phase = (float)(timer % 10u);
			float scaled = thrust * BITCAST(float, 0xc1200000u);   // -10
			thrust = scaled < phase ? 0.0f : BITCAST(float, 0xbf800000u);
			this->m_uiAbsTimer = timer + 1;
		} else {
			this->m_uiAbsTimer = 0;
		}
		if (absHeadingDiff < kQuarterPi) {
			CopCarVehicle(this)->SetTractionTweak(this->m_piPursuer.m_pPointer->m_rTractionMultiplier * BITCAST(float, 0x3fe00000u));   // 1.75
		}
		if (rPursuerSpeed < (1.0f - absHeadingDiff * kFourOverPi) * BITCAST(float, 0x41200000u)) {   // 10
			thrust = BITCAST(float, 0x3fa00000u);   // 1.25
		}
		if (micro.m_theRoute.m_allocator.m_size != 0) {
			bool hardSteer = kHalfPi < absEndHeadingDiff ||
				(ENDOFPATHHEADINGDEVIATIONBRAKETOSKIDFRACTIONOFPI * kPi < absEndHeadingDiff &&
				 HEADINGTOPIXIEHEADINGDEVIATIONBRAKETOSKIDFRACTIONOFPI * kPi < absHeadingDiff &&
				 0.0f < endHeadingDiff * headingDiff);
			if (hardSteer) {
				uint8 counter = this->m_uiHardSteerCounter;
				if (HARDSTEERCOUNTERLIMIT < counter) {
					this->m_bBrakeToSkid = true;
				} else {
					this->m_uiHardSteerCounter = (uint8)(counter + 1);
				}
			} else {
				this->m_uiHardSteerCounter = 0;
			}
		}
		if (this->m_bBrakeToSkid) {
			this->m_rOldSteer = headingDiff < 0.0f ? 1.0f : BITCAST(float, 0xbf800000u);
			steer = this->m_rOldSteer;
			if (BITCAST(float, 0x41c80000u) < rPursuerSpeed) {          // 25
				thrust = BITCAST(float, 0xbf800000u);
			} else if (BITCAST(float, 0x41700000u) < rPursuerSpeed) {   // 15
				thrust = BITCAST(float, 0x3fc00000u) - rPursuerSpeed * BITCAST(float, 0x3dcccccdu);   // 1.5 - v*0.1
			} else {
				thrust = 0.0f;
				if (!(BITCAST(float, 0x40f00000u) < rPursuerSpeed)) {   // 7.5
					thrust = 1.0f;
					burnout = thrust;
				}
			}
			if (PIXIESLIDEMAGNITUDETODISABLEBRAKINGMULTIPLIER * rPursuerSpeed < absSlide && BITCAST(float, 0x40f00000u) < rPursuerSpeed) {
				this->m_bBrakeToSkid = false;
				this->m_uiHardSteerCounter = 0;
			}
			if (absEndHeadingDiff < HEADINGTOPIXIETODISABLEBRAKINGFRACTIONFPI * kPi) {
				this->m_bBrakeToSkid = false;
				this->m_uiHardSteerCounter = 0;
			}
		}
	}
	// steering rate and range limits
	float oldSteer = this->m_rOldSteer;
	if (oldSteer + BITCAST(float, 0x3e800000u) < steer) {   // 0.25
		steer = oldSteer + BITCAST(float, 0x3e800000u);
	} else {
		steer = fmaxf(steer, oldSteer - BITCAST(float, 0x3e800000u));
	}
	steer = steer <= BITCAST(float, 0x3f8ccccdu) ? fmaxf(steer, BITCAST(float, 0xbf8ccccdu)) : BITCAST(float, 0x3f8ccccdu);   // 1.1
	this->m_rOldSteer = steer;
	AIChaseTargetClass *chaseTarget = this->m_ChaseTargetPtr.m_pPointer;
	if (chaseTarget != nullptr) {
		if (((chaseTarget->m_ui8BehaviourFlags >> 1) & 1) != 0) {
			if (rPursuerToTargetDistanceSquared < BITCAST(float, 0x41700000u)) {   // 15
				handbrake = true;
				thrust = 0.0f;
				steer = thrust;
				if (rAbsPursuerSpeed < BITCAST(float, 0x3f000000u)) {   // 0.5
					CopCarSendPacket(CopCarVehicle(this), thrust, thrust, burnout, handbrake);
					if (rAbsPursuerSpeed < BITCAST(float, 0x3d4ccccdu)) {   // 0.05
						this->m_piPursuer.m_pPointer->m_bAtTarget = handbrake;
					}
					return deviationRatio;
				}
			}
		} else if (rPursuerToTargetDistanceSquared < 1.0f) {
			thrust = -rPursuerSpeed * BITCAST(float, 0x3ccccccdu);   // 0.025
			burnout = 0.0f;
			if (fabsf(thrust) < BITCAST(float, 0x3d4ccccdu)) {
				handbrake = true;
				thrust = burnout;
				steer = thrust;
				if (rAbsPursuerSpeed < BITCAST(float, 0x3f000000u)) {
					CopCarSendPacket(CopCarVehicle(this), thrust, thrust, thrust, handbrake);
					if (rAbsPursuerSpeed < BITCAST(float, 0x3d4ccccdu)) {
						this->m_piPursuer.m_pPointer->m_bAtTarget = handbrake;
					}
					return deviationRatio;
				}
			}
		}
	}
	if (micro.m_bRouteIsStraight && fabsf(this->m_rOldSteer) < BITCAST(float, 0x3e800000u) && !this->m_bBrakeToSkid &&
		fabsf(rPursuerHeadingRelativeHeadingToTarget) < BITCAST(float, 0x3ea0d97cu)) {   // 0.3142
		float boost = 2.0f - absEndHeadingDiff * BITCAST(float, 0x40c00000u);   // 6
		steer = steer * BITCAST(float, 0x3f000000u);
		if (1.0f < boost) {
			CopCarVehicle(this)->SetEngineTweak(boost * this->m_piPursuer.m_pPointer->m_rAccelerationMultiplier);
		}
	} else {
		steer = steer * this->m_CurrentCopControlPacket.rSteerOverride;
		thrust = thrust * this->m_CurrentCopControlPacket.rThrustOverride;
	}
	if (this->m_bReverseToRam) {
		thrust = BITCAST(float, 0xbf800000u);
		steer = 0.0f;
		handbrake = false;
		if (BITCAST(float, 0x42700000u) < rPursuerToTargetDistanceSquared) {   // 60
			this->m_bReverseToRam = false;
		}
	}
	if (this->m_bForwardToRam) {
		thrust = 1.0f;
		steer = 0.0f;
		handbrake = false;
		if (BITCAST(float, 0x42700000u) < rPursuerToTargetDistanceSquared) {
			this->m_bForwardToRam = false;
		}
	}
	if (this->m_bIsActive) {
		eVehicleType vehicleClass = ((CVehicleSpecification *)CopCarVehicle(this)->GetSpecification().m_pPointer)->GetVehicleClass();
		if (vehicleClass == eVehicleType_Bike || vehicleClass == eVehicleType_RoadBike || vehicleClass == eVehicleType_Moped) {
			thrust = thrust <= 2.0f ? fmaxf(thrust, BITCAST(float, 0xbf800000u)) : 2.0f;
		}
		CopCarSendPacket(CopCarVehicle(this), thrust, steer, burnout, handbrake);
	} else {
		CopCarSendPacket(CopCarVehicle(this), 0.0f, 0.0f, 0.0f, true);
	}
	if (!microFinder.forwardOnly && !microFinder.reverseOnly && !this->m_bForwardToRam && !this->m_bReverseToRam) {
		bool slow = rAbsPursuerSpeed < BITCAST(float, 0x40200000u) ||   // 2.5
			(this->m_ChaseTargetPtr.m_pPointer != nullptr && rAbsPursuerSpeed < BITCAST(float, 0x40f00000u) &&
			 rPursuerToTargetDistanceSquared < BITCAST(float, 0x41c80000u));   // 7.5, 25
		bool counting = false;
		if (slow) {
			uint8 stuckTimer = this->m_uiCopIsStuckTimer;
			if (stuckTimer < 7) {
				this->m_uiCopIsStuckTimer = (uint8)(stuckTimer + 1);
				this->m_rTotalThrustWhileStuck = this->m_rTotalThrustWhileStuck + thrust;
				counting = true;
			} else {
				float massFactor = fminf(this->m_rReciprocalVehicleMass, BITCAST(float, 0x3a6e500fu)) * BITCAST(float, 0x42fc0000u);   // 126
				float total = this->m_rTotalThrustWhileStuck;
				if (fabsf(rPursuerSpeed - this->m_rSpeedAtStartOfBeingStuck) < fabsf(total) * massFactor) {
					if (total < BITCAST(float, 0xbf000000u)) {
						if (this->m_ChaseTargetPtr.m_pPointer != nullptr && rPursuerToTargetDistanceSquared < BITCAST(float, 0x41c80000u)) {
							this->m_bReverseToRam = false;
							this->m_bForwardToRam = true;
						} else {
							microFinder.forwardOnly = true;
							this->m_uiRecoverStuckBehindTimer = 0xf0;
						}
					} else if (BITCAST(float, 0x3f000000u) < total) {
						if (this->m_ChaseTargetPtr.m_pPointer != nullptr && rPursuerToTargetDistanceSquared < BITCAST(float, 0x41c80000u)) {
							this->m_bForwardToRam = false;
							this->m_bReverseToRam = true;
						} else {
							microFinder.reverseOnly = true;
							this->m_uiRecoverStuckInFrontTimer = 0xf0;
						}
					}
					if (!this->m_bInPortal) {
						this->ResetPixieToPursuer();
					} else {
						this->m_rTotalThrustWhileStuck = 0.0f;
						this->m_v2PixiePosition.m_t = v2PursuerPosition.m_t;
						this->m_v2PixiePosition.m_s = v2PursuerPosition.m_s;
						this->m_rPredominantPixieHeadingDirection = rPursuerHeading;
						this->m_rCurrentPixieHeading = rPursuerHeading;
						this->m_rPixieSpeed = rAbsPursuerSpeed;
						struct MAv4 hv0 = this->m_piPursuer.m_pPointer->GetPursuerHeadingVector();
						this->m_v2PixieHeadingVector.m_s = AP_F4(hv0.m_Vector)[0];
						struct MAv4 hv2 = this->m_piPursuer.m_pPointer->GetPursuerHeadingVector();
						this->m_v2PixieHeadingVector.m_t = AP_F4(hv2.m_Vector)[2];
					}
				}
			}
		}
		if (!counting) {
			this->m_rSpeedAtStartOfBeingStuck = rPursuerSpeed;
			this->m_uiCopIsStuckTimer = 0;
			this->m_rTotalThrustWhileStuck = 0.0f;
		}
	}
	if (this->m_uiRecoverStuckBehindTimer != 0) {
		this->m_uiRecoverStuckBehindTimer = this->m_uiRecoverStuckBehindTimer - 5;
		if (this->m_uiRecoverStuckBehindTimer == 0) {
			microFinder.forwardOnly = false;
		}
	}
	if (this->m_uiRecoverStuckInFrontTimer != 0) {
		this->m_uiRecoverStuckInFrontTimer = this->m_uiRecoverStuckInFrontTimer - 5;
		if (this->m_uiRecoverStuckInFrontTimer == 0) {
			microFinder.reverseOnly = false;
		}
	}
	return deviationRatio;
}

// 0x11be20 AICopCarAIClass::UpdatePursuerCellMapState
bool AICopCarAIClass::UpdatePursuerCellMapState(struct AIVector3FloatClass &v3CopsNewPosition, MAreal rCopsNewHeading) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AIVector2FloatClass v2CopsNewPosition;
	// struct AISearchPathFinderStateClass newCopState;
	// Hand-written from the asm (0x11be20).
	AISearchPathFinderStateClass &current = this->m_theCurrentCopCellMapState;
	float ds = current.m_PositionVector.m_s - v3CopsNewPosition.m_x;
	float dt = current.m_PositionVector.m_t - v3CopsNewPosition.m_z;
	if (!(BITCAST(float, 0x403851ecu) < ds * ds + dt * dt)) {   // 2.88
		return false;
	}
	uint8 oldHeightLevel = current.m_uiHeightLevel;
	AISearchPathFinderStateClass newCopState = this->m_pAISearchMacroPathFinderCellMap->GenerateState(v3CopsNewPosition, 7,
		rCopsNewHeading, this->m_uiCopStateArrayIndexHint, 0);
	if (newCopState.m_uiHeightLevel == 7 && current.m_uiHeightLevel != 7) {
		AISearchMacroPathFinderClass &finder = this->m_theMacroPathFinder;
		finder.SetTwinStartStates(current, current);
		finder.SetGoalState(newCopState);
		finder.InitialiseTwinSearch();
		if (finder.PerformNStepSearch(10) != SEARCH_STATUS_SUCCEEDED) {
			finder.AcceptBestSoFar();
		}
		current.operator=(*finder.GetSolutionPathGoalAsStatePointer());
	} else {
		current.operator=(newCopState);
	}
	if (oldHeightLevel == 0 && current.m_uiHeightLevel != 0) {
		this->m_bPursuerInPortal = false;
	}
	return true;
}

// 0x11bf80 AICopCarAIClass::ApplyHandOfGod
void AICopCarAIClass::ApplyHandOfGod(MAreal deviationRatio) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IVehicle_int_ pPursuerVehicle;
	// struct MAv4 position;
	// struct MAv4 velocity;
	// MAreal componentOfVelocityInDirectionOfFrontLength;
	// MAreal componentOfVelocityInDirectionOfSideLength;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
	// MAreal dummy;
	// struct MAv4 result;
	// MAreal x;
	// struct AIVector2FloatClass v2BlockagePosition;
	// bool blockageFound;
	// MAreal latitudinalOffset;
	// MAreal latitudinalOffsetMultiplier;
	// MAreal longitudinalOffsetMidValue;
	// MAreal longitudinalOffsetAdjustment;
	// struct AIVector3FloatClass v3TestPoint;
	// struct AISearchPathFinderStateClass state;
	// MAreal s;
	// MAreal slideMagnitude;
	// MAreal y;
	// MAreal torqueMagnitude;
	// struct MAv4 vehicleToPixieVectorNormalised;
	// MAreal rMassFactor;
	// MAreal mult;
	// Hand-written from the asm (0x11bf80); the VU0 vector maths is written lane by lane.
	IVehicle *vehicle = static_cast<ICharacter *>(this->m_piPursuer.m_pPointer->m_piPursuerCharacter.m_pPointer)->GetVehicle().m_pPointer;   // vtable[70]
	const float up[4] = {0.0f, 1.0f, 0.0f, 1.0f};
	struct MAv4 zero;
	AP_SET4(zero.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	float position[4], front[4], sideAxis[4], side[4], velocity[4];
	struct MAv4 pos = vehicle->GetPosition();          // IGetPosition vtable[3]
	memcpy(position, &pos.m_Vector, sizeof position);
	struct MAm4 matrix = vehicle->GetMatrix();         // IGetMatrix vtable[4]
	memcpy(front, &matrix.m_Matrix.col[2], sizeof front);
	matrix = vehicle->GetMatrix();
	memcpy(sideAxis, &matrix.m_Matrix.col[1], sizeof sideAxis);
	// side = front x sideAxis (vopmula/vopmsub), w = 0
	side[0] = front[1] * sideAxis[2] - sideAxis[1] * front[2];
	side[1] = front[2] * sideAxis[0] - sideAxis[2] * front[0];
	side[2] = front[0] * sideAxis[1] - sideAxis[0] * front[1];
	side[3] = 0.0f;
	struct MAv4 vel = vehicle->GetVelocity();          // IMovingObject vtable[8]
	memcpy(velocity, &vel.m_Vector, sizeof velocity);
	float frontSpeed = front[0] * velocity[0] + front[1] * velocity[1] + front[2] * velocity[2];
	float sideSpeed = side[0] * velocity[0] + side[1] * velocity[1] + side[2] * velocity[2];
	float speedSquared = velocity[0] * velocity[0] + velocity[1] * velocity[1] + velocity[2] * velocity[2] + velocity[3] * velocity[3];
	float frontVelocity[4], sideVelocity[4];
	for (int l = 0; l < 4; l++) {
		frontVelocity[l] = front[l] * frontSpeed;
		sideVelocity[l] = side[l] * sideSpeed;
	}
	float frontComponent = frontVelocity[0] * front[0] + frontVelocity[1] * front[1] + frontVelocity[2] * front[2];
	float sideComponent = sideVelocity[0] * side[0] + sideVelocity[1] * side[1] + sideVelocity[2] * side[2];
	const float toPixie[4] = {this->m_v2PixiePosition.m_s - position[0], 0.0f, this->m_v2PixiePosition.m_t - position[2], 1.0f};
	if (BITCAST(float, 0x45fd2000u) < speedSquared) {   // 8100
		return;
	}
	float absSide = fabsf(sideComponent);
	if (BITCAST(float, 0x40000000u) < absSide && fabsf(frontComponent) < absSide * BITCAST(float, 0x40400000u)) {   // 2, 3
		struct AIVector2FloatClass v2BlockagePosition;
		v2BlockagePosition.m_s = 0.0f;
		v2BlockagePosition.m_t = 0.0f;
		bool blockageFound = false;
		float sign = 0.0f < sideComponent ? 1.0f : BITCAST(float, 0xbf800000u);
		float ratio = (frontComponent * BITCAST(float, 0x40666666u)) / absSide;   // 3.6
		float offset = BITCAST(float, 0x3f99999au);   // 1.2
		for (;;) {
			float along = ratio + offset;
			float across = BITCAST(float, 0x40666666u) - (offset * ratio) * BITCAST(float, 0x3dbda12fu);   // 3.6 - o*r/10.8
			struct AIVector3FloatClass v3TestPoint;
			float p[4];
			for (int l = 0; l < 4; l++) {
				p[l] = (position[l] + front[l] * along) + (side[l] * sign) * across;
			}
			v3TestPoint.m_x = p[0];
			v3TestPoint.m_y = p[1];
			v3TestPoint.m_z = p[2];
			AISearchPathFinderStateClass state = this->m_pAISearchMicroPathFinderCellMap->GenerateState(v3TestPoint,
				this->m_theCurrentCopCellMapState.m_uiHeightLevel, BITCAST(float, 0x40800000u), this->m_uiCopStateArrayIndexHint, 0);
			float cost = this->m_pAISearchMicroPathFinderCellMap->GetCellEntryCost(state, this->m_theCurrentCopCellMapState.m_uiHeightLevel, 0.0f);
			if (BITCAST(float, 0x497423e0u) < cost) {
				blockageFound = true;
				v2BlockagePosition.m_s = state.m_PositionVector.m_s;
				v2BlockagePosition.m_t = state.m_PositionVector.m_t;
				break;
			}
			offset = offset - BITCAST(float, 0x4019999au);   // 2.4
			if (!(BITCAST(float, 0xbfa66666u) < offset)) {   // -1.3
				break;
			}
		}
		if (blockageFound) {
			const float blockage[4] = {v2BlockagePosition.m_s, position[1], v2BlockagePosition.m_t, 1.0f};
			float sideLengthSquared = side[0] * side[0] + side[1] * side[1] + side[2] * side[2];
			float d[4];
			for (int l = 0; l < 4; l++) {
				d[l] = side[l] * (blockage[l] - position[l]);
			}
			float s = (d[0] + d[1] + d[2]) / sideLengthSquared;
			float sideVelocitySquared = sideVelocity[0] * sideVelocity[0] + sideVelocity[1] * sideVelocity[1] + sideVelocity[2] * sideVelocity[2];
			float q[4];
			for (int l = 0; l < 4; l++) {
				q[l] = (side[l] * s) * side[l];
			}
			float y = q[0] + q[1] + q[2];
			float slideMagnitude = (sideVelocitySquared * BITCAST(float, 0x41fc0000u)) / -y;   // 31.5
			if (BITCAST(float, 0x461c4000u) < slideMagnitude) {          // 10000
				slideMagnitude = BITCAST(float, 0x461c4000u);
			} else if (slideMagnitude < BITCAST(float, 0xc61c4000u)) {   // -10000
				slideMagnitude = BITCAST(float, 0xc61c4000u);
			}
			float mult = this->m_piPursuer.m_pPointer->m_rHOGMultiplier;
			struct MAv4 impulse;
			AP_SET4(impulse.m_Vector, (side[0] * slideMagnitude) * mult, (side[1] * slideMagnitude) * mult,
				(side[2] * slideMagnitude) * mult, (side[3] * slideMagnitude) * mult);
			vehicle->ApplyImpulseAtCOG(impulse, zero);   // IControlPhysicsObject vtable[3]
		}
	}
	eVehicleType vehicleClass = ((CVehicleSpecification *)vehicle->GetSpecification().m_pPointer)->GetVehicleClass();   // vtable[25]
	bool isBike = vehicleClass == eVehicleType_Bike || vehicleClass == eVehicleType_RoadBike || vehicleClass == eVehicleType_Moped;
	if (isBike) {
		float frontUp = front[0] * up[0] + front[1] * up[1] + front[2] * up[2];
		if (fabsf(frontUp) < BITCAST(float, 0x3f3504f3u)) {   // 0.70710677
			float mult = this->m_piPursuer.m_pPointer->m_rHOGMultiplier;
			float torqueMagnitude = frontUp * (mult * BITCAST(float, 0x447a0000u));   // 1000
			struct MAv4 torque;
			AP_SET4(torque.m_Vector, (-side[0] * torqueMagnitude) * mult, (-side[1] * torqueMagnitude) * mult,
				(-side[2] * torqueMagnitude) * mult, (((1.0f - side[3]) - 1.0f) * torqueMagnitude) * mult);
			vehicle->ApplyImpulseAtCOG(zero, torque);
		}
	} else {
		float sideUp = side[0] * up[0] + side[1] * up[1] + side[2] * up[2];
		float absSideUp = fabsf(sideUp);
		if (BITCAST(float, 0x3e4c271cu) < absSideUp && absSideUp < BITCAST(float, 0x3f3504f3u)) {
			float torqueMagnitude = sideUp * (this->m_piPursuer.m_pPointer->m_rHOGMultiplier * BITCAST(float, 0x447a0000u));
			struct MAv4 heading = vehicle->GetHeadingVector();   // IMovingObject vtable[6]
			const float *h = AP_F4(heading.m_Vector);
			struct MAv4 torque;
			AP_SET4(torque.m_Vector, h[0] * torqueMagnitude, h[1] * torqueMagnitude, h[2] * torqueMagnitude, h[3] * torqueMagnitude);
			vehicle->ApplyImpulseAtCOG(zero, torque);
		}
	}
	if (deviationRatio == 0.0f) {
		return;
	}
	float pixieDistanceSquared = toPixie[0] * toPixie[0] + toPixie[1] * toPixie[1] + toPixie[2] * toPixie[2];   // w cleared
	float rMassFactor = 1.0f / (this->m_rReciprocalVehicleMass * BITCAST(float, 0x449d8000u));   // 1260
	float invLength = 1.0f / sqrtf(pixieDistanceSquared);   // rsqrt.s
	float dir[3] = {toPixie[0] * invLength, toPixie[1] * invLength, toPixie[2] * invLength};
	float velocitySquared = velocity[0] * velocity[0] + velocity[1] * velocity[1] + velocity[2] * velocity[2];
	float mult = this->m_piPursuer.m_pPointer->m_rHOGMultiplier;
	float magnitude = ((deviationRatio * velocitySquared) * rMassFactor) * (mult * BITCAST(float, 0x40a00000u));   // 5
	struct MAv4 impulse, torque;
	AP_SET4(impulse.m_Vector, dir[2] * magnitude, dir[1] * magnitude, -dir[0] * magnitude, 1.0f * magnitude);
	AP_SET4(torque.m_Vector, (sideAxis[0] * magnitude) * 0.0f, (sideAxis[1] * magnitude) * 0.0f, (sideAxis[2] * magnitude) * 0.0f,
		(sideAxis[3] * magnitude) * 0.0f);
	vehicle->ApplyImpulseAtCOG(impulse, torque);
}

// 0x11c938 AICopCarAIClass::StartCop
void AICopCarAIClass::StartCop() {
  this->m_bIsActive = true;
  return;
}

// 0x11c948 AICopCarAIClass::GetChasePursuerPtr
struct CAutoPtr_AIChasePursuerClass_int_ AICopCarAIClass::GetChasePursuerPtr() {
  return CAutoPtr_AIChasePursuerClass_int_{(decltype(CAutoPtr_AIChasePursuerClass_int_::m_pPointer))((this->m_piPursuer).m_pPointer)};
}

// 0x11c950 AICopCarAIClass::SetChaseTargetPtr
void AICopCarAIClass::SetChaseTargetPtr(struct CAutoPtr_AIChaseTargetClass_int_ inChaseTargetPtr) {
  (this->m_ChaseTargetPtr).m_pPointer = inChaseTargetPtr.m_pPointer;
  return;
}

// 0x11c958 AICopCarAIClass::GetChaseTargetPtr
struct CAutoPtr_AIChaseTargetClass_int_ AICopCarAIClass::GetChaseTargetPtr() {
  return CAutoPtr_AIChaseTargetClass_int_{(decltype(CAutoPtr_AIChaseTargetClass_int_::m_pPointer))((this->m_ChaseTargetPtr).m_pPointer)};
}

// 0x11c960 AICopCarAIClass::RemoveAntiTarget
void AICopCarAIClass::RemoveAntiTarget(struct CAutoPtr_AIChaseAntiTargetClass_int_ inAntiTargetPtr) {
  CAutoPtr_AIChaseAntiTargetClass_int_ aCStack_20 [4];
  
  aCStack_20[0].m_pPointer = inAntiTargetPtr.m_pPointer;
  ((fuz__fixed_list_hamster__CAutoPtr_AIChaseAntiTargetClass__int___5__ri__fuz_container_failure_policy_ *)(&this->m_ChaseCarAntiTargetList))->fuz__fixed_list_hamster__CAutoPtr_AIChaseAntiTargetClass__int___5__ri__fuz_container_failure_policy_::remove((aCStack_20)[0]);
  return;
}

// 0x11c990 AICopCarAIClass::GetStatus
ECopStatus AICopCarAIClass::GetStatus() {
  return this->m_eCurrentCopStatus;
}

// 0x11c998 AICopCarAIClass::Reset
void AICopCarAIClass::Reset() {
  this->reverseOnly = false;
  this->forwardOnly = false;
  this->ResetPathFinding();
  this->ResetRouteFinding();
  (this->m_ChaseTargetPtr).m_pPointer = nullptr;
  return;
}

// 0x11c9d0 AICopCarAIClass::ResetRouteFinding
void AICopCarAIClass::ResetRouteFinding() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *prev2;
  size_t sVar3;
  int iVar4;
  
  ((AISearchRouteFinderClass *)(&this->m_theRouteFinder))->Cleanup();
  iVar4 = (this->m_theCurrentRoute).m_theRoute.m_allocator.m_size - 1;
  if (iVar4 != -1) {
    do {
      pfVar1 = (this->m_theCurrentRoute).m_theRoute.m_end.prev;
      iVar4 = iVar4 + -1;
      prev2 = pfVar1->prev;
      pfVar1->prev = (this->m_theCurrentRoute).m_theRoute.m_allocator.m_next_free;
      (this->m_theCurrentRoute).m_theRoute.m_allocator.m_next_free = pfVar1;
      sVar3 = (this->m_theCurrentRoute).m_theRoute.m_allocator.m_size;
      (this->m_theCurrentRoute).m_theRoute.m_allocator.m_num_freed =
           (this->m_theCurrentRoute).m_theRoute.m_allocator.m_num_freed + 1;
      (this->m_theCurrentRoute).m_theRoute.m_allocator.m_size = sVar3 - 1;
      prev2->next = &(this->m_theCurrentRoute).m_theRoute.m_end;
      (this->m_theCurrentRoute).m_theRoute.m_end.prev = prev2;
    } while (iVar4 != -1);
  }
  return;
}

