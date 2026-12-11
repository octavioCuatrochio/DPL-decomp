// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Simulation/AcquirableVehicleManager/acquirableVehicleManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/AcquirableVehicleManager/acquirableVehicleManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <math.h>
#include <string.h>

static inline void avmLoad(float d[4], const void *s) { memcpy(d, s, 16); }
static inline float avmLength2(const float v[4]) { return (v[0] * v[0] + v[1] * v[1]) + v[2] * v[2]; }

// 0x276448 AcquirableVehicleManager::closestVehicle
struct CAutoPtr_IVehicle_int_ AcquirableVehicleManager__closestVehicle(struct AcquirableVehicleManagerInterface &acquirableVehicleManager, struct CAutoPtr_const_ICharacter_int_ piCharacter, float maximumDistance, float maximumSpeed, float maximumHeight) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int numberOfVehicles;
	// float closestDistanceSquared;
	// struct CAutoPtr_IVehicle_int_ acquireVehicleAutoPtr;
	// MAreal fMaxDistance;
	// unsigned int vehicleIndex;
	// struct CAutoPtr_IVehicle_int_ vehicleAutoPtr;
	// EVehicleDriveType eDriveType;
	// struct MAv4 vehiclePosition;
	// struct MAv3 v3VehicleDimensions;
	// MAreal result;
	// struct MAv4 v4DrivingPos;
	// struct MAv4 v4VehiclePosition;
	// Hand-written from the asm (0x276448).
	IVehicle *acquireVehicle = nullptr;
	unsigned int numberOfVehicles = acquirableVehicleManager.acquirableVehicleManagerNumberOfVehicles();
	// Initial distance: float literal at 0x44211c (value not visible in the listing; FLT_MAX assumed).
	float closestDistanceSquared = 3.40282347e+38f;
	for (unsigned int vehicleIndex = 0; vehicleIndex < numberOfVehicles; vehicleIndex++) {
		IVehicle *vehicle = acquirableVehicleManager.acquirableVehicleManagerVehicle(vehicleIndex).m_pPointer;
		if (vehicle == nullptr) continue;
		CVehicleSpecification *spec = vehicle->GetSpecification().m_pPointer;   // vtable[25]
		tVehicleModelUID type = spec->GetVehicleType();
		IDriveTypeLookup *lookup = (IDriveTypeLookup *)_7hamster_g_aSingletons[ESingletonType_DriveTypeLookup];
		EVehicleDriveType eDriveType = lookup->GetDriveType(type);
		float fMaxDistance = maximumDistance;
		if ((int)eDriveType == 5) {
			MAv3 v3VehicleDimensions = vehicle->GetVehicleSize();             // vtable[61]
			float dims[4];
			avmLoad(dims, &v3VehicleDimensions);
			fMaxDistance = dims[2] * 0.5555556f;                              // 0x3f0e38e4
		}
		MAv4 vehiclePosition = static_cast<IMovingObject *>(vehicle)->GetPosition();
		MAv4 characterPosition = piCharacter.m_pPointer->GetPosition();
		float vp[4], cp[4], d[4];
		avmLoad(vp, &vehiclePosition);
		avmLoad(cp, &characterPosition);
		for (int k = 0; k < 4; k++) d[k] = vp[k] - cp[k];
		if ((int)eDriveType != 5) {
			if (maximumHeight < fabsf(d[1])) continue;
		}
		float distanceSquared = avmLength2(d);
		bool take;
		if ((int)eDriveType == 5) {
			if (!(distanceSquared < fMaxDistance * fMaxDistance)) continue;
			take = distanceSquared < closestDistanceSquared;
		} else {
			if (!(distanceSquared < fMaxDistance * fMaxDistance)) continue;
			if (!(distanceSquared < closestDistanceSquared)) continue;
			take = static_cast<IMovingObject *>(vehicle)->GetSpeed() < maximumSpeed;
		}
		if (take) {
			closestDistanceSquared = distanceSquared;
			acquireVehicle = vehicle;
		}
	}
	if (acquireVehicle != nullptr) {
		CVehicleSpecification *spec = acquireVehicle->GetSpecification().m_pPointer;
		tVehicleModelUID type = spec->GetVehicleType();
		IDriveTypeLookup *lookup = (IDriveTypeLookup *)_7hamster_g_aSingletons[ESingletonType_DriveTypeLookup];
		int eDriveType = (int)lookup->GetDriveType(type);
		if (eDriveType == 5) {
			MAv4 v4DrivingPos;
			memset((void *)&v4DrivingPos, 0, sizeof(v4DrivingPos));             // vsub vf0 - vf0
			acquireVehicle->GetSpecification().m_pPointer->GetMarkerPosition(v4DrivingPos, PT_COSMETIC, PST_BRAKELIGHT);
			MAm4 matrix = static_cast<IMovingObject *>(acquireVehicle)->GetMatrix();
			float m[4][4], p[4], world[4];
			memcpy(m, &matrix, 64);
			avmLoad(p, &v4DrivingPos);
			for (int k = 0; k < 4; k++) world[k] = ((m[0][k] * p[0] + m[1][k] * p[1]) + m[2][k] * p[2]) + m[3][k] * p[3];
			MAv4 characterPosition = piCharacter.m_pPointer->GetPosition();
			float cp[4], d[4];
			avmLoad(cp, &characterPosition);
			for (int k = 0; k < 4; k++) d[k] = world[k] - cp[k];
			if (64.0f <= avmLength2(d)) acquireVehicle = nullptr;
		} else if ((unsigned int)(eDriveType - 6) < 3) {
			MAm4 matrix = static_cast<IMovingObject *>(acquireVehicle)->GetMatrix();
			float m[4][4];
			memcpy(m, &matrix, 64);
			float heading[4];
			float len2 = ((m[2][0] * m[2][0] + m[2][1] * m[2][1]) + m[2][2] * m[2][2]) + m[2][3] * m[2][3];
			float q = 1.0f / sqrtf(len2);                                     // vrsqrt
			for (int k = 0; k < 4; k++) heading[k] = m[2][k] * q;
			MAv4 v4VehiclePosition = static_cast<IMovingObject *>(acquireVehicle)->GetPosition();
			MAm4 characterMatrix = piCharacter.m_pPointer->GetMatrix();
			float vp[4], cm[4][4], d[4];
			avmLoad(vp, &v4VehiclePosition);
			memcpy(cm, &characterMatrix, 64);
			for (int k = 0; k < 4; k++) d[k] = cm[3][k] - vp[k];
			float dlen2 = ((d[0] * d[0] + d[1] * d[1]) + d[2] * d[2]) + d[3] * d[3];
			float dq = 1.0f / sqrtf(dlen2);
			for (int k = 0; k < 4; k++) d[k] = d[k] * dq;
			float dot = ((heading[0] * d[0] + heading[1] * d[1]) + heading[2] * d[2]) + heading[3] * d[3];
			if (0.9f < fabsf(dot)) acquireVehicle = nullptr;                  // 0x3f666666
		}
	}
	CAutoPtr_IVehicle_int_ result;
	result.m_pPointer = acquireVehicle;
	return result;
}

// 0x2768e0 AcquirableVehicleManager::defaultMaximumHeight
float AcquirableVehicleManager__defaultMaximumHeight() {
	return _24AcquirableVehicleManager_s_fDefaultMaximumHeight;
}

// 0x2768f0 AcquirableVehicleManager::defaultMaximumDistance
float AcquirableVehicleManager__defaultMaximumDistance() {
	return _24AcquirableVehicleManager_s_fDefaultMaximumDistance;
}
