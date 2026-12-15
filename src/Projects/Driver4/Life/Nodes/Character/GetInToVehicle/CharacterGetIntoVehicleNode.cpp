// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/Character/GetInToVehicle/CharacterGetIntoVehicleNode.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Character/GetInToVehicle/CharacterGetIntoVehicleNode.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>
#include <math.h>
#include <stdint.h>
#include "vu0_math.h"


static inline struct MAv2 gitv_v2(float x, float y) {
	struct MAv2 r;
	AP_F4(r.m_Vector)[0] = x;
	AP_F4(r.m_Vector)[1] = y;
	return r;
}

// VU0 vmulax/vmadday/vmaddaz/vmaddw: out = M * v (columns), lane order ((c0*x + c1*y) + c2*z) + c3*w
static inline void gitv_mulmv(const struct MAm4 &m, const float *v, float *out) {
	float c[4][4];
	memcpy(c, &m, 64);
	for (int k = 0; k < 4; k++) out[k] = ((c[0][k] * v[0] + c[1][k] * v[1]) + c[2][k] * v[2]) + c[3][k] * v[3];
}
// 0x1aa4f0 Life::Node::Character::GetInToVehicle::wedge
void Life__Node__Character__GetInToVehicle__wedge(struct MAv2 &position, float gradient, Enum__232_18817 &returnRelativeToLineA, Enum__232_18817 &returnRelativeToLineB, Enum__232_18817 &returnRelativeToXAxis, Enum__232_18817 &returnRelativeToZAxis, Enum__232_18819 &returnOctant) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 projectedPositionOnToLineA;
	// struct MAv2 projectedPositionOnToLineB;
	// struct MAv2 result;
	// Hand-written from the asm (0x1aa4f0).
	returnRelativeToLineA = Enum__232_18817__numberOf;
	returnRelativeToLineB = Enum__232_18817__numberOf;
	returnRelativeToXAxis = Enum__232_18817__numberOf;
	returnRelativeToZAxis = Enum__232_18817__numberOf;
	returnOctant = (Enum__232_18819)8;
	const float *pos = AP_F4(position.m_Vector);
	float projA = gradient * pos[1];
	returnRelativeToLineA = (pos[0] <= projA) ? Enum__232_18817__below : Enum__232_18817__above;
	float projB = -gradient * pos[1];
	returnRelativeToLineB = (pos[0] <= projB) ? Enum__232_18817__below : Enum__232_18817__above;
	returnRelativeToXAxis = (pos[0] <= 0.0f) ? Enum__232_18817__below : Enum__232_18817__above;
	returnRelativeToZAxis = (pos[1] <= 0.0f) ? Enum__232_18817__below : Enum__232_18817__above;
	int octant;
	if (returnRelativeToXAxis == Enum__232_18817__above) {
		if (returnRelativeToZAxis != Enum__232_18817__above) octant = (returnRelativeToLineB != Enum__232_18817__above) ? 3 : 2;
		else octant = (returnRelativeToLineA != Enum__232_18817__above) ? 0 : 1;
	} else {
		if (returnRelativeToZAxis != Enum__232_18817__above) octant = (returnRelativeToLineA != Enum__232_18817__above) ? 5 : 4;
		else octant = (returnRelativeToLineB != Enum__232_18817__above) ? 6 : 7;
	}
	returnOctant = (Enum__232_18819)octant;
}

// 0x1aa638 Life::Node::Character::GetInToVehicle::distanceFromBox
float Life__Node__Character__GetInToVehicle__distanceFromBox(struct MAv2 &position, struct MAv2 &halfSize) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 positivePosition;
	// struct MAv2 result;
	// struct MAv2 direction;
  float fVar1;
  float fVar2;
  float halfSize_x;
  float fVar4;
  
  fVar2 = ABS((position.m_Vector).v[1]);
  halfSize_x = (halfSize.m_Vector).v[0];
  fVar1 = ABS((position.m_Vector).v[0]);
  if (halfSize_x < fVar1) {
    fVar4 = (halfSize.m_Vector).v[1];
    if (fVar4 < fVar2) {
      fVar4 = fVar4 - fVar2;
      fVar1 = (halfSize_x - fVar1) * (halfSize_x - fVar1) + fVar4 * fVar4;
      fVar2 = 0.0f;
      if (1e-05f < fVar1) {
        fVar2 = SQRT(fVar1);
      }
    }
    else {
      fVar2 = fVar1 - halfSize_x;
    }
  }
  else {
    fVar1 = (halfSize.m_Vector).v[1];
    if (fVar2 <= fVar1) {
      fVar2 = 0.0f;
    }
    else {
      fVar2 = fVar2 - fVar1;
    }
  }
  return fVar2;
}

