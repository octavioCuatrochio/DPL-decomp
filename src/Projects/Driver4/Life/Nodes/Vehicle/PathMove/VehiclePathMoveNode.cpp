// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Life/Nodes/Vehicle/PathMove/VehiclePathMoveNode.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Vehicle/PathMove/VehiclePathMoveNode.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1b6ef0 Life::Node::Vehicle::PathMove::Class::OnInitialise
void Life__Node__Vehicle__PathMove__Class::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ lifePropertyStreamPtr, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ characterLifeActorPtr;
	// struct CAutoPtr_ILifeActor_int_ pathLifeActorPtr;
	// int flags;
	// struct ILifeActor *p;
	CLifePropertyStream *stream = lifePropertyStreamPtr.m_pPointer;
	if (!stream->GetWireCollection((char *)"pWireCollection", this->m_wires))
		return;
	struct CAutoPtr_ILifeActor_int_ characterLifeActorPtr = {};   // null: GetActor-style out-params leave it unwritten on a miss
	if (!stream->GetActor((char *)"Character", characterLifeActorPtr))
		return;
	this->m_actorCharacterPtr.m_pPointer = static_cast<CLifeActor_Character *>(characterLifeActorPtr.m_pPointer);
	struct CAutoPtr_ILifeActor_int_ pathLifeActorPtr = {};   // null: GetActor-style out-params leave it unwritten on a miss
	if (!stream->GetActor((char *)"Path", pathLifeActorPtr))
		return;
	this->m_actorPathPtr.m_pPointer = static_cast<Life__Actor__Path__Class *>(pathLifeActorPtr.m_pPointer);
	if (!stream->GetScalar((char *)"Speed", this->m_speed))
		return;
	int flags = 0;
	if (!stream->GetFlags((char *)"Flags", flags))
		return;
	this->m_rollingStart = (flags >> 22) & 1;
	this->m_stopAtEnd = (flags >> 16) & 1;
	this->m_handBrake = (flags >> 17) & 1;
	this->m_infiniteMass = (flags >> 18) & 1;
	this->m_analogueStopAtEnd = (flags >> 21) & 1;
}

// 0x1b6fe8 Life::Node::Vehicle::PathMove::Class::OnEnable
void Life__Node__Vehicle__PathMove__Class::OnEnable() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_IVehicle_int_ vehiclePtr;
	// struct MAq vehicleOrientation;
	// struct MAv3 velocity;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
	if (this->IsEnabled())
		return;
	ILifeInstance_Character *instance = this->m_actorCharacterPtr.m_pPointer->m_piCharacterInstance.m_pPointer;
	struct CAutoPtr_const_IVehicle_int_ vehiclePtr{nullptr};
	if (instance != nullptr) {
		CCharacter *character = instance->GetCharacter();   // PS2 vtable[21] (const overload)
		if (character != nullptr)
			vehiclePtr = character->GetVehicle__c();
	}
	if (vehiclePtr.m_pPointer == nullptr) {
		float speed = this->m_speed;
		this->m_real = false;
		this->m_virtualParameter = 0.0f;
		float hb = speed * BITCAST(float, 0x40066666u) + -15.0f;   // 2.1
		this->m_virtualActualSpeed = speed;
		this->m_virtualHandBrakeDistance = hb;
		if (hb < 5.0f)
			this->m_virtualHandBrakeDistance = 5.0f;
		this->m_virtualPosition = this->m_actorPathPtr.m_pPointer->position(this->m_virtualParameter);
		return;
	}
	IVehicle *vehicle = vehiclePtr.m_pPointer;
	this->m_real = true;
	this->m_realStartedTohandBrake = false;
	this->m_realStoppingAtEnd = false;
	if (this->m_infiniteMass)
		static_cast<IHandlingInternal *>(vehicle->GetHandling().m_pPointer)->MakeInfiniteMass();
	if (!this->m_rollingStart)
		return;
	PHobject *physics = static_cast<IHandlingInternal *>(vehicle->GetHandling().m_pPointer)->GetPhysicsObject();
	struct MAm4 matrix = static_cast<IMovingObject *>(vehicle)->GetMatrix();
	struct MAq vehicleOrientation = MAq::construct(matrix);
	struct MAv3 local;
	AP_SET4(local.m_Vector, 0.0f, 0.0f, this->m_speed, 0.0f);
	struct MAv3 velocity = local.rotate(vehicleOrientation);
	phObjectVelocitySet(physics, &velocity);
}

