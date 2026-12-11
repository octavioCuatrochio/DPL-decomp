// STATUS: PORTED untested: 0x100b68 AIVehicleInitialiseCreateVehicle (PS2 crashes on random input; reviewed)
// bucket: manual   PS2 file: Projects/Driver4/Ai/Vehicle/AIVehicle.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/Vehicle/AIVehicle.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"
#include <cmath>
#include <cstdint>
#include <cstring>

static inline ICreateVehicle *aiVehicleCreateVehicleSingleton() {
	// PS2: singleton[0xc4] points at the IVehicleManager base of the ICreateVehicle (at +4); null stays null
	IVehicleManager *manager = (IVehicleManager *)_7hamster_g_aSingletons[0xc4];
	return manager ? static_cast<ICreateVehicle *>(manager) : nullptr;
}

static inline PHbaseObj *aiVehiclePhysicsObject(IVehicle *vehicle) {
	CAutoPtr_IHandling_int_ handling = vehicle->GetHandling();
	return (PHbaseObj *)static_cast<IHandlingInternal *>(handling.m_pPointer)->GetPhysicsObject();
}

// VU0 4-lane dot product: ((x + y) + z) + w
static inline float aiVehicleDot4(const float *a, const float *b) {
	float m[4];
	for (int l = 0; l < 4; l++) m[l] = a[l] * b[l];
	return ((m[0] + m[1]) + m[2]) + m[3];
}

// 0x100b68 AIVehicleInitialiseCreateVehicle
struct CAutoPtr_IVehicle_int_ AIVehicleInitialiseCreateVehicle(struct CAutoPtr_const_IVehicleSpecification_int_ vehicleSpecificationAutoPtr, struct AIVector3FloatClass position, struct AIVector3FloatClass tangentDirectionUnit, struct AIVector3FloatClass normalDirectionUnit, struct AIVector3FloatClass binormalDirectionUnit, struct AIVector3FloatClass velocity, bool snapToTerrain, int tint) {
	// locals in the PS2 build (incl. inlined callees):
	// float heading;
	// struct CAutoPtr_IVehicle_int_ driver3VehicleAutoPtr;
	// uint128_t t1;
	// uint128_t t2;
	// struct ICreateVehicle *result;
	// struct IOverridePhysics__cMaskedSnapshot snap;
	// struct MAm3 result;
	// struct MAq result;
	// MAreal result;
	// struct sSimpleInstruction_eMsgRollingStartEngine_ msg;
	// Hand-written from the asm (0x100b68)
	MAv4 positionVector;
	AP_SET4(positionVector.m_Vector, position.m_x, position.m_y, position.m_z, 1.0f);
	float heading = maATan2(tangentDirectionUnit.m_x, tangentDirectionUnit.m_z);
	ICreateVehicle *createVehicle = aiVehicleCreateVehicleSingleton();
	tVehicleModelUID vehicleType = static_cast<CVehicleSpecification *>(const_cast<IVehicleSpecification *>(vehicleSpecificationAutoPtr.m_pPointer))->GetVehicleType();
	CAutoPtr_IVehicle_int_ driver3VehicleAutoPtr = createVehicle->CreateVehicle(vehicleType, positionVector, heading, snapToTerrain, snapToTerrain, true);
	IVehicle *vehicle = driver3VehicleAutoPtr.m_pPointer;
	if (vehicle == nullptr) return driver3VehicleAutoPtr;
	IOverridePhysics__cMaskedSnapshot snap;
	snap.flags = 0;
	if (!snapToTerrain) {
		MAm3 orientation;
		const float cols[3][4] = {
			{normalDirectionUnit.m_x, normalDirectionUnit.m_y, normalDirectionUnit.m_z, 0.0f},
			{binormalDirectionUnit.m_x, binormalDirectionUnit.m_y, binormalDirectionUnit.m_z, 0.0f},
			{tangentDirectionUnit.m_x, tangentDirectionUnit.m_y, tangentDirectionUnit.m_z, 0.0f},
		};
		memcpy(orientation.m_Matrix.f, cols, sizeof(cols));
		MAq result;
		result = orientation;
		snap.SetPosition(positionVector);
		snap.SetOrientation(result);
	}
	MAv4 velocityVector;
	AP_SET4(velocityVector.m_Vector, velocity.m_x, velocity.m_y, velocity.m_z, 0.0f);
	snap.SetVelocity(velocityVector);
	const float *vv = AP_F4(velocityVector.m_Vector);
	float speedSquared = aiVehicleDot4(vv, vv);
	float speed = sqrtf(fabsf(speedSquared));   // PS2 sqrt.s: sqrt(|x|)
	snap.SetFWSpeed(speed);
	snap.SetRWSpeed(speed);
	static_cast<IControlPhysicsObject *>(vehicle)->ApplyPhysicsState(&snap);
	if (!(speedSquared < 9.9999994e-11f)) {
		sSimpleInstruction_eMsgRollingStartEngine_ msg;
		msg.msgid = (eVehicleMessage)0x35;   // eMsgRollingStartEngine
		vehicle->SendVehicleMessage(msg);
	}
	static_cast<IVehicleInstanceSettings *>(vehicle)->SetTint((uint32)tint);
	return driver3VehicleAutoPtr;
}