// 0x1aa710 Life::Node::Character::GetInToVehicle::intersects
bool Life__Node__Character__GetInToVehicle__intersects(struct MAv2 &positionA, struct MAv2 &positionB, struct MAv2 &size) {
	// locals in the PS2 build (incl. inlined callees):
	// bool returnValue;
	// struct MAv2 halfSize;
	// struct MAv2 position0;
	// struct MAv2 position1;
	// struct MAv2 position2;
	// struct MAv2 position3;
	// struct MAv2 direction;
	// float returnIntersectionParameter;
	// float returnOtherIntersectionParameter;
	// struct MAv2 result;
	// struct MAv2 &rhs;
	// Hand-written from the asm (0x1aa710).
	const float *sz = AP_F4(size.m_Vector);
	const float *a = AP_F4(positionA.m_Vector);
	const float *b = AP_F4(positionB.m_Vector);
	float hx = sz[0] * 0.5f, hy = sz[1] * 0.5f;
	// corners: position0 (hx,hy), position1 (hx,-hy), position2 (-hx,hy), position3 (-hx,-hy)
	const float px[4] = {hx, hx, -hx, -hx};
	const float py[4] = {hy, -hy, hy, -hy};
	struct MAv2 direction = gitv_v2(b[0] - a[0], b[1] - a[1]);
	if (fabsf(a[0]) < hx && fabsf(a[1]) < hy) return true;
	bool returnValue = fabsf(b[0]) < hx && fabsf(b[1]) < hy;
	float returnIntersectionParameter = 0.0f;
	float returnOtherIntersectionParameter = 0.0f;
	// edges: 0->1, 2->3, 0->2, 1->3
	const int from[4] = {0, 2, 0, 1};
	const int to[4] = {1, 3, 2, 3};
	for (int e = 0; e < 4; e++) {
		int f = from[e], t = to[e];
		struct MAv2 edge = gitv_v2(px[t] - px[f], py[t] - py[f]);
		if (AI__parallel(direction, edge)) continue;
		struct MAv2 rel = gitv_v2(a[0] - px[f], a[1] - py[f]);
		struct MAv2 edge2 = gitv_v2(px[t] - px[f], py[t] - py[f]);
		AI__intersectNonParallelLines(rel, direction, edge2, returnIntersectionParameter, returnOtherIntersectionParameter);
		if (returnIntersectionParameter < 1.0f && 0.0f < returnIntersectionParameter &&
		    returnOtherIntersectionParameter < 1.0f && 0.0f < returnOtherIntersectionParameter)
			return true;
	}
	return returnValue;
}

// 0x1aac50 Life::Node::Character::GetInToVehicle::Class::Class
Life__Node__Character__GetInToVehicle__Class::Life__Node__Character__GetInToVehicle__Class() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 result;
	// uint128_t t1;
	// uint128_t t2;
	// Hand-written from the asm (0x1aac50). BaseLifeNode() runs first (base class); the PS2 vtable stores
	// for the callback bases have no PC equivalent.
	this->m_speedMetersPerGameStep = 0.0f;
	float zero = this->m_speedMetersPerGameStep;
	this->m_previousPosition = gitv_v2(0.0f, 0.0f);
	this->m_collisionType = ccmOBJECT_COLLISION_ONLY;
	{
		float v[4] = {zero, zero, zero, 1.0f};
		memcpy(&this->m_initialActorCharacterPosition, v, 16);
		float w[4] = {zero, zero, zero, zero};
		memcpy(&this->m_actorCharacterPositionChangePerGameStep, w, 16);
	}
	this->m_actorCharacterHeadingChangePerGameStep = zero;
	this->m_physicsObjectType = ePHOTDynamics;
	this->m_actorCharacterPtr.m_pPointer = nullptr;
	this->m_lifeActor_VehiclePtr.m_pPointer = nullptr;
	this->m_vehicleDoor = EVehicleDoor_FrontLeft;
	this->m_speedMetersPerActorCharacterUpdate = 0.0f;
	this->m_state = (Enum__232_18816)0;
	this->m_numberOfTranslateStepsAtPreviousPosition = 0;
	this->m_numberOfEnterSteps = 0;
	this->m_initialGameStepIndex = 0;
	this->m_initialActorCharacterHeading = zero;
	this->m_actorCharacterVehiclePtr.m_pPointer = nullptr;
	this->m_actorCharacterVehicleDoor = EVehicleDoor_FrontLeft;
}

// 0x1aad78 Life::Node::Character::GetInToVehicle::Class::OnInitialise
void Life__Node__Character__GetInToVehicle__Class::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertyStreamPtr, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ characterLifeActorPtr;
	// int door;
	// int flags;
	// int speedType;
	// float speedMetersPerSecond;
	// struct ILifeActor *p;
	// struct CAutoPtr_ILifeActor_int_ vehicleLifeActorPtr;
	// Hand-written from the asm (0x1aad78).
	CLifePropertyStream *ps = propertyStreamPtr.m_pPointer;
	struct CAutoPtr_ILifeActor_int_ characterLifeActorPtr = {};   // null: GetActor-style out-params leave it unwritten on a miss
	if (!ps->GetActor((char *)"Character", characterLifeActorPtr)) return;
	this->m_actorCharacterPtr.m_pPointer = static_cast<CLifeActor_Character *>(characterLifeActorPtr.m_pPointer);
	int door = 0;
	ps->GetEnum((char *)"Door", door);
	this->m_vehicleDoor = (EVehicleDoor)door;
	int flags;
	ps->GetFlags((char *)"Flags", flags);
	this->m_usingPlayersCar = ((flags >> 4) & 1) != 0;
	if ((flags & 0x10000) != 0) {
		this->m_physicsObjectType = ePHOTNone;
		this->m_collisionType = ccmNO_COLLISION;
	} else {
		this->m_physicsObjectType = ePHOTDynamics;
		this->m_collisionType = ccmOBJECT_COLLISION_ONLY;
	}
	if (this->m_usingPlayersCar) {
		this->m_lifeActor_VehiclePtr.m_pPointer = nullptr;
	} else {
		struct CAutoPtr_ILifeActor_int_ vehicleLifeActorPtr = {};   // null: GetActor-style out-params leave it unwritten on a miss
		ps->GetActor((char *)"Vehicle", vehicleLifeActorPtr);
		this->m_lifeActor_VehiclePtr.m_pPointer = static_cast<CLifeActor_Vehicle *>(vehicleLifeActorPtr.m_pPointer);
	}
	int speedType = 0;
	ps->GetEnum((char *)"Speed Type", speedType);
	float speed;
	if (speedType == 1) speed = this->m_actorCharacterPtr.m_pPointer->walkSpeed();
	else if (speedType == 2) speed = this->m_actorCharacterPtr.m_pPointer->runSpeed();
	else speed = this->m_actorCharacterPtr.m_pPointer->dashSpeed();
	float perStep = speed * 0.008333334f;
	this->m_speedMetersPerGameStep = perStep;
	this->m_speedMetersPerActorCharacterUpdate = perStep * 4.0f;
}