// 0x1b71c0 Life::Node::Vehicle::PathMove::Class::OnUpdate
int Life__Node__Vehicle__PathMove__Class::OnUpdate() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IVehicle_int_ vehiclePtr;
	// struct MAv4 vehiclePosition;
	// float vehicleSpeed;
	// float closestDistanceSquared;
	// struct MAv4 closestPosition;
	// unsigned char AISplineLineIndex;
	// float AISplineLineParameter;
	// struct MAv4 AISplineLineStartPosition;
	// float closestParameter;
	// struct SVehicleManipulationPacket vehicleManipulationPacket;
	// uint128_t t1;
	// uint128_t t2;
	// float distanceToEnd;
	// float handBrakeDistance;
	// Hand-written from the asm (0x1b71c0).
	ILifeInstance_Character *instance = this->m_actorCharacterPtr.m_pPointer->m_piCharacterInstance.m_pPointer;
	struct CAutoPtr_IVehicle_int_ vehiclePtr{nullptr};
	if (instance != nullptr) {
		CCharacter *character = instance->GetCharacter();   // PS2 vtable[22]
		if (character != nullptr)
			vehiclePtr = character->GetVehicle();
	}
	if (vehiclePtr.m_pPointer == nullptr) {
		this->m_real = false;
		return 1;
	}
	IVehicle *vehicle = vehiclePtr.m_pPointer;
	IMovingObject *moving = static_cast<IMovingObject *>(vehicle);
	this->m_real = true;
	struct MAv4 vehiclePosition = moving->GetPosition();
	float vehicleSpeed = moving->GetSpeed();
	unsigned char AISplineLineIndex = 0xff;
	float closestDistanceSquared = BITCAST(float, 0x7f7fffffu);   // DAT_00436648 = 0x7f7fffff (read from the ELF)
	struct MAv4 closestPosition, AISplineLineStartPosition;
	AP_SET4(closestPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(AISplineLineStartPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	float AISplineLineParameter = 0.0f;
	float t = this->m_actorPathPtr.m_pPointer->closestParameter(vehiclePosition, closestDistanceSquared, closestPosition, AISplineLineIndex, AISplineLineParameter, AISplineLineStartPosition);
	struct SVehicleManipulationPacket packet;
	packet.bNitro = false;
	packet.bAction1 = false;
	packet.bBrakeIsPressed = false;
	packet.fThrust = 0.0f;
	packet.fSteerValue = 0.0f;
	packet.bHandbrake = false;
	packet.fBurnout = 0.0f;
	packet.fHornVolume = 0.0f;
	packet.fLeanFB = 0.0f;
	Life__Actor__Path__Class *path = this->m_actorPathPtr.m_pPointer;
	struct MAv4 ahead = path->position(t + path->m_reciprocalLength * 10.0f);
	const float *ap = AP_F4(ahead.m_Vector), *vp = AP_F4(vehiclePosition.m_Vector);
	float dx = ap[0] - vp[0];
	float dz = ap[2] - vp[2];
	float heading = moving->GetHeading();
	float angle = AI__smallestAngleFromAToB(maATan2(dx, dz), heading);
	float sq = angle * angle;
	if (angle < 0.0f)
		sq = -sq;
	float steer = AI__radiansToSteerValueUnits(sq * 12.0f);
	packet.fSteerValue = steer;
	if (1.0f < steer)
		packet.fSteerValue = 1.0f;
	else if (steer < -1.0f)
		packet.fSteerValue = -1.0f;
	const float k = BITCAST(float, 0x3cda7445u);   // 0.02666677
	enum { STOPPING, DONE, THRUST_SPEED, THRUST_SPEED_NOHB };
	int next;
	if (!this->m_stopAtEnd && !this->m_analogueStopAtEnd && !this->m_handBrake) {
		next = -1;   // L74b0
	} else if (1.0f <= t) {
		packet.fThrust = 0.0f;
		next = STOPPING;
	} else if (!this->m_handBrake) {
		next = -1;
	} else {
		float remaining = (1.0f - t) * path->m_length;
		float hbDist = vehicleSpeed * BITCAST(float, 0x40066666u) + -15.0f;
		if (hbDist < 5.0f)
			hbDist = 5.0f;
		if (remaining < hbDist || this->m_realStartedTohandBrake) {
			packet.fThrust = 0.0f;
			this->m_realStoppingAtEnd = true;
			packet.bHandbrake = true;
			this->m_realStartedTohandBrake = true;
			next = DONE;
		} else {
			next = THRUST_SPEED_NOHB;
		}
	}
	if (next == -1) {
		if (this->m_analogueStopAtEnd) {
			float remaining = (1.0f - t) * path->m_length;
			float timeLeft = BITCAST(float, 0x461c3f9au);   // 9999.9
			if (BITCAST(float, 0x3727c5acu) < vehicleSpeed)
				timeLeft = remaining / vehicleSpeed;
			if ((timeLeft < 1.0f && remaining < 50.0f) || remaining < 1.0f) {
				packet.fThrust = 0.0f;
				next = STOPPING;
			} else if (!(timeLeft < 2.0f)) {
				next = THRUST_SPEED_NOHB;
			} else if (0.5f < vehicleSpeed) {
				float thrust = -(BITCAST(float, 0x3ecccccdu) / timeLeft);   // 0.4
				packet.fThrust = thrust;
				if (1.0f < thrust)
					packet.fThrust = 1.0f;
				else if (thrust < -1.0f)
					packet.fThrust = -1.0f;
				next = DONE;
			} else {
				packet.fThrust = 0.0f;
				next = STOPPING;
			}
		} else if (!this->m_stopAtEnd) {
			next = THRUST_SPEED;
		} else {
			float remaining = (1.0f - t) * path->m_length;
			if (remaining - vehicleSpeed * k * 35.0f < 0.0f) {
				packet.fThrust = 0.0f;
				next = STOPPING;
			} else {
				packet.fThrust = this->m_speed * k;
				packet.bHandbrake = false;
				if (remaining < 48.0f && remaining * BITCAST(float, 0x3caaaaabu) < vehicleSpeed * BITCAST(float, 0x3d280aacu)) {
					this->m_realStoppingAtEnd = true;
					packet.fThrust = AI__modulatedBrake(vehicleSpeed, BITCAST(float, 0x4099999au)) * k;
				}
				next = remaining < 7.0f ? STOPPING : DONE;
			}
		}
	}
	if (next == STOPPING) {
		this->m_realStoppingAtEnd = true;
		packet.bHandbrake = true;
	} else if (next == THRUST_SPEED_NOHB) {
		packet.bHandbrake = false;
		packet.fThrust = this->m_speed * k;
	} else if (next == THRUST_SPEED) {
		packet.fThrust = this->m_speed * k;
	}
	if ((this->m_realStoppingAtEnd && (1.0f <= t || vehicleSpeed < 1.0f)) || 1.0f <= t) {
		this->m_wires.NotifySuccess();
		this->Disable();
		if (!this->m_stopAtEnd && !this->m_handBrake && !this->m_analogueStopAtEnd) {
			packet.fThrust = 0.0f;
			packet.fSteerValue = 0.0f;
			packet.bHandbrake = false;
			packet.fBurnout = 0.0f;
			packet.fHornVolume = 0.0f;
			packet.fLeanFB = 0.0f;
		}
	}
	static_cast<ISendVehicleManipulationPacket *>(vehicle)->SendManipulationPacket(packet);
	return 1;
}

// 0x1b7938 Life::Node::Vehicle::PathMove::Class::~Class
Life__Node__Vehicle__PathMove__Class::~Life__Node__Vehicle__PathMove__Class() {


  return;
}

// 0x1b7988 Life::Node::Vehicle::PathMove::Class::OnDisable
void Life__Node__Vehicle__PathMove__Class::OnDisable() {
  (this)->IsEnabled();
  return;
}