// 0x100e58 AIVehicleClass::AIVehicleInitialise
void AIVehicleClass::AIVehicleInitialise(struct CAutoPtr_IVehicle_int_ driver3VehicleAutoPtr, struct CAutoPtr_const_IVehicleSpecification_int_ vehicleSpecificationAutoPtr, struct AIVector3FloatClass position, struct AIVector3FloatClass tangentDirectionUnit, struct AIVector3FloatClass normalDirectionUnit, struct AIVector3FloatClass binormalDirectionUnit, struct AIVector3FloatClass velocity, int tint, bool borrowed, bool driverIsDead, bool responsibleForDriver3Vehicle) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv3 v3Size;
	// struct PHcollisionModel *pModel;
	// AIVehicleAutoPtrClass AIVehicleAutoPtr;
	// uint128_t t1;
	// uint128_t t2;
	// struct PHprimitive *pPrim;
	// struct MAm4 ICR;
	// MAreal dummy;
	// Hand-written from the asm (0x100e58)
	this->m_responsibleForDriver3Vehicle = responsibleForDriver3Vehicle;
	this->m_driver3VehicleAutoPtr.m_pPointer = driver3VehicleAutoPtr.m_pPointer;
	this->m_postCollisionCallBacked = false;
	this->m_maximumPostCollisionCallBackImpulseMagnitudeSquared = 0.0f;
	this->m_ui8PostCollisionCountdown = 0;
	this->m_climbingCharacterAutoPtr.m_pPointer = nullptr;
	this->m_weaponDischargedTowards = false;
	this->m_failedHijack = false;
	this->m_awayFromJourney = false;
	this->m_bReactToChaseAIInFront = false;
	this->m_bReactToChaseAIBehind = false;
	this->m_tint = tint;
	this->m_driverIsDead = driverIsDead;
	this->m_rNumberOfStepsBetweenAICivilianCarStep = 30.0f;
	this->m_rNumberOfStepsBetweenAICivilianCarStepReciprocal = 0.033333335f;
	this->m_rNearestLODSpikeDistanceSquared = 999999.0f;
	this->AIVehicleSetIsBorrowed(borrowed);
	if (this->m_driver3VehicleAutoPtr.m_pPointer != nullptr) {
		AIVehiclePostCollisionCallbackHandleClass &handle = this->m_AIVehiclePostCollisionCallbackHandle;
		handle.m_vehicleAutoPtr.m_pPointer = driver3VehicleAutoPtr.m_pPointer;
		handle.m_AIVehicleAutoPtr = this;
		handle.m_driver3VehiclePostCollisionCallbackHandlePtr = nullptr;
		PHbaseObj *physicsObject = aiVehiclePhysicsObject(driver3VehicleAutoPtr.m_pPointer);
		handle.m_driver3VehiclePostCollisionCallbackHandlePtr = (IPostCollisionCallbackHandle *)(intptr_t)phObjectPostCollisionCallBackData(physicsObject);
		phObjectPostCollisionCallBackDataSet(physicsObject, &handle);   // PS2 stores the 32-bit pointer as int
		phObjectPreCollisionCallBackDataSet(physicsObject, (void *)(uintptr_t)3);
	}
	MAv3 v3Size;
	AP_SET4(v3Size.m_Vector, 1.8f, 5.5f, 1.4f, 0.0f);
	MAv4 inPosition, inTangent, inNormal, inBinormal, inVelocity;
	AP_SET4(inPosition.m_Vector, position.m_x, position.m_y, position.m_z, 1.0f);
	AP_SET4(inTangent.m_Vector, tangentDirectionUnit.m_x, tangentDirectionUnit.m_y, tangentDirectionUnit.m_z, 0.0f);
	AP_SET4(inNormal.m_Vector, normalDirectionUnit.m_x, normalDirectionUnit.m_y, normalDirectionUnit.m_z, 0.0f);
	AP_SET4(inBinormal.m_Vector, binormalDirectionUnit.m_x, binormalDirectionUnit.m_y, binormalDirectionUnit.m_z, 0.0f);
	AP_SET4(inVelocity.m_Vector, velocity.m_x, velocity.m_y, velocity.m_z, 0.0f);
	PHcollisionModel *pModel = static_cast<CVehicleSpecification *>(const_cast<IVehicleSpecification *>(vehicleSpecificationAutoPtr.m_pPointer))->GetCollisionModel();
	if (phCMGetCount(pModel) > 0) {
		PHprimitive *pPrim = phCMGetPrimitive(pModel, 0);
		if (pPrim != nullptr) {
			phCMPrimitiveGetBox(pPrim, &v3Size);
			MAm4 ICR;
			phCMPrimitiveGetTransform(pPrim, &ICR);
			MAm4 copy = ICR;
			ICR.invertRotateTranslate(copy);
			float *c3 = AP_F4(ICR.m_Matrix.col[3]);
			AP_SET4(ICR.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
			const float *c0 = AP_F4(ICR.m_Matrix.col[0]);
			const float *c1 = AP_F4(ICR.m_Matrix.col[1]);
			const float *c2 = AP_F4(ICR.m_Matrix.col[2]);
			float *sz = AP_F4(v3Size.m_Vector);
			float in[4] = {sz[0], sz[1], sz[2], 1.0f};   // vmul.w vf1, vf0, vf0
			float r[4];
			for (int l = 0; l < 4; l++) r[l] = ((c0[l] * in[0] + c1[l] * in[1]) + c2[l] * in[2]) + c3[l] * in[3];
			r[3] = 0.0f;   // vsub.w vf1, vf0, vf0
			r[1] = -r[1];
			AP_SET4(v3Size.m_Vector, r[0] * 2.0f, r[1] * 2.0f, r[2] * 2.0f, 1.0f);
		}
	}
	this->m_VirtualVehicle.AIVirtualVehicleInitialise(vehicleSpecificationAutoPtr, tint, v3Size, inPosition, inTangent, inNormal, inBinormal, inVelocity);
	NetworkAddAIVehicle(this);
}