// 0x1aaef0 Life::Node::Character::GetInToVehicle::Class::OnEnable
void Life__Node__Character__GetInToVehicle__Class::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 characterPosition;
	// struct Life__Node__Character__GetInToVehicle__Class *pToCopy;
	// struct Life__Node__Character__GetInToVehicle__Class *from;
	// struct Life__Node__Character__GetInToVehicle__Class *p;
	// MAreal result;
	// struct MAv2 result;
	// uint128_t t1;
	// uint128_t t2;
	// Hand-written from the asm (0x1aaef0).
	wireToFire = (eNodeFireWire)-1;
	if (this->IsEnabled()) return;
	if (this->m_usingPlayersCar) {
		wireToFire = (eNodeFireWire)1;
		enabled = false;
		return;
	}
	unsigned int gameStepIndex = (unsigned int)((CGameTime *)_7hamster_g_aSingletons[ESingletonType_Time])->m_nGameFrame;
	CLifeActor_Character *chr = this->m_actorCharacterPtr.m_pPointer;
	alignas(16) struct MAv4 position = chr->position(gameStepIndex);
	float heading = this->m_actorCharacterPtr.m_pPointer->heading(gameStepIndex);
	this->m_actorCharacterPtr.m_pPointer->pushPositionCallBackPtr(CAutoPtr_const_Life__Actor__Character__PositionCallBackClass_int_{static_cast<PositionCallBackClass *>(this)});
	this->m_actorCharacterPtr.m_pPointer->pushPositionChangePerGameStepCallBackPtr(CAutoPtr_const_Life__Actor__Character__PositionChangePerGameStepCallBackClass_int_{static_cast<PositionChangePerGameStepCallBackClass *>(this)});
	this->m_actorCharacterPtr.m_pPointer->pushConstrainPositionChangeCallBackPtr(CAutoPtr_const_Life__Actor__Character__ConstrainPositionChangeCallBackClass_int_{static_cast<ConstrainPositionChangeCallBackClass *>(this)});
	this->m_actorCharacterPtr.m_pPointer->pushHeadingCallBackPtr(CAutoPtr_const_Life__Actor__Character__HeadingCallBackClass_int_{static_cast<HeadingCallBackClass *>(this)});
	this->m_actorCharacterPtr.m_pPointer->pushHeadingChangePerGameStepCallBackPtr(CAutoPtr_const_Life__Actor__Character__HeadingChangePerGameStepCallBackClass_int_{static_cast<HeadingChangePerGameStepCallBackClass *>(this)});
	this->m_actorCharacterPtr.m_pPointer->pushVehiclePtrCallBackPtr(CAutoPtr_const_Life__Actor__Character__VehiclePtrCallBackClass_int_{static_cast<VehiclePtrCallBackClass *>(this)});
	this->m_actorCharacterPtr.m_pPointer->pushVehicleDoorCallBackPtr(CAutoPtr_const_Life__Actor__Character__VehicleDoorCallBackClass_int_{static_cast<VehicleDoorCallBackClass *>(this)});
	this->m_actorCharacterPtr.m_pPointer->pushPhysicsObjectTypesCallBackPtr(CAutoPtr_const_Life__Actor__Character__PhysicsObjectTypesCallBackClass_int_{static_cast<PhysicsObjectTypesCallBackClass *>(this)});
	const float *p = AP_F4(position.m_Vector);
	this->m_previousPosition = gitv_v2(p[0], p[2]);
	memcpy(&this->m_initialActorCharacterPosition, &position, 16);
	this->m_initialActorCharacterHeading = heading;
	this->m_state = (Enum__232_18816)0;
	this->m_numberOfTranslateStepsAtPreviousPosition = 0;
	this->m_numberOfEnterSteps = 0;
	this->m_initialGameStepIndex = gameStepIndex;
	this->m_actorCharacterVehiclePtr.m_pPointer = nullptr;
	{
		const float z[4] = {0.0f, 0.0f, 0.0f, 0.0f};
		memcpy(&this->m_actorCharacterPositionChangePerGameStep, z, 16);
	}
	this->m_actorCharacterHeadingChangePerGameStep = 0.0f;
	this->m_actorCharacterVehicleDoor = this->m_vehicleDoor;
	this->m_carPositionOnEnable = this->m_lifeActor_VehiclePtr.m_pPointer->position(gameStepIndex);
}

