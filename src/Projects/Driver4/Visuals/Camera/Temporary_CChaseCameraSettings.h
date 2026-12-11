// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Visuals/Camera/Temporary_CChaseCameraSettings.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Visuals/Camera/Temporary_CChaseCameraSettings.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3c34b0 Temporary_CChaseCameraSettings::GetSettings
struct SChaseCameraSettings Temporary_CChaseCameraSettings::GetSettings(struct CAutoPtr_IVehicle_int_ piVehicle) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_IVehicleSpecification_int_ piSpecification;
	// struct MAv4 v4Position;
	// struct MAv4 v4Focus;
	// MAreal fIgnore;
	// struct sReturnJoinedVehicleWithoutCrashingCamera msg;
	// float fDistance;
	// struct SChaseCameraSettings toReturn;
	// MAreal z;
	// uint128_t t2;
	// uint128_t t1;
	// struct CAutoPtr_const_IVehicleSpecification_int_ piOtherSpecification;
	// struct MAv4 otherpos;
	// MAreal result;
	IVehicle *veh = piVehicle.m_pPointer;
	CVehicleSpecification *spec = veh->GetSpecification().m_pPointer;
	// camera position = CameraPositions[1] + (tweak 0xf8, 0xf9, 0xfa, 0)
	float tx = BITCAST(float, spec->GetHandlingParams()->m_TweakVals[0xf8].data);
	float ty = BITCAST(float, spec->GetHandlingParams()->m_TweakVals[0xf9].data);
	float tz = BITCAST(float, spec->GetHandlingParams()->m_TweakVals[0xfa].data);
	float pos[4];
	pos[0] = AP_F4(spec->m_CameraPositions[1].m_Vector)[0] + tx;
	pos[1] = AP_F4(spec->m_CameraPositions[1].m_Vector)[1] + ty;
	pos[2] = AP_F4(spec->m_CameraPositions[1].m_Vector)[2] + tz;
	pos[3] = AP_F4(spec->m_CameraPositions[1].m_Vector)[3] + 0.0f;
	float focusY = AP_F4(spec->m_FocusPoint.m_Vector)[1];
	MAreal fIgnore = spec->GetCameraIgnoreRadius();
	sReturnJoinedVehicleWithoutCrashingCamera msg;
	msg.ret.m_pPointer = nullptr;
	msg.msgid = eMsgReturnJoinedVehicleWithoutCrashingCamera;
	veh->SendVehicleMessage(msg);
	if (msg.ret.m_pPointer != nullptr) {
		CVehicleSpecification *other = msg.ret.m_pPointer->GetSpecification().m_pPointer;
		if (other->GetVehicleClass() != eVehicleType_RigTrailer) {
			float ox = BITCAST(float, other->GetHandlingParams()->m_TweakVals[0xf8].data);
			float oy = BITCAST(float, other->GetHandlingParams()->m_TweakVals[0xf9].data);
			float oz = BITCAST(float, other->GetHandlingParams()->m_TweakVals[0xfa].data);
			(void)ox;
			float otherY = AP_F4(other->m_CameraPositions[1].m_Vector)[1] + oy;
			float otherZ = AP_F4(other->m_CameraPositions[1].m_Vector)[2] + oz;
			pos[2] = pos[2] * 0.75f + otherZ * 0.75f;
			pos[1] = pos[1] * 0.75f + otherY * 0.75f;
		}
	}
	if (fIgnore < 0.3f) fIgnore = 0.3f;
	float fDistance = SQRT(pos[0] * pos[0] + pos[1] * pos[1] + pos[2] * pos[2] + pos[3] * pos[3]);
	if (fDistance < 0.5f || 100.0f < fDistance || pos[1] < 0.0f || 50.0f < pos[1]) {
		fDistance = 100.0f;
		pos[1] = 50.0f;
	}
	SChaseCameraSettings toReturn;
	toReturn.fDistance = fDistance;
	toReturn.fHeight = pos[1];
	toReturn.fLookAtOffset = focusY;
	toReturn.fIgnoreRadius = fIgnore;
	return toReturn;
}