// 0x1011c0 AIVehicleClass::~AIVehicleClass
AIVehicleClass::~AIVehicleClass() {
	// locals in the PS2 build (incl. inlined callees):
	// PHobject *handlingInternalPHobjectPtr;
	// struct ICreateVehicle *result;
	// struct CAutoPtr_const_IVehicle_int_ piToDelete1;
	// struct IVehicle *p;
	// struct IVehicle *from;
	// int __in_chrg;
	// Hand-written from the asm (0x1011c0); PS2 vtable stores: no PC equivalent
	((CCharacterTargetManager *)_7hamster_g_aSingletons[0x73])->Notify_Deletion(this, (ETargetType)2);   // ETarget_AIVehicle
	if (this->m_driver3VehicleAutoPtr.m_pPointer != nullptr) {
		PHbaseObj *physicsObject = aiVehiclePhysicsObject(this->m_driver3VehicleAutoPtr.m_pPointer);
		phObjectPostCollisionCallBackDataSet(physicsObject, this->m_AIVehiclePostCollisionCallbackHandle.m_driver3VehiclePostCollisionCallbackHandlePtr);
		phObjectPreCollisionCallBackDataSet(physicsObject, (void *)(uintptr_t)1);
		this->m_AIVehiclePostCollisionCallbackHandle.m_AIVehicleAutoPtr = nullptr;
		this->m_AIVehiclePostCollisionCallbackHandle.m_vehicleAutoPtr.m_pPointer = nullptr;
		this->m_AIVehiclePostCollisionCallbackHandle.m_driver3VehiclePostCollisionCallbackHandlePtr = nullptr;
		if (this->m_responsibleForDriver3Vehicle) {
			CAutoPtr_const_IVehicle_int_ pingingOut;
			pingingOut.m_pPointer = this->m_driver3VehicleAutoPtr.m_pPointer;
			((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->Notify_VehiclePingOut(pingingOut);
			CAutoPtr_const_IVehicle_int_ piToDelete1;
			piToDelete1.m_pPointer = this->m_driver3VehicleAutoPtr.m_pPointer;
			ICreateVehicle *createVehicle = aiVehicleCreateVehicleSingleton();
			this->m_driver3VehicleAutoPtr.m_pPointer = nullptr;
			static_cast<IDelete_const_IVehicle_ *>(createVehicle)->DeleteObject(piToDelete1);
		}
	}
	// the PS2's inlined ~AIVirtualVehicleClass (RemoveVirtualVehicle(&m_VirtualVehicle)) is the C++ member
	// destructor here: it runs after this body
}

// 0x101330 AIVehicleClass::residentAreaDependantPosition
struct MAv2 AIVehicleClass::residentAreaDependantPosition() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 position;
	// MAreal x;
	// MAreal y;
	// struct MAv2 result;
	// Hand-written from the asm (0x101330)
	MAv4 position;
	if (this->m_driver3VehicleAutoPtr.m_pPointer == nullptr) {
		position.m_Vector = this->m_VirtualVehicle.m_mam4CurrentTransformationMatrix.m_Matrix.col[3];
	} else {
		position = static_cast<IMovingObject *>(this->m_driver3VehicleAutoPtr.m_pPointer)->GetPosition();
	}
	const float *p = AP_F4(position.m_Vector);
	MAv2 result;
	result.m_Vector.v[0] = p[0];
	result.m_Vector.v[1] = p[2];
	return result;
}

// 0x1013a0 AIVehicleClass::PostCollisionCallBack
void AIVehicleClass::PostCollisionCallBack(PHbaseObj *object, PHbaseObj *collidedObject, PHcollisionFrameInfo *collisionFrameInfo, struct MAv3 *impulse) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IPostCollisionCallBack_int_ postCollisionCallBackAutoPtr;
  IPostCollisionCallbackHandle *pIVar1;
  CAutoPtr_IPostCollisionCallBack_int_ CVar2;
  float fVar3;
  
  this->m_postCollisionCallBacked = true;
  fVar3 = AP_F4(impulse->m_Vector)[0] * AP_F4(impulse->m_Vector)[0] + AP_F4(impulse->m_Vector)[1] * AP_F4(impulse->m_Vector)[1]
          + AP_F4(impulse->m_Vector)[2] * AP_F4(impulse->m_Vector)[2];
  if (this->m_maximumPostCollisionCallBackImpulseMagnitudeSquared < fVar3) {
    this->m_maximumPostCollisionCallBackImpulseMagnitudeSquared = fVar3;
  }
  if (2.5e+07f < this->m_maximumPostCollisionCallBackImpulseMagnitudeSquared) {
    this->m_ui8PostCollisionCountdown = '\0';
  }
  else {
    this->m_ui8PostCollisionCountdown = '\x04';
  }
  pIVar1 = (this->m_AIVehiclePostCollisionCallbackHandle).
           m_driver3VehiclePostCollisionCallbackHandlePtr;
  if ((pIVar1 != nullptr) && (CVar2 = (pIVar1)->HandleObject(), CVar2.m_pPointer != nullptr)) {
    ((CVar2.m_pPointer))->PostCollisionCallBack(object, collidedObject, collisionFrameInfo, impulse);
  }
  return;
}

// 0x1014a0 AIVehicleClass::speed
float AIVehicleClass::speed() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal result;
  IVehicle *pIVar1;
  float fVar2;
  float v4Velocity_y;
  float v4Velocity_z;
  float v4Velocity_w;
  
  pIVar1 = (this->m_driver3VehicleAutoPtr).m_pPointer;
  if (pIVar1 == nullptr) {
    fVar2 = AP_F4((this->m_VirtualVehicle).m_v4Velocity.m_Vector)[0];
    v4Velocity_y = AP_F4((this->m_VirtualVehicle).m_v4Velocity.m_Vector)[1];
    v4Velocity_z = AP_F4((this->m_VirtualVehicle).m_v4Velocity.m_Vector)[2];
    v4Velocity_w = AP_F4((this->m_VirtualVehicle).m_v4Velocity.m_Vector)[3];
    fVar2 = SQRT(fVar2 * fVar2 + v4Velocity_y * v4Velocity_y + v4Velocity_z * v4Velocity_z + v4Velocity_w * v4Velocity_w);
  }
  else {
    fVar2 = (pIVar1)->GetSpeed();
  }
  return fVar2;
}

// 0x101508 AIVehicleClass::vehicleGetWheelContactPosition
struct MAv4 AIVehicleClass::vehicleGetWheelContactPosition(eWheelIndex wheelIndex) {
	// locals in the PS2 build (incl. inlined callees):
	// eWheelIndex i;
	// MAreal y;
	// uint128_t t2;
	// uint128_t t1;
  IVehicle *pIVar1;
  CVehicleSpecification *this_00;
  MAv4 MVar2;
  MAv4 MVar3;
  
  pIVar1 = (this->m_driver3VehicleAutoPtr).m_pPointer;
  if (pIVar1 == (IVehicle *)0x0) {
    this_00 = (CVehicleSpecification *)(this->m_VirtualVehicle).m_piVehicleSpecification.m_pPointer;
    MVar3 = ((CVehicleSpecification *)(this_00))->CVehicleSpecification::GetWheelCentrePosition(wheelIndex, (cVehicleProperties *)0x0);
    AP_F4(MVar2.m_Vector)[1] = AP_F4(MVar3.m_Vector)[1] - this_00->m_WheelRadii[wheelIndex];
    AP_F4(MVar2.m_Vector)[0] = AP_F4(MVar3.m_Vector)[0] - 0.0f;
    AP_F4(MVar2.m_Vector)[2] = AP_F4(MVar3.m_Vector)[2] - 0.0f;
    AP_F4(MVar2.m_Vector)[3] = AP_F4(MVar3.m_Vector)[3] - 0.0f;
  }
  else {
    MVar2 = (pIVar1)->GetWheelContactPosition(wheelIndex);
  }
  return AP_VEC<MAv4>(MVar2.m_Vector);
}