// 0x1ab0a0 Life::Node::Character::GetInToVehicle::Class::OnDisable
void Life__Node__Character__GetInToVehicle__Class::OnDisable() {
	// locals in the PS2 build (incl. inlined callees):
	// struct Life__Node__Character__GetInToVehicle__Class *pToCopy;
	// struct Life__Node__Character__GetInToVehicle__Class *from;
	// struct Life__Node__Character__GetInToVehicle__Class *p;
  long isEnabled;
  CAutoPtr_const_Life__Actor__Character__PositionCallBackClass_int_ positionCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__PositionChangePerGameStepCallBackClass_int_
  positionChangePerGameStepCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__ConstrainPositionChangeCallBackClass_int_
  constrainPositionChangeCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__HeadingCallBackClass_int_ headingCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__HeadingChangePerGameStepCallBackClass_int_
  headingChangePerGameStepCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__VehiclePtrCallBackClass_int_ vehiclePtrCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__VehicleDoorCallBackClass_int_ vehicleDoorCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__PhysicsObjectTypesCallBackClass_int_
  physicsObjectTypesCallBackPtr;
  
  isEnabled = (this)->IsEnabled();
  if (isEnabled != 0) {
    positionCallBackPtr.m_pPointer = (PositionCallBackClass *)this;
    if (this == nullptr) {
      positionCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->removePositionCallBackPtr(positionCallBackPtr);
    positionChangePerGameStepCallBackPtr.m_pPointer =
         (PositionChangePerGameStepCallBackClass *)this;
    if (this == nullptr) {
      positionChangePerGameStepCallBackPtr.m_pPointer =
           (PositionChangePerGameStepCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->removePositionChangePerGameStepCallBackPtr(positionChangePerGameStepCallBackPtr);
    constrainPositionChangeCallBackPtr.m_pPointer =
         (ConstrainPositionChangeCallBackClass *)this;
    if (this == nullptr) {
      constrainPositionChangeCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->removeConstrainPositionChangeCallBackPtr(constrainPositionChangeCallBackPtr);
    headingCallBackPtr.m_pPointer = (HeadingCallBackClass *)this;
    if (this == nullptr) {
      headingCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->removeHeadingCallBackPtr(headingCallBackPtr);
    headingChangePerGameStepCallBackPtr.m_pPointer =
         (HeadingChangePerGameStepCallBackClass *)this;
    if (this == nullptr) {
      headingChangePerGameStepCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->removeHeadingChangePerGameStepCallBackPtr(headingChangePerGameStepCallBackPtr);
    vehiclePtrCallBackPtr.m_pPointer = (VehiclePtrCallBackClass *)this;
    if (this == nullptr) {
      vehiclePtrCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->removeVehiclePtrCallBackPtr(vehiclePtrCallBackPtr);
    vehicleDoorCallBackPtr.m_pPointer = (VehicleDoorCallBackClass *)this;
    if (this == nullptr) {
      vehicleDoorCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->removeVehicleDoorCallBackPtr(vehicleDoorCallBackPtr);
    physicsObjectTypesCallBackPtr.m_pPointer = (PhysicsObjectTypesCallBackClass *)this;
    if (this == nullptr) {
      physicsObjectTypesCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->removePhysicsObjectTypesCallBackPtr(physicsObjectTypesCallBackPtr);
  }
  return;
}

// 0x1ab160 Life::Node::Character::GetInToVehicle::Class::OnUpdate
int Life__Node__Character__GetInToVehicle__Class::OnUpdate(bool &unused0, eNodeFireWire &returnWireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// bool failed;
	// EDriverEmbarkationState embarkationstate;
	// struct MAm4 vehicleMatrix;
	// struct MAv4 characterPosition;
	// float characterHeading;
	// MAreal result;
	// struct MAv2 positionChange;
	// struct MAm4 inverseVehicleMatrix;
	// float vehicleWidth;
	// float halfVehicleWidth;
	// float vehicleLength;
	// float halfVehicleLength;
	// struct MAv4 vehicleDoorAnimStartVehicleSpacePosition;
	// float vehicleDoorAnimStartVehicleSpaceDistanceFromVehicle;
	// float groundHeight;
	// struct MAv4 targetPosition;
	// Enum__232_18817 vehicleDoorAnimStartRelativeToLineA;
	// Enum__232_18817 vehicleDoorAnimStartRelativeToLineB;
	// Enum__232_18817 vehicleDoorAnimStartRelativeToXAxis;
	// Enum__232_18817 vehicleDoorAnimStartRelativeToZAxis;
	// Enum__232_18819 vehicleDoorAnimStartOctant;
	// Enum__232_18817 vehicleSpaceCharacterPositionRelativeToLineA;
	// Enum__232_18817 vehicleSpaceCharacterPositionRelativeToLineB;
	// Enum__232_18817 vehicleSpaceCharacterPositionRelativeToXAxis;
	// Enum__232_18817 vehicleSpaceCharacterPositionRelativeToZAxis;
	// Enum__232_18819 vehicleSpaceCharacterPositionOctant;
	// struct MAv2 result;
	// MAreal x;
	// MAreal y;
	// struct CAutoPtr_const_IVehicleSpecification_int_ vehicleSpecificationPtr;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv4 result;
	// struct MAv2 characterToDoorAnimStartWorldSpaceDirection;
	// float smallestAngleFromCharacterHeadingToVehicleDoorAnimStartHeading;
	// float headingChangePerGameStep;
	// struct MAv4 extremityPointVehicleSpacePositionArray[4];
	// Enum__232_18820 prioritisedExtremityPointArrayArray[8][4];
	// Enum__232_18818 vehicleSpaceCharacterPositionXRegion;
	// Enum__232_18818 vehicleSpaceCharacterPositionZRegion;
	// bool extremityPointVisibleArrayArrayArray[3][3][4];
	// Enum__232_18820 targetExtremityPoint;
	// unsigned int extremityPointArrayIndex;
	// struct MAv2 toTargetPosition;
	// Enum__232_18818 &returnZRegion;
	// Enum__232_18820 thisTargetExtremityPoint;
	// struct MAv4 &v0;
	// Enum__232_18820 higherPriorityTargetExtremityPoint;
	// Enum__232_18820 extremityPoint;
	// Enum__232_18820 possiblyHigherPriorityTargetExtremityPoint;
	// Hand-written from the asm (0x1ab160).
	returnWireToFire = (eNodeFireWire)-1;
	if (this->m_usingPlayersCar) {
		this->Disable();
		returnWireToFire = (eNodeFireWire)1;
		return 1;
	}
	bool bFail = false;
	if (this->m_actorCharacterPtr.m_pPointer->numberOfGameStepsUntilUpdate() == 0) {
		EDriverEmbarkationState embark = this->m_actorCharacterPtr.m_pPointer->GetEmbarkationState();
		bool bInside = false;
		if (this->m_actorCharacterPtr.m_pPointer->inVehicle() && (int)embark != 1) bInside = (int)embark != 3;
		if (bInside) {
			returnWireToFire = (eNodeFireWire)0;
			this->Disable();
		} else {
			unsigned int gameStepIndex = (unsigned int)((CGameTime *)_7hamster_g_aSingletons[ESingletonType_Time])->m_nGameFrame;
			alignas(16) struct MAm4 vehicleMatrix = this->m_lifeActor_VehiclePtr.m_pPointer->matrix(gameStepIndex);
			float vm[4][4];
			memcpy(vm, &vehicleMatrix, 64);
			{
				float cp[4], d[4];
				memcpy(cp, &this->m_carPositionOnEnable, 16);
				for (int k = 0; k < 4; k++) d[k] = cp[k] - vm[3][k];
				if (16.0f < ((d[0] * d[0] + d[1] * d[1]) + d[2] * d[2]) + d[3] * d[3]) bFail = true;
			}
			alignas(16) struct MAv4 characterPosition = this->m_actorCharacterPtr.m_pPointer->position(gameStepIndex);
			float heading = this->m_actorCharacterPtr.m_pPointer->heading(gameStepIndex);
			float ch[4];
			memcpy(ch, &characterPosition, 16);
			if ((int)this->m_state == 0) {
				this->m_numberOfEnterSteps = 0;
				CLifeActor_Vehicle *veh = this->m_lifeActor_VehiclePtr.m_pPointer;
				eVehicleType vclass = ((CVehicleSpecification *)veh->vehicleSpecificationPtr().m_pPointer)->GetVehicleClass();
				bool bBike = vclass == eVehicleType_Bike || vclass == eVehicleType_RoadBike || vclass == eVehicleType_Moped;
				bool bUpright = 0.3f < vm[1][1];
				if (!bUpright && !bBike) {
					bFail = true;
				} else {
					{
						const float *prev = AP_F4(this->m_previousPosition.m_Vector);
						float dx = ch[0] - prev[0], dz = ch[2] - prev[1];
						if (dx * dx + dz * dz < 0.0001f) this->m_numberOfTranslateStepsAtPreviousPosition = this->m_numberOfTranslateStepsAtPreviousPosition + 1;
						else this->m_numberOfTranslateStepsAtPreviousPosition = 0;
					}
					alignas(16) struct MAm4 inverseVehicleMatrix = AI__inverseMatrix(vehicleMatrix);
					float width = this->m_lifeActor_VehiclePtr.m_pPointer->width();
					float halfWidth = width * 0.5f;
					float length = this->m_lifeActor_VehiclePtr.m_pPointer->length();
					float halfLength = length * 0.5f;
					float widthOverLength = 0.0f;
					if (1e-05f < length) widthOverLength = width / length;
					float lengthOverWidth = 0.0f;
					if (1e-05f < width) lengthOverWidth = length / width;
					alignas(16) struct MAv4 doorVS = this->m_lifeActor_VehiclePtr.m_pPointer->doorAnimStartVehicleSpacePosition(this->m_vehicleDoor);
					float dv[4];
					memcpy(dv, &doorVS, 16);
					struct MAv2 door2 = gitv_v2(dv[0], dv[2]);
					struct MAv2 halfSize = gitv_v2(halfWidth, halfLength);
					float distance = Life__Node__Character__GetInToVehicle__distanceFromBox(door2, halfSize);
					float targetY = vm[3][1];
					IVehicleSpecification *spec = this->m_lifeActor_VehiclePtr.m_pPointer->vehicleSpecificationPtr().m_pPointer;
					if (spec != nullptr) targetY = targetY - ((CVehicleSpecification *)spec)->GetRestHeight(true);
					float ex = distance * 0.9f;
					if (1.0f < widthOverLength) ex = ex * lengthOverWidth;
					float extremityX = halfWidth + ex;
					float ez = distance * 0.9f;
					if (widthOverLength <= 1.0f) ez = ez * lengthOverWidth;
					float extremityZ = halfLength + ez;
					float vs[4];
					gitv_mulmv(inverseVehicleMatrix, ch, vs);
					Enum__232_18817 doorLineA = Enum__232_18817__numberOf, doorLineB = Enum__232_18817__numberOf, doorX = Enum__232_18817__numberOf, doorZ = Enum__232_18817__numberOf;
					Enum__232_18819 vehicleDoorAnimStartOctant = (Enum__232_18819)8;
					struct MAv2 doorPos = gitv_v2(dv[0], dv[2]);
					Life__Node__Character__GetInToVehicle__wedge(doorPos, widthOverLength, doorLineA, doorLineB, doorX, doorZ, vehicleDoorAnimStartOctant);
					Enum__232_18817 chLineA = Enum__232_18817__numberOf, chLineB = Enum__232_18817__numberOf, chX = Enum__232_18817__numberOf, chZ = Enum__232_18817__numberOf;
					Enum__232_18819 chOctant = (Enum__232_18819)8;
					struct MAv2 vsPos = gitv_v2(vs[0], vs[2]);
					Life__Node__Character__GetInToVehicle__wedge(vsPos, widthOverLength, chLineA, chLineB, chX, chZ, chOctant);
					struct MAv2 isA = gitv_v2(vs[0], vs[2]);
					struct MAv2 isB = gitv_v2(dv[0], dv[2]);
					struct MAv2 isSize = gitv_v2(extremityX + extremityX, extremityZ + extremityZ);
					bool bDirect;
					if (!Life__Node__Character__GetInToVehicle__intersects(isA, isB, isSize)) bDirect = true;
					else if (bBike && !bUpright) bDirect = true;
					else bDirect = doorLineA == chLineA && doorLineB == chLineB;
					float target[4];
					bool bTranslate = true;
					if (bDirect) {
						gitv_mulmv(vehicleMatrix, dv, target);
						float dx = target[0] - ch[0], dz = target[2] - ch[2];
						if (dx * dx + dz * dz < 0.16000001f) {
							bTranslate = false;
							float doorHeading = this->m_lifeActor_VehiclePtr.m_pPointer->doorAnimStartWorldSpaceHeading(gameStepIndex, this->m_vehicleDoor);
							float angle = AI__smallestAngleFromAToB(heading, doorHeading);
							const float zero4[4] = {0.0f, 0.0f, 0.0f, 0.0f};
							if (fabsf(angle) < 0.09817477f) {
								this->m_initialGameStepIndex = gameStepIndex;
								memcpy(&this->m_initialActorCharacterPosition, ch, 16);
								memcpy(&this->m_actorCharacterPositionChangePerGameStep, zero4, 16);
								this->m_initialActorCharacterHeading = heading;
								this->m_actorCharacterHeadingChangePerGameStep = 0.0f;
								this->m_actorCharacterVehiclePtr.m_pPointer = this->m_lifeActor_VehiclePtr.m_pPointer;
								this->m_actorCharacterVehicleDoor = this->m_vehicleDoor;
								this->m_state = (Enum__232_18816)1;
							} else {
								float sign = 1.0f;
								if (angle < 0.0f) sign = -1.0f;
								float change;
								if (0.28f < fabsf(angle)) change = sign * 0.07f;
								else change = angle * 0.25f;
								this->m_initialGameStepIndex = gameStepIndex;
								memcpy(&this->m_initialActorCharacterPosition, ch, 16);
								memcpy(&this->m_actorCharacterPositionChangePerGameStep, zero4, 16);
								this->m_initialActorCharacterHeading = heading;
								this->m_actorCharacterHeadingChangePerGameStep = change;
								this->m_actorCharacterVehicleDoor = this->m_vehicleDoor;
								this->m_actorCharacterVehiclePtr.m_pPointer = nullptr;
							}
						}
					} else {
						// extremityPointVehicleSpacePositionArray; index 4 (no visible point found) reads the PS2
						// stack past the array: (extremityX, extremityZ, <stack garbage>), modelled with zeros
						float ext[5][4] = {
							{extremityX, 0.0f, extremityZ, 1.0f},
							{-extremityX, 0.0f, -extremityZ, 1.0f},
							{extremityX, 0.0f, -extremityZ, 1.0f},
							{-extremityX, 0.0f, extremityZ, 1.0f},
							{extremityX, extremityZ, 0.0f, 0.0f},
						};
						int xRegion;
						if (extremityX < vs[0]) xRegion = 0;
						else if (-extremityX < vs[0]) xRegion = 1;
						else xRegion = 2;
						int zRegion;
						if (extremityZ < vs[2]) zRegion = 0;
						else if (-extremityZ < vs[2]) zRegion = 1;
						else zRegion = 2;
						const Enum__232_18820 *prioritised = Life__Node__Character__GetInToVehicle__Class__OnUpdate__prioritisedExtremityPointArrayArray[(int)vehicleDoorAnimStartOctant];
						const bool *visible = Life__Node__Character__GetInToVehicle__Class__OnUpdate__extremityPointVisibleArrayArrayArray[xRegion][zRegion];
						int chosen = 4;
						unsigned int count = 0;
						for (;;) {
							int point = (int)*prioritised;
							if (visible[point]) chosen = point;
							else { prioritised++; count++; }
							if (!(count < 4)) break;
							if (chosen != 4) break;
						}
						gitv_mulmv(vehicleMatrix, ext[chosen], target);
						float dx = target[0] - ch[0], dz = target[2] - ch[2];
						if (dx * dx + dz * dz < 0.010000001f) {
							if (count < 2) {
								gitv_mulmv(vehicleMatrix, dv, target);
							} else {
								int side = (chosen < 0 || chosen > 1) ? 1 : 0;
								int first = (int)Life__Node__Character__GetInToVehicle__Class__OnUpdate__prioritisedExtremityPointArrayArray[(int)vehicleDoorAnimStartOctant][0];
								int other = (first < 0 || first >= 2) ? 1 : 0;
								if ((other ^ side) == 0) {
									// the PS2 loop never re-reads the table: it spins forever here
									for (volatile int spin = 0;; spin = spin) {
									}
								}
								gitv_mulmv(vehicleMatrix, ext[first], target);
							}
						}
					}
					if (bTranslate) {
						target[1] = targetY;
						alignas(16) struct MAv4 targetPosition;
						memcpy(&targetPosition, target, 16);
						this->translate(gameStepIndex, targetPosition, characterPosition, heading);
					}
				}
			} else {
				unsigned int steps = this->m_numberOfEnterSteps + 1;
				this->m_initialGameStepIndex = gameStepIndex;
				memcpy(&this->m_initialActorCharacterPosition, ch, 16);
				{
					const float zero4[4] = {0.0f, 0.0f, 0.0f, 0.0f};
					memcpy(&this->m_actorCharacterPositionChangePerGameStep, zero4, 16);
				}
				this->m_initialActorCharacterHeading = heading;
				this->m_actorCharacterHeadingChangePerGameStep = 0.0f;
				this->m_numberOfEnterSteps = steps;
				if (steps == 300) {
					bFail = true;
					this->m_actorCharacterVehiclePtr.m_pPointer = nullptr;
					this->m_actorCharacterVehicleDoor = this->m_vehicleDoor;
				} else {
					this->m_actorCharacterVehiclePtr.m_pPointer = this->m_lifeActor_VehiclePtr.m_pPointer;
					this->m_actorCharacterVehicleDoor = this->m_vehicleDoor;
				}
			}
			this->m_previousPosition = gitv_v2(ch[0], ch[2]);
		}
	}
	if (bFail) {
		returnWireToFire = (eNodeFireWire)1;
		this->Disable();
	}
	return 1;
}

// 0x1abd30 Life::Node::Character::GetInToVehicle::Class::translate
void Life__Node__Character__GetInToVehicle__Class::translate(unsigned int gameStepIndex, struct MAv4 &targetPosition, struct MAv4 &characterPosition, float characterHeading) {
	// locals in the PS2 build (incl. inlined callees):
	// float smallestAngleFromCharacterHeadingToLineHeading;
	// float headingChangePerGameStep;
	// struct MAv4 &rhs;
	// MAreal result;
	// MAreal dummy;
	// struct MAv4 result;
	// MAreal x;
	// uint128_t t1;
	// uint128_t t2;
  EVehicleDoor vehicleDoor;
  float characterPosition_z;
  float characterPosition_w;
  float characterPosition_z2;
  float characterPosition_w2;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  MAreal angleB;
  float result2;
  float result3;
  float result4;
  
  result4 = 0.0f;
  fVar6 = AP_F4(targetPosition.m_Vector)[0] - AP_F4(characterPosition.m_Vector)[0];
  fVar7 = AP_F4(targetPosition.m_Vector)[1] - AP_F4(characterPosition.m_Vector)[1];
  characterPosition_z = AP_F4(targetPosition.m_Vector)[2] - AP_F4(characterPosition.m_Vector)[2];
  characterPosition_w = AP_F4(targetPosition.m_Vector)[3] - AP_F4(characterPosition.m_Vector)[3];
  fVar9 = fVar6 * fVar6 + fVar7 * fVar7 + characterPosition_z * characterPosition_z;
  if (1e-05f < fVar9) {
    result4 = SQRT(fVar9);
  }
  if (1e-05f < result4) {
    fVar9 = 1.0f / result4;
  }
  else {
    fVar9 = 0.0f;
  }
  angleB = maATan2(fVar6 * fVar9,characterPosition_z * fVar9);
  result2 = AI__smallestAngleFromAToB(characterHeading,angleB);
  fVar8 = 1.0f;
  if (result2 < 0.0f) {
    fVar8 = -1.0f;
  }
  if (0.28f < ABS(result2)) {
    fVar8 = fVar8 * 0.07f;
  }
  else {
    fVar8 = result2 * 0.25f;
  }
  if (0.7853982f < ABS(result2)) {
    this->m_initialGameStepIndex = gameStepIndex;
    fVar9 = AP_F4(characterPosition.m_Vector)[1];
    fVar6 = AP_F4(characterPosition.m_Vector)[2];
    fVar7 = AP_F4(characterPosition.m_Vector)[3];
    vehicleDoor = this->m_vehicleDoor;
    AP_SET4((this->m_initialActorCharacterPosition).m_Vector, AP_F4(characterPosition.m_Vector)[0], fVar9, fVar6, fVar7);
    this->m_actorCharacterVehicleDoor = vehicleDoor;
    AP_SET4((this->m_actorCharacterPositionChangePerGameStep).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
    this->m_initialActorCharacterHeading = characterHeading;
  }
  else {
    this->m_initialGameStepIndex = gameStepIndex;
    result3 = this->m_speedMetersPerActorCharacterUpdate;
    result2 = AP_F4(characterPosition.m_Vector)[1];
    characterPosition_z2 = AP_F4(characterPosition.m_Vector)[2];
    characterPosition_w2 = AP_F4(characterPosition.m_Vector)[3];
    AP_SET4((this->m_initialActorCharacterPosition).m_Vector, AP_F4(characterPosition.m_Vector)[0], result2, characterPosition_z2, characterPosition_w2);
    if (result3 < result4) {
      result4 = this->m_speedMetersPerGameStep;
      AP_SET4((this->m_actorCharacterPositionChangePerGameStep).m_Vector, fVar6 * fVar9 * result4, fVar7 * fVar9 * result4, characterPosition_z * fVar9 * result4, characterPosition_w * fVar9 * result4);
    }
    else {
      AP_SET4((this->m_actorCharacterPositionChangePerGameStep).m_Vector, fVar6 * 0.25f, fVar7 * 0.25f, characterPosition_z * 0.25f, characterPosition_w * 0.25f);
    }
    this->m_initialActorCharacterHeading = characterHeading;
    this->m_actorCharacterVehicleDoor = this->m_vehicleDoor;
  }
  this->m_actorCharacterHeadingChangePerGameStep = fVar8;
  (this->m_actorCharacterVehiclePtr).m_pPointer = nullptr;
  return;
}

// 0x1ac0b8 Life::Node::Character::GetInToVehicle::Class::~Class
Life__Node__Character__GetInToVehicle__Class::~Life__Node__Character__GetInToVehicle__Class() {

  return;
}

// 0x1ac140 Life::Node::Character::GetInToVehicle::Class::lifeActorCharacterPositionCallBack
struct MAv4 Life__Node__Character__GetInToVehicle__Class::lifeActorCharacterPositionCallBack(unsigned int gameStepIndex) {
  MAv4 MVar1;
  
  MVar1 = AI__Move__position(gameStepIndex, this->m_initialGameStepIndex, this->m_initialActorCharacterPosition, this->m_actorCharacterPositionChangePerGameStep);
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x1ac170 Life::Node::Character::GetInToVehicle::Class::lifeActorCharacterPositionChangePerGameStepCallBack
struct MAv4 Life__Node__Character__GetInToVehicle__Class::lifeActorCharacterPositionChangePerGameStepCallBack(unsigned int gameStepIndex) {
  return AP_VEC<MAv4>(*&(this->m_actorCharacterPositionChangePerGameStep).m_Vector);
}

// 0x1ac178 Life::Node::Character::GetInToVehicle::Class::lifeActorCharacterHeadingCallBack
float Life__Node__Character__GetInToVehicle__Class::lifeActorCharacterHeadingCallBack(unsigned int gameStepIndex) {
  float aI__Move__heading;
  
  aI__Move__heading = AI__Move__heading(gameStepIndex,this->m_initialGameStepIndex, this->m_initialActorCharacterHeading, this->m_actorCharacterHeadingChangePerGameStep);
  return aI__Move__heading;
}

// 0x1ac1a8 Life::Node::Character::GetInToVehicle::Class::lifeActorCharacterHeadingChangePerGameStepCallBack
float Life__Node__Character__GetInToVehicle__Class::lifeActorCharacterHeadingChangePerGameStepCallBack(unsigned int gameStepIndex) {
  return this->m_actorCharacterHeadingChangePerGameStep;
}

// 0x1ac1b0 Life::Node::Character::GetInToVehicle::Class::lifeActorCharacterVehiclePtrCallBack
struct CAutoPtr_CLifeActor_Vehicle_int_ Life__Node__Character__GetInToVehicle__Class::lifeActorCharacterVehiclePtrCallBack(unsigned int unused0) {
  return CAutoPtr_CLifeActor_Vehicle_int_{(decltype(CAutoPtr_CLifeActor_Vehicle_int_::m_pPointer))((this->m_actorCharacterVehiclePtr).m_pPointer)};
}

// 0x1ac1b8 Life::Node::Character::GetInToVehicle::Class::lifeActorCharacterVehicleDoorCallBack
EVehicleDoor Life__Node__Character__GetInToVehicle__Class::lifeActorCharacterVehicleDoorCallBack(unsigned int unused0) {
  return this->m_actorCharacterVehicleDoor;
}

