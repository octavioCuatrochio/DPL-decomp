// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/VehicleCollisionCallbacks.cpp
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/VehicleCollisionCallbacks.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>
#include <stdint.h>

// 0x304f20 PreCollisionCallback_Vehicle
PHstatus PreCollisionCallback_Vehicle(PHbaseObj *object, PHbaseObj *collidingObject, PHcollisionFrameInfo *collisionFrameInfo) {
	// locals in the PS2 build (incl. inlined callees):
	// PHobject *pVehicleObj[2];
	// PHuint pccbdat;
	// struct CAutoPtr_IVehicle_int_ piVehicle;
	// struct CAutoPtr_IVehicle_int_ piCollidingVehicle;
	// uint i;
	// PHbaseObj *pObj1;
	// PHbaseObj *pObj2;
	// struct cMutableCollisionShape *pMCol;
	// struct MAv4 rpos;
	// struct MAv4 rvel;
	// struct MAv4 ravel;
	// struct MAv3 AV;
	// MAreal floor;
	// struct MAv3 colpoint;
	// struct MAm4 m4VehicleMatrixI;
	// struct MAv3 &v0;
	// struct MAv3 nax;
	// MAreal y;
	// struct IPostCollisionCallbackHandle *objectPostCollisionCallbackHandlePtr;
	// bool docheck;
	// uint j;
	// eWheelIndex closest;
	// MAreal closeLSQ;
	// eWheelIndex i;
	// MAreal result;
	// struct MAv3 colpoint_world_relative;
	// struct MAv3 pvel;
	// MAreal dummy;
	// Hand-written from the asm (0x304f20).
	if ((PHbaseObj *)(intptr_t)phObjectPreCollisionCallBackData(object) == collidingObject) return 9;
	if ((PHbaseObj *)(intptr_t)phObjectPreCollisionCallBackData(collidingObject) == object) return 9;
	if (object != nullptr && (uintptr_t)phObjectPreCollisionCallBackData(object) == 2 &&
		collidingObject != nullptr && phObjectIsPHobject(collidingObject))
		return 9;
	if (collidingObject != nullptr && (uintptr_t)phObjectPreCollisionCallBackData(collidingObject) == 2 &&
		object != nullptr && phObjectIsPHobject(object))
		return 9;
	PHbaseObj *const pair[2] = {object, collidingObject};
	for (int k = 0; k < 2; k++) {
		PHbaseObj *o = pair[k];
		if (o == nullptr || (uintptr_t)phObjectPreCollisionCallBackData(o) != 3) continue;
		IPostCollisionCallbackHandle *handle = (IPostCollisionCallbackHandle *)(intptr_t)phObjectPostCollisionCallBackData(o);
		if (handle == nullptr) continue;
		IVehicle *veh = handle->postCollisionCallbackHandleVehicleAutoPtr().m_pPointer;
		if (veh != nullptr) static_cast<IAIHandlingOverride *>(veh)->UseAIOverrideHandling((eCheatSettings)0);
	}
	PHobject *pVehicleObj[2];
	memset(pVehicleObj, 0, sizeof(pVehicleObj));
	if (collisionFrameInfo == nullptr) return 10;
	float w2f[3][4], f2w[3][4];
	for (uint i = 0; i < 2; i++) {
		PHbaseObj *pObj1 = i != 0 ? collidingObject : object;
		PHbaseObj *pObj2 = i != 1 ? collidingObject : object;
		if (pObj1 == nullptr) continue;
		IPostCollisionCallbackHandle *handle = (IPostCollisionCallbackHandle *)(intptr_t)phObjectPostCollisionCallBackData(pObj1);
		if (handle == nullptr) continue;
		IVehicle *piVehicle = handle->postCollisionCallbackHandleVehicleAutoPtr().m_pPointer;
		if (piVehicle == nullptr) continue;
		PHcollisionFrameObject &cfo = collisionFrameInfo->object[i];
		pVehicleObj[i] = static_cast<IHandlingInternal *>(piVehicle->GetHandling().m_pPointer)->GetPhysicsObject(); // slot 60 is IHandlingInternal::GetPhysicsObject
		cMutableCollisionShape *pMCol = piVehicle->GetCollisionShape();
		if (pMCol != nullptr) {
			alignas(16) struct MAv4 rpos, rvel, ravel;
			memset(&rpos, 0, sizeof(rpos));
			memset(&rvel, 0, sizeof(rvel));
			memset(&ravel, 0, sizeof(ravel));
			if (pMCol->GetRelativeMotion(cfo.primitive, rpos, rvel, ravel)) {
				float rv[4], rav[4], v[4];
				float *pv = phObjectVelocity((OBobject *)pObj1);
				memcpy(v, pv, 16);
				memcpy(rv, &rvel, 16);
				for (int k = 0; k < 3; k++) rv[k] = rv[k] + v[k] * 1.0f;
				alignas(16) struct MAv3 AV;
				memset(&AV, 0, sizeof(AV));
				phObjectGetAngularVelocity((OBobject *)pObj1, &AV);
				float av[4];
				memcpy(av, &AV, 16);
				memcpy(rav, &ravel, 16);
				for (int k = 0; k < 3; k++) rav[k] = rav[k] + av[k] * 1.0f;
				memcpy(w2f, &collisionFrameInfo->frame.worldToFrame, 48);
				float out[4];
				for (int k = 0; k < 3; k++) out[k] = ((0.0f + w2f[0][k] * rv[0]) + w2f[1][k] * rv[1]) + w2f[2][k] * rv[2];
				out[3] = w2f[0][3];
				memcpy(&cfo.velocity, out, 16);
				memcpy(w2f, &collisionFrameInfo->frame.worldToFrame, 48);
				for (int k = 0; k < 3; k++) out[k] = ((0.0f + w2f[0][k] * rav[0]) + w2f[1][k] * rav[1]) + w2f[2][k] * rav[2];
				out[3] = w2f[0][3];
				memcpy(&cfo.angularVelocity, out, 16);
			}
		}
		eVehicleType vehicleClass = piVehicle->GetSpecification().m_pPointer->GetVehicleClass();
		if (vehicleClass == eVehicleType_Bike || vehicleClass == eVehicleType_RoadBike || vehicleClass == eVehicleType_Moped) {
			cfo.materialIndex = 0x20;
			continue;
		}
		if (collisionFrameInfo->object[0].materialIndex == 9 && collisionFrameInfo->object[1].materialIndex == 9) continue;
		MAreal floor = piVehicle->GetVehicleChassisBaseHeight() + 0.025f;
		float ip[4], colpoint[4];
		memcpy(f2w, &collisionFrameInfo->frame.frameToWorld, 48);
		memcpy(ip, &cfo.impactPoint, 16);
		for (int k = 0; k < 3; k++) colpoint[k] = ((0.0f + f2w[0][k] * ip[0]) + f2w[1][k] * ip[1]) + f2w[2][k] * ip[2];
		colpoint[3] = f2w[0][3];
		{
			float pos[4];
			memcpy(pos, phObjectPosition(pObj1), 16);
			for (int k = 0; k < 4; k++) colpoint[k] = colpoint[k] + pos[k];
		}
		alignas(16) struct MAm4 vehMat = static_cast<IMovingObject *>(piVehicle)->GetMatrix();
		alignas(16) struct MAm4 m4VehicleMatrixI;
		m4VehicleMatrixI.invertRotateTranslate(vehMat);
		{
			float mi[4][4];
			memcpy(mi, &m4VehicleMatrixI, 64);
			float c[4];
			for (int k = 0; k < 4; k++) c[k] = ((mi[0][k] * colpoint[0] + mi[1][k] * colpoint[1]) + mi[2][k] * colpoint[2]) + mi[3][k] * 1.0f;
			colpoint[0] = c[0];
			colpoint[1] = c[1];
			colpoint[2] = c[2];
			colpoint[3] = 0.0f;
		}
		if (floor <= colpoint[1]) {
			cfo.materialIndex = 0x16;
			continue;
		}
		if (pObj2 == nullptr) continue;
		if (phObjectHashValue((OBobject *)pObj2) != -1) continue; // PS2 compares the int in $2 with -1 (dpl.h declares a float return)
		float nax[4];
		memcpy(f2w, &collisionFrameInfo->frame.frameToWorld, 48);
		memcpy(nax, f2w[2], 16);
		float y = nax[1];
		if (i != 0) y = -y;
		if (!(0.924f < y)) continue;
		cfo.materialIndex = 0x1a;
		IPostCollisionCallbackHandle *objectPostCollisionCallbackHandlePtr = (IPostCollisionCallbackHandle *)(intptr_t)phObjectPostCollisionCallBackData(object);
		if (objectPostCollisionCallbackHandlePtr == nullptr) continue;
		IVehicle *veh = objectPostCollisionCallbackHandlePtr->postCollisionCallbackHandleVehicleAutoPtr().m_pPointer;
		if (veh == nullptr) continue;
		bool docheck = false;
		for (uint j = 0; j < 8; j++) {
			if (veh->IsWheelDetached((eWheelIndex)j)) {
				docheck = true;
				break;
			}
		}
		if (!docheck) continue;
		const IVehicleSpecification *spec = veh->GetSpecification().m_pPointer;
		int closest = 2;
		MAreal closeLSQ = 1000.0f;
		for (uint j = 0; j < 8; j++) {
			if (spec->m_bWheelIsValid[j] == 0) continue;
			float wpos[4], rh[4], d[4];
			memcpy(wpos, &spec->m_WheelPositions[j], 16);
			memcpy(rh, &spec->m_RideHeight[j], 16);
			for (int k = 0; k < 3; k++) d[k] = (wpos[k] + rh[k]) - colpoint[k] * 1.0f;
			d[3] = 0.0f;
			MAreal result = ((d[0] * d[0] + d[1] * d[1]) + d[2] * d[2]) + d[3] * d[3];
			if (result < closeLSQ) {
				closeLSQ = result;
				closest = (int)j;
			}
		}
		if (!veh->IsWheelDetached((eWheelIndex)closest)) continue;
		cfo.materialIndex = 0x16;
		alignas(16) struct MAv3 colpoint_world_relative;
		{
			float r[4];
			memcpy(f2w, &collisionFrameInfo->frame.frameToWorld, 48);
			memcpy(ip, &cfo.impactPoint, 16);
			for (int k = 0; k < 3; k++) r[k] = ((0.0f + f2w[0][k] * ip[0]) + f2w[1][k] * ip[1]) + f2w[2][k] * ip[2];
			r[3] = f2w[0][3];
			memcpy(&colpoint_world_relative, r, 16);
		}
		float *pv = (float *)phObjectVelocityAt((OBobject *)object, &colpoint_world_relative);
		alignas(16) struct MAv3 pvel;
		{
			float p[4];
			memcpy(p, pv, 16);
			for (int k = 0; k < 3; k++) p[k] = p[k] * -10.0f;
			p[3] = 0.0f; // PS2: upper lane of a GPR moved with qmtc2 (not meaningful)
			memcpy(&pvel, p, 16);
		}
		phObjectApplyImpulse((OBobject *)object, &pvel, &colpoint_world_relative);
	}
	return 10;
}