// 0x101598 AIVehicleClass::isBike
bool AIVehicleClass::isBike() {
  IVehicle *pIVar1;
  bool bVar2;
  CAutoPtr_const_IVehicleSpecification_int_ this_00;
  eVehicleType vehicleClass;
  
  pIVar1 = (this->m_driver3VehicleAutoPtr).m_pPointer;
  if (pIVar1 == nullptr) {
    this_00.m_pPointer = (this->m_VirtualVehicle).m_piVehicleSpecification.m_pPointer;
  }
  else {
    this_00 = (pIVar1)->GetSpecification();
  }
  vehicleClass = (((CVehicleSpecification *)this_00.m_pPointer))->CVehicleSpecification::GetVehicleClass();
  if (((vehicleClass == eVehicleType_Bike) || (vehicleClass == eVehicleType_RoadBike)) || (bVar2 = false, vehicleClass == eVehicleType_Moped)) {
    bVar2 = true;
  }
  return bVar2;
}

// 0x101608 AIVehicleClass::Virtualise
void AIVehicleClass::Virtualise(struct AI__Civilian__Journey__Class *journey, MAreal desiredWithinLaneOffset) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 realVehicleTransformationMatrix;
	// PHobject *handlingInternalPHobjectPtr;
	// struct MAv4 closestPosition;
	// MAreal distSquared;
	// MAreal journeyParameter;
	// MAreal newJourneyParameter;
	// struct MAv4 tangent;
	// struct MAv4 normal;
	// struct MAv4 binormal;
	// struct MAm4 newTransformationMatrix;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal inLastCalculatedJourneyParameter;
	// MAreal s;
	// MAreal dummy;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__SegmentTypeEnum_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ segmentTypeListIterator;
	// MAreal oldHeading;
	// MAreal diffHeading;
	// struct MAv4 normalProjection;
	// MAreal threshold;
	// MAreal result;
	// struct MAv4 result;
	// MAreal x;
	// struct ICreateVehicle *result;
	// struct CAutoPtr_const_IVehicle_int_ piToDelete1;
	// struct IVehicle *p;
	// struct IVehicle *from;
	// Hand-written from the asm (0x101608)
	IVehicle *vehicle = this->m_driver3VehicleAutoPtr.m_pPointer;
	this->m_VirtualVehicle.m_ui32StepGameFrame = (uint32)((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame;
	MAm4 realVehicleTransformationMatrix = static_cast<IMovingObject *>(vehicle)->GetMatrix();
	this->m_VirtualVehicle.m_mam4OldTransformationMatrix = realVehicleTransformationMatrix;
	this->m_VirtualVehicle.m_mam4CurrentTransformationMatrix = realVehicleTransformationMatrix;
	MAm4 newTransformationMatrix = realVehicleTransformationMatrix;
	if (journey != nullptr) {
		float distSquared = 0.0f;
		MAv4 closestPosition;
		AP_SET4(closestPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
		MAv4 position;
		position.m_Vector = realVehicleTransformationMatrix.m_Matrix.col[3];
		float parameter = journey->closestParameter(position, distSquared, closestPosition);
		this->m_VirtualVehicle.m_rLastCalculatedJourneyParameter = parameter;
		float reciprocalLength = journey->m_reciprocalLength;
		float speed = static_cast<IMovingObject *>(this->m_driver3VehicleAutoPtr.m_pPointer)->GetSpeed();
		float advance = reciprocalLength * speed;
		advance = advance * this->m_rNumberOfStepsBetweenAICivilianCarStep;
		advance = advance * 0.008333334f;
		parameter = parameter + advance;
		MAv4 tangent, normal, binormal;
		journey->coordinateFrame(parameter, tangent, normal, binormal);
		MAv4 journeyPosition = journey->position(parameter);
		const float *jp = AP_F4(journeyPosition.m_Vector);
		const float *nv = AP_F4(normal.m_Vector);
		const float *bv = AP_F4(binormal.m_Vector);
		float offsetPosition[4];
		for (int l = 0; l < 4; l++) offsetPosition[l] = jp[l] + nv[l] * desiredWithinLaneOffset;
		float restHeight = static_cast<CVehicleSpecification *>(const_cast<IVehicleSpecification *>(this->m_VirtualVehicle.m_piVehicleSpecification.m_pPointer))->GetRestHeight(true);
		float *n0 = AP_F4(newTransformationMatrix.m_Matrix.col[0]);
		float *n1 = AP_F4(newTransformationMatrix.m_Matrix.col[1]);
		float *n2 = AP_F4(newTransformationMatrix.m_Matrix.col[2]);
		float *n3 = AP_F4(newTransformationMatrix.m_Matrix.col[3]);
		float bt[4];
		memcpy(bt, bv, 16);
		for (int l = 0; l < 4; l++) n3[l] = offsetPosition[l] + bt[l] * restHeight;
		memcpy(n1, bt, 16);
		memcpy(n0, nv, 16);
		memcpy(n2, AP_F4(tangent.m_Vector), 16);
		struct fixed_list_node_pointers *segmentTypeListIterator = journey->m_segmentTypeList.m_end.next;
		typedef fuz_inline::node_t<SegmentTypeListClass> SegmentTypeNode;
		if ((int)fuz_inline::value<SegmentTypeNode>(segmentTypeListIterator) == 0) {
			const float *r0 = AP_F4(realVehicleTransformationMatrix.m_Matrix.col[0]);
			const float *r1 = AP_F4(realVehicleTransformationMatrix.m_Matrix.col[1]);
			const float *r2 = AP_F4(realVehicleTransformationMatrix.m_Matrix.col[2]);
			const float *r3 = AP_F4(realVehicleTransformationMatrix.m_Matrix.col[3]);
			float realHeading = maATan2(r2[0], r2[2]);
			float newHeading = maATan2(n2[0], n2[2]);
			float headingDifference = newHeading - realHeading;
			if (3.1415927f < headingDifference) {
				headingDifference = headingDifference - 6.2831855f;
			} else if (headingDifference < -3.1415927f) {
				headingDifference = headingDifference + 6.2831855f;
			}
			float diff[4];
			for (int l = 0; l < 4; l++) diff[l] = n3[l] - r3[l];
			float d0 = aiVehicleDot4(diff, r0);
			float d2 = aiVehicleDot4(diff, r2);
			float d1 = aiVehicleDot4(diff, r1);
			float alongZ[4], alongY[4], alongX[4];
			for (int l = 0; l < 4; l++) {
				alongZ[l] = r2[l] * d2;
				alongY[l] = r1[l] * d1;
				alongX[l] = r0[l] * d0;
			}
			if (d0 * headingDifference < 0.0f) headingDifference = 0.0f;
			headingDifference = fabsf(headingDifference);
			float sinValue = maSin(headingDifference);
			float cosValue = maCos(headingDifference);
			float ratio = sinValue / cosValue;   // PS2 FPU: x/0 gives +-max
			float lengthSquaredZ = aiVehicleDot4(alongZ, alongZ);
			float lengthSquaredX = aiVehicleDot4(alongX, alongX);
			ratio = (ratio + 0.05f) * 0.5f;
			if ((lengthSquaredZ * ratio) * ratio < lengthSquaredX) {
				float lengthZ = sqrtf(fabsf(lengthSquaredZ));   // PS2 sqrt.s: sqrt(|x|)
				float side = aiVehicleDot4(diff, r0);
				float lateral[4];
				for (int l = 0; l < 4; l++) lateral[l] = (r0[l] * lengthZ) * ratio;
				if (side < 0.0f) {
					for (int l = 0; l < 4; l++) lateral[l] = lateral[l] * -1.0f;
				}
				for (int l = 0; l < 4; l++) n3[l] = ((r3[l] + lateral[l]) + alongZ[l]) + alongY[l];
			}
		}
	}
	this->m_VirtualVehicle.m_mam4NewTransformationMatrix = newTransformationMatrix;
	this->m_VirtualVehicle.m_v4Velocity = static_cast<IMovingObject *>(this->m_driver3VehicleAutoPtr.m_pPointer)->GetVelocity();
	PHbaseObj *physicsObject = aiVehiclePhysicsObject(this->m_driver3VehicleAutoPtr.m_pPointer);
	phObjectPostCollisionCallBackDataSet(physicsObject, this->m_AIVehiclePostCollisionCallbackHandle.m_driver3VehiclePostCollisionCallbackHandlePtr);
	phObjectPreCollisionCallBackDataSet(physicsObject, (void *)(uintptr_t)1);
	this->m_AIVehiclePostCollisionCallbackHandle.m_AIVehicleAutoPtr = nullptr;
	this->m_AIVehiclePostCollisionCallbackHandle.m_vehicleAutoPtr.m_pPointer = nullptr;
	this->m_AIVehiclePostCollisionCallbackHandle.m_driver3VehiclePostCollisionCallbackHandlePtr = nullptr;
	if (this->m_responsibleForDriver3Vehicle) {
		CAutoPtr_const_IVehicle_int_ piToDelete1;
		piToDelete1.m_pPointer = this->m_driver3VehicleAutoPtr.m_pPointer;
		ICreateVehicle *createVehicle = aiVehicleCreateVehicleSingleton();
		this->m_driver3VehicleAutoPtr.m_pPointer = nullptr;
		static_cast<IDelete_const_IVehicle_ *>(createVehicle)->DeleteObject(piToDelete1);
	}
}

// 0x101b08 AIVehicleClass::Devirtualise
void AIVehicleClass::Devirtualise(struct CAutoPtr_IVehicle_int_ driver3VehicleAutoPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// AIVehicleAutoPtrClass AIVehicleAutoPtr;
	// Hand-written from the asm (0x101b08)
	this->m_driver3VehicleAutoPtr.m_pPointer = driver3VehicleAutoPtr.m_pPointer;
	AIVehiclePostCollisionCallbackHandleClass &handle = this->m_AIVehiclePostCollisionCallbackHandle;
	handle.m_vehicleAutoPtr.m_pPointer = driver3VehicleAutoPtr.m_pPointer;
	handle.m_AIVehicleAutoPtr = this;
	handle.m_driver3VehiclePostCollisionCallbackHandlePtr = nullptr;
	PHbaseObj *physicsObject = aiVehiclePhysicsObject(driver3VehicleAutoPtr.m_pPointer);
	handle.m_driver3VehiclePostCollisionCallbackHandlePtr = (IPostCollisionCallbackHandle *)(intptr_t)phObjectPostCollisionCallBackData(physicsObject);
	phObjectPostCollisionCallBackDataSet(physicsObject, &handle);   // PS2 stores the 32-bit pointer as int
	phObjectPreCollisionCallBackDataSet(physicsObject, (void *)(uintptr_t)3);
}

// 0x101ba0 AIVehiclePostCollisionCallbackHandleClass::AIVehiclePostCollisionCallbackHandleClass
AIVehiclePostCollisionCallbackHandleClass::AIVehiclePostCollisionCallbackHandleClass() {
  this->m_AIVehicleAutoPtr = (AIVehicleAutoPtrClass)0x0;

  (this->m_vehicleAutoPtr).m_pPointer = nullptr;
                    /* end of inlined section */
  this->m_driver3VehiclePostCollisionCallbackHandlePtr = nullptr;
}

// 0x101bc0 AIVehiclePostCollisionCallbackHandleClass::HandleObject
struct CAutoPtr_IPostCollisionCallBack_int_ AIVehiclePostCollisionCallbackHandleClass::HandleObject() {
	// locals in the PS2 build (incl. inlined callees):
	// struct AIVehicleClass *pToCopy;
	// struct AIVehicleClass *from;
	// struct AIVehicleClass *p;
	// Hand-written from the asm (0x101bc0)
	CAutoPtr_IPostCollisionCallBack_int_ result;
	AIVehicleClass *p = this->m_AIVehicleAutoPtr;
	result.m_pPointer = p ? static_cast<IPostCollisionCallBack *>(p) : nullptr;
	return result;
}

// 0x101bd0 AIVehiclePostCollisionCallbackHandleClass::postCollisionCallbackHandleVehicleCallbackHandlePtr
struct sVehicleCallbackHandle *AIVehiclePostCollisionCallbackHandleClass::postCollisionCallbackHandleVehicleCallbackHandlePtr() {
  return nullptr;
}

// 0x101bd8 AIVehiclePostCollisionCallbackHandleClass::postCollisionCallbackHandleVehicleAutoPtr
struct CAutoPtr_IVehicle_int_ AIVehiclePostCollisionCallbackHandleClass::postCollisionCallbackHandleVehicleAutoPtr() {
  return CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))((this->m_vehicleAutoPtr).m_pPointer)};
}

// 0x101be0 AIVehicleClass::release
void AIVehicleClass::release() {
	NetworkRemoveAIVehicle(this);
}

// 0x101c00 AIVehicleClass::residentAreaDependantRadius
float AIVehicleClass::residentAreaDependantRadius() {
  IVehicle *pIVar1;
  float fVar2;
  
  pIVar1 = (this->m_driver3VehicleAutoPtr).m_pPointer;
  if (pIVar1 == nullptr) {
    fVar2 = ((this->m_VirtualVehicle).m_piVehicleSpecification.m_pPointer)->m_BoundingRadius;
  }
  else {
    fVar2 = (pIVar1)->GetBoundingRadius();
  }
  return fVar2 * 1.3f;
}

// 0x101c60 AIVehicleClass::AIVehicleSetIsBorrowed
void AIVehicleClass::AIVehicleSetIsBorrowed(bool inIsBorrowed) {
  this->m_bIsBorrowed = inIsBorrowed;
  if (inIsBorrowed) {
    this->m_bHasEverBeenBorrowed = true;
  }
  return;
}

// 0x101c78 AIVehicleClass::AIVehicleGetIsBorrowed
bool AIVehicleClass::AIVehicleGetIsBorrowed() {
  return this->m_bIsBorrowed;
}

// 0x101c80 AIVehicleClass::AIVehicleGetHasEverBeenBorrowed
bool AIVehicleClass::AIVehicleGetHasEverBeenBorrowed() {
  return this->m_bHasEverBeenBorrowed;
}

// 0x101c88 AIVehicleClass::AIVehiclePostCollisionCallBacked
bool AIVehicleClass::AIVehiclePostCollisionCallBacked() {
  return this->m_postCollisionCallBacked;
}

// 0x101c90 AIVehicleClass::AIVehicleMaximumPostCollisionCallBackImpulseMagnitudeSquared
float AIVehicleClass::AIVehicleMaximumPostCollisionCallBackImpulseMagnitudeSquared() {
  return this->m_maximumPostCollisionCallBackImpulseMagnitudeSquared;
}

// 0x101c98 AIVehicleClass::AIVehicleSetDriverIsDead
void AIVehicleClass::AIVehicleSetDriverIsDead() {
  this->m_driverIsDead = true;
  return;
}

// 0x101ca8 AIVehicleClass::AIVehicleClearDriverIsDead
void AIVehicleClass::AIVehicleClearDriverIsDead() {
  this->m_driverIsDead = false;
  return;
}

// 0x101cb0 AIVehicleClass::AIVehicleDriverIsDead
bool AIVehicleClass::AIVehicleDriverIsDead() {
  return this->m_driverIsDead;
}

// 0x101cb8 AIVehicleClass::climbingCharacter
struct CAutoPtr_ICharacter_int_ AIVehicleClass::climbingCharacter() {
  return CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))((this->m_climbingCharacterAutoPtr).m_pPointer)};
}

// 0x101cc0 AIVehicleClass::setClimbingCharacter
void AIVehicleClass::setClimbingCharacter(struct CAutoPtr_ICharacter_int_ characterAutoPtr) {
  (this->m_climbingCharacterAutoPtr).m_pPointer = characterAutoPtr.m_pPointer;
  return;
}

// 0x101cc8 AIVehicleClass::weaponDischargedTowards
bool AIVehicleClass::weaponDischargedTowards() {
  return this->m_weaponDischargedTowards;
}

// 0x101cd0 AIVehicleClass::setWeaponDischargedTowards
void AIVehicleClass::setWeaponDischargedTowards() {
  this->m_weaponDischargedTowards = true;
  return;
}

// 0x101ce0 AIVehicleClass::failedHijack
bool AIVehicleClass::failedHijack() {
  return this->m_failedHijack;
}

// 0x101ce8 AIVehicleClass::setFailedHijack
void AIVehicleClass::setFailedHijack() {
  this->m_failedHijack = true;
  return;
}

// 0x101cf8 AIVehicleClass::setAwayFromJourney
void AIVehicleClass::setAwayFromJourney() {
  this->m_awayFromJourney = true;
  return;
}

// 0x101d08 AIVehicleClass::clearAwayFromJourney
void AIVehicleClass::clearAwayFromJourney() {
  this->m_awayFromJourney = false;
  return;
}

// 0x101d10 AIVehicleClass::awayFromJourney
bool AIVehicleClass::awayFromJourney() {
  return this->m_awayFromJourney;
}

// 0x101d18 AIVehicleClass::vehicleActivateLamp
void AIVehicleClass::vehicleActivateLamp(ePartSubType type, bool b, bool override) {
	// locals in the PS2 build (incl. inlined callees):
	// bool inNightlightsOn;
	// bool inBrakeLightsOn;
	// bool inLeftIndicatorOn;
	// bool inRightIndicatorOn;
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_driver3VehicleAutoPtr).m_pPointer;
  if (pIVar1 == nullptr) {
    if (type == PST_LHEADLIGHT) {
      (this->m_VirtualVehicle).m_bNightlightsOn = b;
    }
    else if ((int)type < 0x33) {
      if (type == PST_LBRAKELIGHT) {
        (this->m_VirtualVehicle).m_bBrakeLightsOn = b;
      }
    }
    else if (type == PST_FLINDICATOR) {
      (this->m_VirtualVehicle).m_bLeftIndicatorOn = b;
    }
    else if (type == PST_FRINDICATOR) {
      (this->m_VirtualVehicle).m_bRightIndicatorOn = b;
    }
  }
  else {
    (pIVar1)->ActivateLamp(type, b, override);
  }
  return;
}

// 0x101da8 AIVehicleClass::vehicleDisableBrakeSound
void AIVehicleClass::vehicleDisableBrakeSound(bool b) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_driver3VehicleAutoPtr).m_pPointer;
  if (pIVar1 != nullptr) {
    (pIVar1)->DisableBrakeSound(b);
  }
  return;
}

// 0x101de0 AIVehicleClass::vehicleSpecificationGetMarkerPosition
void AIVehicleClass::vehicleSpecificationGetMarkerPosition(struct MAv4 &position, ePartType partType, ePartSubType partSubType) {
	auto *position__p = &position;
  IVehicle *pIVar1;
  CAutoPtr_const_IVehicleSpecification_int_ this_00;
  
  pIVar1 = (this->m_driver3VehicleAutoPtr).m_pPointer;
  if (pIVar1 == (IVehicle *)0x0) {
    ((CVehicleSpecification *)((CVehicleSpecification *)(this->m_VirtualVehicle).m_piVehicleSpecification.m_pPointer))->CVehicleSpecification::GetMarkerPosition(*(position__p), partType, partSubType);
  }
  else {
    this_00 = (pIVar1)->GetSpecification();
    ((CVehicleSpecification *)((CVehicleSpecification *)this_00.m_pPointer))->CVehicleSpecification::GetMarkerPosition(*(position__p), partType, partSubType);
  }
  return;
}

// 0x101e68 AIVehicleClass::isVehicle
bool AIVehicleClass::isVehicle(struct CAutoPtr_const_IVehicle_int_ vehicleAutoPtr) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_driver3VehicleAutoPtr).m_pPointer;
  if (pIVar1 == nullptr) {
    return false;
  }
  return vehicleAutoPtr.m_pPointer == pIVar1;
}

// 0x101e88 AIVehicleClass::position
struct MAv4 AIVehicleClass::position() {
	// Hand-written from the asm (0x101e88)
	if (this->m_driver3VehicleAutoPtr.m_pPointer == nullptr) {
		MAv4 result;
		result.m_Vector = this->m_VirtualVehicle.m_mam4CurrentTransformationMatrix.m_Matrix.col[3];
		return result;
	}
	return static_cast<IMovingObject *>(this->m_driver3VehicleAutoPtr.m_pPointer)->GetPosition();
}

// 0x101ec8 AIVehicleClass::heading
float AIVehicleClass::heading() {
  IVehicle *pIVar1;
  float fVar2;
  
  pIVar1 = (this->m_driver3VehicleAutoPtr).m_pPointer;
  if (pIVar1 == nullptr) {
    fVar2 = maATan2(AP_F4((this->m_VirtualVehicle).m_mam4CurrentTransformationMatrix.m_Matrix.col[2])[0], AP_F4((this->m_VirtualVehicle).m_mam4CurrentTransformationMatrix.m_Matrix.col[2])[2]);
  }
  else {
    fVar2 = (pIVar1)->GetHeading();
  }
  return fVar2;
}

// 0x101f30 AIVehicleClass::length
float AIVehicleClass::length() {
  IVehicle *pIVar1;
  float fVar2;
  
  pIVar1 = (this->m_driver3VehicleAutoPtr).m_pPointer;
  if (pIVar1 == nullptr) {
    fVar2 = AP_F4((this->m_VirtualVehicle).m_v3Size.m_Vector)[2];
  }
  else {
    fVar2 = (pIVar1)->movingObjectLength();
  }
  return fVar2;
}

// 0x101f70 AIVehicleClass::height
float AIVehicleClass::height() {
  IVehicle *pIVar1;
  float fVar2;
  
  pIVar1 = (this->m_driver3VehicleAutoPtr).m_pPointer;
  if (pIVar1 == nullptr) {
    fVar2 = AP_F4((this->m_VirtualVehicle).m_v3Size.m_Vector)[1];
  }
  else {
    fVar2 = (pIVar1)->movingObjectHeight();
  }
  return fVar2;
}

// 0x101fb0 AIVehicleClass::radius
float AIVehicleClass::radius() {
  IVehicle *pIVar1;
  float fVar2;
  
  pIVar1 = (this->m_driver3VehicleAutoPtr).m_pPointer;
  if (pIVar1 == nullptr) {
    fVar2 = ((this->m_VirtualVehicle).m_piVehicleSpecification.m_pPointer)->m_BoundingRadius;
  }
  else {
    fVar2 = (pIVar1)->GetBoundingRadius();
  }
  return fVar2;
}

// 0x101ff8 AIVehicleClass::vehiclePhysicsPriority
eVehicleControl AIVehicleClass::vehiclePhysicsPriority() {
  IVehicle *pIVar1;
  eVehiclePriority eVar2;
  
  pIVar1 = (this->m_driver3VehicleAutoPtr).m_pPointer;
  if (pIVar1 == nullptr) {
    eVar2 = eVehicleControlCivAICruising;
  }
  else {
    eVar2 = (pIVar1)->GetPhysicsPriority();
  }
  return eVar2;
}

// 0x102038 AIVehicleClass::vehicleSetPhysicsPriority
void AIVehicleClass::vehicleSetPhysicsPriority(eVehicleControl vehicleControl) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_driver3VehicleAutoPtr).m_pPointer;
  if (pIVar1 != nullptr) {
    (pIVar1)->SetPhysicsPriority(vehicleControl);
  }
  return;
}

// 0x102078 AIVehicleClass::vehicleSetRenderingPriority
void AIVehicleClass::vehicleSetRenderingPriority(eVehicleControl vehicleControl) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_driver3VehicleAutoPtr).m_pPointer;
  if (pIVar1 != nullptr) {
    (pIVar1)->SetRenderingPriority(vehicleControl);
  }
  return;
}

// 0x1020b0 AIVehicleClass::vehicleHandlingGetUpdateFraction
float AIVehicleClass::vehicleHandlingGetUpdateFraction() {
  IVehicle *pIVar1;
  CAutoPtr_IHandling_int_ handling;
  float fVar3;
  
  pIVar1 = (this->m_driver3VehicleAutoPtr).m_pPointer;
  if (pIVar1 == nullptr) {
    fVar3 = 0.0f;
  }
  else {
    handling = (pIVar1)->GetHandling();
    fVar3 = BITCAST(float,((handling.m_pPointer))->GetUpdateFraction() );
  }
  return fVar3;
}

// 0x102100 AIVehicleClass::vehicleHandlingGetUpdateRate
float AIVehicleClass::vehicleHandlingGetUpdateRate() {
  IVehicle *pIVar1;
  CAutoPtr_IHandling_int_ handling;
  float fVar3;
  
  pIVar1 = (this->m_driver3VehicleAutoPtr).m_pPointer;
  if (pIVar1 == nullptr) {
    fVar3 = 0.0f;
  }
  else {
    handling = (pIVar1)->GetHandling();
    fVar3 = BITCAST(float,((handling.m_pPointer))->GetUpdateRate());
  }
  return fVar3;
}

// 0x102150 AIVehicleClass::vehicleIsWheelPresent
bool AIVehicleClass::vehicleIsWheelPresent(eWheelIndex wheelIndex) {
	// locals in the PS2 build (incl. inlined callees):
	// eWheelIndex i;
  IVehicle *pIVar1;
  CAutoPtr_const_IVehicleSpecification_int_ CVar2;
  int iVar3;
  
  pIVar1 = (this->m_driver3VehicleAutoPtr).m_pPointer;
  if (pIVar1 == nullptr) {
    iVar3 = ((this->m_VirtualVehicle).m_piVehicleSpecification.m_pPointer)->m_bWheelIsValid
            [wheelIndex];
  }
  else {
    CVar2 = (pIVar1)->GetSpecification()
    ;
    iVar3 = (CVar2.m_pPointer)->m_bWheelIsValid[wheelIndex];
  }
  return iVar3 != 0;
}

// 0x1021b0 AIVehicleClass::matrix
struct MAm4 AIVehicleClass::matrix() {
	// Hand-written from the asm (0x1021b0)
	if (this->m_driver3VehicleAutoPtr.m_pPointer == nullptr) return this->m_VirtualVehicle.m_mam4CurrentTransformationMatrix;
	return static_cast<IMovingObject *>(this->m_driver3VehicleAutoPtr.m_pPointer)->GetMatrix();
}

// 0x102220 AIVehicleClass::vehiclePhysicsObjectPtr
PHobject *AIVehicleClass::vehiclePhysicsObjectPtr() {
  IVehicle *pIVar1;
  CAutoPtr_IHandling_int_ handling;
  PHobject *pPVar3;
  
  pIVar1 = (this->m_driver3VehicleAutoPtr).m_pPointer;
  pPVar3 = nullptr;
  if (pIVar1 != nullptr) {
    handling = (pIVar1)->GetHandling();
    pPVar3 = (PHobject *)((IHandlingInternal *)(handling.m_pPointer))->GetPhysicsObject();
  }
  return pPVar3;
}

// 0x102270 AIVehicleClass::vehicleIsMovingObject
bool AIVehicleClass::vehicleIsMovingObject(struct CAutoPtr_const_IMovingObject_int_ movingObjectPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AIVirtualVehicleClass *pToCopy;
	// struct AIVirtualVehicleClass *from;
	// struct AIVirtualVehicleClass *p;
	// struct IMovingObject *from;
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_driver3VehicleAutoPtr).m_pPointer;
  if (pIVar1 == nullptr) {
    return &this->m_VirtualVehicle == (AIVirtualVehicleClass *)movingObjectPtr.m_pPointer;
  }
  return (IMovingObject *)pIVar1 == movingObjectPtr.m_pPointer;
}

// 0x102298 AIVehicleClass::vehicleHandlingDonateWheelSuspensionCompressions
void AIVehicleClass::vehicleHandlingDonateWheelSuspensionCompressions(float *alm, struct MAv4 *norm, int *surf) {
  IVehicle *pIVar1;
  CAutoPtr_IHandling_int_ handling;
  
  pIVar1 = (this->m_driver3VehicleAutoPtr).m_pPointer;
  if (pIVar1 != nullptr) {
    handling = (pIVar1)->GetHandling();
    ((handling.m_pPointer))->DonateWheelSuspensionCompressions(alm, norm, surf);
  }
  return;
}

// 0x102310 AIVehicleClass::vehicleSendManipulationPacket
void AIVehicleClass::vehicleSendManipulationPacket(struct SVehicleManipulationPacket &vehicleManipulationPacket) {
	// Hand-written from the asm (0x102310)
	IVehicle *vehicle = this->m_driver3VehicleAutoPtr.m_pPointer;
	if (vehicle != nullptr) static_cast<ISendVehicleManipulationPacket *>(vehicle)->SendManipulationPacket(vehicleManipulationPacket);
}

// 0x102348 AIVehicleClass::vehicleAutoPtr
struct CAutoPtr_IVehicle_int_ AIVehicleClass::vehicleAutoPtr() {
  return CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))((this->m_driver3VehicleAutoPtr).m_pPointer)};
}

// 0x102350 AIVehicleClass::vehicleAutoPtr
struct CAutoPtr_const_IVehicle_int_ AIVehicleClass::vehicleAutoPtr__c() {
  return CAutoPtr_const_IVehicle_int_{(decltype(CAutoPtr_const_IVehicle_int_::m_pPointer))((this->m_driver3VehicleAutoPtr).m_pPointer)};
}

// 0x102358 AIVehicleClass::GetVirtualVehiclePtr
struct AIVirtualVehicleClass *AIVehicleClass::GetVirtualVehiclePtr() {
  return &this->m_VirtualVehicle;
}

// 0x102360 AIVehicleClass::GetVirtualVehiclePtr
// same signature as 0x102358 (AIVehicleClass::GetVirtualVehiclePtr): GCC emits several copies of ctors/dtors; port it once there.

// 0x102368 AIVehicleClass::vehicleHandlingGetHandbrakeState
bool AIVehicleClass::vehicleHandlingGetHandbrakeState() {
  IVehicle *pIVar1;
  uint8_t uVar2;
  CAutoPtr_IHandling_int_ handling;
  
  pIVar1 = (this->m_driver3VehicleAutoPtr).m_pPointer;
  uVar2 = 0;
  if (pIVar1 != nullptr) {
    handling = (pIVar1)->GetHandling();
    uVar2 = ((handling.m_pPointer))->GetHandbrakeState();
  }
  return (bool)uVar2;
}

// 0x1023b8 AIVehicleClass::GetDriver
bool AIVehicleClass::GetDriver() {
  IVehicle *pIVar1;
  uint8_t uVar2;
  CAutoPtr_ICharacter_int_ driver;
  
  pIVar1 = (this->m_driver3VehicleAutoPtr).m_pPointer;
  if (pIVar1 == nullptr) {
    uVar2 = (this->m_VirtualVehicle).m_bDriver;
  }
  else {
    driver = (pIVar1)->GetDriver();
    uVar2 = driver.m_pPointer != nullptr;
  }
  return (bool)uVar2;
}

